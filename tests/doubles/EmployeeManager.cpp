// BẢN TẠM của Huy để chạy test khi chưa có bản thật. Không phải bản nộp.
// tests/run-huy.sh tự bỏ tệp này khi bản thật có trong src/.

#include "employee/EmployeeManager.h"
#include "employee/PartTimeEmployee.h"

namespace hr {

// Bản tạm chỉ tạo nhân viên Part-time.
void EmployeeManager::add(const Text& id, const Text& name, const Text& cid, const Text& phone,
                          const Text&, const SalaryUpdateInput& cfg) {
    staff.push_back(std::make_unique<PartTimeEmployee>(id, name, cid, phone, cfg));
}

const Employee& EmployeeManager::get(const Text& id) const {
    for (const auto& e : staff) {
        if (e->getEmployeeId() == id) {
            return *e;
        }
    }
    throw ValidationException("MA4", "Không tìm thấy mã nhân viên này.");
}

Ids EmployeeManager::list() const {
    Ids ids;
    for (const auto& e : staff) {
        ids.push_back(e->getEmployeeId());
    }
    return ids;
}

// Bản tạm luôn chuyển sang đã nghỉ.
void EmployeeManager::removeOrResign(const Text& id, bool) {
    for (auto& e : staff) {
        if (e->getEmployeeId() == id) {
            e->markAsResigned();
        }
    }
}

} // namespace hr
