#include "attendance/AttendanceManager.h"

#include <algorithm>
#include <array>
#include <limits>
#include <locale>
#include <set>
#include <sstream>
#include <utility>

// ---------- Hàm phụ, chỉ dùng trong tệp này ----------

// get() báo MA4 nếu mã không tồn tại. Người đã nghỉ thì khóa thêm, sửa, xóa.
static void requireActive(const hr::EmployeeManager& employees, const hr::Text& id) {
    if (!employees.get(id).isActive()) {
        throw hr::ValidationException("MA5", "Nhân viên đã nghỉ việc, chỉ được xem công.");
    }
}

static hr::Logs::iterator findLive(hr::Logs& records, const hr::Text& id, const hr::WorkDate& date) {
    return std::find_if(records.begin(), records.end(), [&](const auto& row) {
        return !row.isDeleted() && row.employee() == id && row.when() == date;
    });
}

static hr::AttendanceRecord& requireLive(hr::Logs& records, const hr::Text& id,
                                         const hr::WorkDate& date) {
    auto row = findLive(records, id, date);
    if (row == records.end()) {
        throw hr::ValidationException("ROW", "Không có dòng công còn hiệu lực trong ngày này.");
    }
    return *row;
}

// Mỗi ngày có tối đa một dòng hiệu lực. Duyệt theo ngày để lịch sử và tổng cùng thứ tự.
static auto monthByDay(const hr::Logs& records, const hr::Text& id, const hr::PayPeriod& period) {
    std::array<const hr::AttendanceRecord*, 31> days{};
    for (const auto& row : records) {
        if (!row.isDeleted() && row.employee() == id && row.when().belongsTo(period)) {
            days[row.when().dayOfMonth() - 1] = &row;
        }
    }
    return days;
}

static hr::ValidationException badData() {
    return hr::ValidationException("E_WORK_DATA", "Dữ liệu chấm công đã lưu không hợp lệ.");
}

// Đổi giờ sang chuỗi mà không mất phần lẻ, ví dụ 7.5.
static hr::Text hoursToText(double hours) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out.precision(std::numeric_limits<double>::max_digits10);
    out << hours;
    return out.str();
}

static double textToHours(const hr::Text& text) {
    std::istringstream in(text);
    double hours = 0;
    in.imbue(std::locale::classic());
    in >> std::noskipws >> hours;
    if (in.fail() || in.peek() != std::istringstream::traits_type::eof()) {
        throw badData();
    }
    return hours;
}

// Đọc ngày đã lưu ở dạng YYYY-MM-DD.
static hr::WorkDate textToDate(const hr::Text& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw badData();
    }
    hr::Text digits = text.substr(0, 4) + text.substr(5, 2) + text.substr(8, 2);
    if (digits.find_first_not_of("0123456789") != hr::Text::npos) {
        throw badData();
    }
    return hr::WorkDate(std::stoi(text.substr(8, 2)), std::stoi(text.substr(5, 2)),
                        std::stoi(text.substr(0, 4)));
}

namespace hr {

// ---------- 2.1 và 2.2: thêm, sửa, xóa ----------

void AttendanceManager::add(const EmployeeManager& employees, const Text& id,
                            const WorkDate& date, double h) {
    requireActive(employees, id);
    if (findLive(records, id, date) != records.end()) {
        throw ValidationException("NG5", "Ngày này đã có công. Hãy sửa ở mục 2.2.");
    }
    records.emplace_back(id, date, h); // Constructor kiểm tra số giờ.
}

void AttendanceManager::revise(const EmployeeManager& employees, const Text& id,
                               const WorkDate& date, double h) {
    requireActive(employees, id);
    requireLive(records, id, date).revise(h);
}

// Xóa mềm: dòng vẫn nằm trong vector nhưng không được cộng nữa.
void AttendanceManager::erase(const EmployeeManager& employees, const Text& id,
                              const WorkDate& date) {
    requireActive(employees, id);
    requireLive(records, id, date).markDeleted();
}

// ---------- 2.2 và 2.3: xem và cộng giờ, không cần còn làm việc ----------

Logs AttendanceManager::history(const Text& id, const PayPeriod& period) const {
    Logs result;
    for (const auto* row : monthByDay(records, id, period)) {
        if (row) {
            result.push_back(*row);
        }
    }
    return result;
}

double AttendanceManager::total(const Text& id, const PayPeriod& period) const {
    double sum = 0;
    for (const auto* row : monthByDay(records, id, period)) {
        if (row) {
            sum += row->value();
        }
    }
    return sum;
}

// Tính cả dòng đã xóa: người từng có công thì chỉ cho nghỉ, không xóa hẳn hồ sơ.
bool AttendanceManager::hasHistory(const Text& id) const {
    for (const AttendanceRecord& r : records) {
        if (r.employee() == id) {
            return true;
        }
    }
    return false;
}

// ---------- Lưu và nạp. Cột bảng work: n, id, day, hours, deleted ----------

void AttendanceManager::dump(Image& image) const {
    Rows rows;
    rows.reserve(records.size());
    for (const AttendanceRecord& r : records) {
        rows.push_back({std::to_string(rows.size() + 1), r.employee(), r.when().iso(),
                        hoursToText(r.value()), r.isDeleted() ? "1" : "0"});
    }
    image["work"] = std::move(rows);
}

void AttendanceManager::restore(const Image& image, const EmployeeManager& employees) {
    Logs loaded; // Nạp vào bản tạm. Có lỗi giữa chừng thì records vẫn nguyên.
    // Chỉ lập chỉ mục cho dòng còn hiệu lực, tránh quét lại toàn bộ sổ mỗi lần.
    std::set<std::pair<Text, Text>> liveDays;
    Image::const_iterator table = image.find("work");
    if (table != image.end()) {
        loaded.reserve(table->second.size());
        for (const Row& row : table->second) {
            if (row.size() != 5 || (row[4] != "0" && row[4] != "1")) {
                throw badData();
            }
            employees.get(row[1]); // Báo MA4 nếu công không thuộc về ai.
            WorkDate date = textToDate(row[2]);
            bool deleted = row[4] == "1";
            if (!deleted && !liveDays.emplace(row[1], row[2]).second) {
                throw badData();
            }
            // Không gọi add() vì người đã nghỉ vẫn phải nạp lại được công cũ.
            loaded.emplace_back(row[1], date, textToHours(row[3]), deleted);
        }
    }
    records.swap(loaded);
}

void AttendanceManager::swap(AttendanceManager& other) noexcept {
    records.swap(other.records);
}

} // namespace hr
