#include "ui/ConsoleMenu.h"

#include "HRPaySystem.h"
#include "common/InputNormalizer.h"
#include "common/ValidationException.h"

#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

namespace hr {
namespace {

Text readLine(const Text& prompt) {
    std::cout << prompt;
    Text line;
    if (!std::getline(std::cin, line)) {
        throw ValidationException("E_CANCEL", "Đã hủy thao tác.");
    }
    const auto start = line.find_first_not_of(" \t\r");
    if (start == Text::npos) return {};
    line = line.substr(start, line.find_last_not_of(" \t\r") - start + 1);
    if (line == "H" || line == "h") {
        throw ValidationException("E_CANCEL", "Đã hủy thao tác.");
    }
    return line;
}

void showError(const ValidationException& error) {
    std::cout << "[" << error.getErrorCode() << "] " << error.what() << '\n';
}

void showEmployees(const HRPaySystem& app, const Ids& ids) {
    for (const auto& id : ids) {
        const Employee& employee = app.get(id);
        const auto cfg = employee.getSalaryInfo();
        std::cout << id << " | " << employee.getFullName() << " | " << employee.getTypeName()
                  << " | " << (employee.isActive() ? "Đang làm" : "Đã nghỉ");
        if (cfg.hasBaseSalary) std::cout << " | Lương cơ bản " << cfg.baseSalary;
        if (cfg.hasAllowance) std::cout << " | Phụ cấp " << cfg.allowance;
        if (cfg.hasHourlyRate) std::cout << " | Đơn giá/giờ " << cfg.hourlyRate;
        if (cfg.hasCommissionRate) std::cout << " | Hoa hồng " << cfg.commissionRate << "%";
        std::cout << '\n';
    }
    std::cout << "Tổng số nhân viên: " << ids.size() << '\n';
}

struct Field {
    Text prefix;
    Text prompt;
    std::function<void(const Text&)> assign;
};

void readField(const Field& field, bool keepOnEnter) {
    while (true) {
        const Text raw = readLine(field.prompt);
        if (keepOnEnter && raw.empty()) return;
        try {
            field.assign(raw);
            return;
        } catch (const ValidationException& error) {
            showError(error);
        }
    }
}

// Chỉ giữ bản nhập tạm. Enter khi sửa giữ nguyên giá trị, kể cả tỷ lệ có nhiều số lẻ.
void employeeForm(HRPaySystem& app, Text id = {}) {
    const bool editing = !id.empty();
    Text name, cid, phone, type;
    SalaryUpdateInput cfg;
    const Field idField{"MA", "Mã nhân viên: ", [&](const Text& s) { id = InputNormalizer::code(s); }};
    if (editing) {
        const auto& employee = app.get(id);
        name = employee.getFullName();
        cid = employee.getCitizenId();
        phone = employee.getPhoneNumber();
        type = employee.getTypeName();
        cfg = employee.getSalaryInfo();
        std::cout << "Sửa " << id << " (" << type << "). Enter giữ giá trị cũ. H để hủy.\n";
        std::cout << name << " | CCCD " << cid << " | SĐT " << phone << '\n';
    } else {
        std::cout << "Thêm nhân viên. H để hủy.\n";
        readField(idField, false);
        readField({"LN", "Loại (1 Full-time, 2 Part-time, 3 Sales): ",
                   [&](const Text& s) { type = InputNormalizer::type(s); }}, false);
        cfg.hasBaseSalary = type != "Part-time";
        cfg.hasAllowance = type == "Full-time";
        cfg.hasHourlyRate = type == "Part-time";
        cfg.hasCommissionRate = type == "Sales";
    }

    std::vector<Field> fields{
        {"HT", "Họ tên không dấu: ", [&](const Text& s) { name = InputNormalizer::name(s); }},
        {"CC", "CCCD: ", [&](const Text& s) { cid = InputNormalizer::digits(s, false); }},
        {"DT", "Số điện thoại: ", [&](const Text& s) { phone = InputNormalizer::digits(s, true); }}
    };
    if (cfg.hasBaseSalary) fields.push_back({"LC", "Lương cơ bản (đ): ",
        [&](const Text& s) { cfg.baseSalary = InputNormalizer::money(s, "LC"); }});
    if (cfg.hasAllowance) fields.push_back({"PC", "Phụ cấp (đ): ",
        [&](const Text& s) { cfg.allowance = InputNormalizer::money(s, "PC"); }});
    if (cfg.hasHourlyRate) fields.push_back({"DG", "Đơn giá (đ/giờ): ",
        [&](const Text& s) { cfg.hourlyRate = InputNormalizer::money(s, "DG"); }});
    if (cfg.hasCommissionRate) fields.push_back({"HH", "Hoa hồng (%): ",
        [&](const Text& s) { cfg.commissionRate = InputNormalizer::number(s, "HH"); }});

    for (const auto& field : fields) readField(field, editing);
    while (true) {
        try {
            if (editing) app.edit(id, name, cid, phone, &cfg);
            else app.add(id, name, cid, phone, type, cfg);
            std::cout << (editing ? "Đã cập nhật " : "Đã thêm ") << id << ".\n";
            return;
        } catch (const ValidationException& error) {
            const Text prefix = error.getErrorCode().substr(0, 2);
            if (!editing && prefix == "MA") {
                showError(error);
                readField(idField, false);
                continue;
            }
            const auto field = std::find_if(fields.begin(), fields.end(),
                [&](const Field& item) { return item.prefix == prefix; });
            if (field == fields.end()) throw;
            showError(error);
            readField(*field, false);
        }
    }
}

void manageEmployee(HRPaySystem& app) {
    const Text mode = readLine("Tìm theo 1 mã, 2 tên, 3 loại, 0 quay lại: ");
    if (mode == "0") return;
    if (mode != "1" && mode != "2" && mode != "3") {
        std::cout << "Lựa chọn không hợp lệ.\n";
        return;
    }
    const Text field = mode == "1" ? "id" : mode == "2" ? "name" : "type";
    const auto ids = app.search(field, readLine("Từ khóa (H để hủy): "));
    showEmployees(app, ids);
    const Text id = InputNormalizer::code(readLine("Chọn mã trong kết quả (H để hủy): "));
    if (std::find(ids.begin(), ids.end(), id) == ids.end()) {
        throw ValidationException("MA4", "Mã không có trong kết quả tìm kiếm.");
    }
    if (!app.get(id).isActive()) {
        std::cout << "[MA5] Hồ sơ đã nghỉ việc, chỉ được xem.\n";
        return;
    }
    const Text action = readLine("S sửa, X xóa hoặc nghỉ việc, 0 quay lại: ");
    if (action == "s" || action == "S") {
        employeeForm(app, id);
    } else if (action == "x" || action == "X") {
        const bool history = app.hasHistory(id);
        const Text prompt = history ? "Chuyển nghỉ việc " : "Xóa vĩnh viễn ";
        const Text answer = readLine(prompt + id + "? (Y/N): ");
        if (answer != "Y" && answer != "y") {
            std::cout << "Giữ nguyên hồ sơ.\n";
            return;
        }
        app.removeOrResign(id);
        std::cout << (history ? "Đã chuyển nghỉ việc " : "Đã xóa ") << id << ".\n";
    } else if (action != "0") {
        std::cout << "Lựa chọn không hợp lệ.\n";
    }
}

} // namespace

void ConsoleMenu::employees() {
    while (std::cin) {
        std::cout << "\n===== Màn hình Nhân viên =====\n"
                     "1.1 Tạo nhân viên\n1.2 Xem danh sách\n"
                     "1.3 Tìm, sửa, xóa hoặc nghỉ việc\n0 Quay lại\n";
        try {
            const Text choice = readLine("Chọn mục: ");
            if (choice == "0") return;
            if (choice == "1" || choice == "1.1") employeeForm(app);
            else if (choice == "2" || choice == "1.2") showEmployees(app, app.list());
            else if (choice == "3" || choice == "1.3") manageEmployee(app);
            else std::cout << "Lựa chọn không hợp lệ.\n";
        } catch (const ValidationException& error) {
            if (!std::cin) return;
            showError(error);
        }
    }
}

} // namespace hr
