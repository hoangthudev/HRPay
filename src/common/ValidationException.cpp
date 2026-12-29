#include "common/ValidationException.h"

namespace hr {

// [x] D3-01 ValidationException chuyển thông báo cho lớp cha và lưu riêng mã lỗi, ví dụ HT3.
ValidationException::ValidationException(const Text& code, const Text& message)
    : std::runtime_error(message), errorCode(code) {}

// [x] D3-01 getErrorCode giúp kiểm thử so sánh mã lỗi mà không phụ thuộc câu chữ thông báo.
const Text& ValidationException::getErrorCode() const {
    return errorCode;
}

} // namespace hr
