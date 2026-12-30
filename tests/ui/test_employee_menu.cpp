#include "../check.h"
#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"

#include <sstream>

using namespace hr;

namespace {

Text play(HRPaySystem& app, const Text& actions) {
    std::istringstream input("1\n" + actions + "0\n0\n");
    std::ostringstream output;
    auto* previousIn = std::cin.rdbuf(input.rdbuf());
    auto* previousOut = std::cout.rdbuf(output.rdbuf());
    ConsoleMenu(app).run();
    std::cin.rdbuf(previousIn);
    std::cout.rdbuf(previousOut);
    return output.str();
}

bool contains(const Text& output, const Text& expected) {
    return output.find(expected) != Text::npos;
}

} // namespace

int main() {
    HRPaySystem app("test.db");
    Text out = play(app, "1.1\n nv004 \n1\n le  minh \n000000000004\n+84900000004\n8.000.000\n1000000\n");
    check(contains(out, "Đã thêm NV004") && app.get("NV004").getFullName() == "Le Minh" &&
          app.get("NV004").getPhoneNumber() == "0900000004", "1.1 Full-time và chuẩn hóa");
    out = play(app, "1\nNV005\n2\nMy An\n000000000005\n0900000005\n0\n35000\n");
    check(contains(out, "[DG3]") && app.get("NV005").getSalaryInfo().hourlyRate == 35000,
          "1.1 Part-time nhập lại đúng trường đơn giá");
    out = play(app, "1\nNV006\n3\nLan Anh\n000000000006\n0900000006\n7000000\n5h\n5,5%\n");
    check(contains(out, "[HH2]") && app.get("NV006").getSalaryInfo().commissionRate == 5.5,
          "1.1 Sales chặn sai đơn vị");
    out = play(app, "1\nNV007\n2\nTam An\n000000000007\n0900000003\n40000\nh\n");
    check(contains(out, "[DT6]") && app.list().size() == 6, "E04 từ chối SĐT cũ, hủy không thêm");
    out = play(app, "1.2\n");
    check(contains(out, "Tổng số nhân viên: 6") && out.find("NV001") < out.find("NV006") &&
          contains(out, "Phụ cấp 1000000") && contains(out, "Đã nghỉ"), "1.2 danh sách theo mã");
    out = play(app, "1.3\n1\nnv00\n");
    check(contains(out, "[TK2]"), "1.3 không tìm mã theo tiền tố");
    out = play(app, "3\n3\nSales\nNV004\n");
    check(contains(out, "[MA4]"), "1.3 không chọn mã ngoài kết quả");
    out = play(app, "3\n2\nLê Minh\nnv004\ns\nTen Moi\n\n\n\n\n");
    check(contains(out, "Đã cập nhật") && app.get("NV004").getFullName() == "Ten Moi" &&
          app.get("NV004").getSalaryInfo().allowance == 1000000, "M02 tìm có dấu, Enter giữ phụ cấp");
    out = play(app, "3\n1\nNV004\nNV004\nS\nTen Khac\n\n\n\n-1\nH\n");
    check(contains(out, "[PC3]") && app.get("NV004").getFullName() == "Ten Moi",
          "E05 phụ cấp âm rồi hủy, tên cũ còn nguyên");
    play(app, "3\n1\nNV005\nNV005\nx\nn\n");
    check(app.list().size() == 6, "Từ chối xác nhận không xóa");
    play(app, "3\n1\nNV005\nNV005\nx\ny\n");
    check(codeOf([&] { app.get("NV005"); }) == "MA4", "E07 chưa có lịch sử thì xóa");
    const WorkDate day(1, 12, 2026);
    app.log("NV004", day, 8);
    app.erase("NV004", day);
    play(app, "3\n1\nNV004\nNV004\nx\ny\n");
    check(!app.get("NV004").isActive(), "E07 có công đã xóa mềm thì giữ hồ sơ nghỉ");
    out = play(app, "3\n1\nNV004\nNV004\n");
    check(contains(out, "[MA5]"), "Hồ sơ nghỉ chỉ được xem");
    play(app, "1\nNV007\n2\nTen Moi\n000000000004\n0900000004\n40000\n");
    check(app.get("NV007").isActive() && !app.get("NV004").isActive(), "E03 tái tuyển với mã mới");
    return finish();
}
