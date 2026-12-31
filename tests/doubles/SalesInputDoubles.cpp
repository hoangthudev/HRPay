#include "SalesInputDoubles.h"

#include "HRPaySystem.h"
#include "common/InputNormalizer.h"
#include "common/ValidationException.h"
#include "ui/ConsoleMenu.h"

#include <cctype>
#include <limits>

namespace hr {

HRPaySystem::HRPaySystem(const Text& path) : store(path) {}

namespace test_doubles {

SalesInputHarness& salesInputHarness() {
    static SalesInputHarness instance;
    return instance;
}

void resetSalesInputHarness() {
    salesInputHarness() = SalesInputHarness{};
}

} // namespace test_doubles

namespace {

Text trimCopy(const Text& raw) {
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

Money InputNormalizer::money(const Text& raw, const Text& field) {
    const Text cleaned = trimCopy(raw);
    if (cleaned.empty()) {
        throw ValidationException(field + "1", "Không được để trống.");
    }

    std::size_t idx = 0;
    bool negative = false;
    if (cleaned[0] == '-') {
        negative = true;
        idx = 1;
    } else if (cleaned[0] == '+') {
        idx = 1;
    }

    if (idx >= cleaned.size()) {
        throw ValidationException(field + "2", "Số tiền không đúng định dạng.");
    }

    Money value = 0;
    for (; idx < cleaned.size(); ++idx) {
        const unsigned char ch = static_cast<unsigned char>(cleaned[idx]);
        if (!std::isdigit(ch)) {
            throw ValidationException(field + "2", "Số tiền không đúng định dạng.");
        }
        const int digit = cleaned[idx] - '0';
        if (negative) {
            if (value < (std::numeric_limits<Money>::min() + digit) / 10) {
                throw ValidationException(field + "2", "Số tiền vượt quá giới hạn.");
            }
            value = value * 10 - digit;
        } else {
            if (value > (std::numeric_limits<Money>::max() - digit) / 10) {
                throw ValidationException(field + "2", "Số tiền vượt quá giới hạn.");
            }
            value = value * 10 + digit;
        }
    }

    return value;
}

Ids HRPaySystem::requiredSales(const PayPeriod&, const Text&) const {
    return test_doubles::salesInputHarness().requiredIds;
}

Sales HRPaySystem::savedSales(const PayPeriod&) const {
    return test_doubles::salesInputHarness().savedByPeriod;
}

ConsoleMenu::ConsoleMenu(HRPaySystem& system) : app(system) {}

void ConsoleMenu::run() {
    auto& h = test_doubles::salesInputHarness();
    h.hasResult = false;
    h.lastResult.clear();
    h.lastResult = askSales(h.period, h.filterId);
    h.hasResult = true;
}

} // namespace hr
