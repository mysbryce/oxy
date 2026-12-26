# Opens the example apps on Windows, uses them the way a person would, and attacks the bridge and the rules.
# Run it from a Developer PowerShell for Visual Studio: powershell -ExecutionPolicy Bypass -File tests/windows.ps1
# Keep this file plain ASCII: Windows PowerShell reads it in the system's code page.
# Name topics to run only those: tests/windows.ps1 native cli
param([Parameter(ValueFromRemainingArguments)][string[]]$Topics)
if (-not $Topics) { $Topics = 'counter', 'window', 'several', 'native', 'webview', 'bridge', 'leaks', 'desktop', 'files', 'system', 'menu', 'titlebar', 'dev', 'cli', 'create', 'updates', 'react', 'pack' }
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot
Set-Location $repo
$temp = Join-Path ([IO.Path]::GetTempPath()) "oxy-tests-$PID"
$null = New-Item -ItemType Directory $temp
$failed = 0
$app = $null
. tests/windows/driver.ps1

foreach ($topic in $Topics) { . "tests/windows/$topic.ps1" }

Set-Location $repo
Remove-Item -Recurse -Force $temp -ErrorAction SilentlyContinue
if ($failed) { Write-Host "$failed failed"; exit 1 }
Write-Host 'all window tests passed'
exit 0 # or else the last command of a test can decide
