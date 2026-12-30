#include "attendance/WorkDate.h"

#include "attendance/CalendarUtils.h"
#include "common/ValidationException.h"

#include <tuple>

namespace hr {

WorkDate::WorkDate(int day, int month, int year)
    : day(day), month(month), year(year) {
    // Kiểm tra năm và tháng trước, vì daysInMonth chỉ đúng khi tháng từ 1 đến 12.
    if (year < 1000 || year > 9999 || month < 1 || month > 12 ||
        day < 1 || day > calendar::daysInMonth(month, year)) {
        throw ValidationException("NG3", "Ngày này không có trong lịch.");
    }

    const auto today = calendar::getToday();
    if (std::tie(year, month, day) > std::tie(today.year, today.month, today.day)) {
        throw ValidationException("NG4", "Không được chấm công cho ngày chưa tới.");
    }
}

bool WorkDate::operator==(const WorkDate& other) const {
    return std::tie(year, month, day) == std::tie(other.year, other.month, other.day);
}

bool WorkDate::belongsTo(const PayPeriod& period) const {
    return year == period.getYear() && month == period.getMonth();
}

int WorkDate::dayOfMonth() const {
    return day;
}

Text WorkDate::iso() const {
    return calendar::yearMonth(year, month) + "-" + calendar::twoDigits(day);
}

PayPeriod WorkDate::period() const {
    return PayPeriod(month, year);
}

} // namespace hr
