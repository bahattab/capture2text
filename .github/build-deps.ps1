# Builds the libraries that Capture2Text needs into $env:DEPS and installs Qt.
# Run it from a Visual C++ x64 environment.
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$deps = $env:DEPS
$work = "$env:RUNNER_TEMP\deps-src"
New-Item -ItemType Directory -Force "$deps\bin", $work | Out-Null

function Get-Source($url, $file, $sha256) {
    curl.exe -fsSL --retry 3 -o $file $url
    if ((Get-FileHash $file).Hash -ne $sha256) { throw "Unexpected SHA-256: $url" }
}

Push-Location $work
Get-Source https://codeload.github.com/DanBloomberg/leptonica/tar.gz/refs/tags/1.74.4 leptonica.tgz 2092e126652ff07bc2569971a1d6c6411e1d481539d39c98031534c6f83dfc82
Get-Source https://codeload.github.com/tesseract-ocr/tesseract/tar.gz/refs/tags/4.0.0 tesseract.tgz a1f5422ca49a32e5f35c54dee5112b11b99928fc9f4ee6695cdc6768d69f61dd
Get-Source https://github.com/openssl/openssl/releases/download/OpenSSL_1_1_1w/openssl-1.1.1w.tar.gz openssl.tgz cf3098950cb4d853ad95c0841f1f9c6d3dc102dccfcacd521d93925208b76ac8
foreach ($file in 'leptonica', 'tesseract', 'openssl') { tar -xf "$file.tgz" }

function Edit-Source($file, $old, $new) {
    $text = [IO.File]::ReadAllText("$work\$file")
    if (-not $text.Contains($old)) { throw "Not found in ${file}: $old" }
    [IO.File]::WriteAllText("$work\$file", $text.Replace($old, $new))
}
# Read a line again with inverted colors only if most of it is unreadable, as Tesseract 5 does.
# Capture2Text removes dark backgrounds itself, and this doubled the time of text with words in another language.
Edit-Source tesseract-4.0.0\src\lstm\lstmrecognizer.cpp 'if (invert && pos_min < 0.5) {' 'if (invert && pos_mean < 0.7) {'
# Capture2Text reads with several languages at the same time. More threads inside each one would slow them down.
Edit-Source tesseract-4.0.0\CMakeLists.txt ' /openmp' ''

# Image formats for Leptonica. TIFF is required: screenshots are passed to Leptonica as TIFF.
$vcpkg = $env:VCPKG_INSTALLATION_ROOT
& "$vcpkg\vcpkg.exe" install tiff libpng libjpeg-turbo zlib --triplet x64-windows-release "--x-install-root=$work\vcpkg"
$images = "$work\vcpkg\x64-windows-release"
Copy-Item "$images\bin\*.dll" "$deps\bin"
$env:INCLUDE += ";$images\include"

$cmake = '-G', 'Ninja', '-DCMAKE_BUILD_TYPE=Release', "-DCMAKE_INSTALL_PREFIX=$($deps -replace '\\', '/')", '-DCMAKE_POLICY_VERSION_MINIMUM=3.5'
cmake -S leptonica-1.74.4 -B leptonica @cmake "-DCMAKE_PREFIX_PATH=$($images -replace '\\', '/')"
cmake --build leptonica --target install
cmake -S tesseract-4.0.0 -B tesseract @cmake "-DLeptonica_DIR=$($deps -replace '\\', '/')/cmake" -DBUILD_TRAINING_TOOLS=OFF
cmake --build tesseract --target install

# Qt 5.15 loads OpenSSL 1.1.1 at run time and does not support OpenSSL 3.
Push-Location openssl-1.1.1w
perl Configure VC-WIN64A no-asm no-tests
nmake /nologo build_libs
Copy-Item libssl-1_1-x64.dll, libcrypto-1_1-x64.dll "$deps\bin"
Pop-Location
Pop-Location

pip install --quiet aqtinstall
python -m aqt install-qt windows desktop 5.15.2 win64_msvc2019_64 --outputdir C:\Qt
