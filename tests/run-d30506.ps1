param([switch]$Menu, [switch]$Attendance)
$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Join-Path $PSScriptRoot '..')
$previousEncoding = [Console]::OutputEncoding
try {
    [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
    $out = if ($Attendance) { 'build/d307' } else { 'build/d30506' }
    New-Item -ItemType Directory -Force $out | Out-Null
    $flags = @('-std=c++17', '-Wall', '-Wextra', '-Wpedantic', '-Iinclude')
    $core = @(
        'common/ValidationException', 'common/InputNormalizer',
        'attendance/CalendarUtils', 'attendance/WorkDate', 'attendance/PayPeriod',
        'payroll/SalaryInput', 'employee/Employee', 'employee/FullTimeEmployee',
        'employee/PartTimeEmployee', 'employee/SalesEmployee', 'employee/EmployeeManager'
    )
    $work = @('attendance/AttendanceRecord', 'attendance/AttendanceManager')
    $ui = @(
        'storage/SQLiteDataStore', 'ui/ConsoleMenu', 'ui/EmployeeMenu', 'ui/AttendanceMenu'
    )
    function Invoke-EmployeeCheck([string]$source) {
        $exe = "$out/$([IO.Path]::GetFileNameWithoutExtension($source)).exe"
        Write-Host "=== $source ==="
        g++ @flags $source @objects -o $exe
        if ($LASTEXITCODE -ne 0) { throw "Link failed: $source" }
        & $exe
        if ($LASTEXITCODE -ne 0) { throw "Run failed: $source" }
    }
    function Build-EmployeeObjects([string[]]$sources) {
        foreach ($source in $sources) {
            $obj = "$out/$(Split-Path $source -Leaf).o"
            g++ @flags -c "src/$source.cpp" -o $obj
            if ($LASTEXITCODE -ne 0) { throw "Build failed: $source" }
            $obj
        }
    }

    $objects = @(Build-EmployeeObjects $core)
    if (!$Menu -and !$Attendance) {
        Invoke-EmployeeCheck 'tests/employee/test_d3_05_06.cpp'
        Invoke-EmployeeCheck 'tests/employee/review_d3_05_06.cpp'
    }
    $objects += @(Build-EmployeeObjects $work)
    if ($Attendance -and !$Menu) {
        Invoke-EmployeeCheck 'tests/attendance/test_attendance.cpp'
    }
    $objects += @(Build-EmployeeObjects $ui)
    Write-Host 'UI demo: in-memory HRPaySystem, no database writes.'
    $objects += 'tests/doubles/HRPaySystem.cpp'
    if ($Menu) {
        $flags += '-DHRPAY_LINE_ONLY'
        Invoke-EmployeeCheck 'src/main.cpp'
    } else {
        if (!$Attendance) { Invoke-EmployeeCheck 'tests/ui/test_employee_menu.cpp' }
        Invoke-EmployeeCheck 'tests/ui/test_menu.cpp'
    }
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
