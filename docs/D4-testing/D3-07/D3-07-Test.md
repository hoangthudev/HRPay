# D3-07 · Kiểm thử chấm công

**58/58 phép kiểm tra đạt** · 31/12/2026 · Windows, g++ 16.2.0, C++17 · 42 phép nghiệp vụ, 13 phép giao diện chấm công và 3 phép điều hướng chung.

AT01–AT42 và UI01–UI16 theo thứ tự check() trong tests/attendance/test_attendance.cpp và tests/ui/test_menu.cpp. Mỗi PASS xác nhận điều kiện so sánh trong mã. Cột thực tế diễn giải điều kiện đã đạt.

Ngày ghi theo thứ tự ngày/tháng, mặc định năm 2026. AT01–AT05 kiểm tra một bản ghi. AT06–AT10 dùng sổ riêng của NV003. AT11–AT13 dùng sổ khác để so sánh hai năm.

## 01   Giới hạn giờ và trạng thái một dòng công

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT01 | A04 · Giờ bằng 0 | NV001, 01/12, 0 giờ | SG3 | SG3 | PASS |
| AT02 | A04 · Biên trên | NV001, 01/12, 24 giờ | OK | OK | PASS |
| AT03 | A04 · Vượt 24 giờ | NV001, 01/12, 24,1 giờ | SG4 | SG4 | PASS |
| AT04 | Sửa giờ vượt giới hạn | Đổi 8 thành 25 giờ | SG4, giữ 8 giờ | SG4, giữ 8 giờ | PASS |
| AT05 | Sửa dòng đã xóa | markDeleted() rồi sửa thành 5 | ROW | ROW | PASS |

## 02   Trùng ngày và quyền thao tác sau khi nghỉ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT06 | A03 · Ghi trùng ngày | 01/12 đã có 8 giờ, thêm 4 | NG5 | NG5 | PASS |
| AT07 | A05 · Thêm sau nghỉ | NV003, 02/12, 8 giờ | MA5 | MA5 | PASS |
| AT08 | A05 · Sửa sau nghỉ | NV003, 01/12, đổi 8 thành 4 | MA5 | MA5 | PASS |
| AT09 | A05 · Xóa sau nghỉ | NV003, xóa ngày 01/12 | MA5 | MA5 | PASS |
| AT10 | A05 · Xem sau nghỉ | NV003, kỳ 12/2026 | 1 dòng 8 giờ, tổng 8 | 1 dòng 8 giờ, tổng 8 | PASS |

## 03   Sắp xếp lịch sử, giờ vượt chuẩn và tách năm

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT11 | Thứ tự lịch sử | Thêm ngược 31 → 04/12/2025 | 28 dòng, ngày 04 đến 31 | 28 dòng, ngày 04 đến 31 | PASS |
| AT12 | Tách năm, giữ giờ vượt | 12/2025 và 12/2026, NV001 | 224 giờ và 7,5 giờ | 224 giờ và 7,5 giờ | PASS |
| AT13 | Kỳ chưa có công | NV002, tháng 12/2025 | 0 giờ | 0 giờ | PASS |

Từ AT14, sổ mới có hai nhân viên đang làm việc. NV001 được ghi 7,5 giờ ngày 02/12 rồi 8 giờ ngày 01/12. NV002 có thể ghi công cùng ngày với NV001.

## 04   Ghi công, lọc tháng và kiểm tra trùng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT14 | Mã không tồn tại | NV999, 01/12, 8 giờ | MA4 | MA4 | PASS |
| AT15 | Tổng giờ hai ngày | NV001, 8 + 7,5 giờ | 15,5 giờ | 15,5 giờ | PASS |
| AT16 | Ngày đầu lịch sử | Ghi ngày 02 trước ngày 01 | 2026-12-01 | 2026-12-01 | PASS |
| AT17 | A03 · Trùng mã và ngày | NV001, thêm 4 giờ ngày 01/12 | NG5 | NG5 | PASS |
| AT18 | A03 · Tổng sau lỗi | NV001 sau AT17 | 15,5 giờ | 15,5 giờ | PASS |
| AT19 | Khác người, cùng ngày | NV002, 01/12, 6 giờ | OK | OK | PASS |
| AT20 | A07 · Phân tách tháng | NV001, thêm 8 giờ ngày 30/11 | Tháng 11 có 8, tháng 12 có 15,5 | Tháng 11 có 8, tháng 12 có 15,5 | PASS |

## 05   Sửa sai, xóa và ghi lại cùng ngày

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT21 | Sửa quá giới hạn | NV001, 01/12, đổi thành 25 | SG4, tổng 15,5 giờ | SG4, tổng 15,5 giờ | PASS |
| AT22 | A06 · Bỏ dòng đã xóa | NV001, xóa 8 giờ ngày 01/12 | Còn 7,5 giờ | Còn 7,5 giờ | PASS |
| AT23 | Xóa lần hai | NV001, xóa lại ngày 01/12 | ROW | ROW | PASS |
| AT24 | A06 · Ghi lại ngày cũ | NV001, thêm 6 giờ ngày 01/12 | Tổng 13,5 giờ | Tổng 13,5 giờ | PASS |
| AT25 | Kiểm tra dấu vết công | Xóa dòng duy nhất của NV002 | Có lịch sử, 0 dòng hiệu lực | Có lịch sử, 0 dòng hiệu lực | PASS |

## 06   Khóa thao tác khi NV001 nghỉ việc

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT26 | A05 · Chặn thêm | NV001 đã nghỉ, 03/12, 8 giờ | MA5 | MA5 | PASS |
| AT27 | A05 · Chặn sửa | NV001 đã nghỉ, 01/12, 5 giờ | MA5 | MA5 | PASS |
| AT28 | A05 · Chặn xóa | NV001 đã nghỉ, xóa 01/12 | MA5 | MA5 | PASS |
| AT29 | A05 · Đọc tổng kỳ cũ | NV001, 12/2026 | 13,5 giờ | 13,5 giờ | PASS |

## 07   Xuất và nạp lại sổ hợp lệ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT30 | So sánh toàn sổ | dump → restore → dump | Khớp cả 5 dòng | Khớp cả 5 dòng | PASS |
| AT31 | Tổng sau khôi phục | NV001, 12/2026 | 13,5 giờ | 13,5 giờ | PASS |

## 08   Từ chối dữ liệu lỗi và giữ sổ cũ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT32 | Hai dòng hiệu lực | Thêm NV001, 02/12, 3 giờ | E_WORK_DATA | E_WORK_DATA | PASS |
| AT33 | Giờ lẫn ký tự | Giờ dòng đầu là “7x” | E_WORK_DATA | E_WORK_DATA | PASS |
| AT34 | Cờ xóa sai | Cờ dòng cuối là “2” | E_WORK_DATA | E_WORK_DATA | PASS |
| AT35 | Giờ có khoảng trắng | Giờ dòng cuối là “ 8” | E_WORK_DATA | E_WORK_DATA | PASS |
| AT36 | Mã lạ khi nạp | Đổi mã dòng đầu thành NV999 | MA4 | MA4 | PASS |
| AT37 | Kiểm tra tổng sau lỗi | NV001, 12/2026 | 13,5 giờ | 13,5 giờ | PASS |
| AT38 | Đối chiếu sau lỗi | Xuất lại và so với Image gốc | Khớp cả dòng đã xóa | Khớp cả dòng đã xóa | PASS |

## 09   Từ tổng giờ thực tế đến tiền công Part-time

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| AT39 | Tính giờ lẻ | 01/12, 7,5 giờ | 262.500 đồng | 262.500 đồng | PASS |
| AT40 | Tính lại sau sửa | 01/12, đổi thành 8 giờ | 280.000 đồng | 280.000 đồng | PASS |
| AT41 | Tính lại sau xóa | Thêm 2 giờ ngày 02, xóa ngày 01 | 70.000 đồng | 70.000 đồng | PASS |
| AT42 | Ghi lại và khôi phục | Ghi lại 6 giờ ngày 01, nạp lại | 2 dòng, 280.000 đồng | 2 dòng, 280.000 đồng | PASS |

Các ca UI chạy nối tiếp trong bộ nhớ. NV001 và NV002 đang làm việc. NV003 đã nghỉ, còn 8 giờ ngày 01/12. Mũi tên thể hiện thứ tự nhập. UI01–UI03 kiểm tra điều hướng chung với D3-11.

## 10   Điều hướng và thoát chương trình

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI01 | M01 · Chọn sai rồi sửa | abc → 1 → 0 → 0 | Báo sai, vào được mục 1 | Báo sai, vào được mục 1 | PASS |
| UI02 | Thoát bằng 0 | Tiếp theo UI01, chọn 0 | Hiện “Tạm biệt” | Hiện “Tạm biệt” | PASS |
| UI03 | Hết dữ liệu nhập | Chọn 2 rồi hết đầu vào | Hàm run() kết thúc | Hàm run() kết thúc | PASS |

## 11   Mục 2.1   /   Nhập giờ và xử lý lỗi

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI04 | M04 · Nhập lại giờ | NV001, 01/12, 25 → abc → 7,5 | SG4, SG2, nhận 7,5 giờ | SG4, SG2, nhận 7,5 giờ | PASS |
| UI05 | Trùng ngày | NV001, 01/12, nhập thêm 4 | NG5, giữ 7,5 giờ | NG5, giữ 7,5 giờ | PASS |
| UI06 | Sai mã, sai ngày rồi hủy | NV999 → NV001 → 29/02/2026 → h | MA4, NG3, E_CANCEL | MA4, NG3, E_CANCEL | PASS |
| UI07 | Người đã nghỉ | Chọn NV003 rồi hủy | MA5 | MA5 | PASS |

## 12   Mục 2.2   /   Sửa, xóa và xem lịch sử

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI08 | Chọn lại số thứ tự | NV001, S → 9 → 1 → 8 → Y | Báo sai STT, lưu 8 giờ | Báo sai STT, lưu 8 giờ | PASS |
| UI09 | M06 · Từ chối xóa | NV001, X → 1 → N | Giữ 8 giờ | Giữ 8 giờ | PASS |
| UI10 | Xác nhận xóa | NV001, X → 1 → Y | Lịch sử trống, 0 giờ | Lịch sử trống, 0 giờ | PASS |
| UI11 | Chỉ xem khi đã nghỉ | NV003, 12/2026 | 01/12 có 8 giờ, chỉ xem | 01/12 có 8 giờ, chỉ xem | PASS |

## 13   Tổng hợp tháng và kiểm tra sau chỉnh sửa

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI12 | Nhập lại kỳ | 13/2026 → 12/2026 | TH3, giờ chuẩn 216 | TH3, giờ chuẩn 216 | PASS |
| UI13 | Đủ người trong bảng | Xem tháng 12 sau UI10 | NV001 có 0, NV003 nghỉ có 8 | NV001 có 0, NV003 nghỉ có 8 | PASS |
| UI14 | Tổng sau khi xóa | Tổng hợp tháng 12/2026 | 3 người, 8 giờ | 3 người, 8 giờ | PASS |
| UI15 | Sửa rồi từ chối lưu | Ghi 6 giờ, sửa 0 → 25 → 7,5 → N | SG3, SG4, giữ 6 giờ | SG3, SG4, giữ 6 giờ | PASS |
| UI16 | Sửa theo ngày và cộng | NV001, 01/12 → 7,5 → Y → 2.3 | NV001 có 7,5, tổng 15,5 | NV001 có 7,5, tổng 15,5 | PASS |

## Chạy lại từ thư mục gốc HRPay

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1
~~~

## Nhật ký AI · 31/12/2026

Đã đọc mã nghiệp vụ và menu, chạy bộ D3-07, lập bảng, báo cáo và review. Cả 42 kiểm tra nghiệp vụ và 16 kiểm tra giao diện đều đạt. Menu dùng tests/doubles/HRPaySystem.cpp. Các ca nạp lại dùng Image trong bộ nhớ. Chưa kiểm tra ghi và đọc SQLite thật hoặc quy trình lập bảng lương toàn hệ thống.
