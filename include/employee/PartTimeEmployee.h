#ifndef HRPAY_EMPLOYEE_PART_TIME_EMPLOYEE_H
#define HRPAY_EMPLOYEE_PART_TIME_EMPLOYEE_H

// D3-04 • Huy
// Tính lương theo toàn bộ giờ thực tế, kể cả giờ lẻ và giờ vượt chuẩn.

#include "employee/Employee.h"

namespace hr {

class PartTimeEmployee final : public Employee {
private:
    Money hourlyRate;

public:
    PartTimeEmployee(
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
