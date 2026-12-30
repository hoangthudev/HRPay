#include "ui/ConsoleMenu.h"

#include "HRPaySystem.h"
#include "common/InputNormalizer.h"

#include <iostream>

// Màn hình 2.1 đến 2.3. Tệp này chỉ hỏi, in và gọi HRPaySystem.
// Quy tắc trùng ngày, giới hạn giờ, khóa người đã nghỉ nằm ở lớp nghiệp vụ.

using namespace hr;

// ---------- Nhập liệu ----------

static Text trim(const Text& raw) {
    std::size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == Text::npos) {
        return "";
    }
    std::size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}

// Đọc một dòng. Gõ H hoặc hết dữ liệu nhập thì ném E_CANCEL để thoát cả thao tác.
static Text ask(const Text& prompt) {
    std::cout << prompt;
    Text line;
    if (!std::getline(std::cin, line)) {
        throw ValidationException("E_CANCEL", "Đã hủy thao tác.");
    }
    line = trim(line);
    if (line == "H" || line == "h") {
        throw ValidationException("E_CANCEL", "Đã hủy thao tác.");
    }
    return line;
}

static void showError(const ValidationException& e) {
    std::cout << "[" << e.getErrorCode() << "] " << e.what() << "\n";
}

// Các hàm ask... hỏi lại đúng trường đang sai. ask() nằm ngoài try để H thoát được.

static Text askEmployee(const HRPaySystem& app, bool mustBeActive) {
    while (true) {
        Text raw = ask("Mã nhân viên (H để hủy): ");
        try {
            Text id = InputNormalizer::code(raw);
            const Employee& e = app.get(id);
            if (mustBeActive && !e.isActive()) {
                throw ValidationException("MA5", "Nhân viên đã nghỉ việc, chỉ xem được ở mục 2.2.");
            }
            std::cout << id << " - " << e.getFullName() << "\n";
            return id;
        } catch (const ValidationException& e) {
            showError(e);
        }
    }
}

static WorkDate askDate() {
    while (true) {
        Text raw = ask("Ngày (DD/MM/YYYY, H để hủy): ");
        try {
            return InputNormalizer::date(raw);
        } catch (const ValidationException& e) {
            showError(e);
        }
    }
}

static PayPeriod askPeriod() {
    while (true) {
        Text raw = ask("Kỳ (MM/YYYY, H để hủy): ");
        try {
            return InputNormalizer::period(raw);
        } catch (const ValidationException& e) {
            showError(e);
        }
    }
}

static double askHours() {
    while (true) {
        Text raw = ask("Số giờ (H để hủy): ");
        try {
            return InputNormalizer::number(raw, "SG"); // "SG" là đầu mã lỗi: SG1, SG2.
        } catch (const ValidationException& e) {
            showError(e);
        }
    }
}

static bool confirm(const Text& prompt) {
    Text answer = ask(prompt + " (y/N) ");
    return answer == "y" || answer == "Y";
}

// SG1 đến SG4 là lỗi số giờ, chỉ cần hỏi lại số giờ.
static bool isHoursError(const ValidationException& e) {
    return e.getErrorCode().compare(0, 2, "SG") == 0;
}

// ---------- Hiển thị ----------

// Đổi 2026-12-01 thành 01/12/2026.
static Text showDate(const WorkDate& date) {
    Text iso = date.iso();
    return iso.substr(8, 2) + "/" + iso.substr(5, 2) + "/" + iso.substr(0, 4);
}

static Text showPeriod(const PayPeriod& period) {
    Text key = period.key();
    return key.substr(5, 2) + "/" + key.substr(0, 4);
}

static void showHistory(const Logs& logs, double total) {
    std::cout << "STT | Ngày       | Giờ\n";
    for (std::size_t i = 0; i < logs.size(); ++i) {
        std::cout << i + 1 << " | " << showDate(logs[i].when()) << " | " << logs[i].value() << "\n";
    }
    std::cout << "Tổng: " << total << " giờ\n";
}

// ---------- 2.1 Ghi công mới ----------

static void recordWork(HRPaySystem& app) {
    Text id = askEmployee(app, true);
    WorkDate date = askDate();
    while (true) {
        double hours = askHours();
        try {
            app.log(id, date, hours);
            std::cout << "Đã ghi " << hours << " giờ cho " << id << " ngày " << showDate(date) << ".\n";
            return;
        } catch (const ValidationException& e) {
            if (!isHoursError(e)) {
                throw; // Ví dụ NG5: hỏi lại số giờ cũng không giúp được.
            }
            showError(e);
        }
    }
}

// ---------- 2.2 Lịch sử, sửa, xóa ----------

static WorkDate askRow(const Logs& logs) {
    while (true) {
        Text raw = ask("Chọn STT (H để hủy): ");
        for (std::size_t i = 0; i < logs.size(); ++i) {
            if (raw == std::to_string(i + 1)) {
                return logs[i].when();
            }
        }
        std::cout << "Không có STT này.\n";
    }
}

static void reviseWork(HRPaySystem& app, const Text& id, const WorkDate& date) {
    while (true) {
        double hours = askHours();
        if (!confirm("Lưu số giờ mới?")) {
            std::cout << "Giữ nguyên.\n";
            return;
        }
        try {
            app.revise(id, date, hours);
            std::cout << "Đã sửa ngày " << showDate(date) << " thành " << hours << " giờ.\n";
            return;
        } catch (const ValidationException& e) {
            if (!isHoursError(e)) {
                throw;
            }
            showError(e);
        }
    }
}

static void eraseWork(HRPaySystem& app, const Text& id, const WorkDate& date) {
    if (!confirm("Xóa công ngày " + showDate(date) + "?")) {
        std::cout << "Giữ nguyên.\n";
        return;
    }
    app.erase(id, date);
    std::cout << "Đã xóa công ngày " << showDate(date) << ".\n";
}

static void viewHistory(HRPaySystem& app) {
    Text id = askEmployee(app, false);
    PayPeriod period = askPeriod();
    while (true) {
        Logs logs = app.history(id, period);
        if (logs.empty()) {
            std::cout << "Không có công trong kỳ " << showPeriod(period) << ".\n";
            return;
        }
        showHistory(logs, app.hours(id, period));
        if (!app.get(id).isActive()) {
            std::cout << "Nhân viên đã nghỉ việc, chỉ được xem.\n";
            return;
        }

        Text action = ask("S sửa, X xóa, Enter quay lại: ");
        if (action.empty()) {
            return;
        }
        if (action == "S" || action == "s") {
            reviseWork(app, id, askRow(logs));
        } else if (action == "X" || action == "x") {
            eraseWork(app, id, askRow(logs));
        } else {
            std::cout << "Lựa chọn không hợp lệ.\n";
        }
    }
}

// ---------- 2.3 Tổng hợp tháng ----------

static void summarizeMonth(const HRPaySystem& app) {
    PayPeriod period = askPeriod();
    std::cout << "Tổng giờ kỳ " << showPeriod(period) << " (giờ chuẩn "
              << period.standardHours() << ")\n"
              << "Mã | Giờ | Họ tên\n";
    for (const Text& id : app.list()) {
        const Employee& e = app.get(id);
        std::cout << id << " | " << app.hours(id, period) << " | " << e.getFullName()
                  << (e.isActive() ? "" : " (đã nghỉ)") << "\n";
    }
}

// ---------- Menu chấm công ----------

void ConsoleMenu::attendance() {
    Text choice;
    while (true) {
        std::cout << "\n2.1 Ghi công\n2.2 Lịch sử, sửa, xóa\n2.3 Tổng hợp tháng\n"
                     "0 Quay lại\nChọn mục: ";
        if (!std::getline(std::cin, choice)) {
            return;
        }
        choice = trim(choice);

        try {
            if (choice == "1" || choice == "2.1") {
                recordWork(app);
            } else if (choice == "2" || choice == "2.2") {
                viewHistory(app);
            } else if (choice == "3" || choice == "2.3") {
                summarizeMonth(app);
            } else if (choice == "0") {
                return;
            } else {
                std::cout << "Lựa chọn không hợp lệ.\n";
            }
        } catch (const ValidationException& e) {
            showError(e);
        } catch (const std::exception& e) {
            std::cout << "Không hoàn tất thao tác. " << e.what() << "\n";
        }
    }
}
