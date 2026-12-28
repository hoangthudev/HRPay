#pragma once

// D3-02 • Huy
// Ngày chấm công hợp lệ, không ở tương lai. iso() trả về YYYY-MM-DD.

#include "PayPeriod.h"

namespace hr {

class WorkDate {
private:
    int day, month, year;

public:
    WorkDate(int d, int m, int y);
    Text iso() const;
    PayPeriod period() const;
};

} // namespace hr
