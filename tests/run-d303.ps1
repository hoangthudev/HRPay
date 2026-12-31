$ErrorActionPreference = 'Stop'
Push-Location (Join-Path $PSScriptRoot '..')
try {
    New-Item -ItemType Directory -Force build/d303 | Out-Null
    $common = @('-std=c++17','-Wall','-Wextra','-Wpedantic','-Iinclude','src/common/ValidationException.cpp','src/employee/Employee.cpp','src/attendance/CalendarUtils.cpp','src/attendance/PayPeriod.cpp','src/employee/SalesEmployee.cpp','src/payroll/SalaryInput.cpp')
    g++ @common tests/employee/SalesEmployeeTest.cpp -o build/d303/sales.exe
    if ($LASTEXITCODE) { throw 'Build SalesEmployeeTest' }
    .\build\d303\sales.exe
    if ($LASTEXITCODE) { throw 'SalesEmployeeTest' }
    g++ @common tests/ui/SalesInputTest.cpp src/ui/SalesInput.cpp tests/doubles/SalesInputDoubles.cpp src/storage/SQLiteDataStore.cpp -o build/d303/input.exe
    if ($LASTEXITCODE) { throw 'Build SalesInputTest' }
    .\build\d303\input.exe
    if ($LASTEXITCODE) { throw 'SalesInputTest' }
} finally { Pop-Location }
