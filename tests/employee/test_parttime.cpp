// D3-04. Chạy tại thư mục gốc bằng tests/run-d304.ps1.
#include "../check.h"
#include "employee/PartTimeEmployee.h"

#include <limits>

using namespace hr;

namespace {

SalaryUpdateInput rate(Money value) {
    SalaryUpdateInput cfg;
    cfg.hourlyRate = value;
    cfg.hasHourlyRate = true;
    return cfg;
}

PartTimeEmployee makeEmployee(const SalaryUpdateInput& cfg,
                              EmploymentStatus state = EmploymentStatus::Active) {
    return PartTimeEmployee("NV002", "Binh An", "000000000002", "0900000002", cfg, state);
}

void testSalary(const Employee& employee, const PayPeriod& period) {
    const auto pay = [&](double hours) {
        return employee.calculateSalary(SalaryInput(hours, period));
    };
    check(employee.getTypeName() == "Part-time", "Tên loại qua Employee");
    check(pay(80) == 2800000, "P01 80 giờ ra 2.800.000");
    check(pay(7.5) == 262500, "P02 7,5 giờ ra 262.500");
    check(pay(224) == 7840000 && pay(224) - pay(216) == 280000,
          "P03 224 giờ ra 7.840.000, hơn 216 giờ đúng 280.000");
    check(!employee.needsSalesAmount() && pay(1) == 35000, "P06 1 giờ không cần doanh số");
    check(employee.calculateSalary(SalaryInput(1, period, 1000000)) == 35000,
          "Doanh số không làm thay đổi tiền công");
    check(makeEmployee(rate(35001)).calculateSalary(SalaryInput(0.5, period)) == 17500.5,
          "P07 giữ nguyên 17.500,5 trước khi làm tròn ở PayrollManager");
    check(codeOf([&] { pay(0); }) == "E_PAY_HOURS", "Từ chối gọi tính lương với 0 giờ");
    check(codeOf([&] { pay(-1); }) == "E_PAY_HOURS", "SalaryInput chặn giờ âm");
    check(codeOf([&] { pay(std::numeric_limits<double>::quiet_NaN()); }) == "E_PAY_HOURS",
          "SalaryInput chặn NaN");
    check(codeOf([&] { pay(std::numeric_limits<double>::max()); }) == "E_PAY_RANGE",
          "Không trả về tiền công vô hạn");
}

void testConfiguration(Employee& employee, const PayPeriod& period) {
    auto snapshot = employee.getSalaryInfo();
    check(snapshot.hasHourlyRate && !snapshot.hasBaseSalary && !snapshot.hasAllowance &&
          !snapshot.hasCommissionRate, "Chỉ bật cờ đơn giá");
    snapshot.hourlyRate = 1;
    check(employee.getSalaryInfo().hourlyRate == 35000, "Bản sao không sửa được đơn giá");
    check(codeOf([] { makeEmployee({}); }) == "DG1", "Tạo thiếu đơn giá");
    check(codeOf([] { makeEmployee(rate(-1)); }) == "DG3", "Tạo với đơn giá âm");
    check(codeOf([&] { employee.updateSalaryInfo(rate(0)); }) == "DG3" &&
          employee.getSalaryInfo().hourlyRate == 35000, "P04 đơn giá 0 bị từ chối, giữ 35.000");
    check(codeOf([&] { employee.updateSalaryInfo({}); }) == "DG1", "Sửa thiếu đơn giá");
    auto extra = rate(40000);
    extra.hasAllowance = true;
    check(codeOf([&] { employee.validateSalaryInfo(extra); }) == "E_SALARY_FIELDS" &&
          employee.getSalaryInfo().hourlyRate == 35000, "P05 thừa phụ cấp, giữ 35.000");
    extra = rate(40000);
    extra.hasBaseSalary = true;
    check(codeOf([&] { makeEmployee(extra); }) == "E_SALARY_FIELDS", "Tạo thừa lương cơ bản");
    extra = rate(40000);
    extra.hasCommissionRate = true;
    check(codeOf([&] { employee.updateSalaryInfo(extra); }) == "E_SALARY_FIELDS",
          "Sửa thừa hoa hồng");
    employee.validateSalaryInfo(rate(40000));
    check(employee.getSalaryInfo().hourlyRate == 35000, "Kiểm tra hợp lệ chưa đổi đơn giá");
    employee.updateSalaryInfo(rate(40000));
    check(employee.getSalaryInfo().hourlyRate == 40000 &&
          employee.calculateSalary(SalaryInput(2, period)) == 80000, "Áp dụng đơn giá mới");
}

void testResigned(const PayPeriod& period) {
    auto restored = makeEmployee(rate(35000), EmploymentStatus::Resigned);
    Employee& employee = restored;
    check(codeOf([&] { employee.updateSalaryInfo(rate(40000)); }) == "MA5",
          "P08 đã nghỉ thì khóa sửa");
    check(employee.calculateSalary(SalaryInput(8, period)) == 280000,
          "P08 vẫn tính 8 giờ kỳ cũ theo đơn giá đã lưu");
    check(codeOf([&] { employee.validateSalaryInfo({}); }) == "MA5",
          "Kiểm tra trạng thái trước khi xét cấu hình");
    check(codeOf([] { makeEmployee(rate(0), EmploymentStatus::Resigned); }) == "DG3",
          "Khôi phục hồ sơ đã nghỉ vẫn kiểm tra đơn giá");
}

} // namespace

int main() {
    const PayPeriod period(12, 2026);
    auto employee = makeEmployee(rate(35000));
    testSalary(employee, period);
    testConfiguration(employee, period);
    testResigned(period);
    return finish();
}
