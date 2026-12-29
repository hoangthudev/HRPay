#include "attendance/PayPeriod.h"
#include "common/ValidationException.h"
#include "employee/Employee.h"

#include <iomanip>
#include <sstream>

namespace hr {

namespace {

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    static const int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return kDays[month - 1];
}

// 0 = Chủ nhật, 1 = Thứ hai, ..., 6 = Thứ bảy (thuật toán Sakamoto).
int dayOfWeek(int year, int month, int day) {
    static const int kOffset[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3) {
        year -= 1;
    }
    return (year + year / 4 - year / 100 + year / 400 + kOffset[month - 1] + day) % 7;
}

} // namespace

ValidationException::ValidationException(const Text& code, const Text& message)
    : std::runtime_error(message), errorCode(code) {}

const Text& ValidationException::getErrorCode() const {
    return errorCode;
}

PayPeriod::PayPeriod(int m, int y) : month(m), year(y) {
    if (m < 1 || m > 12 || y < 1900) {
        throw ValidationException("KL2", "Kỳ lương không hợp lệ.");
    }
}

int PayPeriod::getMonth() const {
    return month;
}

int PayPeriod::getYear() const {
    return year;
}

Text PayPeriod::key() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << '-' << std::setw(2) << month;
    return oss.str();
}

int PayPeriod::standardHours() const {
    const int days = daysInMonth(month, year);
    int workingDays = 0;
    for (int d = 1; d <= days; ++d) {
        if (dayOfWeek(year, month, d) != 0) {
            ++workingDays;
        }
    }
    return workingDays * 8;
}

Employee::Employee(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    EmploymentStatus state)
    : employeeId(id),
      fullName(name),
      citizenId(cid),
      phoneNumber(phone),
      status(state) {}

Employee::~Employee() noexcept = default;

void Employee::ensureActive() const {
    if (status != EmploymentStatus::Active) {
        throw ValidationException("MA5", "Hồ sơ nhân viên đã nghỉ việc.");
    }
}

const Text& Employee::getEmployeeId() const {
    return employeeId;
}

const Text& Employee::getFullName() const {
    return fullName;
}

const Text& Employee::getCitizenId() const {
    return citizenId;
}

const Text& Employee::getPhoneNumber() const {
    return phoneNumber;
}

EmploymentStatus Employee::getStatus() const {
    return status;
}

bool Employee::isActive() const {
    return status == EmploymentStatus::Active;
}

void Employee::markAsResigned() {
    status = EmploymentStatus::Resigned;
}

bool Employee::needsSalesAmount() const {
    return false;
}

} // namespace hr
