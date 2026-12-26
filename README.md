# HRPay

Đồ án OOP quản lý nhân viên, chấm công và tính lương theo tháng. Khung ban đầu chỉ in tên ứng dụng để kiểm tra môi trường C++17.

## Chạy trên Windows

Cài g++ hỗ trợ C++17 và thêm thư mục chứa g++ vào PATH. Mở PowerShell tại thư mục chứa README này và chạy lần lượt hai lệnh sau.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
.\build\hrpay.exe
```

Script biên dịch tất cả tệp .cpp trong src. Chạy lại sau khi sửa mã nguồn.

## Tổ chức mã nguồn

`src/main.cpp` tạo các đối tượng, kết nối các tầng và khởi động menu. Khi người dùng nhập mã nhân viên, giao diện gọi service để xử lý yêu cầu. Service dùng repository để tìm nhân viên và gọi phương thức của model để tính lương.

| Thư mục | Trách nhiệm | Ví dụ lớp dự kiến |
| --- | --- | --- |
| model | Biểu diễn đối tượng, kiểm tra dữ liệu của từng đối tượng và định nghĩa cách tính lương theo loại nhân viên | Employee, AttendanceRecord |
| repository | Lưu, tìm và cập nhật nhân viên hoặc bản ghi chấm công | EmployeeRepository, AttendanceRepository |
| service | Kiểm tra trùng mã, xử lý chấm công và lập bảng lương tháng | EmployeeService, PayrollService |
| ui | Hiển thị menu, nhận dữ liệu và in kết quả | ConsoleMenu |

Mỗi tầng có thư mục tương ứng trong `include/` và `src/`. Ví dụ, khai báo lớp nhân viên trong `include/model/Employee.h`, cài đặt trong `src/model/Employee.cpp` và dùng `#include "model/Employee.h"`. Thêm include guard cho mỗi tệp .h.

Đặt mã kiểm thử trong `tests/` và dữ liệu mẫu trong `data/samples/`. Git bỏ qua dữ liệu riêng trong `data/local/` và kết quả biên dịch trong `build/`.

## Làm việc nhóm

1. Cập nhật nhánh main bằng `git pull --ff-only` sau khi đã kết nối GitHub.
2. Tạo nhánh cho từng việc, ví dụ `git switch -c feature/attendance`.
3. Biên dịch, chạy thử và kiểm tra `git status` trước khi commit.
4. Đẩy nhánh bằng `git push -u origin HEAD`, mở Pull Request vào main và nhờ một thành viên xem lại.

Lưu yêu cầu và phân công ở docs/D1-requirements, sơ đồ lớp ở docs/D2-design, kết quả kiểm thử và nhật ký AI ở docs/D4-testing, kịch bản demo ở docs/D5-demo. Mã nguồn và dữ liệu mẫu trong repo là phần D3.
