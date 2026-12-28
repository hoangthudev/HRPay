#pragma once

// D3-03 • Thiên
// Chỉ bật cờ has... cho các trường được cung cấp. Giá trị 0 không đồng nghĩa với bỏ trống.

#include "../common/Types.h"

namespace hr {

struct SalaryUpdateInput {
    Money baseSalary = 0, allowance = 0, hourlyRate = 0;
    double commissionRate = 0;
    bool hasBaseSalary = false, hasAllowance = false;
    bool hasHourlyRate = false, hasCommissionRate = false;
};

} // namespace hr
