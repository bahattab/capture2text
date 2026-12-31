# Downloads every language of the Capture2Text project on SourceForge into $Target.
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

$expected = (Get-Content "$PSScriptRoot\languages.sha256").Count
$count = (Get-ChildItem "$Target\*.traineddata").Count
if ($count -ne $expected) { throw "Expected $expected languages, got $count" }
Write-Host "$count languages"
