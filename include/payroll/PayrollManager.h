#ifndef HRPAY_PAYROLL_PAYROLL_MANAGER_H
#define HRPAY_PAYROLL_PAYROLL_MANAGER_H

// D3-09 • Leader
// Tính lương qua Employee. Bỏ qua người không có giờ, làm tròn từng người trước khi cộng.

#include "attendance/AttendanceManager.h"
#include "payroll/PayrollRecord.h"

namespace hr {

class PayrollManager {
private:
    static constexpr const char* rule = "CAL1";
    std::map<Text, Sheet> individual, months;
    std::map<Text, Sales> revenue;
    std::map<Text, bool> dirty;
    PayrollRecord compute(
        const Employee& employee,
        const PayPeriod& period,
        double hours,
        const Sales& sales) const;

public:
    Ids requiredSales(
        const EmployeeManager& employees,
        const AttendanceManager& attendance,
        const PayPeriod& period,
        const Text& id) const;
    Sales savedSales(const PayPeriod& period) const;

    // 3.1 • Lưu kết quả cá nhân, không thay bảng tháng.
    PayrollRecord runOne(
        const EmployeeManager& employees,
        const AttendanceManager& attendance,
        const PayPeriod& period,
        const Text& id,
        const Sales& sales);

    // 3.2 • Lập bảng cho cả kỳ. Chỉ bỏ cảnh báo sau khi lập lại thành công.
    void runMonth(
        const EmployeeManager& employees,
        const AttendanceManager& attendance,
        const PayPeriod& period,
        const Sales& sales);

    // 3.3 • Đọc bảng đã lập bằng 3.2.
    const Sheet& sheet(const PayPeriod& period) const;
    Money total(const PayPeriod& period) const;
    bool stale(const PayPeriod& period) const;
    bool hasHistory(const Text& id) const;

    // Đánh dấu kỳ đã có bảng cần tính lại.
    void flag(const PayPeriod& period);
    void flagEmployee(const Text& id);

    // Chuyển dữ liệu của lớp quản lý sang Image để lưu.
    void dump(Image& image) const;

    // Nạp vào bản tạm, kiểm tra liên kết trước khi dùng.
    void restore(const Image& image, const EmployeeManager& employees);
    // Bảng không có cảnh báo phải khớp với nguồn công và cấu hình lương.
    void validateSheets(const EmployeeManager& employees, const AttendanceManager& attendance) const;
    void swap(PayrollManager& other) noexcept;
};

} // namespace hr
#endif
