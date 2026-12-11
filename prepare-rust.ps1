param([switch]$Check)
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$target = Join-Path $root 'build\rust-tab-decoder'
$manifest = Join-Path $root 'rust\tab-decoder\Cargo.toml'
function Run-Cargo([string[]]$CargoArguments) {
    if (Get-Command rtk.exe -ErrorAction SilentlyContinue) { rtk cargo @CargoArguments }
    else { & cargo.exe @CargoArguments }
    if ($LASTEXITCODE) { throw ('Rust command failed: cargo ' + ($CargoArguments -join ' ')) }
}
$saved = @{}
foreach ($name in @('PATH','CARGO_HOME','RUSTUP_HOME','RUSTUP_TOOLCHAIN','CARGO_TARGET_DIR')) {
    $saved[$name] = [Environment]::GetEnvironmentVariable($name,'Process')
}
try {
    $cargo = Get-Command 'cargo.exe' -ErrorAction SilentlyContinue
    if (!$cargo) {
        # Reuse this workspace's existing isolated toolchain, when available.
        $isolated = Join-Path $root 'artifacts\rust-wav-trial'
        $rustup = Join-Path $isolated 'toolchain-rustup'
        $bin = Join-Path $rustup 'toolchains\stable-x86_64-pc-windows-gnu\bin'
        if (!(Test-Path -LiteralPath (Join-Path $bin 'cargo.exe'))) {
            throw 'Rust GNU is required. Install Rust, add x86_64-pc-windows-gnu, and place cargo.exe on PATH.'
        }
        $env:RUSTUP_HOME = $rustup
        $env:CARGO_HOME = Join-Path $isolated 'toolchain-cargo'
        $env:RUSTUP_TOOLCHAIN = 'stable-x86_64-pc-windows-gnu'
        $env:PATH = $bin + ';' + $env:PATH
    }
    $env:CARGO_TARGET_DIR = $target
    $hostInfo = & rustc.exe -vV
    if ($LASTEXITCODE -or !($hostInfo -match '^host: x86_64-pc-windows-gnu$')) {
        throw 'Build QuietShare with the x86_64-pc-windows-gnu Rust toolchain to match MinGW-w64.'
    }
    if ($Check) {
        Run-Cargo @('fmt','--manifest-path',$manifest,'--','--check')
        Run-Cargo @('clippy','--manifest-path',$manifest,'--all-targets','--locked','--','-D','warnings')
        Run-Cargo @('test','--manifest-path',$manifest,'--locked')
    }
    Run-Cargo @('build','--manifest-path',$manifest,'--release','--locked')
    $library = Join-Path $target 'release\libquietshare_tab_decoder.a'
    if (!(Test-Path -LiteralPath $library)) { throw 'Rust tab decoder static library is missing.' }
    Write-Output $library
} finally {
    foreach ($name in $saved.Keys) {
        [Environment]::SetEnvironmentVariable($name,$saved[$name],'Process')
    }
}
