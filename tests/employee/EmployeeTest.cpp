#include "employee/Employee.h"

#include <cassert>
#include <iostream>
#include <type_traits>

namespace {
using namespace hr;

static_assert(std::is_abstract_v<Employee>);
static_assert(std::has_virtual_destructor_v<Employee>);
static_assert(!std::is_copy_constructible_v<Employee>);

// Lớp con mẫu để kiểm tra D3-01 độc lập với các công thức lương.
class TestEmployee final : public Employee {
public:
    TestEmployee(const Text& id = "NV001", const Text& name = "Đỗ Mỹ An",
                 const Text& cid = "001234567890", const Text& phone = "0900000000",
                 EmploymentStatus state = EmploymentStatus::Active)
        : Employee(id, name, cid, phone, state) {}

    double calculateSalary(const SalaryInput&) const override { return 0; }
    Text getTypeName() const override { return "Test"; }
    SalaryUpdateInput getSalaryInfo() const override { return {}; }
    void validateSalaryInfo(const SalaryUpdateInput&) const override { ensureActive(); }
    void updateSalaryInfo(const SalaryUpdateInput& cfg) override { validateSalaryInfo(cfg); }
};

template<class Action>
void expectError(const Text& code, Action action) {
    try {
        action();
    } catch (const ValidationException& error) {
        assert(error.getErrorCode() == code);
        assert(*error.what() != '\0');
        return;
    }
    assert(false && "Expected ValidationException");
}

void testConstruction() {
    ValidationException error("TEST", "Message");
    assert(error.getErrorCode() == "TEST" && Text(error.what()) == "Message");
    assert(TestEmployee("NV000").isActive());
    assert(TestEmployee("NV999").getEmployeeId() == "NV999");
    expectError("MA1", [] { TestEmployee e(" "); });
    for (const char* id : {"N1", "NV01", "NV0001", "NV0A1", "nv001"})
        expectError("MA2", [id] { TestEmployee e(id); });
    expectError("E_STATUS", [] {
        TestEmployee e("NV001", "An An", "001234567890", "0900000000",
                       static_cast<EmploymentStatus>(2));
    });
    for (const char* phone : {"0300000000", "0500000000", "0700000000", "0800000000", "0900000000"})
        assert(TestEmployee("NV001", "Đặng Thị Ánh", "001234567890", phone).getPhoneNumber() == phone);
}

void testPersonalInfo() {
    TestEmployee e;
    assert(e.getCitizenId() == "001234567890" && !e.needsSalesAmount());
    struct InvalidInput {
        Text code, name, cid = "001234567890", phone = "0900000000";
    };
    const InvalidInput cases[] = {
        {"HT1", ""}, {"HT1", "  \t"}, {"HT2", "An 1"}, {"HT3", "An @"},
        {"HT3", "An B\xE1\xBB"}, {"HT3", "An B\xFF"}, {"HT4", "  An  "},
        {"CC1", "An An", ""}, {"CC2", "An An", "X"},
        {"CC3", "An An", "01234567890"}, {"CC4", "An An", "0123456789012"},
        {"DT1", "An An", "002345678901", ""}, {"DT2", "An An", "002345678901", "X"},
        {"DT3", "An An", "002345678901", "090000000"},
        {"DT4", "An An", "002345678901", "09000000000"},
        {"DT5", "An An", "002345678901", "0100000000"},
        {"DT5", "An An", "002345678901", "1900000000"}
    };
    for (const auto& input : cases) {
        expectError(input.code, [&] { TestEmployee invalid("NV001", input.name, input.cid, input.phone); });
        expectError(input.code, [&] { e.updatePersonalInfo(input.name, input.cid, input.phone); });
        assert(e.getFullName() == "Đỗ Mỹ An" && e.getCitizenId() == "001234567890" &&
               e.getPhoneNumber() == "0900000000");
    }
    e.validatePersonalInfo("Nguyễn Vũ", "002345678901", "0300000000");
    assert(e.getFullName() == "Đỗ Mỹ An");
    e.updatePersonalInfo("Nguyễn Vũ", "002345678901", "0300000000");
    assert(e.getEmployeeId() == "NV001" && e.getFullName() == "Nguyễn Vũ" &&
           e.getCitizenId() == "002345678901" && e.getPhoneNumber() == "0300000000");
}

void testResignation() {
    TestEmployee e;
    e.markAsResigned();
    e.markAsResigned();
    assert(!e.isActive() && e.getStatus() == EmploymentStatus::Resigned);
    expectError("MA5", [&] { e.validatePersonalInfo("", "", ""); });
    expectError("MA5", [&] { e.updatePersonalInfo("An An", "002345678901", "0300000000"); });
    expectError("MA5", [&] { e.updateSalaryInfo({}); });
    assert(e.getFullName() == "Đỗ Mỹ An");
    TestEmployee restored("NV002", "An An", "002345678901", "0300000000", EmploymentStatus::Resigned);
    assert(!restored.isActive() && restored.getFullName() == "An An");
    expectError("HT1", [] {
        TestEmployee invalid("NV002", "", "002345678901", "0300000000", EmploymentStatus::Resigned);
    });
}
} // namespace

int main() {
    testConstruction();
    testPersonalInfo();
    testResignation();
    std::cout << "D3-01: PASS\n";
}
