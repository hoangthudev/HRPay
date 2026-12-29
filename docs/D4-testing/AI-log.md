# Nhật ký AI

## 2026-12-28 — Sửa lỗi khởi động

- Đối chiếu với các header vì chưa có thư mục D1 và D2. Dùng `hr::HRPaySystem` với đường dẫn dự kiến `data/local/hrpay.db`, chuyển phần in tên sang `hr::ConsoleMenu::run()` và cập nhật README.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy `.\build\hrpay.exe` và thấy đúng dòng `HRPay - Human Resource & Payroll Management`.
- Đã kiểm tra `git diff --check` và `git status --short`. Chưa có kiểm thử riêng trong tests. Chưa kiểm tra lưu dữ liệu hay menu tương tác vì hiện chỉ có khung khởi động.

## 2026-12-29 — Issue D3-03 (#35): SalaryInput, SalesEmployee và ConsoleMenu::askSales

- **Công việc đã làm** (trên nhánh `feat/tinh-luong-sale`, không sửa `include/`, `build.ps1`, `main.cpp` hay các tệp `.cpp` có sẵn):
  - Tạo `src/payroll/SalaryInput.cpp`: lấy giờ chuẩn từ `PayPeriod::standardHours()`, kiểm tra giờ công (`E_PAY_HOURS` khi âm/NaN/vô cực, cho phép `H = 0`), kiểm tra doanh số (`DS3` khi âm, phân biệt `0` với chưa nhập, `getSalesAmount()` báo `DS1` khi chưa có), tính `ratio() = min(1.0, totalHours / static_cast<double>(standard))`.
  - Tạo `src/employee/SalesEmployee.cpp`: tính lương `baseSalary * ratio() + salesAmount * commissionRate / 100.0` (không làm tròn, hoa hồng không nhân `ratio`, kiểm tra `H <= 0` báo `E_PAY_HOURS`, để `DS1` truyền ra ngoài, không xét trạng thái nghỉ trong `calculateSalary`), triển khai `getTypeName()`, `needsSalesAmount()`, `getSalaryInfo()`, `validateSalaryInfo()` (thứ tự `MA5` -> `E_SALARY_FIELDS` -> `LC1` -> `HH1` -> `LC3` -> `HH3`), `updateSalaryInfo()` (kiểm tra đủ mới gán), constructor kiểm tra bước 2–5 qua hàm dùng chung trong namespace ẩn danh (không gọi `ensureActive()` để khôi phục được hồ sơ đã nghỉ).
  - Tạo `src/ui/SalesInput.cpp`: định nghĩa `ConsoleMenu::askSales(period, id)` dùng `app.requiredSales`, `app.savedSales`, `InputNormalizer::money`, xử lý trim/CR, `H`/`h`/EOF ném `E_CANCEL` thoát hẳn hàm, Enter giữ giá trị cũ (kể cả `0`) hoặc báo `[DS1]`, `"0"` thay được giá trị cũ khác `0`, sai định dạng/âm hiện `[DS2]`/`[DS3]` và hỏi lại đúng người đó.
  - Tạo lớp mô phỏng trong `tests/doubles/CoreDoubles.cpp`, `tests/doubles/SalesInputDoubles.h`, `tests/doubles/SalesInputDoubles.cpp` và hai bộ kiểm thử `tests/employee/SalesEmployeeTest.cpp`, `tests/ui/SalesInputTest.cpp`.
- **Lệnh đã chạy và kết quả thực tế**:
  - `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/payroll/SalaryInput.cpp src/employee/SalesEmployee.cpp tests/doubles/CoreDoubles.cpp tests/employee/SalesEmployeeTest.cpp -o build/SalesEmployeeTest.exe` và chạy `.\build\SalesEmployeeTest.exe`: biên dịch sạch (0 cảnh báo), kết quả **33 PASS, 0 FAIL** (S01–S07, S08 phần gọi trực tiếp `calculateSalary` với `H = 0`, kỳ khác 216 giờ, các ca biên `HH`, `H`, `LCB`, thiếu/thừa cờ, hồ sơ đã nghỉ).
  - `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp src/ui/SalesInput.cpp tests/doubles/CoreDoubles.cpp tests/doubles/SalesInputDoubles.cpp tests/ui/SalesInputTest.cpp -o build/SalesInputTest.exe` và chạy `.\build\SalesInputTest.exe`: biên dịch sạch (0 cảnh báo), kết quả **12 PASS, 0 FAIL** (M03, giữ/thay giá trị cũ, `"abc"` -> `DS2`, `"-5"` -> `DS3`, `"H"`/`"h"`/EOF -> `E_CANCEL`, hủy ở người thứ hai không trả kết quả dở dang, danh sách rỗng).
  - `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1`: không có lỗi/cảnh báo biên dịch; dừng ở bước liên kết (`ld`) với các lỗi `undefined reference` dự kiến tới `Employee`, `ValidationException`, `PayPeriod`, `InputNormalizer::money`, `HRPaySystem::requiredSales` và `HRPaySystem::savedSales`.
- **Phần dùng mô phỏng**:
  - `tests/doubles/CoreDoubles.cpp` mô phỏng `ValidationException`, `PayPeriod` (tính giờ chuẩn bằng số ngày không phải Chủ nhật × 8, nên `12/2026` = 216 giờ và `02/2026` = 192 giờ) và các hàm nền của `Employee`.
  - `tests/doubles/SalesInputDoubles.cpp` mô phỏng `InputNormalizer::money`, `HRPaySystem::requiredSales`, `HRPaySystem::savedSales` và định nghĩa `ConsoleMenu::ConsoleMenu`/`ConsoleMenu::run()` gọi `askSales` (không biên dịch kèm `src/ui/ConsoleMenu.cpp`).
- **Phần chưa kiểm tra**:
  - Luồng 3.2 bỏ qua nhân viên 0 giờ trong ca S08 chưa kiểm tra (chờ D3-09 `PayrollManager`).
  - Tích hợp thực tế với `Employee` (D3-01), `PayPeriod` (D3-02), `InputNormalizer` (D3-05), `PayrollManager`/`PayrollMenu` (D3-09), `HRPaySystem` (D3-10) và `ConsoleMenu` thật (D3-11) chưa kiểm tra.
  - Chưa chạy `.\build\hrpay.exe` sau thay đổi do `build.ps1` chưa liên kết đủ các mô-đun của thành viên khác.

## 2026-12-29 — Sửa lỗi DS3 trong ConsoleMenu::askSales (D3-03 #35)

- **Lỗi và cách sửa**:
  - Trước đây `ConsoleMenu::askSales` gán thẳng kết quả `InputNormalizer::money(cleaned, "DS")` vào `result` mà không kiểm tra số âm, nên phụ thuộc vào việc `money()` tự ném `DS3`.
  - Đã sửa `src/ui/SalesInput.cpp`: sau khi `InputNormalizer::money(cleaned, "DS")` trả về `amount`, nếu `amount < 0` thì in `[DS3] Doanh số không được âm.\n` và `continue` hỏi lại đúng người đó, không lưu vào `result` (vẫn giữ nhánh `catch` như cũ và ném lại `E_CANCEL`).
  - Đã sửa `tests/doubles/SalesInputDoubles.cpp`: `InputNormalizer::money()` trả về giá trị âm bình thường cho số có dấu `-` (không ném `DS3`, giữ nguyên `DS1` cho rỗng và `DS2` cho sai định dạng/tràn số) để bài thử bắt đúng lỗi ở `askSales`.
  - Đã bổ sung 4 ca kiểm thử trong `tests/ui/SalesInputTest.cpp` (`"-5"` rồi `"12"`, `"-5"` rồi `"H"`, `"-0"`, doanh số cũ `70.000.000` nhập `"-1"` rồi Enter), giữ nguyên 12 ca cũ.
- **Lệnh đã chạy và kết quả thực tế**:
  - `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/payroll/SalaryInput.cpp src/employee/SalesEmployee.cpp tests/doubles/CoreDoubles.cpp tests/employee/SalesEmployeeTest.cpp -o build/SalesEmployeeTest.exe` và `.\build\SalesEmployeeTest.exe`: 0 cảnh báo, **33 PASS, 0 FAIL**.
  - `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp src/ui/SalesInput.cpp tests/doubles/CoreDoubles.cpp tests/doubles/SalesInputDoubles.cpp tests/ui/SalesInputTest.cpp -o build/SalesInputTest.exe` và `.\build\SalesInputTest.exe`: 0 cảnh báo, **16 PASS, 0 FAIL**.
  - `git diff --check` và `git status --short`: sạch, không sửa các tệp ngoài phạm vi.
