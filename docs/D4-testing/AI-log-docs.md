# Nhật ký AI về tài liệu chung

## 31/12/2026 • README.md và AGENTS.md

Đã cập nhật cách chạy, phạm vi bản thử, cấu trúc mô-đun, hướng dẫn kiểm thử và liên kết D3-01 đến D3-07. Giữ nguyên trạng thái xóa của nhật ký chung.

- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1 -Menu`. Menu hiển thị ba nhân viên, tổng kỳ 12/2026 là 8 giờ. Mục lương có thông báo tạm.
- Chạy lại `.\build\d307\main.exe` vừa biên dịch. Thêm 7,5 giờ ngày 01/12/2026 cho NV001, tổng kỳ tăng lên 15,5 giờ.
- Kiểm tra 41 liên kết cục bộ và cú pháp 6 khối PowerShell. Chạy `git diff --check` và `git status --short`.
- Chưa chạy lại toàn bộ các bộ kiểm thử hoặc bản ghép trong lần sửa tài liệu này. Chưa kiểm tra liên kết trên GitHub khi các thư mục D3 còn chưa được Git theo dõi.
