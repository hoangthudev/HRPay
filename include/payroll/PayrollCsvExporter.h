#ifndef HRPAY_PAYROLL_PAYROLL_CSV_EXPORTER_H
#define HRPAY_PAYROLL_PAYROLL_CSV_EXPORTER_H

// D3-09 • Leader
// Xuất bảng lương tháng đã lập ra CSV UTF-8, kèm cảnh báo nếu dữ liệu đã thay đổi.

#include "payroll/PayrollRecord.h"

namespace hr {

class PayrollCsvExporter {
public:
    static Text filename(const PayPeriod& period);
    void write(
        const Text& folder,
        const PayPeriod& period,
        const Sheet& rows,
        Money total,
        bool stale) const;
};

} // namespace hr
#endif
