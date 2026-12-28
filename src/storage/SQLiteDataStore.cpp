#include "storage/SQLiteDataStore.h"

// Khung khởi động chỉ giữ đường dẫn, chưa mở kết nối SQLite.
hr::SQLiteDataStore::SQLiteDataStore(const Text& path)
    : databasePath(path), db(nullptr) {}

hr::SQLiteDataStore::~SQLiteDataStore() noexcept = default;
