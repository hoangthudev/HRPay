#ifndef HRPAY_TESTS_DOUBLES_SALES_INPUT_DOUBLES_H
#define HRPAY_TESTS_DOUBLES_SALES_INPUT_DOUBLES_H

#include "attendance/PayPeriod.h"
#include "common/Types.h"

namespace hr {
namespace test_doubles {

struct SalesInputHarness {
    Ids requiredIds;
    Sales savedByPeriod;
    PayPeriod period{12, 2026};
    Text filterId;
    Sales lastResult;
    bool hasResult = false;
};

SalesInputHarness& salesInputHarness();
void resetSalesInputHarness();

} // namespace test_doubles
} // namespace hr

#endif
