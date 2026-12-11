param([string]$CompilerRoot='', [string]$Label='candidate', [switch]$Baseline,
      [ValidateRange(1,60)][int]$Seconds=5, [int]$Width=1280, [int]$Height=720,
      [ValidateSet(15,30,60)][int]$Fps=60, [UInt64]$SourceHwnd=0, [switch]$Raw,
      [switch]$NoIsVerified, [switch]$ExpectedRed)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if($Label -notmatch '^[A-Za-z0-9_-]+$'){throw 'Use a plain benchmark label.'}
if(!$CompilerRoot){$CompilerRoot=Split-Path -Parent (Get-Command g++.exe).Source}
$output=Join-Path $root ('artifacts\qa-edge-capture-'+$Label)
New-Item -ItemType Directory -Path $output -Force | Out-Null
$compile=@('-std=c++17','-O2','-Wall','-Wextra','-Werror','-static','-municode','-DUNICODE','-D_UNICODE','-D_WIN32_WINNT=0x0A00')
if($Baseline){
    $snapshot=Join-Path $root 'artifacts\qa-edge-capture-baseline\source'
    if(!(Test-Path -LiteralPath (Join-Path $snapshot 'Mirror.cpp'))){
        # Use the shipped pre-change tag without touching the working tree.
        $archive=Join-Path (Split-Path -Parent $snapshot) 'source-v0.26.1.zip'
        New-Item -ItemType Directory -Path (Split-Path -Parent $snapshot) -Force | Out-Null
        & rtk proxy git -C $root archive --format=zip "--output=$archive" 'v0.26.1:src'
        if($LASTEXITCODE){throw 'Could not snapshot local v0.26.1 baseline source.'}
        Expand-Archive -LiteralPath $archive -DestinationPath $snapshot -Force
    }
    $compile+='-DQUIETSHARE_BENCH_BASELINE'
    $privacy=Join-Path $snapshot 'Privacy.cpp'
    $source=Join-Path $snapshot 'Mirror.cpp'
}else{$privacy=Join-Path $root 'src\Privacy.cpp';$source=Join-Path $root 'src\Mirror.cpp'}
$exe=Join-Path $output 'edge-capture-benchmark.exe'
$report=Join-Path $output 'edge-capture-benchmark.json'
Copy-Item -LiteralPath (Join-Path $root 'tests\edge_capture_benchmark.cpp') -Destination (Join-Path $output 'edge_capture_benchmark.cpp') -Force
$compile+=@((Join-Path $root 'tests\edge_capture_benchmark.cpp'),$privacy,'-o',$exe,'-ld3d11','-ldxgi','-ldwmapi','-lruntimeobject','-lole32','-luuid','-luser32','-lgdi32','-lshell32','-lmsimg32','-lpsapi')
& (Join-Path $CompilerRoot 'g++.exe') @compile
if($LASTEXITCODE){throw 'External-window benchmark compilation failed.'}
$arguments=@('--seconds',"$Seconds",'--width',"$Width",'--height',"$Height",'--fps',"$Fps",'--output',$report)
if($SourceHwnd){$arguments+=@('--source-hwnd',"$SourceHwnd")}
if($Raw){$arguments+='--raw'}
if($NoIsVerified){$arguments+='--no-is-verified'}
if($ExpectedRed){$arguments+='--expected-red'}
& $exe @arguments
if($LASTEXITCODE){if(Test-Path -LiteralPath $report){Get-Content -LiteralPath $report};throw 'External-window benchmark failed.'}
$result=Get-Content -LiteralPath $report -Raw | ConvertFrom-Json
$result | Add-Member -NotePropertyName sourceSha256 -NotePropertyValue (Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash.ToLowerInvariant()
$result | Add-Member -NotePropertyName fixtureSha256 -NotePropertyValue (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash.ToLowerInvariant()
$result | Add-Member -NotePropertyName fixtureSourceSha256 -NotePropertyValue (Get-FileHash -LiteralPath (Join-Path $output 'edge_capture_benchmark.cpp') -Algorithm SHA256).Hash.ToLowerInvariant()
$result | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $report -Encoding utf8
Get-Content -LiteralPath $report
