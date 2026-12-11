param([string]$CompilerRoot = '')
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (!$CompilerRoot) { $CompilerRoot = Split-Path -Parent (Get-Command g++.exe).Source }
& (Join-Path $root 'prepare-rust.ps1') -Check
$library = Join-Path $root 'build\rust-tab-decoder\release\libquietshare_tab_decoder.a'
$output = Join-Path $root 'artifacts\qa-tab-decoder'
New-Item -ItemType Directory -Path $output -Force | Out-Null
Push-Location $root
try {
    & (Join-Path $CompilerRoot 'g++.exe') '-std=c++17' '-O2' '-Wall' '-Wextra' '-Werror' '-static' '-DUNICODE' '-D_UNICODE' `
        'tests/tab_decoder_regression.cpp' $library '-o' (Join-Path $output 'tab-decoder-regression.exe') `
        '-lcrypt32' '-lkernel32' '-lntdll' '-luserenv' '-lws2_32' '-ldbghelp' '-lsynchronization'
    if ($LASTEXITCODE) { throw 'Rust decoder comparison compilation failed.' }
    & (Join-Path $output 'tab-decoder-regression.exe') | Out-File -LiteralPath (Join-Path $output 'tab-decoder-regression.json') -Encoding utf8
    if ($LASTEXITCODE) { throw 'Rust decoder parity or boundary regression failed.' }
    & (Join-Path $CompilerRoot 'g++.exe') '-std=c++17' '-O2' '-static' '-DUNICODE' '-D_UNICODE' `
        'tests/tab_decoder_pipeline_benchmark.cpp' 'src/Content.cpp' $library '-o' (Join-Path $output 'tab-decoder-pipeline.exe') `
        '-lcrypt32' '-lwindowscodecs' '-lole32' '-luuid' '-lgdi32' '-lmsimg32' `
        '-lkernel32' '-lntdll' '-luserenv' '-lws2_32' '-ldbghelp' '-lsynchronization'
    if ($LASTEXITCODE) { throw 'Rust/JPEG pipeline benchmark compilation failed.' }
    & (Join-Path $output 'tab-decoder-pipeline.exe') | Out-File -LiteralPath (Join-Path $output 'tab-decoder-pipeline.json') -Encoding utf8
    if ($LASTEXITCODE) { throw 'Rust/JPEG pipeline verification failed.' }
    $reportPath = Join-Path $output 'tab-decoder-regression.json'
    $report = Get-Content -LiteralPath $reportPath -Raw | ConvertFrom-Json
    $faster = @($report.benchmarks | Where-Object { $_.legacyMs -le 0 -or $_.onePassWindowsMs -le 0 -or $_.rustBridgeMs -le 0 -or ($_.decodedBytes -ge 100000 -and ($_.legacySpeedup -le 1 -or $_.onePassSpeedup -le 1)) }).Count -eq 0
    if (!$faster) { throw 'Rust decoder failed the performance gate against Windows alternatives.' }
    $report | Add-Member -NotePropertyName rustChecks -NotePropertyValue @{fmt=$true;clippy=$true;unitTests=$true;nativeParity=$true;performance=$true}
    $pipeline = Get-Content -LiteralPath (Join-Path $output 'tab-decoder-pipeline.json') -Raw | ConvertFrom-Json
    if ($pipeline.failed -ne 0 -or @($pipeline.cases | Where-Object { $_.rustCombinedMs -le 0 -or $_.combinedMs -le 0 -or $_.rustBridgeMs -le 0 -or $_.wicJpegMs -le 0 -or $_.rustCombinedMs -ge $_.combinedMs }).Count) {
        throw 'Rust/JPEG processing did not improve against the legacy pipeline.'
    }
    $report | Add-Member -NotePropertyName pipeline -NotePropertyValue $pipeline
    $bindings = [ordered]@{}
    foreach ($relative in @('src/TabDecoder.h','src/Content.cpp','rust/tab-decoder/Cargo.toml','rust/tab-decoder/Cargo.lock','rust/tab-decoder/src/lib.rs','rust/tab-decoder/src/port.rs','tests/tab_decoder_regression.cpp','tests/tab_decoder_pipeline_benchmark.cpp')) {
        $bindings[$relative] = (Get-FileHash -LiteralPath (Join-Path $root $relative) -Algorithm SHA256).Hash.ToLowerInvariant()
    }
    $report | Add-Member -NotePropertyName sourceSha256 -NotePropertyValue $bindings
    $report | Add-Member -NotePropertyName fixtureSha256 -NotePropertyValue (Get-FileHash -LiteralPath (Join-Path $output 'tab-decoder-regression.exe') -Algorithm SHA256).Hash.ToLowerInvariant()
    $report | Add-Member -NotePropertyName librarySha256 -NotePropertyValue (Get-FileHash -LiteralPath $library -Algorithm SHA256).Hash.ToLowerInvariant()
    $report | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $reportPath -Encoding utf8
    Get-Content -LiteralPath $reportPath
} finally { Pop-Location }
