// Kiểm thử PartTimeEmployee (D3-04, Huy). Chạy bằng: bash tests/run-huy.sh

#include "../check.h"
#include "employee/PartTimeEmployee.h"

using namespace hr;

static SalaryUpdateInput rate(Money value) {
    SalaryUpdateInput cfg;
    cfg.hourlyRate = value;
    cfg.hasHourlyRate = true;
    return cfg;
}

static PartTimeEmployee make(Money value, EmploymentStatus state = EmploymentStatus::Active) {
    return PartTimeEmployee("NV002", "Binh An", "000000000002", "0900000002", rate(value), state);
}

int main() {
    PayPeriod dec(12, 2026);
    PartTimeEmployee partTime = make(35000);
    Employee& e = partTime; // Gọi qua lớp cha để chứng minh đa hình.

    check(e.calculateSalary(SalaryInput(80, dec)) == 2800000, "P01 80 giờ ra 2.800.000");
    check(e.calculateSalary(SalaryInput(7.5, dec)) == 262500, "P02 7,5 giờ ra 262.500");
    check(e.calculateSalary(SalaryInput(224, dec)) == 7840000, "P03 224 giờ ra 7.840.000, không trần");
    check(codeOf([&] { e.updateSalaryInfo(rate(0)); }) == "DG3", "P04 đơn giá 0 báo DG3");
    check(e.getSalaryInfo().hourlyRate == 35000, "P04 vẫn giữ 35.000");

    SalaryUpdateInput extra = rate(40000);
    extra.hasAllowance = true;
    check(codeOf([&] { e.validateSalaryInfo(extra); }) == "E_SALARY_FIELDS", "P05 thừa phụ cấp");
    check(codeOf([&] { e.updateSalaryInfo(SalaryUpdateInput()); }) == "DG1", "Thiếu đơn giá báo DG1");
    check(!e.needsSalesAmount(), "P06 không cần doanh số");
    check(make(35001).calculateSalary(SalaryInput(0.5, dec)) == 17500.5, "P07 chưa làm tròn: 17.500,5");
    check(codeOf([&] { e.calculateSalary(SalaryInput(0, dec)); }) == "E_PAY_HOURS", "0 giờ báo E_PAY_HOURS");

    PartTimeEmployee resigned = make(35000, EmploymentStatus::Resigned);
    check(codeOf([&] { resigned.updateSalaryInfo(rate(40000)); }) == "MA5", "P08 đã nghỉ thì khóa sửa");
    check(resigned.calculateSalary(SalaryInput(8, dec)) == 280000, "P08 vẫn tính được kỳ cũ");

    check(codeOf([] { make(-1); }) == "DG3", "Không tạo được với đơn giá âm");
    e.updateSalaryInfo(rate(40000));
    check(e.getSalaryInfo().hourlyRate == 40000, "Sửa đơn giá hợp lệ");
    check(e.getTypeName() == "Part-time", "Tên loại là Part-time");
    return finish();
}
