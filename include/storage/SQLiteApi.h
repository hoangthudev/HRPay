#ifndef HRPAY_STORAGE_SQLITE_API_H
#define HRPAY_STORAGE_SQLITE_API_H

// Trên Windows dùng SQLite có sẵn của hệ điều hành. Chỉ nạp DLL từ System32.
// Trên Linux/macOS dùng gói phát triển SQLite và liên kết -lsqlite3.
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>
#include <stdexcept>

struct sqlite3;
struct sqlite3_stmt;

namespace hr::sqlite {
constexpr int ok = 0, row = 100, done = 101, nullType = 5;

class Api {
    HMODULE module;
    void resolve(void* destination, size_t size, const char* name) {
        auto proc = GetProcAddress(module, name);
        if (!proc || size != sizeof(proc)) throw std::runtime_error("SQLite thiếu hàm bắt buộc.");
        std::memcpy(destination, &proc, size);
    }

public:
    explicit Api(HMODULE handle) : module(handle) {
        resolve(&open, sizeof(open), "sqlite3_open");
        resolve(&close, sizeof(close), "sqlite3_close");
        resolve(&prepare, sizeof(prepare), "sqlite3_prepare_v2");
        resolve(&finalize, sizeof(finalize), "sqlite3_finalize");
        resolve(&step, sizeof(step), "sqlite3_step");
        resolve(&reset, sizeof(reset), "sqlite3_reset");
        resolve(&bind, sizeof(bind), "sqlite3_bind_text");
        resolve(&type, sizeof(type), "sqlite3_column_type");
        resolve(&text, sizeof(text), "sqlite3_column_text");
        resolve(&bytes, sizeof(bytes), "sqlite3_column_bytes");
        resolve(&count, sizeof(count), "sqlite3_column_count");
        resolve(&timeout, sizeof(timeout), "sqlite3_busy_timeout");
    }
    int (*open)(const char*, sqlite3**) = nullptr;
    int (*close)(sqlite3*) = nullptr;
    int (*prepare)(sqlite3*, const char*, int, sqlite3_stmt**, const char**) = nullptr;
    int (*finalize)(sqlite3_stmt*) = nullptr;
    int (*step)(sqlite3_stmt*) = nullptr;
    int (*reset)(sqlite3_stmt*) = nullptr;
    int (*bind)(sqlite3_stmt*, int, const char*, int, void(*)(void*)) = nullptr;
    int (*type)(sqlite3_stmt*, int) = nullptr;
    const unsigned char* (*text)(sqlite3_stmt*, int) = nullptr;
    int (*bytes)(sqlite3_stmt*, int) = nullptr;
    int (*count)(sqlite3_stmt*) = nullptr;
    int (*timeout)(sqlite3*, int) = nullptr;
};

inline const Api& api() {
    struct Library {
        HMODULE handle = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        Library() {
            if (!handle) throw std::runtime_error("Không nạp được WinSQLite3.");
        }
        ~Library() { FreeLibrary(handle); }
    };
    static const Library library;
    static const Api functions(library.handle);
    return functions;
}
} // namespace hr::sqlite
#else
#include <sqlite3.h>
namespace hr::sqlite {
constexpr int ok = SQLITE_OK, row = SQLITE_ROW, done = SQLITE_DONE, nullType = SQLITE_NULL;
struct Api {
    decltype(&sqlite3_open) open = sqlite3_open;
    decltype(&sqlite3_close) close = sqlite3_close;
    decltype(&sqlite3_prepare_v2) prepare = sqlite3_prepare_v2;
    decltype(&sqlite3_finalize) finalize = sqlite3_finalize;
    decltype(&sqlite3_step) step = sqlite3_step;
    decltype(&sqlite3_reset) reset = sqlite3_reset;
    decltype(&sqlite3_bind_text) bind = sqlite3_bind_text;
    decltype(&sqlite3_column_type) type = sqlite3_column_type;
    decltype(&sqlite3_column_text) text = sqlite3_column_text;
    decltype(&sqlite3_column_bytes) bytes = sqlite3_column_bytes;
    decltype(&sqlite3_column_count) count = sqlite3_column_count;
    decltype(&sqlite3_busy_timeout) timeout = sqlite3_busy_timeout;
};
inline const Api& api() {
    static const Api functions;
    return functions;
}
} // namespace hr::sqlite
#endif
#endif
