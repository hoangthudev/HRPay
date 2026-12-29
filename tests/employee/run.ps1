$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Join-Path $PSScriptRoot '../..')
$previousEncoding = [Console]::OutputEncoding
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    # [x] D3-01 Biên dịch lại bộ kiểm thử và dừng nếu gặp lỗi để tránh chạy bản cũ.
    g++ -std=c++17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude tests/employee/EmployeeTest.cpp src/employee/Employee.cpp src/common/ValidationException.cpp -o build/employee_test.exe
    if ($LASTEXITCODE -ne 0) { throw 'Employee test build failed.' }

    [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
    # [x] D3-01 Chạy kiểm thử và giữ mã thoát để biết có ca nào thất bại.
    $lines = & .\build\employee_test.exe
    $result = $LASTEXITCODE
    $lines
    # [x] D3-01 Lưu bảng kết quả UTF-8 trước khi báo lỗi để có thể xem lại từng ca.
    $lines | Set-Content -LiteralPath build/employee-results.md -Encoding UTF8
    if ($result -ne 0) { throw 'D3-01 failed. See build/employee-results.md' }
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
