# D3-03 · Kiểm thử lương Sales và nhập doanh số

**51/51 ca đạt** · 31/12/2026 · BR-03 • bản sửa cục bộ · Windows, g++ 16.2.0, C++17

Mẫu tháng 12/2026 có 216 giờ chuẩn, lương cơ bản (LCB) 7.000.000 đồng, hoa hồng (HH) 5% và doanh số (DS) 70.000.000 đồng, trừ khi dòng kiểm thử ghi khác.

SE và UI đánh số theo thứ tự in của SalesEmployeeTest và SalesInputTest. Cột thực tế diễn giải điều kiện đã được xác nhận bằng PASS. SE03, SE10 và SE30 so trực tiếp tiền lương trả về. SE35 kiểm tra phần lẻ trước khi làm tròn.

> Theo BR-03 trong D2-01 và D2-02, khi có giờ công, Sales hưởng đủ lương cơ bản cộng hoa hồng. SE10 với 88 giờ cho 7.000.000 + 70.000.000 × 5% = 10.500.000 đồng. SE03 và SE07 cho cùng số tiền ở 200, 216 và 224 giờ.

## 01   Giờ chuẩn theo kỳ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE01 | Giờ chuẩn tháng 12 | 200 giờ, 12/2026 | 216 giờ | 216 giờ | PASS |
| SE02 | Giờ chuẩn tháng 2 | 96 giờ, 02/2026, thiếu DS | 192 giờ, 0,5, thiếu DS | 192 giờ, 0,5, thiếu DS | PASS |

## 02   Tính lương, kiểm tra doanh số và sửa cấu hình

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE03 | S01 · Đủ lương cơ bản | 200 giờ | 10.500.000 | 10.500.000 | PASS |
| SE04 | S02 · Kiểm tra có DS | 88 giờ, không truyền DS | hasSales() = false | hasSales() = false | PASS |
| SE05 | S02 · Tính khi thiếu DS | 88 giờ, không truyền DS | DS1 | DS1 | PASS |
| SE06 | S03 · DS bằng 0 | 216 giờ, DS = 0 | Có DS, 7.000.000 | Có DS, 7.000.000 | PASS |
| SE07 | S04 · Đủ và vượt giờ | 224 giờ và 216 giờ | Cả hai 10.500.000 | Cả hai 10.500.000 | PASS |
| SE08 | S05 · Từ chối sửa | 9.000.000 và 101% | HH3 | HH3 | PASS |
| SE09 | S05 · Đọc lại sau lỗi | Sau lần sửa ở SE08 | 7.000.000 và 5% | 7.000.000 và 5% | PASS |
| SE10 | S06 · Thiếu giờ chuẩn | 88 giờ | 10.500.000 | 10.500.000 | PASS |

## 03   Giờ âm, doanh số âm và giờ bằng 0

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE11 | S07a · Giờ âm | −1 giờ | E_PAY_HOURS | E_PAY_HOURS | PASS |
| SE12 | S07b · DS âm | 8 giờ, DS = −1 | DS3 | DS3 | PASS |
| SE13 | S08 · Tạo SalaryInput | 0 giờ, có DS | 0 giờ, có DS | 0 giờ, có DS | PASS |
| SE14 | S08 · Gọi tính lương | Đầu vào từ SE13 | E_PAY_HOURS | E_PAY_HOURS | PASS |

## 04   Loại nhân viên và giới hạn hoa hồng

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE15 | Loại và cờ cấu hình | Đọc qua Employee& | Sales, cần DS, LCB + HH | Sales, cần DS, LCB + HH | PASS |
| SE16 | Hoa hồng thấp nhất | 216 giờ, HH = 0% | 7.000.000 | 7.000.000 | PASS |
| SE17 | Hoa hồng cao nhất | 216 giờ, HH = 100% | 77.000.000 | 77.000.000 | PASS |
| SE18 | Hoa hồng âm | HH = −0,1% | HH3 | HH3 | PASS |
| SE19 | Hoa hồng không xác định | HH = NaN | HH3 | HH3 | PASS |
| SE20 | Hoa hồng vô cực dương | HH = +Inf | HH3 | HH3 | PASS |
| SE21 | Hoa hồng vô cực âm | HH = −Inf | HH3 | HH3 | PASS |

## 05   Giờ không hữu hạn và trường cấu hình sai

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE22 | Giờ không xác định | NaN, không truyền DS | E_PAY_HOURS | E_PAY_HOURS | PASS |
| SE23 | Giờ vô cực dương | +Inf, có DS | E_PAY_HOURS | E_PAY_HOURS | PASS |
| SE24 | Giờ vô cực âm | −Inf, không truyền DS | E_PAY_HOURS | E_PAY_HOURS | PASS |
| SE25 | Lương bằng 0 | LCB = 0, HH = 5% | LC3 | LC3 | PASS |
| SE26 | Thiếu lương cơ bản | Chỉ có HH = 5% | LC1 | LC1 | PASS |
| SE27 | Thiếu tỷ lệ hoa hồng | Chỉ có LCB = 7.000.000 | HH1 | HH1 | PASS |
| SE28 | Thừa phụ cấp | Thêm phụ cấp 500.000 | E_SALARY_FIELDS | E_SALARY_FIELDS | PASS |
| SE29 | Thừa đơn giá giờ | Thêm đơn giá 50.000 | E_SALARY_FIELDS | E_SALARY_FIELDS | PASS |

## 06   Hồ sơ đã nghỉ, cập nhật và các ca biên BR-03

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| SE30 | Tính cho kỳ cũ | Đã nghỉ, 200 giờ | Đã nghỉ, 10.500.000 | Đã nghỉ, 10.500.000 | PASS |
| SE31 | Chặn sửa khi đã nghỉ | 8.000.000 và 6% | MA5 | MA5 | PASS |
| SE32 | Ưu tiên lỗi trạng thái | Đã nghỉ, thêm cờ phụ cấp | MA5 | MA5 | PASS |
| SE33 | Cập nhật hợp lệ | Đang làm, 8.000.000 và 10% | 8.000.000 và 10% | 8.000.000 và 10% | PASS |
| SE34 | BR-03 · Công dưới 1 giờ | 02/2026, 0,5 giờ, DS = 0 | 7.000.000 | 7.000.000 | PASS |
| SE35 | BR-03 · Hoa hồng lẻ | 02/2026, 1 giờ, DS = 5 | 7.000.000,25 | 7.000.000,25 | PASS |

Mặc định nhập cho NV003. UI10 và UI11 lần lượt hỏi NV003 rồi NV004. UI11 đã lưu 70.000.000 cho NV003. Mũi tên ngăn cách các dòng nhập. Hủy nghĩa là không trả kết quả, kể cả phần đã nhập.

## 07   Nhập lần đầu, giữ số cũ và sửa lỗi

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI01 | M03a · Chưa có DS | Enter → 0 | DS1 rồi nhận 0 | DS1 rồi nhận 0 | PASS |
| UI02 | M03b · Đã lưu 0 | Cũ = 0, Enter | Giữ 0 | Giữ 0 | PASS |
| UI03 | Ghi đè bằng 0 | Cũ = 70.000.000, gõ 0 | Nhận 0 | Nhận 0 | PASS |
| UI04 | Giữ sau khi bỏ khoảng trắng | Cũ = 70.000.000, 3 dấu cách | Giữ 70.000.000 | Giữ 70.000.000 | PASS |
| UI05 | Sai định dạng | abc → 70000000 | DS2 rồi 70.000.000 | DS2 rồi 70.000.000 | PASS |
| UI06 | Nhập số âm | −5 → 50000000 | DS3 rồi 50.000.000 | DS3 rồi 50.000.000 | PASS |

## 08   Hủy, nhập nhiều người và danh sách trống

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI07 | Hủy bằng chữ hoa | H | E_CANCEL, hủy | E_CANCEL, hủy | PASS |
| UI08 | Hủy bằng chữ thường | “  h ” và Enter | E_CANCEL, hủy | E_CANCEL, hủy | PASS |
| UI09 | Hết luồng nhập | EOF | E_CANCEL, hủy | E_CANCEL, hủy | PASS |
| UI10 | Hủy ở người thứ hai | 70000000 → H | E_CANCEL, hủy | E_CANCEL, hủy | PASS |
| UI11 | Giữ cũ rồi nhập mới | Enter → 25000000 | 70.000.000 và 25.000.000 | 70.000.000 và 25.000.000 | PASS |
| UI12 | Danh sách trống | Không có mã cần nhập | Không hỏi, trả rỗng | Không hỏi, trả rỗng | PASS |

## 09   Nhập lại sau số âm và xử lý −0

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| UI13 | Sửa lại sau lỗi | −5 → 12 | DS3 rồi nhận 12 | DS3 rồi nhận 12 | PASS |
| UI14 | Hủy sau lỗi | −5 → H | DS3 rồi E_CANCEL | DS3 rồi E_CANCEL | PASS |
| UI15 | Số 0 kèm dấu trừ | −0 | Nhận 0 | Nhận 0 | PASS |
| UI16 | Giữ cũ sau lỗi | Cũ = 70.000.000, −1 → Enter | DS3, giữ 70.000.000 | DS3, giữ 70.000.000 | PASS |

## Nhật ký AI · 31/12/2026

Đã sửa SalesEmployee theo BR-03, cập nhật kỳ vọng và ca tích hợp 8 giờ. Đã kiểm tra 35 ca nghiệp vụ và 16 ca nhập doanh số với SalesInputDoubles, lập báo cáo và review. Chưa kiểm tra InputNormalizer thật trong luồng nhập, SQLite và toàn bộ bảng lương. Bộ D3-04 đạt. Build toàn ứng dụng lỗi liên kết HRPaySystem::get, log và savedSales nên không chạy hrpay.exe. Chạy từ thư mục gốc bằng PowerShell.

~~~powershell
New-Item -ItemType Directory -Force build/d303 | Out-Null
$common = @('-std=c++17','-Wall','-Wextra','-Wpedantic','-Iinclude','src/common/ValidationException.cpp','src/employee/Employee.cpp','src/attendance/CalendarUtils.cpp','src/attendance/PayPeriod.cpp','src/employee/SalesEmployee.cpp','src/payroll/SalaryInput.cpp')
g++ @common tests/employee/SalesEmployeeTest.cpp -o build/d303/sales.exe
if ($LASTEXITCODE) { throw 'Build SalesEmployeeTest' }
.\build\d303\sales.exe
if ($LASTEXITCODE) { throw 'SalesEmployeeTest' }
g++ @common tests/ui/SalesInputTest.cpp src/ui/SalesInput.cpp tests/doubles/SalesInputDoubles.cpp src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp -o build/d303/input.exe
if ($LASTEXITCODE) { throw 'Build SalesInputTest' }
.\build\d303\input.exe
if ($LASTEXITCODE) { throw 'SalesInputTest' }
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d304.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
~~~
