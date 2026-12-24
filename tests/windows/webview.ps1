# Webview windows: allowed calls, a missing page, and closing early.

$calls = Build-App webview.main

Test 'a page calls an allowed function, and no other' {
    Open-App $calls
    Push-Button Greet; Wait-Text 'Hello, Ann! This is Blood.'
    Push-Button 'Not allowed'; Wait-Text 'The app does not allow "delete_everything".'
    Close-App
}

Test 'a missing page is an error' {
    $app = Start-Process $calls -WorkingDirectory $temp -NoNewWindow -PassThru
    $null = $app.Handle
    if (-not $app.WaitForExit(10000)) { $app.Kill(); throw 'the app kept running' }
    if ($app.ExitCode -ne 1) { throw "exit code $($app.ExitCode)" }
}

Test 'closing before the page loads is not an error' {
    foreach ($wait in 0, 100, 200, 300) { Open-App $calls; Start-Sleep -Milliseconds $wait; Close-App }
}
