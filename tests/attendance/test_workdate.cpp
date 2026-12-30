// Kiểm thử WorkDate (D3-02, Huy). Chạy bằng: bash tests/run-huy.sh

#include "../check.h"
#include "attendance/WorkDate.h"

#include <ctime>
#include <stdexcept>

using hr::WorkDate;

// Cách hôm nay vài ngày, tính theo đồng hồ của máy.
static hr::Text codeOfDaysFromToday(int days) {
    std::time_t now = std::time(nullptr);
    const auto* local = now == std::time_t(-1) ? nullptr : std::localtime(&now);
    if (!local) {
        throw std::runtime_error("Không xác định được ngày kiểm thử.");
    }
    std::tm t = *local;
    t.tm_mday += days;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    if (std::mktime(&t) == std::time_t(-1)) {
        throw std::runtime_error("Không chuyển được ngày kiểm thử.");
    }
    return codeOf([&] { WorkDate(t.tm_mday, t.tm_mon + 1, t.tm_year + 1900); });
}

int main() {
    check(codeOf([] { WorkDate(29, 2, 2024); }) == "OK", "A01 nhận 29/02/2024");
    check(codeOf([] { WorkDate(29, 2, 2026); }) == "NG3", "A01 chặn 29/02/2026");
    check(codeOf([] { WorkDate(29, 2, 2000); }) == "OK", "Năm 2000 là năm nhuận");
    check(codeOf([] { WorkDate(29, 2, 1900); }) == "NG3", "Năm 1900 không nhuận");
    check(codeOf([] { WorkDate(31, 4, 2026); }) == "NG3", "Tháng 4 không có ngày 31");
    check(codeOf([] { WorkDate(0, 5, 2026); }) == "NG3", "Chặn ngày 0");
    check(codeOf([] { WorkDate(1, 13, 2025); }) == "NG3", "Chặn tháng 13");
    check(codeOfDaysFromToday(0) == "OK", "Nhận ngày hôm nay");
    check(codeOfDaysFromToday(1) == "NG4", "A08 chặn ngày mai");
    check(WorkDate(5, 3, 2026).iso() == "2026-03-05", "iso() thêm số 0");
    check(WorkDate(5, 3, 2026).period().key() == "2026-03", "period() đúng tháng");
    return finish();
}
