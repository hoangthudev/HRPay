$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Join-Path $PSScriptRoot '..')
$previousEncoding = [Console]::OutputEncoding
try {
    [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
    New-Item -ItemType Directory -Force build/d304 | Out-Null
    $sources = @(
        'src/common/ValidationException.cpp'
        'src/attendance/CalendarUtils.cpp'
        'src/attendance/PayPeriod.cpp'
        'src/payroll/SalaryInput.cpp'
        'src/employee/Employee.cpp'
        'src/employee/PartTimeEmployee.cpp'
    )
    foreach ($test in 'employee/test_parttime', 'integration/test_employee_pay') {
        if ($test -eq 'integration/test_employee_pay') {
            $sources += @('src/attendance/WorkDate.cpp', 'src/attendance/AttendanceRecord.cpp',
                          'src/employee/SalesEmployee.cpp')
        }
        $exe = ".\build\d304\$(Split-Path $test -Leaf).exe"
        Write-Host "=== $test ==="
        g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude @sources "tests/$test.cpp" -o $exe
        if ($LASTEXITCODE -ne 0) { throw "Build failed: $test" }
        & $exe
        if ($LASTEXITCODE -ne 0) { throw "Test failed: $test" }
    }
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
