// Kiểm thử ConsoleMenu và màn hình chấm công (D3-07, D3-11, Huy).
// Giả lập người dùng gõ phím rồi đọc lại màn hình. Chạy bằng: bash tests/run-huy.sh

#include "../check.h"
#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"

#include <sstream>

using namespace hr;

static Text screen; // Những gì chương trình đã in ra ở lần chạy gần nhất.

static void play(HRPaySystem& app, const Text& keys) {
    std::istringstream input(keys);
    std::ostringstream output;
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(output.rdbuf());
    std::cin.clear();
    ConsoleMenu(app).run();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    screen = output.str();
}

static bool shows(const Text& text) {
    return screen.find(text) != Text::npos;
}

int main() {
    HRPaySystem app("test.db");
    PayPeriod dec(12, 2026);

    play(app, "abc\n1\n0\n0\n"); // Thoát menu nhân viên rồi thoát chương trình.
    check(shows("Lựa chọn không hợp lệ") && shows("Màn hình Nhân viên") && shows("1.1 Tạo nhân viên"), "M01 gõ chữ rồi vẫn vào được mục 1");
    check(shows("Tạm biệt"), "Chọn 0 thì thoát");
    play(app, "2\n");
    check(true, "Hết dữ liệu nhập thì tự thoát, không lặp mãi");

    play(app, "2\n1\n nv001 \n01/12/2026\n25\nabc\n7,5\n0\n0\n");
    check(shows("[SG4]") && shows("[SG2]") && app.hours("NV001", dec) == 7.5, "M04 nhập 25, abc rồi 7,5");
    play(app, "2\n1\nNV001\n01/12/2026\n4\n0\n0\n");
    check(shows("[NG5]") && app.hours("NV001", dec) == 7.5, "2.1 trùng ngày báo NG5");
    play(app, "2\n1\nNV999\nNV001\n29/02/2026\nh\n0\n0\n");
    check(shows("[MA4]") && shows("[NG3]") && shows("[E_CANCEL]"), "2.1 hỏi lại khi sai, H để hủy");
    play(app, "2\n1\nNV003\nh\n0\n0\n");
    check(shows("[MA5]"), "2.1 chặn người đã nghỉ");

    play(app, "2\n2\nNV001\n12/2026\ns\n9\n1\n8\ny\n\n0\n0\n");
    check(shows("Không có STT này") && app.hours("NV001", dec) == 8, "2.2 sửa thành 8 giờ");
    play(app, "2\n2\nNV001\n12/2026\nx\n1\nn\n\n0\n0\n");
    check(shows("Giữ nguyên") && app.hours("NV001", dec) == 8, "M06 từ chối xóa thì không đổi");
    play(app, "2\n2\nNV001\n12/2026\nx\n1\ny\n0\n0\n");
    check(shows("Không có công") && app.hours("NV001", dec) == 0, "2.2 xóa xong lịch sử trống");
    play(app, "2\n2\nNV003\n12/2026\n0\n0\n");
    check(shows("01/12/2026 | 8") && shows("chỉ được xem"), "2.2 người đã nghỉ chỉ xem");

    play(app, "2\n3\n13/2026\n12/2026\n0\n0\n");
    check(shows("[TH3]") && shows("giờ chuẩn 216"), "2.3 kỳ sai thì hỏi lại");
    check(shows("NV001 | 0 |") && shows("NV003 | 8 | Chi An (đã nghỉ)"), "2.3 có cả người 0 giờ và người đã nghỉ");
    check(shows("Tổng cộng 3 nhân viên, 8 giờ"), "2.3 tổng giờ sau xóa vẫn tính người đã nghỉ");

    play(app, "2\n2.1\nNV001\n01/12/2026\n6\n2.2\nNV001\n12/2026\ns\n02/12/2026\n01/12/2026\n0\n25\n7,5\nn\n\n0\n0\n");
    check(shows("[SG3]") && shows("[SG4]") && shows("từ 6 thành 7.5 giờ") &&
          screen.find("Lưu số giờ mới?") > screen.find("[SG4]") && shows("Giữ nguyên") &&
          app.hours("NV001", dec) == 6, "2.2 chỉ xác nhận giờ hợp lệ, từ chối giữ nguyên 6 giờ");
    play(app, "2\n2.2\nNV001\n12/2026\ns\n01/12/2026\n7,5\ny\n\n2.3\n12/2026\n0\n0\n");
    check(app.hours("NV001", dec) == 7.5 && shows("Tổng cộng 3 nhân viên, 15.5 giờ"),
          "2.2 sửa theo ngày, 2.3 cộng đúng giờ lẻ và giờ người đã nghỉ");
    return finish();
}
