# Nhật ký AI

## 2026-12-28 — Sửa lỗi khởi động

- Đối chiếu với các header vì chưa có thư mục D1 và D2. Dùng `hr::HRPaySystem` với đường dẫn dự kiến `data/local/hrpay.db`, chuyển phần in tên sang `hr::ConsoleMenu::run()` và cập nhật README.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy `.\build\hrpay.exe` và thấy đúng dòng `HRPay - Human Resource & Payroll Management`.
- Đã kiểm tra `git diff --check` và `git status --short`. Chưa có kiểm thử riêng trong tests. Chưa kiểm tra lưu dữ liệu hay menu tương tác vì hiện chỉ có khung khởi động.

## 2026-12-29 — D3-02 PayPeriod (Huy)

- Công cụ: Claude. AI viết `src/attendance/PayPeriod.cpp`, `tests/attendance/test_payperiod.cpp` và bản tạm `tests/doubles/ValidationException.cpp` theo header có sẵn cùng tài liệu D2, D3.
- AI chạy 15 ca kiểm thử bằng g++ 13.3 trên Linux, tất cả PASS. Đối chiếu giờ chuẩn với lịch của Python từ 01/1000 đến 12/2025, khớp cả 12.312 tháng. Lệnh chạy ghi ở đầu tệp test.
- Chưa kiểm tra: chạy trên máy của Huy và trên Windows. `build.ps1` báo lỗi liên kết cho đến khi có `src/common/ValidationException.cpp` (D3-01).
- Huy xác nhận dùng giờ chuẩn theo lịch (12/2026 là 216), không dùng 176 giờ cố định.
- Phần Huy tự kiểm tra, sửa lại: chưa ghi.

## 2026-12-29 — D3-02, D3-04, D3-07, D3-11 (Huy)

- Công cụ: Claude. AI viết `WorkDate`, `AttendanceRecord`, `AttendanceManager`, `PartTimeEmployee`, `AttendanceMenu.cpp` và phần điều hướng trong `ConsoleMenu.cpp`. Không sửa header hay tệp của thành viên khác.
- AI viết các tệp test, `tests/check.h`, `tests/run-huy.sh` và bản tạm trong `tests/doubles/` cho phần đồng đội chưa có trên main.
- Lệnh: `bash tests/run-huy.sh`. Kết quả trên Linux: 81 ca PASS bằng g++ và bằng clang++, không có cảnh báo.
- Đã chạy lại 81 ca với `ValidationException`, `Employee` (nhánh D3-01, D3-09) và `SalaryInput` (nhánh feat/tinh-luong-sale) thật, có AddressSanitizer, đều PASS.
- Chưa kiểm tra: máy Mac của Huy, Windows, `EmployeeManager`, `InputNormalizer`, `HRPaySystem` và SQLite thật. `build.ps1` chưa liên kết được cho đến khi đủ màn hình và lớp của các thành viên.
- Phần Huy tự kiểm tra, sửa lại: chưa ghi.

## 2026-12-30 — Huy, D3-07 và D3-04

- Codex sửa AttendanceManager::restore để phát hiện trùng bằng tập cặp mã và ngày. Thêm 5 phép kiểm tra trong test_attendance.cpp về giữ nguyên sổ khi nạp lỗi và tính lương theo công thực tế sau sửa, xóa, ghi lại và nạp lại.
- macOS, C++17, `bash tests/run-huy.sh` đạt 86/86. Kết quả trong results/huy.csv. Dùng 6 bản tạm ở tests/doubles và Image trong bộ nhớ. Chưa kiểm tra SQLite thật, Windows và bản ghép nhóm.
- Huy tự duyệt và review của nhóm còn chờ.

## 2026-12-30 — Kiểm thử lại theo D1, D2 và phân công D3 của Huy

- Codex bổ sung kịch bản A03/A05 đúng 8 giờ, kiểm tra NG5, ba thao tác bị khóa MA5 và lịch sử sau nghỉ việc.
- macOS arm64, bash tests/run-huy.sh đạt 91/91 với các lớp giả trong tests/doubles. Xem results/huy.csv và results/huy-test.log.
- Máy thiếu PowerShell. Chạy g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude $(find src -name '*.cpp') -o build/hrpay-retest bị lỗi liên kết do thiếu các hàm của ConsoleMenu, HRPaySystem và các lớp phụ thuộc. Chưa chạy bản ghép, hồ sơ thật, SQLite thật hay Windows.

## 2026-12-30 — Review D3-02 của Huy trên Windows

- Đối chiếu D1-07, D2 C12–C13 và phân công D3 trong thư mục Tài liệu cạnh repo với b8ad086. Thêm tests/run-d302.ps1, tests/attendance/test_calendar.cpp và hai báo cáo Word D3-02. Giữ nguyên src và include.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` bằng g++ 16.2 C++17. Đạt 11/11 WorkDate, 15/15 PayPeriod, 7/7 bổ sung, gồm đối chiếu 4.800 tháng. Dùng tests/doubles/ValidationException.cpp.
- Đối chiếu YC2 và YC3 từ build/d302 bằng `g++ -std=c++17 -Wall -Wextra -Wpedantic -I../../include -c @files` với các .cpp trong src/attendance, src/employee, src/ui, src/storage và tests/doubles. Với $t lần lượt là attendance/test_attendance, employee/test_parttime, ui/test_menu, chạy `g++ -std=c++17 -I../../include "../../tests/$t.cpp" *.o -o check.exe` rồi `.\check.exe` sau khi biên dịch thành công. Cả ba bộ đạt.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` lỗi liên kết do thiếu định nghĩa, gồm EmployeeManager::get và ValidationException. Không chạy hrpay.exe. Chưa kiểm chứng bản ghép, SQLite thật hoặc đa hình đủ ba loại. Chờ Minh Luân review.

## 2026-12-30 — Cải thiện mã D3-02 sau review

- Tách CalendarUtils dùng chung cho lịch, định dạng và đọc ngày hệ thống có kiểm tra lỗi. So sánh ngày và kỳ theo thứ tự năm, tháng, ngày. Giữ nguyên mã lỗi và quy tắc tính giờ. Chuẩn hóa header, đặt tên hằng số và tham số, tính số ngày một lần trước vòng lặp. Dùng tests/check.h trong test_payperiod và cập nhật hai script.
- Windows C++17, `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` đạt 33/33, gồm 4.800 tháng. MSYS2 `bash tests/run-huy.sh` đạt 98/98 với các lớp trong tests/doubles, đã bao gồm 33 ca trên.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` vẫn lỗi liên kết do thiếu định nghĩa EmployeeManager::get, ValidationException và các hàm khác. Không chạy hrpay.exe. Chưa mô phỏng lỗi đồng hồ hệ thống hoặc kiểm thử bản ghép thật. Hai báo cáo Word trước đó ghi kết quả trước khi sửa mã.

## 2026-12-30 — Xuất lại hai báo cáo Word D3-02 v2

- Chạy lại trên mã cục bộ sau khi sửa từ b8ad086. `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` đạt 33/33. MSYS2 `bash tests/run-huy.sh` đạt 98/98, gồm 33 ca trên. Có dùng tests/doubles.
- Đã đối chiếu CC01–CC09, YC1–YC3 và xem 5 trang của hai tệp v2 trong Microsoft Word. Giữ nguyên báo cáo cũ. `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` vẫn lỗi liên kết, chưa chạy hrpay.exe hay mô phỏng lỗi đồng hồ.


## 2026-12-30 — Cài đặt và kiểm thử D3-05, D3-06 (MR1) của Minh Luân

- Tạo nhánh `feature/D3-05-06-minhluan` từ `origin/main`, cài đặt 3 tệp nguồn theo đúng hợp đồng trong `include/`: `src/common/InputNormalizer.cpp`, `src/employee/FullTimeEmployee.cpp`, `src/employee/EmployeeManager.cpp`. Không chỉnh sửa bất kỳ tệp header hay tệp của thành viên khác.
- Viết bộ kiểm thử `tests/employee/test_d3_05_06.cpp` chạy trực tiếp với mã nguồn thật trên `main` (`ValidationException`, `CalendarUtils`, `WorkDate`, `PayPeriod`, `SalaryInput`, `Employee`, `PartTimeEmployee`, `SalesEmployee`), không dùng mock.
- Lệnh đã chạy (Windows, g++ 16.2.0 C++17): `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src\common\ValidationException.cpp src\common\InputNormalizer.cpp src\attendance\CalendarUtils.cpp src\attendance\WorkDate.cpp src\attendance\PayPeriod.cpp src\payroll\SalaryInput.cpp src\employee\Employee.cpp src\employee\FullTimeEmployee.cpp src\employee\PartTimeEmployee.cpp src\employee\SalesEmployee.cpp src\employee\EmployeeManager.cpp tests\employee\test_d3_05_06.cpp -o build\test_d3_05_06.exe; if ($LASTEXITCODE -eq 0) { .\build\test_d3_05_06.exe }`. Kết quả: 0 lỗi, 0 cảnh báo, PASS 100% (`InputNormalizer`, `FullTimeEmployee F01-F08/E08`, `EmployeeManager CRUD + MR1 + restore safety`). Kết quả chi tiết ghi trong `results/minhluan.csv`.
- Phần chưa kiểm tra: `build.ps1` toàn hệ thống, `HRPaySystem` (`D3-10`) và `SQLiteDataStore` thật (`D3-08`) sẽ ghép ở nhánh `D3-10` sau khi nhóm hoàn tất các mô-đun còn lại.

## 2026-12-30 — Review D3-05 và D3-06 tại 84ec038

- Đối chiếu D1-07, D2-01 BR-04, D2-02/03 v2, hướng dẫn D2 C07/C15, F01–08, E01–08 và phân công D3 của Minh Luân. Giữ nguyên mã sản phẩm. Biên dịch riêng hai tệp kiểm thử rồi chạy sau khi từng lệnh thành công.

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/common/InputNormalizer.cpp src/attendance/CalendarUtils.cpp src/attendance/WorkDate.cpp src/attendance/PayPeriod.cpp src/payroll/SalaryInput.cpp src/employee/Employee.cpp src/employee/FullTimeEmployee.cpp src/employee/PartTimeEmployee.cpp src/employee/SalesEmployee.cpp src/employee/EmployeeManager.cpp tests/employee/test_d3_05_06.cpp -o build/review56.exe
if ($LASTEXITCODE -eq 0) { .\build\review56.exe }
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/common/InputNormalizer.cpp src/attendance/CalendarUtils.cpp src/attendance/WorkDate.cpp src/attendance/PayPeriod.cpp src/payroll/SalaryInput.cpp src/employee/Employee.cpp src/employee/FullTimeEmployee.cpp src/employee/PartTimeEmployee.cpp src/employee/SalesEmployee.cpp src/employee/EmployeeManager.cpp tests/employee/review_d3_05_06.cpp -o build/edges56.exe
if ($LASTEXITCODE -eq 0) { .\build\edges56.exe }
```

- Bộ gốc đạt 3 nhóm. Bộ bổ sung đạt 3/11 (E01, E03, E05). Sai E04 khi thêm, sửa, nạp ảnh có người khác CCCD dùng số của người đã nghỉ. MR1 khớp một phần mã. Tỷ lệ hoa hồng 4.999999999999 thành 5 khi dump/restore. Ba kiểm tra độ chặt định dạng thất bại vì nhận 8% cho giờ, 5h cho hoa hồng và 0x10 cho giờ.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` lỗi liên kết 11 hàm, gồm ConsoleMenu::employees() của D3-06. Thiếu EmployeeMenu.cpp. Chưa chạy hrpay.exe, các màn hình 1.1–1.3 hoặc SQLite. `bash tests/run-huy.sh` đạt 70 ca, test_parttime và test_menu dừng do tên mẫu có dấu. Thử riêng bản sao D3-04 từ main b6b3c87 trong build/compare56-84ec038 bằng git archive và g++ ghép với các .o của build/huy trừ HRPaySystem.o và PartTimeEmployee.o. Part-time 26/26, tích hợp 2/2, menu giả 13/13. Không thay đổi nhánh. git merge-tree dự báo xung đột AI-log.md.

## 2026-12-30 — Cập nhật D3-05 và D3-06 sau review

- Kiểm tra duy nhất theo CCCD và số điện thoại dùng chung cho thêm, sửa và nạp, kể cả thứ tự ngược. So mã chính xác, hạn chế khớp loại, bảo toàn độ chính xác hoa hồng, kiểm tra định dạng thập phân và đơn vị. Thêm EmployeeMenu 1.1–1.3 gọi HRPaySystem. Giữ quy tắc tên không dấu của D3-01, cho tìm tên có dấu. Không đổi công thức lương.
- Windows C++17, `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1` đạt 3 nhóm gốc và 20/20 kiểm tra bổ sung bằng lớp thật. 14/14 ca menu nhân viên và 13/13 ca điều hướng, chấm công đạt với HRPaySystem giả. Thêm `-Menu` đã thử tạo nhân viên Full-time, xem danh sách, quay lại và thoát. MSYS2 `bash tests/run-huy.sh` đạt 112/112, có trùng các ca UI. Đã ghi kết quả bổ sung vào results/minhluan.csv.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` chưa liên kết được. Hàm ConsoleMenu::employees đã có, menu mới gọi thêm 5 hàm chưa có ở D3-10. Còn 14 hàm HRPaySystem và ConsoleMenu::payroll của D3-09. Không chạy hrpay.exe. Cần kiểm thử SQLite, lịch sử doanh số và bảng lương với bản ghép. Chưa tích hợp các commit D3-04 từ main.

## 2026-12-30 — Kiểm tra main 005a3a7 sau khi ghép PR 46–48

- Windows C++17. `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` không liên kết được, thiếu 17 hàm thuộc EmployeeManager, ConsoleMenu, HRPaySystem và InputNormalizer. Xem build/merge-check.log. Không chạy hrpay.exe.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1` đạt 76/76 và `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` đạt 33/33 với mã thật.
- D3-03 đạt 33/33 ca tính lương với mã thật và 16/16 ca nhập doanh số với SalesInputDoubles. Chạy hai lệnh sau và chỉ chạy từng tệp exe sau khi biên dịch thành công.

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/employee/Employee.cpp src/attendance/CalendarUtils.cpp src/attendance/PayPeriod.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp tests/employee/SalesEmployeeTest.cpp -o build/merged-sales0.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/employee/Employee.cpp src/attendance/CalendarUtils.cpp src/attendance/PayPeriod.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp tests/ui/SalesInputTest.cpp src/ui/SalesInput.cpp tests/doubles/SalesInputDoubles.cpp src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp -o build/merged-sales1.exe
```

- MSYS2 `bash tests/run-huy.sh` đạt 70 ca rồi tổng kết lỗi. test_parttime và test_menu dừng vì tên mẫu có dấu bị Employee từ chối (HT3, README dòng 30). Thử trên hai bản sao trong build thay Bình An bằng Binh An. Dùng `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Itests/employee $test build/merge-HRPaySystem.cpp @objs -o build/merge-probe.exe` với các .o của build/huy trừ HRPaySystem.o và $test lần lượt là build/merge-test_parttime.cpp, tests/ui/test_menu.cpp, src/main.cpp. Hai bộ đạt 15/15 và 13/13. Menu dùng lớp giả mở và thoát với 0. Chưa chạy ứng dụng thật hoặc SQLite. Giữ nguyên src và tests.

## 2026-12-30 — D3-04 PartTimeEmployee trên nền 005a3a7

- Đối chiếu D1-07, D2-02, D2-03 v2 mục 7–10 và phân công D3 của Huy. Hoàn thiện lớp có sẵn, kiểm tra đơn giá trước khi khởi tạo, giữ nguyên cấu hình nếu sửa sai, báo E_PAY_RANGE khi kết quả nhân không hữu hạn. Giữ cách tính theo giờ thực và trả double chưa làm tròn. Sửa tên giả Binh An theo README trong test và HRPaySystem giả.
- Windows, C++17, `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d304.ps1` đạt 26/26 ca đơn vị và 2/2 ca tích hợp với mã thật. Ghi vào results/huy.csv, chờ Thiên review. YC1 kiểm tra và bảo vệ cấu hình, YC2 ghép AttendanceRecord với WorkDate và SalaryInput, YC3 tính qua Employee cho Part-time và Sales.
- MSYS2 `bash tests/run-huy.sh` đạt 109/109, bao gồm 26 ca đơn vị D3-04. Bộ này dùng bản thay thế EmployeeManager, InputNormalizer và HRPaySystem.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` vẫn lỗi liên kết 17 hàm thuộc EmployeeManager, InputNormalizer, HRPaySystem và ConsoleMenu như trước. Không chạy hrpay.exe. Chưa kiểm tra Full-time, làm tròn và giới hạn lưu Money ở PayrollManager, SQLite hoặc bản ghép thật.

## 2026-12-30 — Báo cáo Word D3-02 v3

- Đối chiếu D1-07, D2-02 và phân công D3 với mã D3-02 tại 005a3a7. Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` đạt 33/33 ca với ValidationException thật, gồm đối chiếu 4.800 tháng.
- Đã kiểm tra 5 trang của hai báo cáo v3 trong Word và cấu trúc bảng sáu cột. Giữ bản v2. Chưa mô phỏng lỗi đồng hồ, chưa chạy lại bản ghép HRPay trong lần xuất báo cáo này.

## 2026-12-30 — Xuất báo cáo D3-04

- Tạo hai file Word review và kiểm thử D3-04 dựa trên lần chạy tests/run-d304.ps1 đã ghi trên (26 ca đơn vị, 2 ca tích hợp). Đã kiểm tra 5 trang trong Word. Chưa kiểm tra làm tròn tại PayrollManager hay bản ghép đầy đủ.

## 2026-12-30 — Kiểm tra main b6b3c87 sau khi ghép D3-01 đến D3-04

- Windows C++17. `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` lỗi liên kết. So sánh build/main49-build.log với build/merge-check.log của 005a3a7 cho cùng 17 tên hàm thiếu. HRPaySystem thiếu 9, InputNormalizer thiếu 5, ConsoleMenu thiếu 2 và EmployeeManager thiếu 1. Chưa chạy hrpay.exe, SQLite hoặc bảng lương thật.
- Dùng `powershell -NoProfile -ExecutionPolicy Bypass -File` lần lượt với tests/employee/run.ps1 (76/76), tests/run-d302.ps1 (33/33), tests/run-d304.ps1 (28/28, gồm 2 ca tích hợp). D3-03 đạt 33/33 với SalesEmployee và 16/16 với SalesInputDoubles. Tổng bốn phần 186/186. Biên dịch D3-03 rồi chạy từng tệp mới khi thành công.

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/employee/Employee.cpp src/attendance/CalendarUtils.cpp src/attendance/PayPeriod.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp tests/employee/SalesEmployeeTest.cpp -o build/main49-sales0.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/common/ValidationException.cpp src/employee/Employee.cpp src/attendance/CalendarUtils.cpp src/attendance/PayPeriod.cpp src/employee/SalesEmployee.cpp src/payroll/SalaryInput.cpp tests/ui/SalesInputTest.cpp src/ui/SalesInput.cpp tests/doubles/SalesInputDoubles.cpp src/HRPaySystem.cpp src/storage/SQLiteDataStore.cpp -o build/main49-sales1.exe
```

- MSYS2 `bash tests/run-huy.sh` đạt 109/109, có trùng ca D3-02 và D3-04 nên không cộng dồn. Không còn lỗi HT3 ở test_parttime và test_menu. Dùng `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp @objs -o build/main49-menu.exe` với các .o vừa tạo ở build/huy. Menu dùng HRPaySystem, EmployeeManager và InputNormalizer giả ghi 7,5 giờ cho NV001, tổng hợp đúng 7,5 giờ tháng 12/2026 và thoát bình thường.

## 2026-12-31 — Kiểm thử sau PR #50

- Mã trong src, include, tests và build.ps1 trên main cục bộ khớp origin/main f80a5b8. Git còn xung đột ở AI-log.md. Chỉ ghi thêm mục này sau vùng xung đột, không stage hoặc kết thúc merge.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thiếu 14 hàm HRPaySystem và ConsoleMenu::payroll như trước khi ghép. Chưa chạy hrpay.exe hoặc kiểm tra SQLite và bảng lương thật.
- Chạy PowerShell với -File tests/run-d302.ps1 (33/33), tests/run-d304.ps1 (15 + 2) và tests/run-d30506.ps1 (3 nhóm gốc, 20 ca bổ sung, 14 ca menu nhân viên, 13 ca điều hướng đều đạt). D3-01 biên dịch EmployeeTest.cpp với Employee.cpp và ValidationException.cpp đạt 76/76. D3-03 dùng hai lệnh g++ ở mục PR 46–48 với tên đầu ra pr50-sales0.exe và pr50-sales1.exe đạt 33 và 16 ca, phần nhập dùng SalesInputDoubles.
- Dùng `git show b6b3c87:tests/employee/test_parttime.cpp` lấy bản cũ vào build và biên dịch với cùng nguồn D3-04, 26/26 đạt. Test trên PR #50 chỉ còn 15 ca đơn vị. Dùng `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude $source @objs tests/doubles/HRPaySystem.cpp -o $exe` với các .o mới trong build/d30506 cho tests/attendance/test_attendance.cpp (37/37) và src/main.cpp. Menu giả tạo NV010 và ghi, tổng hợp đúng 7,5 giờ tháng 12/2026. Xem build/pr50-menu.log.

## 2026-12-31 — Hợp nhất nhật ký sau PR #50

- Đã đối chiếu và giữ nội dung của cả hai nhánh cùng kết quả kiểm thử sau PR #50. Đã loại bỏ các dấu xung đột. Chỉ sửa nhật ký, không thay đổi mã nguồn hay chạy lại chương trình.


## 2026-12-31 — D3-07 quản lý chấm công

- Đối chiếu mục 2.1–2.3 với phân công và thiết kế. Hoàn thiện mã có sẵn trên nhánh feature/D3-07-quan-ly-cham-cong. Lịch sử và tổng giờ dùng chung bộ lọc theo nhân viên, tháng và năm, bỏ qua dòng xóa mềm. Menu cho chọn STT hoặc ngày, kiểm tra giờ trước khi xác nhận sửa và hiển thị tổng giờ toàn danh sách.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1` đạt 42/42 kiểm tra nghiệp vụ với mã thật và 16/16 kiểm tra giao diện với HRPaySystem trong bộ nhớ. Đã ghi 58 kết quả vào results/huy.csv.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1` đạt 33/33, gồm NG4 và NM3.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1 -Menu` ghi 8 giờ cho NV001 ngày 01/12/2026, ghi thêm 4 giờ cùng ngày báo NG5, NV001 vẫn có 8 giờ. Tổng 16 giờ gồm 8 giờ của NV003 đã nghỉ.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` chưa liên kết được do thiếu 14 hàm HRPaySystem và ConsoleMenu::payroll. Chưa chạy hrpay.exe hoặc xác minh lưu SQLite và cập nhật bảng lương thật.
