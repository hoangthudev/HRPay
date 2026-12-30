// Kiểm thử AttendanceRecord và AttendanceManager (D3-07, Huy). Chạy bằng: bash tests/run-huy.sh

#include "../check.h"
#include "payroll/SalaryInput.h"
#include "attendance/AttendanceManager.h"

using namespace hr;

static void addEmployee(EmployeeManager& people, const Text& id, const Text& last) {
    SalaryUpdateInput cfg;
    cfg.hourlyRate = 35000;
    cfg.hasHourlyRate = true;
    people.add(id, "An An", "00000000000" + last, "090000000" + last, "Part-time", cfg);
}

int main() {
    PayPeriod dec(12, 2026), nov(11, 2026);
    WorkDate day1(1, 12, 2026), day2(2, 12, 2026), nov30(30, 11, 2026);
    EmployeeManager people;
    addEmployee(people, "NV001", "1");
    addEmployee(people, "NV002", "2");

    std::cout << "-- Một dòng công --\n";
    check(codeOf([&] { AttendanceRecord("NV001", day1, 0); }) == "SG3", "A04 0 giờ báo SG3");
    check(codeOf([&] { AttendanceRecord("NV001", day1, 24); }) == "OK", "A04 nhận 24 giờ");
    check(codeOf([&] { AttendanceRecord("NV001", day1, 24.1); }) == "SG4", "A04 24,1 giờ báo SG4");
    AttendanceRecord record("NV001", day1, 8);
    check(codeOf([&] { record.revise(25); }) == "SG4" && record.value() == 8, "Sửa sai thì giữ 8 giờ");
    record.markDeleted();
    check(codeOf([&] { record.revise(5); }) == "ROW", "Dòng đã xóa không sửa được");

    std::cout << "-- Sổ công --\n";
    // Kịch bản A03/A05 trong tài liệu D3, độc lập với sổ nhiều ngày.
    {
        EmployeeManager staff;
        addEmployee(staff, "NV003", "3");
        AttendanceManager ledger;
        ledger.add(staff, "NV003", day1, 8);
        check(codeOf([&] { ledger.add(staff, "NV003", day1, 4); }) == "NG5", "A03 đã có 8 giờ, ghi thêm 4 giờ báo NG5");
        staff.removeOrResign("NV003", true);
        check(codeOf([&] { ledger.add(staff, "NV003", day2, 8); }) == "MA5", "A05 khóa thêm sau 8 giờ");
        check(codeOf([&] { ledger.revise(staff, "NV003", day1, 4); }) == "MA5", "A05 khóa sửa 8 giờ");
        check(codeOf([&] { ledger.erase(staff, "NV003", day1); }) == "MA5", "A05 khóa xóa 8 giờ");
        const auto rows = ledger.history("NV003", dec);
        check(rows.size() == 1 && rows.front().value() == 8 && ledger.total("NV003", dec) == 8,
              "A05 lịch sử còn một dòng và tổng đúng 8 giờ");
    }
    {
        AttendanceManager overtime;
        for (int day = 31; day >= 4; --day) {
            overtime.add(people, "NV001", WorkDate(day, 12, 2025), 8);
        }
        overtime.add(people, "NV001", day1, 7.5);
        const PayPeriod previous(12, 2025);
        const auto rows = overtime.history("NV001", previous);
        check(rows.size() == 28 && rows.front().when().iso() == "2025-12-04" &&
              rows.back().when().iso() == "2025-12-31", "Lịch sử tăng dần tới ngày 31");
        check(overtime.total("NV001", previous) == 224 && previous.standardHours() < 224 &&
              overtime.total("NV001", dec) == 7.5, "Không cắt giờ vượt chuẩn, tách năm cùng tháng");
        check(overtime.total("NV002", previous) == 0, "Không có công trong kỳ trả về 0");
    }
    AttendanceManager book;
    check(codeOf([&] { book.add(people, "NV999", day1, 8); }) == "MA4", "Mã lạ báo MA4");
    book.add(people, "NV001", day2, 7.5);
    book.add(people, "NV001", day1, 8);
    check(book.total("NV001", dec) == 15.5, "Hai ngày 8 + 7,5 = 15,5");
    check(book.history("NV001", dec)[0].when().iso() == "2026-12-01", "Lịch sử xếp theo ngày");
    check(codeOf([&] { book.add(people, "NV001", day1, 4); }) == "NG5", "A03 trùng ngày báo NG5");
    check(book.total("NV001", dec) == 15.5, "A03 tổng không đổi");
    check(codeOf([&] { book.add(people, "NV002", day1, 6); }) == "OK", "Người khác cùng ngày vẫn ghi được");
    book.add(people, "NV001", nov30, 8);
    check(book.total("NV001", dec) == 15.5 && book.total("NV001", nov) == 8, "A07 tách tháng 11 và 12");
    check(codeOf([&] { book.revise(people, "NV001", day1, 25); }) == "SG4" &&
          book.total("NV001", dec) == 15.5, "Sửa thành 25 giờ bị từ chối");

    book.erase(people, "NV001", day1);
    check(book.total("NV001", dec) == 7.5, "A06 xóa xong không cộng nữa");
    check(codeOf([&] { book.erase(people, "NV001", day1); }) == "ROW", "Xóa lần hai báo ROW");
    book.add(people, "NV001", day1, 6);
    check(book.total("NV001", dec) == 13.5, "A06 thêm lại cùng ngày được");

    book.erase(people, "NV002", day1);
    check(book.hasHistory("NV002") && book.history("NV002", dec).empty(), "Dòng đã xóa vẫn tính là có lịch sử");

    people.removeOrResign("NV001", true);
    check(codeOf([&] { book.add(people, "NV001", WorkDate(3, 12, 2026), 8); }) == "MA5", "A05 nghỉ rồi khóa thêm");
    check(codeOf([&] { book.revise(people, "NV001", day1, 5); }) == "MA5", "A05 nghỉ rồi khóa sửa");
    check(codeOf([&] { book.erase(people, "NV001", day1); }) == "MA5", "A05 nghỉ rồi khóa xóa");
    check(book.total("NV001", dec) == 13.5, "A05 nghỉ rồi vẫn xem được");

    std::cout << "-- Lưu và nạp --\n";
    Image image, again;
    book.dump(image);
    AttendanceManager copy;
    copy.restore(image, people);
    copy.dump(again);
    check(image == again && image["work"].size() == 5, "Nạp lại đủ 5 dòng, kể cả dòng đã xóa");
    check(copy.total("NV001", dec) == 13.5, "Tổng giờ sau khi nạp không đổi");

    Image broken = image;
    broken["work"].push_back({"6", "NV001", "2026-12-02", "3", "0"});
    check(codeOf([&] { copy.restore(broken, people); }) == "E_WORK_DATA", "Chặn hai dòng hiệu lực cùng ngày");
    broken = image;
    broken["work"][0][3] = "7x";
    check(codeOf([&] { copy.restore(broken, people); }) == "E_WORK_DATA", "Chặn số giờ hỏng");
    broken = image;
    broken["work"].back()[4] = "2";
    check(codeOf([&] { copy.restore(broken, people); }) == "E_WORK_DATA", "Chặn cờ xóa sai ở dòng cuối");
    broken = image;
    broken["work"].back()[3] = " 8";
    check(codeOf([&] { copy.restore(broken, people); }) == "E_WORK_DATA", "Chặn khoảng trắng trong giờ lưu");
    broken = image;
    broken["work"][0][1] = "NV999";
    check(codeOf([&] { copy.restore(broken, people); }) == "MA4", "Chặn công của mã không tồn tại");
    check(copy.total("NV001", dec) == 13.5, "Nạp lỗi thì dữ liệu cũ còn nguyên");
    Image afterFailure;
    copy.dump(afterFailure);
    check(afterFailure == image, "Nạp lỗi giữ nguyên cả sổ, gồm dòng đã xóa");

    // Ghép dữ liệu công với hàm ảo của Employee, không truyền số giờ cố định.
    AttendanceManager shifts;
    const Employee& employee = people.get("NV002");
    auto pay = [&] {
        return employee.calculateSalary(SalaryInput(shifts.total("NV002", dec), dec));
    };
    shifts.add(people, "NV002", day1, 7.5);
    check(pay() == 262500, "7,5 giờ công ra 262.500 đồng");
    shifts.revise(people, "NV002", day1, 8);
    check(pay() == 280000, "Sửa thành 8 giờ ra 280.000 đồng");
    shifts.add(people, "NV002", day2, 2);
    shifts.erase(people, "NV002", day1);
    check(pay() == 70000, "Xóa mềm ngày đầu chỉ còn 2 giờ tính lương");
    shifts.add(people, "NV002", day1, 6);
    Image snapshot;
    shifts.dump(snapshot);
    shifts.restore(snapshot, people);
    check(shifts.history("NV002", dec).size() == 2 && pay() == 280000,
          "Ghi lại ngày đã xóa rồi nạp lại chỉ tính 6 + 2 giờ");
    return finish();
}
