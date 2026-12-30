/*
Kiểm thử PayPeriod (D3-02, Huy). Chạy tại thư mục gốc của repo:

mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/attendance/PayPeriod.cpp tests/doubles/ValidationException.cpp tests/attendance/test_payperiod.cpp -o build/test_payperiod
./build/test_payperiod
*/

#include "attendance/PayPeriod.h"
#include "common/ValidationException.h"

#include <ctime>
#include <iostream>

static int failed = 0;

static void check(bool ok, const hr::Text& name) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) {
        ++failed;
    }
}

// Trả về mã lỗi khi tạo kỳ lương, hoặc "OK" nếu tạo được.
static hr::Text codeOf(int month, int year) {
    try {
        hr::PayPeriod period(month, year);
        return "OK";
    } catch (const hr::ValidationException& error) {
        return error.getErrorCode();
    }
}

int main() {
    std::cout << "-- Giờ chuẩn --\n";
    check(hr::PayPeriod(12, 2026).standardHours() == 216, "12/2026 có 216 giờ");
    check(hr::PayPeriod(3, 2026).standardHours() == 208, "03/2026 có 208 giờ");
    check(hr::PayPeriod(2, 2026).standardHours() == 192, "02/2026 có 192 giờ");
    check(hr::PayPeriod(2, 2024).standardHours() == 200, "02/2024 nhuận, có 200 giờ");
    check(hr::PayPeriod(2, 2000).standardHours() == 200, "02/2000 nhuận, có 200 giờ");
    check(hr::PayPeriod(2, 1900).standardHours() == 192, "02/1900 không nhuận, có 192 giờ");

    std::cout << "-- Đọc dữ liệu --\n";
    hr::PayPeriod march(3, 2026);
    check(march.getMonth() == 3 && march.getYear() == 2026, "Đọc lại đúng tháng và năm");
    check(march.key() == "2026-03", "key() thêm số 0: 2026-03");
    check(hr::PayPeriod(12, 2026).key() == "2026-12", "key() của 12/2026 là 2026-12");

    std::cout << "-- Biên và dữ liệu sai --\n";
    check(codeOf(1, 2026) == "OK", "Nhận tháng 1");
    check(codeOf(0, 2026) == "TH3", "Tháng 0 báo TH3");
    check(codeOf(13, 2026) == "TH3", "Tháng 13 báo TH3");
    check(codeOf(5, 26) == "NM2", "Năm 26 báo NM2");

    // Lấy theo ngày của máy để test không bị sai khi sang tháng khác.
    std::time_t now = std::time(nullptr);
    std::tm today = *std::localtime(&now);
    int month = today.tm_mon + 1;
    int year = today.tm_year + 1900;
    check(codeOf(month, year) == "OK", "Nhận tháng hiện tại");
    int nextMonth = month == 12 ? 1 : month + 1;
    int nextYear = month == 12 ? year + 1 : year;
    check(codeOf(nextMonth, nextYear) == "NM3", "Tháng sau báo NM3");

    std::cout << (failed == 0 ? "\nTẤT CẢ ĐỀU PASS\n" : "\nCÓ CA FAIL\n");
    return failed == 0 ? 0 : 1;
}
