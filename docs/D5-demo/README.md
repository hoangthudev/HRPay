# Demo D3-01 trên Windows

1. Mở PowerShell tại thư mục chứa `build.ps1`. Làm theo [hướng dẫn chạy](../../README.md#chạy-trên-windows) và xác nhận chương trình in tên HRPay rồi thoát.
2. Mở [EmployeeTest.cpp](../../tests/employee/EmployeeTest.cpp). Trong `testPersonalInfo()`, chỉ ra trường hợp tên có dấu bị từ chối với mã `HT3` và hồ sơ gốc vẫn giữ nguyên. Sau đó xem trường hợp cập nhật thành công sang `John Smith`.
3. Trong `testResignation()`, chỉ ra cách `MA5` ngăn sửa hồ sơ đã nghỉ.
4. Chạy [kiểm thử D3-01](../../README.md#kiểm-thử-d3-01). Mở `build/employee-results.md` và so sánh MA04 (mã sai), H01S (sửa tên rỗng), CN02 (cập nhật đúng) và NV04 (hồ sơ đã nghỉ). Các ca chạy tự động.
