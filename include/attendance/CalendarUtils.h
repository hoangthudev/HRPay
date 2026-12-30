#ifndef HRPAY_ATTENDANCE_CALENDAR_UTILS_H
#define HRPAY_ATTENDANCE_CALENDAR_UTILS_H

#include "common/Types.h"

namespace hr::calendar {

struct LocalDate {
    int year;
    int month;
    int day;
};

LocalDate getToday();
int daysInMonth(int month, int year);
Text twoDigits(int value);
Text yearMonth(int year, int month);

} // namespace hr::calendar

#endif
