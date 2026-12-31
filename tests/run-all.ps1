$ErrorActionPreference = 'Stop'
Push-Location (Join-Path $PSScriptRoot '..')
try {
    $out = New-Item -ItemType Directory -Force 'build/checks'
    $failed = @()
    foreach ($suite in 'build','d301','d302','d303','d304','d30506','d307','d308','d309','d310','d311') {
        $script = switch ($suite) {
            'build' { 'build.ps1' }
            'd301' { 'tests/employee/run.ps1' }
            default { "tests/run-$suite.ps1" }
        }
        $log = Join-Path $out.FullName "$suite.log"
        Write-Host "=== $suite ==="
        & powershell -NoProfile -ExecutionPolicy Bypass -File $script > $log
        if ($LASTEXITCODE) {
            $failed += $suite
            Write-Host "FAIL $suite"
        } else {
            Write-Host "PASS $suite"
        }
        Get-Content -LiteralPath $log -Tail 2
    }
    if ($failed.Count) { throw "Failed: $($failed -join ', ')" }
} finally { Pop-Location }
