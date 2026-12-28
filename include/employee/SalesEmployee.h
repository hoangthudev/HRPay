#pragma once

// D3-03 • Thiên
// Nhân viên kinh doanh. Tỷ lệ 5 nghĩa là 5%. Doanh số lấy từ từng kỳ lương.

#include "Employee.h"

namespace hr {

class SalesEmployee final : public Employee {
private:
    Money baseSalary;
    double commissionRate;

public:
    SalesEmployee(
        const Text& id,
        const Text& name,
        const Text& cid,
        const Text& phone,
        const SalaryUpdateInput& cfg,
        EmploymentStatus state = EmploymentStatus::Active);
    double calculateSalary(const SalaryInput& input) const override;
    Text getTypeName() const override;
    bool needsSalesAmount() const override;
    SalaryUpdateInput getSalaryInfo() const override;
    void validateSalaryInfo(const SalaryUpdateInput& cfg) const override;
    void updateSalaryInfo(const SalaryUpdateInput& cfg) override;
};

} // namespace hr
