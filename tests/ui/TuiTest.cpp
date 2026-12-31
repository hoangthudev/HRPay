#include "ui/Tui.h"

#include <filesystem>
#include <fstream>
#include <iostream>

using namespace hr;
using namespace hr::tui;

namespace {
std::ofstream report("../results.md");
int count = 0, failures = 0;

void section(const Text& title) {
    report << "\n## " << title << "\n\n"
              "| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |\n"
              "| --- | --- | --- | --- | --- | --- |\n";
}

void check(Text id, Text task, Text input, Text expected, bool ok) {
    ++count;
    if (!ok) ++failures;
    report << "| " << id << " | " << task << " | " << input << " | " << expected
           << " | " << (ok ? "Khớp" : "Sai") << " | " << (ok ? "PASS" : "FAIL") << " |\n";
    std::cout << id << (ok ? " PASS" : " FAIL") << '\n';
}

Text content(const Frame& frame) {
    std::wstring text;
    for (int i=0; i<int(frame.cells.size()); ++i) {
        text += frame.cells[i].ch;
        if ((i+1)%frame.width==0) text += L'\n';
    }
    return utf8(text);
}

struct Driver {
    Screen screen;
    int width = 100, height = 28;
    explicit Driver(HRPaySystem& app) : screen(app) {}
    Text view() { return content(screen.draw(width,height)); }
    bool shows(const Text& s) { return view().find(s) != Text::npos; }
    void key(Key k) { screen.handle({k}); }
    void type(Text s) {
        for (wchar_t c : wide(s)) screen.handle({Key::Character,c});
    }
    void field(Text s) { type(s); key(Key::Enter); }
    void click(int x,int y) {
        view();
        screen.handle({Key::Click,0,x,y});
    }
    void button(Text label) {
        const auto frame = screen.draw(width,height);
        auto pos = wide(content(frame)).find(wide(label));
        if (pos == std::wstring::npos) throw std::runtime_error("Thiếu nút " + label);
        click(int(pos%(width+1)),int(pos/(width+1)));
    }
    void period() {
        key(Key::Period); key(Key::Clear); field("12/2026"); key(Key::Enter);
    }
};
}

int main() try {
    report << "# D3-11 — Giao diện TUI\n\n"
              "Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\\tests\\run-d311.ps1` từ gốc HRPay. "
              "Dùng dữ liệu giả và SQLite thật, mô phỏng sự kiện tại Screen và đọc các ô ký tự của Frame. "
              "Khớp nghĩa là tất cả điều kiện trong cột mong đợi đều đúng. Các ca chạy tuần tự, kỳ chính 12/2026. "
              "Kích thước mặc định 100 × 28. Bộ này không đo màu và phím vật lý của từng terminal.\n";
    HRPaySystem app("ui.db");
    app.load();
    Driver ui(app);
    auto key = [&](Key k){ui.key(k);};
    const Key enter=Key::Enter, esc=Key::Escape;
    section("A — Khung chính, điều hướng và kỳ");
    check("A01","Tổng quan trống","Mở lần đầu","0 hồ sơ, chưa lập bảng",
          ui.shows("0 / 0 hồ sơ") && ui.shows("Chưa lập bảng"));
    ui.width=70; ui.height=18;
    check("A02","Cửa sổ nhỏ","70 × 18","Hướng dẫn 80 × 24",ui.shows("80 × 24"));
    ui.width=80; ui.height=24;
    ui.view(); key(Key::Down); key(enter);
    check("A03","Chọn bằng phím","↓ rồi Enter","Có nút thêm và tìm",ui.shows("F2 Thêm") && ui.shows("F3 Tìm"));
    ui.click(4,9);
    check("A04","Chọn bằng chuột","Bấm Chấm công","Có nút ghi công",ui.shows("F2 Ghi công"));
    ui.width=100; ui.height=28;
    key(Key::Period); key(Key::Clear); ui.field("13/2026"); key(enter);
    check("A05","Kỳ sai","F5, tháng 13","TH3, giữ hộp nhập",ui.shows("TH3") && ui.shows("Chọn kỳ làm việc"));
    key(Key::Clear); ui.field("12/2026"); key(enter);
    check("A06","Sửa kỳ tại ô lỗi","Ctrl+U, 12/2026","Hiện kỳ mới và đóng hộp",ui.shows("12/2026") && !ui.shows("Chọn kỳ làm việc"));

    section("B — Hồ sơ và chỉnh sửa ô");
    ui.type("1"); ui.button("F2 Thêm");
    check("B01","Mở form","Bấm F2 Thêm","Có lương cơ bản và phụ cấp",ui.shows("Lương cơ bản") && ui.shows("Phụ cấp"));
    ui.field("nv001"); key(Key::Right);
    check("B02","Chọn Part-time","→ ở ô loại","Chỉ còn đơn giá",ui.shows("Đơn giá / giờ") && !ui.shows("Phụ cấp") && !ui.shows("Lương cơ bản"));
    key(enter); ui.type("An Xn"); key(Key::Left); key(Key::Backspace); ui.type("A");
    key(Key::Home); ui.type("Z"); key(Key::Home); key(Key::Delete); key(Key::End);
    key(Key::Tab); key(Key::BackTab);
    check("B03","Sửa giữa chuỗi","Home, End, Backspace, Delete, Tab và Shift+Tab","Tên An An",ui.shows("An An"));
    key(enter); ui.field("000000000001"); ui.field("0900000001"); ui.field("0"); key(enter);
    check("B04","Kiểm tra đơn giá","Nhập 0 và lưu","DG3, giữ họ tên, chưa ghi hồ sơ",ui.shows("DG3") && ui.shows("An An") && app.list().empty());
    key(Key::Clear); ui.field("35000"); key(enter);
    check("B05","Lưu hồ sơ","Sửa đơn giá 35000","NV001, Part-time, tên An An",app.list()==Ids{"NV001"} && app.get("NV001").getFullName()=="An An" && ui.shows("Part-time"));
    key(Key::Edit); key(Key::Clear); ui.type("Tam Huy"); key(esc);
    check("B06","Hủy sửa","F4, đổi tên, Esc","Giữ tên cũ",app.get("NV001").getFullName()=="An An");
    key(Key::Edit); key(Key::Clear); ui.type("Binh An"); ui.button("Lưu hồ sơ");
    check("B07","Lưu bằng chuột","Đổi tên Binh An","Bảng hiển thị tên mới",ui.shows("Binh An") && app.get("NV001").getFullName()=="Binh An");
    key(Key::Delete); key(enter);
    check("B08","Hủy xóa mặc định","Del rồi Enter","Hồ sơ còn nguyên",app.list().size()==1);
    key(Key::Add); ui.field("NV002"); key(Key::Left);
    check("B09","Chọn Sales","← từ Full-time","Có hoa hồng, không có phụ cấp",ui.shows("Hoa hồng") && !ui.shows("Phụ cấp"));
    key(enter); ui.field("Chi An"); ui.field("000000000002"); ui.field("0900000002"); ui.field("7000000"); ui.field("5"); key(enter);
    key(Key::Find); ui.field("Bình"); key(enter);
    check("B10","Tìm có dấu","F3, Bình","Chỉ thấy NV001",ui.shows("NV001") && !ui.shows("NV002") && app.list().size()==2);
    key(esc); ui.click(25,8); key(enter);
    check("B11","Chọn dòng","Bấm dòng thứ hai rồi Enter","Chi tiết NV002 và điện thoại",ui.shows("0900000002") && ui.shows("Chi An"));
    key(esc);

    section("C — Chấm công và lịch sử");
    ui.type("2"); key(Key::Add); ui.field("01/12/2026"); ui.field("25"); key(enter);
    check("C01","Giờ vượt giới hạn","25 giờ","SG4, giữ ngày và 0 giờ",ui.shows("SG4") && ui.shows("01/12/2026") && app.hours("NV001",{12,2026})==0);
    key(Key::Clear); ui.field("7,5"); key(enter);
    check("C02","Ghi giờ lẻ","Đổi thành 7,5","Lịch sử có 7,5 giờ",ui.shows("2026-12-01") && app.hours("NV001",{12,2026})==7.5);
    key(Key::Add); ui.field("01/12/2026"); ui.field("1"); key(enter);
    check("C03","Chống trùng ngày","Ghi thêm cùng ngày","NG5, chỉ một dòng",ui.shows("NG5") && app.history("NV001",{12,2026}).size()==1);
    key(esc); key(Key::Edit); key(Key::Clear); ui.field("8"); key(enter);
    check("C04","Sửa công","F4, 8 giờ","Tổng 8 giờ",app.hours("NV001",{12,2026})==8);
    key(Key::Delete); key(enter);
    check("C05","Hủy xóa công","Del, Enter","Vẫn 8 giờ",app.hours("NV001",{12,2026})==8);
    key(Key::Delete); key(Key::Left); key(enter);
    check("C06","Xóa mềm","Chọn Xóa công","Tổng 0 giờ, còn lịch sử",app.hours("NV001",{12,2026})==0 && app.hasHistory("NV001"));
    key(Key::Add); ui.field("01/12/2026"); ui.field("8"); key(enter);
    ui.button("Quay lại"); key(Key::Down); key(Key::Add); ui.field("02/12/2026"); ui.field("1"); key(enter);
    key(esc);
    check("C07","Tổng hợp kỳ","NV001 có 8, NV002 có 1 giờ","2 nhân viên, 9 giờ",ui.shows("9 giờ") && app.hours("NV002",{12,2026})==1);

    section("D — Lương, cảnh báo và CSV");
    ui.type("4"); key(Key::Export);
    check("D01","Chưa lập bảng","F8 trước F7","SHEET, chưa có tệp",ui.shows("SHEET") && !std::filesystem::exists("exports"));
    ui.type("3"); key(Key::One); key(enter);
    check("D02","Tính riêng","NV001, F6, Enter","280000 đồng",ui.shows("280000"));
    key(Key::Month); key(enter); key(enter);
    check("D03","Thiếu doanh số","F7, để trống NV002","DS1, chưa lưu",ui.shows("DS1") && app.savedSales({12,2026}).empty());
    ui.field("1000000"); key(enter);
    check("D04","Lập bảng","Doanh số 1000000, hoa hồng 5%","Tổng 7330000, chuyển Báo cáo",ui.shows("7.330.000") && app.total({12,2026})==7330000);
    key(Key::Export); key(enter);
    const Text file="exports/BangLuong_12_2026.csv";
    check("D05","Xuất lần đầu","F8 và xác nhận","Có CSV và thông báo đường dẫn",std::filesystem::exists(file) && ui.shows(file));
    ui.type("3"); key(Key::Down); key(Key::One);
    check("D06","Giữ doanh số cũ","Chọn NV002, F6","Sẵn 1000000 trong ô",ui.shows("1000000"));
    key(Key::Clear); ui.field("0"); key(enter); ui.type("4");
    check("D07","Cảnh báo bảng cũ","Tính riêng lại với 0","Cờ bật, tổng giữ 7330000",ui.shows("cần tính lại") && app.stale({12,2026}) && ui.shows("7.330.000"));
    auto csv = [&]{std::ifstream f(file); return Text(std::istreambuf_iterator<char>(f),{});};
    auto old=csv();
    key(Key::Export); key(enter);
    check("D08","Từ chối ghi đè","Enter mặc định","CSV giữ nguyên",csv()==old);
    key(Key::Export); key(Key::Left); key(enter);
    check("D09","Xác nhận ghi đè","Chọn Ghi đè","CSV có cờ 1",csv().find("7330000,1")!=Text::npos);
    key(Key::Month); key(enter); key(enter);
    check("D10","Lập lại","Giữ doanh số 0","Tổng 7280000, hết cảnh báo",!app.stale({12,2026}) && ui.shows("7.280.000"));

    section("E — Tải lại, phân trang và thoát");
    ui.type("0");
    check("E01","Dashboard","Chọn 0","2 người có công, 9 giờ, tổng 7280000",ui.shows("2 nhân viên") && ui.shows("9 giờ") && ui.shows("7.280.000"));
    HRPaySystem other("ui.db"); other.load();
    auto cfg=other.get("NV001").getSalaryInfo();
    for (int i=100;i<120;++i) {
        auto suffix=std::to_string(i);
        other.add("NV"+suffix,"Test An","000000000"+suffix,"0900000"+suffix,"Part-time",cfg);
    }
    key(Key::Reload); key(enter);
    check("E02","Nạp lại","F9 sau khi phiên khác thêm 20 hồ sơ","22 hồ sơ",ui.shows("22 hồ sơ"));
    ui.type("1"); key(Key::PageDown);
    check("E03","Phân trang","PgDn trên 22 dòng","Trang 2, có NV119",ui.shows("Trang 2/2") && ui.shows("NV119"));
    key(Key::End); key(Key::Delete); key(Key::Left); key(enter);
    check("E04","Xóa hẳn","End, Del, xác nhận NV119 chưa có công","21 hồ sơ, mất NV119",app.list().size()==21 && !ui.shows("NV119"));
    key(Key::PageUp); key(Key::Home); key(Key::Delete); key(Key::Left); key(enter);
    check("E05","Chuyển nghỉ","NV001 đã có công","Giữ hồ sơ đã nghỉ",!app.get("NV001").isActive() && ui.shows("Đã nghỉ"));
    key(Key::Edit);
    check("E06","Chặn sửa","F4 trên người đã nghỉ","MA5",ui.shows("MA5"));
    key(esc); key(esc); key(enter);
    check("E07","Hủy thoát","Enter ở nút Hủy","TUI còn hoạt động",!ui.screen.finished());
    key(esc); key(Key::Left); key(enter);
    HRPaySystem reopened("ui.db"); reopened.load();
    check("E08","Thoát và mở lại","Xác nhận thoát, nạp SQLite","Đã thoát, NV001 nghỉ, quỹ 7280000",ui.screen.finished() && !reopened.get("NV001").isActive() && reopened.total({12,2026})==7280000);
    section("F — Full-time và danh sách doanh số dài");
    HRPaySystem batch("batch.db");
    batch.load();
    Driver form(batch);
    form.width=80;
    form.height=24;
    form.period();
    form.key(Key::Add);
    form.field("NV100"); form.key(enter); form.field("Linh An");
    form.field("000000000100"); form.field("0900000100"); form.field("2000000");
    form.key(Key::Clear); form.field("160000"); form.key(enter);
    check("F01","Thêm Full-time","80 × 24, cơ bản 2000000, phụ cấp 160000","Lưu đủ hai trường",
          batch.get("NV100").getSalaryInfo().baseSalary==2000000 && batch.get("NV100").getSalaryInfo().allowance==160000);
    batch.log("NV100",{1,12,2026},8);
    form.type("3"); form.key(Key::Month); form.key(enter);
    check("F02","Full-time theo kỳ","8 giờ trên 216 giờ chuẩn","Tổng 80000",
          form.shows("80.000") && batch.total({12,2026})==80000);
    auto sale = reopened.get("NV002").getSalaryInfo();
    for (int i=101;i<=115;++i) {
        auto s=std::to_string(i);
        batch.add("NV"+s,"Test An","000000000"+s,"0900000"+s,"Sales",sale);
        batch.log("NV"+s,{1,12,2026},1);
    }
    form.key(Key::Reload); form.key(enter); form.key(Key::Month);
    for(int i=0;i<14;++i) form.field("0");
    check("F03","Cuộn biểu mẫu","15 Sales, nhập 14 ô đầu","Ô cuối NV115 hiển thị, chưa ghi doanh số",
          form.shows("Doanh số NV115") && batch.savedSales({12,2026}).empty());
    form.field("1000000"); form.key(enter);
    check("F04","Ghi một lần sau cuộn","14 doanh số 0 và 1 doanh số 1000000","Có 15 doanh số, tổng 105130000",
          batch.savedSales({12,2026}).size()==15 && batch.total({12,2026})==105130000);
    report << "\n**Kết quả " << count-failures << "/" << count << " đạt.**\n";
    report.close();
    std::cout << count-failures << "/" << count << '\n';
    return failures || !report;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
