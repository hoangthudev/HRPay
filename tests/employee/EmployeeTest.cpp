#include <functional>
#include "employee/Employee.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <vector>
#include <iostream>
#include <type_traits>

namespace {
using namespace hr;

// [x] D3-01 static_assert kiểm tra thiết kế Employee ngay lúc biên dịch.
static_assert(std::is_abstract_v<Employee>);
static_assert(std::has_virtual_destructor_v<Employee>);
static_assert(!std::is_copy_constructible_v<Employee>);

// Lớp con mẫu để kiểm tra D3-01 độc lập với các công thức lương.
// [x] D3-01 TestEmployee cài các hàm thuần ảo để có thể tạo đối tượng kiểm thử.
class TestEmployee final : public Employee {
public:
    // [x] D3-01 TestEmployee dùng hồ sơ hợp lệ mặc định để mỗi ca chỉ cần đổi dữ liệu muốn thử.
    TestEmployee(const Text& id = "NV001", const Text& name = "Do My An",
                 const Text& cid = "001234567890", const Text& phone = "0900000000",
                 EmploymentStatus state = EmploymentStatus::Active)
        : Employee(id, name, cid, phone, state) {}

    // [x] D3-01 calculateSalary trả 0 giả lập vì bộ này chỉ kiểm tra hồ sơ.
    double calculateSalary(const SalaryInput&) const override { return 0; }
    // [x] D3-01 getTypeName trả tên lớp mẫu để kiểm tra lời gọi đa hình.
    Text getTypeName() const override { return "Test"; }
    // [x] D3-01 getSalaryInfo trả cấu hình rỗng cho lớp mẫu.
    SalaryUpdateInput getSalaryInfo() const override { return {}; }
    // [x] D3-01 validateSalaryInfo chỉ kiểm tra nhân viên còn làm việc hay không.
    void validateSalaryInfo(const SalaryUpdateInput&) const override { ensureActive(); }
    // [x] D3-01 updateSalaryInfo mô phỏng bước kiểm tra trước khi sửa lương.
    void updateSalaryInfo(const SalaryUpdateInput& cfg) override { validateSalaryInfo(cfg); }
};

// [x] D3-01 yesNo đổi giá trị bool thành chữ Có hoặc Không trong báo cáo.
Text yesNo(bool value) { return value ? "Có" : "Không"; }

// [x] D3-01 profile ghép bốn trường để so sánh hồ sơ trước và sau khi sửa.
Text profile(const Employee& e) {
    return e.getEmployeeId() + ", " + e.getFullName() + ", " + e.getCitizenId() +
           ", " + e.getPhoneNumber();
}

// [x] D3-01 observe chạy một thao tác và chuyển ngoại lệ thành kết quả để các ca sau vẫn chạy.
Text observe(const std::function<Text()>& action) {
    try {
        return action();
    } catch (const ValidationException& error) {
        return error.getErrorCode() + (*error.what() ? "" : " (thiếu thông báo)");
    } catch (const std::exception& error) {
        return Text("Ngoại lệ: ") + error.what();
    } catch (...) {
        return "Ngoại lệ khác";
    }
}

class Report {
    int total = 0;
    int failed = 0;

    // [x] D3-01 cell căn lề một ô khi in tiếng Việt.
    // Các nhãn dùng chữ UTF-8 dựng sẵn. Bỏ qua byte tiếp nối khi căn cột.
    static void cell(const Text& value, int width) {
        for (unsigned char ch : value)
            if ((ch & 0xC0) != 0x80) --width;
        std::cout << "| " << value << Text(width > 0 ? width : 0, ' ') << ' ';
    }

    // [x] D3-01 row ghép sáu ô thành một dòng của bảng Markdown.
    static void row(const Text& id, const Text& feature, const Text& input,
                    const Text& expected, const Text& actual, const Text& status) {
        cell(id, 5);
        cell(feature, 23);
        cell(input, 22);
        cell(expected, 18);
        cell(actual, 18);
        cell(status, 10);
        std::cout << "|\n";
    }

public:
    // [x] D3-01 Report in tiêu đề và dòng phân cách khi tạo bảng.
    Report() {
        row("ID", "Chức năng kiểm thử", "Đầu vào (Input)", "Kết quả mong đợi",
            "Kết quả thực tế", "Trạng thái");
        row("-----", "-----------------------", "----------------------",
            "------------------", "------------------", "----------");
    }

    // [x] D3-01 check so sánh kết quả với kỳ vọng, đếm lỗi và in PASS hoặc FAIL cho từng ca.
    void check(const Text& id, const Text& feature, const Text& input,
               const Text& expected, const std::function<Text()>& action) {
        const Text actual = observe(action);
        ++total;
        if (actual != expected) ++failed;
        row(id, feature, input, expected, actual, actual == expected ? "PASS" : "FAIL");
    }

    // [x] D3-01 finish in tổng kết và trả mã 1 nếu có ít nhất một ca lỗi.
    int finish() const {
        std::cout << "\nD3-01: " << (failed ? "FAIL" : "PASS") << " | "
                  << total - failed << "/" << total << " đạt | " << failed << " lỗi\n";
        return failed ? 1 : 0;
    }
};

// [x] D3-01 testContract kiểm tra tính trừu tượng, đa hình và khả năng sao chép của Employee.
void testContract(Report& r) {
    r.check("OP01", "Lớp trừu tượng", "Employee", "Có",
            [] { return yesNo(std::is_abstract_v<Employee>); });
    r.check("OP02", "Hàm hủy ảo", "Employee", "Có",
            [] { return yesNo(std::has_virtual_destructor_v<Employee>); });
    r.check("OP03", "Cho phép sao chép", "TestEmployee", "Không",
            [] { return yesNo(std::is_copy_constructible_v<TestEmployee>); });
    r.check("OP04", "Cho phép gán bản sao", "TestEmployee", "Không",
            [] { return yesNo(std::is_copy_assignable_v<TestEmployee>); });
    r.check("OP05", "Kiểu tiền nguyên 64 bit", "Money", "Có",
            [] { return yesNo(std::is_same_v<Money, std::int64_t>); });
    r.check("OP06", "Kiểu chuỗi", "Text", "Có",
            [] { return yesNo(std::is_same_v<Text, std::string>); });
    r.check("OP07", "Gọi qua Employee&", "getTypeName()", "Test", [] {
        TestEmployee e;
        const Employee& base = e;
        return base.getTypeName();
    });
    r.check("OP08", "Cần doanh số mặc định", "needsSalesAmount()", "Không",
            [] { return yesNo(TestEmployee().needsSalesAmount()); });
    r.check("OP09", "Mã và thông báo lỗi", "TEST, Message", "TEST - Message", [] {
        ValidationException error("TEST", "Message");
        return error.getErrorCode() + " - " + error.what();
    });
}

// [x] D3-01 testConstruction thử tạo nhân viên với mã và trạng thái hợp lệ hoặc sai.
void testConstruction(Report& r) {
    for (const Text id : {"NV000", "NV999"})
        r.check(id == "NV000" ? "MA01" : "MA02", "Đọc mã ở biên", id, id,
                [&] { return TestEmployee(id).getEmployeeId(); });
    struct InvalidId { Text key, id, error; };
    for (const auto& sample : std::vector<InvalidId>{
            {"MA03", " ", "MA1"}, {"MA04", "N1", "MA2"}, {"MA05", "NV01", "MA2"},
            {"MA06", "NV0001", "MA2"}, {"MA07", "NV0A1", "MA2"}, {"MA08", "nv001", "MA2"}})
        r.check(sample.key, "Từ chối mã sai", "\"" + sample.id + "\"", sample.error,
                [&] { return TestEmployee(sample.id).getEmployeeId(); });
    r.check("MA09", "Trạng thái ban đầu", "NV000", "Active", [] {
        TestEmployee e("NV000");
        return e.isActive() && e.getStatus() == EmploymentStatus::Active ? "Active" : "Khác";
    });
    r.check("MA10", "Trạng thái ngoài enum", "2", "E_STATUS", [] {
        TestEmployee e("NV001", "An An", "001234567890", "0900000000",
                       static_cast<EmploymentStatus>(2));
        return "Đã tạo";
    });
}

// [x] D3-01 testPersonalInfo thử dữ liệu khi tạo và sửa, kể cả việc giữ hồ sơ cũ khi sửa sai.
void testPersonalInfo(Report& r) {
    r.check("HL01", "Tên nhiều dấu cách", "\"  Az   Za  \"", "Active",
            [] { return TestEmployee("NV001", "  Az   Za  ").isActive() ? "Active" : "Khác"; });
    r.check("HL02", "Tên không dấu", "Do My An", "Do My An",
            [] { return TestEmployee().getFullName(); });
    r.check("HL03", "Giữ số 0 đầu CCCD", "001234567890", "001234567890",
            [] { return TestEmployee().getCitizenId(); });
    int index = 4;
    for (const Text phone : {"0300000000", "0500000000", "0700000000", "0800000000", "0900000000"})
        r.check("HL0" + std::to_string(index++), "Đầu số hợp lệ", phone, phone, [&] {
            return TestEmployee("NV001", "Dang Thi Anh", "001234567890", phone).getPhoneNumber();
        });

    struct InvalidInput {
        Text id, code, label, name, cid = "002345678901", phone = "0300000000";
    };
    const InvalidInput cases[] = {
        {"H01","HT1","Tên rỗng",""}, {"H02","HT1","Tên: 2 dấu cách + tab","  \t"},
        {"H03","HT2","Tên: An 1","An 1"}, {"H04","HT3","Tên: An @","An @"},
        {"H05","HT3","Tên: Nguyễn Van An","Nguyễn Van An"},
        {"H06","HT3","Tên: An\\tB","An\tB"}, {"H07","HT3","Tên: Anne-Marie Lee","Anne-Marie Lee"},
        {"H08","HT3","An B + byte E1 BB","An B\xE1\xBB"},
        {"H09","HT3","An B + byte FF","An B\xFF"}, {"H10","HT4","Tên: \"  An  \"","  An  "},
        {"C01","CC1","CCCD rỗng","An An",""}, {"C02","CC2","CCCD: X","An An","X"},
        {"C03","CC3","CCCD: 01234567890","An An","01234567890"},
        {"C04","CC4","CCCD: 0123456789012","An An","0123456789012"},
        {"D01","DT1","SĐT rỗng","An An","002345678901",""},
        {"D02","DT2","SĐT: X","An An","002345678901","X"},
        {"D03","DT3","SĐT: 090000000","An An","002345678901","090000000"},
        {"D04","DT4","SĐT: 09000000000","An An","002345678901","09000000000"},
        {"D05","DT5","SĐT: 0100000000","An An","002345678901","0100000000"},
        {"D06","DT5","SĐT: 1900000000","An An","002345678901","1900000000"}
    };
    for (const auto& x : cases) {
        r.check(x.id + "T", "Tạo hồ sơ", x.label, x.code, [&] {
            TestEmployee e("NV001", x.name, x.cid, x.phone);
            return "Đã tạo";
        });
        r.check(x.id + "S", "Sửa và kiểm tra lại", x.label, x.code + ", giữ nguyên", [&] {
            TestEmployee e;
            const Text before = profile(e);
            const Text result = observe([&] {
                e.updatePersonalInfo(x.name, x.cid, x.phone);
                return "Đã sửa";
            });
            return result + (profile(e) == before && e.isActive() ? ", giữ nguyên" : ", đã đổi");
        });
    }

    r.check("CN01", "Chỉ kiểm tra dữ liệu", "John Smith, bộ B", "Giữ nguyên", [] {
        TestEmployee e;
        const Text before = profile(e);
        e.validatePersonalInfo("John Smith", "002345678901", "0300000000");
        return profile(e) == before ? "Giữ nguyên" : "Đã đổi";
    });
    r.check("CN02", "Cập nhật cả hồ sơ", "John Smith, bộ B", "Khớp bộ B, NV001", [] {
        TestEmployee e;
        e.updatePersonalInfo("John Smith", "002345678901", "0300000000");
        const Text actual = profile(e);
        if (!e.isActive()) return Text("Sai trạng thái");
        return actual == "NV001, John Smith, 002345678901, 0300000000"
            ? Text("Khớp bộ B, NV001") : actual;
    });
}

// [x] D3-01 testResignation kiểm tra chuyển trạng thái, chặn sửa và nạp lại hồ sơ đã nghỉ.
void testResignation(Report& r) {
    r.check("NV01", "Nghỉ việc", "Active", "Resigned", [] {
        TestEmployee e;
        e.markAsResigned();
        return !e.isActive() && e.getStatus() == EmploymentStatus::Resigned ? "Resigned" : "Khác";
    });
    r.check("NV02", "Nghỉ việc hai lần", "Active → nghỉ → nghỉ", "Resigned", [] {
        TestEmployee e;
        e.markAsResigned();
        e.markAsResigned();
        return !e.isActive() && e.getStatus() == EmploymentStatus::Resigned ? "Resigned" : "Khác";
    });
    r.check("NV03", "Ưu tiên khóa hồ sơ", "Nghỉ, 3 trường rỗng", "MA5", [] {
        TestEmployee e;
        e.markAsResigned();
        e.validatePersonalInfo("", "", "");
        return "Cho phép";
    });
    r.check("NV04", "Chặn sửa cá nhân", "Nghỉ, John Smith", "MA5, giữ nguyên", [] {
        TestEmployee e;
        e.markAsResigned();
        const Text before = profile(e);
        const Text result = observe([&] {
            e.updatePersonalInfo("John Smith", "002345678901", "0300000000");
            return "Đã sửa";
        });
        return result + (before == profile(e) && !e.isActive() ? ", giữ nguyên" : ", đã đổi");
    });
    r.check("NV05", "Chặn sửa lương mẫu", "Nghỉ, cấu hình rỗng", "MA5", [] {
        TestEmployee e;
        e.markAsResigned();
        e.updateSalaryInfo({});
        return "Cho phép";
    });
    r.check("NV06", "Nạp hồ sơ đã nghỉ", "NV002, An An", "An An, Resigned", [] {
        TestEmployee e("NV002", "An An", "002345678901", "0300000000", EmploymentStatus::Resigned);
        return e.getFullName() + (e.isActive() ? ", Active" : ", Resigned");
    });
    r.check("NV07", "Nạp hồ sơ sai tên", "Nghỉ, tên rỗng", "HT1", [] {
        TestEmployee e("NV002", "", "002345678901", "0300000000", EmploymentStatus::Resigned);
        return "Đã tạo";
    });
}
} // namespace

// [x] D3-01 main chạy bốn nhóm kiểm thử và trả kết quả tổng hợp cho PowerShell.
int main() {
#ifdef _WIN32
    const auto oldCodePage = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Bộ A: NV001, Do My An, 001234567890, 0900000000, Active\n"
                 "Bộ B: NV001, John Smith, 002345678901, 0300000000, Active\n\n";
    Report report;
    testContract(report);
    testConstruction(report);
    testPersonalInfo(report);
    testResignation(report);
    const int result = report.finish();
#ifdef _WIN32
    std::cout.flush();
    if (oldCodePage) SetConsoleOutputCP(oldCodePage);
#endif
    return result;
}
