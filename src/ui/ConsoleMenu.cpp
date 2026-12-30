#include "ui/ConsoleMenu.h"

#include "common/ValidationException.h"

#include <iostream>

hr::ConsoleMenu::ConsoleMenu(HRPaySystem& system) : app(system) {}

// Menu chính chỉ điều hướng. Mỗi màn hình nằm trong tệp riêng của người phụ trách.
void hr::ConsoleMenu::run() {
    std::cout << "HRPay - Human Resource & Payroll Management\n";

    Text choice;
    while (true) {
        std::cout << "\n===== HRPay =====\n"
                     "1. Nhân viên\n"
                     "2. Chấm công\n"
                     "3. Lương\n"
                     "0. Thoát\n"
                     "Chọn mục: ";
        // Đọc cả dòng thay vì cin >> số, nên gõ chữ không làm kẹt bộ nhập.
        if (!std::getline(std::cin, choice)) {
            return;
        }
        if (!choice.empty() && choice.back() == '\r') {
            choice.pop_back();
        }

        try {
            if (choice == "1") {
                employees();
            } else if (choice == "2") {
                attendance();
            } else if (choice == "3") {
                payroll();
            } else if (choice == "0") {
                std::cout << "Tạm biệt.\n";
                return;
            } else {
                std::cout << "Lựa chọn không hợp lệ. Hãy nhập 1, 2, 3 hoặc 0.\n";
            }
        } catch (const ValidationException& e) {
            // Lỗi nghiệp vụ lọt ra khỏi màn hình con: báo rồi quay lại menu chính.
            std::cout << "[" << e.getErrorCode() << "] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "Không hoàn tất thao tác. " << e.what() << "\n";
        }
    }
}
