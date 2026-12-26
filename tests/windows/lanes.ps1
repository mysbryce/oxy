# Runs topics at the same time, for a computer with many processors that nobody uses: tests/windows/lanes.ps1 FOLDER [LANE...]
# FOLDER needs a short path, because Blood's own files in it have long names, and Windows allows only 260 letters.
# Blood builds a folder only once at a time, so each lane has its own copy of the repository. The copies stay in FOLDER,
# and the next run builds only what has changed. Topics that open the same app share a lane.
param([Parameter(Mandatory)][string]$Folder, [Parameter(ValueFromRemainingArguments)][string[]]$Only)
$ErrorActionPreference = 'Stop'
(Get-Process -Id $PID).PriorityClass = 'BelowNormal' # the computer has other work too, and every lane inherits this
$repo = Split-Path (Split-Path $PSScriptRoot)
$lanes = [ordered]@{}
foreach ($topics in 'counter', 'several', 'native', 'webview', 'bridge leaks', 'desktop', 'dev', 'cli', 'pack', 'create', 'updates', 'react') { $lanes[$topics.Split(' ')[0]] = "blood pkg fetch; tests\windows.ps1 $topics; exit `$LASTEXITCODE" }
# Now and then, Blood 0.0.23 cannot link a test when much else runs: "subsystem must be defined". It also keeps the broken part in both
# of its caches, so without help every later run would fail. It exits with 2 then, and with 1 when a test fails.
# So the tests have a store of their own, next to the lane, because Blood takes none inside a repository.
$lanes.unit = '$env:BLOOD_DB = "$PWD-store"; blood pkg fetch; blood check; if ($LASTEXITCODE) { exit 1 }; blood test; if ($LASTEXITCODE -eq 2) { Remove-Item -Recurse -Force $env:BLOOD_DB; $env:BLOOD_OBJ_CACHE = 0; blood test }; exit $LASTEXITCODE'
# These use the real mouse and keyboard, so they run when no other lane opens windows. Their programs are built before that.
$lanes.screen = 'blood pkg fetch; foreach ($entry in "counter.native", "counter.webview", "attacked", "desktop.native", "desktop.webview", "titlebar.native", "titlebar.webview") { blood build "$entry.main" -o "$env:TEMP\$entry.exe"; if ($LASTEXITCODE) { exit 1 } }'
$last = 'tests\windows.ps1 window files system menu titlebar; exit $LASTEXITCODE'
if ($Only -contains 'cli') { $Only += 'pack' } # one topic on Linux, and two here
if ($Only) { foreach ($name in @($lanes.Keys)) { if ($name -notin $Only) { $lanes.Remove($name) } } }

function Start-Lane($name, $command) {
    $env:TEMP = $env:TMP = "$Folder\temp\$name"
    $lane = Start-Process powershell "-NoProfile -ExecutionPolicy Bypass -EncodedCommand $([Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes("`$ProgressPreference = 'SilentlyContinue'; $command")))" `
        -WorkingDirectory "$Folder\$name" -NoNewWindow -PassThru -RedirectStandardOutput "$Folder\temp\$name.txt" -RedirectStandardError "$Folder\temp\$name.err.txt"
    $null = $lane.Handle # without this, ExitCode stays empty
    $lane | Add-Member lane $name -PassThru
}

function Wait-Lanes($running) {
    foreach ($lane in $running) {
        $lane.WaitForExit()
        Write-Host "::group::$($lane.lane): exit code $($lane.ExitCode), $([int]($lane.ExitTime - $lane.StartTime).TotalSeconds) s"
        Get-Content "$Folder\temp\$($lane.lane).txt", "$Folder\temp\$($lane.lane).err.txt" | Out-Host
        Write-Host '::endgroup::'
        if ($lane.ExitCode) { $script:failed += $lane.lane }
    }
}

$failed = @()
blood cache prune --max-gb 20 # Blood never removes what it has built for the apps in the folders for temporary files
Remove-Item -Recurse -Force "$Folder\temp" -ErrorAction SilentlyContinue
foreach ($name in $lanes.Keys) {
    $null = New-Item -ItemType Directory -Force "$Folder\temp\$name"
    robocopy $repo "$Folder\$name" /MIR /XD .blood node_modules /MT:16 /NFL /NDL /NJH /NJS | Out-Null
    if ($LASTEXITCODE -ge 8) { throw "cannot copy the repository for $name" }
}
Wait-Lanes @(foreach ($name in $lanes.Keys) { Start-Lane $name $lanes[$name] })
# Somebody can have looked in with a remote desktop since the start. After that, the session has no screen, no mouse and no keyboard.
$id = (Get-Process -Id $PID).SessionId
if ($env:CI -and (query session) -match "\s$id\s+Disc") { tscon $id /dest:console; Start-Sleep 3 }
if ($lanes.Contains('screen')) { Wait-Lanes @(Start-Lane screen $last) }
if ($failed) { Write-Host "failed: $($failed -join ', ')"; exit 1 }
Write-Host 'all lanes passed'
exit 0
