param([string]$CompilerRoot = '', [switch]$Live)
$ErrorActionPreference = 'Stop'
if (!$CompilerRoot) {
    $compilerCommand = Get-Command 'g++.exe' -ErrorAction SilentlyContinue
    if (!$compilerCommand) { throw 'Add MinGW-w64 to PATH or pass -CompilerRoot with its bin directory.' }
    $CompilerRoot = Split-Path -Parent $compilerCommand.Source
}
$projectRoot = Split-Path $PSScriptRoot -Parent
$output = Join-Path $projectRoot 'artifacts\qa-updater'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$compiler = Join-Path $CompilerRoot 'g++.exe'
$previousPath = $env:PATH
$env:PATH = $CompilerRoot + ';' + $env:PATH
Push-Location $projectRoot
try {
    & $compiler '-std=c++17' '-O2' '-static' '-municode' '-DUNICODE' '-D_UNICODE' '-D_WIN32_WINNT=0x0A00' `
        'tests/updater_regression.cpp' 'src/Updater.cpp' '-o' (Join-Path $output 'updater-regression.exe') '-luser32' '-lwinhttp' '-ladvapi32'
    if ($LASTEXITCODE) { throw 'Updater regression compilation failed.' }
    $testArguments = @()
    if ($Live) { $testArguments += '--live' }
    & (Join-Path $output 'updater-regression.exe') @testArguments | Out-File -LiteralPath (Join-Path $output 'updater-regression.json') -Encoding utf8
    if ($LASTEXITCODE) { throw 'Updater regression failed.' }
    Get-Content -LiteralPath (Join-Path $output 'updater-regression.json')
} finally { Pop-Location; $env:PATH = $previousPath }
