# File dialogs and notifications, in both front ends.

# The file dialog that the app opened. `$box` is where the person types a name: Windows gives it a number.
function Find-Dialog($box) {
    $kind = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::ClassNameProperty), '#32770'
    $id = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::AutomationIdProperty), "$box"
    Wait-For "the dialog with box $box" {
        $dialog = [Windows.Automation.AutomationElement]::FromHandle($app.MainWindowHandle).FindFirst('Descendants', $kind)
        $edit = if ($dialog) { $dialog.FindAll('Descendants', $id) | Where-Object { $_.Current.ClassName -eq 'Edit' } | Select-Object -First 1 }
        if ($edit) { @{ Window = [IntPtr]$dialog.Current.NativeWindowHandle; Title = $dialog.Current.Name; Edit = $edit } }
    }
}

# Types $name and presses the button that accepts (1), or only presses the one that cancels (2).
function Close-Dialog($dialog, $button, $name) {
    if ($name) {
        # Letter by letter, as a person does. Windows Server ignores a text that is set at once.
        $box = [IntPtr]$dialog.Edit.Current.NativeWindowHandle
        $null = [Win.Api]::PostMessage($box, 0xB1, [IntPtr]::Zero, [IntPtr]-1) # EM_SETSEL, everything
        foreach ($letter in $name.ToCharArray()) { $null = [Win.Api]::PostMessage($box, 0x102, [IntPtr][int]$letter, [IntPtr]1) } # WM_CHAR
        $null = Wait-For "'$name' in the dialog" { $dialog.Edit.Current.Name -eq $name }
    }
    $null = [Win.Api]::PostMessage($dialog.Window, 0x111, [IntPtr]$button, [IntPtr]::Zero) # WM_COMMAND
}

# The words of the notifications that Windows keeps for the example app.
function Get-Notification {
    $manager = [Windows.UI.Notifications.ToastNotificationManager, Windows.UI.Notifications, ContentType = WindowsRuntime]
    $manager::History.GetHistory('oxy-desktop-example') | Where-Object { $_.Content } | ForEach-Object { ($_.Content.GetElementsByTagName('text') | ForEach-Object { $_.InnerText }) -join '|' }
}

# A name with a space and a letter outside ASCII.
$folder = (New-Item -ItemType Directory "$temp\some files").FullName
$file = "$folder\caf$([char]0xE9).txt"
[IO.File]::WriteAllText($file, 'text')

foreach ($exe in (Build-App desktop.native.main), (Build-App desktop.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]

    Test "file dialogs give the app a path ($kind)" {
        Open-App $exe
        Wait-Text 'Nothing yet.'
        Push-Button Open; Close-Dialog (Find-Dialog 1148) 1 $file; Wait-Text "Open: $file"
        Push-Button Open; Close-Dialog (Find-Dialog 1148) 2; Wait-Text 'Open: cancelled'
        Push-Button Folder
        $dialog = Find-Dialog 1152
        if ($dialog.Title -ne 'Choose a folder') { throw "the title is '$($dialog.Title)'" }
        Close-Dialog $dialog 1 $folder
        # Often this only goes to the folder, and the next press chooses it. When the dialog has closed, its box has no name or is gone.
        $null = Wait-For 'the folder' {
            $name = try { "$($dialog.Edit.Current.Name)" } catch { '' }
            if ($name -eq 'some files') { Close-Dialog $dialog 1 }
            $name -in '', 'some files'
        }
        Wait-Text "Folder: $folder"
        Push-Button Save
        $dialog = Find-Dialog 1001
        $null = Wait-For 'the name in the save dialog' { $dialog.Edit.Current.Name -in 'notes.txt', 'notes' } # Windows can hide the ending
        Close-Dialog $dialog 1 "$folder\new"; Wait-Text "Save: $folder\new.txt"
        Close-App
    }

    Test "a notification arrives ($kind)" {
        $manager = [Windows.UI.Notifications.ToastNotificationManager, Windows.UI.Notifications, ContentType = WindowsRuntime]
        $manager::History.Clear('oxy-desktop-example') # a run that failed can have left some
        Open-App $exe
        Push-Button Notify; Wait-Text 'Sent.'
        $null = Wait-For 'the notification' { (Get-Notification) -contains 'Hello from Oxy|Tom & Ann <3' }
        Close-App
        $manager::History.Clear('oxy-desktop-example')
    }
}
Remove-Item 'HKCU:\Software\Classes\AppUserModelId\oxy-desktop-example' -ErrorAction SilentlyContinue
