#include "employee/PartTimeEmployee.h"

#include <cmath>

// Part-time chỉ có đơn giá giờ. Dùng chung cho lúc tạo mới và lúc sửa.
static void checkHourlyRate(const hr::SalaryUpdateInput& cfg) {
    if (cfg.hasBaseSalary || cfg.hasAllowance || cfg.hasCommissionRate) {
        throw hr::ValidationException("E_SALARY_FIELDS", "Nhân viên Part-time chỉ có đơn giá giờ.");
    }
    if (!cfg.hasHourlyRate) {
        throw hr::ValidationException("DG1", "Đơn giá giờ không được trống.");
    }
    if (cfg.hourlyRate <= 0) {
        throw hr::ValidationException("DG3", "Đơn giá giờ phải lớn hơn 0.");
    }
}

namespace hr {

// Gọi constructor lớp cha trước để kiểm tra mã, tên, CCCD và điện thoại.
// Không gọi ensureActive() vì hồ sơ đã nghỉ vẫn phải nạp lại được.
PartTimeEmployee::PartTimeEmployee(const Text& id, const Text& name, const Text& cid,
                                   const Text& phone, const SalaryUpdateInput& cfg,
                                   EmploymentStatus state)
    : Employee(id, name, cid, phone, state), hourlyRate(cfg.hourlyRate) {
    checkHourlyRate(cfg);
}

// Lương = đơn giá x toàn bộ giờ thực tế, không giới hạn ở giờ chuẩn.
// Không làm tròn ở đây, PayrollManager làm tròn một lần.
double PartTimeEmployee::calculateSalary(const SalaryInput& input) const {
    double hours = input.getTotalHours();
    if (!std::isfinite(hours) || hours <= 0) {
        throw ValidationException("E_PAY_HOURS", "Số giờ làm việc phải lớn hơn 0.");
    }
    return static_cast<double>(hourlyRate) * hours;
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
    checkHourlyRate(cfg);
}

void PartTimeEmployee::updateSalaryInfo(const SalaryUpdateInput& cfg) {
    validateSalaryInfo(cfg); // Sai thì dừng ở đây, đơn giá cũ còn nguyên.
    hourlyRate = cfg.hourlyRate;
}

} // namespace hr
