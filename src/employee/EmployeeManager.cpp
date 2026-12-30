#include "employee/EmployeeManager.h"
#include "employee/FullTimeEmployee.h"
#include "employee/PartTimeEmployee.h"
#include "employee/SalesEmployee.h"
#include "common/InputNormalizer.h"

#include <algorithm>
#include <iomanip>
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

Money parseRowMoney(const Text& s) {
    if (s.empty()) return 0;
    try {
        std::size_t pos = 0;
        const Money val = std::stoll(s, &pos);
        if (pos != s.size()) {
            throw ValidationException("E_STORAGE_ROW", "Giá trị tiền trong bảng employee không hợp lệ.");
        }
        return val;
    } catch (const ValidationException&) {
        throw;
    } catch (const std::exception&) {
        throw ValidationException("E_STORAGE_ROW", "Giá trị tiền trong bảng employee không hợp lệ.");
    }
}

double parseRowDouble(const Text& s) {
    if (s.empty()) return 0.0;
    try {
        std::size_t pos = 0;
        const double val = std::stod(s, &pos);
        if (pos != s.size()) {
            throw ValidationException("E_STORAGE_ROW", "Giá trị tỷ lệ trong bảng employee không hợp lệ.");
        }
        return val;
    } catch (const ValidationException&) {
        throw;
    } catch (const std::exception&) {
        throw ValidationException("E_STORAGE_ROW", "Giá trị tỷ lệ trong bảng employee không hợp lệ.");
    }
}

Text doubleToText(double v) {
    std::ostringstream oss;
    oss << std::setprecision(12) << v;
    return oss.str();
}

} // namespace

void EmployeeManager::add(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const Text& type,
    const SalaryUpdateInput& cfg) {
    // 1. Tạo đối tượng trước để xác thực toàn bộ dữ liệu Tầng 2 (YC1)
    auto emp = makeEmployee(id, name, cid, phone, type, cfg, EmploymentStatus::Active);

    // 2. Kiểm tra trùng lặp Tầng 3: Mã NV duy nhất toàn bộ; CCCD/SĐT chỉ chống trùng với người Active (hỗ trợ tái tuyển)
    for (const auto& existing : staff) {
        if (existing->getEmployeeId() == emp->getEmployeeId()) {
            throw ValidationException("MA3", "Mã nhân viên đã được dùng, hãy nhập mã khác.");
        }
        if (existing->isActive()) {
            if (existing->getCitizenId() == emp->getCitizenId()) {
                throw ValidationException("CC5", "CCCD này đã thuộc về một nhân viên đang làm việc.");
            }
            if (existing->getPhoneNumber() == emp->getPhoneNumber()) {
                throw ValidationException("DT6", "Số điện thoại này đã có nhân viên đang làm việc dùng.");
            }
        }
    }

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

    Ids out;
    for (const auto& emp : staff) {
        const Text idKey = InputNormalizer::key(emp->getEmployeeId());
        const Text nameKey = InputNormalizer::key(emp->getFullName());
        const Text typeKey = InputNormalizer::key(emp->getTypeName());

        bool matched = false;
        if (mode == "id" || mode == "ma" || mode == "code") {
            matched = (idKey.find(query) != Text::npos);
        } else if (mode == "name" || mode == "ten" || mode == "hoten") {
            matched = (nameKey.find(query) != Text::npos);
        } else if (mode == "type" || mode == "loai") {
            matched = (typeKey.find(query) != Text::npos);
        } else {
            matched = (idKey.find(query) != Text::npos) ||
                      (nameKey.find(query) != Text::npos) ||
                      (typeKey.find(query) != Text::npos);
        }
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

    for (const auto& other : staff) {
        if (other->getEmployeeId() == id || !other->isActive()) {
            continue;
        }
        if (other->getCitizenId() == cid) {
            throw ValidationException("CC5", "CCCD này đã thuộc về một nhân viên khác.");
        }
        if (other->getPhoneNumber() == phone) {
            throw ValidationException("DT6", "Số điện thoại này đã có nhân viên khác dùng.");
        }
    }

    target->updatePersonalInfo(name, cid, phone);
    if (cfg != nullptr) {
        target->updateSalaryInfo(*cfg);
    }
}

void EmployeeManager::removeOrResign(const Text& id, bool hasHistory) {
    for (auto it = staff.begin(); it != staff.end(); ++it) {
        if ((*it)->getEmployeeId() == id) {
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
            if (row.size() < 10) {
                throw ValidationException("E_STORAGE_ROW", "Dữ liệu bảng employee không đủ cột.");
            }
            const Text& id = row[0];
            const Text& fullName = row[1];
            const Text& cid = row[2];
            const Text& phone = row[3];
            const EmploymentStatus st = textToStatus(row[4]);
            const Text& type = row[5];

            SalaryUpdateInput cfg;
            if (!row[6].empty()) {
                cfg.baseSalary = parseRowMoney(row[6]);
                cfg.hasBaseSalary = true;
            }
            if (!row[7].empty()) {
                cfg.allowance = parseRowMoney(row[7]);
                cfg.hasAllowance = true;
            }
            if (!row[8].empty()) {
                cfg.hourlyRate = parseRowMoney(row[8]);
                cfg.hasHourlyRate = true;
            }
            if (!row[9].empty()) {
                cfg.commissionRate = parseRowDouble(row[9]);
                cfg.hasCommissionRate = true;
            }

            auto emp = makeEmployee(id, fullName, cid, phone, type, cfg, st);
            for (const auto& existing : temp.staff) {
                if (existing->getEmployeeId() == emp->getEmployeeId()) {
                    throw ValidationException("MA3", "Dữ liệu khôi phục bị trùng mã nhân viên.");
                }
                if (emp->isActive() && existing->isActive()) {
                    if (existing->getCitizenId() == emp->getCitizenId()) {
                        throw ValidationException("CC5", "Dữ liệu khôi phục bị trùng CCCD.");
                    }
                    if (existing->getPhoneNumber() == emp->getPhoneNumber()) {
                        throw ValidationException("DT6", "Dữ liệu khôi phục bị trùng số điện thoại.");
                    }
                }
            }
            temp.staff.push_back(std::move(emp));
        }
    }
    swap(temp);
}

void EmployeeManager::swap(EmployeeManager& other) noexcept {
    staff.swap(other.staff);
}

} // namespace hr
