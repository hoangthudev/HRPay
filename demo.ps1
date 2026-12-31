param([switch]$Line, [switch]$Check, [switch]$SkipBuild)
$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    if (!$SkipBuild) {
        & powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
        if ($LASTEXITCODE) { throw 'Build failed' }
    }
    $exe = (Resolve-Path build/hrpay.exe).Path
    $people = Import-Csv data/samples/employees.csv
    $work = Import-Csv data/samples/work.csv
    $expected = Get-Content data/samples/expected.csv
    $session = New-Item -ItemType Directory -Path "build/demo/$([guid]::NewGuid())" -Force
    Write-Host "Demo 12/2026: $($session.FullName)"
    Push-Location -LiteralPath $session.FullName
    try {
        function Invoke-DemoLines([string[]]$Lines, [string]$Log) {
            $Lines | & $exe --line | Set-Content -Encoding UTF8 -LiteralPath $Log
            if ($LASTEXITCODE) { throw "HRPay failed: $Log" }
        }
        $seed = @(
            '1'
            foreach ($e in $people) {
                '1.1'; $e.id; $e.type; $e.name; $e.cid; $e.phone
                foreach ($value in $e.base,$e.allowance,$e.hourly,$e.commission) {
                    if ($value -ne '') { $value }
                }
            }
            '1.2'; '0'; '2'
            foreach ($day in $work) { '2.1'; $day.id; $day.date; $day.hours }
            '2.3'; '12/2026'; '0'; '0'
        )
        Invoke-DemoLines $seed 'seed.log'
        $log = Get-Content seed.log -Raw -Encoding UTF8
        if ($log -notmatch '480 ' -or $log -notmatch 'NV005' -or $log -match '\[[A-Z_]+\d*\]') {
            throw 'Seed failed. Check seed.log.'
        }
        if ($Check) {
            $sales = ($people | Where-Object id -eq 'NV003').sales
            Invoke-DemoLines @('3','3.1','12/2026','NV003',$sales,'3.3','12/2026','3.4','12/2026','0','0') 'one.log'
            if ((Select-String -Path one.log -Pattern 'SHEET').Count -ne 2 -or (Test-Path exports)) { throw 'Individual scope' }
            $file = 'exports/BangLuong_12_2026.csv'
            Invoke-DemoLines @('3','3.2','12/2026','','3.4','12/2026','0','0') 'month.log'
            if ((Get-Content $file) -join '|' -cne ($expected -join '|')) { throw 'Unexpected CSV' }
            Copy-Item $file 'original.csv'
            Invoke-DemoLines @('2','2.2','NV003','12/2026','S','15/12/2026','6','Y','','0',
                '3','3.4','12/2026','Y','0','0') 'revise.log'
            if ((Get-Content $file -Tail 1) -notmatch '21633333,1$') { throw 'Stale flag' }
            Copy-Item $file 'stale.csv'
            Invoke-DemoLines @('3','3.2','12/2026','','3.4','12/2026','Y','0','0') 'rebuild.log'
            if ((Get-Content $file) -join '|' -cne (($expected -join '|').Replace('Sales,200,','Sales,198,'))) { throw 'Sales hours' }
            Copy-Item $file 'recalculated.csv'
            Invoke-DemoLines @('2','2.2','NV003','12/2026','S','15/12/2026','8','Y','','0',
                '3','3.1','12/2026','NV003','0','3.2','12/2026','','3.4','12/2026','Y','0','0') 'zero.log'
            if ((Get-Content $file -Tail 1) -notmatch '18133333,0$') { throw 'Zero sales' }
            Write-Host 'PASS: 5 employees, 480 hours, 3 salaries, 21633333 -> stale -> 21633333 -> 18133333'
        } else {
            Write-Host 'F5: 12/2026    F7: 70000000    F8: CSV'
            if ($Line) { & $exe --line } else { & $exe }
            if ($LASTEXITCODE) { throw 'HRPay failed' }
        }
    } finally { Pop-Location }
} finally { Pop-Location }
