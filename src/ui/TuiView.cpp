#include "ui/Tui.h"
#include "attendance/CalendarUtils.h"
#include "payroll/PayrollFormat.h"

#include <algorithm>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <codecvt>
#include <locale>
#endif

namespace hr::tui {

#ifdef _WIN32
std::wstring wide(const Text& text) {
    const int n = MultiByteToWideChar(CP_UTF8,0,text.data(),int(text.size()),nullptr,0);
    std::wstring result(n,L' ');
    if (n) MultiByteToWideChar(CP_UTF8,0,text.data(),int(text.size()),result.data(),n);
    return result;
}
Text utf8(const std::wstring& text) {
    const int n = WideCharToMultiByte(CP_UTF8,0,text.data(),int(text.size()),nullptr,0,nullptr,nullptr);
    Text result(n,' ');
    if (n) WideCharToMultiByte(CP_UTF8,0,text.data(),int(text.size()),result.data(),n,nullptr,nullptr);
    return result;
}
#else
std::wstring wide(const Text& text) {
    return std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.from_bytes(text);
}
Text utf8(const std::wstring& text) {
    return std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.to_bytes(text);
}

#endif

Frame::Frame(int w,int h) : width(w), height(h), cells(w*h) {}

void Frame::fill(int x,int y,int length,Color color) {
    if (y < 0 || y >= height) return;
    for (int i = std::max(0,x); i < std::min(width,x+length); ++i)
        cells[y*width+i] = {L' ',color};
}

void Frame::put(int x,int y,const Text& value,Color color,int length) {
    if (y < 0 || y >= height || x < 0 || x >= width) return;
    auto text = wide(value);
    const int room = length < 0 ? width-x : std::min(width-x,length);
    if (int(text.size()) > room && room > 0) text[room-1] = L'…';
    for (int i = 0; i < std::min(room,int(text.size())); ++i)
        cells[y*width+x+i] = {text[i] < 32 ? L' ' : text[i],color};
}

namespace {
const Ids pages{"Tổng quan","Nhân viên","Chấm công","Tính lương","Báo cáo"};
Text money(Money value) {
    Text s = std::to_string(value);
    for (int i = int(s.size())-3; i>0; i-=3) s.insert(i,".");
    return s;
}
}
Text configText(const Employee& e) {
    auto c = e.getSalaryInfo();
    if (c.hasHourlyRate) return money(c.hourlyRate)+"/h";
    return money(c.baseSalary)+" + "+(c.hasAllowance ? money(c.allowance) : payroll::decimal(c.commissionRate)+"%");
}

void Screen::button(Frame& f,int& x,int y,Text label,Key k) {
    const int width = int(wide(label).size())+2;
    f.fill(x,y,width,Color::Button);
    f.put(x+1,y,label,Color::Button);
    hits.push_back({x,y,width,Hit::Action,int(k)});
    x += width+1;
}

Frame Screen::draw(int w,int h) {
    Frame f(w,h);
    hits.clear();
    compact = w < 80 || h < 24;
    if (compact) {
        f.put(0,0,"HRPay   •   Cần cửa sổ tối thiểu 80 × 24. Esc để thoát.",Color::Alert);
        return f;
    }
    pageSize = h-13;
    for (int i = 0; i<h-1; ++i) f.fill(0,i,19,Color::Rail);
    f.put(2,1," HRPay ",Color::Selected);
    f.put(2,2,"NHÂN SỰ & LƯƠNG",Color::Rail);
    for (int i=0;i<int(pages.size());++i) {
        const int y = 5+2*i;
        Color c = i==int(page) ? (nav ? Color::Selected : Color::Button) : Color::Rail;
        f.fill(1,y,17,c);
        f.put(2,y,std::to_string(i)+"  "+pages[i],c);
        hits.push_back({1,y,17,Hit::Nav,i});
    }
    int side = 2;
    button(f,side,h-6,"F9 Nạp lại",Key::Reload);
    side = 2;
    button(f,side,h-4,"Esc Thoát",Key::Quit);
    f.put(22,1,pages[int(page)],Color::Accent);
    int pos = w-19;
    button(f,pos,1,"F5  "+calendar::twoDigits(period.getMonth())+"/"+std::to_string(period.getYear()),Key::Period);
    if (app.stale(period)) f.put(w-42,1,"! Bảng cần tính lại",Color::Alert);
    f.put(22,2,utf8(std::wstring(w-24,L'─')),Color::Dim);
    drawContent(f);
    if (dialog != Dialog::None) drawDialog(f);
    f.fill(0,h-2,w,Color::Base);
    f.put(1,h-2,message,failed ? Color::Error : Color::Good);
    f.fill(0,h-1,w,Color::Header);
    f.put(1,h-1,dialog != Dialog::None ?
          "Tab / Shift+Tab  Chuyển ô    Ctrl+U  Xóa ô    Enter  Tiếp / Chọn    Esc  Hủy" :
          "↑ ↓  Chọn    Tab  Đổi vùng    Enter  Mở    PgUp PgDn  Trang    Esc  Quay lại",Color::Header);
    return f;
}

void Screen::drawContent(Frame& f) {
    const int w = f.width-24, h = f.height;
    int x = 22;
    const bool sheet = (page==Page::Home || page==Page::Reports) && hasSheet();
    if (page == Page::Home) {
        double hours = 0;
        int active = 0, worked = 0;
        for (const auto& id : ids) {
            const auto t = app.hours(id,period);
            hours += t;
            worked += t > 0;
            active += app.get(id).isActive();
        }
        const int half = w/2;
        auto tile = [&](int left,int top,Text label,Text data) {
            for (int i=0;i<4;++i) f.fill(left,top+i,half-1,Color::Rail);
            f.put(left+2,top+1,label,Color::Rail);
            f.put(left+2,top+2,data,Color::Button,half-4);
        };
        tile(22,4,"ĐANG LÀM VIỆC",std::to_string(active)+" / "+std::to_string(ids.size())+" hồ sơ");
        tile(22+half,4,"ĐÃ CÓ CÔNG",std::to_string(worked)+" nhân viên");
        tile(22,9,"TỔNG GIỜ TRONG KỲ",payroll::decimal(hours)+" giờ");
        tile(22+half,9,"QUỸ LƯƠNG ĐÃ LẬP",sheet ? money(app.total(period))+" đ" : "Chưa lập bảng");
        f.put(22,15,"BẮT ĐẦU",Color::Accent);
        f.put(22,17,ids.empty() ? "Thêm hồ sơ đầu tiên bằng F2." :
              "2  Ghi công   →   3  Tính lương   →   4  Xem báo cáo",Color::Base);
        button(f,x,h-4,"F2 Thêm hồ sơ",Key::Add);
        button(f,x,h-4,"F7 Lập bảng",Key::Month);
        return;
    }
    const bool report = page==Page::Reports, detail = !employee.empty();
    const Sheet* rows = report && sheet ? &app.sheet(period) : nullptr;
    int count = report ? (rows ? int(rows->size()) : 0) : detail ? int(logs.size()) : int(ids.size());
    const int start = selected/pageSize*pageSize;
    Text summary = std::to_string(count)+" nhân viên";
    if (!query.empty()) summary += "   •   Tìm "+query;
    if (detail) summary = employee+"   "+app.get(employee).getFullName()+"   •   "+payroll::decimal(app.hours(employee,period))+" giờ";
    if (page == Page::Work && !detail) {
        double hours = 0;
        for (const auto& id : ids) hours += app.hours(id,period);
        summary += "   •   "+payroll::decimal(hours)+" giờ";
    }
    if (report && rows) summary += "   •   Tổng quỹ  "+money(app.total(period))+" đ";
    f.put(22,4,summary,Color::Good,w-15);
    f.put(f.width-16,4,"Trang "+std::to_string(start/pageSize+1)+"/"+
          std::to_string(std::max(1,(count+pageSize-1)/pageSize)),Color::Dim);
    // Ưu tiên thêm chỗ cho mức lương trên cửa sổ rộng.
    const int nameWidth = std::max(10,w-(page==Page::People ? 57 : 49));
    auto line = [&](int y, Color c,Text code,Text name,Text kind,Text extra,Text end) {
        f.fill(22,y,w,c);
        f.put(23,y,code,c,7);
        f.put(31,y,name,c,nameWidth-1);
        int left = 31+nameWidth;
        f.put(left,y,kind,c,11);
        f.put(left+12,y,extra,c,11);
        int last = left+24;
        f.put(last,y,end,c,f.width-last-2);
    };
    if (detail) {
        f.fill(22,6,w,Color::Header);
        f.put(24,6,"Ngày làm việc            Số giờ",Color::Header);
    } else if (report) line(6,Color::Header,"Mã","Họ tên","Loại","Giờ","Lương (đ)");
    else line(6,Color::Header,"Mã","Họ tên","Loại","Trạng thái",page==Page::People ? "Mức lương" : "Giờ công");
    if (!count) f.put(23,8,report ? "Chưa có bảng tháng. Nhấn F7 để lập bảng." :
        detail ? "Chưa có công trong kỳ." : query.empty() ? "Chưa có nhân viên." : "Không có kết quả. Esc để bỏ lọc.",Color::Dim);
    for (int i=start; i<std::min(start+pageSize,count);++i) {
        int y = 7+i-start;
        Color c = i==selected ? (nav ? Color::Button : Color::Selected) : (i%2 ? Color::Rail : Color::Base);
        if (detail) {
            f.fill(22,y,w,c);
            f.put(24,y,logs[i].when().iso(),c);
            f.put(49,y,payroll::decimal(logs[i].value()),c);
        } else if (report) {
            const auto& row = rows->at(i);
            line(y,c,row.employee(),row.getName(),row.getTypeName(),
                 payroll::decimal(row.getInput().getTotalHours()),money(row.pay()));
        } else {
            const auto& e = app.get(ids[i]);
            line(y,c,ids[i],e.getFullName(),e.getTypeName(),e.isActive() ? "Đang làm" : "Đã nghỉ",
                 page==Page::People ? configText(e) : payroll::decimal(app.hours(ids[i],period)));
        }
        hits.push_back({22,y,w,Hit::Row,i});
    }
    if (page==Page::People || page==Page::Work)
        button(f,x,h-4,page==Page::People ? "F2 Thêm" : "F2 Ghi công",Key::Add);
    if (!report && !detail) button(f,x,h-4,"F3 Tìm",Key::Find);
    if (count && (page==Page::People || detail)) {
        button(f,x,h-4,"F4 Sửa",Key::Edit);
        button(f,x,h-4,"Del Xóa",Key::Delete);
    }
    if (count && page!=Page::Pay && !detail)
        button(f,x,h-4,page==Page::Work ? "Lịch sử" : "Chi tiết",Key::Enter);
    if (page==Page::Pay && count) button(f,x,h-4,"F6 Cá nhân",Key::One);
    if (page==Page::Pay || report) {
        button(f,x,h-4,"F7 Cả tháng",Key::Month);
        button(f,x,h-4,"F8 Xuất CSV",Key::Export);
    }
    if (detail) button(f,x,h-4,"Quay lại",Key::Escape);
}

void Screen::drawDialog(Frame& f) {
    hits.clear(); // Hộp thoại chặn mọi nút phía sau.
    const int n = int(fields.size());
    const int visible = std::min(n,f.height-11);
    const int first = std::clamp(focus-visible+1,0,n-visible);
    const int w = std::min(f.width-6,84), x = (f.width-w)/2, y = (f.height-visible-8)/2;
    for (auto& cell : f.cells) cell.color = Color::Dim;
    for (int j=0;j<visible+7;++j) f.fill(x,y+j,w,Color::Rail);
    f.fill(x,y,w,Color::Selected);
    f.put(x+2,y,title,Color::Selected,w-3);
    const auto hint = wide(prompt);
    const int limit = w-4;
    f.put(x+2,y+1,utf8(hint.substr(0,limit)),Color::Rail,limit);
    if (int(hint.size())>limit) f.put(x+2,y+2,utf8(hint.substr(limit)),Color::Rail,limit);
    const int width = w-26;
    for (int i=first;i<first+visible;++i) {
        const int row = y+4+i-first;
        const auto& field = fields[i];
        f.put(x+2,row,field.label,focus==i ? Color::Selected : Color::Rail,20);
        const int left = x+23;
        const Color color = i==focus ? Color::Selected : Color::Input;
        f.fill(left-1,row,width+2,color);
        if (field.options.empty()) {
            int offset = i==focus ? std::max(0,cursor-width+1) : 0;
            f.put(left,row,utf8(field.value.substr(offset)),color,width);
            if (i==focus) f.cells[row*f.width+left+cursor-offset].color = Color::Header;
        } else f.put(left,row,"◀   "+utf8(field.value),color,width);
        if (!field.options.empty()) f.put(left+width-1,row,"▶",color);
        hits.push_back({left,row,width,Hit::Input,i});
    }
    int left = x+2, row = y+visible+5;
    for (int i=0;i<2;++i) {
        Text label = i ? "[ Hủy ]" : "[ "+accept+" ]";
        int length = int(wide(label).size());
        f.put(left,row,label,focus==n+i ? Color::Selected : Color::Button);
        hits.push_back({left,row,length,i ? Hit::Cancel : Hit::Accept,0});
        left += length+2;
    }
    if (n>visible) f.put(x+w-13,row,std::to_string(std::min(n,focus+1))+"/"+std::to_string(n),Color::Rail);
}

} // namespace hr::tui
