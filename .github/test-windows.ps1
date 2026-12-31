# End-to-end test of a packaged build: command line OCR, then a real screen capture
# with the hotkey and the mouse, then the AI panel of the popup.
param([string]$Dist, [string]$Output, [string]$SpeechTest)
$ErrorActionPreference = 'Stop'
$Dist = (Resolve-Path $Dist).Path
$SpeechTest = (Resolve-Path $SpeechTest).Path
$Output = (New-Item -ItemType Directory -Force $Output).FullName
Add-Type -AssemblyName System.Drawing, System.Windows.Forms, System.Security, UIAutomationClient, UIAutomationTypes
Add-Type -Namespace Win -Name Input -MemberDefinition @'
[DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra);
[DllImport("user32.dll")] public static extern void mouse_event(uint flags, int x, int y, uint data, UIntPtr extra);
[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
[DllImport("winmm.dll")] public static extern int waveOutGetNumDevs();
[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindow(IntPtr className, string windowName);
[DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr wParam, IntPtr lParam);
[DllImport("dwmapi.dll")] public static extern int DwmGetWindowAttribute(IntPtr window, int attribute, int[] rectangle, int size);
'@
# The level that Windows plays now, from 0 to 1. The unused methods keep the order of the COM interfaces.
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
[ComImport, Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IMMDeviceEnumerator { void EnumAudioEndpoints(); void GetDefaultAudioEndpoint(int flow, int role, out IMMDevice device); }
[ComImport, Guid("D666063F-1587-4E43-81F1-B948E807363F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IMMDevice { void Activate(ref Guid id, int context, IntPtr parameters, [MarshalAs(UnmanagedType.IUnknown)] out object result); }
[ComImport, Guid("C02216F6-8C67-4B5B-9D00-D008E73E0064"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
interface IAudioMeterInformation { void GetPeakValue(out float peak); }
[ComImport, Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")] class MMDeviceEnumerator { }
public static class SoundMeter {
    public static float GetPeak() {
        IMMDevice device; object meter; float peak;
        ((IMMDeviceEnumerator)new MMDeviceEnumerator()).GetDefaultAudioEndpoint(0, 0, out device);
        Guid id = typeof(IAudioMeterInformation).GUID;
        device.Activate(ref id, 23, IntPtr.Zero, out meter);
        ((IAudioMeterInformation)meter).GetPeakValue(out peak);
        return peak;
    }
}
'@
[void][Win.Input]::SetProcessDPIAware()

$text = 'Capture this line of text'
$script:app = $null

function Assert($name, $condition, $detail) {
    if (-not $condition) { throw "FAILED: $name. $detail" }
    Write-Host "ok: $name. $detail"
}

function Save-Screen($name, $b = [Windows.Forms.SystemInformation]::VirtualScreen) {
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
    # The app cannot replace its settings file while it is open here, so read it only once after each change
    $script:readTime = $null
    try {
        [void](Wait-For 'the app to start' {
            $time = (Get-ChildItem "$env:APPDATA\Capture2Text" -Filter Capture2Text.ini).LastWriteTime
            if ($time -and $time -ne $script:readTime -and ((Get-Date) - $time).TotalSeconds -gt 1) {
                $script:readTime = $time
                Select-String -Quiet 'Version=' "$env:APPDATA\Capture2Text\Capture2Text.ini"
            }
        } 60)
    } catch {
        Write-Host "The app has exited: $($script:app.HasExited)"
        Get-Content "$env:APPDATA\Capture2Text\Capture2Text.ini" | Where-Object { $_ -notmatch 'ApiKey' } | Out-Host
        throw
    }
    Start-Sleep 1
    Assert 'the app is running' (-not $script:app.HasExited) "Start took $([int]((Get-Date) - $started).TotalSeconds) s"
}

# Length in seconds and loudest sample of a WAV file with one 16 bit channel
function Get-Wave($file, $samplesPerSecond) {
    # The type matters: PowerShell converts an untyped array again in each call of ToInt16
    [byte[]]$bytes = [IO.File]::ReadAllBytes($file)
    $peak = 0
    for ($i = 44; $i + 1 -lt $bytes.Length; $i += 50) { $peak = [Math]::Max($peak, [Math]::Abs([int][BitConverter]::ToInt16($bytes, $i))) }
    @{ Seconds = ($bytes.Length - 44) / 2 / $samplesPerSecond; Peak = $peak }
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

function Find-Element($name, $parent = [Windows.Automation.AutomationElement]::RootElement) {
    $byName = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::NameProperty), $name
    $parent.FindFirst('Descendants', $byName)
}

function Invoke-Click($element) {
    $box = $element.Current.BoundingRectangle
    [void][Win.Input]::SetCursorPos($box.X + $box.Width / 2, $box.Y + $box.Height / 2)
    Start-Sleep -Milliseconds 300
    [Win.Input]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero)
    [Win.Input]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero)
    Start-Sleep -Milliseconds 700
}

function Invoke-Ai {
    (Get-Control 'pushButtonAiRun').GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
}

function Save-TextImage($string, $file, $width, $height, $fontSize, $fontName = 'Arial', $rightToLeft = $false, $dark = $false) {
    $bmp = New-Object Drawing.Bitmap $width, $height
    $g = [Drawing.Graphics]::FromImage($bmp)
    $g.Clear($(if ($dark) { [Drawing.Color]::FromArgb(38, 38, 36) } else { [Drawing.Color]::White }))
    $format = New-Object Drawing.StringFormat
    if ($rightToLeft) { $format.FormatFlags = 'DirectionRightToLeft' }
    $g.DrawString($string, (New-Object Drawing.Font $fontName, $fontSize), $(if ($dark) { [Drawing.Brushes]::White } else { [Drawing.Brushes]::Black }),
        (New-Object Drawing.RectangleF 10, 30, ($width - 20), ($height - 40)), $format)
    $bmp.Save($file); $g.Dispose(); $bmp.Dispose()
}

# A white window with one line of text, in the area that Invoke-Capture captures
function Show-Text($string, $fontName = 'Arial', $fontSize = 32, $rightToLeft = 'No') {
    if ($script:window) { $script:window.Kill() }
    $code = @"
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
`$f = New-Object Windows.Forms.Form -Property @{ FormBorderStyle='None'; StartPosition='Manual'; Location='100,100'; Size='720,180'; BackColor='White' }
`$f.Controls.Add((New-Object Windows.Forms.Label -Property @{ Text='$string'; Font=(New-Object Drawing.Font '$fontName', $fontSize); Location='20,60'; AutoSize=`$true; RightToLeft='$rightToLeft' }))
[Windows.Forms.Application]::Run(`$f)
"@
    $encoded = [Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($code))
    $script:window = Start-Process powershell -PassThru -WindowStyle Hidden -ArgumentList '-NoProfile', '-EncodedCommand', $encoded
    Start-Sleep 4
}

# 1. Command line OCR
Save-TextImage $text "$Output\input.png" 700 120 32
$cli = (& "$Dist\Capture2Text_CLI.exe" -l English -i "$Output\input.png" | Out-String).Trim()
Assert 'command line OCR' ($cli -eq $text) "'$cli'"

# Every language file must appear in the app and load
$languages = @(& "$Dist\Capture2Text_CLI.exe" --show-languages | Select-Object -Skip 1 | Where-Object { $_ })
$files = @(Get-ChildItem "$Dist\tessdata\*.traineddata" -Exclude osd.traineddata)
Assert 'all languages are listed' ($languages.Count -eq $files.Count) "$($languages.Count) of $($files.Count)"
$failed = @($languages | Where-Object { & "$Dist\Capture2Text_CLI.exe" -l $_ -i "$Output\input.png" | Out-Null; $LASTEXITCODE -ne 0 })
Assert 'all languages load' ($failed.Count -eq 0) ($failed -join ', ')

# Automatic language detection. The samples are in 18 languages and 11 scripts
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$samples = Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\language-samples.json" | ConvertFrom-Json
$wrong = @()
foreach ($sample in $samples.PSObject.Properties) {
    $image = "$Output\language-$($sample.Name).png"
    # Arial has no Chinese characters, and Windows takes those of Simplified Chinese from two different fonts
    $font = if ($sample.Name -eq 'Chinese - Simplified') { 'Microsoft YaHei' } else { 'Arial' }
    Save-TextImage $sample.Value $image 700 160 16 $font
    $time = Measure-Command { $script:line = (& "$Dist\Capture2Text_CLI.exe" -l Automatic --output-format '${language}|${capture}' -i $image | Out-String).Trim() }
    $detected = $script:line.Split('|')[0]
    Write-Host "$($sample.Name): $detected, $([int]$time.TotalMilliseconds) ms, $($script:line.Split('|')[1])"
    if ($detected -ne $sample.Name) { $wrong += $sample.Name }
}
Assert 'automatic language detection' ($wrong.Count -eq 0) "Wrong: $($wrong -join ', ')"

# A few words, in the font of Windows and the size of menu items and headings
$wrong = @()
foreach ($sample in (Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\short-samples.json" | ConvertFrom-Json).PSObject.Properties) {
    foreach ($phrase in $sample.Value) {
        foreach ($size in 9, 14) {
            Save-TextImage $phrase "$Output\short.png" 420 70 $size 'Segoe UI'
            $line = (& "$Dist\Capture2Text_CLI.exe" -l Automatic --output-format '${language}|${capture}' -i "$Output\short.png" | Out-String).Trim()
            Write-Host "$($sample.Name) ${size}: $line ($phrase)"
            if ($line.Split('|')[0] -ne $sample.Name) { $wrong += "$phrase $size" }
        }
    }
}
Assert 'automatic language detection of a few words' ($wrong.Count -eq 0) "Wrong: $($wrong -join ', ')"

# Sentences with words in another language, on a light and a dark background
$wrong = @()
foreach ($sample in (Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\mixed-samples.json" | ConvertFrom-Json).PSObject.Properties) {
    foreach ($sentence in $sample.Value) {
        foreach ($dark in $false, $true) {
            Save-TextImage $sentence "$Output\mixed.png" 900 80 14 'Segoe UI' ($sample.Name -eq 'Arabic') $dark
            $line = (& "$Dist\Capture2Text_CLI.exe" -l Automatic --output-format '${language}|${capture}' -i "$Output\mixed.png" | Out-String).Trim()
            Write-Host "mixed, dark ${dark}: $line ($sentence)"
            if ($line -ne "$($sample.Name)|$sentence") { $wrong += $sentence }
        }
    }
}
Assert 'sentences with words in another language' ($wrong.Count -eq 0) "Wrong: $($wrong -join ', ')"

# The time for a paragraph, with the start of the program
$paragraph = (@($samples.Arabic, $samples.English) * 4) -join "`n"
Save-TextImage $paragraph "$Output\paragraph.png" 760 420 14 'Segoe UI'
$time = Measure-Command { & "$Dist\Capture2Text_CLI.exe" -l Automatic -i "$Output\paragraph.png" | Out-Null }
Assert 'time for a paragraph in two languages' ($time.TotalSeconds -lt 15) "$([Math]::Round($time.TotalSeconds, 1)) s"

# AI voices, with the same code, DLL and model as the app. The WAV files are in the test output.
Copy-Item $SpeechTest "$Dist\speech-test.exe"
foreach ($language in 'Arabic', 'English', 'Russian', 'Japanese') {
    [IO.File]::WriteAllText("$Output\speech.txt", $samples.$language)
    $wav = "$Output\speech-$language.wav"
    $result = & "$Dist\speech-test.exe" $language F1 0 "$Output\speech.txt" $wav
    Assert "speech-test in $language" ($LASTEXITCODE -eq 0) $result
    $wave = Get-Wave $wav 44100
    Assert "AI voice in $language" ($wave.Seconds -gt 3 -and $wave.Seconds -lt 20 -and $wave.Peak -gt 3000) "Peak $($wave.Peak)"
}
Remove-Item "$Dist\speech-test.exe"

# 2. Screen capture: hotkey, mouse, OCR, popup, clipboard
$script:window = $null
try {
    # The app is set to English, and must find out that this is Russian
    $russian = $samples.Russian.Split(' ')[0, 1] -join ' '
    Show-Text $russian
    Start-App "[OCR]`r`nLanguage=English`r`n"
    $captured = Invoke-Capture
    Save-Screen 'automatic-language'
    Assert 'screen capture with automatic language' ($captured -eq $russian) "'$captured'"

    # A menu item in English, after a capture in Russian
    Show-Text 'Enable Text-to-speech' 'Segoe UI' 12
    Start-App "[OCR]`r`nLanguage=Russian`r`n"
    $captured = Invoke-Capture
    Save-Screen 'automatic-language-short'
    Assert 'screen capture of a few words' ($captured -eq 'Enable Text-to-speech') "'$captured'"

    # An Arabic sentence with an English word, after a capture in Russian
    $mixed = (Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\mixed-samples.json" | ConvertFrom-Json).Arabic[0]
    Show-Text $mixed 'Segoe UI' 14 'Yes'
    Start-App "[OCR]`r`nLanguage=Russian`r`n"
    $captured = Invoke-Capture
    Save-Screen 'mixed-languages'
    Assert 'screen capture of two languages' ($captured -eq $mixed) "'$captured'"

    Show-Text $text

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

    # The app chooses an AI voice by itself. With a virtual sound cable, measure what it plays.
    # Without a sound device, it must say so and keep running.
    $hasSound = [Win.Input]::waveOutGetNumDevs() -gt 0
    Start-App "[Speech]`r`nEnable=true`r`n"
    if ($hasSound) { Assert 'silence before the AI voice' ([SoundMeter]::GetPeak() -eq 0) '' }
    [void](Invoke-Capture)
    $byName = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::NameProperty), 'Capture2Text - AI voice'
    $speech = Wait-For 'the AI voice' {
        $script:app.Refresh()
        if ($script:app.Modules.ModuleName -contains 'onnxruntime.dll') { 'speaking' }
        elseif ([Windows.Automation.AutomationElement]::RootElement.FindFirst('Descendants', $byName)) { 'no sound device' }
    } 30
    Save-Screen 'ai-voice'
    if ($hasSound) {
        $peak = Wait-For 'the sound of the AI voice' { $level = [SoundMeter]::GetPeak(); if ($level -gt 0.01) { $level } } 30
        Assert 'the app speaks' ($speech -eq 'speaking') "Level $peak"
    }
    Start-Sleep 5
    $ini = Get-Content -Raw "$env:APPDATA\Capture2Text\Capture2Text.ini"
    Assert 'AI voice in the app' (-not $script:app.HasExited -and $ini -match 'English\\Voice=F1') $speech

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

    # 4. The AI voices in the settings. The picture is docs/images/Settings_Speech.png.
    $script:window.Kill(); $script:window = $null
    Start-App "[Speech]`r`nEnable=true`r`n"
    # Ask the tray icon of Qt for its menu: WM_APP + 101 with WM_CONTEXTMENU, and the position in wParam
    $tray = [Win.Input]::FindWindow([IntPtr]::Zero, 'QTrayIconMessageWindow')
    [void][Win.Input]::PostMessage($tray, 0x8065, [IntPtr](400 * 65536 + 400), [IntPtr]0x7B)
    Invoke-Click (Wait-For 'the tray menu' { Find-Element 'Settings...' })
    $settings = Wait-For 'the settings' { Find-Element 'Capture2Text - Settings' }
    Invoke-Click (Find-Element 'Speech' $settings)
    $voices = $settings.FindAll('Descendants', [Windows.Automation.Condition]::TrueCondition) |
        Where-Object { $_.Current.AutomationId -like '*.comboBoxSpeechVoice' } | Select-Object -First 1
    Invoke-Click $voices
    $box = New-Object 'int[]' 4
    [void][Win.Input]::DwmGetWindowAttribute([IntPtr]$settings.Current.NativeWindowHandle, 9, $box, 16) # The visible frame
    Save-Screen 'settings-speech-screen'
    Save-Screen 'settings-speech' (New-Object Drawing.Rectangle $box[0], $box[1], ($box[2] - $box[0]), ($box[3] - $box[1]))
    $last = Find-Element 'AI - Male 5'
    Assert 'AI voices in the settings' $last 'AI - Male 5'
} finally {
    if ($script:app -and -not $script:app.HasExited) { $script:app.Kill() }
    if ($script:window) { $script:window.Kill() }
}
