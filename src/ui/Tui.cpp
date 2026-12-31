#include "ui/Tui.h"
#include "attendance/CalendarUtils.h"
#include "common/InputNormalizer.h"
#include "payroll/PayrollFormat.h"

#include <algorithm>
#include <filesystem>

namespace hr::tui {
namespace {
PayPeriod thisMonth() {
    auto today = calendar::getToday();
    return {today.month, today.year};
}
Text dateText(const WorkDate& date) {
    auto iso = date.iso();
    return iso.substr(8) + "/" + iso.substr(5, 2) + "/" + iso.substr(0, 4);
}
}

Screen::Field::Field(Text key, Text name, Text initial, Ids choices)
    : code(std::move(key)), label(std::move(name)), value(wide(initial)), options(std::move(choices)) {}

Screen::Screen(HRPaySystem& system) : app(system), period(thisMonth()) { refresh(); }

bool Screen::hasSheet() const {
    try { app.sheet(period); return true; }
    catch (const ValidationException& e) {
        if (e.getErrorCode() == "SHEET") return false;
        throw;
    }
}

Text Screen::current() const {
    if (!employee.empty()) return employee;
    return selected < int(ids.size()) ? ids[selected] : Text{};
}

void Screen::refresh() {
    ids = app.list();
    if (!query.empty()) {
        try { ids = app.search("all", query); }
        catch (const ValidationException& e) {
            if (e.getErrorCode() != "TK2") throw;
            ids.clear();
        }
    }
    logs.clear();
    if (!employee.empty()) logs = app.history(employee, period);
    int count = int(ids.size());
    if (!employee.empty()) count = int(logs.size());
    if (page == Page::Reports) count = hasSheet() ? int(app.sheet(period).size()) : 0;
    selected = std::clamp(selected, 0, std::max(0, count - 1));
}

void Screen::navigate(Page target) {
    page = target;
    selected = 0;
    nav = false;
    employee.clear();
    query.clear();
    refresh();
}

void Screen::open(Dialog type, Text heading, Text hint, Text buttonText) {
    dialog = type;
    title = std::move(heading);
    prompt = std::move(hint);
    accept = std::move(buttonText);
    fields.clear();
    focus = cursor = 0;
}

void Screen::close(Text notice) {
    dialog = Dialog::None;
    fields.clear();
    message = std::move(notice);
    refresh();
}

Text Screen::value(const Text& code) const {
    for (const auto& field : fields)
        if (field.code == code) return utf8(field.value);
    throw std::logic_error("Thiếu trường " + code);
}

void Screen::selectField(int index) {
    const int size = int(fields.size()) + 2;
    focus = (index + size) % size;
    cursor = focus < int(fields.size()) ? int(fields[focus].value.size()) : 0;
}

void Screen::salaryFields(const SalaryUpdateInput* cfg) {
    const auto type = dialog == Dialog::Edit ? app.get(current()).getTypeName() : value("LN");
    if (type == "Part-time") {
        fields.emplace_back("DG", "Đơn giá / giờ", cfg ? std::to_string(cfg->hourlyRate) : "");
    } else {
        fields.emplace_back("LC", "Lương cơ bản", cfg ? std::to_string(cfg->baseSalary) : "");
        if (type == "Sales")
            fields.emplace_back("HH", "Hoa hồng (%)", cfg ? payroll::decimal(cfg->commissionRate) : "");
        else
            fields.emplace_back("PC", "Phụ cấp", cfg ? std::to_string(cfg->allowance) : "0");
    }
}

void Screen::employeeForm(bool edit) {
    const Employee* e = edit ? &app.get(current()) : nullptr;
    open(edit ? Dialog::Edit : Dialog::Add, edit ? "Sửa hồ sơ   " + current() : "Thêm nhân viên",
         "Họ tên không dấu. Dùng ← → để đổi loại nhân viên.", "Lưu hồ sơ");
    if (!edit) {
        fields.emplace_back("MA", "Mã nhân viên");
        fields.push_back({"LN","Loại nhân viên","Full-time",{"Full-time","Part-time","Sales"}});
    }
    fields.emplace_back("HT","Họ và tên",e ? e->getFullName() : "");
    fields.emplace_back("CC","CCCD",e ? e->getCitizenId() : "");
    fields.emplace_back("DT","Điện thoại",e ? e->getPhoneNumber() : "");
    const auto cfg = e ? e->getSalaryInfo() : SalaryUpdateInput{};
    salaryFields(e ? &cfg : nullptr);
    selectField(0);
}

void Screen::payrollForm(bool one) {
    const Text id = one ? current() : "";
    auto required = app.requiredSales(period,id);
    const auto saved = app.savedSales(period);
    open(one ? Dialog::One : Dialog::Month, (one ? "Tính riêng   " + id + "   " : "Lập bảng tháng   ") + period.key(),
         required.empty() ? "Dùng giờ công và cấu hình lương hiện tại." :
                            "Doanh số theo mã. Giữ số cũ hoặc nhập 0 nếu không có.",
         one ? "Tính lương" : "Lập bảng");
    for (const auto& code : required)
        fields.emplace_back(code, "Doanh số " + code, saved.count(code) ? std::to_string(saved.at(code)) : "");
    selectField(0);
}

void Screen::submit() {
    using N = InputNormalizer;
    Text notice;
    switch (dialog) {
    case Dialog::Add:
    case Dialog::Edit: {
        const bool add = dialog == Dialog::Add;
        const Text id = add ? N::code(value("MA")) : current();
        const Text type = add ? value("LN") : app.get(id).getTypeName();
        const Text name = N::name(value("HT"));
        const Text cid = N::digits(value("CC"),false);
        const Text phone = N::digits(value("DT"),true);
        SalaryUpdateInput cfg;
        cfg.hasBaseSalary = type != "Part-time";
        cfg.hasHourlyRate = type == "Part-time";
        cfg.hasAllowance = type == "Full-time";
        cfg.hasCommissionRate = type == "Sales";
        if (cfg.hasBaseSalary) cfg.baseSalary = N::money(value("LC"),"LC");
        if (cfg.hasHourlyRate) cfg.hourlyRate = N::money(value("DG"),"DG");
        if (cfg.hasAllowance) cfg.allowance = N::money(value("PC"),"PC");
        if (cfg.hasCommissionRate) cfg.commissionRate = N::number(value("HH"),"HH");
        if (add) app.add(id,name,cid,phone,type,cfg);
        else app.edit(id,name,cid,phone,&cfg);
        navigate(Page::People);
        selected = int(std::find(ids.begin(),ids.end(),id) - ids.begin());
        notice = "Đã lưu hồ sơ " + id;
        break;
    }
    case Dialog::Remove:
        app.removeOrResign(current());
        notice = "Đã cập nhật danh sách nhân viên.";
        break;
    case Dialog::Search: {
        const Text term = value("TK");
        if (!term.empty()) N::key(term);
        query = term;
        selected = 0;
        break;
    }
    case Dialog::Period:
        period = N::period(value("TH"));
        selected = 0;
        break;
    case Dialog::Log: {
        const Text id = N::code(value("MA"));
        const auto date = N::date(value("NG"));
        app.log(id,date,N::number(value("SG"),"SG"));
        period = date.period();
        navigate(Page::Work);
        employee = id;
        notice = "Đã ghi công " + id + " ngày " + dateText(date);
        break;
    }
    case Dialog::Revise:
        app.revise(employee,logs.at(selected).when(),N::number(value("SG"),"SG"));
        notice = "Đã sửa giờ công.";
        break;
    case Dialog::Erase:
        app.erase(employee,logs.at(selected).when());
        notice = "Đã xóa dòng công khỏi tổng giờ.";
        break;
    case Dialog::One:
    case Dialog::Month: {
        Sales sales;
        for (int i = 0; i < int(fields.size()); ++i) {
            selectField(i);
            const Money amount = N::money(utf8(fields[i].value),"DS");
            if (amount < 0) throw ValidationException("DS3","Doanh số không được âm.");
            sales[fields[i].code] = amount;
        }
        if (dialog == Dialog::One) {
            auto row = app.runOne(period,current(),sales);
            notice = row.employee() + "   Lương cá nhân " + std::to_string(row.pay()) + " đ";
        } else {
            app.runMonth(period,sales);
            navigate(Page::Reports);
            notice = "Đã lập bảng " + period.key();
        }
        break;
    }
    case Dialog::Export:
        app.exportMonth(period,"exports");
        notice = "Đã xuất exports/" + PayrollCsvExporter::filename(period);
        break;
    case Dialog::Reload:
        app.load();
        navigate(Page::Home);
        notice = "Đã nạp lại dữ liệu.";
        break;
    case Dialog::Exit: done = true; break;
    default: break;
    }
    close(notice);
}

void Screen::action(Key k) {
    if (k == Key::Quit) {
        open(Dialog::Exit,"Thoát HRPay","Các thay đổi đã lưu sẽ được giữ lại.","Thoát");
        selectField(1);
    } else if (k == Key::Period) {
        open(Dialog::Period,"Chọn kỳ làm việc","Nhập tháng và năm theo dạng MM/YYYY.","Áp dụng");
        fields.emplace_back("TH","Tháng / năm",calendar::twoDigits(period.getMonth()) + "/" + std::to_string(period.getYear()));
        selectField(0);
    } else if (k == Key::Reload) {
        open(Dialog::Reload,"Nạp lại dữ liệu","Đọc phiên bản mới nhất từ SQLite.","Nạp lại");
    } else if (k == Key::Find && employee.empty() && page != Page::Reports && page != Page::Home) {
        open(Dialog::Search,"Tìm nhân viên","Tìm theo mã, tên hoặc loại. Xóa nội dung để xem tất cả.","Tìm");
        fields.emplace_back("TK","Từ khóa",query);
        selectField(0);
    } else if (k == Key::Month) {
        payrollForm(false);
    } else if (k == Key::Export) {
        app.sheet(period);
        const Text path = "exports/" + PayrollCsvExporter::filename(period);
        const bool overwrite = std::filesystem::exists(path);
        open(Dialog::Export,overwrite ? "Ghi đè báo cáo?" : "Xuất báo cáo CSV",
             path + (app.stale(period) ? "   •   Bảng cần tính lại" : ""),overwrite ? "Ghi đè" : "Xuất CSV");
        if (overwrite) selectField(1);
    } else if (k == Key::Add && (page == Page::People || page == Page::Home)) {
        employeeForm(false);
    } else if (k == Key::Add && page == Page::Work) {
        open(Dialog::Log,"Ghi công","Ngày DD/MM/YYYY. Giờ lẻ có thể nhập 7,5.","Ghi công");
        fields.emplace_back("MA","Mã nhân viên",current());
        fields.emplace_back("NG","Ngày làm việc");
        fields.emplace_back("SG","Số giờ");
        selectField(current().empty() ? 0 : 1);
    } else if (page == Page::Reports && k == Key::Enter) {
        const auto& row = app.sheet(period).at(selected);
        const auto& in = row.getInput();
        open(Dialog::Detail,row.employee() + "   " + row.getName(),
             row.getTypeName() + "   " + payroll::decimal(in.getTotalHours()) + "/" + std::to_string(in.getStandardHours()) + " giờ   " +
             (in.hasSales() ? "DS " + std::to_string(in.getSalesAmount()) + "   " : "") +
             std::to_string(row.pay()) + " đ","Đóng");
    } else if (page == Page::Home || page == Page::Reports || current().empty()) {
        return;
    } else if (k == Key::One || (k == Key::Enter && page == Page::Pay)) {
        payrollForm(true);
    } else if (page == Page::People) {
        const auto& e = app.get(current());
        if (k == Key::Enter) {
            open(Dialog::Detail,current() + "   " + e.getFullName(),
                 e.getTypeName() + "   " + configText(e) + "   CCCD " + e.getCitizenId() + "   ĐT " + e.getPhoneNumber(),"Đóng");
        } else if (k == Key::Edit || k == Key::Delete) {
            if (!e.isActive()) throw ValidationException("MA5","Hồ sơ đã nghỉ chỉ được xem.");
            if (k == Key::Edit) employeeForm(true);
            else {
                const bool keep = app.hasHistory(current());
                open(Dialog::Remove,keep ? "Chuyển nghỉ việc?" : "Xóa vĩnh viễn hồ sơ?",
                     current() + "   " + e.getFullName(),keep ? "Cho nghỉ" : "Xóa");
                selectField(1);
            }
        }
    } else if (page == Page::Work) {
        if (employee.empty() && k == Key::Enter) {
            employee = current();
            selected = 0;
            refresh();
        } else if (!logs.empty() && (k == Key::Edit || k == Key::Enter || k == Key::Delete)) {
            const auto& row = logs.at(selected);
            if (k == Key::Delete) {
                open(Dialog::Erase,"Xóa công ngày " + dateText(row.when()) + "?",employee,"Xóa công");
                selectField(1);
            } else {
                open(Dialog::Revise,"Sửa công   " + employee,dateText(row.when()),"Lưu");
                fields.emplace_back("SG","Số giờ",payroll::decimal(row.value()));
                selectField(0);
            }
        }
    }
}

} // namespace hr::tui
