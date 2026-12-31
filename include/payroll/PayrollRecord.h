#ifndef HRPAY_PAYROLL_PAYROLL_RECORD_H
#define HRPAY_PAYROLL_PAYROLL_RECORD_H

// D3-08 • Thiên
// Giữ thông tin và kết quả tại thời điểm tính, độc lập với thay đổi hồ sơ sau này.

#include "payroll/SalaryInput.h"
#include "payroll/SalaryUpdateInput.h"

namespace hr {

class PayrollRecord {
private:
    Text id, name, type;
    PayPeriod period;
    SalaryInput input;
    SalaryUpdateInput config;
    Money amount;
    Text rule;

public:
    PayrollRecord(
        const Text& id,
        const Text& name,
        const Text& type,
        const PayPeriod& period,
        const SalaryInput& input,
        const SalaryUpdateInput& cfg,
        Money amount,
        const Text& rule);
    const Text& employee() const;
    const Text& getName() const;
    const Text& getTypeName() const;
    const PayPeriod& getPeriod() const;
    const SalaryInput& getInput() const;
    SalaryUpdateInput getSalaryInfo() const;
    Money pay() const;
    const Text& getRule() const;
};
using Sheet = std::vector<PayrollRecord>;

} // namespace hr

#endif
