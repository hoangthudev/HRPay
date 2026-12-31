# HRPay

HRPay là đồ án C++17 về quản lý nhân viên, chấm công và tính lương theo tháng. Bản ghép hỗ trợ quản lý hồ sơ, chấm công, tính lương và xuất báo cáo CSV. Dữ liệu được lưu tự động trong SQLite.

## Bản tổng hợp D3-12

- [Kịch bản demo 5 phút](docs/D5-demo/README.md) dùng 5 hồ sơ giả trong phiên riêng, tách khỏi dữ liệu làm việc.
- [Đối chiếu YC1–YC3 và rubric](docs/D4-testing/D3-12/D3-12-Test.md) kèm kết quả từng bộ, [nhật ký AI](docs/D4-testing/AI-log.md) và [D1, D2, D4 bản nộp](docs/D3-12/).
- Chạy từng lệnh dưới đây tùy mục đích. Lệnh đầu mở demo, lệnh thứ hai tự so CSV, lệnh cuối biên dịch và chạy tất cả bộ kiểm thử.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1 -Check
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-all.ps1
```

## Chạy trên Windows

Cài g++ hỗ trợ C++17, thêm thư mục chứa g++ vào `PATH` và mở PowerShell ở thư mục gốc HRPay. Kiểm tra bằng `g++ --version`.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

Chạy từ thư mục gốc. Ứng dụng nạp `data/local/hrpay.db` khi mở. Lần đầu danh sách trống. Trong TUI, nhấn F2 để thêm nhân viên, sau đó chọn 2 và nhấn F2 để ghi công.

## D3-11 — Giao diện TUI

Chạy `.\build\hrpay.exe` trực tiếp trong Windows Terminal hoặc PowerShell có console tương tác. Giao diện dùng Windows Console API, không cần cài thêm thư viện. Cửa sổ tối thiểu 80 cột × 24 dòng, nên dùng 110 × 30 để đọc các mức lương dài.

| Màn hình | Thao tác chính |
| --- | --- |
| 0 Tổng quan | Xem số người đang làm, số người có công, tổng giờ và quỹ lương của kỳ |
| 1 Nhân viên | F2 thêm, F3 tìm theo mã, tên hoặc loại, Enter xem chi tiết, F4 sửa, Del xóa hoặc cho nghỉ |
| 2 Chấm công | F2 ghi công, Enter mở lịch sử của người đang chọn, F4 sửa giờ, Del xóa mềm |
| 3 Tính lương | F6 tính cá nhân, F7 lập bảng cho toàn kỳ, kể cả khi danh sách đang lọc |
| 4 Báo cáo | Enter xem dòng đã chọn, F7 lập lại, F8 xuất vào `exports/BangLuong_MM_YYYY.csv` |

- Nhấn 0–4 để mở thẳng màn hình. Tab đổi giữa thanh bên và bảng. Dùng ↑ ↓, PgUp/PgDn, Home/End hoặc chuột để chọn dòng. Bấm nút hành động để thực hiện. Esc quay lại, bỏ lọc hoặc mở xác nhận thoát từ thanh bên.
- F5 đổi kỳ theo MM/YYYY. Giờ công được ghi theo ngày nhập. F9 nạp lại SQLite, hữu ích khi nhận `E_CONFLICT`.
- Trong biểu mẫu, dùng Tab, Shift+Tab hoặc Enter để chuyển ô. Dùng ← → để đổi loại hoặc di chuyển con trỏ, Ctrl+U xóa nội dung ô. Khi nút Lưu được chọn, nhấn Enter để gửi. Esc hủy. Xóa, thoát và ghi đè CSV mặc định chọn Hủy.
- Khi nhập doanh số, giữ giá trị cũ hoặc nhập 0 nếu không có. Xem cảnh báo trên đầu màn hình trước khi xuất bảng cũ.
- Dùng `.\build\hrpay.exe --line` để chạy menu nhập số. Chế độ này cũng được dùng khi chuyển hướng đầu vào hoặc đầu ra, khi không mở được console Windows và trên nền tảng khác. Hai chế độ dùng chung HRPaySystem và dữ liệu.

Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d311.ps1`. [TuiTest.cpp](tests/ui/TuiTest.cpp) mô phỏng sự kiện phím, chuột và kiểm tra khung hình cùng dữ liệu thật của các lớp trong src trên SQLite thử. Kết quả nằm tại `build/d311/results.md`.

### Tính lương và xuất báo cáo D3-09 trong chế độ --line

Chọn **3. Lương** và nhập kỳ theo dạng `MM/YYYY`.

- **3.1** tính riêng một mã. Với Sales, nhập 0 nếu không có doanh số, Enter để giữ số đã lưu hoặc H để hủy.
- **3.2** lập bảng cho người có công, kể cả người đã nghỉ. Tính lại dùng cấu hình hiện hành. Khi kỳ không có công hoặc có lỗi, hệ thống giữ bảng cũ.
- **3.3** xem bảng đã lập và tổng quỹ. Thay đổi giờ, doanh số hoặc mức lương liên quan sẽ bật cảnh báo. Chạy lại 3.2 để cập nhật.
- **3.4** xuất bản chụp đã lập vào `exports/BangLuong_MM_YYYY.csv`. Xác nhận Y khi ghi đè. Cột `CanTinhLai` bằng 1 nếu nguồn đã thay đổi.

Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d309.ps1` để thử với SQLite riêng. Xem kết quả tại `build/d309/results.md`.

### Thử một lượt chấm công với bản D3-07

Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1 -Menu` để dùng [hệ thống thay thế](tests/doubles/HRPaySystem.cpp). Bản này có dữ liệu giả trong bộ nhớ, mất dữ liệu khi thoát và chỉ có thông báo tạm ở mục 3.

1. Chọn **1 → 1.2** để xem NV001, NV002 đang làm việc và NV003 đã nghỉ. Nhấn `0` để về menu chính.
2. Chọn **2 → 2.3**, nhập `12/2026`. Ban đầu NV003 có 8 giờ, tổng của 3 người là 8 giờ.
3. Chọn **2.1**, nhập lần lượt `NV001`, `01/12/2026` và `7,5`. Vào **2.3** xem lại kỳ đó. Tổng mới là 15,5 giờ.
4. Chọn **2.2** để xem lịch sử, sửa hoặc xóa mềm theo số thứ tự hay ngày. Chỉ dòng còn hiệu lực được cộng vào tổng. Hồ sơ đã nghỉ chỉ được xem.
5. Nhấn `0` để về menu chính, nhấn `0` lần nữa để thoát.

### Quản lý nhân viên trong chế độ --line

- **1.1** tạo hồ sơ. Chọn loại trước khi nhập các trường lương. Họ tên cần ít nhất hai từ, chỉ có chữ A–Z, a–z và dấu cách. Ví dụ `Do My An` hợp lệ, `Đỗ Mỹ An` bị `Employee` từ chối với mã `HT3`.
- **1.2** liệt kê theo mã, kèm loại, trạng thái, cấu hình lương và số lượng.
- **1.3** tìm chính xác mã, tìm một phần tên có hoặc không dấu, hoặc tìm theo loại. Chọn một mã trong kết quả. Nhấn `S` để sửa, Enter để giữ trường cũ, `H` để hủy khi nhập.
- Nhấn `X` rồi xác nhận bằng `Y` để xóa hoặc chuyển nghỉ việc. Ứng dụng giữ hồ sơ ở trạng thái đã nghỉ nếu từng có công (kể cả công đã xóa mềm), doanh số hoặc kết quả lương. Khi tái tuyển, tạo mã mới để tách lịch sử.

## Kiểm thử D3-01

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\employee\run.ps1
```

Script biên dịch [EmployeeTest.cpp](tests/employee/EmployeeTest.cpp), in kết quả và lưu bảng UTF-8 tại `build/employee-results.md`. Mở bằng `Ctrl+Shift+V` trong VS Code để xem bảng. Khi gặp `FAIL`, tra ID và so sánh kết quả mong đợi với thực tế.

## Kiểm thử D3-02 đến D3-07

Chọn lệnh tương ứng trong PowerShell. Bỏ `-Menu` khi chạy kiểm thử tự động.

```powershell
# D3-02 · WorkDate, PayPeriod và lịch
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d302.ps1

# D3-04 · Part-time và tính lương qua Employee
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d304.ps1

# D3-05 và D3-06 · Chuẩn hóa, Full-time, quản lý nhân viên và giao diện
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1

# D3-07 · Bản ghi công, sổ công và giao diện
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1
```

### Kiểm thử D3-03

Chạy cả khối dưới đây để biên dịch và chạy lần lượt hai bộ thử. Phần nhập doanh số dùng [SalesInputDoubles.cpp](tests/doubles/SalesInputDoubles.cpp).

```powershell
New-Item -ItemType Directory -Force build/d303 | Out-Null
$common = @('-std=c++17','-Wall','-Wextra','-Wpedantic','-Iinclude','src/common/ValidationException.cpp','src/employee/Employee.cpp','src/attendance/CalendarUtils.cpp','src/attendance/PayPeriod.cpp','src/employee/SalesEmployee.cpp','src/payroll/SalaryInput.cpp')
g++ @common tests/employee/SalesEmployeeTest.cpp -o build/d303/sales.exe
if ($LASTEXITCODE) { throw 'Build SalesEmployeeTest' }
.\build\d303\sales.exe
if ($LASTEXITCODE) { throw 'SalesEmployeeTest' }
g++ @common tests/ui/SalesInputTest.cpp src/ui/SalesInput.cpp tests/doubles/SalesInputDoubles.cpp src/storage/SQLiteDataStore.cpp -o build/d303/input.exe
if ($LASTEXITCODE) { throw 'Build SalesInputTest' }
.\build\d303\input.exe
if ($LASTEXITCODE) { throw 'SalesInputTest' }
```

<a id="quy-tắc-tính-lương-cần-đối-chiếu"></a>

### Quy tắc tính lương đã thống nhất

| Loại | Cách tính trong mã hiện tại |
| --- | --- |
| Sales | Khi có công và đã nhập doanh số, hưởng đủ lương cơ bản cộng doanh số × tỷ lệ hoa hồng / 100 theo BR-03. Nhập 0 nếu không có doanh số. |
| Part-time | Đơn giá × toàn bộ giờ thực tế, kể cả giờ lẻ và giờ vượt chuẩn. Giữ phần lẻ của tiền công khi trả kết quả. |
| Full-time | (Lương cơ bản + phụ cấp) × min(1, giờ thực tế / giờ chuẩn của kỳ). |

**Giờ chuẩn Full-time** bằng số ngày trong tháng trừ các Chủ nhật, nhân 8 giờ. Tỷ lệ tối đa là 1 và áp dụng cho cả lương cơ bản lẫn phụ cấp. Ví dụ, tháng 02/2026 có 192 giờ chuẩn, tháng 12/2026 có 216 giờ chuẩn. Xem [các ca F01–F04](docs/D4-testing/D3-05/D3-05-Test.md).

## Kiểm thử D3-08

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d308.ps1
```

[StorageTest.cpp](tests/storage/StorageTest.cpp) tạo tệp SQLite riêng cho mỗi lần chạy trong `build/d308/` và in bảng kết quả vào `build/d308/results.md`. Bộ thử dùng dữ liệu giả, không truy cập `data/local/`. Windows dùng `winsqlite3.dll` từ System32. Trên Linux/macOS cần bộ phát triển SQLite và liên kết `-lsqlite3`.

- `PayrollRecord` giữ thông tin tại thời điểm tính, bao gồm đầu vào, cấu hình, số tiền đã làm tròn và phiên bản quy tắc.
- `SQLiteDataStore::save()` thay **toàn bộ** dữ liệu bằng một `Image` trong một giao dịch. Gom đủ các nhóm `employee`, `work`, `sales`, `month_sheet` và `result` trước khi lưu. Nhóm bị bỏ qua sẽ mất dữ liệu cũ nếu giao dịch thành công.
- `load()` đọc các nhóm trong cùng một giao dịch. HRPaySystem khôi phục nhân viên, công và lương vào các bộ quản lý tạm, rồi đổi dữ liệu đang dùng sau khi mọi bước thành công.

## D3-10 — Kết nối toàn bộ nghiệp vụ

[HRPaySystem](src/HRPaySystem.cpp) nạp hồ sơ trước, sau đó nạp công và lương. Mỗi lần sửa, hệ thống kiểm tra trên bản tạm, ghi đủ năm nhóm trong một giao dịch SQLite rồi mới thay dữ liệu trong bộ nhớ. Bảng tháng chưa có cảnh báo phải khớp với giờ công và cấu hình lương. Bảng đã cảnh báo giữ nguyên thông tin của lần lập gần nhất.

- Nếu gặp `E_CONFLICT`, một phiên khác đã thay đổi dữ liệu. Dùng F9 trong TUI hoặc mở lại HRPay, kiểm tra thay đổi mới nhất rồi nhập lại thao tác cần thiết. Chương trình không tự gộp hai phiên.
- Nếu gặp `E_STORAGE`, kiểm tra đường dẫn và kết nối đang giữ khóa. Khi nạp lỗi, giữ tệp gốc để kiểm tra và dùng bản sao lưu hợp lệ nếu cần phục hồi.

Chạy kiểm thử tích hợp từ thư mục gốc bằng PowerShell.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d310.ps1
```

[Bộ thử D3-10](tests/integration/HRPaySystemTest.cpp) dùng các lớp thật, tạo SQLite và CSV riêng cho mỗi lần chạy dưới `build/d310/`. Xem bảng sáu cột tại `build/d310/results.md`. Các ca dùng chung dữ liệu theo thứ tự trong từng kịch bản.

## Biên dịch toàn ứng dụng

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
if ($LASTEXITCODE -eq 0) { .\build\hrpay.exe }
```

[build.ps1](build.ps1) chỉ biên dịch các tệp `.cpp` trong `src/`. Nếu nạp SQLite thất bại, chương trình báo lỗi và dừng trước khi mở menu.

## Tổ chức mã nguồn

[src/main.cpp](src/main.cpp) tạo `hr::HRPaySystem`, truyền vào `hr::ConsoleMenu` rồi gọi `menu.runInteractive()` hoặc `menu.run()` với `--line`. Mỗi mô-đun có khai báo trong `include/` và cài đặt trong `src/`.

| Mô-đun | Trách nhiệm |
| --- | --- |
| `common` | Kiểu dùng chung, chuẩn hóa đầu vào và ngoại lệ |
| `employee` | Hồ sơ, lương từng loại và quản lý danh sách bằng `EmployeeManager` |
| `attendance` | Lịch, kỳ lương, bản ghi công và `AttendanceManager` |
| `payroll` | Đầu vào, cấu hình và bản chụp kết quả lương. PayrollManager lập bảng tháng và PayrollCsvExporter xuất CSV. |
| `storage` | Lưu và khôi phục dữ liệu SQLite, quản lý kết nối và giao dịch |
| `ui` | Menu, nhập và hiển thị dữ liệu, gọi `HRPaySystem` |

Trong `tests/`, kiểm thử mô-đun nằm trong thư mục cùng tên. `integration/` chứa kiểm thử tích hợp, `doubles/` chứa các lớp thay thế và `data/` dành cho dữ liệu thử.

Chỉ chia sẻ dữ liệu giả trong `data/samples/`. Git bỏ qua dữ liệu riêng trong `data/local/`, kết quả biên dịch trong `build/` và tệp xuất trong `exports/`. Các kết quả kiểm thử cũ từ `results/` nằm trong [kho lưu trữ D4](docs/D4-testing/archive/).

## Tài liệu

Đối chiếu yêu cầu D1 trong `docs/D1-requirements/` khi có tài liệu và [thiết kế D2](docs/D2-design/). Mỗi phần D3 có một thư mục trong [D4 – Kiểm thử](docs/D4-testing/). Các bảng ghi kết quả của từng lần chạy. Một số bộ dùng chung phép kiểm tra giao diện nên không cộng dồn để tính số ca duy nhất.

| Phần | Phạm vi | Kiểm thử (.md) | Báo cáo (.docx) | Review (.docx) |
| --- | --- | --- | --- | --- |
| D3-01 | Hồ sơ và lớp cơ sở `Employee` | [Bảng test](docs/D4-testing/D3-01/D3-01-Test.md) | [Báo cáo](docs/D4-testing/D3-01/D3-01-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-01/D3-01-Review.docx) |
| D3-02 | Ngày công, kỳ lương và lịch | [Bảng test](docs/D4-testing/D3-02/D3-02-Test.md) | [Báo cáo](docs/D4-testing/D3-02/D3-02-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-02/D3-02-Review.docx) |
| D3-03 | Lương Sales và nhập doanh số | [Bảng test](docs/D4-testing/D3-03/D3-03-Test.md) | [Báo cáo](docs/D4-testing/D3-03/D3-03-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-03/D3-03-Review.docx) |
| D3-04 | Lương Part-time và kiểm thử tích hợp | [Bảng test](docs/D4-testing/D3-04/D3-04-Test.md) | [Báo cáo](docs/D4-testing/D3-04/D3-04-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-04/D3-04-Review.docx) |
| D3-05 | Chuẩn hóa dữ liệu và lương Full-time | [Bảng test](docs/D4-testing/D3-05/D3-05-Test.md) | [Báo cáo](docs/D4-testing/D3-05/D3-05-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-05/D3-05-Review.docx) |
| D3-06 | Quản lý nhân viên và menu 1 | [Bảng test](docs/D4-testing/D3-06/D3-06-Test.md) | [Báo cáo](docs/D4-testing/D3-06/D3-06-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-06/D3-06-Review.docx) |
| D3-07 | Chấm công và menu 2 | [Bảng test](docs/D4-testing/D3-07/D3-07-Test.md) | [Báo cáo](docs/D4-testing/D3-07/D3-07-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-07/D3-07-Review.docx) |
| D3-08 | Bản ghi lương và lưu trữ SQLite | [Bảng test](docs/D4-testing/D3-08/D3-08-Test.md) | [Báo cáo](docs/D4-testing/D3-08/D3-08-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-08/D3-08-Review.docx) |
| D3-09 | Tính lương và xuất CSV | [Bảng test](docs/D4-testing/D3-09/D3-09-Test.md) | [Báo cáo](docs/D4-testing/D3-09/D3-09-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-09/D3-09-Review.docx) |
| D3-10 | Kết nối toàn bộ nghiệp vụ | [Bảng test](docs/D4-testing/D3-10/D3-10-Test.md) | [Báo cáo](docs/D4-testing/D3-10/D3-10-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-10/D3-10-Review.docx) |
| D3-11 | Giao diện TUI | [Bảng test](docs/D4-testing/D3-11/D3-11-Test.md) | [Báo cáo](docs/D4-testing/D3-11/D3-11-Bao-cao-kiem-thu.docx) | [Review](docs/D4-testing/D3-11/D3-11-Review.docx) |

[Hướng dẫn demo D5](docs/D5-demo/README.md) trình bày luồng tích hợp từ hồ sơ đến CSV.

## Làm việc nhóm

1. Đọc [quy ước phát triển](AGENTS.md) và kiểm tra `git status --short --branch`. Giữ nguyên thay đổi của thành viên khác.
2. Khi bắt đầu việc mới từ nhánh `main` sạch, cập nhật bằng `git pull --ff-only` rồi tạo nhánh, ví dụ `git switch -c feature/attendance`.
3. Biên dịch, chạy kiểm thử liên quan, cập nhật tài liệu và kiểm tra `git diff --check`, `git status --short` trước khi commit.
4. Đẩy nhánh bằng `git push -u origin HEAD`, mở Pull Request vào `main` và nhờ một thành viên xem lại.
