# D3-10 — Kết nối toàn bộ nghiệp vụ

Chạy từ gốc HRPay bằng PowerShell với lệnh `powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-d310.ps1`. Bộ thử dùng lớp thật, SQLite trên đĩa và dữ liệu giả riêng trong build/d310. Kỳ chính là 12/2026, tiền tính bằng đồng. Khớp nghĩa là mọi điều kiện nêu ở dòng đó đều đúng. Khi kiểm tra lỗi, đối chiếu cả trạng thái sau thao tác.

## A — Khởi tạo, thêm, tìm và sửa hồ sơ

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| A01 | Mở lần đầu | Tệp mới, danh sách rỗng | 0 | 0 | PASS |
| A02 | Thêm ba loại | Danh sách tăng dần và SQLite có đủ 5 nhóm | Khớp | Khớp | PASS |
| A03 | Tra cứu | Tên Bình và loại Sales lần lượt trả NV002 và NV003 | Khớp | Khớp | PASS |
| A04 | Trùng CCCD đang làm | Dùng CCCD NV001, giữ 3 hồ sơ và dữ liệu đĩa | CC5, Khớp | CC5, Khớp | PASS |
| A05 | Sửa nhiều trường | Tên mới, đơn giá 0, giữ tên Binh An và dữ liệu đĩa | DG3, Khớp | DG3, Khớp | PASS |
| A06 | Xóa hẳn | NV004 chưa có lịch sử, mở lại không tìm thấy | MA4 | MA4 | PASS |

## B — Chấm công, nghỉ việc và tái tuyển

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| B01 | Chặn trùng ngày | Giữ 7,5 giờ và dữ liệu đĩa | NG5, Khớp | NG5, Khớp | PASS |
| B02 | Xóa mềm | Tháng 12 trống, tháng 11 còn 2 giờ và SQLite giữ 4 dòng | Khớp | Khớp | PASS |
| B03 | Ghi lại ngày đã xóa | Chỉ 1 dòng hiệu lực, 6 giờ | Khớp | Khớp | PASS |
| B04 | Giữ hồ sơ có công đã xóa | NV004 đã nghỉ, vẫn có lịch sử | Khớp | Khớp | PASS |
| B05 | Khóa sửa sau nghỉ | Sửa công NV001 đã nghỉ | MA5 | MA5 | PASS |
| B06 | Tái tuyển đổi loại | NV005 Sales mới có 0 giờ, NV001 Full-time cũ giữ 8 giờ | Khớp | Khớp | PASS |

## C — Tính lương, liên kết kỳ và báo cáo

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| C01 | Lọc Sales theo công | Chỉ NV003 có công, bỏ NV005 | Khớp | Khớp | PASS |
| C02 | Hai kỳ độc lập | Tháng 11 có 70000, tháng 12 cộng 80000 + 210000 + 7050000 | 70000 và 7340000 | 70000 và 7340000 | PASS |
| C03 | Đóng rồi nạp lại | 5 hồ sơ, 6 dòng công, 1 doanh số, 2 kỳ, 5 kết quả | Khớp | Khớp | PASS |
| C04 | Giữ nguyên công | Sửa 6 thành 6, cả hai kỳ vẫn mới | Khớp | Khớp | PASS |
| C05 | Đổi đơn giá liên kỳ | Hai kỳ cảnh báo, bảng cũ giữ tên và đơn giá | Khớp | Khớp | PASS |
| C06 | Lập lại riêng tháng 12 | Tổng 7370000, chỉ tháng 11 còn cảnh báo | Khớp | Khớp | PASS |
| C07 | Xuất bản chụp cũ | CSV có tổng 7370000, cờ 1, SQLite không đổi | Khớp | Khớp | PASS |
| C08 | Lập lại theo doanh số 0 | 80000 + 240000 + 7000000 | 7320000 | 7320000 | PASS |

## D — Lỗi ghi, hoàn tác và hai phiên cùng mở

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| D01 | SQLite bị khóa | Giữ 6 giờ, cờ tắt và dữ liệu đĩa | E_STORAGE, Khớp | E_STORAGE, Khớp | PASS |
| D02 | Lỗi ở nhóm cuối | Ghi kết quả cá nhân lỗi, giữ doanh số 0, cờ tắt và đủ 5 nhóm | E_STORAGE, Khớp | E_STORAGE, Khớp | PASS |
| D03 | Ghi lại sau lỗi | Giờ mới và cảnh báo cùng được lưu | Khớp | Khớp | PASS |
| D04 | Chặn phiên cũ | Phiên thứ hai giữ 6 giờ, đĩa giữ bản 9 giờ | E_CONFLICT, Khớp | E_CONFLICT, Khớp | PASS |
| D05 | Nạp lại rồi tính | Hai phiên cùng thấy tổng 7440000 và hết cảnh báo tháng 12 | Khớp | Khớp | PASS |
| D06 | Chưa nạp tệp có dữ liệu | Không ghi đè tệp đã có hồ sơ | E_CONFLICT, Khớp | E_CONFLICT, Khớp | PASS |

## E — Nạp lỗi và khôi phục nguyên vẹn

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| E01 | Sai hồ sơ | Tên rỗng, giữ bộ nhớ và tệp đầu vào | HT1, Khớp | HT1, Khớp | PASS |
| E02 | Sai công | 25 giờ một ngày, giữ bộ nhớ và tệp đầu vào | SG4, Khớp | SG4, Khớp | PASS |
| E03 | Giờ lệch bảng chưa cảnh báo | Đổi 8 thành 7, giữ bộ nhớ và tệp đầu vào | E_PAY_DATA, Khớp | E_PAY_DATA, Khớp | PASS |
| E04 | Lệch cấu hình | Đổi đơn giá ngoài ứng dụng, giữ bộ nhớ và tệp đầu vào | E_PAY_DATA, Khớp | E_PAY_DATA, Khớp | PASS |
| E05 | Thiếu nhân viên có công | Bỏ NV003 và sửa tổng cho khớp, giữ bộ nhớ và tệp đầu vào | E_PAY_DATA, Khớp | E_PAY_DATA, Khớp | PASS |
| E06 | Phục hồi sau nạp lỗi | Tháng 11 cập nhật 80000, tháng 12 giữ 7440000 | Khớp | Khớp | PASS |

## F — Menu thật qua hai lần mở

| ID | Chức năng kiểm thử | Đầu vào (Input) | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| F01 | Đi từ menu 1 đến 3 | Tạo Sales, ghi 8 giờ, lập bảng 7050000 | Khớp | Khớp | PASS |
| F02 | Xem và xuất sau mở lại | Màn hình và CSV có 7050000, cờ 0 | Khớp | Khớp | PASS |

**Kết quả 34/34 đạt.**
