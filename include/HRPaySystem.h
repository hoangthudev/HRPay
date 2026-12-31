#ifndef HRPAY_SYSTEM_H
#define HRPAY_SYSTEM_H

// D3-10 • Minh Luân
// Điều phối các lớp quản lý, lưu trữ và xuất báo cáo. Chỉ đổi dữ liệu sau khi lưu thành công.

#include <functional>
#include "payroll/PayrollManager.h"
#include "storage/SQLiteDataStore.h"
#include "payroll/PayrollCsvExporter.h"

namespace hr {

class HRPaySystem {
private:
    EmployeeManager people;
    AttendanceManager time;
    PayrollManager pay;
    SQLiteDataStore store;
    PayrollCsvExporter csv;
    // Ảnh SQLite của lần nạp hoặc ghi thành công gần nhất.
    Image baseline;

    using Change = std::function<void(EmployeeManager&, AttendanceManager&, PayrollManager&)>;
    void update(const Change& change);

    // Tạo bản tạm để thay đổi dữ liệu.
    void stage(
        EmployeeManager& employees,
        AttendanceManager& attendance,
        PayrollManager& payroll) const;

    // Ghi bản tạm xuống SQLite trước khi đổi dữ liệu đang dùng.
    void commit(
        EmployeeManager& employees,
        AttendanceManager& attendance,
        PayrollManager& payroll);

public:
    explicit HRPaySystem(const Text& path);
    void load();
    void close();
    void add(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const Text& type,
        const SalaryUpdateInput& cfg);
    Ids list() const;
    Ids search(const Text& field, const Text& value) const;

    // Tham chiếu chỉ đọc. Tra lại theo mã sau khi thay danh sách.
    const Employee& get(const Text& id) const;
    void edit(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const SalaryUpdateInput* cfg);
    bool hasHistory(const Text& id) const;

    // Có lịch sử thì chuyển sang đã nghỉ. Chỉ xóa hẳn khi chưa có lịch sử.
    void removeOrResign(const Text& id);
    void log(const Text& id, const WorkDate& date, double hours);
    void revise(const Text& id, const WorkDate& date, double hours);
    void erase(const Text& id, const WorkDate& date);
    Logs history(const Text& id, const PayPeriod& period) const;
    double hours(const Text& id, const PayPeriod& period) const;
    Ids requiredSales(const PayPeriod& period, const Text& id) const;
    Sales savedSales(const PayPeriod& period) const;

    // 3.1 • Lưu kết quả cá nhân, không thay bảng tháng.
    PayrollRecord runOne(const PayPeriod& period, const Text& id, const Sales& sales);

    // 3.2 • Lập bảng cho cả kỳ. Chỉ bỏ cảnh báo sau khi lập lại thành công.
    void runMonth(const PayPeriod& period, const Sales& sales);

    // 3.3 • Đọc bảng đã lập bằng 3.2.
    const Sheet& sheet(const PayPeriod& period) const;
    Money total(const PayPeriod& period) const;
    bool stale(const PayPeriod& period) const;

    // 3.4 • Xuất bảng hiện có, không tính lại.
    void exportMonth(const PayPeriod& period, const Text& folder) const;
};

} // namespace hr

#endif
