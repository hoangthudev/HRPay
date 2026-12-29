#include "common/ValidationException.h"

namespace hr {

ValidationException::ValidationException(const Text& code, const Text& message)
    : std::runtime_error(message), errorCode(code) {}

const Text& ValidationException::getErrorCode() const {
    return errorCode;
}

} // namespace hr
