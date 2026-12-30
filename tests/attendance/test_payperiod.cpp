// Chạy riêng bằng tests/run-d302.ps1 payperiod hoặc chạy chung bằng bash tests/run-huy.sh.

#include "../check.h"
#include "attendance/CalendarUtils.h"
#include "attendance/PayPeriod.h"

#include <iostream>

using hr::PayPeriod;

int main() {
    std::cout << "-- Giờ chuẩn --\n";
    check(PayPeriod(12, 2026).standardHours() == 216, "12/2026 có 216 giờ");
    check(PayPeriod(3, 2026).standardHours() == 208, "03/2026 có 208 giờ");
    check(PayPeriod(2, 2026).standardHours() == 192, "02/2026 có 192 giờ");
    check(PayPeriod(2, 2024).standardHours() == 200, "02/2024 nhuận, có 200 giờ");
    check(PayPeriod(2, 2000).standardHours() == 200, "02/2000 nhuận, có 200 giờ");
    check(PayPeriod(2, 1900).standardHours() == 192, "02/1900 không nhuận, có 192 giờ");

    std::cout << "-- Đọc dữ liệu --\n";
    PayPeriod march(3, 2026);
    check(march.getMonth() == 3 && march.getYear() == 2026, "Đọc lại đúng tháng và năm");
    check(march.key() == "2026-03", "key() thêm số 0: 2026-03");
    check(PayPeriod(12, 2026).key() == "2026-12", "key() của 12/2026 là 2026-12");

    std::cout << "-- Biên và dữ liệu sai --\n";
    check(codeOf([] { PayPeriod(1, 2026); }) == "OK", "Nhận tháng 1");
    check(codeOf([] { PayPeriod(0, 2026); }) == "TH3", "Tháng 0 báo TH3");
    check(codeOf([] { PayPeriod(13, 2026); }) == "TH3", "Tháng 13 báo TH3");
    check(codeOf([] { PayPeriod(5, 26); }) == "NM2", "Năm 26 báo NM2");

    // Lấy theo ngày của máy để test không bị sai khi sang tháng khác.
    const auto today = hr::calendar::getToday();
    const int month = today.month;
    const int year = today.year;
    check(codeOf([&] { PayPeriod(month, year); }) == "OK", "Nhận tháng hiện tại");
    int nextMonth = month == 12 ? 1 : month + 1;
    int nextYear = month == 12 ? year + 1 : year;
    check(codeOf([&] { PayPeriod(nextMonth, nextYear); }) == "NM3", "Tháng sau báo NM3");

    return finish();
}
