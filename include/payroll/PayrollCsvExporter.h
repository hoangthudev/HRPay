#pragma once

// D3-09 • Leader
// Xuất bảng lương tháng đã lập ra CSV UTF-8, kèm cảnh báo nếu dữ liệu đã thay đổi.

#include "PayrollRecord.h"

namespace hr {

class PayrollCsvExporter {
public:
    void write(
        const Text& folder,
        const PayPeriod& period,
        const Sheet& rows,
        Money total,
        bool stale) const;
};

} // namespace hr
