#include <functional>
#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"

#include <filesystem>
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
    catch (const std::runtime_error&) { return "I/O"; }
    return "OK";
}

Text match(bool ok) { return ok ? "Khớp" : "Sai"; }

Text read(const Text& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

Text menu(HRPaySystem& app, Text commands) {
    std::istringstream in("3\n" + commands + "0\n0\n");
    std::ostringstream out;
    auto oldIn = std::cin.rdbuf(in.rdbuf());
    auto oldOut = std::cout.rdbuf(out.rdbuf());
    ConsoleMenu(app).run();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    return out.str();
}
} // namespace

int main() {
    report << "# D3-09 — Quản lý tính lương và xuất báo cáo\n\n"
              "Chạy từ thư mục gốc bằng `powershell -NoProfile -ExecutionPolicy Bypass -File .\\tests\\run-d309.ps1`. "
              "Mỗi lần chạy dùng SQLite riêng trong build/d309 và các lớp thật của src. "
              "Dữ liệu giả chủ yếu ở tháng 12/2026, giờ chuẩn 216, tiền tính bằng đồng. "
              "Khớp nghĩa là mọi điều kiện mô tả ở dòng đó đều đúng. I/O là lỗi ghi tệp.\n";
    const PayPeriod p(12, 2026), nov(11, 2026);
    const WorkDate day(1, 12, 2026), earlier(1, 11, 2026);
    HRPaySystem app("test.db");
    app.load();
    SalaryUpdateInput part, full, sales;
    part.hasHourlyRate = true;
    part.hourlyRate = 35001;
    full.hasBaseSalary = full.hasAllowance = true;
    full.baseSalary = 2000000;
    full.allowance = 160000;
    sales.hasBaseSalary = sales.hasCommissionRate = true;
    sales.baseSalary = 7000000;
    sales.commissionRate = 5;
    app.add("NV001","An An","000000000001","0900000001","Part-time",part);
    app.add("NV002","Binh An","000000000002","0900000002","Full-time",full);
    app.add("NV003","Chi An","000000000003","0900000003","Sales",sales);
    app.add("NV004","Dung An","000000000004","0900000004","Sales",sales);
    app.log("NV001", day, 7.5);
    app.log("NV002", day, 8);
    app.log("NV003", day, 1);
    app.removeOrResign("NV002");
    const Sales ten{{"NV003",10}}, zero{{"NV003",0}};
    section("3.1 — Lương cá nhân và doanh số");
    check("A01","Lọc Sales có công","NV003 có 1 giờ, NV004 không có công","NV003",
          app.requiredSales(p,"") == Ids{"NV003"} ? "NV003" : "Sai");
    check("A02","Giờ lẻ Part-time","NV001, 7,5 × 35001","262508",std::to_string(app.runOne(p,"NV001",{}).pay()));
    check("A03","Thiếu giờ","NV004","E_PAY_HOURS",error([&]{app.runOne(p,"NV004",{});}));
    check("A04","Thiếu doanh số","NV003, bỏ trống","DS1",error([&]{app.runOne(p,"NV003",{});}));
    check("A05","Doanh số âm","NV003, −1","DS3",error([&]{app.runOne(p,"NV003",{{"NV003",-1}});}));
    check("A06","Doanh số sai đối tượng","Gửi doanh số NV003 cho NV001","DS2",error([&]{app.runOne(p,"NV001",ten);}));
    check("A07","Doanh số bằng 0","NV003, 1 giờ, cơ bản 7000000","7000000",std::to_string(app.runOne(p,"NV003",zero).pay()));
    check("A08","Xem khi chỉ có 3.1","Chưa lập tháng","SHEET",error([&]{app.sheet(p);}));
    check("A09","Xuất khi chỉ có 3.1","Chưa lập tháng","SHEET",error([&]{app.exportMonth(p,"exports");}));

    section("3.2 — Lập bảng tháng");
    check("B01","Kỳ trống","11/2026","E_PAY_EMPTY",error([&]{app.runMonth(nov,{});}));
    app.runMonth(p,ten);
    check("B02","Lọc theo công và sắp mã","Có NV002 đã nghỉ, bỏ NV004","Khớp",
          match(app.sheet(p).size()==3 && app.sheet(p)[0].employee()=="NV001" &&
                app.sheet(p)[1].employee()=="NV002" && app.sheet(p)[2].employee()=="NV003"));
    const PayPeriod feb(2, 2026);
    HRPaySystem comparison("comparison.db");
    comparison.load();
    comparison.add("NV002","Binh An","000000000002","0900000002","Full-time",full);
    comparison.log("NV002", WorkDate(1, 2, 2026), 8);
    comparison.removeOrResign("NV002");
    comparison.runMonth(feb,{});
    check("B03","Full-time đã nghỉ, chuẩn theo tháng","2160000 × 8 giờ, tháng 2 và 12 lần lượt có 192 và 216 giờ chuẩn",
          "90000 và 80000",std::to_string(comparison.total(feb))+" và "+std::to_string(app.sheet(p)[1].pay()));
    check("B04","Sales làm tròn","7000000 + 10 × 5%","7000001",std::to_string(app.sheet(p)[2].pay()));
    check("B05","Cộng sau làm tròn","262508 + 80000 + 7000001","7342509",std::to_string(app.total(p)));
    check("B06","Tách doanh số theo kỳ","Tháng 11 trống, tháng 12 có 10","Khớp",
          match(app.savedSales(nov).empty() && app.savedSales(p)==ten));

    section("3.3 — Bản chụp, cảnh báo và lưu SQLite");
    app.runOne(p,"NV003",ten);
    check("C01","Giữ doanh số","3.1 nhập lại 10, bảng vẫn mới","Khớp",match(!app.stale(p)));
    app.runOne(p,"NV003",zero);
    check("C02","Đổi doanh số","3.1 đổi về 0, bảng cũ giữ 10 và bật cảnh báo","Khớp",
          match(app.stale(p) && app.sheet(p)[2].getInput().getSalesAmount()==10 && app.savedSales(p)==zero));
    auto code = error([&]{app.runMonth(p,{});});
    check("C03","Lập lại thất bại","Thiếu doanh số, giữ tổng và cảnh báo","DS1, 7342509, 1",
          code+", "+std::to_string(app.total(p))+", "+std::to_string(app.stale(p)));
    app.close();
    HRPaySystem reopened("test.db");
    reopened.load();
    check("C04","Mở lại SQLite","Giữ số 0, cảnh báo, tổng cũ và trạng thái nghỉ","Khớp",
          match(reopened.savedSales(p)==zero && reopened.stale(p) && reopened.total(p)==7342509 &&
                !reopened.get("NV002").isActive()));
    SQLiteDataStore db("test.db");
    auto image = db.load();
    check("C05","Tách bản ghi I và M","2 cá nhân, 3 dòng tháng, không trùng khi tính nhiều lần","Khớp",
          match(image.at("result").size()==5 && image.at("month_sheet").size()==1));
    auto corrupt = image;
    corrupt["month_sheet"][0][1]="1";
    db.save(corrupt);
    code = error([&]{app.load();});
    check("C06","Từ chối tổng sai","SQLite ghi tổng 1, bộ nhớ giữ tổng cũ","E_PAY_DATA, 7342509",
          code+", "+std::to_string(app.total(p)));
    db.save(image);
    app.load();

    section("3.4 — Báo cáo CSV");
    const Text file = "exports/BangLuong_12_2026.csv";
    app.exportMonth(p,"exports");
    const Text expected =
        "Ky,MaNV,HoTen,Loai,Gio,GioChuan,DoanhSo,Luong,CanTinhLai\r\n"
        "2026-12,NV001,An An,Part-time,7.5,216,,262508,1\r\n"
        "2026-12,NV002,Binh An,Full-time,8,216,,80000,1\r\n"
        "2026-12,NV003,Chi An,Sales,1,216,10,7000001,1\r\n"
        "2026-12,TONG,,,,,,7342509,1\r\n";
    check("D01","So từng byte CSV","Tên tệp, tiêu đề, 3 dòng cũ, tổng 7342509, cờ 1 và CRLF","Khớp",match(read(file)==expected));
    PayrollRecord quoted("NV001","An, \"Bình\"","Part-time",p,SalaryInput(7.5,p),part,262508,"CAL1");
    PayrollCsvExporter{}.write("quoted",p,{quoted},262508,false);
    check("D02","UTF-8 và dấu nháy","Tên có dấu, dấu phẩy và nháy kép","Khớp",
          match(read("quoted/BangLuong_12_2026.csv").find("\"An, \"\"Bình\"\"\"")!=Text::npos));
    std::ofstream(file+".tmp") << "busy";
    code = error([&]{app.exportMonth(p,"exports");});
    check("D03","Lỗi ghi giữ CSV cũ","Tệp tạm tồn tại, CSV không đổi","I/O, Khớp",code+", "+match(read(file)==expected));
    std::filesystem::remove(file+".tmp");

    section("Menu 3 và cập nhật nguồn");
    auto output = menu(app,"3.1\n12/2026\nnv003\nH\n3.3\n12/2026\n3.4\n12/2026\nN\n");
    check("E01","Hủy và xem bảng cũ","H khi nhập, 3.3 cảnh báo, N khi ghi đè","Khớp",
          match(output.find("E_CANCEL")!=Text::npos && output.find("cần tính lại")!=Text::npos &&
                output.find("7342509")!=Text::npos && output.find("Ghi đè")!=Text::npos && read(file)==expected));
    output = menu(app,"3.2\n12/2026\n\n3.4\n12/2026\nY\n");
    check("E02","Lập lại và ghi đè","Enter giữ 0, Y xuất tổng 7342508, cờ 0","Khớp",
          match(!app.stale(p) && app.total(p)==7342508 && read(file).find("7342508,0\r\n")!=Text::npos));
    app.log("NV001",earlier,1);
    app.runMonth(nov,{});
    app.revise("NV001",day,8);
    check("E03","Sửa công đúng kỳ","Tháng 12 cảnh báo, tháng 11 giữ nguyên","Khớp",match(app.stale(p)&&!app.stale(nov)));
    app.runMonth(p,zero);
    app.erase("NV001",earlier);
    code = error([&]{app.runMonth(nov,{});});
    check("E04","Xóa mềm dòng cuối","Tháng 11 giữ 35001 và cảnh báo","E_PAY_EMPTY, Khớp",
          code+", "+match(app.stale(nov)&&app.total(nov)==35001&&!app.stale(p)));
    app.edit("NV001","An Moi","000000000001","0900000001",&part);
    check("E05","Chỉ đổi tên","Bản chụp giữ An An, không bật cảnh báo","Khớp",
          match(!app.stale(p)&&app.sheet(p)[0].getName()=="An An"));
    part.hourlyRate=40000;
    app.edit("NV001","An Moi","000000000001","0900000001",&part);
    check("E06","Đổi đơn giá","Cảnh báo tháng 12, bản chụp giữ 35001","Khớp",
          match(app.stale(p)&&app.sheet(p)[0].getSalaryInfo().hourlyRate==35001));
    app.runMonth(p,zero);
    check("E07","Lấy cấu hình mới","8 × 40000 + 80000 + 7000000","7400000",std::to_string(app.total(p)));
    part.hourlyRate=Money{1}<<60;
    app.edit("NV001","An Moi","000000000001","0900000001",&part);
    code = error([&]{app.runMonth(p,ten);});
    check("E08","Tràn lương cá nhân","8 × 2^60, giữ bảng và doanh số","E_PAY_RANGE, Khớp",
          code+", "+match(app.total(p)==7400000&&app.stale(p)&&app.savedSales(p)==zero));
    app.revise("NV001",day,4);
    sales.baseSalary=Money{1}<<62;
    app.edit("NV003","Chi An","000000000003","0900000003",&sales);
    code = error([&]{app.runMonth(p,zero);});
    check("E09","Tràn tổng quỹ","Hai khoản 2^62, giữ tổng cũ","E_PAY_RANGE, 7400000",
          code+", "+std::to_string(app.total(p)));
    report << "\n**Kết quả " << count-failures << "/" << count << " đạt.**\n";
    report.close();
    std::cout << count-failures << "/" << count << '\n';
    return failures || !report;
}
