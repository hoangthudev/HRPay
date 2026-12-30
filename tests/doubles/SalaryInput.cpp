// BẢN TẠM của Huy để chạy test khi chưa có bản thật. Không phải bản nộp.
// tests/run-huy.sh tự bỏ tệp này khi bản thật có trong src/.

#include "payroll/SalaryInput.h"

namespace hr {

SalaryInput::SalaryInput(double hours, const PayPeriod& p)
    : totalHours(hours), standard(p.standardHours()), salesAmount(0), hasSalesAmount(false) {}
double SalaryInput::getTotalHours() const { return totalHours; }

} // namespace hr
