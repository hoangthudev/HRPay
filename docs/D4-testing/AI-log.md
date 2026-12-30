# Nhật ký AI

## 2026-12-28 — Sửa lỗi khởi động

- Đối chiếu với các header vì chưa có thư mục D1 và D2. Dùng `hr::HRPaySystem` với đường dẫn dự kiến `data/local/hrpay.db`, chuyển phần in tên sang `hr::ConsoleMenu::run()` và cập nhật README.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy `.\build\hrpay.exe` và thấy đúng dòng `HRPay - Human Resource & Payroll Management`.
- Đã kiểm tra `git diff --check` và `git status --short`. Chưa có kiểm thử riêng trong tests. Chưa kiểm tra lưu dữ liệu hay menu tương tác vì hiện chỉ có khung khởi động.

## 2026-12-29 — D3-02 PayPeriod (Huy)

- Công cụ: Claude. AI viết `src/attendance/PayPeriod.cpp`, `tests/attendance/test_payperiod.cpp` và bản tạm `tests/doubles/ValidationException.cpp` theo header có sẵn cùng tài liệu D2, D3.
- AI chạy 15 ca kiểm thử bằng g++ 13.3 trên Linux, tất cả PASS. Đối chiếu giờ chuẩn với lịch của Python từ 01/1000 đến 12/2025, khớp cả 12.312 tháng. Lệnh chạy ghi ở đầu tệp test.
- Chưa kiểm tra: chạy trên máy của Huy và trên Windows. `build.ps1` báo lỗi liên kết cho đến khi có `src/common/ValidationException.cpp` (D3-01).
- Huy xác nhận dùng giờ chuẩn theo lịch (12/2026 là 216), không dùng 176 giờ cố định.
- Phần Huy tự kiểm tra, sửa lại: chưa ghi.

## 2026-12-29 — D3-02, D3-04, D3-07, D3-11 (Huy)

- Công cụ: Claude. AI viết `WorkDate`, `AttendanceRecord`, `AttendanceManager`, `PartTimeEmployee`, `AttendanceMenu.cpp` và phần điều hướng trong `ConsoleMenu.cpp`. Không sửa header hay tệp của thành viên khác.
- AI viết các tệp test, `tests/check.h`, `tests/run-huy.sh` và bản tạm trong `tests/doubles/` cho phần đồng đội chưa có trên main.
- Lệnh: `bash tests/run-huy.sh`. Kết quả trên Linux: 81 ca PASS bằng g++ và bằng clang++, không có cảnh báo.
- Đã chạy lại 81 ca với `ValidationException`, `Employee` (nhánh D3-01, D3-09) và `SalaryInput` (nhánh feat/tinh-luong-sale) thật, có AddressSanitizer, đều PASS.
- Chưa kiểm tra: máy Mac của Huy, Windows, `EmployeeManager`, `InputNormalizer`, `HRPaySystem` và SQLite thật. `build.ps1` chưa liên kết được cho đến khi đủ màn hình và lớp của các thành viên.
- Phần Huy tự kiểm tra, sửa lại: chưa ghi.

## 2026-12-30 — Huy, D3-07 và D3-04

- Codex sửa AttendanceManager::restore để phát hiện trùng bằng tập cặp mã và ngày. Thêm 5 phép kiểm tra trong test_attendance.cpp về giữ nguyên sổ khi nạp lỗi và tính lương theo công thực tế sau sửa, xóa, ghi lại và nạp lại.
- macOS, C++17, `bash tests/run-huy.sh` đạt 86/86. Kết quả trong results/huy.csv. Dùng 6 bản tạm ở tests/doubles và Image trong bộ nhớ. Chưa kiểm tra SQLite thật, Windows và bản ghép nhóm.
- Huy tự duyệt và review của nhóm còn chờ.

## 2026-12-30 — Kiểm thử lại theo D1, D2 và phân công D3 của Huy

- Codex bổ sung kịch bản A03/A05 đúng 8 giờ, kiểm tra NG5, ba thao tác bị khóa MA5 và lịch sử sau nghỉ việc.
- macOS arm64, bash tests/run-huy.sh đạt 91/91 với các lớp giả trong tests/doubles. Xem results/huy.csv và results/huy-test.log.
- Máy thiếu PowerShell. Chạy g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude $(find src -name '*.cpp') -o build/hrpay-retest bị lỗi liên kết do thiếu các hàm của ConsoleMenu, HRPaySystem và các lớp phụ thuộc. Chưa chạy bản ghép, hồ sơ thật, SQLite thật hay Windows.
