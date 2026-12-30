#include "attendance/PayPeriod.h"

#include "attendance/CalendarUtils.h"
#include "common/ValidationException.h"

#include <tuple>

namespace hr {
namespace {

constexpr int DAYS_PER_WEEK = 7;
constexpr int SUNDAY = 6;
constexpr int HOURS_PER_DAY = 8;

// Ngày 1 của tháng là thứ mấy: 0 là Thứ Hai, ..., 6 là Chủ nhật.
// Đếm số ngày đã trôi qua kể từ 01/01/0001 (Thứ Hai) rồi chia lấy dư cho 7.
int firstWeekday(int month, int year) {
    const int years = year - 1;
    int days = years * 365 + years / 4 - years / 100 + years / 400;
    for (int m = 1; m < month; ++m) {
        days += calendar::daysInMonth(m, year);
    }
    return days % DAYS_PER_WEEK;
}

} // namespace

PayPeriod::PayPeriod(int month, int year) : month(month), year(year) {
    if (month < 1 || month > 12) {
        throw ValidationException("TH3", "Tháng phải là số từ 1 đến 12.");
    }
    if (year < 1000 || year > 9999) {
        throw ValidationException("NM2", "Năm phải có 4 chữ số, ví dụ 2026.");
    }

    const auto today = calendar::getToday();
    if (std::tie(year, month) > std::tie(today.year, today.month)) {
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
    return calendar::yearMonth(year, month);
}

// Giờ chuẩn = (số ngày trong tháng - số Chủ nhật) x 8.
// Tính theo lịch từng tháng, không dùng mốc 176 giờ cố định. Ví dụ 12/2026 là 216 giờ.
int PayPeriod::standardHours() const {
    const int totalDays = calendar::daysInMonth(month, year);
    int weekday = firstWeekday(month, year);
    int workingDays = 0;
    for (int day = 1; day <= totalDays; ++day) {
        if (weekday != SUNDAY) {
            ++workingDays;
        }
        weekday = (weekday + 1) % DAYS_PER_WEEK;
    }
    return workingDays * HOURS_PER_DAY;
}

} // namespace hr
