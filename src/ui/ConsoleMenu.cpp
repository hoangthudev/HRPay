#include "ui/ConsoleMenu.h"

#include <iostream>

hr::ConsoleMenu::ConsoleMenu(HRPaySystem& system) : app(system) {}

void hr::ConsoleMenu::run() {
    std::cout << "HRPay - Human Resource & Payroll Management\n";
}
