#include "attendance/PayPeriod.h"
#include "common/ValidationException.h"
#include "employee/Employee.h"
#include "employee/SalesEmployee.h"
#include "payroll/SalaryInput.h"
#include "payroll/SalaryUpdateInput.h"

#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <string>

namespace {

int gPassed = 0;
int gFailed = 0;

void report(const std::string& name, bool ok, const std::string& detail = "") {
    if (ok) {
        ++gPassed;
        std::cout << "[PASS] " << name << "\n";
    } else {
        ++gFailed;
        std::cout << "[FAIL] " << name;
        if (!detail.empty()) {
            std::cout << " -> " << detail;
        }
        std::cout << "\n";
    }
}

bool expectErrorCode(
    const std::string& name,
    const std::string& expectedCode,
    const std::function<void()>& fn) {
    try {
        fn();
        report(name, false, "Không ném ValidationException (kỳ vọng " + expectedCode + ")");
        return false;
    } catch (const hr::ValidationException& ex) {
        const bool ok = (ex.getErrorCode() == expectedCode);
        report(
            name,
            ok,
            ok ? "" : ("Nhận mã " + ex.getErrorCode() + ", kỳ vọng " + expectedCode));
        return ok;
    } catch (const std::exception& ex) {
        report(name, false, std::string("Ngoại lệ khác: ") + ex.what());
        return false;
    }
}

hr::SalaryUpdateInput makeSalesCfg(hr::Money base, double rate) {
    hr::SalaryUpdateInput cfg;
    cfg.baseSalary = base;
    cfg.commissionRate = rate;
    cfg.hasBaseSalary = true;
    cfg.hasCommissionRate = true;
    return cfg;
}

hr::SalesEmployee makeSampleEmployee(
    hr::EmploymentStatus status = hr::EmploymentStatus::Active) {
    return hr::SalesEmployee(
        "NV003",
        "Nguyen Van C",
        "079095000003",
        "0901234563",
        makeSalesCfg(7000000, 5.0),
        status);
}

} // namespace

int main() {
    const hr::PayPeriod dec2026(12, 2026);
    const hr::Money sampleSales = 70000000;

    // Kiểm tra chuẩn giờ của kỳ mẫu 12/2026 và kỳ khác 216 (02/2026 = 192 giờ).
    {
        hr::SalaryInput inDec(200.0, dec2026, sampleSales);
        report(
            "SalaryInput lấy standardHours từ PayPeriod 12/2026 (216)",
            inDec.getStandardHours() == 216);

        const hr::PayPeriod feb2026(2, 2026);
        hr::SalaryInput inFeb(96.0, feb2026);
        report(
            "SalaryInput không ghi cứng 216 (02/2026 = 192, ratio 96/192 = 0.5)",
            inFeb.getStandardHours() == 192 &&
                std::fabs(inFeb.ratio() - 0.5) < 1e-12 &&
                !inFeb.hasSales());
    }

    // S01: BR-03 trả đủ lương cơ bản dù chưa đạt giờ chuẩn.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput in(200.0, dec2026, sampleSales);
        const double raw = baseRef.calculateSalary(in);
        report("S01: H=200 -> 10.500.000", raw == 10500000.0);
    }

    // S02: H=88, không có doanh số -> DS1.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput in(88.0, dec2026);
        report("S02 (phụ): hasSales() == false khi không truyền doanh số", !in.hasSales());
        expectErrorCode("S02: H=88, không có DS -> DS1", "DS1", [&]() {
            (void)baseRef.calculateSalary(in);
        });
    }

    // S03: H=216, DS=0 -> hasSales() true, lương = 7.000.000.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput in(216.0, dec2026, 0);
        const long long rounded = std::llround(baseRef.calculateSalary(in));
        report(
            "S03: H=216, DS=0 -> hasSales() true, 7.000.000",
            in.hasSales() && in.getSalesAmount() == 0 && rounded == 7000000);
    }

    // S04: H=224 và H=216 -> đều 10.500.000.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput in224(224.0, dec2026, sampleSales);
        hr::SalaryInput in216(216.0, dec2026, sampleSales);
        report(
            "S04: H=224 và H=216 -> đều 10.500.000",
            std::llround(baseRef.calculateSalary(in224)) == 10500000 &&
                std::llround(baseRef.calculateSalary(in216)) == 10500000 &&
                std::fabs(in224.ratio() - 1.0) < 1e-12);
    }

    // S05: sửa HH=101 -> HH3, giữ nguyên cả lương cơ bản và hoa hồng cũ.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        expectErrorCode("S05: sửa HH=101 -> HH3", "HH3", [&]() {
            baseRef.updateSalaryInfo(makeSalesCfg(9000000, 101.0));
        });
        const hr::SalaryUpdateInput after = baseRef.getSalaryInfo();
        report(
            "S05 (kiểm tra nguyên vẹn): giữ nguyên LCB 7.000.000 và HH 5%",
            after.hasBaseSalary && after.hasCommissionRate &&
                !after.hasAllowance && !after.hasHourlyRate &&
                after.baseSalary == 7000000 &&
                std::fabs(after.commissionRate - 5.0) < 1e-12);
    }

    // S06: 88 giờ vẫn nhận đủ lương cơ bản và hoa hồng.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput in(88.0, dec2026, sampleSales);
        report(
            "S06: H=88 -> 10.500.000",
            baseRef.calculateSalary(in) == 10500000.0);
    }

    // S07: H=-1 -> E_PAY_HOURS; H=8, DS=-1 -> DS3.
    expectErrorCode("S07a: H=-1 -> E_PAY_HOURS", "E_PAY_HOURS", [&]() {
        hr::SalaryInput bad(-1.0, dec2026);
        (void)bad;
    });
    expectErrorCode("S07b: H=8, DS=-1 -> DS3", "DS3", [&]() {
        hr::SalaryInput bad(8.0, dec2026, -1);
        (void)bad;
    });

    // S08 (một phần): H=0 tạo được SalaryInput, gọi calculateSalary trực tiếp -> E_PAY_HOURS.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        hr::SalaryInput inZero(0.0, dec2026, sampleSales);
        report(
            "S08 (phụ): SalaryInput(H=0, có DS) tạo được",
            inZero.getTotalHours() == 0.0 && inZero.hasSales());
        expectErrorCode("S08 (một phần): calculateSalary với H=0 -> E_PAY_HOURS", "E_PAY_HOURS", [&]() {
            (void)baseRef.calculateSalary(inZero);
        });
    }

    // Thông tin loại nhân viên và getSalaryInfo.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        const hr::SalaryUpdateInput info = baseRef.getSalaryInfo();
        report(
            "getTypeName() == Sales, needsSalesAmount() == true, cờ getSalaryInfo() chính xác",
            baseRef.getTypeName() == "Sales" &&
                baseRef.needsSalesAmount() &&
                info.hasBaseSalary && info.hasCommissionRate &&
                !info.hasAllowance && !info.hasHourlyRate);
    }

    // Biên hoa hồng: 0, 100, -0.1, NaN, +Inf, -Inf.
    {
        hr::SalesEmployee emp0(
            "NV010", "Tran A", "079095000010", "0901234510", makeSalesCfg(7000000, 0.0));
        hr::Employee& ref0 = emp0;
        hr::SalaryInput in(216.0, dec2026, sampleSales);
        report(
            "Biên HH = 0% hợp lệ -> 7.000.000",
            std::llround(ref0.calculateSalary(in)) == 7000000);

        hr::SalesEmployee emp100(
            "NV011", "Tran B", "079095000011", "0901234511", makeSalesCfg(7000000, 100.0));
        hr::Employee& ref100 = emp100;
        report(
            "Biên HH = 100% hợp lệ -> 77.000.000",
            std::llround(ref100.calculateSalary(in)) == 77000000);

        const double nanVal = std::numeric_limits<double>::quiet_NaN();
        const double infVal = std::numeric_limits<double>::infinity();

        expectErrorCode("Biên HH = -0.1 -> HH3", "HH3", [&]() {
            hr::SalesEmployee bad(
                "NV012", "Tran C", "079095000012", "0901234512", makeSalesCfg(7000000, -0.1));
            (void)bad;
        });
        expectErrorCode("Biên HH = NaN -> HH3", "HH3", [&]() {
            hr::SalesEmployee bad(
                "NV013", "Tran D", "079095000013", "0901234513", makeSalesCfg(7000000, nanVal));
            (void)bad;
        });
        expectErrorCode("Biên HH = +Inf -> HH3", "HH3", [&]() {
            hr::SalesEmployee bad(
                "NV014", "Tran E", "079095000014", "0901234514", makeSalesCfg(7000000, infVal));
            (void)bad;
        });
        expectErrorCode("Biên HH = -Inf -> HH3", "HH3", [&]() {
            hr::SalesEmployee bad(
                "NV015", "Tran F", "079095000015", "0901234515", makeSalesCfg(7000000, -infVal));
            (void)bad;
        });
    }

    // Biên giờ làm việc: NaN, +Inf, -Inf.
    {
        const double nanVal = std::numeric_limits<double>::quiet_NaN();
        const double infVal = std::numeric_limits<double>::infinity();
        expectErrorCode("Biên H = NaN -> E_PAY_HOURS", "E_PAY_HOURS", [&]() {
            hr::SalaryInput bad(nanVal, dec2026);
            (void)bad;
        });
        expectErrorCode("Biên H = +Inf -> E_PAY_HOURS", "E_PAY_HOURS", [&]() {
            hr::SalaryInput bad(infVal, dec2026, sampleSales);
            (void)bad;
        });
        expectErrorCode("Biên H = -Inf -> E_PAY_HOURS", "E_PAY_HOURS", [&]() {
            hr::SalaryInput bad(-infVal, dec2026, sampleSales);
            (void)bad;
        });
    }

    // Biên LCB = 0, thiếu cờ, thừa cờ.
    {
        expectErrorCode("Biên LCB = 0 -> LC3", "LC3", [&]() {
            hr::SalesEmployee bad(
                "NV016", "Tran G", "079095000016", "0901234516", makeSalesCfg(0, 5.0));
            (void)bad;
        });

        expectErrorCode("Thiếu cờ lương cơ bản -> LC1", "LC1", [&]() {
            hr::SalaryUpdateInput cfg;
            cfg.hasCommissionRate = true;
            cfg.commissionRate = 5.0;
            hr::SalesEmployee bad("NV017", "Tran H", "079095000017", "0901234517", cfg);
            (void)bad;
        });

        expectErrorCode("Thiếu cờ hoa hồng -> HH1", "HH1", [&]() {
            hr::SalaryUpdateInput cfg;
            cfg.hasBaseSalary = true;
            cfg.baseSalary = 7000000;
            hr::SalesEmployee bad("NV018", "Tran I", "079095000018", "0901234518", cfg);
            (void)bad;
        });

        expectErrorCode("Thừa cờ allowance -> E_SALARY_FIELDS", "E_SALARY_FIELDS", [&]() {
            hr::SalaryUpdateInput cfg = makeSalesCfg(7000000, 5.0);
            cfg.hasAllowance = true;
            cfg.allowance = 500000;
            hr::SalesEmployee bad("NV019", "Tran J", "079095000019", "0901234519", cfg);
            (void)bad;
        });

        expectErrorCode("Thừa cờ hourlyRate -> E_SALARY_FIELDS", "E_SALARY_FIELDS", [&]() {
            hr::SalaryUpdateInput cfg = makeSalesCfg(7000000, 5.0);
            cfg.hasHourlyRate = true;
            cfg.hourlyRate = 50000;
            hr::SalesEmployee bad("NV020", "Tran K", "079095000020", "0901234520", cfg);
            (void)bad;
        });
    }

    // Hồ sơ đã nghỉ: khôi phục được qua constructor, tính được lương, nhưng sửa báo MA5.
    {
        hr::SalesEmployee resigned = makeSampleEmployee(hr::EmploymentStatus::Resigned);
        hr::Employee& baseRef = resigned;
        hr::SalaryInput in(200.0, dec2026, sampleSales);
        report(
            "Hồ sơ đã nghỉ khôi phục qua constructor và tính được lương",
            !baseRef.isActive() && baseRef.calculateSalary(in) == 10500000.0);

        expectErrorCode("Hồ sơ đã nghỉ sửa lương -> MA5", "MA5", [&]() {
            baseRef.updateSalaryInfo(makeSalesCfg(8000000, 6.0));
        });

        // Kiểm tra thứ tự ưu tiên: MA5 được báo trước cả lỗi thừa cờ.
        expectErrorCode("Hồ sơ đã nghỉ ưu tiên MA5 trước E_SALARY_FIELDS", "MA5", [&]() {
            hr::SalaryUpdateInput cfg = makeSalesCfg(8000000, 6.0);
            cfg.hasAllowance = true;
            baseRef.validateSalaryInfo(cfg);
        });
    }

    // Cập nhật lương hợp lệ thành công.
    {
        hr::SalesEmployee emp = makeSampleEmployee();
        hr::Employee& baseRef = emp;
        baseRef.updateSalaryInfo(makeSalesCfg(8000000, 10.0));
        const hr::SalaryUpdateInput updated = baseRef.getSalaryInfo();
        report(
            "Cập nhật lương hợp lệ thành công",
            updated.baseSalary == 8000000 && std::fabs(updated.commissionRate - 10.0) < 1e-12);
    }

    {
        const auto emp = makeSampleEmployee();
        const hr::PayPeriod feb2026(2, 2026);
        report("BR-03: 0,5 giờ, DS=0 -> đủ 7.000.000",
               emp.calculateSalary(hr::SalaryInput(0.5, feb2026, 0)) == 7000000.0);
        report("BR-03: 1 giờ, DS=5 -> giữ phần lẻ hoa hồng",
               emp.calculateSalary(hr::SalaryInput(1.0, feb2026, 5)) == 7000000.25);
    }

    std::cout << "\nTổng kết SalesEmployeeTest: " << gPassed << " PASS, " << gFailed << " FAIL.\n";
    return gFailed == 0 ? 0 : 1;
}
