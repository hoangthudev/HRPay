# Nhật ký AI của HRPay

## 31/12/2026 • D3-08 • Lưu trữ và khôi phục dữ liệu

- Nhánh `feature/D3-08-luu-tru-va-khoi-phuc-du-lieu` từ 82dad2b. Đã triển khai PayrollRecord, SQLiteDataStore, kết nối WinSQLite3, giao dịch thay toàn bộ Image và hoàn tác khi có lỗi. Đã cập nhật README, thêm kiểm thử tự động và tài liệu trong [D3-08](D3-08/).
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d308.ps1` đạt 42/42 trên Windows, g++ 16.2.0, C++17. Thử trên tệp riêng dưới build/d308, gồm hai kết nối đọc ghi, khóa ghi, phiên bản không hỗ trợ, trùng khóa, thiếu cột và khôi phục sau lỗi.
- Chạy hai lệnh g++ và hai tệp thực thi theo mục [D3-03 trong README](../../README.md#kiểm-thử-d3-03), đạt 35/35 và 16/16. Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1` và `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d307.ps1`, cả hai thành công.
- Thử ghép riêng mã PayrollManager và PayrollImage từ 9c479a0 trong build/d308/compat với mã D3-08. Lập bảng Sales, tính lại cá nhân với doanh số 0, ghi SQLite rồi nạp lại ba Manager. Image trùng khớp, tổng tháng 10.500.000 đồng, cờ stale bật. Không gộp mã D3-09 vào nhánh này.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` lỗi liên kết do chưa có ConsoleMenu::payroll và các phương thức HRPaySystem thuộc D3-09, D3-10. Không chạy hrpay.exe cũ. Chưa kiểm tra menu chính lưu tự động, mất điện đột ngột, Linux hoặc macOS.
- Kiểm tra `git diff --check`, `git status --short` và bố cục hai tệp Word. Không sử dụng dữ liệu nhân viên thật.

## 31/12/2026 — D3-09, quản lý tính lương và xuất báo cáo

- Đối chiếu README, D2-01 đến D2-03, D3-08 và mã nguồn. Không có thư mục D1 trong bản làm việc. Tận dụng phần quản lý lương, menu và CSV của 9c479a0, giữ công thức Full-time hiện hành. Kỳ không có công báo E_PAY_EMPTY và giữ bảng cũ.
- Ghép 3.1–3.4 với HRPaySystem, khởi động có nạp SQLite, lưu năm nhóm trong giao dịch, khôi phục bản chụp và cảnh báo. Điều chỉnh lớp thay thế cho bộ thử riêng. Bổ sung README, bảng kiểm thử sáu cột, báo cáo và review trong D3-09.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công. Chạy hrpay.exe hai phiên trong thư mục thử dưới build/d309, tạo hồ sơ giả, ghi 7,5 giờ, lập tháng, khởi động lại, xem và xuất CSV cùng tổng 262.508 đồng. Không dùng dữ liệu riêng.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d309.ps1` đạt 33/33 với lớp thật, SQLite trên đĩa và menu qua luồng nhập xuất mô phỏng. Xem D3-09/D3-09-Test.md. Đã kiểm tra 2 trang báo cáo và 3 trang review bằng Word.
- Chạy PowerShell với cùng tham số trên tests/employee/run.ps1 (76/76 sau khi cấp quyền ghi kết quả), tests/run-d302.ps1, run-d304.ps1, run-d30506.ps1, run-d307.ps1 và run-d308.ps1 (42/42), đều đạt. Hai lệnh g++ và tệp chạy D3-03 theo README đạt 35/35 và 16/16. D3-03 dùng SalesInputDoubles khi thử giao diện, menu D3-05 đến D3-07 dùng HRPaySystem trong bộ nhớ. Không cộng dồn phép thử chung.
- Kiểm tra `git diff --check` và `git status --short`. Chưa thử mất điện, nhiều tiến trình ghi đồng thời, Excel, Linux hoặc macOS. Nhóm đã xác nhận BR-01 và BR-02 trong lần cập nhật bên dưới.

### 31/12/2026 — Chốt quy tắc Full-time

- Lương = (lương cơ bản + phụ cấp) × min(1, giờ thực tế / giờ chuẩn tháng). Giờ chuẩn bằng 8 × số ngày khác Chủ nhật. Mã tính đã đúng, giữ nguyên. Đồng bộ README, D2-01 đến D2-03, tài liệu D3-02, D3-05 và D3-09. Đã kiểm tra bố cục tám tệp Word.
- Chạy lại `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d30506.ps1` thành công. F04 cùng 192 giờ ở tháng 2 và tháng 12/2026 cho 9.000.000 và 8.000.000 đồng. Phần kiểm tra công thức dùng lớp thật, phần menu dùng hệ thống trong bộ nhớ.
- Chạy lại `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d309.ps1` đạt 33/33 trên SQLite thử. B03 cùng 8 giờ được 90.000 và 80.000 đồng. F04 và B03 thay ca cũ, không cộng thêm số ca. Không kiểm tra lại các bộ không liên quan.

## 31/12/2026 — D3-10, kết nối toàn bộ nghiệp vụ

- Đối chiếu README, D2-01 đến D2-03 và tài liệu D3-08, D3-09. Không có D1 trong thư mục làm việc. Giữ công thức lương đã chốt. HRPaySystem dùng chung update cho các lệnh ghi, kiểm tra bảng tháng với nguồn khi nạp và đối chiếu dữ liệu trong giao dịch ghi để chặn phiên cũ ghi đè.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công, sau đó chạy hrpay.exe hai lần trong thư mục riêng thuộc build/d310. Tạo Sales, ghi công, lập bảng, mở lại, xem và xuất CSV cùng tổng 7.050.000 đồng.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d310.ps1` hai lần đều đạt 34/34. Chỉ tính 34 ca. Dùng các lớp thật, dữ liệu giả, SQLite trên đĩa, hai phiên, khóa ghi, trigger gây lỗi và nhập menu mô phỏng. Đã kiểm tra bảng sáu cột và bố cục báo cáo 2 trang, review 3 trang trong D3-10.
- Chạy lại với cùng tham số PowerShell trên tests/run-d30506.ps1, tests/run-d307.ps1 (menu dùng hệ thống thay thế trong bộ nhớ), tests/run-d308.ps1 (42/42), tests/run-d309.ps1 (33/33). Biên dịch SalesInputTest theo README với đầu ra build/d310/input.exe, đạt 16/16 với SalesInputDoubles. Không cộng dồn các bộ thử.
- Đã chạy git diff --check và git status --short. Chưa đo thời gian so sánh toàn bộ Image với tệp lớn, chưa thử mất điện, tải ghi nhiều tiến trình liên tục hoặc hệ điều hành khác. Khi có E_CONFLICT cần nạp lại, chưa hỗ trợ tự gộp thay đổi.

## 31/12/2026 — D3-11, giao diện TUI

- Đọc README, thiết kế D2 và bảng D3-10. Không có thư mục D1 trong bản làm việc. Tạo giao diện Windows Console API trong ui, dùng HRPaySystem và InputNormalizer. Thêm thanh bên, thống kê, chọn kỳ, biểu mẫu, nút, chọn dòng, phân trang, hộp xác nhận và cảnh báo bảng cũ. Giữ chế độ --line và bản thử dùng lớp thay thế.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công. Thử hrpay.exe với đầu vào chuyển hướng và --line. Thử cả console Windows ẩn riêng trong build/d311, bấm Nhân viên, F2, nhập Part-time, lưu NV001 với đơn giá 35.000 rồi thoát. Lần đầu công cụ mô phỏng chỉ gửi sự kiện nhấn nên Windows gộp phím. Sau khi gửi cả nhấn và nhả phím, đọc lại bộ đệm đúng kết quả. Không truy cập dữ liệu riêng.
- `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d311.ps1` đạt 46/46 với sự kiện mô phỏng tại Screen, kiểm tra khung hình, SQLite thật và CSV trên dữ liệu giả. Bộ console ẩn được kiểm tra riêng. Bảng sáu cột và hai tài liệu Word (2 và 3 trang) lưu ở D3-11. Đã kiểm tra bố cục từng trang.
- Cùng lệnh PowerShell cho tests/run-d310.ps1 (34/34), run-d309.ps1 (33/33), run-d30506.ps1 và run-d307.ps1 đều đạt. Chạy thêm run-d307.ps1 -Menu với đầu vào 0, bản thử dùng HRPaySystem trong bộ nhớ vẫn thoát đúng. Không cộng dồn các phép thử chung.
- Chạy git diff --check và git status --short. Chưa kiểm tra nhiều terminal, bộ gõ tiếng Việt, chuột vật lý và hệ điều hành khác. Khi không có console Windows tương tác, dùng menu theo dòng.

## D3-12 · Tổng hợp và kiểm tra bản ghép · 31/12/2026

- Codex đọc đề Group_Project.pdf, D1, D2, phân công D3, các bảng D4 và mã nguồn. Theo mục 6.3, thay template tự viết trong phần điều phối, đọc số, liên kết SQLite và trợ giúp kiểm thử. Giữ nguyên công thức lương. Soát sai lệch ví dụ Sales cũ với BR-03 và ghi trong [bảng tổng hợp](D3-12/D3-12-Test.md).
- Tạo dữ liệu giả, demo.ps1, run-d303.ps1 và run-all.ps1. Dựng từ thư mục mới bằng PowerShell với -NoProfile -ExecutionPolicy Bypass -File tests/run-all.ps1. Bản ghép và 10 tập lệnh đều đạt. Các bộ D3-09, D3-10, D3-11 lần lượt đạt 33/33, 34/34, 46/46. Các bộ cũ có lớp thay thế và ca dùng chung, xem phạm vi trong bảng tổng hợp.
- Chạy demo.ps1 -Check -SkipBuild sau khi dựng thành công. Năm bước qua menu dòng và SQLite đạt, đối chiếu CSV 21.633.333 đồng, cờ cảnh báo và tổng 18.133.333 khi doanh số bằng 0. Tách phiên khỏi dữ liệu riêng.
- Soạn hướng dẫn, đối chiếu YC1–YC3, tạo CSV theo phân công và tài liệu Word D1, D2, D4. Kiểm tra bố cục lần lượt 1, 3, 2 trang. Chưa xác nhận review cá nhân, điểm vấn đáp, thời gian trình diễn thực tế hay đo rò rỉ bộ nhớ. Nhật ký này ghi công việc AI hỗ trợ, từng người cần xác nhận phần đóng góp của mình.

## 31/12/2026 — Rà soát sau D3 và chạy bản ghép

- Đối chiếu D1, D2 tổng hợp, D3-12, mã và script. Đề xuất dọn tệp biên dịch cũ và 7 tệp .gitkeep thừa. Giữ results/ để đối chiếu minh chứng và kiểm tra tài liệu trong build/ trước khi dọn. Chưa xóa tệp.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công. Chạy `@('0','Y') | .\build\hrpay.exe --line` tại gốc với SQLite cục bộ, mở menu rồi thoát mã 0. Không thao tác hồ sơ.
- Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1 -Check -SkipBuild` đạt với bản ghép, SQLite riêng và dữ liệu giả, 5 nhân viên, 480 giờ, 3 kết quả lương, tổng 21.633.333 rồi 18.133.333 đồng sau cập nhật. Chưa thử TUI trực tiếp hoặc chạy lại toàn bộ bộ thử.

## 31/12/2026 — Dọn thư mục sau D3

- Đã xóa 188 tệp .exe và .o cũ, 10 tệp .gitkeep và 4 thư mục rỗng. data/samples/.gitkeep đã bị xóa trước lượt dọn. Giữ build/hrpay.exe và HRPay-D3-12.zip. Nén 735 tệp khác vào build/archive-before-cleanup.zip, so SHA-256 với từng bản gốc trước khi dọn. ZIP này chỉ lưu cục bộ.
- Chuyển ba tệp results/ sang docs/D4-testing/archive/, dùng git hash-object đối chiếu với git ls-files -s results, cả ba khớp. Cập nhật README.
- Chạy lại `@('0','Y') | .\build\hrpay.exe --line` sau khi dọn, vào menu và thoát mã 0. git diff --check đạt. Không sửa mã nguồn, chưa thử lại TUI hay toàn bộ kiểm thử.

## 31/12/2026 — Bổ sung dữ liệu trình bày

- Bổ sung vào `data/local/hrpay.db` 36 hồ sơ giả thuộc ba loại nhân viên, 2.056 dòng chấm công (kể cả xóa mềm), 28 mục doanh số và 97 kết quả trong ba bảng lương từ 10/2026 đến 12/2026. Có hồ sơ đã nghỉ, hồ sơ chưa chấm công và doanh số bằng 0. Tệp ban đầu chưa có bản ghi. Bản sao lưu nằm tại `build/hrpay-before-demo-36-20261231-171255.db`.
- Dựng ứng dụng bằng `powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1` thành công. Công cụ dùng một lần trong `build/` tạo dữ liệu bằng EmployeeManager, AttendanceManager và PayrollManager. Đã thử trên bản sao, ghi qua giao dịch SQLite và nạp lại bằng HRPaySystem. Cả ba bảng tháng đều còn hiệu lực. Dùng SQLite trên đĩa và lớp thật.
- Chạy `@('3','3.3','12/2026','0','0','Y') | .\build\hrpay.exe --line` từ gốc dự án. Menu hiển thị 31 kết quả, tổng 262.299.778 đồng. Xuất CSV bằng HRPaySystem trong `build/demo-data-check/` và đối chiếu cùng số dòng, tổng quỹ và cờ cần tính lại bằng 0. Chưa thử TUI tương tác. Mã nguồn ứng dụng không thay đổi.

## 31/12/2026 — Dọn tệp cục bộ

- Dùng git hash-object đối chiếu ba bản SQLite trong build với dữ liệu và bản sao lưu trong data/local. Dùng Remove-Item xóa 11 tệp gồm các bản trùng, tệp chạy, công cụ demo dùng một lần và kết quả kiểm tra. Giữ seed_local.cpp vì chưa xác nhận được nguồn thay thế. Chỉ dọn tệp, không chạy lại kiểm thử.
