#ifndef HRPAY_STORAGE_SQLITE_DATA_STORE_H
#define HRPAY_STORAGE_SQLITE_DATA_STORE_H

// D3-08 • Thiên
// Quản lý kết nối SQLite và ghi dữ liệu trong một giao dịch. Hoàn tác nếu ghi lỗi.

#include "common/Types.h"

namespace hr {

class SQLiteDataStore {
private:
    Text databasePath;
    mutable sqlite3* db = nullptr;
    sqlite3* connection() const;
    void write(const Image& image, const Image* expected);

public:
    explicit SQLiteDataStore(const Text& path);
    ~SQLiteDataStore() noexcept;
    SQLiteDataStore(const SQLiteDataStore&) = delete;
    SQLiteDataStore& operator=(const SQLiteDataStore&) = delete;
    // Mở khi dùng lần đầu. Sau close(), lần đọc/ghi tiếp theo sẽ mở lại.
    Image load() const;
    // Thay toàn bộ dữ liệu bằng một Image đầy đủ trong một giao dịch.
    void save(const Image& image);
    // Đối chiếu và ghi trong cùng giao dịch để tránh ghi đè phiên khác.
    void saveIfUnchanged(const Image& image, const Image& expected);
    void close();
};

} // namespace hr

#endif
