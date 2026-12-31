# Downloads every language of the Capture2Text project on SourceForge into $Target.
# The languages in newer-languages.sha256 are replaced by the newer, more accurate files of the Tesseract project.
# Basque is not in that list, because its newer file is much less accurate.
# osd.traineddata is not a language: the app uses it to detect the script of a text.
param([string]$Target)
$ErrorActionPreference = 'Stop'
$zips = New-Item -ItemType Directory -Force "$env:RUNNER_TEMP\languages"
New-Item -ItemType Directory -Force $Target | Out-Null

Get-Content "$PSScriptRoot\languages.sha256" | ForEach-Object -ThrottleLimit 5 -Parallel {
    $ErrorActionPreference = 'Stop'
    $sha256, $name = $_ -split '  ', 2
    $zip = "$using:zips\$name"
    curl.exe -fsSL --retry 5 --retry-all-errors -o $zip "https://downloads.sourceforge.net/project/capture2text/Dictionaries/$([uri]::EscapeDataString($name))"
    if ((Get-FileHash $zip).Hash -ne $sha256) { throw "Unexpected SHA-256: $name" }

    # Some archives have a subfolder, but the files must be directly in tessdata
    $archive = [IO.Compression.ZipFile]::OpenRead($zip)
    foreach ($entry in $archive.Entries | Where-Object Name) {
        [IO.Compression.ZipFileExtensions]::ExtractToFile($entry, "$using:Target\$($entry.Name)", $true)
    }
    $archive.Dispose()
}

Get-Content "$PSScriptRoot\newer-languages.sha256" | ForEach-Object -ThrottleLimit 5 -Parallel {
    $ErrorActionPreference = 'Stop'
    $sha256, $name = $_ -split '  ', 2
    curl.exe -fsSL --retry 5 --retry-all-errors -o "$using:Target\$name" "https://raw.githubusercontent.com/tesseract-ocr/tessdata_fast/4.1.0/$name"
    if ((Get-FileHash "$using:Target\$name").Hash -ne $sha256) { throw "Unexpected SHA-256: $name" }
}

$expected = (Get-Content "$PSScriptRoot\languages.sha256").Count
$count = (Get-ChildItem "$Target\*.traineddata" -Exclude osd.traineddata).Count
if ($count -ne $expected) { throw "Expected $expected languages, got $count" }
Write-Host "$count languages"
