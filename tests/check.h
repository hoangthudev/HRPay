#pragma once

// Hàm dùng chung cho các tệp test của Huy.

#include "common/ValidationException.h"

#include <functional>
#include <iostream>

inline int failed = 0;

inline void check(bool ok, const hr::Text& name) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) {
        ++failed;
    }
}

// Chạy một đoạn code và trả về mã lỗi, hoặc "OK" nếu không có lỗi.
inline hr::Text codeOf(const std::function<void()>& action) {
    try {
        action();
        return "OK";
    } catch (const hr::ValidationException& error) {
        return error.getErrorCode();
    }
}

inline int finish() {
    std::cout << (failed == 0 ? "TẤT CẢ ĐỀU PASS\n" : "CÓ CA FAIL\n");
    return failed == 0 ? 0 : 1;
}
