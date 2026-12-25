# `oxy dev`: a change in the app's files shows in the open window, or in a new one when it is Blood code.

. tests/windows/command.ps1

# Not `$name`: that is the name of the test inside `Test`.
$live = 'live-native', 'live-web'
# Where the Blood code of each app is.
$code = @{ 'live-native' = "$temp\live-native"; 'live-web' = "$temp\live-web\src-oxy" }
$log = @{}
$dev = @{}

function Edit-File($file, $old, $new) {
    $text = [IO.File]::ReadAllText($file)
    if (-not $text.Contains($old)) { throw "$file has no '$old'" }
    [IO.File]::WriteAllText($file, $text.Replace($old, $new))
}

# The window of the app that `oxy dev` runs now, and not the one with this process number.
function Find-Live($title, $not) {
    $script:app = Wait-For "the window '$title'" {
        if ($dev[$title].HasExited) { throw "oxy stopped with exit code $($dev[$title].ExitCode): $([IO.File]::ReadAllText($log[$title]))" }
        Get-Process $title -ErrorAction SilentlyContinue | Where-Object { $_.Id -ne $not -and $_.MainWindowTitle -eq $title } | Select-Object -First 1
    } 300 # The first build of a native app, while every other topic builds too.
    $null = $app.Handle # without this, ExitCode stays empty
}

function Wait-Said($title, $want) { $null = Wait-For "oxy to say '$want'" { (Get-Content -Raw $log[$title]).Contains($want) } 120 }

Push-Location $temp
try { & $oxy new live-native --native; & $oxy new live-web --webview } finally { Pop-Location }
foreach ($made in $live) { Use-Copy "$($code[$made])\package.blood" }

Test 'a mistake in a style file stops oxy dev and shows the line' {
    $style = "$temp\live-native\view\app.style"
    $good = [IO.File]::ReadAllText($style)
    [IO.File]::WriteAllText($style, "buton { color: red }`n$good")
    Stop-Oxy (Start-Oxy live-native dev "$temp\mistake.txt") 1
    [IO.File]::WriteAllText($style, $good)
    $said = [IO.File]::ReadAllText("$temp\mistake.txt")
    if (-not $said.StartsWith('view/app.style:1:1: there is no element `buton`')) { throw $said }
}

# Both apps build at the same time. They are separate workspaces, so Blood allows it.
foreach ($made in $live) {
    $log[$made] = "$temp\$made.txt"
    $dev[$made] = Start-Oxy $made dev $log[$made]
}

# One test for each app, because `Test` closes the window at its end.
function Use-Code($title) {
    $state = "$($code[$title])\state\state.blood"
    $old = $app
    # The app stays while the code has a mistake.
    Edit-File $state 'count: u64 = 0' 'count: u64 = nothing'
    Wait-Said $title 'from before this mistake'
    Wait-Text 'Count: 1'
    Edit-File $state 'count: u64 = nothing' 'count: u64 = 7'
    if ($title -eq 'live-native') {
        # New code and a mistake in the style at the same time. The code comes when the style is right again.
        Find-Live $title $old.Id
        Wait-Text 'Count: 7'
        $old = $app
        Edit-File $state 'count: u64 = 7' 'count: u64 = 5'
        [IO.File]::AppendAllText("$temp\live-native\view\app.style", "buttom { height: 10px }`n")
        Wait-Said $title 'there is no element `buttom`'
        Edit-File "$temp\live-native\view\app.style" "buttom { height: 10px }`n" ''
        Find-Live $title $old.Id
        Wait-Text 'Count: 5'
        $old = $app
        Edit-File $state 'count: u64 = 5' 'count: u64 = 7'
    }
    Find-Live $title $old.Id
    if (-not $old.WaitForExit(10000)) { throw 'the old window is still open' }
    Wait-Text 'Count: 7'
    Push-Button Add; Wait-Text 'Count: 8'
    Close-App
    Stop-Oxy $dev[$title] 0
}

Test 'oxy dev shows a new style in the open window, and new code in a new one' {
    Find-Live live-native
    Push-Button Add; Wait-Text 'Count: 1'
    $button = [Windows.Automation.ControlType]::Button
    $before = (Find-Control $button Add).Current.BoundingRectangle.Height
    $style = "$temp\live-native\view\app.style"
    [IO.File]::AppendAllText($style, "`nbutton { height: 90px }`n")
    $null = Wait-For 'a higher button' { (Find-Control $button Add).Current.BoundingRectangle.Height -ge $before + 30 }
    Wait-Text 'Count: 1'
    # A mistake changes nothing in the window.
    [IO.File]::AppendAllText($style, "buton { height: 10px }`n")
    Wait-Said live-native 'there is no element `buton`'
    Edit-File $style "buton { height: 10px }`n" ''
    Edit-File $style '90px' '50px'
    $null = Wait-For 'a lower button' { (Find-Control $button Add).Current.BoundingRectangle.Height -lt $before + 30 }
    Wait-Text 'Count: 1'
    Use-Code live-native
}

Test 'oxy dev shows a new page in the open window, and new code in a new one' {
    Find-Live live-web
    Push-Button Add; Wait-Text 'Count: 1'
    Edit-File "$temp\live-web\src-webview\index.html" '</main>' '<p>A new line</p></main>'
    Wait-Text 'A new line'
    Wait-Text 'Count: 1'
    Use-Code live-web
}

Test 'the app closes when oxy dev stops' {
    $dev['live-native'] = Start-Oxy live-native dev $log['live-native']
    Find-Live live-native
    $dev['live-native'].Kill()
    if (-not $app.WaitForExit(10000)) { throw 'the window is still open' }
}
