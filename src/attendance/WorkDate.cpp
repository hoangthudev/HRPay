#include "attendance/WorkDate.h"

#include "common/ValidationException.h"

#include <ctime>

// Hai hàm phụ giống PayPeriod.cpp. static: chỉ dùng được trong tệp này.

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

static hr::Text twoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}

namespace hr {

WorkDate::WorkDate(int d, int m, int y) : day(d), month(m), year(y) {
    // Kiểm tra năm và tháng trước, vì daysInMonth chỉ đúng khi tháng từ 1 đến 12.
    if (year < 1000 || year > 9999 || month < 1 || month > 12 ||
        day < 1 || day > daysInMonth(month, year)) {
        throw ValidationException("NG3", "Ngày này không có trong lịch.");
    }

    // Dạng YYYY-MM-DD so sánh như chuỗi vẫn đúng thứ tự thời gian.
    std::time_t now = std::time(nullptr);
    std::tm today = *std::localtime(&now);
    Text todayIso = std::to_string(today.tm_year + 1900) + "-" +
                    twoDigits(today.tm_mon + 1) + "-" + twoDigits(today.tm_mday);
    if (iso() > todayIso) {
        throw ValidationException("NG4", "Không được chấm công cho ngày chưa tới.");
    }
}

Text WorkDate::iso() const {
    return std::to_string(year) + "-" + twoDigits(month) + "-" + twoDigits(day);
}

PayPeriod WorkDate::period() const {
    return PayPeriod(month, year);
}

} // namespace hr
