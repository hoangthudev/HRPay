$ErrorActionPreference = 'Stop'
Push-Location (Join-Path $PSScriptRoot '..')
try {
    $out = 'build/d310'
    New-Item -ItemType Directory -Force $out | Out-Null
    $sources = @(Get-ChildItem src -Recurse -File -Filter *.cpp |
        Where-Object { $_.Name -ne 'main.cpp' } | ForEach-Object { $_.FullName })
    g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude @sources tests/integration/HRPaySystemTest.cpp -o "$out/system.exe"
    if ($LASTEXITCODE) { throw 'Build D3-10 failed' }
    $run = New-Item -ItemType Directory -Path "$out/$([guid]::NewGuid())"
    Push-Location $run.FullName
    try {
        & ../system.exe
        if ($LASTEXITCODE) { throw 'D3-10 failed' }
    } finally { Pop-Location }
} finally { Pop-Location }
