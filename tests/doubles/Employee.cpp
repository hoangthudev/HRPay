// BẢN TẠM của Huy để chạy test khi chưa có bản thật. Không phải bản nộp.
// tests/run-huy.sh tự bỏ tệp này khi bản thật có trong src/.

#include "employee/Employee.h"

namespace hr {

Employee::Employee(const Text& id, const Text& name, const Text& cid, const Text& phone,
                   EmploymentStatus state)
    : employeeId(id), fullName(name), citizenId(cid), phoneNumber(phone), status(state) {}
Employee::~Employee() noexcept = default;

void Employee::ensureActive() const {
    if (!isActive()) {
        throw ValidationException("MA5", "Nhân viên đã nghỉ việc.");
    }
}
const Text& Employee::getEmployeeId() const { return employeeId; }
const Text& Employee::getFullName() const { return fullName; }
bool Employee::isActive() const { return status == EmploymentStatus::Active; }
void Employee::markAsResigned() { status = EmploymentStatus::Resigned; }
bool Employee::needsSalesAmount() const { return false; }

} // namespace hr
