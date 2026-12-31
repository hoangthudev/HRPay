#include "employee/SalesEmployee.h"

#include <cmath>

namespace hr {

namespace {

void validateSalesSalaryFields(const SalaryUpdateInput& cfg) {
    if (cfg.hasAllowance || cfg.hasHourlyRate) {
        throw ValidationException(
            "E_SALARY_FIELDS",
            "Nhân viên kinh doanh chỉ được cấu hình lương cơ bản và tỷ lệ hoa hồng.");
    }
    if (!cfg.hasBaseSalary) {
        throw ValidationException("LC1", "Thiếu lương cơ bản.");
    }
    if (!cfg.hasCommissionRate) {
        throw ValidationException("HH1", "Thiếu tỷ lệ hoa hồng.");
    }
    if (cfg.baseSalary <= 0) {
        throw ValidationException("LC3", "Lương cơ bản phải lớn hơn 0.");
    }
    if (!std::isfinite(cfg.commissionRate) ||
        cfg.commissionRate < 0.0 ||
        cfg.commissionRate > 100.0) {
        throw ValidationException(
            "HH3",
            "Tỷ lệ hoa hồng phải nằm trong khoảng từ 0 đến 100.");
    }
}

} // namespace

SalesEmployee::SalesEmployee(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const SalaryUpdateInput& cfg,
    EmploymentStatus state)
    : Employee(id, name, cid, phone, state),
      baseSalary(0),
      commissionRate(0.0) {
    validateSalesSalaryFields(cfg);
    baseSalary = cfg.baseSalary;
    commissionRate = cfg.commissionRate;
}

double SalesEmployee::calculateSalary(const SalaryInput& input) const {
    if (!std::isfinite(input.getTotalHours()) || input.getTotalHours() <= 0.0) {
        throw ValidationException("E_PAY_HOURS", "Số giờ làm việc phải lớn hơn 0.");
    }
    const Money sales = input.getSalesAmount();
    // BR-03: Có giờ công thì Sales hưởng đủ lương cơ bản của kỳ.
    return static_cast<double>(baseSalary) +
           static_cast<double>(sales) * commissionRate / 100.0;
}

Text SalesEmployee::getTypeName() const {
    return "Sales";
}

bool SalesEmployee::needsSalesAmount() const {
    return true;
}

SalaryUpdateInput SalesEmployee::getSalaryInfo() const {
    SalaryUpdateInput info;
    info.baseSalary = baseSalary;
    info.commissionRate = commissionRate;
    info.hasBaseSalary = true;
    info.hasCommissionRate = true;
    return info;
}

void SalesEmployee::validateSalaryInfo(const SalaryUpdateInput& cfg) const {
    ensureActive();
    validateSalesSalaryFields(cfg);
}

void SalesEmployee::updateSalaryInfo(const SalaryUpdateInput& cfg) {
    validateSalaryInfo(cfg);
    baseSalary = cfg.baseSalary;
    commissionRate = cfg.commissionRate;
}

} // namespace hr
