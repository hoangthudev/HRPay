param([ValidateSet('all','workdate','payperiod','calendar')][string]$Suite = 'all')
$ErrorActionPreference = 'Stop'
Push-Location (Join-Path $PSScriptRoot '..')
try {
    New-Item -ItemType Directory -Force build/d302 | Out-Null
    $validation = 'src/common/ValidationException.cpp'
    if (!(Test-Path $validation)) { $validation = 'tests/doubles/ValidationException.cpp' }
    Write-Host "ValidationException: $validation"
    foreach ($name in 'workdate','payperiod','calendar') {
        if ($Suite -ne 'all' -and $Suite -ne $name) { continue }
        $exe = ".\build\d302\test_$name.exe"
        $sources = @('src/attendance/CalendarUtils.cpp', 'src/attendance/PayPeriod.cpp', $validation, "tests/attendance/test_$name.cpp")
        if ($name -ne 'payperiod') { $sources += 'src/attendance/WorkDate.cpp' }
        Write-Host "=== $name ==="
        g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude @sources -o $exe
        if ($LASTEXITCODE -ne 0) { throw "Build failed: $name" }
        & $exe
        if ($LASTEXITCODE -ne 0) { throw "Test failed: $name" }
    }
} finally {
    Pop-Location
}
