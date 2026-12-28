#include "../include/HRPaySystem.h"
#include "../include/ui/ConsoleMenu.h"

int main() {
    hr::HRPaySystem app("data/local/hrpay.db");
    hr::ConsoleMenu menu(app);
    menu.run();
    return 0;
}
