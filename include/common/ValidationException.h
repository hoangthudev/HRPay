#pragma once

// D3-01 • Leader
// Báo lỗi nghiệp vụ. Mã lỗi để kiểm thử, thông báo để hiển thị cho người dùng.

#include "Types.h"

namespace hr {

class ValidationException : public std::runtime_error {
private:
    Text errorCode;

public:
    ValidationException(const Text& code, const Text& message);
    const Text& getErrorCode() const;
};

} // namespace hr
