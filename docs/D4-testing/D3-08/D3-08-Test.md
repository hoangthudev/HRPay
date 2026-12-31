# D3-08 · Bản ghi lương và lưu trữ SQLite

**42/42 đạt, 0 lỗi** · 31/12/2026 · Windows, g++ 16.2.0, C++17, WinSQLite3

Dữ liệu giả cho kỳ 12/2026. PR dùng PayrollRecord, DB dùng tệp SQLite thật, TX kiểm tra dữ liệu cũ bằng kết nối thứ hai. “Khớp” nghĩa là các trường được so sánh đều trùng với mẫu. OK nghĩa là thao tác thành công.

## 01   Giữ thông tin tại thời điểm tính lương

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| PR01 | Định danh bản chụp | NV001, kỳ 12/2026 | Khớp | Khớp | PASS |
| PR02 | Đổi tên nguồn | An An thành Ten Moi | An An | An An | PASS |
| PR03 | Đổi đơn giá nguồn | 35.000 thành 40.000 | 35000 | 35000 | PASS |
| PR04 | Đọc tiền đã lưu | 7,5 giờ, 35.000 đồng/giờ | 262500 | 262500 | PASS |
| PR05 | Giờ và doanh số | Part-time, 7,5 giờ | Khớp | Khớp | PASS |
| PR06 | Doanh số bằng 0 | Sales có nhập 0 | 0 | 0 | PASS |
| PR07 | Phụ cấp bằng 0 | Full-time, có cờ phụ cấp | OK | OK | PASS |

## 02   Từ chối bản ghi không hợp lệ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| PR08 | Thiếu doanh số | Sales, chỉ truyền giờ | E_PAY_DATA | E_PAY_DATA | PASS |
| PR09 | Không có công | 0 giờ | E_PAY_DATA | E_PAY_DATA | PASS |
| PR10 | Sai giờ chuẩn | 192 thay vì 216 | E_PAY_DATA | E_PAY_DATA | PASS |
| PR11 | Sai loại cấu hình | Sales dùng đơn giá giờ | E_PAY_DATA | E_PAY_DATA | PASS |
| PR12 | Số tiền âm | −1 đồng | E_PAY_DATA | E_PAY_DATA | PASS |
| PR13 | Thiếu phiên bản | Quy tắc rỗng | E_PAY_DATA | E_PAY_DATA | PASS |
| PR14 | Tỷ lệ vô cực | Hoa hồng +Inf | E_PAY_DATA | E_PAY_DATA | PASS |

## 03   Khôi phục nhân viên, công, doanh số và kết quả lương

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| DB01 | Tự tạo tệp mới | Thư mục tiếng Việt | 0 nhóm | 0 nhóm | PASS |
| DB02 | Giữ nhóm rỗng | employee và work rỗng | Khớp | Khớp | PASS |
| DB03 | Mở bằng kết nối khác | 5 nhóm sau khi đóng | Khớp | Khớp | PASS |
| DB04 | Mở lại sau hai lần đóng | load() trên đối tượng cũ | Khớp | Khớp | PASS |
| DB05 | Khôi phục ba loại | Part-time, Sales, Full-time | Khớp | Khớp | PASS |
| DB06 | Giữ trạng thái và số 0 | NV001 đã nghỉ | Khớp | Khớp | PASS |
| DB07 | Bỏ qua dòng xóa mềm | Xóa 8 giờ, ghi lại 7,5 giờ | Khớp | Khớp | PASS |
| DB08 | Kiểm tra doanh số | NV002 có doanh số 0 | 0 | 0 | PASS |
| DB09 | Giữ cảnh báo kỳ | Tháng 12 cần tính lại | 1 | 1 | PASS |
| DB10 | Tách cá nhân và tháng | NV001 có cả I và M | Khớp | Khớp | PASS |

## 04   Giao dịch lỗi, dữ liệu lạ và tranh chấp khóa

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| TX01 | Trùng mã nhân viên | Lặp NV001 | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX02 | Công thiếu nhân viên | Mã NV999 | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX03 | Trùng công hiệu lực | NV001 có hai dòng 01/12 | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX04 | Sai cờ cảnh báo | stale = 2 | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX05 | Thiếu bảng tháng | Dòng M thiếu kỳ cha | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX06 | Dòng cuối thiếu cột | 14 thay vì 15 cột | E_STORAGE_ROW, giữ cũ | E_STORAGE_ROW, giữ cũ | PASS |
| TX07 | Trùng kết quả tháng | Lặp NV002, tháng 12 | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX08 | Nhóm không hỗ trợ | unknown | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |
| TX09 | Tệp đang có người ghi | Kết nối khác giữ khóa | E_STORAGE, giữ cũ | E_STORAGE, giữ cũ | PASS |

## 05   Ghi lại sau lỗi và bảo vệ tệp

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| DB11 | Ghi sau lỗi | UTF-8, dấu nháy, bỏ cảnh báo | Khớp | Khớp | PASS |
| DB12 | Ghi lặp không nhân đôi | Cùng Image hai lần | Khớp | Khớp | PASS |
| DB13 | Thay toàn bộ bằng rỗng | Image rỗng trên tệp thử | 0 nhóm | 0 nhóm | PASS |
| DB14 | Đường dẫn rỗng | Chuỗi rỗng | E_STORAGE | E_STORAGE | PASS |
| DB15 | Từ chối tệp sai | Tệp văn bản | E_STORAGE | E_STORAGE | PASS |
| DB16 | Bảo toàn tệp sai | Đọc lại nội dung | unrelated | unrelated | PASS |
| DB17 | Từ chối SQLite khác | Có bảng ngoài HRPay | E_STORAGE | E_STORAGE | PASS |
| DB18 | Phiên bản chưa hỗ trợ | user_version = 2 | E_STORAGE | E_STORAGE | PASS |
| DB19 | Dữ liệu sau khi từ chối | Đọc lại với phiên bản 1 | Khớp | Khớp | PASS |

## Chạy lại bằng PowerShell tại thư mục gốc

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d308.ps1
~~~

Nguồn kiểm thử tại [StorageTest.cpp](../../../tests/storage/StorageTest.cpp). Bảng mới nằm trong `build/d308/results.md`. Mỗi lần chạy dùng một thư mục riêng.

TX01–TX07 gây lỗi trong giao dịch. TX08 bị từ chối trước khi ghi. TX09 gặp khóa ghi. Cả chín ca đều kiểm tra lại toàn bộ dữ liệu ban đầu.

Bộ thử dùng EmployeeManager và AttendanceManager thật. Ba nhóm dữ liệu lương được dựng theo định dạng D3-09. Chưa kiểm tra quy trình lưu tự động từ menu chính, sự cố mất điện hoặc môi trường Linux/macOS.
