#ifndef HRPAY_EMPLOYEE_EMPLOYEE_H
#define HRPAY_EMPLOYEE_EMPLOYEE_H

#include "payroll/SalaryInput.h"
#include "payroll/SalaryUpdateInput.h"
#include "common/ValidationException.h"

namespace hr
{

    class Employee
    {
    private:
        Text employeeId, fullName, citizenId, phoneNumber;
        EmploymentStatus status;

    protected:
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

        // Trả tiền chưa làm tròn. Mỗi lớp con định nghĩa công thức riêng.
        virtual double calculateSalary(const SalaryInput &input) const = 0;
        virtual Text getTypeName() const = 0;

        // Chỉ Sales trả về true.
        virtual bool needsSalesAmount() const;
        virtual SalaryUpdateInput getSalaryInfo() const = 0;
        virtual void validateSalaryInfo(const SalaryUpdateInput &cfg) const = 0;
        virtual void updateSalaryInfo(const SalaryUpdateInput &cfg) = 0;
    };

} // namespace hr

#endif
