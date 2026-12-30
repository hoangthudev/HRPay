// BẢN TẠM để chạy test khi chưa có src/common/ValidationException.cpp (D3-01, Leader).
// Khi Leader đưa bản thật lên main thì xóa tệp này và đổi đường dẫn trong lệnh g++.

#include "common/ValidationException.h"

namespace hr {

ValidationException::ValidationException(const Text& code, const Text& message)
    : std::runtime_error(message), errorCode(code) {}

const Text& ValidationException::getErrorCode() const {
    return errorCode;
}

} // namespace hr
