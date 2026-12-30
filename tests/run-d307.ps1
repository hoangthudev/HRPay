param([switch]$Menu)
& (Join-Path $PSScriptRoot 'run-d30506.ps1') -Attendance -Menu:$Menu
