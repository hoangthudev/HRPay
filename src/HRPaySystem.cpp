#include "HRPaySystem.h"

#include <type_traits>

namespace hr {

HRPaySystem::HRPaySystem(const Text& path) : store(path) {}

void HRPaySystem::load() {
    Image image = store.load();
    EmployeeManager e;
    AttendanceManager a;
    PayrollManager p;
    e.restore(image);
    a.restore(image, e);
    p.restore(image, e);
    p.validateSheets(e, a);
    baseline.swap(image);
    people.swap(e);
    time.swap(a);
    pay.swap(p);
}

void HRPaySystem::close() { store.close(); }

void HRPaySystem::stage(EmployeeManager& e, AttendanceManager& a, PayrollManager& p) const {
    e.restore(baseline);
    a = time;
    p = pay;
}

void HRPaySystem::commit(EmployeeManager& e, AttendanceManager& a, PayrollManager& p) {
    Image image;
    e.dump(image);
    a.dump(image);
    p.dump(image);
    store.saveIfUnchanged(image, baseline);
    baseline.swap(image);
    people.swap(e);
    time.swap(a);
    pay.swap(p);
}

template<class Change>
auto HRPaySystem::update(Change change) {
    EmployeeManager e;
    AttendanceManager a;
    PayrollManager p;
    stage(e, a, p);
    if constexpr (std::is_void_v<decltype(change(e, a, p))>) {
        change(e, a, p);
        commit(e, a, p);
    } else {
        auto result = change(e, a, p);
        commit(e, a, p);
        return result;
    }
}

void HRPaySystem::add(const Text& id, const Text& name, const Text& cid,
                      const Text& phone, const Text& type, const SalaryUpdateInput& cfg) {
    update([&](auto& e, auto&, auto&) { e.add(id, name, cid, phone, type, cfg); });
}

Ids HRPaySystem::list() const { return people.list(); }
Ids HRPaySystem::search(const Text& field, const Text& value) const {
    return people.search(field, value);
}
const Employee& HRPaySystem::get(const Text& id) const { return people.get(id); }

void HRPaySystem::edit(const Text& id, const Text& name, const Text& cid,
                       const Text& phone, const SalaryUpdateInput* cfg) {
    update([&](auto& e, auto&, auto& p) {
        const auto before = e.get(id).getSalaryInfo();
        e.edit(id, name, cid, phone, cfg);
        const auto after = e.get(id).getSalaryInfo();
        if (before.baseSalary != after.baseSalary || before.allowance != after.allowance ||
            before.hourlyRate != after.hourlyRate || before.commissionRate != after.commissionRate)
            p.flagEmployee(id);
    });
}

bool HRPaySystem::hasHistory(const Text& id) const {
    return time.hasHistory(id) || pay.hasHistory(id);
}

void HRPaySystem::removeOrResign(const Text& id) {
    update([&](auto& e, auto&, auto&) { e.removeOrResign(id, hasHistory(id)); });
}

void HRPaySystem::log(const Text& id, const WorkDate& d, double h) {
    update([&](auto& e, auto& a, auto& p) {
        a.add(e, id, d, h);
        p.flag(d.period());
    });
}

void HRPaySystem::revise(const Text& id, const WorkDate& d, double h) {
    update([&](auto& e, auto& a, auto& p) {
        a.revise(e, id, d, h);
        if (a.total(id, d.period()) != time.total(id, d.period())) p.flag(d.period());
    });
}

void HRPaySystem::erase(const Text& id, const WorkDate& d) {
    update([&](auto& e, auto& a, auto& p) {
        a.erase(e, id, d);
        p.flag(d.period());
    });
}

Logs HRPaySystem::history(const Text& id, const PayPeriod& p) const { return time.history(id, p); }
double HRPaySystem::hours(const Text& id, const PayPeriod& p) const { return time.total(id, p); }
Ids HRPaySystem::requiredSales(const PayPeriod& p, const Text& id) const {
    return pay.requiredSales(people, time, p, id);
}
Sales HRPaySystem::savedSales(const PayPeriod& p) const { return pay.savedSales(p); }

PayrollRecord HRPaySystem::runOne(const PayPeriod& period, const Text& id, const Sales& sales) {
    return update([&](auto& e, auto& a, auto& p) {
        return p.runOne(e, a, period, id, sales);
    });
}

void HRPaySystem::runMonth(const PayPeriod& period, const Sales& sales) {
    update([&](auto& e, auto& a, auto& p) { p.runMonth(e, a, period, sales); });
}

const Sheet& HRPaySystem::sheet(const PayPeriod& p) const { return pay.sheet(p); }
Money HRPaySystem::total(const PayPeriod& p) const { return pay.total(p); }
bool HRPaySystem::stale(const PayPeriod& p) const { return pay.stale(p); }
void HRPaySystem::exportMonth(const PayPeriod& p, const Text& folder) const {
    csv.write(folder, p, sheet(p), total(p), stale(p));
}

} // namespace hr
