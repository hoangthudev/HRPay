#include "payroll/SalaryInput.h"

#include "common/ValidationException.h"

#include <algorithm>
#include <cmath>

namespace hr {

SalaryInput::SalaryInput(double hours, const PayPeriod& p)
    : totalHours(hours),
      standard(p.standardHours()),
      salesAmount(0),
      hasSalesAmount(false) {
    if (!std::isfinite(hours) || hours < 0.0) {
        throw ValidationException("E_PAY_HOURS", "Số giờ làm việc không hợp lệ.");
    }
}

SalaryInput::SalaryInput(double hours, const PayPeriod& p, Money amount)
    : SalaryInput(hours, p) {
    if (amount < 0) {
        throw ValidationException("DS3", "Doanh số không được âm.");
    }
    salesAmount = amount;
    hasSalesAmount = true;
}

double SalaryInput::getTotalHours() const {
    return totalHours;
}

int SalaryInput::getStandardHours() const {
    return standard;
}

double SalaryInput::ratio() const {
    return std::min(1.0, totalHours / static_cast<double>(standard));
}

bool SalaryInput::hasSales() const {
    return hasSalesAmount;
}

Money SalaryInput::getSalesAmount() const {
    if (!hasSalesAmount) {
        throw ValidationException("DS1", "Chưa có doanh số cho kỳ lương này.");
    }
    return salesAmount;
}

} // namespace hr
