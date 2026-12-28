#pragma once

// D3-03 • Thiên
// Dữ liệu một lần tính lương. Phân biệt chưa nhập doanh số với doanh số bằng 0.

#include "../attendance/PayPeriod.h"

namespace hr {

class SalaryInput {
private:
    double totalHours;
    int standard;
    Money salesAmount;
    bool hasSalesAmount;

public:
    SalaryInput(double hours, const PayPeriod& p);
    SalaryInput(double hours, const PayPeriod& p, Money amount);
    double getTotalHours() const;
    int getStandardHours() const;
    double ratio() const;
    bool hasSales() const;

    // Báo DS1 nếu chưa có doanh số.
    Money getSalesAmount() const;
};

} // namespace hr
