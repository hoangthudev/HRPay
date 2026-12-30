#ifndef HRPAY_ATTENDANCE_ATTENDANCEMANAGER_H
#define HRPAY_ATTENDANCE_ATTENDANCEMANAGER_H

// D3-07 • Huy
// Mỗi mã chỉ có một dòng công còn hiệu lực trong một ngày. Người đã nghỉ chỉ được tra cứu.

#include "attendance/AttendanceRecord.h"
#include "employee/EmployeeManager.h"

namespace hr {

class AttendanceManager {
private:
    Logs records;

public:
    void add(
        const EmployeeManager& employees,
        const Text& id,
        const WorkDate& date,
        double h);
    void revise(
        const EmployeeManager& employees,
        const Text& id,
        const WorkDate& date,
        double h);
    void erase(const EmployeeManager& employees, const Text& id, const WorkDate& date);
    Logs history(const Text& id, const PayPeriod& period) const;
    double total(const Text& id, const PayPeriod& period) const;
    bool hasHistory(const Text& id) const;

    // Chuyển dữ liệu của lớp quản lý sang Image để lưu.
    void dump(Image& image) const;

    // Nạp vào bản tạm, kiểm tra liên kết trước khi dùng.
    void restore(const Image& image, const EmployeeManager& employees);
    void swap(AttendanceManager& other) noexcept;
};

} // namespace hr

#endif
