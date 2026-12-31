# D3-04 · Kiểm thử lương Part-time và gọi hàm qua Employee

**17/17 đạt** · 15 ca đơn vị và 2 ca tích hợp · 31/12/2026 · Windows, g++ 16.2.0, C++17 · Bản cục bộ có sửa BR-03

Kỳ 12/2026 có 216 giờ chuẩn. Hồ sơ mẫu NV002 đang làm việc với đơn giá 35.000 đồng/giờ, trừ khi dòng kiểm thử ghi khác. Các khoản tiền tính bằng đồng.

P04 và P08 có hai phép kiểm tra nên tách thành a và b. PT kèm số thứ tự là các dòng chưa có mã trong test_parttime.cpp. IT01 và IT02 theo thứ tự trong test_employee_pay.cpp.

Mỗi dòng PASS xác nhận biểu thức so sánh trong mã trả về true. Cột thực tế ghi giá trị hoặc mã lỗi đã được phép so sánh đó xác nhận.

## 01   Tiền công theo giờ thực tế

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| P01 | Tính công theo giờ | 80 giờ × 35.000 | 2.800.000 | 2.800.000 | PASS |
| P02 | Tính công theo giờ lẻ | 7,5 giờ × 35.000 | 262.500 | 262.500 | PASS |
| P03 | Tính đủ giờ vượt chuẩn | 224 giờ × 35.000 | 7.840.000 | 7.840.000 | PASS |
| P07 | Giữ phần lẻ của tiền công | 0,5 giờ × 35.001 | 17.500,5 | 17.500,5 | PASS |
| PT10 | Từ chối tính với 0 giờ | 0 giờ × 35.000 | E_PAY_HOURS | E_PAY_HOURS | PASS |

## 02   Kiểm tra và cập nhật đơn giá

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| P04a | Từ chối đơn giá bằng 0 | Đổi 35.000 thành 0 | DG3 | DG3 | PASS |
| P04b | Đọc lại sau lần sửa sai | getSalaryInfo() sau P04a | Vẫn là 35.000 | Vẫn là 35.000 | PASS |
| P05 | Từ chối trường phụ cấp | 40.000, hasAllowance = true | E_SALARY_FIELDS | E_SALARY_FIELDS | PASS |
| PT07 | Thiếu đơn giá khi sửa | hasHourlyRate = false | DG1 | DG1 | PASS |
| PT13 | Tạo với đơn giá âm | Đơn giá −1 | DG3 | DG3 | PASS |
| PT14 | Cập nhật và đọc lại | Đổi 35.000 thành 40.000 | 40.000 | 40.000 | PASS |

## 03   Nhận diện loại nhân viên

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| P06 | Yêu cầu doanh số | needsSalesAmount() | false | false | PASS |
| PT15 | Đọc loại qua Employee& | getTypeName() | Part-time | Part-time | PASS |

## 04   Quyền sửa và tính lương kỳ cũ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| P08a | Chặn sửa khi đã nghỉ | Resigned, đổi thành 40.000 | MA5 | MA5 | PASS |
| P08b | Tính lương kỳ cũ | Resigned, 8 giờ × 35.000 | 280.000 | 280.000 | PASS |

## 05   Từ AttendanceRecord đến kết quả tính lương

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| IT01 | Part-time qua Employee | NV002, 8 giờ × 35.000 | 280.000 | 280.000 | PASS |
| IT02 | Sales qua Employee | NV003, 8 giờ, DS 1.000.000 | 2.210.000 | 2.210.000 | PASS |

IT02 áp dụng BR-03 với lương cơ bản 2.160.000 đồng, doanh số (DS) 1.000.000 đồng và hoa hồng 5%. Có 8 giờ công nên Sales nhận 2.160.000 + 50.000 = 2.210.000 đồng.

## Chạy lại bằng PowerShell từ thư mục gốc

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d304.ps1
~~~

## Nhật ký AI · 31/12/2026

Đã đọc mã PartTimeEmployee, đối chiếu thiết kế và chạy tests/employee/test_parttime.cpp (15/15) cùng tests/integration/test_employee_pay.cpp (2/2) bằng script trên. Đã lập bảng, báo cáo và review theo mã hiện tại. Chưa kiểm tra trực tiếp nhánh E_PAY_RANGE, bước làm tròn cuối kỳ, lưu SQLite hoặc quy trình lập bảng lương toàn hệ thống.
