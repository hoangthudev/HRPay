# D3-12 · Kiểm tra bản ghép HRPay

Ngày 31/12/2026 · Windows · g++ 16.2.0 · C++17 · nền cc58d7c cùng thay đổi D3-12 chưa commit.

**Kết luận** — YC1, YC2 và YC3 có minh chứng chạy được. Có cơ sở hướng đến 9–10 ở phần kỹ thuật. Điểm cá nhân còn phụ thuộc bảo vệ và chất lượng buổi demo. Đối chiếu Group_Project.pdf mục 5–9 và 11–13, phân công D1-09 và D3-12. [D1, D2, D4](../../D3-12/) là bản tổng hợp hiện hành. Tài liệu từng mốc giữ lại để truy vết.

## Đối chiếu yêu cầu

| Yêu cầu | Đường đi trong mã nguồn | Cách kiểm chứng |
|---|---|---|
| YC1 · Đóng gói | [Employee](../../../include/employee/Employee.h) bảo vệ trạng thái. Lớp con kiểm tra cấu hình lương. EmployeeManager kiểm tra trùng trước khi ghi. AttendanceRecord kiểm tra giờ. | D3-04 P04 chặn đơn giá 0, giữ 35.000. D3-06 E01 chặn trùng sau chuẩn hóa, E05 giữ tên và phụ cấp. D3-11 C01 từ chối 25 giờ. |
| YC2 · Quan hệ lớp | [HRPaySystem](../../../include/HRPaySystem.h) chứa các bộ quản lý. EmployeeManager sở hữu vector các unique_ptr tới Employee. ConsoleMenu nhận tham chiếu hệ thống. SQLiteDataStore phụ trách giao dịch. | D3-10 D02 kiểm tra lỗi ghi. M01–M05 khởi động nhiều tiến trình trên cùng phiên, chứng minh dữ liệu được nạp lại, sửa công ảnh hưởng trạng thái bảng và xuất CSV. |
| YC3 · Đa hình | Employee có destructor ảo và calculateSalary thuần ảo. FullTimeEmployee, PartTimeEmployee và SalesEmployee kế thừa public, override. [PayrollManager::compute](../../../src/payroll/PayrollManager.cpp) gọi qua const Employee&. | M02 cho ba kết quả 8.333.333, 2.800.000, 10.500.000 đồng. Phân loại để tạo hồ sơ và hiển thị. Việc chọn công thức do lời gọi ảo đảm nhiệm. |

## Rubric xuất sắc

| Mục | Minh chứng | Việc cần chốt trước buổi chấm |
|---|---|---|
| A · 20% | D1 một trang, D2 ba trang gồm [sơ đồ](../../D3-12/HRPay.svg), luồng dữ liệu và công thức. | Soát tên nhóm, định danh thành viên và sơ đồ khi có sửa mã. Sơ đồ tập trung lớp chính, chưa kiểm tự động toàn bộ chữ ký. |
| B1 · 15% | YC1 và YC2, tách main, UI, nghiệp vụ và lưu trữ. | Giải thích vì sao lớp kiểm tra giờ, bộ quản lý kiểm tra trùng và hệ thống kiểm tra lịch sử. |
| B2 · 15% | YC3 và ba dòng CSV trong cùng kỳ. | Từng người chỉ được nơi tạo đối tượng, nơi gọi ảo và cách giải phóng qua lớp cha. |
| B3 · 10% | Biên dịch sạch với -Wall -Wextra -Wpedantic, các bộ dưới đây đạt. Có MR1 tìm kiếm, MR2 lịch sử, MR3a CSV và MR3b SQLite. | Xác nhận cách tách MR3 cho hai người với giảng viên. Đã soát RAII và destructor ảo, chưa đo rò rỉ bằng công cụ chuyên dụng. |
| C · 30% | Phân công trong D1 và bốn CSV đối chiếu cá nhân. | Chưa chấm được. Mỗi người tự giải thích và sửa mã trực tiếp 3–4 phút, không dùng AI hay nhắc bài. |
| D · 10% | [Kịch bản 5 phút](../../D5-demo/README.md), mẫu 5 người, ca sai, đa hình, D4 hai trang và [nhật ký AI](../AI-log.md). | Chạy thử trên máy trình chiếu, bấm giờ và xác nhận nhật ký thực tế từng người. |

Ví dụ tính ngưỡng theo trọng số. Nếu năm mục ngoài C trung bình có trọng số 9,5 thì đóng góp 6,65 điểm. C đạt 7,84 sẽ đưa tổng lên 9,002 trước làm tròn. Nếu các mục ngoài C trung bình 9 thì C cũng cần ít nhất 9 để đạt 9.

## Mười ca đại diện

|ID|Chức năng kiểm thử|Đầu vào (Input)|Kết quả mong đợi|Kết quả thực tế|Trạng thái|
|---|---|---|---|---|---|
|E01|Trùng mã|nv001 có khoảng trắng|MA3|MA3|Đạt|
|C01|Giờ sai|25 giờ|SG4, giữ 0 giờ|SG4, giữ 0 giờ|Đạt|
|C03|Trùng ngày|Thêm lần hai|NG5, giữ 1 dòng|NG5, giữ 1 dòng|Đạt|
|F03|Trần lương|224/216 giờ|9.000.000|9.000.000|Đạt|
|M01|Tính riêng|Xem và xuất trước khi lập|Hai lần SHEET|Hai lần SHEET|Đạt|
|M02|Đa hình|200, 80, 200 giờ|3 dòng, 21.633.333|3 dòng, 21.633.333|Đạt|
|M03|Cảnh báo|Sales 8 → 6 giờ|Giữ tổng, cờ 1|Giữ tổng, cờ 1|Đạt|
|M04|Lập lại|Sales 198 giờ|21.633.333, cờ 0|21.633.333, cờ 0|Đạt|
|M05|Doanh số 0|Phục hồi 200 giờ, nhập 0|18.133.333|18.133.333|Đạt|
|D02|Lỗi ghi|Chặn ghi result|Hoàn tác 5 nhóm|Hoàn tác 5 nhóm|Đạt|

E01 thuộc D3-06, C01 và C03 thuộc D3-11, F03 thuộc D3-05, D02 thuộc D3-10. M01–M05 dùng menu dòng thật và SQLite trên đĩa. M02 so toàn bộ [CSV chuẩn](../../../data/samples/expected.csv). M03 kiểm tra dòng tổng và cờ. M04 so cả tệp sau khi đổi 200 thành 198 giờ. M05 kiểm tra dòng tổng cuối.

**Chênh lệch tài liệu cũ** — Ví dụ trong phân công D3 dự kiến 21.114.814, 21.050.000 và 17.614.814 đồng do nhân lương cơ bản Sales với tỷ lệ giờ. Theo BR-03 hiện hành, khi có công, Sales nhận đủ cơ bản cộng hoa hồng. Dùng các số M02, M04, M05 khi trình diễn. Full-time dùng (lương cơ bản + phụ cấp) × min(1, giờ thực tế / giờ chuẩn tháng). Tháng 12/2026 có 216 giờ chuẩn, tháng 02/2026 có 192. Không dùng hằng số 176.

## Chạy lại từ bản nguồn sạch

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-all.ps1
if ($LASTEXITCODE -eq 0) { powershell -NoProfile -ExecutionPolicy Bypass -File .\demo.ps1 -Check -SkipBuild }
```

Đã chạy trong thư mục mới chỉ chứa nguồn, script, kiểm thử và mẫu. [Trích kết quả](checks.log.txt) ghi trạng thái từng lệnh. Nhật ký chi tiết sinh trong build/checks. Số phép kiểm tra theo báo cáo từng mốc khi chương trình chỉ in kết quả theo nhóm. Không cộng dồn các bộ có phần chung.

| Bộ | Kết quả | Phạm vi |
|---|---|---|
| build | Đạt | Tất cả .cpp trong src, không liên kết tests/doubles |
| D3-01 | 76/76 | Employee |
| D3-02 | Đạt, 33 phép theo bảng | Ngày, kỳ, lịch |
| D3-03 | 35/35 và 16/16 | Sales thật và nhập liệu với SalesInputDoubles |
| D3-04 | Đạt, 17 phép theo bảng | Part-time và đối chiếu lương |
| D3-05 và D3-06 | Đạt, bảng riêng 53 và 58 | Chuẩn hóa, Full-time, quản lý hồ sơ, tìm kiếm |
| D3-07 | Đạt, 58 theo bảng | Chấm công, có phần thử menu dùng hệ thống thay thế trong bộ nhớ và chạy chung bộ trước |
| D3-08 | 42/42 | SQLite, lưu và nạp |
| D3-09 | 33/33 | Lập bảng, xuất CSV |
| D3-10 | 34/34 | Tích hợp, khôi phục khi lỗi |
| D3-11 | 46/46 | Sự kiện TUI mô phỏng, nghiệp vụ thật, SQLite và CSV |
| demo -Check | 5/5 | Năm bước liên tiếp M01–M05, dữ liệu giả |

Chưa thử mọi terminal, chuột vật lý trong đợt này, mất điện hoặc tải ghi dài hạn. Các CSV cá nhân cùng thư mục trích kết quả theo phân công D1-09. M02 được chia theo dòng để từng người giải thích, chỉ tính một lần. Commit nền ghi riêng vì bản D3-12 chưa commit. Sau khi review, nhóm điền mã bản nộp và người kiểm tra thực tế.

## Nhật ký AI

Codex hỗ trợ đối chiếu đề, sửa mã, tạo dữ liệu, chạy thử và soạn tài liệu. Xem [nhật ký chung](../AI-log.md) để biết cách kiểm chứng và giới hạn.
