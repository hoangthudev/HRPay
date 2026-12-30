#ifndef HRPAY_EMPLOYEE_EMPLOYEE_MANAGER_H
#define HRPAY_EMPLOYEE_EMPLOYEE_MANAGER_H

// D3-06 • Minh Luân
// Sở hữu danh sách nhân viên. Kiểm tra trùng mã, CCCD và điện thoại trong danh sách.

#include "employee/Employee.h"

namespace hr {

class EmployeeManager {
private:
    std::vector<std::unique_ptr<Employee>> staff;

    void checkUnique(const Text& id, const Text& cid, const Text& phone,
                     bool active, const Employee* editing = nullptr) const;

public:
    void add(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const Text& type,
        const SalaryUpdateInput& cfg);

    // Tham chiếu chỉ đọc. Tra lại theo mã sau khi thay danh sách.
    const Employee& get(const Text& id) const;
    Ids list() const;
    Ids search(const Text& field, const Text& value) const;
    void edit(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const SalaryUpdateInput* cfg);

    // Có lịch sử thì chuyển sang đã nghỉ. Chỉ xóa hẳn khi chưa có lịch sử.
    void removeOrResign(const Text& id, bool hasHistory);

    // Chuyển dữ liệu của lớp quản lý sang Image để lưu.
    void dump(Image& image) const;

    // Nạp vào bản tạm, kiểm tra liên kết trước khi dùng.
    void restore(const Image& image);
    void swap(EmployeeManager& other) noexcept;
};

} // namespace hr

#endif
