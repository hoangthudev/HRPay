# HRPay

HRPay là đồ án C++17 về quản lý nhân viên, chấm công và tính lương theo tháng.

Trên nhánh D3-01, chương trình chính in tên ứng dụng rồi thoát. Để kiểm tra hồ sơ nhân viên, chạy bộ kiểm thử tự động bên dưới. Menu nhập tay và kết nối SQLite chưa hoạt động trên nhánh này.

## Chạy trên Windows

Cài g++ hỗ trợ C++17 và thêm thư mục chứa g++ vào PATH. Mở PowerShell tại thư mục chứa README này và chạy lần lượt hai lệnh sau.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

Script tạo thư mục `build/` và biên dịch các tệp `.cpp` trong `src/`. Khi chạy thành công, cửa sổ PowerShell hiện `HRPay - Human Resource & Payroll Management`. Sau khi sửa mã, hãy biên dịch lại trước khi chạy.

## Kiểm thử D3-01

Từ thư mục gốc, chạy riêng [EmployeeTest.cpp](tests/employee/EmployeeTest.cpp) bằng PowerShell.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1
```

Script biên dịch lại bộ kiểm thử, in từng ca và lưu bảng UTF-8 vào `build/employee-results.md`. Nếu bảng bị xuống dòng trong Terminal, mở file này trong VS Code rồi nhấn `Ctrl+Shift+V`. Kết quả hiện tại là `D3-01: PASS | 76/76 đạt | 0 lỗi`. Khi có lỗi, tìm dòng `FAIL` và so sánh hai cột kết quả. Script trả mã lỗi sau khi chạy hết các ca.

Xem [báo cáo Word D3-01](docs/D4-testing/D3-01-Bao-cao-kiem-thu.docx) để tra nhiệm vụ, mã lỗi, dữ liệu mẫu và kết quả của lần chạy đã ghi nhận.

**Quy tắc họ tên hiện hành** khác với yêu cầu giữ dấu trong bản thiết kế D2 gốc. Tên phải có ít nhất hai từ, chỉ gồm chữ A–Z, a–z và dấu cách. Ví dụ, `Do My An` và `John Smith` hợp lệ. `Đỗ Mỹ An` báo `HT3` cả khi tạo mới và khi nạp lại hồ sơ.

## Kiểm thử D3-04

Chạy từ thư mục gốc với g++ hỗ trợ C++17 trên Windows.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d304.ps1
```

Script biên dịch và chạy hai bộ kiểm thử với mã thật trong `src/`. Không cần SQLite hoặc bản ghép toàn ứng dụng.

- [test_parttime.cpp](tests/employee/test_parttime.cpp) kiểm tra đơn giá, giờ lẻ, giờ vượt chuẩn, cập nhật thất bại và hồ sơ đã nghỉ. Lương Part-time bằng đơn giá nhân tổng giờ thực tế. Kết quả giữ phần lẻ để `PayrollManager` làm tròn một lần.
- [test_employee_pay.cpp](tests/integration/test_employee_pay.cpp) lấy giờ và kỳ từ `AttendanceRecord`, tạo `SalaryInput` và gọi `calculateSalary()` qua `Employee` cho Part-time và Sales. Mỗi lớp con chọn công thức bằng cách ghi đè hàm ảo.

## Tổ chức mã nguồn

`src/main.cpp` tạo `hr::HRPaySystem`, truyền vào `hr::ConsoleMenu` và gọi `menu.run()`. Hiện chương trình chỉ in tên ứng dụng, chưa mở kết nối SQLite.

Mỗi mô-đun có thư mục khai báo trong `include/` và thư mục cài đặt trong `src/`. Ví dụ, khai báo lớp nhân viên trong `include/employee/Employee.h`, cài đặt trong `src/employee/Employee.cpp` và dùng `#include "employee/Employee.h"`. Thêm include guard cho mỗi tệp .h.

| Mô-đun | Trách nhiệm dự kiến |
| --- | --- |
| employee | Mô hình nhân viên, tính lương theo loại nhân viên và dịch vụ kiểm tra trùng mã |
| attendance | Bản ghi chấm công và dịch vụ xử lý chấm công |
| payroll | Lập bảng lương tháng |
| storage | Các repository lưu, tìm và cập nhật dữ liệu |
| ui | Hiển thị menu, nhận dữ liệu và gọi các dịch vụ |
| common | Kiểu dữ liệu và tiện ích dùng chung |

Trong `tests/`, đặt kiểm thử từng mô-đun vào thư mục cùng tên, kiểm thử tích hợp vào `integration/`, đối tượng giả vào `doubles/` và dữ liệu kiểm thử vào `data/`.

| Thư mục | Cách sử dụng |
| --- | --- |
| `database/`, `libs/` | Lưu cấu trúc cơ sở dữ liệu và thư viện ngoài |
| `data/samples/` | Chỉ dùng dữ liệu giả để chia sẻ qua Git |
| `data/local/` | Dữ liệu riêng trên máy, Git bỏ qua |
| `exports/`, `build/` | Báo cáo xuất ra và kết quả biên dịch, Git bỏ qua |

## Tài liệu

- [D1 – Yêu cầu](docs/D1-requirements/) gồm D1-05 và D1-07.
- [D2 – Thiết kế](docs/D2-design/) gồm D2-01 và bản v2 của D2-02, D2-03.
- D3 gồm mã nguồn, kiểm thử và dữ liệu mẫu trong kho.
- [D4 – Kiểm thử](docs/D4-testing/) lưu hướng dẫn chạy, review và nhật ký AI.
- [D5 – Demo](docs/D5-demo/README.md) hướng dẫn trình diễn chức năng hiện có.

## Làm việc nhóm

Khi dùng Codex, xem [quy ước phát triển](AGENTS.md) và [nhật ký AI](docs/D4-testing/AI-log.md) để tiếp tục công việc từ phiên trước.

1. Cập nhật nhánh main bằng `git pull --ff-only` sau khi đã kết nối GitHub.
2. Tạo nhánh cho từng việc, ví dụ `git switch -c feature/attendance`.
3. Biên dịch, chạy thử và kiểm tra `git status` trước khi commit.
4. Đẩy nhánh bằng `git push -u origin HEAD`, mở Pull Request vào main và nhờ một thành viên xem lại.
