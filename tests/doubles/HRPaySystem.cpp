// BẢN TẠM của Huy để chạy test khi chưa có bản thật. Không phải bản nộp.
// tests/run-huy.sh tự bỏ tệp này khi bản thật có trong src/.

// Giữ dữ liệu trong bộ nhớ, thoát là mất. Có sẵn 3 nhân viên giả:
// NV001 và NV002 đang làm, NV003 đã nghỉ và có 8 giờ ngày 01/12/2026.

#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"

#include <iostream>

namespace hr {

void HRPaySystem::load() {}

HRPaySystem::HRPaySystem(const Text& path) : store(path) {
    SalaryUpdateInput cfg;
    cfg.hourlyRate = 35000;
    cfg.hasHourlyRate = true;
    people.add("NV001", "An An", "000000000001", "0900000001", "Part-time", cfg);
    people.add("NV002", "Binh An", "000000000002", "0900000002", "Part-time", cfg);
    people.add("NV003", "Chi An", "000000000003", "0900000003", "Part-time", cfg);
    time.add(people, "NV003", WorkDate(1, 12, 2026), 8);
    people.removeOrResign("NV003", true);
}

void HRPaySystem::add(const Text& id, const Text& name, const Text& cid,
                      const Text& phone, const Text& type, const SalaryUpdateInput& cfg) {
    people.add(id, name, cid, phone, type, cfg);
}
Ids HRPaySystem::search(const Text& field, const Text& value) const {
    return people.search(field, value);
}
void HRPaySystem::edit(const Text& id, const Text& name, const Text& cid,
                       const Text& phone, const SalaryUpdateInput* cfg) {
    people.edit(id, name, cid, phone, cfg);
}
// Bộ thử trong bộ nhớ chỉ có lịch sử công, chưa có kho doanh số/bảng lương.
bool HRPaySystem::hasHistory(const Text& id) const { return time.hasHistory(id); }
void HRPaySystem::removeOrResign(const Text& id) {
    people.removeOrResign(id, hasHistory(id));
}

Ids HRPaySystem::list() const { return people.list(); }
const Employee& HRPaySystem::get(const Text& id) const { return people.get(id); }
void HRPaySystem::log(const Text& id, const WorkDate& d, double h) { time.add(people, id, d, h); }
void HRPaySystem::revise(const Text& id, const WorkDate& d, double h) { time.revise(people, id, d, h); }
void HRPaySystem::erase(const Text& id, const WorkDate& d) { time.erase(people, id, d); }
Logs HRPaySystem::history(const Text& id, const PayPeriod& p) const { return time.history(id, p); }
double HRPaySystem::hours(const Text& id, const PayPeriod& p) const { return time.total(id, p); }

void ConsoleMenu::payroll() { std::cout << "(Màn hình Lương của Leader)\n"; }

} // namespace hr
