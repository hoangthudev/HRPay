#include "payroll/PayrollManager.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace hr {
namespace {
Money sum(const Sheet& rows) {
    Money result = 0;
    for (const auto& row : rows) {
        if (row.pay() < 0 || row.pay() > std::numeric_limits<Money>::max() - result)
            throw ValidationException("E_PAY_RANGE", "Tổng quỹ vượt giới hạn.");
        result += row.pay();
    }
    return result;
}

auto findRow(Sheet& rows, const Text& id) {
    return std::find_if(rows.begin(), rows.end(),
                        [&](const auto& row) { return row.employee() == id; });
}

bool contains(const Sheet& rows, const Text& id) {
    return std::any_of(rows.begin(), rows.end(),
                       [&](const auto& row) { return row.employee() == id; });
}

double hoursFor(const AttendanceManager& time, const Text& id, const PayPeriod& period) {
    double hours = time.total(id, period);
    if (!std::isfinite(hours) || hours < 0)
        throw ValidationException("E_PAY_HOURS", "Tổng giờ không hợp lệ.");
    return hours;
}

void checkSales(const Sales& sales, const Ids& required) {
    for (const auto& [id, value] : sales) {
        if (std::find(required.begin(), required.end(), id) == required.end())
            throw ValidationException("DS2", "Doanh số ngoài phạm vi tính lương.");
        if (value < 0) throw ValidationException("DS3", "Doanh số không được âm.");
    }
    for (const auto& id : required)
        if (!sales.count(id)) throw ValidationException("DS1", "Thiếu doanh số của " + id);
}
} // namespace

Ids PayrollManager::requiredSales(const EmployeeManager& people, const AttendanceManager& time,
                                  const PayPeriod& period, const Text& id) const {
    Ids result;
    for (const auto& code : id.empty() ? people.list() : Ids{id}) {
        if (people.get(code).needsSalesAmount() && hoursFor(time, code, period) > 0)
            result.push_back(code);
    }
    std::sort(result.begin(), result.end());
    return result;
}

Sales PayrollManager::savedSales(const PayPeriod& period) const {
    auto it = revenue.find(period.key());
    return it == revenue.end() ? Sales{} : it->second;
}

PayrollRecord PayrollManager::compute(const Employee& employee, const PayPeriod& period,
                                      double hours, const Sales& sales) const {
    const auto& id = employee.getEmployeeId();
    auto input = employee.needsSalesAmount() ? SalaryInput(hours, period, sales.at(id))
                                             : SalaryInput(hours, period);
    const double gross = employee.calculateSalary(input);
    // INT64_MAX rounds up to 2^63 as a double. Exclude that endpoint before llround.
    if (!std::isfinite(gross) || gross < 0 || gross >= 0x1p63)
        throw ValidationException("E_PAY_RANGE", "Lương vượt giới hạn của " + id);
    return PayrollRecord(id, employee.getFullName(), employee.getTypeName(), period, input,
                         employee.getSalaryInfo(), std::llround(gross), rule);
}

PayrollRecord PayrollManager::runOne(const EmployeeManager& people, const AttendanceManager& time,
                                     const PayPeriod& period, const Text& id, const Sales& sales) {
    const auto& employee = people.get(id);
    const auto hours = hoursFor(time, id, period);
    if (hours == 0) throw ValidationException("E_PAY_HOURS", "Nhân viên chưa có giờ công.");
    checkSales(sales, employee.needsSalesAmount() ? Ids{id} : Ids{});
    auto row = compute(employee, period, hours, sales);
    const auto key = period.key();
    auto& rows = individual[key];
    auto it = findRow(rows, id);
    if (it == rows.end()) rows.push_back(row);
    else *it = row;
    if (!sales.empty()) {
        auto& saved = revenue[key];
        if (!saved.count(id) || saved.at(id) != sales.at(id)) flag(period);
        saved[id] = sales.at(id);
    }
    return row;
}

void PayrollManager::runMonth(const EmployeeManager& people, const AttendanceManager& time,
                              const PayPeriod& period, const Sales& sales) {
    auto ids = people.list();
    std::sort(ids.begin(), ids.end());
    checkSales(sales, requiredSales(people, time, period, ""));
    Sheet rows;
    for (const auto& id : ids) {
        const double hours = hoursFor(time, id, period);
        if (hours > 0) rows.push_back(compute(people.get(id), period, hours, sales));
    }
    if (rows.empty()) throw ValidationException("E_PAY_EMPTY", "Chưa có dữ liệu công trong kỳ.");
    sum(rows);
    auto saved = savedSales(period);
    for (const auto& [id, amount] : sales) saved[id] = amount;

    const auto key = period.key();
    // Allocate all map entries before replacing any existing values.
    auto& amounts = revenue[key];
    auto& needsUpdate = dirty[key];
    auto& sheetRows = months[key];
    amounts.swap(saved);
    sheetRows.swap(rows);
    needsUpdate = false;
}

const Sheet& PayrollManager::sheet(const PayPeriod& period) const {
    auto it = months.find(period.key());
    if (it == months.end())
        throw ValidationException("SHEET", "Chưa có bảng lương. Hãy chạy 3.2 trước.");
    return it->second;
}

Money PayrollManager::total(const PayPeriod& period) const { return sum(sheet(period)); }

bool PayrollManager::stale(const PayPeriod& period) const {
    auto it = dirty.find(period.key());
    return it != dirty.end() && it->second;
}

bool PayrollManager::hasHistory(const Text& id) const {
    for (const auto& entry : individual) if (contains(entry.second, id)) return true;
    for (const auto& entry : months) if (contains(entry.second, id)) return true;
    for (const auto& entry : revenue) if (entry.second.count(id)) return true;
    return false;
}

void PayrollManager::flag(const PayPeriod& period) {
    if (months.count(period.key())) dirty[period.key()] = true;
}

void PayrollManager::flagEmployee(const Text& id) {
    for (const auto& [key, rows] : months)
        if (contains(rows, id)) dirty[key] = true;
}

void PayrollManager::swap(PayrollManager& other) noexcept {
    individual.swap(other.individual);
    months.swap(other.months);
    revenue.swap(other.revenue);
    dirty.swap(other.dirty);
}
} // namespace hr
