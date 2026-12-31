#pragma once

// D3-11 • Huy
// Nhận lệnh và hiển thị kết quả. Chuyển yêu cầu cho HRPaySystem xử lý.

#include "../common/Types.h"
#include "../attendance/PayPeriod.h"

namespace hr {

class HRPaySystem;

class ConsoleMenu {
private:
    HRPaySystem& app;

    // Minh Luân • D3-06 • EmployeeMenu.cpp
    void employees();

    // Huy • D3-07 • AttendanceMenu.cpp
    void attendance();

    // Leader • D3-09 • PayrollMenu.cpp
    void payroll();

    // Thiên • D3-03 • SalesInput.cpp
    Sales askSales(const PayPeriod& period, const Text& id);

public:
    explicit ConsoleMenu(HRPaySystem& system);

    // Huy • D3-11 • ConsoleMenu.cpp
    void run();
    void runInteractive();
};

} // namespace hr
