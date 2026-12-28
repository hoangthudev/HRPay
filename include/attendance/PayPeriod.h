#pragma once

// D3-02 • Huy
// Kỳ lương theo tháng và năm. key() trả về YYYY-MM.

#include "../common/Types.h"

namespace hr {

class PayPeriod {
private:
    int month, year;

public:
    PayPeriod(int m, int y);
    int getMonth() const;
    int getYear() const;
    Text key() const;
    int standardHours() const;
};

} // namespace hr
