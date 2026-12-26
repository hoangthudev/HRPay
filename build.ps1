$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    $sources = @(Get-ChildItem -Path src -Recurse -File -Filter *.cpp | ForEach-Object { $_.FullName })
    g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude @sources -o build/hrpay.exe
    if ($LASTEXITCODE -ne 0) {
        throw 'HRPay build failed.'
    }
}
finally {
    Pop-Location
}
