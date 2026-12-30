#ifndef HRPAY_COMMON_INPUT_NORMALIZER_H
#define HRPAY_COMMON_INPUT_NORMALIZER_H

// D3-05 • Minh Luân
// Chuẩn hóa dữ liệu nhập trước khi chuyển cho các lớp nghiệp vụ. Giữ số 0 đầu điện thoại.

#include "attendance/WorkDate.h"

namespace hr {

class InputNormalizer {
public:
    static Text code(const Text& raw);
    static Text name(const Text& raw);
    static Text digits(const Text& raw, bool phone);
    static Text key(const Text& raw);
    static Text type(const Text& raw);
    static Money money(const Text& raw, const Text& field);
    static double number(const Text& raw, const Text& field);
    static WorkDate date(const Text& raw);
    static PayPeriod period(const Text& raw);
};

} // namespace hr

#endif
