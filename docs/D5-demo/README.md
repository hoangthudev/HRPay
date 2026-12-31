# Chạy HRPay và demo trong 5 phút

Giải nén ZIP vào thư mục ngắn, ví dụ `C:\oop`. Mở PowerShell trong thư mục có `build.ps1`. Dùng Windows có winsqlite3.dll và g++ hỗ trợ C++17 (đã thử g++ 16.2.0). Nếu PowerShell chưa tìm thấy g++, thêm thư mục bin của MinGW-w64 vào PATH rồi mở lại terminal. Nên dùng Windows Terminal 110 × 30 trở lên.

```powershell
g++ --version
powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1
```

Script biên dịch, tạo phiên riêng trong `build/demo/<mã phiên>`, nhập [5 hồ sơ](../../data/samples/employees.csv) và [60 dòng công](../../data/samples/work.csv) qua menu dòng rồi mở TUI. Ghi lại đường dẫn phiên in trên màn hình. Bên trong có cơ sở dữ liệu `data/local/hrpay.db`, nhật ký seed.log và thư mục exports sau khi xuất. Mỗi lần chạy tạo phiên mới. Dữ liệu chính ở thư mục gốc được giữ nguyên.

## Kịch bản trình bày

| Thời gian | Người trình bày thao tác | Điều cần chỉ ra |
|---|---|---|
| 0–1 phút | F5, Ctrl+U, nhập 12/2026, Enter đến nút Lưu rồi Enter. Mở 0 và 1, F3 tìm NV003, Esc bỏ lọc. | 5 người, 480 giờ. NV004 và NV005 chưa có công nên không nhận lương kỳ này. |
| 1–2 phút | Mở 2, chọn NV001, F2, nhập 31/12/2026 và 25 giờ. Thử lưu rồi Esc. | SG4 chặn giờ vượt 24. Tổng vẫn 480. Có thể thử thêm ngày 15/12/2026 cho NV003 để minh họa NG5. |
| 2–3 phút | Mở 3, F7, nhập doanh số NV003 là 70000000 và lưu. Mở 4. | Ba dòng theo [CSV chuẩn](../../data/samples/expected.csv). Chỉ ra lời gọi qua Employee trong PayrollManager::compute. |
| 3–4 phút | F8 xuất. Mở 2, chọn NV003, Enter vào lịch sử, chọn 15/12, F4 đổi 8 thành 6 và lưu. | Bảng cũ có cảnh báo. Tổng công còn 478 giờ. |
| 4–5 phút | Mở 4, F7 giữ doanh số cũ và lưu. F8 xác nhận ghi đè. F9 nạp lại. | CSV trong exports/BangLuong_12_2026.csv có 198 giờ Sales, tổng vẫn 21.633.333 và cờ CanTinhLai bằng 0. |

Tab chuyển vùng, ↑ ↓ chọn dòng, Ctrl+U xóa ô hiện tại. Esc quay lại thanh bên rồi Esc và xác nhận thoát. Khi ghi đè, chuyển từ Hủy sang đồng ý trước khi Enter. Nếu CSV đang mở trong Excel và bị khóa, đóng tệp rồi xuất lại.

## Giải thích số tiền

Tháng 12/2026 có 27 ngày ngoài Chủ nhật, tương ứng 216 giờ chuẩn. Full-time nhận (8.000.000 + 1.000.000) × min(1, 200/216), làm tròn thành 8.333.333 đồng. Part-time nhận 35.000 × 80 = 2.800.000 đồng. Sales có công nhận 7.000.000 + 70.000.000 × 5% = 10.500.000 đồng. Đổi doanh số về 0 bằng F6 trên NV003 rồi lập lại bằng F7 để thấy tổng 18.133.333 đồng.

## Chạy lại và kiểm tra

- Dùng `powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1 -Line` nếu thiếu console tương tác. Chọn 3 → 3.2 → 12/2026 → 70000000 → 3.4 → 12/2026. Nhập 0 về menu chính và 0 để thoát.
- Dùng `-Check` thay cho `-Line` để chạy tự động M01–M05. Xem original.csv, stale.csv, recalculated.csv và bản cuối trong exports của phiên. Thêm `-SkipBuild` nếu đã biên dịch đúng bản nguồn.
- Chạy với dữ liệu làm việc theo [README](../../README.md#chạy-trên-windows). Muốn mở lại phiên mẫu, từ thư mục gốc lưu `$exe = (Resolve-Path .\build\hrpay.exe).Path`, dùng Push-Location đến đường dẫn phiên, chạy `& $exe` rồi Pop-Location.
- Khi gặp E_CONFLICT, F9 nạp lại trước khi thao tác lại. Xem [kết quả kiểm thử](../D4-testing/D3-12/D3-12-Test.md) để đối chiếu.

## Tập bảo vệ cá nhân

Mỗi người tự trình bày trong 3–4 phút, mở lớp mình phụ trách, chỉ ra dữ liệu private, quy tắc chặn lỗi, quan hệ sở hữu và đường gọi hàm ảo. Tập sửa một kiểm tra đầu vào trên bản sao, chạy lại ca biên rồi giải thích kết quả. Khi vấn đáp, tự thực hiện, không dùng AI hay nhờ đồng đội nhắc.

## Minh chứng D3-01

Xem [EmployeeTest.cpp](../../tests/employee/EmployeeTest.cpp) và [cách chạy](../../README.md#kiểm-thử-d3-01). Đối chiếu MA04, H01S, CN02 và NV04 trong build/employee-results.md.
