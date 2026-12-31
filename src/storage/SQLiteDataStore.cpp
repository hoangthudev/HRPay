#include "storage/SQLiteDataStore.h"
#include "common/ValidationException.h"
#include "storage/SQLiteApi.h"

#include <algorithm>
#include <filesystem>
#include <iterator>
#include <limits>

namespace hr {
namespace {
using sqlite::api;

[[noreturn]] void fail(const char* message) {
    throw ValidationException("E_STORAGE", message);
}

void require(bool condition) {
    if (!condition) fail("SQLite không thể thực hiện thao tác với dữ liệu HRPay.");
}

void checkSql(int rc) {
    if (rc != sqlite::ok)
        throw ValidationException("E_STORAGE", "Thao tác SQLite thất bại, mã SQLite " +
                                  std::to_string(rc) + ".");
}

// Câu lệnh chỉ nhận SQL nội bộ. Mọi giá trị của Image được gắn qua tham số.
class Statement {
    sqlite3_stmt* stmt = nullptr;
public:
    Statement(sqlite3* db, const Text& sql) {
        checkSql(api().prepare(db, sql.c_str(), -1, &stmt, nullptr));
    }
    ~Statement() { api().finalize(stmt); }
    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    bool next() {
        const int rc = api().step(stmt);
        if (rc == sqlite::row) return true;
        if (rc != sqlite::done) checkSql(rc);
        return false;
    }

    int columns() const { return api().count(stmt); }

    Text value(int index, bool nullable = false) const {
        if (api().type(stmt, index) == sqlite::nullType) {
            require(nullable);
            return "\\N";
        }
        const auto* text = api().text(stmt, index);
        require(text != nullptr);
        return Text(reinterpret_cast<const char*>(text), api().bytes(stmt, index));
    }

    // Các chuỗi thuộc Image sống lâu hơn statement và không bị thay đổi khi ghi.
    void bind(int index, const Text& data, bool nullable = false) {
        require(data.size() <= static_cast<size_t>(std::numeric_limits<int>::max()));
        const char* text = nullable && data == "\\N" ? nullptr : data.c_str();
        checkSql(api().bind(stmt, index, text, static_cast<int>(data.size()), nullptr));
    }

    void execute() {
        require(!next());
        checkSql(api().reset(stmt));
    }
};

void execute(sqlite3* db, const Text& sql) {
    Statement(db, sql).execute();
}

Text scalar(sqlite3* db, const Text& sql) {
    Statement query(db, sql);
    require(query.next());
    return query.value(0);
}

class Transaction {
    sqlite3* db;
public:
    Transaction(sqlite3* connection, bool write) : db(connection) {
        execute(db, write ? "BEGIN IMMEDIATE" : "BEGIN");
    }
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;
    void commit() {
        execute(db, "COMMIT");
        db = nullptr;
    }
    ~Transaction() {
        if (db) {
            try { execute(db, "ROLLBACK"); }
            catch (...) { /* Giữ ngoại lệ gốc nếu SQLite đã tự hủy giao dịch. */ }
        }
    }
};

// Thứ tự cha trước con khi thêm. TEXT giữ nguyên số 0 đầu và độ chính xác
// do các Manager đã xuất. Các cột tùy chọn của result dùng \N trong Image.
struct Table {
    Text name;
    int width;
    Text definition;
    bool nullable(int column) const {
        return name == "result" && (column == 3 || (column >= 8 && column <= 12));
    }
};

const Table tables[] = {
    {"employee", 10,
     "id TEXT PRIMARY KEY NOT NULL, name TEXT NOT NULL, cid TEXT NOT NULL, phone TEXT NOT NULL,"
     "status TEXT NOT NULL CHECK(status IN ('Active','Resigned')), "
     "kind TEXT NOT NULL CHECK(kind IN ('Full-time','Part-time','Sales')), "
     "base TEXT NOT NULL, allowance TEXT NOT NULL, hourly TEXT NOT NULL, commission TEXT NOT NULL"},
    {"work", 5,
     "n TEXT PRIMARY KEY NOT NULL, id TEXT NOT NULL REFERENCES employee(id), "
     "day TEXT NOT NULL, hours TEXT NOT NULL, deleted TEXT NOT NULL CHECK(deleted IN ('0','1'))"},
    {"sales", 3,
     "id TEXT NOT NULL REFERENCES employee(id), period TEXT NOT NULL, amount TEXT NOT NULL,"
     "PRIMARY KEY(id,period)"},
    {"month_sheet", 3,
     "period TEXT PRIMARY KEY NOT NULL, total TEXT NOT NULL, stale TEXT NOT NULL CHECK(stale IN ('0','1'))"},
    {"result", 15,
     "id TEXT NOT NULL REFERENCES employee(id), period TEXT NOT NULL, scope TEXT NOT NULL,"
     "sheet TEXT REFERENCES month_sheet(period), name TEXT NOT NULL, kind TEXT NOT NULL,"
     "hours TEXT NOT NULL, standard TEXT NOT NULL, sales TEXT, base TEXT, allowance TEXT,"
     "hourly TEXT, commission TEXT, amount TEXT NOT NULL, rule TEXT NOT NULL,"
     "PRIMARY KEY(id,period,scope),"
     "CHECK((scope='I' AND sheet IS NULL) OR (scope='M' AND sheet IS NOT NULL AND sheet=period)),"
     "CHECK((kind='F' AND base IS NOT NULL AND allowance IS NOT NULL AND hourly IS NULL "
     "AND commission IS NULL AND sales IS NULL) OR "
     "(kind='P' AND base IS NULL AND allowance IS NULL AND hourly IS NOT NULL "
     "AND commission IS NULL AND sales IS NULL) OR "
     "(kind='S' AND base IS NOT NULL AND allowance IS NULL AND hourly IS NULL "
     "AND commission IS NOT NULL AND sales IS NOT NULL))"}
};

void checkVersion(sqlite3* db) {
    if (scalar(db, "PRAGMA application_id") != "1213354073" ||
        scalar(db, "PRAGMA user_version") != "1")
        fail("Tệp không phải cơ sở dữ liệu HRPay phiên bản 1.");
}

void initialize(sqlite3* db) {
    checkSql(api().timeout(db, 1500));
    execute(db, "PRAGMA foreign_keys=ON");
    require(scalar(db, "PRAGMA foreign_keys") == "1");
    if (scalar(db, "PRAGMA application_id") != "0") {
        checkVersion(db);
        return;
    }
    Transaction tx(db, true);
    if (scalar(db, "SELECT count(*) FROM sqlite_master WHERE name NOT LIKE 'sqlite_%'") == "0" &&
        scalar(db, "PRAGMA user_version") == "0" && scalar(db, "PRAGMA application_id") == "0") {
        for (const auto& table : tables)
            execute(db, "CREATE TABLE " + table.name + "(" + table.definition + ")");
        execute(db, "CREATE UNIQUE INDEX active_day ON work(id,day) WHERE deleted='0'");
        execute(db, "CREATE UNIQUE INDEX active_cid ON employee(cid) WHERE status='Active'");
        // Phân biệt một nhóm rỗng với nhóm không có trong Image.
        execute(db, "CREATE TABLE hrpay_groups(name TEXT PRIMARY KEY NOT NULL)");
        execute(db, "PRAGMA application_id=1213354073");
        execute(db, "PRAGMA user_version=1");
    }
    checkVersion(db);
    tx.commit();
}

bool known(const Text& key) {
    return std::any_of(std::begin(tables), std::end(tables),
                       [&](const Table& t) { return key == t.name; });
}

} // namespace

SQLiteDataStore::SQLiteDataStore(const Text& path) : databasePath(path) {}

sqlite3* SQLiteDataStore::connection() const {
    if (db) return db;
    if (databasePath.empty() || databasePath.find('\0') != Text::npos)
        fail("Đường dẫn SQLite không hợp lệ.");
    const auto parent = std::filesystem::u8path(databasePath).parent_path();
    if (!parent.empty()) {
        std::error_code error;
        std::filesystem::create_directories(parent, error);
        if (error) fail("Không tạo được thư mục dữ liệu.");
    }
    sqlite3* opened = nullptr;
    const int rc = api().open(databasePath.c_str(), &opened);
    std::unique_ptr<sqlite3, decltype(api().close)> guard(opened, api().close);
    if (rc != sqlite::ok) fail("Không mở được SQLite.");
    initialize(opened);
    db = guard.release();
    return db;
}

SQLiteDataStore::~SQLiteDataStore() noexcept {
    if (db) api().close(db);
}

void SQLiteDataStore::close() {
    if (db) {
        require(api().close(db) == sqlite::ok);
        db = nullptr;
    }
}

namespace {
Image readImage(sqlite3* handle) {
    Image image;
    Statement groups(handle, "SELECT name FROM hrpay_groups");
    while (groups.next()) {
        auto key = groups.value(0);
        require(known(key));
        image.emplace(key, Rows{});
    }
    require(!Statement(handle, "PRAGMA foreign_key_check").next());
    for (const auto& table : tables) {
        Statement query(handle, "SELECT * FROM " + table.name + " ORDER BY rowid");
        require(query.columns() == table.width);
        auto target = image.find(table.name);
        while (query.next()) {
            require(target != image.end());
            Row row;
            for (int i = 0; i < table.width; ++i)
                row.push_back(query.value(i, table.nullable(i)));
            target->second.push_back(std::move(row));
        }
    }
    return image;
}
} // namespace

Image SQLiteDataStore::load() const {
    auto* handle = connection();
    Transaction tx(handle, false);
    checkVersion(handle);
    auto image = readImage(handle);
    tx.commit();
    return image;
}

void SQLiteDataStore::save(const Image& image) {
    write(image, nullptr);
}

void SQLiteDataStore::saveIfUnchanged(const Image& image, const Image& expected) {
    write(image, &expected);
}

void SQLiteDataStore::write(const Image& image, const Image* expected) {
    for (const auto& entry : image)
        if (!known(entry.first)) fail("Image chứa nhóm dữ liệu chưa được hỗ trợ.");
    auto* handle = connection();
    Transaction tx(handle, true);
    checkVersion(handle);
    if (expected && readImage(handle) != *expected) {
        throw ValidationException("E_CONFLICT",
            "Dữ liệu đã thay đổi ở phiên khác. Hãy mở lại HRPay trước khi sửa tiếp.");
    }
    for (auto it = std::rbegin(tables); it != std::rend(tables); ++it)
        execute(handle, "DELETE FROM " + it->name);
    execute(handle, "DELETE FROM hrpay_groups");
    Statement group(handle, "INSERT INTO hrpay_groups VALUES(?)");
    for (const auto& table : tables) {
        const auto source = image.find(table.name);
        if (source == image.end()) continue;
        group.bind(1, table.name);
        group.execute();
        Text params = "?";
        for (int i = 1; i < table.width; ++i) params += ",?";
        Statement insert(handle, "INSERT INTO " + table.name + " VALUES(" + params + ")");
        for (const auto& row : source->second) {
            if (row.size() != static_cast<size_t>(table.width))
                throw ValidationException("E_STORAGE_ROW", "Số cột không đúng trong bảng " + table.name);
            for (int i = 0; i < table.width; ++i)
                insert.bind(i + 1, row[i], table.nullable(i));
            insert.execute();
        }
    }
    tx.commit();
}

} // namespace hr
