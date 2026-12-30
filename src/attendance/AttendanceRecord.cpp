#include "attendance/AttendanceRecord.h"

#include "common/ValidationException.h"

#include <cmath>

namespace hr {

// Dùng chung cho lúc tạo mới và lúc sửa, để hai nơi có cùng một quy tắc.
void AttendanceRecord::validateHours(double hours) {
    if (!std::isfinite(hours)) {
        throw ValidationException("SG2", "Số giờ phải là một con số.");
    }
    if (hours <= 0) {
        throw ValidationException("SG3", "Số giờ phải lớn hơn 0.");
    }
    if (hours > 24) {
        throw ValidationException("SG4", "Một ngày không quá 24 giờ.");
    }
}

AttendanceRecord::AttendanceRecord(const Text& id, const WorkDate& date, double hours, bool deleted)
    : id(id), date(date), hours(hours), deleted(deleted) {
    validateHours(hours);
}

const Text& AttendanceRecord::employee() const {
    return id;
}

const WorkDate& AttendanceRecord::when() const {
    return date;
}

double AttendanceRecord::value() const {
    return hours;
}

bool AttendanceRecord::isDeleted() const {
    return deleted;
}

void AttendanceRecord::revise(double h) {
    if (deleted) {
        throw ValidationException("ROW", "Dòng công này đã bị xóa.");
    }
    validateHours(h); // Ném lỗi ở đây thì dòng dưới không chạy, giờ cũ còn nguyên.
    hours = h;
}

void AttendanceRecord::markDeleted() {
    deleted = true;
}

} // namespace hr
