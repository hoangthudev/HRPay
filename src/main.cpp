#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"
#include <iostream>

int main() {
    hr::HRPaySystem app("data/local/hrpay.db");
    try {
        app.load();
    } catch (const std::exception& e) {
        std::cerr << "Không nạp được dữ liệu. " << e.what() << '\n';
        return 1;
    }
    hr::ConsoleMenu menu(app);
    menu.run();
    return 0;
}
