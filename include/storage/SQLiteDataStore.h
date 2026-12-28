#pragma once

// D3-08 • Thiên
// Quản lý kết nối SQLite và ghi dữ liệu trong một giao dịch. Hoàn tác nếu ghi lỗi.

#include "../common/Types.h"

namespace hr {

class SQLiteDataStore {
private:
    Text databasePath;
    sqlite3* db;

public:
    explicit SQLiteDataStore(const Text& path);
    ~SQLiteDataStore() noexcept;
    SQLiteDataStore(const SQLiteDataStore&) = delete;
    SQLiteDataStore& operator=(const SQLiteDataStore&) = delete;
    Image load() const;
    void save(const Image& image);
    void close();
};

} // namespace hr
