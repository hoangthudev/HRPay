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
    template<typename Function>
    Function resolve(const char* name) {
        auto proc = GetProcAddress(module, name);
        if (!proc) throw std::runtime_error("SQLite thiếu hàm bắt buộc.");
        Function function;
        static_assert(sizeof(function) == sizeof(proc));
        std::memcpy(&function, &proc, sizeof(proc));
        return function;
    }

public:
    explicit Api(HMODULE handle) : module(handle) {}
    int (*open)(const char*, sqlite3**) = resolve<decltype(open)>("sqlite3_open");
    int (*close)(sqlite3*) = resolve<decltype(close)>("sqlite3_close");
    int (*prepare)(sqlite3*, const char*, int, sqlite3_stmt**, const char**) =
        resolve<decltype(prepare)>("sqlite3_prepare_v2");
    int (*finalize)(sqlite3_stmt*) = resolve<decltype(finalize)>("sqlite3_finalize");
    int (*step)(sqlite3_stmt*) = resolve<decltype(step)>("sqlite3_step");
    int (*reset)(sqlite3_stmt*) = resolve<decltype(reset)>("sqlite3_reset");
    int (*bind)(sqlite3_stmt*, int, const char*, int, void(*)(void*)) =
        resolve<decltype(bind)>("sqlite3_bind_text");
    int (*type)(sqlite3_stmt*, int) = resolve<decltype(type)>("sqlite3_column_type");
    const unsigned char* (*text)(sqlite3_stmt*, int) =
        resolve<decltype(text)>("sqlite3_column_text");
    int (*bytes)(sqlite3_stmt*, int) = resolve<decltype(bytes)>("sqlite3_column_bytes");
    int (*count)(sqlite3_stmt*) = resolve<decltype(count)>("sqlite3_column_count");
    int (*timeout)(sqlite3*, int) = resolve<decltype(timeout)>("sqlite3_busy_timeout");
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
