#include "attendance/CalendarUtils.h"

#include <ctime>
#include <stdexcept>

namespace hr::calendar {

static bool isLeapYear(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

// Tháng đã được kiểm tra trong hàm tạo WorkDate và PayPeriod.
int daysInMonth(int month, int year) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

Text twoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}

Text yearMonth(int year, int month) {
    return std::to_string(year) + "-" + twoDigits(month);
}

LocalDate getToday() {
    const std::time_t now = std::time(nullptr);
    const std::tm* today = now == std::time_t(-1) ? nullptr : std::localtime(&now);
    if (!today) {
        throw std::runtime_error("Không đọc được ngày hệ thống.");
    }
    return {today->tm_year + 1900, today->tm_mon + 1, today->tm_mday};
}

} // namespace hr::calendar
