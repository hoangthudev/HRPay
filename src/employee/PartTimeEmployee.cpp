#include "employee/PartTimeEmployee.h"

#include "common/ValidationException.h"

#include <cmath>

namespace hr {
namespace {

// Khôi phục hồ sơ đã nghỉ vẫn cần kiểm tra đơn giá, nhưng không yêu cầu Active.
Money validatedHourlyRate(const SalaryUpdateInput& cfg) {
    if (cfg.hasBaseSalary || cfg.hasAllowance || cfg.hasCommissionRate) {
        throw ValidationException("E_SALARY_FIELDS", "Nhân viên Part-time chỉ có đơn giá giờ.");
    }
    if (!cfg.hasHourlyRate) {
        throw ValidationException("DG1", "Đơn giá giờ không được trống.");
    }
    if (cfg.hourlyRate <= 0) {
        throw ValidationException("DG3", "Đơn giá giờ phải lớn hơn 0.");
    }
    return cfg.hourlyRate;
}

} // namespace

PartTimeEmployee::PartTimeEmployee(
    const Text& id,
    const Text& name,
    const Text& cid,
    const Text& phone,
    const SalaryUpdateInput& cfg,
    EmploymentStatus state)
    : Employee(id, name, cid, phone, state),
      hourlyRate(validatedHourlyRate(cfg)) {}

// Lương = đơn giá x toàn bộ giờ thực tế, không giới hạn ở giờ chuẩn.
// Không làm tròn ở đây, PayrollManager làm tròn một lần.
double PartTimeEmployee::calculateSalary(const SalaryInput& input) const {
    const double hours = input.getTotalHours();
    if (!std::isfinite(hours) || hours <= 0.0) {
        throw ValidationException("E_PAY_HOURS", "Số giờ làm việc phải lớn hơn 0.");
    }
    const double salary = static_cast<double>(hourlyRate) * hours;
    if (!std::isfinite(salary)) {
        throw ValidationException("E_PAY_RANGE", "Tiền công vượt phạm vi tính toán.");
    }
    return salary;
}

Text PartTimeEmployee::getTypeName() const {
    return "Part-time";
}

SalaryUpdateInput PartTimeEmployee::getSalaryInfo() const {
    SalaryUpdateInput info;
    info.hourlyRate = hourlyRate;
    info.hasHourlyRate = true;
    return info;
}

void PartTimeEmployee::validateSalaryInfo(const SalaryUpdateInput& cfg) const {
    ensureActive();
    validatedHourlyRate(cfg);
}

void PartTimeEmployee::updateSalaryInfo(const SalaryUpdateInput& cfg) {
    validateSalaryInfo(cfg); // Sai thì dừng ở đây, đơn giá cũ còn nguyên.
    hourlyRate = cfg.hourlyRate;
}

} // namespace hr
