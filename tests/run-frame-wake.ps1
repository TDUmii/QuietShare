param([string]$CompilerRoot = '')
$ErrorActionPreference = 'Stop'
if (!$CompilerRoot) {
    $compilerCommand = Get-Command 'g++.exe' -ErrorAction SilentlyContinue
    if (!$compilerCommand) { throw 'Add MinGW-w64 to PATH or pass -CompilerRoot with its bin directory.' }
    $CompilerRoot = Split-Path -Parent $compilerCommand.Source
}
$projectRoot = Split-Path $PSScriptRoot -Parent
$output = Join-Path $projectRoot 'artifacts\qa-frame-wake'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$compiler = Join-Path $CompilerRoot 'g++.exe'
$previousPath = $env:PATH
$env:PATH = $CompilerRoot + ';' + $env:PATH
Push-Location $projectRoot
try {
    $binding = [ordered]@{}
    $files = @('src/Mirror.cpp','src/Mirror.h','src/ScreenCursorGuard.h','src/Privacy.cpp','tests/frame_wake_regression.cpp','tests/run-frame-wake.ps1')
    foreach ($file in $files) { $binding[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLowerInvariant() }
    $testExe = Join-Path $output 'frame-wake-regression.exe'
    & $compiler '-std=c++17' '-O2' '-Wall' '-Wextra' '-Werror' '-static' '-municode' '-DUNICODE' '-D_UNICODE' '-D_WIN32_WINNT=0x0A00' 'tests/frame_wake_regression.cpp' 'src/Privacy.cpp' '-o' $testExe '-ld3d11' '-ldxgi' '-ldwmapi' '-lruntimeobject' '-lole32' '-luuid' '-luser32' '-lgdi32' '-lshell32' '-lmsimg32'
    if ($LASTEXITCODE) { throw 'Frame-wake regression compilation failed.' }
    & $testExe (Join-Path $output 'frame-wake-regression.json')
    if ($LASTEXITCODE) { throw 'Frame-wake regression failed.' }
    foreach ($file in $files) {
        if ($binding[$file] -ne (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLowerInvariant()) { throw "Source changed during this test run: $file. Run again against the finished source." }
    }
    $binding['testBinarySha256'] = (Get-FileHash -LiteralPath $testExe -Algorithm SHA256).Hash.ToLowerInvariant()
    $binding | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $output 'frame-wake-source.json') -Encoding utf8
} finally { Pop-Location; $env:PATH = $previousPath }
