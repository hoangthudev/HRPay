#include <functional>
#include "attendance/AttendanceManager.h"
#include "common/ValidationException.h"
#include "payroll/PayrollRecord.h"
#include "storage/SQLiteDataStore.h"
#include "storage/SQLiteApi.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <type_traits>

namespace {
using namespace hr;
namespace fs = std::filesystem;

static_assert(!std::is_copy_constructible_v<SQLiteDataStore>);
static_assert(!std::is_copy_assignable_v<SQLiteDataStore>);

int total = 0, failed = 0;

void section(const Text& title) {
    std::cout << "\n## " << title << "\n\n"
              << "| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |\n"
              << "| --- | --- | --- | --- | --- | --- |\n";
}

void check(const Text& id, const Text& feature, const Text& input,
           const Text& expected, const Text& actual) {
    ++total;
    if (expected != actual) ++failed;
    std::cout << "| " << id << " | " << feature << " | " << input << " | "
              << expected << " | " << actual << " | " << (expected == actual ? "PASS" : "FAIL") << " |\n";
}

Text code(const std::function<void()>& action) {
    try { action(); return "OK"; }
    catch (const ValidationException& e) { return e.getErrorCode(); }
}

Text match(bool ok) { return ok ? "Khớp" : "Khác"; }

// Tạo điều kiện bên ngoài lớp lưu trữ, ví dụ kết nối khác đang giữ khóa ghi.
void sql(sqlite3* db, const char* statement) {
    const auto& api = sqlite::api();
    sqlite3_stmt* stmt = nullptr;
    if (api.prepare(db, statement, -1, &stmt, nullptr) != sqlite::ok)
        throw std::runtime_error("Không chuẩn bị được dữ liệu thử.");
    std::unique_ptr<sqlite3_stmt, decltype(api.finalize)> guard(stmt, api.finalize);
    if (api.step(stmt) != sqlite::done)
        throw std::runtime_error("Không thiết lập được dữ liệu thử.");
}

auto openFixture(const Text& path) {
    const auto& api = sqlite::api();
    sqlite3* db = nullptr;
    const int rc = api.open(path.c_str(), &db);
    std::unique_ptr<sqlite3, decltype(api.close)> guard(db, api.close);
    if (rc != sqlite::ok) throw std::runtime_error("Không mở được tệp thử.");
    return guard;
}

void run(const fs::path& root) {
    const PayPeriod period(12, 2026);
    SalaryUpdateInput part, sales, full;
    part.hasHourlyRate = true;
    part.hourlyRate = 35000;
    sales.hasBaseSalary = sales.hasCommissionRate = true;
    sales.baseSalary = 7000000;
    sales.commissionRate = 5;
    full.hasBaseSalary = full.hasAllowance = true;
    full.baseSalary = 8000000;
    full.allowance = 0;

    section("01   Bản chụp kết quả lương");
    SalaryUpdateInput cfg = part;
    Text name = "An An";
    PayrollRecord record("NV001", name, "Part-time", period, SalaryInput(7.5, period),
                         cfg, 262500, "CAL1");
    name = "Ten Moi";
    cfg.hourlyRate = 40000;
    check("PR01", "Định danh bản chụp", "NV001, kỳ 12/2026", "Khớp",
          match(record.employee() == "NV001" && record.getPeriod().key() == "2026-12" &&
                record.getTypeName() == "Part-time" && record.getRule() == "CAL1"));
    check("PR02", "Đổi tên nguồn", "An An thành Ten Moi", "An An", record.getName());
    check("PR03", "Đổi đơn giá nguồn", "35.000 thành 40.000", "35000",
          std::to_string(record.getSalaryInfo().hourlyRate));
    check("PR04", "Đọc tiền đã lưu", "7,5 giờ, 35.000 đồng/giờ", "262500", std::to_string(record.pay()));
    check("PR05", "Giờ và doanh số", "Part-time, 7,5 giờ", "Khớp",
          match(record.getInput().getTotalHours() == 7.5 && !record.getInput().hasSales()));
    PayrollRecord zero("NV002", "Chi An", "Sales", period, SalaryInput(8, period, 0),
                       sales, 7000000, "CAL1");
    check("PR06", "Doanh số bằng 0", "Sales có nhập 0", "0", std::to_string(zero.getInput().getSalesAmount()));
    check("PR07", "Phụ cấp bằng 0", "Full-time, có cờ phụ cấp", "OK", code([&] {
        PayrollRecord("NV003", "My An", "Full-time", period, SalaryInput(216, period), full, 8000000, "CAL1");
    }));

    section("02   Từ chối bản chụp không hợp lệ");
    auto invalid = [&](const Text& id, const Text& feature, const Text& value, const SalaryInput& in,
                       const SalaryUpdateInput& config, Money amount, const Text& rule) {
        check(id, feature, value, "E_PAY_DATA", code([&] {
            PayrollRecord("NV002", "Chi An", "Sales", period, in, config, amount, rule);
        }));
    };
    const SalaryInput input(8, period, 0);
    invalid("PR08", "Thiếu doanh số", "Sales, chỉ truyền giờ", SalaryInput(8, period), sales, 1, "CAL1");
    invalid("PR09", "Không có công", "0 giờ", SalaryInput(0, period, 0), sales, 0, "CAL1");
    invalid("PR10", "Sai giờ chuẩn", "192 thay vì 216", SalaryInput(8, PayPeriod(2, 2026), 0), sales, 1, "CAL1");
    invalid("PR11", "Sai loại cấu hình", "Sales dùng đơn giá giờ", input, part, 1, "CAL1");
    invalid("PR12", "Số tiền âm", "−1 đồng", input, sales, -1, "CAL1");
    invalid("PR13", "Thiếu phiên bản", "Quy tắc rỗng", input, sales, 1, "");
    cfg = sales;
    cfg.commissionRate = std::numeric_limits<double>::infinity();
    invalid("PR14", "Tỷ lệ vô cực", "Hoa hồng +Inf", input, cfg, 1, "CAL1");

    section("03   Mở tệp và khôi phục dữ liệu thật của các lớp quản lý");
    const Text path = (root / fs::u8path("thử nghiệm") / "hrpay.db").u8string();
    SQLiteDataStore store(path);
    check("DB01", "Tự tạo tệp mới", "Thư mục tiếng Việt", "0 nhóm", std::to_string(store.load().size()) + " nhóm");
    Image empty{{"employee", {}}, {"work", {}}};
    store.save(empty);
    check("DB02", "Giữ nhóm rỗng", "employee và work rỗng", "Khớp", match(store.load() == empty));
    EmployeeManager people;
    people.add("NV001", "An An", "000000000001", "0900000001", "Part-time", part);
    people.add("NV002", "Chi An", "000000000002", "0900000002", "Sales", sales);
    people.add("NV003", "My An", "000000000003", "0900000003", "Full-time", full);
    AttendanceManager time;
    const WorkDate day(1, 12, 2026);
    time.add(people, "NV001", day, 8);
    time.erase(people, "NV001", day);
    time.add(people, "NV001", day, 7.5);
    time.add(people, "NV002", day, 8);
    people.removeOrResign("NV001", true);
    Image image;
    people.dump(image);
    time.dump(image);
    const Text none = "\\N";
    image["sales"] = {{"NV002","2026-12","0"}};
    image["month_sheet"] = {{"2026-12","7262500","1"}};
    image["result"] = {
        {"NV001","2026-12","I",none,"An An","P","7.5","216",none,none,none,"35000",none,"262500","CAL1"},
        {"NV001","2026-12","M","2026-12","An An","P","7.5","216",none,none,none,"35000",none,"262500","CAL1"},
        {"NV002","2026-12","M","2026-12","Chi An","S","8","216","0","7000000",none,none,"5","7000000","CAL1"}
    };
    store.save(image);
    store.close();
    store.close();
    SQLiteDataStore reader(path);
    const auto loaded = reader.load();
    check("DB03", "Mở bằng kết nối khác", "5 nhóm sau khi đóng", "Khớp", match(loaded == image));
    check("DB04", "Mở lại sau hai lần đóng", "load() trên đối tượng cũ", "Khớp", match(store.load() == image));
    EmployeeManager restored;
    restored.restore(loaded);
    AttendanceManager logs;
    logs.restore(loaded, restored);
    check("DB05", "Khôi phục ba loại", "Part-time, Sales, Full-time", "Khớp",
          match(restored.get("NV001").getTypeName()=="Part-time" && restored.get("NV002").needsSalesAmount()
                && restored.get("NV003").getTypeName()=="Full-time" && restored.list().size()==3));
    check("DB06", "Giữ trạng thái và số 0", "NV001 đã nghỉ", "Khớp",
          match(!restored.get("NV001").isActive() && restored.get("NV001").getCitizenId()=="000000000001"
                && restored.get("NV001").getPhoneNumber()=="0900000001"));
    check("DB07", "Bỏ qua dòng xóa mềm", "Xóa 8 giờ, ghi lại 7,5 giờ", "Khớp",
          match(logs.history("NV001",period).size()==1 && logs.total("NV001",period)==7.5));
    check("DB08", "Kiểm tra doanh số", "NV002 có doanh số 0", "0", loaded.at("sales").at(0).at(2));
    check("DB09", "Giữ cảnh báo kỳ", "Tháng 12 cần tính lại", "1", loaded.at("month_sheet").at(0).at(2));
    check("DB10", "Tách cá nhân và tháng", "NV001 có cả I và M", "Khớp", match(loaded.at("result")==image.at("result")));

    section("04   Ghi lỗi giữa giao dịch và kiểm tra hoàn tác");
    auto reject = [&](const Text& id, const Text& label, const Text& value, Image bad, Text expected="E_STORAGE") {
        const auto result = code([&] { store.save(bad); });
        check(id, label, value, expected + ", giữ cũ",
              result + (reader.load() == image ? ", giữ cũ" : ", đã đổi"));
    };
    auto bad = image;
    bad["employee"].push_back(bad["employee"].front());
    reject("TX01", "Trùng mã nhân viên", "Lặp NV001", bad);
    bad = image;
    bad["work"].push_back({"4","NV999","2026-12-02","8","0"});
    reject("TX02", "Công thiếu nhân viên", "Mã NV999", bad);
    bad = image;
    bad["work"].front()[4] = "0";
    reject("TX03", "Trùng công hiệu lực", "NV001 có hai dòng 01/12", bad);
    bad = image;
    bad["month_sheet"][0][2] = "2";
    reject("TX04", "Sai cờ cảnh báo", "stale = 2", bad);
    bad = image;
    bad["month_sheet"].clear();
    reject("TX05", "Thiếu bảng tháng", "Dòng M thiếu kỳ cha", bad);
    bad = image;
    bad["result"].back().pop_back();
    reject("TX06", "Dòng cuối thiếu cột", "14 thay vì 15 cột", bad, "E_STORAGE_ROW");
    bad = image;
    bad["result"].push_back(bad["result"].back());
    reject("TX07", "Trùng kết quả tháng", "Lặp NV002, tháng 12", bad);
    bad = image;
    bad["unknown"] = {};
    reject("TX08", "Nhóm không hỗ trợ", "unknown", bad);
    {
        auto lock = openFixture(path);
        sql(lock.get(), "BEGIN IMMEDIATE");
        reject("TX09", "Tệp đang có người ghi", "Kết nối khác giữ khóa", {});
        sql(lock.get(), "ROLLBACK");
    }

    section("05   Ghi lại sau lỗi và bảo vệ tệp");
    Image changed = image;
    changed["result"].front()[4] = "Tên cũ 'An'";
    changed["month_sheet"][0][2] = "0";
    store.save(changed);
    check("DB11", "Ghi sau lỗi", "UTF-8, dấu nháy, bỏ cảnh báo", "Khớp", match(reader.load()==changed));
    store.save(changed);
    check("DB12", "Ghi lặp không nhân đôi", "Cùng Image hai lần", "Khớp", match(reader.load()==changed));
    store.save({});
    check("DB13", "Thay toàn bộ bằng rỗng", "Image rỗng trên tệp thử", "0 nhóm",
          std::to_string(reader.load().size()) + " nhóm");
    check("DB14", "Đường dẫn rỗng", "Chuỗi rỗng", "E_STORAGE", code([] { SQLiteDataStore("").load(); }));
    const auto file = root / "other.db";
    std::ofstream(file) << "unrelated";
    check("DB15", "Từ chối tệp sai", "Tệp văn bản", "E_STORAGE", code([&] { SQLiteDataStore(file.u8string()).save(image); }));
    Text content;
    std::ifstream(file) >> content;
    check("DB16", "Bảo toàn tệp sai", "Đọc lại nội dung", "unrelated", content);
    const auto other = (root / "foreign.db").u8string();
    sql(openFixture(other).get(), "CREATE TABLE other(value TEXT)");
    check("DB17", "Từ chối SQLite khác", "Có bảng ngoài HRPay", "E_STORAGE",
          code([&] { SQLiteDataStore(other).save(image); }));
    const auto newer = (root / "newer.db").u8string();
    SQLiteDataStore(newer).save(image);
    sql(openFixture(newer).get(), "PRAGMA user_version=2");
    check("DB18", "Phiên bản chưa hỗ trợ", "user_version = 2", "E_STORAGE",
          code([&] { SQLiteDataStore(newer).save({}); }));
    sql(openFixture(newer).get(), "PRAGMA user_version=1");
    check("DB19", "Dữ liệu sau khi từ chối", "Đọc lại với phiên bản 1", "Khớp",
          match(SQLiteDataStore(newer).load() == image));
}
} // namespace

int main() {
    const auto dir = fs::path("build/d308") / std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    try {
        if (!fs::create_directory(dir)) throw std::runtime_error("Không tạo được thư mục thử riêng.");
        std::cout << "# D3-08 · Bản ghi lương và lưu trữ SQLite\n";
        run(dir);
        std::cout << "\n**D3-08 • " << total - failed << "/" << total << " đạt, " << failed << " lỗi.**\n";
        return failed ? 1 : 0;
    } catch (const std::exception& e) {
        std::cerr << "D3-08: " << e.what() << '\n';
        return 1;
    }
}
