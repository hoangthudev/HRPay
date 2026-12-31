#include "ui/ConsoleMenu.h"
#include "HRPaySystem.h"
#include "common/InputNormalizer.h"

#include "payroll/PayrollFormat.h"
#include <filesystem>
#include <iostream>

namespace hr {
namespace {
bool confirm(const Text& prompt) {
    std::cout << prompt << " (y/N) ";
    Text answer;
    return std::getline(std::cin, answer) && (answer == "y" || answer == "Y");
}

void display(const PayrollRecord& row) {
    const auto& input = row.getInput();
    std::cout << row.employee() << " | " << row.getName() << " | " << row.getTypeName()
              << " | " << payroll::decimal(input.getTotalHours()) << " / " << input.getStandardHours()
              << " | " << (input.hasSales() ? std::to_string(input.getSalesAmount()) : "-")
              << " | " << row.pay() << " đ\n";
}
} // namespace

void ConsoleMenu::payroll() {
    Text choice, raw;
    while (true) {
        std::cout << "\n3.1 Tính lương cá nhân\n3.2 Lập bảng tháng\n"
                     "3.3 Xem bảng lương\n3.4 Xuất CSV\n0 Quay lại\nChọn mục: ";
        if (!std::getline(std::cin, choice) || choice == "0") return;
        if (choice.size() == 1) choice = "3." + choice;
        if (choice != "3.1" && choice != "3.2" && choice != "3.3" && choice != "3.4") {
            std::cout << "Lựa chọn không hợp lệ.\n";
            continue;
        }
        try {
            std::cout << "Kỳ lương (MM/YYYY): ";
            if (!std::getline(std::cin, raw)) return;
            const auto period = InputNormalizer::period(raw);
            if (choice == "3.1") {
                std::cout << "Mã nhân viên: ";
                if (!std::getline(std::cin, raw)) return;
                auto id = InputNormalizer::code(raw);
                display(app.runOne(period, id, askSales(period, id)));
                if (app.stale(period)) std::cout << "Bảng tháng cần tính lại bằng 3.2.\n";
            } else if (choice == "3.2") {
                std::cout << "Tính theo cấu hình lương hiện hành.\n";
                app.runMonth(period, askSales(period, ""));
                std::cout << "Đã lập bảng " << period.key() << ". Tổng quỹ "
                          << app.total(period) << " đ\n";
            } else {
                const auto& rows = app.sheet(period);
                if (app.stale(period)) std::cout << "Bảng cũ, cần tính lại bằng 3.2.\n";
                if (choice == "3.3") {
                    std::cout << period.key() << " | Mã | Họ tên | Loại | Giờ / Chuẩn | Doanh số | Lương\n";
                    for (const auto& row : rows) display(row);
                    std::cout << "Tổng quỹ " << app.total(period) << " đ\n";
                } else {
                    const Text path = "exports/" + PayrollCsvExporter::filename(period);
                    if (std::filesystem::exists(path) && !confirm("Ghi đè " + path + "?")) continue;
                    app.exportMonth(period, "exports");
                    std::cout << "Đã xuất " << path << '\n';
                }
            }
        } catch (const ValidationException& e) {
            std::cout << e.getErrorCode() << " - " << e.what() << '\n';
        } catch (const std::exception& e) {
            std::cout << "Không hoàn tất thao tác. " << e.what() << '\n';
        }
    }
}
} // namespace hr
