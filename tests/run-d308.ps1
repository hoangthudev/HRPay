$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Join-Path $PSScriptRoot '..')
$previousEncoding = [Console]::OutputEncoding
try {
    [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
    New-Item -ItemType Directory -Force build/d308 | Out-Null
    $sources = @(
        'src/common/ValidationException.cpp', 'src/common/InputNormalizer.cpp',
        'src/employee/Employee.cpp', 'src/employee/EmployeeManager.cpp',
        'src/employee/FullTimeEmployee.cpp', 'src/employee/PartTimeEmployee.cpp',
        'src/employee/SalesEmployee.cpp', 'src/attendance/CalendarUtils.cpp',
        'src/attendance/PayPeriod.cpp', 'src/attendance/WorkDate.cpp',
        'src/attendance/AttendanceRecord.cpp', 'src/attendance/AttendanceManager.cpp',
        'src/payroll/SalaryInput.cpp', 'src/payroll/PayrollRecord.cpp',
        'src/storage/SQLiteDataStore.cpp', 'tests/storage/StorageTest.cpp'
    )
    $exe = 'build/d308/storage_test.exe'
    g++ -std=c++17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude @sources -o $exe
    if ($LASTEXITCODE -ne 0) { throw 'D3-08 build failed.' }
    $lines = & $exe
    $result = $LASTEXITCODE
    $lines | Set-Content -Encoding UTF8 -LiteralPath build/d308/results.md
    $lines
    if ($result -ne 0) { throw 'D3-08 failed. See build/d308/results.md' }
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
