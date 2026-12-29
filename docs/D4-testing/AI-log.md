# Nhật ký AI

## 2026-12-28 — Sửa lỗi khởi động

- Đối chiếu với các header vì chưa có thư mục D1 và D2. Dùng `hr::HRPaySystem` với đường dẫn dự kiến `data/local/hrpay.db`, chuyển phần in tên sang `hr::ConsoleMenu::run()` và cập nhật README.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy `.\build\hrpay.exe` và thấy đúng dòng `HRPay - Human Resource & Payroll Management`.
- Đã kiểm tra `git diff --check` và `git status --short`. Chưa có kiểm thử riêng trong tests. Chưa kiểm tra lưu dữ liệu hay menu tương tác vì hiện chỉ có khung khởi động.

## 2026-12-29 — D3-01 Employee và ValidationException

- Đối chiếu D1-07, D2-01, D2-03 v2 và phân công D3 trong thư mục Tài liệu cạnh HRPay. Giữ giao diện và kiểu chung, thêm include guard, cài đặt kiểm tra hồ sơ, cập nhật đồng thời, khóa sửa khi nghỉ và ngoại lệ có mã. Dùng E_STATUS theo đề xuất D2-03.
- Build C++17 và chạy HRPay thành công. Kiểm thử riêng với lớp con mẫu báo `D3-01: PASS`, gồm B02–03, các mã lỗi trường cá nhân, UTF-8, giữ số 0 đầu, cập nhật hợp lệ, bảo toàn dữ liệu khi lỗi và nạp hồ sơ đã nghỉ.
- Chạy từ thư mục gốc trong PowerShell bằng các lệnh sau.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/employee/EmployeeTest.cpp src/employee/Employee.cpp src/common/ValidationException.cpp -o build/employee_test.exe
if ($LASTEXITCODE -eq 0) { .\build\employee_test.exe }
git diff --check
git status --short
```

- Git chỉ cảnh báo chuyển LF sang CRLF. Tên dùng chữ Latin cơ bản và chữ tiếng Việt dựng sẵn. Chưa kiểm thử tích hợp với InputNormalizer, EmployeeManager, SQLite và tính lương kỳ cũ bằng lớp con thật.
