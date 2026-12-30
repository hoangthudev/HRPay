#ifndef HRPAY_EMPLOYEE_EMPLOYEE_H
#define HRPAY_EMPLOYEE_EMPLOYEE_H

#include "payroll/SalaryInput.h"
#include "payroll/SalaryUpdateInput.h"
#include "common/ValidationException.h"

namespace hr
{

    // [x] D3-01 Employee giữ dữ liệu chung. Các hàm có = 0 buộc lớp con cụ thể tự cài đặt.
    class Employee
    {
    private:
        Text employeeId, fullName, citizenId, phoneNumber;
        EmploymentStatus status;

    protected:
        // [x] D3-01 Constructor đặt trong protected để lớp con khởi tạo phần hồ sơ chung.
        Employee(
            const Text &id,
            const Text &name,
            const Text &cid,
            const Text &phone,
            EmploymentStatus state);

        // Chặn cập nhật nếu hồ sơ đã nghỉ, vẫn cho tính kỳ cũ có công.
        void ensureActive() const;

    public:
        virtual ~Employee() noexcept;
        // [x] D3-01 Hai khai báo = delete chặn tạo bản sao và gán đè một nhân viên bằng nhân viên khác.
        Employee(const Employee &employee) = delete;
        Employee &operator=(const Employee &) = delete;
        const Text &getEmployeeId() const;
        const Text &getFullName() const;
        const Text &getCitizenId() const;
        const Text &getPhoneNumber() const;
        EmploymentStatus getStatus() const;
        bool isActive() const;
        void markAsResigned();
        void validatePersonalInfo(const Text &name, const Text &cid, const Text &phone) const;
        void updatePersonalInfo(const Text &name, const Text &cid, const Text &phone);

        // [x] D3-01 calculateSalary dùng công thức của lớp con và trả số tiền chưa làm tròn.
        virtual double calculateSalary(const SalaryInput &input) const = 0;
        // [x] D3-01 getTypeName cho biết loại nhân viên khi gọi qua tham chiếu Employee.
        virtual Text getTypeName() const = 0;

        // Chỉ Sales trả về true.
        virtual bool needsSalesAmount() const;
        // [x] D3-01 getSalaryInfo lấy cấu hình lương hiện tại của từng loại nhân viên.
        virtual SalaryUpdateInput getSalaryInfo() const = 0;
        // [x] D3-01 validateSalaryInfo kiểm tra cấu hình đề xuất trước khi lưu.
        virtual void validateSalaryInfo(const SalaryUpdateInput &cfg) const = 0;
        // [x] D3-01 updateSalaryInfo áp dụng cấu hình lương mới theo quy tắc của lớp con.
        virtual void updateSalaryInfo(const SalaryUpdateInput &cfg) = 0;
    };

} // namespace hr

#endif
