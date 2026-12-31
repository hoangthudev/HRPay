# D3-09 — Quản lý tính lương và xuất báo cáo

Chạy từ thư mục gốc bằng `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d309.ps1`. Mỗi lần chạy dùng SQLite riêng trong build/d309 và các lớp thật của src. Dữ liệu giả chủ yếu ở tháng 12/2026, giờ chuẩn 216, tiền tính bằng đồng. Khớp nghĩa là mọi điều kiện mô tả ở dòng đó đều đúng. I/O là lỗi ghi tệp.

## 3.1 — Lương cá nhân và doanh số

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| A01 | Lọc Sales có công | NV003 có 1 giờ, NV004 không có công | NV003 | NV003 | PASS |
| A02 | Giờ lẻ Part-time | NV001, 7,5 × 35001 | 262508 | 262508 | PASS |
| A03 | Thiếu giờ | NV004 | E_PAY_HOURS | E_PAY_HOURS | PASS |
| A04 | Thiếu doanh số | NV003, bỏ trống | DS1 | DS1 | PASS |
| A05 | Doanh số âm | NV003, −1 | DS3 | DS3 | PASS |
| A06 | Doanh số sai đối tượng | Gửi doanh số NV003 cho NV001 | DS2 | DS2 | PASS |
| A07 | Doanh số bằng 0 | NV003, 1 giờ, cơ bản 7000000 | 7000000 | 7000000 | PASS |
| A08 | Xem khi chỉ có 3.1 | Chưa lập tháng | SHEET | SHEET | PASS |
| A09 | Xuất khi chỉ có 3.1 | Chưa lập tháng | SHEET | SHEET | PASS |

## 3.2 — Lập bảng tháng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| B01 | Kỳ trống | 11/2026 | E_PAY_EMPTY | E_PAY_EMPTY | PASS |
| B02 | Lọc theo công và sắp mã | Có NV002 đã nghỉ, bỏ NV004 | Khớp | Khớp | PASS |
| B03 | Full-time đã nghỉ, chuẩn theo tháng | 2160000 × 8 giờ, tháng 2 và 12 lần lượt có 192 và 216 giờ chuẩn | 90000 và 80000 | 90000 và 80000 | PASS |
| B04 | Sales làm tròn | 7000000 + 10 × 5% | 7000001 | 7000001 | PASS |
| B05 | Cộng sau làm tròn | 262508 + 80000 + 7000001 | 7342509 | 7342509 | PASS |
| B06 | Tách doanh số theo kỳ | Tháng 11 trống, tháng 12 có 10 | Khớp | Khớp | PASS |

## 3.3 — Bản chụp, cảnh báo và lưu SQLite

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| C01 | Giữ doanh số | 3.1 nhập lại 10, bảng vẫn mới | Khớp | Khớp | PASS |
| C02 | Đổi doanh số | 3.1 đổi về 0, bảng cũ giữ 10 và bật cảnh báo | Khớp | Khớp | PASS |
| C03 | Lập lại thất bại | Thiếu doanh số, giữ tổng và cảnh báo | DS1, 7342509, 1 | DS1, 7342509, 1 | PASS |
| C04 | Mở lại SQLite | Giữ số 0, cảnh báo, tổng cũ và trạng thái nghỉ | Khớp | Khớp | PASS |
| C05 | Tách bản ghi I và M | 2 cá nhân, 3 dòng tháng, không trùng khi tính nhiều lần | Khớp | Khớp | PASS |
| C06 | Từ chối tổng sai | SQLite ghi tổng 1, bộ nhớ giữ tổng cũ | E_PAY_DATA, 7342509 | E_PAY_DATA, 7342509 | PASS |

## 3.4 — Báo cáo CSV

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| D01 | So từng byte CSV | Tên tệp, tiêu đề, 3 dòng cũ, tổng 7342509, cờ 1 và CRLF | Khớp | Khớp | PASS |
| D02 | UTF-8 và dấu nháy | Tên có dấu, dấu phẩy và nháy kép | Khớp | Khớp | PASS |
| D03 | Lỗi ghi giữ CSV cũ | Tệp tạm tồn tại, CSV không đổi | I/O, Khớp | I/O, Khớp | PASS |

## Menu 3 và cập nhật nguồn

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| E01 | Hủy và xem bảng cũ | H khi nhập, 3.3 cảnh báo, N khi ghi đè | Khớp | Khớp | PASS |
| E02 | Lập lại và ghi đè | Enter giữ 0, Y xuất tổng 7342508, cờ 0 | Khớp | Khớp | PASS |
| E03 | Sửa công đúng kỳ | Tháng 12 cảnh báo, tháng 11 giữ nguyên | Khớp | Khớp | PASS |
| E04 | Xóa mềm dòng cuối | Tháng 11 giữ 35001 và cảnh báo | E_PAY_EMPTY, Khớp | E_PAY_EMPTY, Khớp | PASS |
| E05 | Chỉ đổi tên | Bản chụp giữ An An, không bật cảnh báo | Khớp | Khớp | PASS |
| E06 | Đổi đơn giá | Cảnh báo tháng 12, bản chụp giữ 35001 | Khớp | Khớp | PASS |
| E07 | Lấy cấu hình mới | 8 × 40000 + 80000 + 7000000 | 7400000 | 7400000 | PASS |
| E08 | Tràn lương cá nhân | 8 × 2^60, giữ bảng và doanh số | E_PAY_RANGE, Khớp | E_PAY_RANGE, Khớp | PASS |
| E09 | Tràn tổng quỹ | Hai khoản 2^62, giữ tổng cũ | E_PAY_RANGE, 7400000 | E_PAY_RANGE, 7400000 | PASS |

**Kết quả 33/33 đạt.**
