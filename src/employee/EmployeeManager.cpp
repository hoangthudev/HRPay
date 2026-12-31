#include "employee/EmployeeManager.h"
#include "employee/FullTimeEmployee.h"
#include "employee/PartTimeEmployee.h"
#include "employee/SalesEmployee.h"
#include "common/InputNormalizer.h"

#include <algorithm>
#include <charconv>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>

namespace hr {
namespace {

std::unique_ptr<Employee> makeEmployee(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const Text& type,
    const SalaryUpdateInput& cfg,
    EmploymentStatus state) {
    if (type == "Full-time") {
        return std::make_unique<FullTimeEmployee>(id, name, cid, phone, cfg, state);
    }
    if (type == "Part-time") {
        return std::make_unique<PartTimeEmployee>(id, name, cid, phone, cfg, state);
    }
    if (type == "Sales") {
        return std::make_unique<SalesEmployee>(id, name, cid, phone, cfg, state);
    }
    throw ValidationException("LN2", "Chỉ nhận Full-time, Part-time hoặc Sales.");
}

Text statusToText(EmploymentStatus st) {
    return (st == EmploymentStatus::Active) ? "Active" : "Resigned";
}

EmploymentStatus textToStatus(const Text& s) {
    if (s == "Active") return EmploymentStatus::Active;
    if (s == "Resigned") return EmploymentStatus::Resigned;
    throw ValidationException("E_STATUS", "Trạng thái nhân viên không hợp lệ.");
}

// Dữ liệu lưu trữ không phụ thuộc dấu thập phân theo vùng của máy.
Money parseMoney(const Text& text) {
    Money value{};
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw ValidationException("E_STORAGE_ROW", "Giá trị số trong bảng employee không hợp lệ.");
    }
    return value;
}

double parseRate(const Text& text) {
    double value{};
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw ValidationException("E_STORAGE_ROW", "Giá trị số trong bảng employee không hợp lệ.");
    }
    return value;
}

Text doubleToText(double v) {
    std::ostringstream oss;
    oss.imbue(std::locale::classic());
    oss << std::setprecision(std::numeric_limits<double>::max_digits10) << v;
    return oss.str();
}

} // namespace

void EmployeeManager::checkUnique(const Text& id, const Text& cid, const Text& phone,
                                  bool active, const Employee* editing) const {
    for (const auto& other : staff) {
        if (other.get() == editing) continue;
        if (other->getEmployeeId() == id) {
            throw ValidationException("MA3", "Mã nhân viên đã được dùng.");
        }
        const bool samePerson = other->getCitizenId() == cid;
        if (samePerson && active && other->isActive()) {
            throw ValidationException("CC5", "CCCD đã thuộc về nhân viên đang làm việc.");
        }
        // BR-04: số cũ chỉ được dùng lại cho cùng CCCD, kể cả khi nạp ngược thứ tự.
        if (!samePerson && other->getPhoneNumber() == phone) {
            throw ValidationException("DT6", "Số điện thoại đã thuộc về người khác.");
        }
    }
}

void EmployeeManager::add(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const Text& type,
    const SalaryUpdateInput& cfg) {
    auto emp = makeEmployee(id, name, cid, phone, type, cfg, EmploymentStatus::Active);

    checkUnique(id, cid, phone, emp->isActive());
    staff.push_back(std::move(emp));
}

const Employee& EmployeeManager::get(const Text& id) const {
    for (const auto& emp : staff) {
        if (emp->getEmployeeId() == id) {
            return *emp;
        }
    }
    throw ValidationException("MA4", "Không tìm thấy nhân viên " + id + ".");
}

Ids EmployeeManager::list() const {
    Ids out;
    out.reserve(staff.size());
    for (const auto& emp : staff) {
        out.push_back(emp->getEmployeeId());
    }
    std::sort(out.begin(), out.end());
    return out;
}

Ids EmployeeManager::search(const Text& field, const Text& value) const {
    const Text query = InputNormalizer::key(value); // Ném TK1 nếu rỗng
    const Text mode = field.empty() ? Text("all") : InputNormalizer::key(field);

    const bool byId = mode == "id" || mode == "ma" || mode == "code";
    const bool byName = mode == "name" || mode == "ten" || mode == "hoten" || mode == "ho ten";
    const bool byType = mode == "type" || mode == "loai";
    const bool all = mode == "all";
    const Text code = InputNormalizer::code(value);
    // Giữ các bí danh đã dùng trong MR1, không khớp một phần mã hay nhãn loại.
    Text typeKey = query;
    if (query == "part" || query == "parttime") typeKey = "part time";
    if (query == "full" || query == "fulltime") typeKey = "full time";
    if (query == "sale") typeKey = "sales";

    Ids out;
    for (const auto& emp : staff) {
        const bool matched =
            ((byId || all) && emp->getEmployeeId() == code) ||
            ((byName || all) && InputNormalizer::key(emp->getFullName()).find(query) != Text::npos) ||
            ((byType || all) && InputNormalizer::key(emp->getTypeName()) == typeKey);
        if (matched) {
            out.push_back(emp->getEmployeeId());
        }
    }

    if (out.empty()) {
        throw ValidationException("TK2", "Không tìm thấy nhân viên phù hợp.");
    }
    std::sort(out.begin(), out.end());
    return out;
}

void EmployeeManager::edit(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const SalaryUpdateInput* cfg) {
    Employee* target = nullptr;
    for (auto& emp : staff) {
        if (emp->getEmployeeId() == id) {
            target = emp.get();
            break;
        }
    }
    if (target == nullptr) {
        throw ValidationException("MA4", "Không tìm thấy nhân viên " + id + ".");
    }
    if (!target->isActive()) {
        throw ValidationException("MA5", "Nhân viên " + id + " đã nghỉ việc, không được cập nhật hồ sơ.");
    }

    // Kiểm tra toàn bộ trước khi áp dụng để không bị sửa nửa chừng (YC1)
    target->validatePersonalInfo(name, cid, phone);
    if (cfg != nullptr) {
        target->validateSalaryInfo(*cfg);
    }

    checkUnique(id, cid, phone, target->isActive(), target);
    target->updatePersonalInfo(name, cid, phone);
    if (cfg != nullptr) {
        target->updateSalaryInfo(*cfg);
    }
}

void EmployeeManager::removeOrResign(const Text& id, bool hasHistory) {
    for (auto it = staff.begin(); it != staff.end(); ++it) {
        if ((*it)->getEmployeeId() == id) {
            if (!(*it)->isActive()) {
                throw ValidationException("MA5", "Không thể xóa hồ sơ đã nghỉ việc.");
            }
            if (hasHistory) {
                (*it)->markAsResigned();
            } else {
                staff.erase(it);
            }
            return;
        }
    }
    throw ValidationException("MA4", "Không tìm thấy nhân viên " + id + ".");
}

void EmployeeManager::dump(Image& image) const {
    Rows rows;
    rows.reserve(staff.size());
    for (const auto& emp : staff) {
        const SalaryUpdateInput cfg = emp->getSalaryInfo();
        Row row;
        row.push_back(emp->getEmployeeId());
        row.push_back(emp->getFullName());
        row.push_back(emp->getCitizenId());
        row.push_back(emp->getPhoneNumber());
        row.push_back(statusToText(emp->getStatus()));
        row.push_back(emp->getTypeName());
        row.push_back(cfg.hasBaseSalary ? std::to_string(cfg.baseSalary) : "");
        row.push_back(cfg.hasAllowance ? std::to_string(cfg.allowance) : "");
        row.push_back(cfg.hasHourlyRate ? std::to_string(cfg.hourlyRate) : "");
        row.push_back(cfg.hasCommissionRate ? doubleToText(cfg.commissionRate) : "");
        rows.push_back(std::move(row));
    }
    image["employee"] = std::move(rows);
}

void EmployeeManager::restore(const Image& image) {
    EmployeeManager temp;
    const auto it = image.find("employee");
    if (it != image.end()) {
        for (const auto& row : it->second) {
            if (row.size() != 10) {
                throw ValidationException("E_STORAGE_ROW", "Dữ liệu bảng employee phải có đúng 10 cột.");
            }
            const Text& id = row[0];
            const Text& fullName = row[1];
            const Text& cid = row[2];
            const Text& phone = row[3];
            const EmploymentStatus st = textToStatus(row[4]);
            const Text& type = row[5];

            SalaryUpdateInput cfg;
            if (!row[6].empty()) {
                cfg.baseSalary = parseMoney(row[6]);
                cfg.hasBaseSalary = true;
            }
            if (!row[7].empty()) {
                cfg.allowance = parseMoney(row[7]);
                cfg.hasAllowance = true;
            }
            if (!row[8].empty()) {
                cfg.hourlyRate = parseMoney(row[8]);
                cfg.hasHourlyRate = true;
            }
            if (!row[9].empty()) {
                cfg.commissionRate = parseRate(row[9]);
                cfg.hasCommissionRate = true;
            }

            auto emp = makeEmployee(id, fullName, cid, phone, type, cfg, st);
            temp.checkUnique(id, cid, phone, emp->isActive());
            temp.staff.push_back(std::move(emp));
        }
    }
    swap(temp);
}

void EmployeeManager::swap(EmployeeManager& other) noexcept {
    staff.swap(other.staff);
}

} // namespace hr
