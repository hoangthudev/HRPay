# HRPay

Đồ án OOP quản lý nhân viên, chấm công và tính lương theo tháng. Khung ban đầu chỉ in tên ứng dụng để kiểm tra môi trường C++17.

## Chạy trên Windows

Cài g++ hỗ trợ C++17 và thêm thư mục chứa g++ vào PATH. Mở PowerShell tại thư mục chứa README này và chạy lần lượt hai lệnh sau.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

Script biên dịch tất cả tệp .cpp trong src. Chạy lại sau khi sửa mã nguồn.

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

Đặt cấu trúc cơ sở dữ liệu trong `database/`, thư viện ngoài trong `libs/` và dữ liệu mẫu trong `data/samples/`. Git bỏ qua dữ liệu riêng trong `data/local/`, báo cáo trong `exports/` và kết quả biên dịch trong `build/`.

## Làm việc nhóm

Khi dùng Codex, xem [quy ước phát triển](AGENTS.md) và [nhật ký AI](docs/D4-testing/AI-log.md) để tiếp tục công việc từ phiên trước.

1. Cập nhật nhánh main bằng `git pull --ff-only` sau khi đã kết nối GitHub.
2. Tạo nhánh cho từng việc, ví dụ `git switch -c feature/attendance`.
3. Biên dịch, chạy thử và kiểm tra `git status` trước khi commit.
4. Đẩy nhánh bằng `git push -u origin HEAD`, mở Pull Request vào main và nhờ một thành viên xem lại.

Lưu yêu cầu và phân công ở docs/D1-requirements, sơ đồ lớp ở docs/D2-design, kết quả kiểm thử và nhật ký AI ở docs/D4-testing, kịch bản demo ở docs/D5-demo. Mã nguồn và dữ liệu mẫu trong repo là phần D3.
