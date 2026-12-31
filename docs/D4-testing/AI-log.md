# Nhật ký AI của HRPay

## 31/12/2026 • D3-08 • Lưu trữ và khôi phục dữ liệu

- Nhánh `feature/D3-08-luu-tru-va-khoi-phuc-du-lieu` từ 82dad2b. Đã triển khai PayrollRecord, SQLiteDataStore, kết nối WinSQLite3, giao dịch thay toàn bộ Image và hoàn tác khi có lỗi. Đã cập nhật README, thêm kiểm thử tự động và tài liệu trong [D3-08](D3-08/).
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d308.ps1` đạt 42/42 trên Windows, g++ 16.2.0, C++17. Thử trên tệp riêng dưới build/d308, gồm hai kết nối đọc ghi, khóa ghi, phiên bản không hỗ trợ, trùng khóa, thiếu cột và khôi phục sau lỗi.
- Chạy hai lệnh g++ và hai tệp thực thi theo mục [D3-03 trong README](../../README.md#kiểm-thử-d3-03), đạt 35/35 và 16/16. Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1` và `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1`, cả hai thành công.
- Thử ghép riêng mã PayrollManager và PayrollImage từ 9c479a0 trong build/d308/compat với mã D3-08. Lập bảng Sales, tính lại cá nhân với doanh số 0, ghi SQLite rồi nạp lại ba Manager. Image trùng khớp, tổng tháng 10.500.000 đồng, cờ stale bật. Không gộp mã D3-09 vào nhánh này.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` lỗi liên kết do chưa có ConsoleMenu::payroll và các phương thức HRPaySystem thuộc D3-09, D3-10. Không chạy hrpay.exe cũ. Chưa kiểm tra menu chính lưu tự động, mất điện đột ngột, Linux hoặc macOS.
- Kiểm tra `git diff --check`, `git status --short` và bố cục hai tệp Word. Không sử dụng dữ liệu nhân viên thật.
