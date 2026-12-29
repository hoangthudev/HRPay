$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Join-Path $PSScriptRoot '../..')
$previousEncoding = [Console]::OutputEncoding
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    g++ -std=c++17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude tests/employee/EmployeeTest.cpp src/employee/Employee.cpp src/common/ValidationException.cpp -o build/employee_test.exe
    if ($LASTEXITCODE -ne 0) { throw 'Employee test build failed.' }

    [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
    $lines = & .\build\employee_test.exe
    $result = $LASTEXITCODE
    $lines
    $lines | Set-Content -LiteralPath build/employee-results.md -Encoding UTF8
    if ($result -ne 0) { throw 'D3-01 failed. See build/employee-results.md' }
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
