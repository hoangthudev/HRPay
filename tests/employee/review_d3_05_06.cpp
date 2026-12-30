#include "../check.h"
#include "common/InputNormalizer.h"
#include "employee/EmployeeManager.h"

#include <algorithm>
#include <iomanip>

using namespace hr;

int main() {
    SalaryUpdateInput full;
    full.hasBaseSalary = full.hasAllowance = true;
    full.baseSalary = 8000000;
    full.allowance = 1000000;
    const Text oldId = "000000000001", otherId = "000000000002";
    const Text oldPhone = "0900000001", otherPhone = "0900000002";
    EmployeeManager staff;
    staff.add("NV001", "An An", oldId, oldPhone, "Full-time", full);
    check(codeOf([&] {
        staff.add(InputNormalizer::code(" nv001 "), "Chi An", otherId, otherPhone, "Full-time", full);
    }) == "MA3", "E01 duplicate after normalization");
    auto invalid = full;
    invalid.allowance = -1;
    check(codeOf([&] {
        staff.edit("NV001", "Ten Moi", oldId, oldPhone, &invalid);
    }) == "PC3" && staff.get("NV001").getFullName() == "An An" &&
        staff.get("NV001").getSalaryInfo().allowance == 1000000, "E05 rollback name and allowance");
    check(codeOf([&] { staff.search("id", "NV00"); }) == "TK2", "MR1 reject partial employee ID");
    staff.removeOrResign("NV001", true);
    Image original;
    staff.dump(original);
    const auto addResult = codeOf([&] {
        staff.add("NV002", "Chi An", otherId, oldPhone, "Full-time", full);
    });
    std::cout << "E04 add: " << addResult << "\n";
    check(addResult == "DT6" && staff.list().size() == 1, "E04 different citizen cannot reuse former phone");
    staff.restore(original);
    staff.add("NV002", "Chi An", otherId, otherPhone, "Full-time", full);
    const auto editResult = codeOf([&] {
        staff.edit("NV002", "Chi An", otherId, oldPhone, nullptr);
    });
    std::cout << "E04 edit: " << editResult << "\n";
    check(editResult == "DT6" && staff.get("NV002").getPhoneNumber() == otherPhone, "E04 edit preserves phone");
    Image corrupted = original;
    corrupted["employee"].push_back({"NV003", "Chi An", otherId, oldPhone, "Active",
                                     "Full-time", "8000000", "0", "", ""});
    const auto restoreResult = codeOf([&] { staff.restore(corrupted); });
    std::cout << "E04 restore: " << restoreResult << "\n";
    check(restoreResult == "DT6" && staff.list() == Ids({"NV001", "NV002"}), "E04 reject inconsistent image");
    auto& rows = corrupted.at("employee");
    std::reverse(rows.begin(), rows.end());
    check(codeOf([&] { staff.restore(corrupted); }) == "DT6", "E04 reversed restore order");
    staff.restore(original);
    check(codeOf([&] { staff.removeOrResign("NV001", false); }) == "MA5",
          "Cannot delete a resigned employee");
    staff.add("NV004", "An An", oldId, oldPhone, "Full-time", full);
    check(staff.get("NV004").isActive() && !staff.get("NV001").isActive(), "E03 same citizen rehire");

    SalaryUpdateInput sales;
    sales.hasBaseSalary = sales.hasCommissionRate = true;
    sales.baseSalary = 7000000;
    sales.commissionRate = 4.999999999999;
    staff.add("NV005", "Minh An", otherId, otherPhone, "Sales", sales);
    Image saved;
    staff.dump(saved);
    staff.restore(saved);
    const double actual = staff.get("NV005").getSalaryInfo().commissionRate;
    std::cout << std::setprecision(17) << "Commission: " << sales.commissionRate << " -> " << actual << "\n";
    check(actual == sales.commissionRate, "Commission preserved by dump/restore");
    check(codeOf([] { InputNormalizer::number("8%", "SG"); }) == "SG2", "Hour field rejects percent");
    check(codeOf([] { InputNormalizer::number("5h", "HH"); }) == "HH2", "Commission field rejects hours");
    check(codeOf([] { InputNormalizer::number("0x10", "SG"); }) == "SG2", "Hour field rejects hexadecimal");
    check(codeOf([] { InputNormalizer::number("1e2", "HH"); }) == "HH2", "Reject exponent");
    check(codeOf([] { InputNormalizer::number("nan", "SG"); }) == "SG2", "Reject NaN");
    check(codeOf([] { InputNormalizer::number("+-5", "HH"); }) == "HH2", "Reject two signs");
    check(InputNormalizer::number("+7,5h", "SG") == 7.5, "Accept decimal comma and hours");
    check(codeOf([&] { staff.search("type", "time"); }) == "TK2", "No partial type label");
    check(staff.search("id", " nv004 ") == Ids{"NV004"}, "Exact normalized ID");
    saved.at("employee").front().push_back("unexpected");
    check(codeOf([&] { staff.restore(saved); }) == "E_STORAGE_ROW", "Reject surplus columns");
    return finish();
}
