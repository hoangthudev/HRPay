#ifndef HRPAY_ATTENDANCE_WORKDATE_H
#define HRPAY_ATTENDANCE_WORKDATE_H

// D3-02 • Huy
// Ngày chấm công hợp lệ, không ở tương lai. iso() trả về YYYY-MM-DD.

#include "attendance/PayPeriod.h"

namespace hr {

class WorkDate {
private:
    int day, month, year;

public:
    WorkDate(int day, int month, int year);
    bool operator==(const WorkDate& other) const;
    bool belongsTo(const PayPeriod& period) const;
    int dayOfMonth() const;
    Text iso() const;
    PayPeriod period() const;
};

} // namespace hr

#endif
