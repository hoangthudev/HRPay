#include "ui/ConsoleMenu.h"

#include "HRPaySystem.h"
#include "common/InputNormalizer.h"
#include "common/ValidationException.h"

#include <cctype>
#include <iostream>

namespace hr {

namespace {

Text trim(const Text& raw) {
    std::size_t first = 0;
    while (first < raw.size() &&
           std::isspace(static_cast<unsigned char>(raw[first])) != 0) {
        ++first;
    }
    std::size_t last = raw.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(raw[last - 1])) != 0) {
        --last;
    }
    return raw.substr(first, last - first);
}

} // namespace

Sales ConsoleMenu::askSales(const PayPeriod& period, const Text& id) {
    const Ids ids = app.requiredSales(period, id);
    if (ids.empty()) {
        return {};
    }

    const Sales saved = app.savedSales(period);
    Sales result;

    for (const Text& empId : ids) {
        const auto existing = saved.find(empId);
        const bool hasOld = (existing != saved.end());

        while (true) {
            if (hasOld) {
                std::cout << "Kỳ " << period.key()
                          << " - Doanh số của " << empId
                          << " (hiện tại: " << existing->second
                          << ", Enter giữ nguyên, H để hủy): ";
            } else {
                std::cout << "Kỳ " << period.key()
                          << " - Doanh số của " << empId
                          << " (nhập 0 nếu không có, H để hủy): ";
            }

            Text line;
            if (!std::getline(std::cin, line)) {
                throw ValidationException("E_CANCEL", "Đã hủy nhập doanh số.");
            }

            const Text cleaned = trim(line);
            if (cleaned == "H" || cleaned == "h") {
                throw ValidationException("E_CANCEL", "Đã hủy nhập doanh số.");
            }

            if (cleaned.empty()) {
                if (hasOld) {
                    result[empId] = existing->second;
                    break;
                }
                std::cout << "[DS1] Hãy nhập doanh số, không có thì nhập 0.\n";
                continue;
            }

            if (cleaned == "0") {
                result[empId] = 0;
                break;
            }

            try {
                const Money amount = InputNormalizer::money(cleaned, "DS");
                if (amount < 0) {
                    std::cout << "[DS3] Doanh số không được âm.\n";
                    continue;
                }
                result[empId] = amount;
                break;
            } catch (const ValidationException& ex) {
                if (ex.getErrorCode() == "E_CANCEL") {
                    throw;
                }
                std::cout << "[" << ex.getErrorCode() << "] " << ex.what() << "\n";
            }
        }
    }

    return result;
}

} // namespace hr
