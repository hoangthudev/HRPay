# D3-01 · Kiểm thử lớp Employee

76/76 ca đạt ngày 31/12/2026 tại bd94cef. Dữ liệu giả. T là tạo mới, S là sửa và kiểm tra lại hồ sơ.

Bộ A: NV001, Do My An, 001234567890, 0900000000, Active

Bộ B: NV001, John Smith, 002345678901, 0300000000, Active

## 01   Thiết kế lớp, kiểu dữ liệu và ngoại lệ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| OP01 | Lớp trừu tượng | Employee | Có | Có | PASS |
| OP02 | Hàm hủy ảo | Employee | Có | Có | PASS |
| OP03 | Cho phép sao chép | TestEmployee | Không | Không | PASS |
| OP04 | Cho phép gán bản sao | TestEmployee | Không | Không | PASS |
| OP05 | Kiểu tiền nguyên 64 bit | Money | Có | Có | PASS |
| OP06 | Kiểu chuỗi | Text | Có | Có | PASS |
| OP07 | Gọi qua Employee& | getTypeName() | Test | Test | PASS |
| OP08 | Cần doanh số mặc định | needsSalesAmount() | Không | Không | PASS |
| OP09 | Mã và thông báo lỗi | TEST, Message | TEST - Message | TEST - Message | PASS |

## 02   Mã nhân viên và trạng thái khởi tạo

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| MA01 | Đọc mã ở biên | NV000 | NV000 | NV000 | PASS |
| MA02 | Đọc mã ở biên | NV999 | NV999 | NV999 | PASS |
| MA03 | Từ chối mã sai | " " | MA1 | MA1 | PASS |
| MA04 | Từ chối mã sai | "N1" | MA2 | MA2 | PASS |
| MA05 | Từ chối mã sai | "NV01" | MA2 | MA2 | PASS |
| MA06 | Từ chối mã sai | "NV0001" | MA2 | MA2 | PASS |
| MA07 | Từ chối mã sai | "NV0A1" | MA2 | MA2 | PASS |
| MA08 | Từ chối mã sai | "nv001" | MA2 | MA2 | PASS |
| MA09 | Trạng thái ban đầu | NV000 | Active | Active | PASS |
| MA10 | Trạng thái ngoài enum | 2 | E_STATUS | E_STATUS | PASS |

## 03   Họ tên, CCCD và đầu số hợp lệ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| HL01 | Tên nhiều dấu cách | "  Az   Za  " | Active | Active | PASS |
| HL02 | Tên không dấu | Do My An | Do My An | Do My An | PASS |
| HL03 | Giữ số 0 đầu CCCD | 001234567890 | 001234567890 | 001234567890 | PASS |
| HL04 | Đầu số hợp lệ | 0300000000 | 0300000000 | 0300000000 | PASS |
| HL05 | Đầu số hợp lệ | 0500000000 | 0500000000 | 0500000000 | PASS |
| HL06 | Đầu số hợp lệ | 0700000000 | 0700000000 | 0700000000 | PASS |
| HL07 | Đầu số hợp lệ | 0800000000 | 0800000000 | 0800000000 | PASS |
| HL08 | Đầu số hợp lệ | 0900000000 | 0900000000 | 0900000000 | PASS |

## 04   Tên trống, chứa số, ký hiệu hoặc chữ có dấu

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| H01T | Tạo hồ sơ | Tên rỗng | HT1 | HT1 | PASS |
| H01S | Sửa và kiểm tra lại | Tên rỗng | HT1, giữ nguyên | HT1, giữ nguyên | PASS |
| H02T | Tạo hồ sơ | Tên: 2 dấu cách + tab | HT1 | HT1 | PASS |
| H02S | Sửa và kiểm tra lại | Tên: 2 dấu cách + tab | HT1, giữ nguyên | HT1, giữ nguyên | PASS |
| H03T | Tạo hồ sơ | Tên: An 1 | HT2 | HT2 | PASS |
| H03S | Sửa và kiểm tra lại | Tên: An 1 | HT2, giữ nguyên | HT2, giữ nguyên | PASS |
| H04T | Tạo hồ sơ | Tên: An @ | HT3 | HT3 | PASS |
| H04S | Sửa và kiểm tra lại | Tên: An @ | HT3, giữ nguyên | HT3, giữ nguyên | PASS |
| H05T | Tạo hồ sơ | Tên: Nguyễn Van An | HT3 | HT3 | PASS |
| H05S | Sửa và kiểm tra lại | Tên: Nguyễn Van An | HT3, giữ nguyên | HT3, giữ nguyên | PASS |

## 05   Tab, dấu gạch nối, byte lỗi và tên một từ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| H06T | Tạo hồ sơ | Tên: An\tB | HT3 | HT3 | PASS |
| H06S | Sửa và kiểm tra lại | Tên: An\tB | HT3, giữ nguyên | HT3, giữ nguyên | PASS |
| H07T | Tạo hồ sơ | Tên: Anne-Marie Lee | HT3 | HT3 | PASS |
| H07S | Sửa và kiểm tra lại | Tên: Anne-Marie Lee | HT3, giữ nguyên | HT3, giữ nguyên | PASS |
| H08T | Tạo hồ sơ | An B + byte E1 BB | HT3 | HT3 | PASS |
| H08S | Sửa và kiểm tra lại | An B + byte E1 BB | HT3, giữ nguyên | HT3, giữ nguyên | PASS |
| H09T | Tạo hồ sơ | An B + byte FF | HT3 | HT3 | PASS |
| H09S | Sửa và kiểm tra lại | An B + byte FF | HT3, giữ nguyên | HT3, giữ nguyên | PASS |
| H10T | Tạo hồ sơ | Tên: "  An  " | HT4 | HT4 | PASS |
| H10S | Sửa và kiểm tra lại | Tên: "  An  " | HT4, giữ nguyên | HT4, giữ nguyên | PASS |

## 06   Căn cước công dân (CCCD)

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| C01T | Tạo hồ sơ | CCCD rỗng | CC1 | CC1 | PASS |
| C01S | Sửa và kiểm tra lại | CCCD rỗng | CC1, giữ nguyên | CC1, giữ nguyên | PASS |
| C02T | Tạo hồ sơ | CCCD: X | CC2 | CC2 | PASS |
| C02S | Sửa và kiểm tra lại | CCCD: X | CC2, giữ nguyên | CC2, giữ nguyên | PASS |
| C03T | Tạo hồ sơ | CCCD: 01234567890 | CC3 | CC3 | PASS |
| C03S | Sửa và kiểm tra lại | CCCD: 01234567890 | CC3, giữ nguyên | CC3, giữ nguyên | PASS |
| C04T | Tạo hồ sơ | CCCD: 0123456789012 | CC4 | CC4 | PASS |
| C04S | Sửa và kiểm tra lại | CCCD: 0123456789012 | CC4, giữ nguyên | CC4, giữ nguyên | PASS |

## 07   Số điện thoại sai định dạng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| D01T | Tạo hồ sơ | SĐT rỗng | DT1 | DT1 | PASS |
| D01S | Sửa và kiểm tra lại | SĐT rỗng | DT1, giữ nguyên | DT1, giữ nguyên | PASS |
| D02T | Tạo hồ sơ | SĐT: X | DT2 | DT2 | PASS |
| D02S | Sửa và kiểm tra lại | SĐT: X | DT2, giữ nguyên | DT2, giữ nguyên | PASS |
| D03T | Tạo hồ sơ | SĐT: 090000000 | DT3 | DT3 | PASS |
| D03S | Sửa và kiểm tra lại | SĐT: 090000000 | DT3, giữ nguyên | DT3, giữ nguyên | PASS |
| D04T | Tạo hồ sơ | SĐT: 09000000000 | DT4 | DT4 | PASS |
| D04S | Sửa và kiểm tra lại | SĐT: 09000000000 | DT4, giữ nguyên | DT4, giữ nguyên | PASS |
| D05T | Tạo hồ sơ | SĐT: 0100000000 | DT5 | DT5 | PASS |
| D05S | Sửa và kiểm tra lại | SĐT: 0100000000 | DT5, giữ nguyên | DT5, giữ nguyên | PASS |
| D06T | Tạo hồ sơ | SĐT: 1900000000 | DT5 | DT5 | PASS |
| D06S | Sửa và kiểm tra lại | SĐT: 1900000000 | DT5, giữ nguyên | DT5, giữ nguyên | PASS |

## 08   Kiểm tra trước và cập nhật hợp lệ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| CN01 | Chỉ kiểm tra dữ liệu | John Smith, bộ B | Giữ nguyên | Giữ nguyên | PASS |
| CN02 | Cập nhật cả hồ sơ | John Smith, bộ B | Khớp bộ B, NV001 | Khớp bộ B, NV001 | PASS |

## 09   Chuyển trạng thái, chặn sửa và khôi phục

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| ----- | ----------------------- | ---------------------- | ------------------ | ------------------ | ---------- |
| NV01 | Nghỉ việc | Active | Resigned | Resigned | PASS |
| NV02 | Nghỉ việc hai lần | Active → nghỉ → nghỉ | Resigned | Resigned | PASS |
| NV03 | Ưu tiên khóa hồ sơ | Nghỉ, 3 trường rỗng | MA5 | MA5 | PASS |
| NV04 | Chặn sửa cá nhân | Nghỉ, John Smith | MA5, giữ nguyên | MA5, giữ nguyên | PASS |
| NV05 | Chặn sửa lương mẫu | Nghỉ, cấu hình rỗng | MA5 | MA5 | PASS |
| NV06 | Nạp hồ sơ đã nghỉ | NV002, An An | An An, Resigned | An An, Resigned | PASS |
| NV07 | Nạp hồ sơ sai tên | Nghỉ, tên rỗng | HT1 | HT1 | PASS |

## Nhật ký AI · 31/12/2026

Đã đối chiếu mã Employee và ValidationException, tạo bảng kiểm thử, báo cáo Word và bản review D3-01. Đã kiểm tra bố cục 8 trang bằng Microsoft Word.

Chạy từ thư mục gốc bằng PowerShell với g++ 16.2.0 và C++17.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1
```

Lần đầu không ghi được tệp kết quả. Lần chạy lại thành công, 76/76 ca đạt, 0 lỗi. Bảng gốc nằm trong `build/employee-results.md`. Bộ thử dùng TestEmployee, chưa kiểm tra công thức lương thật, kiểm tra trùng mã giữa các hồ sơ, menu và SQLite.
