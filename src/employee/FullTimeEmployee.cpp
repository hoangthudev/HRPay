#include "employee/FullTimeEmployee.h"

#include <cmath>

namespace hr {
namespace {

void validateFullTimeConfig(const SalaryUpdateInput& cfg) {
    if (!cfg.hasBaseSalary) {
        throw ValidationException("LC1", "Lương cơ bản không được để trống.");
    }
    if (!cfg.hasAllowance) {
        throw ValidationException("PC1", "Hãy nhập phụ cấp, không có thì nhập 0.");
    }
    if (cfg.hasHourlyRate || cfg.hasCommissionRate) {
        throw ValidationException("E_SALARY_FIELDS", "Cấu hình lương không phù hợp với nhân viên Full-time.");
    }
    if (cfg.baseSalary <= 0) {
        throw ValidationException("LC3", "Lương cơ bản phải lớn hơn 0.");
    }
    if (cfg.allowance < 0) {
        throw ValidationException("PC3", "Phụ cấp không được âm.");
    }
}

} // namespace

FullTimeEmployee::FullTimeEmployee(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const SalaryUpdateInput& cfg,
    EmploymentStatus state)
    : Employee(id, name, cid, phone, state),
      baseSalary(0),
      allowance(0) {
    validateFullTimeConfig(cfg);
    baseSalary = cfg.baseSalary;
    allowance = cfg.allowance;
}

double FullTimeEmployee::calculateSalary(const SalaryInput& input) const {
    const double hours = input.getTotalHours();
    if (!std::isfinite(hours) || hours <= 0.0) {
        throw ValidationException("E_PAY_HOURS", "Tổng giờ làm để tính lương phải lớn hơn 0.");
    }
    // Tính theo tỷ lệ giờ làm thực tế trên giờ chuẩn kỳ lương (trần 1.0 theo SalaryInput::ratio()).
    return (static_cast<double>(baseSalary) + static_cast<double>(allowance)) * input.ratio();
}

Text FullTimeEmployee::getTypeName() const {
    return "Full-time";
}

SalaryUpdateInput FullTimeEmployee::getSalaryInfo() const {
    SalaryUpdateInput out;
    out.baseSalary = baseSalary;
    out.allowance = allowance;
    out.hasBaseSalary = true;
    out.hasAllowance = true;
    return out;
}

void FullTimeEmployee::validateSalaryInfo(const SalaryUpdateInput& cfg) const {
    ensureActive();
    validateFullTimeConfig(cfg);
}

void FullTimeEmployee::updateSalaryInfo(const SalaryUpdateInput& cfg) {
    validateSalaryInfo(cfg);
    baseSalary = cfg.baseSalary;
    allowance = cfg.allowance;
}

} // namespace hr
