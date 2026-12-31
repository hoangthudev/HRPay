# D3-05 · Chuẩn hóa đầu vào và tính lương Full-time

**53/53 phép kiểm tra đạt theo mã hiện tại** · 31/12/2026 · Windows, g++ 16.2.0, C++17

IN01–IN33 và 13 dòng Full-time tương ứng với từng assert hoặc expectErrorCode trong test_d3_05_06.cpp. R01–R07 là 7 lệnh check trực tiếp cho InputNormalizer trong review_d3_05_06.cpp.

Bộ thử chính báo PASS theo nhóm. Cột thực tế diễn giải giá trị hoặc mã lỗi mà từng phép so sánh đã xác nhận. Kỳ vọng lấy từ bộ thử hiện tại. Các kiểm tra EmployeeManager và menu thuộc phần khác.

> F04 với 176 giờ cho 7.333.333 đồng theo mã hiện tại. D2-01 và D2-03 dùng 176 giờ cố định và trả đủ phụ cấp khi có công, nên cùng dữ liệu cho 9.000.000 đồng. Cần thống nhất công thức trước khi nghiệm thu.

## 01   Mã nhân viên và họ tên

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN01 | Chuẩn hóa mã | “  nv005  ” | NV005 | NV005 | PASS |
| IN02 | Mã trống | 3 dấu cách | MA1 | MA1 | PASS |
| IN03 | Tách từ và viết hoa | “  nguyễn   văn_an ” | Nguyễn Văn An | Nguyễn Văn An | PASS |
| IN04 | Chuẩn hóa chữ hoa | “ĐẶNG thị ÁNH” | Đặng Thị Ánh | Đặng Thị Ánh | PASS |
| IN05 | Tên trống | 3 dấu cách | HT1 | HT1 | PASS |

## 02   CCCD và điện thoại

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN06 | Bỏ dấu phân cách CCCD | “079 204-005.678” | 079204005678 | 079204005678 | PASS |
| IN07 | Đổi đầu số +84 | “+84 987 654 321” | 0987654321 | 0987654321 | PASS |
| IN08 | E08 · Giữ đủ 10 số | “+84900000001” | 0900000001 (10 số) | 0900000001 (10 số) | PASS |
| IN09 | E08 · Đọc lại từ NV008 | Tạo với số từ IN08 | 0900000001 | 0900000001 | PASS |
| IN10 | CCCD trống | 2 dấu cách, false | CC1 | CC1 | PASS |
| IN11 | Điện thoại trống | 2 dấu cách, true | DT1 | DT1 | PASS |

## 03   Khóa tìm kiếm và loại nhân viên

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN12 | Tạo khóa tìm kiếm | “  Đỗ   Minh  Đức ” | do minh duc | do minh duc | PASS |
| IN13 | Khóa trống | 3 dấu cách | TK1 | TK1 | PASS |
| IN14 | Nhận diện toàn thời gian | “full time” | Full-time | Full-time | PASS |
| IN15 | Nhận diện bán thời gian | “PartTime” | Part-time | Part-time | PASS |
| IN16 | Nhận diện kinh doanh | “sale” | Sales | Sales | PASS |
| IN17 | Thiếu loại nhân viên | Chuỗi rỗng | LN1 | LN1 | PASS |
| IN18 | Loại ngoài danh mục | “Intern” | LN2 | LN2 | PASS |

## 04   Đọc số tiền và báo lỗi theo trường

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN19 | Lương có dấu chấm | LC “8.800.000 đ” | 8.800.000 | 8.800.000 | PASS |
| IN20 | Phụ cấp có dấu phẩy | PC “200,000 VND” | 200.000 | 200.000 | PASS |
| IN21 | Doanh số có hậu tố | DS “70.000.000 đ” | 70.000.000 | 70.000.000 | PASS |
| IN22 | Đọc giá trị âm | LC “-500000” | −500.000 | −500.000 | PASS |
| IN23 | Sai định dạng lương | LC “8.8 triệu” | LC2 | LC2 | PASS |
| IN24 | Thiếu phụ cấp | PC rỗng | PC1 | PC1 | PASS |
| IN25 | Thiếu doanh số | DS rỗng | DS1 | DS1 | PASS |
| IN26 | Sai định dạng doanh số | DS “70 triệu” | DS2 | DS2 | PASS |

## 05   Số thập phân và đơn vị

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN27 | Giờ thập phân | SG “7,5 giờ” | 7,5 | 7,5 | PASS |
| IN28 | Tỷ lệ hoa hồng | HH “5,5 %” | 5,5 | 5,5 | PASS |
| IN29 | Giờ viết bằng chữ | SG “tám” | SG2 | SG2 | PASS |

## 06   Ngày công và kỳ lương

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IN30 | Ngày có dấu gạch nối | “2-12-2026” | 2026-12-02 | 2026-12-02 | PASS |
| IN31 | Năm đứng trước ngày | “2026/12/02” | NG2 | NG2 | PASS |
| IN32 | Khóa kỳ lương | “12/2026” | 2026-12 | 2026-12 | PASS |
| IN33 | Năm chỉ có hai số | “12/26” | NM2 | NM2 | PASS |

## 07   Định dạng số và đơn vị không khớp

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| R01 | Giờ kèm phần trăm | SG “8%” | SG2 | SG2 | PASS |
| R02 | Hoa hồng kèm giờ | HH “5h” | HH2 | HH2 | PASS |
| R03 | Số hệ thập lục phân | SG “0x10” | SG2 | SG2 | PASS |
| R04 | Ký hiệu số mũ | HH “1e2” | HH2 | HH2 | PASS |
| R05 | Giá trị không hữu hạn | SG “nan” | SG2 | SG2 | PASS |
| R06 | Hai dấu liên tiếp | HH “+-5” | HH2 | HH2 | PASS |
| R07 | Dấu cộng và giờ lẻ | SG “+7,5h” | 7,5 | 7,5 | PASS |

Trước F08, hồ sơ được cập nhật thành 9.000.000 đồng lương cơ bản và 500.000 đồng phụ cấp rồi chuyển sang trạng thái đã nghỉ.

Kỳ 12/2026 có 216 giờ chuẩn theo PayPeriod. Lương cơ bản (LCB) 8.000.000 đồng, phụ cấp (PC) 1.000.000 đồng. F01–F04 dùng std::llround để so sánh kết quả đến đồng.

## 08   Nhận diện loại và nhu cầu doanh số

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| FT01 | Đọc loại qua Employee& | getTypeName() | Full-time | Full-time | PASS |
| FT02 | Yêu cầu doanh số | needsSalesAmount() | false | false | PASS |

## 09   Tính lương ở bốn mức giờ công

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| F01 | Dưới giờ chuẩn | 200 giờ | 8.333.333 | 8.333.333 | PASS |
| F02 | Đủ giờ chuẩn | 216 giờ | 9.000.000 | 9.000.000 | PASS |
| F03 | Vượt giờ chuẩn | 224 giờ | 9.000.000 | 9.000.000 | PASS |
| F04 | Mốc 176 giờ trong D2 | 176 giờ | 7.333.333 | 7.333.333 | PASS |

## 10   Dữ liệu sai và hồ sơ đã nghỉ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| F05a | Sửa phụ cấp âm | LCB 8.000.000, PC −1 | PC3 | PC3 | PASS |
| F05b | Đọc phụ cấp sau lỗi | getSalaryInfo() sau F05a | 1.000.000 | 1.000.000 | PASS |
| F06 | Tạo với lương bằng 0 | LCB 0, PC 1.000.000 | LC3 | LC3 | PASS |
| F07 | Gọi tính lương với 0 giờ | SalaryInput(0, kỳ 12/2026) | E_PAY_HOURS | E_PAY_HOURS | PASS |
| F08a | Chặn sửa sau nghỉ việc | Đã nghỉ, LCB 9.000.000, PC 0 | MA5 | MA5 | PASS |
| F08b | Đọc lại lương cơ bản | Sau F08a, đọc baseSalary | 9.000.000 | 9.000.000 | PASS |
| F08c | Đọc lại phụ cấp | Sau F08a, đọc allowance | 500.000 | 500.000 | PASS |

## Chạy lại từ thư mục gốc HRPay

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1
~~~

## Nhật ký AI · 31/12/2026

Đã chạy bộ chung, đối chiếu 53 phép kiểm tra D3-05, lập báo cáo và review. Giữ nguyên công thức trong mã và ghi nhận khác biệt với D2. Chưa kiểm tra lưu SQLite, làm tròn trong PayrollManager hay bảng lương toàn hệ thống.
