#include "attendance/PayPeriod.h"

#include "common/ValidationException.h"

#include <ctime>

// Các hàm phụ dưới đây là static: chỉ dùng được trong tệp này.

static bool isLeapYear(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

static int daysInMonth(int month, int year) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

// Ngày 1 của tháng là thứ mấy: 0 là Thứ Hai, ..., 6 là Chủ nhật.
// Đếm số ngày đã trôi qua kể từ 01/01/0001 (Thứ Hai) rồi chia lấy dư cho 7.
static int firstWeekday(int month, int year) {
    int y = year - 1;
    int days = y * 365 + y / 4 - y / 100 + y / 400;
    for (int m = 1; m < month; ++m) {
        days += daysInMonth(m, year);
    }
    return days % 7;
}

namespace hr {

PayPeriod::PayPeriod(int m, int y) : month(m), year(y) {
    if (month < 1 || month > 12) {
        throw ValidationException("TH3", "Tháng phải là số từ 1 đến 12.");
    }
    if (year < 1000 || year > 9999) {
        throw ValidationException("NM2", "Năm phải có 4 chữ số, ví dụ 2026.");
    }

    // tm_year đếm từ năm 1900, tm_mon đếm từ 0.
    std::time_t now = std::time(nullptr);
    std::tm today = *std::localtime(&now);
    int currentYear = today.tm_year + 1900;
    int currentMonth = today.tm_mon + 1;
    if (year > currentYear || (year == currentYear && month > currentMonth)) {
        throw ValidationException("NM3", "Kỳ này chưa tới, hãy chọn kỳ khác.");
    }
}

int PayPeriod::getMonth() const {
    return month;
}

int PayPeriod::getYear() const {
    return year;
}

Text PayPeriod::key() const {
    Text monthText = std::to_string(month);
    if (month < 10) {
        monthText = "0" + monthText;
    }
    return std::to_string(year) + "-" + monthText;
}

// Giờ chuẩn = (số ngày trong tháng - số Chủ nhật) x 8.
// Tính theo lịch từng tháng, không dùng mốc 176 giờ cố định. Ví dụ 12/2026 là 216 giờ.
int PayPeriod::standardHours() const {
    int weekday = firstWeekday(month, year);
    int workingDays = 0;
    for (int day = 1; day <= daysInMonth(month, year); ++day) {
        if (weekday != 6) {
            ++workingDays;
        }
        weekday = (weekday + 1) % 7;
    }
    return workingDays * 8;
}

} // namespace hr
