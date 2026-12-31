# D3-02 · Kiểm thử ngày công và kỳ lương

**33/33 ca đạt** · 31/12/2026 · bd94cef · Windows, C++17, g++ 16.2.0

WD và PP là ID đặt theo thứ tự lệnh check() trong test_workdate.cpp và test_payperiod.cpp. B01–B07 giữ mã của test_calendar.cpp. Cả ba tệp nằm trong tests/attendance/.

Bộ thử in PASS khi phép so sánh đúng. Cột thực tế ghi giá trị được xác nhận qua phép so sánh đó. OK nghĩa là tạo đối tượng thành công. Các ca tương đối dùng ngày máy 31/12/2026.

## 01   WorkDate   /   Ngày hợp lệ và năm nhuận

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| WD01 | A01 · Ngày nhuận | 29/02/2024 | OK | OK | PASS |
| WD02 | A01 · Năm thường | 29/02/2026 | NG3 | NG3 | PASS |
| WD03 | Thế kỷ nhuận | 29/02/2000 | OK | OK | PASS |
| WD04 | Thế kỷ không nhuận | 29/02/1900 | NG3 | NG3 | PASS |
| WD05 | Ngày vượt cuối tháng | 31/04/2026 | NG3 | NG3 | PASS |
| WD06 | Ngày bằng 0 | 00/05/2026 | NG3 | NG3 | PASS |
| WD07 | Tháng vượt 12 | 01/13/2025 | NG3 | NG3 | PASS |

## 02   WorkDate   /   Hôm nay và ngày mai

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| WD08 | Ngày hiện tại | 31/12/2026 | OK | OK | PASS |
| WD09 | A08 · Ngày mai | 01/01/2027 | NG4 | NG4 | PASS |

## 03   WorkDate   /   Định dạng ngày và chuyển sang kỳ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| WD10 | Định dạng iso() | 05/03/2026 | 2026-03-05 | 2026-03-05 | PASS |
| WD11 | Lấy period().key() | 05/03/2026 | 2026-03 | 2026-03 | PASS |

## 04   PayPeriod   /   Số giờ chuẩn theo lịch

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| PP01 | Tháng có 4 Chủ nhật | 12/2026 | 216 giờ | 216 giờ | PASS |
| PP02 | Tháng có 5 Chủ nhật | 03/2026 | 208 giờ | 208 giờ | PASS |
| PP03 | Tháng 2 năm thường | 02/2026 | 192 giờ | 192 giờ | PASS |
| PP04 | Tháng 2 năm nhuận | 02/2024 | 200 giờ | 200 giờ | PASS |
| PP05 | Tháng 2 năm 2000 | 02/2000 | 200 giờ | 200 giờ | PASS |
| PP06 | Tháng 2 năm 1900 | 02/1900 | 192 giờ | 192 giờ | PASS |

## 05   PayPeriod   /   Đọc tháng, năm và khóa kỳ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| PP07 | getMonth() và getYear() | 03/2026 | 3 và 2026 | 3 và 2026 | PASS |
| PP08 | key() thêm số 0 | 03/2026 | 2026-03 | 2026-03 | PASS |
| PP09 | key() giữ hai chữ số | 12/2026 | 2026-12 | 2026-12 | PASS |

## 06   PayPeriod   /   Biên tháng, năm và kỳ tương lai

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| PP10 | Tháng đầu năm | 01/2026 | OK | OK | PASS |
| PP11 | Tháng bằng 0 | 00/2026 | TH3 | TH3 | PASS |
| PP12 | Tháng vượt 12 | 13/2026 | TH3 | TH3 | PASS |
| PP13 | Năm chỉ có hai chữ số | Tháng 5, năm 26 | NM2 | NM2 | PASS |
| PP14 | Kỳ hiện tại | 12/2026 | OK | OK | PASS |
| PP15 | Kỳ kế tiếp | 01/2027 | NM3 | NM3 | PASS |

## 07   Calendar   /   Giới hạn ngày và kỳ lương

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| B01 | Ngày nhỏ nhất | 01/01/1000 | 1000-01-01 | 1000-01-01 | PASS |
| B02 | Năm dưới giới hạn | 01/01/0999 | NG3 | NG3 | PASS |
| B03 | Tháng bằng 0 | 01/00/2024 | NG3 | NG3 | PASS |
| B04 | Kỳ nhỏ nhất | 01/1000 | 1000-01 | 1000-01 | PASS |
| B05 | Năm có năm chữ số | 01/10000 | NM2 | NM2 | PASS |
| B06 | Kỳ tương lai | 12/9999 | NM3 | NM3 | PASS |

## 08   Calendar   /   Đối chiếu độc lập giờ chuẩn

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| B07 | Đối chiếu 400 năm | 01/1600 – 12/1999 | Khớp 4.800 tháng | Khớp 4.800 tháng | PASS |

## Nhật ký AI · 31/12/2026

Đã đọc mã nguồn, chạy ba bộ kiểm thử với ValidationException thật và lập báo cáo cùng bản review. B07 là một ca đối chiếu 4.800 tháng. Chưa kiểm tra menu, SQLite hoặc số tiền lương.

Lệnh chạy tại thư mục gốc

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1
~~~
