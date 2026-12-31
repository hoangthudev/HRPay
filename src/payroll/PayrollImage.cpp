#include "payroll/PayrollManager.h"
#include "payroll/PayrollFormat.h"

#include <algorithm>
#include <charconv>
#include <set>

namespace hr {
namespace {

const Text none = "\\N";

void require(bool valid) {
    if (!valid) throw ValidationException("E_PAY_DATA", "Dữ liệu lương lưu trữ không hợp lệ.");
}

Money amountOf(const Text& s) {
    Money value{};
    const auto end = s.data() + s.size();
    auto parsed = std::from_chars(s.data(), end, value);
    require(parsed.ec == std::errc{} && parsed.ptr == end);
    return value;
}

double realOf(const Text& s) {
    double value{};
    const auto end = s.data() + s.size();
    auto parsed = std::from_chars(s.data(), end, value);
    require(parsed.ec == std::errc{} && parsed.ptr == end);
    return value;
}

} // namespace

Text payroll::decimal(double value) {
    char buffer[64];
    auto result = std::to_chars(buffer, buffer + sizeof buffer, value);
    require(result.ec == std::errc{});
    return Text(buffer, result.ptr);
}

namespace {
using payroll::decimal;

PayPeriod periodOf(const Text& key) {
    require(key.size() == 7 && key[4] == '-');
    PayPeriod p(static_cast<int>(amountOf(key.substr(5))), static_cast<int>(amountOf(key.substr(0, 4))));
    require(p.key() == key);
    return p;
}

const Rows& group(const Image& image, const char* key) {
    static const Rows empty;
    auto it = image.find(key);
    return it == image.end() ? empty : it->second;
}

Row encode(const PayrollRecord& row, bool monthly) {
    const auto cfg = row.getSalaryInfo();
    const auto& in = row.getInput();
    const Text key = row.getPeriod().key();
    return {row.employee(), key, monthly ? "M" : "I", monthly ? key : none,
            row.getName(), row.getTypeName().substr(0, 1), decimal(in.getTotalHours()),
            std::to_string(in.getStandardHours()),
            in.hasSales() ? std::to_string(in.getSalesAmount()) : none,
            cfg.hasBaseSalary ? std::to_string(cfg.baseSalary) : none,
            cfg.hasAllowance ? std::to_string(cfg.allowance) : none,
            cfg.hasHourlyRate ? std::to_string(cfg.hourlyRate) : none,
            cfg.hasCommissionRate ? decimal(cfg.commissionRate) : none,
            std::to_string(row.pay()), row.getRule()};
}

PayrollRecord decode(const Row& r, const Employee& e, const PayPeriod& p) {
    require(r[5] == e.getTypeName().substr(0, 1) && amountOf(r[7]) == p.standardHours());
    const double hours = realOf(r[6]);
    SalaryInput input = r[8] == none ? SalaryInput(hours, p)
                                    : SalaryInput(hours, p, amountOf(r[8]));
    SalaryUpdateInput cfg;
    cfg.hasBaseSalary = r[9] != none;
    cfg.hasAllowance = r[10] != none;
    cfg.hasHourlyRate = r[11] != none;
    cfg.hasCommissionRate = r[12] != none;
    if (cfg.hasBaseSalary) cfg.baseSalary = amountOf(r[9]);
    if (cfg.hasAllowance) cfg.allowance = amountOf(r[10]);
    if (cfg.hasHourlyRate) cfg.hourlyRate = amountOf(r[11]);
    if (cfg.hasCommissionRate) cfg.commissionRate = realOf(r[12]);
    return PayrollRecord(r[0], r[4], e.getTypeName(), p, input, cfg, amountOf(r[13]), r[14]);
}

} // namespace

void PayrollManager::dump(Image& image) const {
    Rows sales, sheets, results;
    for (const auto& [key, values] : revenue)
        for (const auto& [id, amount] : values)
            sales.push_back({id, key, std::to_string(amount)});
    for (const auto& item : individual)
        for (const auto& row : item.second) results.push_back(encode(row, false));
    for (const auto& [key, rows] : months) {
        sheets.push_back({key, std::to_string(total(rows.front().getPeriod())), dirty.at(key) ? "1" : "0"});
        for (const auto& row : rows) results.push_back(encode(row, true));
    }
    image["sales"] = std::move(sales);
    image["month_sheet"] = std::move(sheets);
    image["result"] = std::move(results);
}

void PayrollManager::restore(const Image& image, const EmployeeManager& employees) {
    PayrollManager next;
    std::map<Text, Money> totals;
    for (const auto& r : group(image, "sales")) {
        require(r.size() == 3 && employees.get(r[0]).needsSalesAmount());
        periodOf(r[1]);
        Money amount = amountOf(r[2]);
        require(amount >= 0 && next.revenue[r[1]].emplace(r[0], amount).second);
    }
    for (const auto& r : group(image, "month_sheet")) {
        require(r.size() == 3 && (r[2] == "0" || r[2] == "1"));
        periodOf(r[0]);
        require(totals.emplace(r[0], amountOf(r[1])).second);
        next.dirty[r[0]] = r[2] == "1";
    }
    std::set<Row> seen;
    for (const auto& r : group(image, "result")) {
        require(r.size() == 15 && r[14] == rule && seen.insert({r[0], r[1], r[2]}).second);
        const bool monthly = r[2] == "M";
        require(monthly ? r[3] == r[1] && totals.count(r[1]) : r[2] == "I" && r[3] == none);
        auto row = decode(r, employees.get(r[0]), periodOf(r[1]));
        if (row.getInput().hasSales()) {
            auto& saved = next.revenue[r[1]];
            require(saved.count(r[0]));
            if (monthly && !next.dirty.at(r[1]))
                require(saved.at(r[0]) == row.getInput().getSalesAmount());
        }
        (monthly ? next.months : next.individual)[r[1]].push_back(std::move(row));
    }
    for (const auto& [key, amount] : totals) {
        require(next.months.count(key) && next.total(periodOf(key)) == amount);
        auto& rows = next.months.at(key);
        std::sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
            return a.employee() < b.employee();
        });
    }
    swap(next);
}

void PayrollManager::validateSheets(const EmployeeManager& employees,
                                     const AttendanceManager& attendance) const {
    const auto ids = employees.list();
    for (const auto& [key, rows] : months) {
        if (dirty.at(key)) continue; // Bảng cũ được phép khác nguồn hiện tại.
        const auto& period = rows.front().getPeriod();
        auto row = rows.begin();
        for (const auto& id : ids) {
            const auto hours = attendance.total(id, period);
            if (hours == 0) continue;
            require(row != rows.end() && row->employee() == id &&
                    row->getInput().getTotalHours() == hours);
            const auto saved = row->getSalaryInfo();
            const auto current = employees.get(id).getSalaryInfo();
            require(saved.baseSalary == current.baseSalary && saved.allowance == current.allowance &&
                    saved.hourlyRate == current.hourlyRate && saved.commissionRate == current.commissionRate);
            ++row;
        }
        require(row == rows.end());
    }
}

} // namespace hr
