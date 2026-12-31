# End-to-end test of a packaged build: command line OCR, then a real screen capture
# with the hotkey and the mouse, then the AI panel of the popup.
param([string]$Dist, [string]$Output)
$ErrorActionPreference = 'Stop'
$Dist = (Resolve-Path $Dist).Path
$Output = (New-Item -ItemType Directory -Force $Output).FullName
Add-Type -AssemblyName System.Drawing, System.Windows.Forms, System.Security, UIAutomationClient, UIAutomationTypes
Add-Type -Namespace Win -Name Input -MemberDefinition @'
[DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra);
[DllImport("user32.dll")] public static extern void mouse_event(uint flags, int x, int y, uint data, UIntPtr extra);
[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
'@
[void][Win.Input]::SetProcessDPIAware()

$text = 'Capture this line of text'
$script:app = $null

function Assert($name, $condition, $detail) {
    if (-not $condition) { throw "FAILED: $name. $detail" }
    Write-Host "ok: $name. $detail"
}

function Save-Screen($name) {
    $b = [Windows.Forms.SystemInformation]::VirtualScreen
    $bmp = New-Object Drawing.Bitmap $b.Width, $b.Height
    $g = [Drawing.Graphics]::FromImage($bmp)
    $g.CopyFromScreen($b.Location, [Drawing.Point]::Empty, $b.Size)
    $bmp.Save("$Output\$name.png")
    $g.Dispose(); $bmp.Dispose()
}

function Wait-For($name, [scriptblock]$check, $seconds = 20) {
    $end = (Get-Date).AddSeconds($seconds)
    while ((Get-Date) -lt $end) {
        $value = & $check
        if ($value) { return $value }
        Start-Sleep -Milliseconds 300
    }
    Save-Screen 'timeout'
    throw "FAILED: timeout waiting for $name"
}

function Start-App($ini) {
    if ($script:app -and -not $script:app.HasExited) { $script:app.Kill(); $script:app.WaitForExit() }
    # The app reads its settings from %APPDATA%
    New-Item -ItemType Directory -Force "$env:APPDATA\Capture2Text" | Out-Null
    "[Misc]`r`nShowWelcome=false`r`n$ini" | Set-Content -Encoding ASCII "$env:APPDATA\Capture2Text\Capture2Text.ini"
    $script:app = Start-Process "$Dist\Capture2Text.exe" -PassThru
    # The app saves its version at the end of its start, after it has registered the hotkeys
    $started = Get-Date
    [void](Wait-For 'the app to start' { Select-String -Quiet 'Version=' "$env:APPDATA\Capture2Text\Capture2Text.ini" } 60)
    Start-Sleep 1
    Assert 'the app is running' (-not $script:app.HasExited) "Start took $([int]((Get-Date) - $started).TotalSeconds) s"
}

function Get-Popup {
    $byName = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::NameProperty), 'Capture2Text - OCR Text'
    [Windows.Automation.AutomationElement]::RootElement.FindFirst('Children', $byName)
}

function Get-Control($id) {
    $popup = Get-Popup
    if ($popup) {
        $popup.FindAll('Descendants', [Windows.Automation.Condition]::TrueCondition) |
            Where-Object { $_.Current.AutomationId -like "*.$id" } | Select-Object -First 1
    }
}

function Get-EditText($id) {
    $edit = Get-Control $id
    if ($edit) { $edit.GetCurrentPattern([Windows.Automation.TextPattern]::Pattern).DocumentRange.GetText(-1).Trim() }
}

function Invoke-Capture {
    [void][Win.Input]::SetCursorPos(110, 140)
    Start-Sleep -Milliseconds 300
    foreach ($k in @(0x5B, 0), @(0x51, 0), @(0x51, 2), @(0x5B, 2)) { # Win+Q
        [Win.Input]::keybd_event($k[0], 0, $k[1], [UIntPtr]::Zero); Start-Sleep -Milliseconds 80
    }
    Start-Sleep 1
    foreach ($i in 1..10) { [void][Win.Input]::SetCursorPos(110 + 68 * $i, 140 + 11 * $i); Start-Sleep -Milliseconds 40 }
    Save-Screen 'capture-box'
    [Win.Input]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero)
    [Win.Input]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero)
    Wait-For 'the captured text' { Get-EditText 'plainTextEditOcrText' }
}

function Invoke-Ai {
    (Get-Control 'pushButtonAiRun').GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
}

# 1. Command line OCR
$bmp = New-Object Drawing.Bitmap 700, 120
$g = [Drawing.Graphics]::FromImage($bmp)
$g.Clear([Drawing.Color]::White)
$g.DrawString($text, (New-Object Drawing.Font 'Arial', 32), [Drawing.Brushes]::Black, 10, 30)
$bmp.Save("$Output\input.png"); $g.Dispose(); $bmp.Dispose()
$cli = (& "$Dist\Capture2Text_CLI.exe" -l English -i "$Output\input.png" | Out-String).Trim()
Assert 'command line OCR' ($cli -eq $text) "'$cli'"

# Every language file must appear in the app and load
$languages = @(& "$Dist\Capture2Text_CLI.exe" --show-languages | Select-Object -Skip 1 | Where-Object { $_ })
$files = @(Get-ChildItem "$Dist\tessdata\*.traineddata")
Assert 'all languages are listed' ($languages.Count -eq $files.Count) "$($languages.Count) of $($files.Count)"
$failed = @($languages | Where-Object { & "$Dist\Capture2Text_CLI.exe" -l $_ -i "$Output\input.png" | Out-Null; $LASTEXITCODE -ne 0 })
Assert 'all languages load' ($failed.Count -eq 0) ($failed -join ', ')

# 2. Screen capture: hotkey, mouse, OCR, popup, clipboard
$window = Start-Process powershell -PassThru -WindowStyle Hidden -ArgumentList '-NoProfile', '-Command', @"
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
`$f = New-Object Windows.Forms.Form -Property @{ FormBorderStyle='None'; StartPosition='Manual'; Location='100,100'; Size='720,180'; BackColor='White' }
`$f.Controls.Add((New-Object Windows.Forms.Label -Property @{ Text='$text'; Font=(New-Object Drawing.Font 'Arial', 32); Location='20,60'; AutoSize=`$true }))
[Windows.Forms.Application]::Run(`$f)
"@
try {
    Start-Sleep 4

    # A wrong key must reach the real server over HTTPS, which proves that the OpenSSL DLLs work
    $key = [Security.Cryptography.ProtectedData]::Protect([Text.Encoding]::UTF8.GetBytes('invalid-key'), $null, 'CurrentUser')
    Start-App "[AI]`r`nEngine=OpenAI`r`nOpenAI\ApiKey=`"$([Convert]::ToBase64String($key))`"`r`n"
    $captured = Invoke-Capture
    Save-Screen 'popup'
    Assert 'screen capture' ($captured -eq $text) "'$captured'"
    Assert 'clipboard' ((Get-Clipboard -Raw).Trim() -eq $text) ''
    Invoke-Ai
    $status = Wait-For 'the HTTPS answer' { $l = Get-Control 'labelAiStatus'; if ($l -and $l.Current.Name -match 'error|OpenSSL') { $l.Current.Name } } 70
    Save-Screen 'https'
    Assert 'HTTPS request' ($status -match '401') "'$status'"

    # 3. AI panel with a real local server, only if Ollama is running
    $models = try { (Invoke-RestMethod http://127.0.0.1:11434/api/tags).models.name } catch { $null }
    if ($models) {
        Start-App "[AI]`r`nEngine=Ollama`r`nTimeout=180000`r`n"
        [void](Invoke-Capture)
        Invoke-Ai
        $answer = Wait-For 'the Ollama answer' { Get-EditText 'plainTextEditAi' } 190
        Save-Screen 'ollama'
        Assert "Ollama ($models)" $answer "'$answer'"
    } else { Write-Host 'skipped: Ollama is not running' }
} finally {
    if ($script:app -and -not $script:app.HasExited) { $script:app.Kill() }
    $window.Kill()
}
