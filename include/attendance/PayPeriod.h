#ifndef HRPAY_ATTENDANCE_PAYPERIOD_H
#define HRPAY_ATTENDANCE_PAYPERIOD_H

// D3-02 • Huy
// Kỳ lương theo tháng và năm. key() trả về YYYY-MM.

#include "common/Types.h"

namespace hr {

class PayPeriod {
private:
    int month, year;

public:
    PayPeriod(int month, int year);
    int getMonth() const;
    int getYear() const;
    Text key() const;
    int standardHours() const;
};

} // namespace hr

#endif
