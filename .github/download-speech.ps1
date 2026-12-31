# Downloads the speech model and ONNX Runtime for the AI voices into $Target:
# speech = the folder for the package, include and onnxruntime.dll = ONNX Runtime
param([string]$Target)
$ErrorActionPreference = 'Stop'
$speech = "$Target\speech"
New-Item -ItemType Directory -Force "$speech\voices" | Out-Null

Get-Content "$PSScriptRoot\speech.sha256" | ForEach-Object -ThrottleLimit 4 -Parallel {
    $ErrorActionPreference = 'Stop'
    $sha256, $name = $_ -split '  ', 2
    $file = switch -Wildcard ($name) {
        'LICENSE' { 'LICENSE.txt' }
        'voice_styles/*' { "voices\$(Split-Path -Leaf $name)" }
        default { Split-Path -Leaf $name }
    }
    curl.exe -fsSL --retry 8 --retry-all-errors -o "$using:speech\$file" "https://huggingface.co/Supertone/supertonic-3/resolve/724fb5abbf5502583fb520898d45929e62f02c0b/$name"
    if ((Get-FileHash "$using:speech\$file").Hash -ne $sha256) { throw "Unexpected SHA-256: $name" }
}
$count = (Get-ChildItem -Recurse -File $speech).Count
$expected = (Get-Content "$PSScriptRoot\speech.sha256").Count
if ($count -ne $expected) { throw "Expected $expected files, got $count" }

$package = "$env:RUNNER_TEMP\onnxruntime.zip"
curl.exe -fsSL --retry 5 -o $package https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/1.32.0/microsoft.ml.onnxruntime.1.32.0.nupkg
if ((Get-FileHash $package).Hash -ne 'a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db') { throw 'Unexpected SHA-256: ONNX Runtime' }
Expand-Archive $package "$env:RUNNER_TEMP\onnxruntime"
Copy-Item -Recurse "$env:RUNNER_TEMP\onnxruntime\build\native\include" "$Target\include"
Copy-Item "$env:RUNNER_TEMP\onnxruntime\runtimes\win-x64\native\onnxruntime.dll" $Target
Copy-Item "$env:RUNNER_TEMP\onnxruntime\LICENSE" "$speech\ONNX_Runtime_LICENSE.txt"
Copy-Item "$env:RUNNER_TEMP\onnxruntime\ThirdPartyNotices.txt" "$speech\ONNX_Runtime_ThirdPartyNotices.txt"
Copy-Item "$PSScriptRoot\speech-notice.txt" "$speech\README.txt"
