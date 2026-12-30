#ifndef HRPAY_EMPLOYEE_FULL_TIME_EMPLOYEE_H
#define HRPAY_EMPLOYEE_FULL_TIME_EMPLOYEE_H

// D3-05 • Minh Luân
// Tính lương nhân viên toàn thời gian theo mức lương cơ bản và phụ cấp.

#include "employee/Employee.h"

namespace hr {

class FullTimeEmployee final : public Employee {
private:
    Money baseSalary, allowance;

public:
    FullTimeEmployee(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const SalaryUpdateInput& cfg,
        EmploymentStatus state = EmploymentStatus::Active);
    double calculateSalary(const SalaryInput& input) const override;
    Text getTypeName() const override;
    SalaryUpdateInput getSalaryInfo() const override;
    void validateSalaryInfo(const SalaryUpdateInput& cfg) const override;
    void updateSalaryInfo(const SalaryUpdateInput& cfg) override;
};

} // namespace hr

#endif
