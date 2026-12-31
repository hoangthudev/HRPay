#include "payroll/PayrollRecord.h"
#include "common/ValidationException.h"

#include <cmath>

namespace hr {
namespace {

bool matchesType(const Text& type, const SalaryUpdateInput& cfg, bool hasSales) {
    if (type == "Part-time") {
        return !hasSales && cfg.hasHourlyRate && cfg.hourlyRate > 0 &&
               !cfg.hasBaseSalary && !cfg.hasAllowance && !cfg.hasCommissionRate;
    }
    if (!cfg.hasBaseSalary || cfg.baseSalary <= 0 || cfg.hasHourlyRate) return false;
    if (type == "Full-time") {
        return !hasSales && cfg.hasAllowance && cfg.allowance >= 0 && !cfg.hasCommissionRate;
    }
    return type == "Sales" && hasSales && !cfg.hasAllowance && cfg.hasCommissionRate &&
           std::isfinite(cfg.commissionRate) && cfg.commissionRate >= 0 && cfg.commissionRate <= 100;
}

} // namespace

PayrollRecord::PayrollRecord(const Text& code, const Text& fullName, const Text& kind,
                             const PayPeriod& month, const SalaryInput& data,
                             const SalaryUpdateInput& cfg, Money paid, const Text& version)
    : id(code), name(fullName), type(kind), period(month), input(data),
      config(cfg), amount(paid), rule(version) {
    // Giữ số tiền do PayrollManager cung cấp, không tính lại theo hồ sơ hiện tại.
    if (id.size() != 5 || id.compare(0, 2, "NV") != 0 ||
        id.find_first_not_of("0123456789", 2) != Text::npos ||
        name.find_first_not_of(" \t\r\n") == Text::npos ||
        rule.find_first_not_of(" \t\r\n") == Text::npos ||
        amount < 0 || input.getTotalHours() <= 0 ||
        input.getStandardHours() != period.standardHours() ||
        !matchesType(type, config, input.hasSales())) {
        throw ValidationException("E_PAY_DATA", "Bản ghi lương không hợp lệ.");
    }
}

const Text& PayrollRecord::employee() const { return id; }
const Text& PayrollRecord::getName() const { return name; }
const Text& PayrollRecord::getTypeName() const { return type; }
const PayPeriod& PayrollRecord::getPeriod() const { return period; }
const SalaryInput& PayrollRecord::getInput() const { return input; }
SalaryUpdateInput PayrollRecord::getSalaryInfo() const { return config; }
Money PayrollRecord::pay() const { return amount; }
const Text& PayrollRecord::getRule() const { return rule; }

} // namespace hr
