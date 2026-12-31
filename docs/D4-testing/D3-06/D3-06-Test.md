# D3-06 · Kiểm thử quản lý nhân viên

**58/58 phép kiểm tra đạt** · 31/12/2026 · Windows, g++ 16.2.0, C++17

EM01–EM31 theo thứ tự assert và expectErrorCode trong testEmployeeManager(). RV01–RV13 là các kiểm tra quản lý hồ sơ trong review_d3_05_06.cpp, bỏ qua 7 dòng chỉ thử InputNormalizer. UI01–UI14 theo test_employee_menu.cpp.

Bộ chính in PASS cho cả nhóm. Cột thực tế ghi giá trị hoặc mã lỗi đã được từng phép so sánh xác nhận. Nhiều dòng có thể cùng kiểm tra một thao tác.

Bộ EM thêm NV003 (Sales), NV001 (Full-time), NV002 (Part-time) và NV005 (Full-time). Các mã sử dụng dữ liệu giả. SĐT là số điện thoại và PC là phụ cấp.

## 01   Thêm hồ sơ, sắp xếp và kiểm tra trùng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM01 | Liệt kê tăng dần | Thêm 003, 001, 002, 005 | NV001, NV002, NV003, NV005 | NV001, NV002, NV003, NV005 | PASS |
| EM02 | Trùng mã đang dùng | Thêm lại NV001 | MA3 | MA3 | PASS |
| EM03 | Trùng CCCD đang dùng | NV004 dùng CCCD NV001 | CC5 | CC5 | PASS |
| EM04 | Trùng SĐT đang dùng | NV004 dùng SĐT NV001 | DT6 | DT6 | PASS |

## 02   Tìm theo mã, tên hoặc loại

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM05 | Tìm tên có dấu | name “cường” | NV003 | NV003 | PASS |
| EM06 | Tìm tên bắt đầu bằng đ | name “đức” | NV005 | NV005 | PASS |
| EM07 | Mã viết thường | id “nv002” | NV002 | NV002 | PASS |
| EM08 | Bí danh loại | type “part” | NV002 | NV002 | PASS |
| EM09 | Tìm mọi trường | Trường rỗng, từ khóa “sales” | NV003 | NV003 | PASS |
| EM10 | Từ khóa trống | name gồm 3 dấu cách | TK1 | TK1 | PASS |
| EM11 | Không có kết quả | name “khongtontai” | TK2 | TK2 | PASS |

## 03   Sửa hồ sơ và giữ dữ liệu sau lỗi

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM12 | Sửa với SĐT quá ngắn | NV001, Ten Moi Hop Le, 0901 | DT3 | DT3 | PASS |
| EM13 | Đọc tên sau lỗi | Đọc NV001 sau EM12 | Nguyen Van An | Nguyen Van An | PASS |
| EM14 | Đổi sang CCCD đã dùng | NV001 dùng CCCD NV002 | CC5 | CC5 | PASS |
| EM15 | Đổi sang SĐT đã dùng | NV001 dùng SĐT NV002 | DT6 | DT6 | PASS |

## 04   Quyết định xóa hay giữ hồ sơ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM16 | Chuyển nghỉ việc | NV001, hasHistory = true | isActive() = false | isActive() = false | PASS |
| EM17 | Sửa người đã nghỉ | Đổi tên NV001 sau EM16 | MA5 | MA5 | PASS |
| EM18 | Tái sử dụng mã cũ | Thêm mới với mã NV001 | MA3 | MA3 | PASS |
| EM19 | Tái tuyển cùng người | NV004, CCCD và SĐT NV001 | NV004 đang làm | NV004 đang làm | PASS |
| EM20 | Xóa rồi tra lại | NV002, hasHistory = false | MA4 | MA4 | PASS |

## 05   Đối chiếu sau dump() và restore()

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM21 | Đếm sau khôi phục | Nạp Image vừa xuất | 4 hồ sơ | 4 hồ sơ | PASS |
| EM22 | Đọc trạng thái cũ | Tra NV001 sau khôi phục | Đã nghỉ | Đã nghỉ | PASS |
| EM23 | Đọc loại khi tái tuyển | Tra NV004 sau khôi phục | Part-time | Part-time | PASS |

## 06   Nạp dữ liệu sai và kiểm tra lại số lượng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| EM24 | Thiếu cột | Dòng NV010 chỉ có 2 cột | E_STORAGE_ROW | E_STORAGE_ROW | PASS |
| EM25 | Đếm sau lỗi thiếu cột | list() sau EM24 | 4 hồ sơ | 4 hồ sơ | PASS |
| EM26 | Sai kiểu tiền | Gán “abc” vào cột lương | E_STORAGE_ROW | E_STORAGE_ROW | PASS |
| EM27 | Đếm sau lỗi tiền | list() sau EM26 | 4 hồ sơ | 4 hồ sơ | PASS |
| EM28 | Trạng thái lạ | Trạng thái “Unknown” | E_STATUS | E_STATUS | PASS |
| EM29 | Đếm sau lỗi trạng thái | list() sau EM28 | 4 hồ sơ | 4 hồ sơ | PASS |
| EM30 | Lặp mã khi nạp | Nhân đôi dòng đầu | MA3 | MA3 | PASS |
| EM31 | Đếm sau lỗi trùng mã | list() sau EM30 | 4 hồ sơ | 4 hồ sơ | PASS |

## 07   Mã chuẩn hóa, sửa sai và tìm theo tiền tố

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| RV01 | E01 · Mã trùng sau chuẩn hóa | Thêm “ nv001 ” sau đổi chữ hoa | MA3 | MA3 | PASS |
| RV02 | E05 · Tên và PC sau lỗi | NV001, Ten Moi, PC −1 | PC3, An An, PC 1.000.000 | PC3, An An, PC 1.000.000 | PASS |
| RV03 | MR1 · Mã thiếu ký tự | Tìm id “NV00” | TK2 | TK2 | PASS |

## 08   Điện thoại của người đã nghỉ và tái tuyển

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| RV04 | E04 · Thêm khác CCCD | NV002 dùng SĐT NV001 đã nghỉ | DT6, còn 1 hồ sơ | DT6, còn 1 hồ sơ | PASS |
| RV05 | E04 · Sửa khác CCCD | Đổi SĐT NV002 sang số NV001 | DT6, giữ 0900000002 | DT6, giữ 0900000002 | PASS |
| RV06 | E04 · Nạp trùng SĐT | Thêm NV003 trùng số NV001 | DT6, giữ NV001 và NV002 | DT6, giữ NV001 và NV002 | PASS |
| RV07 | E04 · Đảo thứ tự nạp | Đảo hai dòng lỗi của RV06 | DT6 | DT6 | PASS |
| RV08 | Xóa người đã nghỉ | NV001, hasHistory = false | MA5 | MA5 | PASS |
| RV09 | E03 · Tái tuyển đúng CCCD | NV004 dùng lại thông tin NV001 | NV004 làm, NV001 nghỉ | NV004 làm, NV001 nghỉ | PASS |

## 09   Độ chính xác, tìm kiếm và số cột

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| RV10 | Lưu và nạp tỷ lệ hoa hồng | NV005, 4,999999999999% | Bằng đúng giá trị gốc | Bằng đúng giá trị gốc | PASS |
| RV11 | Không khớp một phần loại | Tìm type “time” | TK2 | TK2 | PASS |
| RV12 | Tìm mã có khoảng trắng | Tìm id “ nv004 ” | NV004 | NV004 | PASS |
| RV13 | Phát hiện thừa cột | Thêm cột thứ 11 | E_STORAGE_ROW | E_STORAGE_ROW | PASS |

Các ca UI chạy nối tiếp trên cùng bộ nhớ. Ban đầu NV001 và NV002 đang làm, NV003 đã nghỉ. Từ UI01 đến UI03, mỗi ca thêm một nhân viên. Mũi tên thể hiện thứ tự nhập.

## 10   Thêm nhân viên và xem danh sách

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI01 | 1.1 · Thêm Full-time | nv004, le minh, +84900000004 | NV004, Le Minh, 0900000004 | NV004, Le Minh, 0900000004 | PASS |
| UI02 | 1.1 · Nhập lại đơn giá | NV005, Part-time, 0 → 35000 | DG3 rồi lưu 35.000 | DG3 rồi lưu 35.000 | PASS |
| UI03 | 1.1 · Sửa đơn vị hoa hồng | NV006, Sales, 5h → 5,5% | HH2 rồi lưu 5,5% | HH2 rồi lưu 5,5% | PASS |
| UI04 | E04 · Trùng số rồi hủy | NV007, SĐT NV003 → h | DT6, vẫn 6 hồ sơ | DT6, vẫn 6 hồ sơ | PASS |
| UI05 | 1.2 · Liệt kê theo mã | Chọn 1.2 | 6 người, có PC và đã nghỉ | 6 người, có PC và đã nghỉ | PASS |

## 11   Tìm, chọn và sửa hồ sơ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI06 | 1.3 · Tìm mã thiếu | Tìm mã “nv00” | TK2 | TK2 | PASS |
| UI07 | Chọn ngoài kết quả | Tìm Sales rồi chọn NV004 | MA4 | MA4 | PASS |
| UI08 | M02 · Sửa theo tên | Lê Minh → nv004 → s → Ten Moi | Ten Moi, PC 1.000.000 | Ten Moi, PC 1.000.000 | PASS |
| UI09 | E05 · Hủy sau lỗi | NV004, Ten Khac, PC −1 → H | PC3, giữ Ten Moi | PC3, giữ Ten Moi | PASS |

## 12   Xác nhận xóa, nghỉ việc và tái tuyển

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI10 | Từ chối xóa | NV005 → x → n | Vẫn 6 hồ sơ | Vẫn 6 hồ sơ | PASS |
| UI11 | E07 · Xóa khi chưa có công | NV005 → x → y, tra lại | MA4 | MA4 | PASS |
| UI12 | E07 · Đã xóa mềm công | NV004, ghi 8 giờ, xóa công, X → Y | NV004 đã nghỉ | NV004 đã nghỉ | PASS |
| UI13 | Chỉ xem hồ sơ đã nghỉ | Chọn lại NV004 | MA5 | MA5 | PASS |
| UI14 | E03 · Tái tuyển mã mới | NV007 dùng CCCD và SĐT NV004 | NV007 làm, NV004 nghỉ | NV007 làm, NV004 nghỉ | PASS |

## Chạy lại từ thư mục gốc HRPay

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1
~~~

## Nhật ký AI · 31/12/2026

Đã đối chiếu mã EmployeeManager, EmployeeMenu và bộ kiểm thử chung. Đã chạy 31 phép kiểm tra trong tests/employee/test_d3_05_06.cpp, 13 phép liên quan trong tests/employee/review_d3_05_06.cpp và 14 phép trong tests/ui/test_employee_menu.cpp. Đã lập báo cáo và review D3-06. Menu dùng tests/doubles/HRPaySystem.cpp và chỉ xét lịch sử công. Chưa kiểm tra SQLite, lịch sử bảng lương hoặc doanh số trong bản ghép đầy đủ.
