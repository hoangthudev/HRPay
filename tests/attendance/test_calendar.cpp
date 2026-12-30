#include "../check.h"
#include "attendance/WorkDate.h"

using hr::PayPeriod;
using hr::WorkDate;

// Walk a complete Gregorian cycle from Saturday, 1600-01-01.
// Count weekdays continuously, independently of PayPeriod::firstWeekday.
static bool verifyCycle() {
    int weekday = 6; // Sunday = 0
    for (int year = 1600; year < 2000; ++year) {
        const bool leap = year % 4 == 0 && (year % 100 != 0 || year == 1600);
        const int lengths[] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        for (int month = 1; month <= 12; ++month) {
            int hours = 0;
            for (int day = 1; day <= lengths[month - 1]; ++day) {
                if (weekday != 0) hours += 8;
                weekday = (weekday + 1) % 7;
            }
            const PayPeriod period(month, year);
            if (period.standardHours() != hours) {
                std::cerr << period.key() << " expected " << hours
                          << " got " << period.standardHours() << '\n';
                return false;
            }
        }
    }
    return true;
}

int main() {
    check(WorkDate(1, 1, 1000).iso() == "1000-01-01", "B01 earliest date");
    check(codeOf([] { WorkDate(1, 1, 999); }) == "NG3", "B02 short year");
    check(codeOf([] { WorkDate(1, 0, 2024); }) == "NG3", "B03 month zero");
    check(PayPeriod(1, 1000).key() == "1000-01", "B04 earliest period");
    check(codeOf([] { PayPeriod(1, 10000); }) == "NM2", "B05 five digits");
    check(codeOf([] { PayPeriod(12, 9999); }) == "NM3", "B06 future year");
    check(verifyCycle(), "B07 standardHours for 4800 months");
    return finish();
}
