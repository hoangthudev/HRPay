# Cùng phát triển HRPay

Trao đổi bằng tiếng Việt, dùng tên lớp và hàm tiếng Anh theo mã hiện có.
Khi bắt đầu, đọc README.md, kiểm tra `git status --short --branch` và xem
yêu cầu liên quan trong `docs/D1-requirements/` cùng thiết kế trong
`docs/D2-design/`. Đối chiếu với mã nguồn vì README có cả các lớp dự kiến.
Giữ nguyên thay đổi đang làm của thành viên khác.

## Khi sửa mã

- Dùng C++17. Khai báo trong `include/<tầng>/`, cài đặt trong `src/<tầng>/`.
  Thêm include guard cho mỗi tệp .h và dùng đường dẫn như `#include "model/Employee.h"`.
- Để `main.cpp` kết nối các đối tượng và khởi động giao diện. Tầng `ui`
  nhận và hiển thị dữ liệu, gọi `service` để xử lý nghiệp vụ.
- Đặt kiểm tra dữ liệu của từng đối tượng và cách tính lương theo loại
  nhân viên trong `model`. Dùng `repository` để lưu và tra cứu. Để `service`
  kiểm tra trùng mã, xử lý chấm công và lập bảng lương tháng.
- Nếu yêu cầu còn thiếu quy tắc ảnh hưởng đến số tiền, xác nhận với nhóm
  trước khi áp dụng công thức hoặc cách làm tròn.
- Dùng dữ liệu giả trong `data/samples/`. Giữ dữ liệu riêng ở `data/local/`
  và tránh đưa thông tin nhân viên thật vào mã, tài liệu hoặc nhật ký.

## Kiểm tra và bàn giao

Từ thư mục gốc, chạy trong PowerShell sau khi sửa mã nguồn. Chỉ chạy
chương trình khi biên dịch thành công để tránh dùng bản cũ.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

Đặt kiểm thử trong `tests/`. Script hiện chỉ biên dịch `src/`, nên chạy
riêng các kiểm thử liên quan và ghi rõ lệnh đã dùng. Với thay đổi nghiệp vụ,
kiểm tra cả trường hợp hợp lệ và trường hợp biên.

Kiểm tra `git diff --check` và `git status --short`. Ghi tóm tắt công việc,
kết quả và phần chưa kiểm tra vào [nhật ký AI](docs/D4-testing/AI-log.md).
Theo quy trình nhánh và Pull Request trong README. Chỉ commit hoặc đẩy
lên GitHub khi người dùng yêu cầu.
