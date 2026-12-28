#pragma once

// D3-07 • Huy
// Một dòng chấm công. Giờ phải lớn hơn 0 và tối đa 24. Dòng đã xóa không được cộng.

#include "WorkDate.h"

namespace hr {

class AttendanceRecord {
private:
    Text id;
    WorkDate date;
    double hours;
    bool deleted;

public:
    AttendanceRecord(const Text& id, const WorkDate& date, double hours, bool deleted = false);
    const Text& employee() const;
    const WorkDate& when() const;
    double value() const;
    bool isDeleted() const;
    void revise(double h);
    void markDeleted();
};
using Logs = std::vector<AttendanceRecord>;

} // namespace hr
