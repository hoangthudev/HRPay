#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"
#include <iostream>

int main(int argc, char** argv) {
    hr::HRPaySystem app("data/local/hrpay.db");
    try {
        app.load();
    } catch (const std::exception& e) {
        std::cerr << "Không nạp được dữ liệu. " << e.what() << '\n';
        return 1;
    }
    hr::ConsoleMenu menu(app);
#ifdef HRPAY_LINE_ONLY
    (void)argc;
    (void)argv;
    menu.run();
#else
    if (argc > 1 && hr::Text(argv[1]) == "--line") menu.run();
    else menu.runInteractive();
#endif
    return 0;
}
