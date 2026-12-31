# Cùng phát triển HRPay

Trao đổi bằng tiếng Việt. Giữ tên lớp, hàm và định danh bằng tiếng Anh theo mã hiện có.

## Trước khi bắt đầu

- Đọc [README.md](README.md), chạy `git status --short --branch` và giữ nguyên thay đổi đang làm của thành viên khác, kể cả tệp đã xóa hoặc chưa được Git theo dõi.
- Xem yêu cầu liên quan trong `docs/D1-requirements/`, thiết kế trong [docs/D2-design/](docs/D2-design/) và tài liệu của phần đang sửa trong [docs/D4-testing/](docs/D4-testing/). Nếu tài liệu thiếu ở thư mục làm việc, có thể đọc phiên bản đã commit bằng `git show` mà không khôi phục đè lên thay đổi hiện tại.
- Đối chiếu tài liệu với khai báo, phần cài đặt và kiểm thử. Phân biệt chức năng đã ghép trong `src/` với chức năng đang dùng lớp thay thế trong `tests/doubles/`.

## Tổ chức mã C++17

Khai báo trong `include/<mô-đun>/`, cài đặt trong `src/<mô-đun>/`. Ví dụ, lớp `Employee` dùng `include/employee/Employee.h` và `src/employee/Employee.cpp`. Thêm include guard cho mỗi tệp `.h` mới. Dùng đường dẫn từ gốc `include/`, ví dụ `#include "employee/Employee.h"`.

- `src/main.cpp` kết nối các đối tượng và khởi động `ConsoleMenu`. Đặt phần điều phối giữa các mô-đun trong `include/HRPaySystem.h` và `src/HRPaySystem.cpp`.
- `ui/` nhận dữ liệu, hiển thị kết quả, hỏi xác nhận và gọi `HRPaySystem`. Dùng `common/InputNormalizer` để chuẩn hóa chuỗi. Giữ mã lỗi trong `ValidationException` để giao diện nhận biết trường cần nhập lại.
- `common/` chứa kiểu dữ liệu chung, ngoại lệ và tiện ích chuẩn hóa. Mỗi đối tượng tự kiểm tra các quy tắc mà nó có đủ dữ liệu để quyết định.
- `employee/` chứa `Employee`, ba lớp nhân viên và `EmployeeManager`. Đặt công thức riêng trong `calculateSalary()` của lớp con. Để `EmployeeManager` kiểm tra trùng mã, CCCD, điện thoại và quản lý hồ sơ.
- `attendance/` chứa `WorkDate`, `PayPeriod`, `CalendarUtils`, `AttendanceRecord` và `AttendanceManager`. Kiểm tra giờ của một ngày tại bản ghi. Kiểm tra trùng ngày, trạng thái nhân viên, xóa mềm và tổng giờ tại bộ quản lý.
- `payroll/` chứa `SalaryInput`, `SalaryUpdateInput` và các khai báo phục vụ bảng lương. Khi hoàn thiện phần lập bảng tháng, dùng `PayrollManager` để điều phối và gọi hàm ảo qua `Employee`.
- `storage/` phụ trách truy cập và lưu dữ liệu với `SQLiteDataStore`. Giữ thao tác SQLite ngoài menu và các lớp nhân viên.

## Nghiệp vụ và dữ liệu

- Nếu thiếu quy tắc hoặc có mâu thuẫn ảnh hưởng đến số tiền, xác nhận với nhóm trước khi thay đổi công thức hoặc cách làm tròn. Xem [ghi chú về Full-time](README.md#quy-tắc-tính-lương-cần-đối-chiếu). Khi quy tắc được chốt, cập nhật cả kiểm thử đơn vị, tích hợp và tài liệu liên quan.
- Khi sửa hồ sơ, kiểm tra đủ dữ liệu trước khi ghi. Khi nạp lại, tránh làm mất dữ liệu hiện tại nếu gặp dòng sai. Phân biệt lịch sử đã xóa mềm với các dòng còn hiệu lực để tính công.
- Dùng dữ liệu giả trong `data/samples/` và `tests/data/`. Giữ dữ liệu riêng trong `data/local/`. Không đưa thông tin nhân viên thật vào mã, tài liệu hoặc nhật ký.

## Kiểm tra và bàn giao

Sau khi sửa mã nguồn, chạy từ thư mục gốc bằng PowerShell. Chỉ khởi động chương trình nếu biên dịch thành công.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

- `build.ps1` chỉ biên dịch `src/`. Chạy riêng các bộ thử liên quan theo [hướng dẫn D3-01](README.md#kiểm-thử-d3-01) và [D3-02 đến D3-07](README.md#kiểm-thử-d3-02-đến-d3-07). Nếu bản ghép lỗi, vẫn chạy các bộ độc lập có thể biên dịch và báo riêng lỗi bản ghép.
- Đặt kiểm thử trong `tests/<mô-đun>/`, kiểm thử liên mô-đun trong `tests/integration/` và lớp thay thế trong `tests/doubles/`. Với thay đổi nghiệp vụ, kiểm tra trường hợp hợp lệ, dữ liệu biên, lỗi và trạng thái sau khi thao tác thất bại.
- Ghi lệnh đã chạy, kết quả thực tế và giới hạn kiểm thử. Nêu rõ khi dùng dữ liệu trong bộ nhớ hoặc lớp thay thế. Không tính trùng các phép thử dùng chung giữa nhiều phần.
- Lưu tài liệu từng phần trong `docs/D4-testing/D3-XX/` theo mẫu `D3-XX-Test.md`, `D3-XX-Bao-cao-kiem-thu.docx` và `D3-XX-Review.docx`. Khi cập nhật bảng kiểm thử, giữ sáu cột ID, chức năng kiểm thử, đầu vào, kết quả mong đợi, kết quả thực tế và trạng thái.
- Chạy `git diff --check` và `git status --short`. Ghi tóm tắt công việc, kết quả và phần chưa kiểm tra vào `docs/D4-testing/AI-log.md`. Nếu nhật ký chung đang được xóa, giữ nguyên thay đổi đó và dùng mục Nhật ký AI trong bảng kiểm thử liên quan hoặc ghi riêng cho công việc chung.
- Theo [quy trình nhánh và Pull Request](README.md#làm-việc-nhóm). Chỉ commit hoặc đẩy lên GitHub khi người dùng yêu cầu.
