#ifndef HRPAY_COMMON_VALIDATION_EXCEPTION_H
#define HRPAY_COMMON_VALIDATION_EXCEPTION_H

// D3-01 • Leader
// Báo lỗi nghiệp vụ. Mã lỗi để kiểm thử, thông báo để hiển thị cho người dùng.

#include "common/Types.h"

namespace hr {

class ValidationException : public std::runtime_error {
private:
    Text errorCode;

public:
    ValidationException(const Text& code, const Text& message);
    const Text& getErrorCode() const;
};

} // namespace hr

#endif
