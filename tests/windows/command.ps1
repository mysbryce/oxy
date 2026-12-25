# The `oxy` command for the topics that use it, and this working copy in a Git repository, from which new apps get Oxy.
if ($oxy) { return }

$oxy = Build-App oxy.cli.main

# New apps get Oxy from GitHub. These get this working copy instead, from a Git repository made of its files.
$copy = Join-Path $temp 'oxy-copy'
git ls-files --cached --others --exclude-standard | Where-Object { Test-Path $_ } | ForEach-Object {
    $null = New-Item -ItemType Directory -Force (Split-Path (Join-Path $copy $_))
    Copy-Item $_ (Join-Path $copy $_)
}
git -C $copy init -q -b main
git -C $copy -c core.safecrlf=false add -A
git -C $copy -c user.name=test -c user.email=test@localhost commit -q -m copy
git -C $copy tag "v$([regex]::Match([IO.File]::ReadAllText('pkg\oxy\package.blood'), 'version: "(.+?)"').Groups[1].Value)"
$env:BLOOD_PKG_ALLOW_LOCAL = '1'

function Start-Oxy($name, $verb, $log) {
    $extra = if ($log) { @{ RedirectStandardError = $log; RedirectStandardOutput = "$log.out" } } else { @{} }
    $run = Start-Process $oxy $verb -WorkingDirectory "$temp\$name" -NoNewWindow -PassThru @extra
    $null = $run.Handle
    $run | Add-Member log $log -PassThru
}

function Stop-Oxy($run, $code) {
    # The first build after a new version of Blood takes more than three minutes while all lanes build.
    if (-not $run.WaitForExit(400000)) { $run.Kill(); throw "oxy kept running: $(if ($run.log) { [IO.File]::ReadAllText($run.log) })" }
    if ($run.ExitCode -ne $code) { throw "oxy ended with exit code $($run.ExitCode): $(if ($run.log) { [IO.File]::ReadAllText($run.log) })" }
}

# Lets a new app get Oxy from the copy.
function Use-Copy($file) {
    $text = [IO.File]::ReadAllText($file)
    if (-not $text.Contains('https://github.com/mysbryce/oxy')) { throw "$file does not get Oxy from GitHub" }
    [IO.File]::WriteAllText($file, $text.Replace('https://github.com/mysbryce/oxy', "file:///$($copy.Replace('\', '/'))"))
}

function Install($arguments, $code) {
    $run = Start-Process msiexec "$arguments /qn /l*v `"$temp\install.txt`"" -Wait -PassThru
    if ($run.ExitCode -ne $code) { throw "exit code $($run.ExitCode): $((Get-Content "$temp\install.txt" | Select-Object -Last 30) -join "`n")" }
}
