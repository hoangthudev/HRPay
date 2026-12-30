# Nhật ký AI

## 2026-12-28 — Sửa lỗi khởi động

- Đối chiếu với các header vì chưa có thư mục D1 và D2. Dùng `hr::HRPaySystem` với đường dẫn dự kiến `data/local/hrpay.db`, chuyển phần in tên sang `hr::ConsoleMenu::run()` và cập nhật README.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy `.\build\hrpay.exe` và thấy đúng dòng `HRPay - Human Resource & Payroll Management`.
- Đã kiểm tra `git diff --check` và `git status --short`. Chưa có kiểm thử riêng trong tests. Chưa kiểm tra lưu dữ liệu hay menu tương tác vì hiện chỉ có khung khởi động.

## 2026-12-29 — D3-01 Employee và ValidationException

- Đối chiếu D1-07, D2-01, D2-03 v2 và phân công D3 trong thư mục Tài liệu cạnh HRPay. Giữ giao diện và kiểu chung, thêm include guard, cài đặt kiểm tra hồ sơ, cập nhật đồng thời, khóa sửa khi nghỉ và ngoại lệ có mã. Dùng E_STATUS theo đề xuất D2-03.
- Build C++17 và chạy HRPay thành công. Kiểm thử riêng với lớp con mẫu báo `D3-01: PASS`, gồm B02–03, các mã lỗi trường cá nhân, UTF-8, giữ số 0 đầu, cập nhật hợp lệ, bảo toàn dữ liệu khi lỗi và nạp hồ sơ đã nghỉ.
- Chạy từ thư mục gốc trong PowerShell bằng các lệnh sau.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/employee/EmployeeTest.cpp src/employee/Employee.cpp src/common/ValidationException.cpp -o build/employee_test.exe
if ($LASTEXITCODE -eq 0) { .\build\employee_test.exe }
git diff --check
git status --short
```

- Git chỉ cảnh báo chuyển LF sang CRLF. Tên dùng chữ Latin cơ bản và chữ tiếng Việt dựng sẵn. Chưa kiểm thử tích hợp với InputNormalizer, EmployeeManager, SQLite và tính lương kỳ cũ bằng lớp con thật.

## 2026-12-29 — D3-01, giới hạn họ tên theo yêu cầu mới

- Thay quy tắc giữ dấu của D2-01 và D2-03 trong Employee. Chỉ nhận A-Z, a-z và dấu cách, tối thiểu hai từ. Bỏ bảng chữ có dấu và chuyển thông báo lỗi sang tiếng Việt không dấu.
- Kiểm thử mới thất bại trên mã cũ do tên có dấu được chấp nhận. Sau sửa, build và khởi động HRPay thành công, D3-01 PASS. Đã kiểm tra tên tiếng Anh, tiếng Việt không dấu, khoảng trắng, tên có dấu, tab, gạch nối, mã lỗi và việc giữ nguyên hồ sơ khi cập nhật lỗi.
- Review cho thấy hàm tạo và cập nhật dùng chung quy tắc. Hồ sơ cũ có tên có dấu cũng sẽ bị từ chối với HT3 khi nạp. Chưa kiểm thử nhập qua menu hay nạp từ SQLite vì ứng dụng mới in tiêu đề. Git chỉ cảnh báo LF/CRLF.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/employee/EmployeeTest.cpp src/employee/Employee.cpp src/common/ValidationException.cpp -o build/employee_test.exe
if ($LASTEXITCODE -eq 0) { .\build\employee_test.exe }
git diff --check
git status --short
```

## 2026-12-29 — Dọn thư mục và đồng bộ tài liệu D3-01

- Bỏ 5 tệp giữ chỗ trong src/common, src/employee, src/storage, src/ui và tests/employee vì các thư mục đã có mã. Dọn 11 ảnh xem trước Word, 9 tệp đối tượng .cpp.o và thư viện hrpay.a trong build. Nhánh payroll tạo lại các tệp đối tượng và thư viện khi biên dịch. Giữ script, XML, bản nháp và CSV.
- Sao chép D1-05, D1-07, D2-01, D2-02 v2 và D2-03 v2, kiểm tra khớp bản gốc bằng git hash-object. Cập nhật README, hướng dẫn demo D5, bản review D3-01 và kiểm tra bố cục 4 trang trong Word.
- Dùng git check-ignore để xác nhận Git nhận CSV trong data/samples và bỏ qua data/local, build, báo cáo xuất và tệp khóa Word. Chạy lại các lệnh build, chạy HRPay và kiểm thử EmployeeTest.cpp như mục D3-01 phía trên. HRPay in tiêu đề, D3-01 PASS. git diff --check và git status --short chỉ ghi nhận cảnh báo chuyển dòng LF sang CRLF và các thay đổi đang làm. Chưa chạy kiểm thử D3-09 trên nhánh payroll.

## 2026-12-29 — Báo cáo từng ca D3-01

- EmployeeTest.cpp in bảng sáu cột, so sánh kết quả từng ca, tiếp tục khi sai và trả mã 1 nếu có lỗi. tests/employee/run.ps1 biên dịch lại rồi lưu bảng vào build/employee-results.md. Cập nhật README, demo và tạo D3-01-Bao-cao-kiem-thu.docx. Đã đối chiếu 76 dòng với kết quả chạy và xem 9 trang trong Word.
- Chạy từ gốc dự án bằng PowerShell.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1
git diff --check
git status --short
```

- Ứng dụng in tiêu đề. Kiểm thử đạt 76/76. Bản sao tạm biên dịch với -DNDEBUG và cố ý đặt sai kỳ vọng OP09 báo 75/76, vẫn chạy NV07 và trả mã 1. Đã dọn bản sao. Chưa kiểm thử menu, SQLite, chuẩn hóa dữ liệu, trùng mã hoặc công thức lương thực tế.

## 2026-12-29 — Chú thích Todo Tree cho D3-01

- Thêm 59 thẻ [x] D3-01 giải thích Employee, ValidationException, kiểu dữ liệu và kiểm thử. Lưu run.ps1 dưới dạng UTF-8 có BOM để Windows PowerShell đọc tiếng Việt. Giữ nguyên logic.
- Sandbox chặn ghi hai tệp thực thi. Chạy lại ngoài sandbox thành công, HRPay in tiêu đề và 76/76 ca đạt. Đã kiểm tra mẫu thẻ mặc định của Todo Tree, chưa xem trực tiếp cây trong VS Code.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1 | Select-Object -Last 2
git diff --check
git status --short
```

## 2026-12-30 — Kiểm thử D3-03

Đối chiếu HRPay_D3_Phan_cong_va_kiem_thu.docx. SalesEmployeeTest đạt 33/33, SalesInputTest đạt 16/16. S01 khớp 9.981.481 đ, S02–03 phân biệt thiếu doanh số và số 0, S05 giữ 5% khi nhập 101%. Dùng đối tượng mô phỏng, chưa kiểm tra tích hợp ứng dụng. Không sửa mã nguồn.

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Iinclude tests/employee/SalesEmployeeTest.cpp tests/doubles/CoreDoubles.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp -o build/SalesEmployeeTest.exe
if ($LASTEXITCODE -eq 0) { .\build\SalesEmployeeTest.exe }
g++ -std=c++17 -Iinclude tests/ui/SalesInputTest.cpp tests/doubles/SalesInputDoubles.cpp tests/doubles/CoreDoubles.cpp src/ui/SalesInput.cpp src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp -o build/SalesInputTest.exe
if ($LASTEXITCODE -eq 0) { .\build\SalesInputTest.exe }
```

## 2026-12-30 — Review và báo cáo D3-03

Đọc phân công D3-03, đối chiếu D1-07, D2 và yêu cầu OOP. Đã kiểm tra bố cục 3 trang review và 5 trang kiểm thử, 49 ID riêng trong 5 bảng. Word báo lỗi khi thoát sau khi lưu, cả hai tệp đọc lại được. Cần chốt cách tính khi thiếu giờ giữa D2-01 và D3. Chưa chạy tích hợp với lịch thật, SQLite hay bảng lương tháng.

Kiểm tra bổ sung đạt 33/33 với Employee và ValidationException thật. Tệp tạm build/Period03.cpp chỉ giữ phần lịch và hàm phụ từ CoreDoubles.cpp. Không cộng trùng kết quả.

```powershell
$core = Get-Content tests/doubles/CoreDoubles.cpp -Raw -Encoding UTF8
($core.Substring(0,$core.IndexOf("Employee::Employee")) -replace '(?s)ValidationException::ValidationException.*?PayPeriod::PayPeriod','PayPeriod::PayPeriod')+"}" | Set-Content build/Period03.cpp -Encoding UTF8
g++ -std=c++17 -Iinclude tests/employee/SalesEmployeeTest.cpp build/Period03.cpp src/employee/Employee.cpp src/common/ValidationException.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp -o build/SalesPartial03.exe
if ($LASTEXITCODE -eq 0) { .\build\SalesPartial03.exe }
```
