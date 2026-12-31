#include <functional>
#include "common/InputNormalizer.h"
#include "common/ValidationException.h"
#include "employee/EmployeeManager.h"
#include "employee/FullTimeEmployee.h"
#include "payroll/SalaryInput.h"

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

void expectErrorCode(const std::function<void()>& fn, const hr::Text& expectedCode, const char* label) {
    try {
        fn();
        std::cerr << "[FAIL] " << label << " did not throw (expected " << expectedCode << ")\n";
        std::exit(1);
    } catch (const hr::ValidationException& e) {
        if (e.getErrorCode() != expectedCode) {
            std::cerr << "[FAIL] " << label << " threw " << e.getErrorCode()
                      << " instead of " << expectedCode << " (" << e.what() << ")\n";
            std::exit(1);
        }
    }
}

hr::SalaryUpdateInput ftCfg(hr::Money base, hr::Money allow) {
    hr::SalaryUpdateInput c;
    c.baseSalary = base;
    c.allowance = allow;
    c.hasBaseSalary = true;
    c.hasAllowance = true;
    return c;
}

hr::SalaryUpdateInput ptCfg(hr::Money rate) {
    hr::SalaryUpdateInput c;
    c.hourlyRate = rate;
    c.hasHourlyRate = true;
    return c;
}

hr::SalaryUpdateInput salesCfg(hr::Money base, double rate) {
    hr::SalaryUpdateInput c;
    c.baseSalary = base;
    c.commissionRate = rate;
    c.hasBaseSalary = true;
    c.hasCommissionRate = true;
    return c;
}

void testInputNormalizer() {
    using hr::InputNormalizer;

    assert(InputNormalizer::code("  nv005  ") == "NV005");
    expectErrorCode([] { (void)InputNormalizer::code("   "); }, "MA1", "code empty");

    assert(InputNormalizer::name("  nguyễn   văn_an ") == "Nguyễn Văn An");
    assert(InputNormalizer::name("ĐẶNG thị ÁNH") == "Đặng Thị Ánh");
    expectErrorCode([] { (void)InputNormalizer::name("   "); }, "HT1", "name empty");

    assert(InputNormalizer::digits("079 204-005.678", false) == "079204005678");
    assert(InputNormalizer::digits("+84 987 654 321", true) == "0987654321");

    // E08: "+84900000001" -> "0900000001", giữ đủ 10 số khi tạo FullTimeEmployee thật
    const hr::Text phoneE08 = InputNormalizer::digits("+84900000001", true);
    assert(phoneE08 == "0900000001" && phoneE08.size() == 10);
    hr::FullTimeEmployee empE08("NV008", "Nguyen Van An", "079204005678", phoneE08, ftCfg(8000000, 1000000));
    assert(empE08.getPhoneNumber() == "0900000001");

    expectErrorCode([] { (void)InputNormalizer::digits("  ", false); }, "CC1", "cid empty");
    expectErrorCode([] { (void)InputNormalizer::digits("  ", true); }, "DT1", "phone empty");

    assert(InputNormalizer::key("  Đỗ   Minh  Đức ") == "do minh duc");
    expectErrorCode([] { (void)InputNormalizer::key("   "); }, "TK1", "key empty");

    assert(InputNormalizer::type("full time") == "Full-time");
    assert(InputNormalizer::type("PartTime") == "Part-time");
    assert(InputNormalizer::type("sale") == "Sales");
    expectErrorCode([] { (void)InputNormalizer::type(""); }, "LN1", "type empty");
    expectErrorCode([] { (void)InputNormalizer::type("Intern"); }, "LN2", "type invalid");

    assert(InputNormalizer::money("8.800.000 đ", "LC") == 8800000);
    assert(InputNormalizer::money("200,000 VND", "PC") == 200000);
    assert(InputNormalizer::money("70.000.000 đ", "DS") == 70000000);
    assert(InputNormalizer::money("-500000", "LC") == -500000);
    expectErrorCode([] { (void)InputNormalizer::money("8.8 triệu", "LC"); }, "LC2", "money invalid");
    expectErrorCode([] { (void)InputNormalizer::money("", "PC"); }, "PC1", "allowance empty");
    expectErrorCode([] { (void)InputNormalizer::money("", "DS"); }, "DS1", "sales empty");
    expectErrorCode([] { (void)InputNormalizer::money("70 triệu", "DS"); }, "DS2", "sales invalid");

    assert(std::fabs(InputNormalizer::number("7,5 giờ", "SG") - 7.5) < 1e-9);
    assert(std::fabs(InputNormalizer::number("5,5 %", "HH") - 5.5) < 1e-9);
    expectErrorCode([] { (void)InputNormalizer::number("tám", "SG"); }, "SG2", "hours invalid");

    assert(InputNormalizer::date("2-12-2026").iso() == "2026-12-02");
    expectErrorCode([] { (void)InputNormalizer::date("2026/12/02"); }, "NG2", "date bad order");
    assert(InputNormalizer::period("12/2026").key() == "2026-12");
    expectErrorCode([] { (void)InputNormalizer::period("12/26"); }, "NM2", "period short year");

    std::cout << "[PASS] InputNormalizer (D3-05, real WorkDate/PayPeriod/Employee)\n";
}

void testFullTimeEmployee() {
    hr::PayPeriod p(12, 2026); // 216 giờ chuẩn theo PayPeriod thật
    hr::FullTimeEmployee emp("NV001", "Nguyen Van An", "079204005678", "0987654321", ftCfg(8000000, 1000000));
    const hr::Employee& baseRef = emp;
    assert(baseRef.getTypeName() == "Full-time");
    assert(!baseRef.needsSalesAmount());

    // F01-F04
    assert(std::llround(baseRef.calculateSalary(hr::SalaryInput(200.0, p))) == 8333333);
    assert(std::llround(baseRef.calculateSalary(hr::SalaryInput(216.0, p))) == 9000000);
    assert(std::llround(baseRef.calculateSalary(hr::SalaryInput(224.0, p))) == 9000000);
    // F04: cùng 192 giờ, đủ chuẩn tháng 2 nhưng dưới chuẩn tháng 12.
    const hr::PayPeriod feb(2, 2026);
    assert(std::llround(baseRef.calculateSalary(hr::SalaryInput(192.0, feb))) == 9000000 &&
           std::llround(baseRef.calculateSalary(hr::SalaryInput(192.0, p))) == 8000000);

    // F05: PC = -1 -> ném PC3 và giữ PC cũ
    expectErrorCode([&] { emp.updateSalaryInfo(ftCfg(8000000, -1)); }, "PC3", "F05 negative allowance");
    assert(emp.getSalaryInfo().allowance == 1000000);

    // F06: LCB = 0 -> ném LC3
    expectErrorCode([] {
        hr::FullTimeEmployee bad("NV002", "Tran Binh", "079204005679", "0987654322", ftCfg(0, 1000000));
    }, "LC3", "F06 zero baseSalary");

    // F07: H = 0 -> ném E_PAY_HOURS
    expectErrorCode([&] { (void)baseRef.calculateSalary(hr::SalaryInput(0.0, p)); }, "E_PAY_HOURS", "F07 zero hours");

    // F08: NV đã nghỉ -> updateSalaryInfo ném MA5, giữ cấu hình cũ
    emp.updateSalaryInfo(ftCfg(9000000, 500000));
    emp.markAsResigned();
    expectErrorCode([&] { emp.updateSalaryInfo(ftCfg(9000000, 0)); }, "MA5", "F08 edit resigned");
    assert(emp.getSalaryInfo().baseSalary == 9000000);
    assert(emp.getSalaryInfo().allowance == 500000);

    std::cout << "[PASS] FullTimeEmployee (D3-05: F01-F08, real Employee/SalaryInput/PayPeriod)\n";
}

void testEmployeeManager() {
    hr::EmployeeManager mgr;
    mgr.add("NV003", "Le Van Cuong", "079204000003", "0901000003", "Sales", salesCfg(7000000, 5.0));
    mgr.add("NV001", "Nguyen Van An", "079204000001", "0901000001", "Full-time", ftCfg(8000000, 1000000));
    mgr.add("NV002", "Tran Binh", "079204000002", "0901000002", "Part-time", ptCfg(35000));
    mgr.add("NV005", "Do Minh Duc", "079204000005", "0901000005", "Full-time", ftCfg(8500000, 500000));

    // Sorted list
    const hr::Ids ids = mgr.list();
    assert(ids.size() == 4 && ids[0] == "NV001" && ids[1] == "NV002" && ids[2] == "NV003" && ids[3] == "NV005");

    // Duplicate checks (Active)
    expectErrorCode([&] {
        mgr.add("NV001", "Nguoi Khac", "079204000099", "0901000099", "Full-time", ftCfg(8000000, 0));
    }, "MA3", "duplicate ID");
    expectErrorCode([&] {
        mgr.add("NV004", "Nguoi Khac", "079204000001", "0901000099", "Full-time", ftCfg(8000000, 0));
    }, "CC5", "duplicate active CID");
    expectErrorCode([&] {
        mgr.add("NV004", "Nguoi Khac", "079204000099", "0901000001", "Full-time", ftCfg(8000000, 0));
    }, "DT6", "duplicate active phone");

    // Search MR1 (accent-insensitive query + multi-field)
    assert(mgr.search("name", "cường") == hr::Ids({"NV003"}));
    assert(mgr.search("name", "đức") == hr::Ids({"NV005"}));
    assert(mgr.search("id", "nv002") == hr::Ids({"NV002"}));
    assert(mgr.search("type", "part") == hr::Ids({"NV002"}));
    assert(mgr.search("", "sales") == hr::Ids({"NV003"}));
    expectErrorCode([&] { (void)mgr.search("name", "   "); }, "TK1", "search empty");
    expectErrorCode([&] { (void)mgr.search("name", "khongtontai"); }, "TK2", "search not found");

    // Atomic edit rollback on invalid phone & duplicate CID/phone
    expectErrorCode([&] {
        mgr.edit("NV001", "Ten Moi Hop Le", "079204000001", "0901", nullptr);
    }, "DT3", "edit rollback");
    assert(mgr.get("NV001").getFullName() == "Nguyen Van An");
    expectErrorCode([&] {
        mgr.edit("NV001", "Nguyen Van An", "079204000002", "0901000001", nullptr);
    }, "CC5", "edit duplicate CID");
    expectErrorCode([&] {
        mgr.edit("NV001", "Nguyen Van An", "079204000001", "0901000002", nullptr);
    }, "DT6", "edit duplicate phone");

    // Resign, block edit (MA5), block duplicate ID even when Resigned (MA3), allow rehire
    mgr.removeOrResign("NV001", true);
    assert(!mgr.get("NV001").isActive());
    expectErrorCode([&] {
        mgr.edit("NV001", "Nguyen Van An Moi", "079204000001", "0901000001", nullptr);
    }, "MA5", "edit resigned");
    expectErrorCode([&] {
        mgr.add("NV001", "Nguoi Moi", "079204000088", "0901000088", "Full-time", ftCfg(8000000, 0));
    }, "MA3", "duplicate resigned ID");
    mgr.add("NV004", "Nguyen Van An", "079204000001", "0901000001", "Part-time", ptCfg(40000));
    assert(mgr.get("NV004").isActive());

    // Hard remove when no history
    mgr.removeOrResign("NV002", false);
    expectErrorCode([&] { (void)mgr.get("NV002"); }, "MA4", "hard deleted NV002");

    // dump & restore round-trip + corrupted restore safety
    hr::Image img;
    mgr.dump(img);
    hr::EmployeeManager restored;
    restored.restore(img);
    assert(restored.list().size() == 4);
    assert(!restored.get("NV001").isActive());
    assert(restored.get("NV004").getTypeName() == "Part-time");

    hr::Image badCols;
    badCols["employee"] = {{"NV010", "Thiếu Cột"}};
    expectErrorCode([&] { restored.restore(badCols); }, "E_STORAGE_ROW", "restore short row");
    assert(restored.list().size() == 4);

    hr::Image badMoney = img;
    badMoney["employee"][0][6] = "abc";
    expectErrorCode([&] { restored.restore(badMoney); }, "E_STORAGE_ROW", "restore bad money");
    assert(restored.list().size() == 4);

    hr::Image badStatus = img;
    badStatus["employee"][0][4] = "Unknown";
    expectErrorCode([&] { restored.restore(badStatus); }, "E_STATUS", "restore bad status");
    assert(restored.list().size() == 4);

    hr::Image dupId = img;
    dupId["employee"].push_back(dupId["employee"][0]);
    expectErrorCode([&] { restored.restore(dupId); }, "MA3", "restore duplicate ID");
    assert(restored.list().size() == 4);

    std::cout << "[PASS] EmployeeManager (D3-06 + MR1, real Employee/PartTime/Sales)\n";
}

} // namespace

int main() {
    testInputNormalizer();
    testFullTimeEmployee();
    testEmployeeManager();
    std::cout << "ALL D3-05 & D3-06 REAL-CODE TESTS PASSED!\n";
    return 0;
}
