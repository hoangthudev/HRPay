# D3-11 — Giao diện TUI

Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d311.ps1` từ gốc HRPay. Dùng dữ liệu giả và SQLite thật, mô phỏng sự kiện tại Screen và đọc các ô ký tự của Frame. Khớp nghĩa là tất cả điều kiện trong cột mong đợi đều đúng. Các ca chạy tuần tự, kỳ chính 12/2026. Kích thước mặc định 100 × 28. Bộ này không đo màu và phím vật lý của từng terminal.

## A — Khung chính, điều hướng và kỳ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| A01 | Tổng quan trống | Mở lần đầu | 0 hồ sơ, chưa lập bảng | Khớp | PASS |
| A02 | Cửa sổ nhỏ | 70 × 18 | Hướng dẫn 80 × 24 | Khớp | PASS |
| A03 | Chọn bằng phím | ↓ rồi Enter | Có nút thêm và tìm | Khớp | PASS |
| A04 | Chọn bằng chuột | Bấm Chấm công | Có nút ghi công | Khớp | PASS |
| A05 | Kỳ sai | F5, tháng 13 | TH3, giữ hộp nhập | Khớp | PASS |
| A06 | Sửa kỳ tại ô lỗi | Ctrl+U, 12/2026 | Hiện kỳ mới và đóng hộp | Khớp | PASS |

## B — Hồ sơ và chỉnh sửa ô

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| B01 | Mở form | Bấm F2 Thêm | Có lương cơ bản và phụ cấp | Khớp | PASS |
| B02 | Chọn Part-time | → ở ô loại | Chỉ còn đơn giá | Khớp | PASS |
| B03 | Sửa giữa chuỗi | Home, End, Backspace, Delete, Tab và Shift+Tab | Tên An An | Khớp | PASS |
| B04 | Kiểm tra đơn giá | Nhập 0 và lưu | DG3, giữ họ tên, chưa ghi hồ sơ | Khớp | PASS |
| B05 | Lưu hồ sơ | Sửa đơn giá 35000 | NV001, Part-time, tên An An | Khớp | PASS |
| B06 | Hủy sửa | F4, đổi tên, Esc | Giữ tên cũ | Khớp | PASS |
| B07 | Lưu bằng chuột | Đổi tên Binh An | Bảng hiển thị tên mới | Khớp | PASS |
| B08 | Hủy xóa mặc định | Del rồi Enter | Hồ sơ còn nguyên | Khớp | PASS |
| B09 | Chọn Sales | ← từ Full-time | Có hoa hồng, không có phụ cấp | Khớp | PASS |
| B10 | Tìm có dấu | F3, Bình | Chỉ thấy NV001 | Khớp | PASS |
| B11 | Chọn dòng | Bấm dòng thứ hai rồi Enter | Chi tiết NV002 và điện thoại | Khớp | PASS |

## C — Chấm công và lịch sử

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| C01 | Giờ vượt giới hạn | 25 giờ | SG4, giữ ngày và 0 giờ | Khớp | PASS |
| C02 | Ghi giờ lẻ | Đổi thành 7,5 | Lịch sử có 7,5 giờ | Khớp | PASS |
| C03 | Chống trùng ngày | Ghi thêm cùng ngày | NG5, chỉ một dòng | Khớp | PASS |
| C04 | Sửa công | F4, 8 giờ | Tổng 8 giờ | Khớp | PASS |
| C05 | Hủy xóa công | Del, Enter | Vẫn 8 giờ | Khớp | PASS |
| C06 | Xóa mềm | Chọn Xóa công | Tổng 0 giờ, còn lịch sử | Khớp | PASS |
| C07 | Tổng hợp kỳ | NV001 có 8, NV002 có 1 giờ | 2 nhân viên, 9 giờ | Khớp | PASS |

## D — Lương, cảnh báo và CSV

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| D01 | Chưa lập bảng | F8 trước F7 | SHEET, chưa có tệp | Khớp | PASS |
| D02 | Tính riêng | NV001, F6, Enter | 280000 đồng | Khớp | PASS |
| D03 | Thiếu doanh số | F7, để trống NV002 | DS1, chưa lưu | Khớp | PASS |
| D04 | Lập bảng | Doanh số 1000000, hoa hồng 5% | Tổng 7330000, chuyển Báo cáo | Khớp | PASS |
| D05 | Xuất lần đầu | F8 và xác nhận | Có CSV và thông báo đường dẫn | Khớp | PASS |
| D06 | Giữ doanh số cũ | Chọn NV002, F6 | Sẵn 1000000 trong ô | Khớp | PASS |
| D07 | Cảnh báo bảng cũ | Tính riêng lại với 0 | Cờ bật, tổng giữ 7330000 | Khớp | PASS |
| D08 | Từ chối ghi đè | Enter mặc định | CSV giữ nguyên | Khớp | PASS |
| D09 | Xác nhận ghi đè | Chọn Ghi đè | CSV có cờ 1 | Khớp | PASS |
| D10 | Lập lại | Giữ doanh số 0 | Tổng 7280000, hết cảnh báo | Khớp | PASS |

## E — Tải lại, phân trang và thoát

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| E01 | Dashboard | Chọn 0 | 2 người có công, 9 giờ, tổng 7280000 | Khớp | PASS |
| E02 | Nạp lại | F9 sau khi phiên khác thêm 20 hồ sơ | 22 hồ sơ | Khớp | PASS |
| E03 | Phân trang | PgDn trên 22 dòng | Trang 2, có NV119 | Khớp | PASS |
| E04 | Xóa hẳn | End, Del, xác nhận NV119 chưa có công | 21 hồ sơ, mất NV119 | Khớp | PASS |
| E05 | Chuyển nghỉ | NV001 đã có công | Giữ hồ sơ đã nghỉ | Khớp | PASS |
| E06 | Chặn sửa | F4 trên người đã nghỉ | MA5 | Khớp | PASS |
| E07 | Hủy thoát | Enter ở nút Hủy | TUI còn hoạt động | Khớp | PASS |
| E08 | Thoát và mở lại | Xác nhận thoát, nạp SQLite | Đã thoát, NV001 nghỉ, quỹ 7280000 | Khớp | PASS |

## F — Full-time và danh sách doanh số dài

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| F01 | Thêm Full-time | 80 × 24, cơ bản 2000000, phụ cấp 160000 | Lưu đủ hai trường | Khớp | PASS |
| F02 | Full-time theo kỳ | 8 giờ trên 216 giờ chuẩn | Tổng 80000 | Khớp | PASS |
| F03 | Cuộn biểu mẫu | 15 Sales, nhập 14 ô đầu | Ô cuối NV115 hiển thị, chưa ghi doanh số | Khớp | PASS |
| F04 | Ghi một lần sau cuộn | 14 doanh số 0 và 1 doanh số 1000000 | Có 15 doanh số, tổng 105130000 | Khớp | PASS |

**Kết quả 46/46 đạt.**
