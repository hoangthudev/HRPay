#include "../check.h"
#include "attendance/AttendanceRecord.h"
#include "employee/PartTimeEmployee.h"
#include "employee/SalesEmployee.h"

#include <memory>
#include <vector>

using namespace hr;

int main() {
    SalaryUpdateInput hourly;
    hourly.hasHourlyRate = true;
    hourly.hourlyRate = 35000;

    SalaryUpdateInput sales;
    sales.hasBaseSalary = true;
    sales.baseSalary = 2160000;
    sales.hasCommissionRate = true;
    sales.commissionRate = 5;

    std::vector<std::unique_ptr<Employee>> staff;
    staff.push_back(std::make_unique<PartTimeEmployee>(
        "NV002", "Binh An", "000000000002", "0900000002", hourly));
    staff.push_back(std::make_unique<SalesEmployee>(
        "NV003", "Chi An", "000000000003", "0900000003", sales));

    // Cùng một lời gọi ảo. Chỉ dữ liệu đầu vào phụ thuộc nhu cầu doanh số.
    const WorkDate day(1, 12, 2026);
    std::vector<double> salaries;
    for (const auto& employee : staff) {
        const AttendanceRecord record(employee->getEmployeeId(), day, 8);
        const PayPeriod period = record.when().period();
        const SalaryInput input = employee->needsSalesAmount()
            ? SalaryInput(record.value(), period, 1000000)
            : SalaryInput(record.value(), period);
        salaries.push_back(employee->calculateSalary(input));
    }
    check(salaries[0] == 280000, "Part-time: 8 giờ theo đơn giá 35.000");
    check(salaries[1] == 2210000, "Sales: 8 giờ nhận đủ 2.160.000 và 5% của 1.000.000");
    return finish();
}
