#include <functional>
#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"

#include "storage/SQLiteApi.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace hr;

namespace {
int count = 0, failures = 0;
std::ofstream report("../results.md");

void section(const Text& title) {
    report << "\n## " << title << "\n\n"
           << "| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |\n"
           << "| --- | --- | --- | --- | --- | --- |\n";
}

void check(Text id, Text task, Text input, Text expected, Text actual) {
    ++count;
    bool ok = expected == actual;
    if (!ok) ++failures;
    report << "| " << id << " | " << task << " | " << input << " | " << expected
           << " | " << actual << " | " << (ok ? "PASS" : "FAIL") << " |\n";
    std::cout << id << (ok ? " PASS " : " FAIL ") << actual << '\n';
}

Text error(const std::function<void()>& action) {
    try { action(); }
    catch (const ValidationException& e) { return e.getErrorCode(); }

    return "OK";
}

Text match(bool ok) { return ok ? "Khớp" : "Sai"; }

Text read(const Text& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

Text menu(HRPaySystem& app, Text commands) {
    std::istringstream in(commands);
    std::ostringstream out;
    auto oldIn = std::cin.rdbuf(in.rdbuf());
    auto oldOut = std::cout.rdbuf(out.rdbuf());
    ConsoleMenu(app).run();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    return out.str();
}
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

} // namespace

int main() try {
    report << "# D3-10 — Kết nối toàn bộ nghiệp vụ\n\n"
              "Chạy từ gốc HRPay bằng PowerShell với lệnh `powershell -NoProfile -ExecutionPolicy Bypass -File .\\tests\\run-d310.ps1`. "
              "Bộ thử dùng lớp thật, SQLite trên đĩa và dữ liệu giả riêng trong build/d310. "
              "Kỳ chính là 12/2026, tiền tính bằng đồng. Khớp nghĩa là mọi điều kiện nêu ở dòng đó đều đúng. "
              "Khi kiểm tra lỗi, đối chiếu cả trạng thái sau thao tác.\n";
    const Text path = "system.db";
    const PayPeriod dec(12,2026), nov(11,2026);
    const WorkDate day(1,12,2026), previous(1,11,2026);
    const Sales sales{{"NV003",1000000}}, zero{{"NV003",0}};
    SalaryUpdateInput full, part, sale;
    full.hasBaseSalary = full.hasAllowance = true;
    full.baseSalary = 2000000;
    full.allowance = 160000;
    part.hasHourlyRate = true;
    part.hourlyRate = 35000;
    sale.hasBaseSalary = sale.hasCommissionRate = true;
    sale.baseSalary = 7000000;
    sale.commissionRate = 5;

    HRPaySystem app(path);
    app.load();
    SQLiteDataStore reader(path);
    section("A — Khởi tạo, thêm, tìm và sửa hồ sơ");
    check("A01","Mở lần đầu","Tệp mới, danh sách rỗng","0",std::to_string(app.list().size()));
    app.add("NV003","Chi An","000000000003","0900000003","Sales",sale);
    app.add("NV001","An An","000000000001","0900000001","Full-time",full);
    app.add("NV002","Binh An","000000000002","0900000002","Part-time",part);
    check("A02","Thêm ba loại","Danh sách tăng dần và SQLite có đủ 5 nhóm","Khớp",
          match(app.list()==Ids{"NV001","NV002","NV003"} && reader.load().size()==5));
    check("A03","Tra cứu","Tên Bình và loại Sales lần lượt trả NV002 và NV003","Khớp",
          match(app.search("name","Bình")==Ids{"NV002"} && app.search("type","Sales")==Ids{"NV003"}));
    auto before = reader.load();
    auto status = error([&]{app.add("NV004","My An","000000000001","0900000004","Sales",sale);});
    check("A04","Trùng CCCD đang làm","Dùng CCCD NV001, giữ 3 hồ sơ và dữ liệu đĩa","CC5, Khớp",
          status+", "+match(app.list().size()==3 && reader.load()==before));
    auto invalid = part;
    invalid.hourlyRate = 0;
    status = error([&]{app.edit("NV002","Ten Moi","000000000002","0900000002",&invalid);});
    check("A05","Sửa nhiều trường","Tên mới, đơn giá 0, giữ tên Binh An và dữ liệu đĩa","DG3, Khớp",
          status+", "+match(app.get("NV002").getFullName()=="Binh An" && reader.load()==before));
    app.add("NV004","My An","000000000004","0900000004","Part-time",part);
    app.removeOrResign("NV004");
    check("A06","Xóa hẳn","NV004 chưa có lịch sử, mở lại không tìm thấy","MA4",
          error([&]{app.load(); app.get("NV004");}));

    section("B — Chấm công, nghỉ việc và tái tuyển");
    app.log("NV001",day,8);
    app.log("NV002",day,7.5);
    app.log("NV003",day,1);
    app.log("NV002",previous,2);
    before = reader.load();
    status = error([&]{app.log("NV002",day,5);});
    check("B01","Chặn trùng ngày","Giữ 7,5 giờ và dữ liệu đĩa","NG5, Khớp",
          status+", "+match(app.hours("NV002",dec)==7.5 && reader.load()==before));
    app.erase("NV002",day);
    app.load();
    check("B02","Xóa mềm","Tháng 12 trống, tháng 11 còn 2 giờ và SQLite giữ 4 dòng","Khớp",
          match(app.history("NV002",dec).empty() && app.hours("NV002",nov)==2 &&
                reader.load().at("work").size()==4));
    app.log("NV002",day,6);
    check("B03","Ghi lại ngày đã xóa","Chỉ 1 dòng hiệu lực, 6 giờ","Khớp",
          match(app.history("NV002",dec).size()==1 && app.hours("NV002",dec)==6));
    app.add("NV004","My An","000000000004","0900000004","Part-time",part);
    app.log("NV004",day,1);
    app.erase("NV004",day);
    app.removeOrResign("NV004");
    check("B04","Giữ hồ sơ có công đã xóa","NV004 đã nghỉ, vẫn có lịch sử","Khớp",
          match(!app.get("NV004").isActive() && app.hasHistory("NV004")));
    app.removeOrResign("NV001");
    check("B05","Khóa sửa sau nghỉ","Sửa công NV001 đã nghỉ","MA5",
          error([&]{app.revise("NV001",day,1);}));
    app.add("NV005","An An","000000000001","0900000001","Sales",sale);
    app.load();
    check("B06","Tái tuyển đổi loại","NV005 Sales mới có 0 giờ, NV001 Full-time cũ giữ 8 giờ","Khớp",
          match(app.get("NV005").isActive() && app.get("NV005").needsSalesAmount() &&
                app.hours("NV005",dec)==0 && !app.get("NV001").isActive() &&
                app.get("NV001").getTypeName()=="Full-time" && app.hours("NV001",dec)==8));

    section("C — Tính lương, liên kết kỳ và báo cáo");
    check("C01","Lọc Sales theo công","Chỉ NV003 có công, bỏ NV005","Khớp",
          match(app.requiredSales(dec,"")==Ids{"NV003"}));
    app.runOne(dec,"NV003",sales);
    app.runMonth(nov,{});
    app.runMonth(dec,sales);
    check("C02","Hai kỳ độc lập","Tháng 11 có 70000, tháng 12 cộng 80000 + 210000 + 7050000",
          "70000 và 7340000",std::to_string(app.total(nov))+" và "+std::to_string(app.total(dec)));
    app.close();
    app.load();
    auto image = reader.load();
    check("C03","Đóng rồi nạp lại","5 hồ sơ, 6 dòng công, 1 doanh số, 2 kỳ, 5 kết quả","Khớp",
          match(image.at("employee").size()==5 && image.at("work").size()==6 &&
                image.at("sales").size()==1 && image.at("month_sheet").size()==2 &&
                image.at("result").size()==5 && app.savedSales(dec)==sales && app.total(dec)==7340000));
    app.revise("NV002",day,6);
    check("C04","Giữ nguyên công","Sửa 6 thành 6, cả hai kỳ vẫn mới","Khớp",
          match(!app.stale(nov) && !app.stale(dec)));
    part.hourlyRate=40000;
    app.edit("NV002","Binh Moi","000000000002","0900000002",&part);
    app.load();
    check("C05","Đổi đơn giá liên kỳ","Hai kỳ cảnh báo, bảng cũ giữ tên và đơn giá","Khớp",
          match(app.stale(nov) && app.stale(dec) && app.sheet(dec)[1].getName()=="Binh An" &&
                app.sheet(dec)[1].getSalaryInfo().hourlyRate==35000));
    app.runMonth(dec,sales);
    check("C06","Lập lại riêng tháng 12","Tổng 7370000, chỉ tháng 11 còn cảnh báo","Khớp",
          match(app.total(dec)==7370000 && app.stale(nov) && !app.stale(dec)));
    app.runOne(dec,"NV003",zero);
    before=reader.load();
    app.exportMonth(dec,"out");
    check("C07","Xuất bản chụp cũ","CSV có tổng 7370000, cờ 1, SQLite không đổi","Khớp",
          match(read("out/BangLuong_12_2026.csv").find("TONG,,,,,,7370000,1")!=Text::npos &&
                reader.load()==before && app.savedSales(dec)==zero));
    app.runMonth(dec,zero);
    check("C08","Lập lại theo doanh số 0","80000 + 240000 + 7000000","7320000",std::to_string(app.total(dec)));

    section("D — Lỗi ghi, hoàn tác và hai phiên cùng mở");
    before=reader.load();
    auto external=openFixture(path);
    sql(external.get(),"BEGIN IMMEDIATE");
    status=error([&]{app.revise("NV002",day,9);});
    sql(external.get(),"ROLLBACK");
    check("D01","SQLite bị khóa","Giữ 6 giờ, cờ tắt và dữ liệu đĩa","E_STORAGE, Khớp",
          status+", "+match(app.hours("NV002",dec)==6 && !app.stale(dec) && reader.load()==before));
    sql(external.get(),"CREATE TRIGGER block_result BEFORE INSERT ON result BEGIN SELECT RAISE(ABORT,'test'); END");
    status=error([&]{app.runOne(dec,"NV003",sales);});
    sql(external.get(),"DROP TRIGGER block_result");
    check("D02","Lỗi ở nhóm cuối","Ghi kết quả cá nhân lỗi, giữ doanh số 0, cờ tắt và đủ 5 nhóm","E_STORAGE, Khớp",
          status+", "+match(app.savedSales(dec)==zero && !app.stale(dec) && reader.load()==before));
    HRPaySystem second(path);
    second.load();
    app.revise("NV002",day,9);
    auto latest=reader.load();
    check("D03","Ghi lại sau lỗi","Giờ mới và cảnh báo cùng được lưu","Khớp",
          match(app.stale(dec) && latest!=before && app.hours("NV002",dec)==9));
    status=error([&]{second.runMonth(dec,sales);});
    check("D04","Chặn phiên cũ","Phiên thứ hai giữ 6 giờ, đĩa giữ bản 9 giờ","E_CONFLICT, Khớp",
          status+", "+match(second.hours("NV002",dec)==6 && !second.stale(dec) && reader.load()==latest));
    second.load();
    second.runMonth(dec,zero);
    app.load();
    check("D05","Nạp lại rồi tính","Hai phiên cùng thấy tổng 7440000 và hết cảnh báo tháng 12","Khớp",
          match(second.total(dec)==7440000 && app.total(dec)==7440000 && !app.stale(dec)));
    HRPaySystem unopened(path);
    before=reader.load();
    status=error([&]{unopened.add("NV006","Mai An","000000000006","0900000006","Sales",sale);});
    check("D06","Chưa nạp tệp có dữ liệu","Không ghi đè tệp đã có hồ sơ","E_CONFLICT, Khớp",
          status+", "+match(reader.load()==before));

    section("E — Nạp lỗi và khôi phục nguyên vẹn");
    auto reject=[&](Text id, Text task, Text input, Text expected, Image bad) {
        reader.save(bad);
        const auto result=error([&]{app.load();});
        check(id,task,input,expected+", Khớp",result+", "+match(
              app.list().size()==5 && app.get("NV002").getFullName()=="Binh Moi" &&
              app.hours("NV002",dec)==9 && app.total(dec)==7440000 &&
              !app.stale(dec) && app.stale(nov) && reader.load()==bad));
    };
    auto bad=before;
    bad["employee"][0][1]="";
    reject("E01","Sai hồ sơ","Tên rỗng, giữ bộ nhớ và tệp đầu vào","HT1",bad);
    bad=before;
    bad["work"][0][3]="25";
    reject("E02","Sai công","25 giờ một ngày, giữ bộ nhớ và tệp đầu vào","SG4",bad);
    bad=before;
    bad["work"][0][3]="7";
    reject("E03","Giờ lệch bảng chưa cảnh báo","Đổi 8 thành 7, giữ bộ nhớ và tệp đầu vào","E_PAY_DATA",bad);
    bad=before;
    for(auto& row:bad["employee"]) if(row[0]=="NV002") row[8]="41000";
    reject("E04","Lệch cấu hình","Đổi đơn giá ngoài ứng dụng, giữ bộ nhớ và tệp đầu vào","E_PAY_DATA",bad);
    bad=before;
    for(auto& row:bad["month_sheet"]) if(row[0]==dec.key()) row[1]="440000";
    bad["result"].erase(std::remove_if(bad["result"].begin(),bad["result"].end(),
        [](const Row& r){return r[2]=="M" && r[0]=="NV003";}),bad["result"].end());
    reject("E05","Thiếu nhân viên có công","Bỏ NV003 và sửa tổng cho khớp, giữ bộ nhớ và tệp đầu vào","E_PAY_DATA",bad);
    reader.save(before);
    app.load();
    app.runMonth(nov,{});
    check("E06","Phục hồi sau nạp lỗi","Tháng 11 cập nhật 80000, tháng 12 giữ 7440000","Khớp",
          match(app.total(nov)==80000 && !app.stale(nov) && app.total(dec)==7440000));

    section("F — Menu thật qua hai lần mở");
    HRPaySystem ui("menu.db");
    ui.load();
    auto output=menu(ui,"1\n1.1\nNV001\n3\nAn An\n000000000001\n0900000001\n7000000\n5\n0\n"
                        "2\n2.1\nnv001\n01/12/2026\n8\n0\n3\n3.2\n12/2026\n1000000\n0\n0\n");
    check("F01","Đi từ menu 1 đến 3","Tạo Sales, ghi 8 giờ, lập bảng 7050000","Khớp",
          match(output.find("7050000")!=Text::npos && ui.total(dec)==7050000));
    ui.close();
    HRPaySystem again("menu.db");
    again.load();
    output=menu(again,"3\n3.3\n12/2026\n3.4\n12/2026\n0\n0\n");
    check("F02","Xem và xuất sau mở lại","Màn hình và CSV có 7050000, cờ 0","Khớp",
          match(output.find("7050000")!=Text::npos &&
                read("exports/BangLuong_12_2026.csv").find("TONG,,,,,,7050000,0")!=Text::npos));
    report << "\n**Kết quả " << count-failures << "/" << count << " đạt.**\n";
    report.close();
    std::cout << count-failures << "/" << count << '\n';
    return failures || !report;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
