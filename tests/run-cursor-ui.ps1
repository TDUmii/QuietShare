param([string]$CompilerRoot = '', [switch]$BuildOnly)
$ErrorActionPreference = 'Stop'
if (!$CompilerRoot) { $CompilerRoot = Split-Path -Parent (Get-Command 'g++.exe').Source }
$root = Split-Path -Parent $PSScriptRoot
$output = Join-Path $root 'artifacts\qa-cursor-ui'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$exe = Join-Path $output 'QuietShare-Cursor-UI-Test.exe'
$previousPath = $env:PATH
$env:PATH = $CompilerRoot + ';' + $env:PATH
Push-Location $root
try {
    # Require a completed normal build. Never replace any shipping binaries.
    foreach ($dll in @('Lexilla.dll','Scintilla.dll','WebView2Loader.dll','pdfium.dll')) {
        Copy-Item -LiteralPath (Join-Path 'dist' $dll) -Destination $output -Force
    }
    $sources = @('src/main.cpp','src/Browser.cpp','src/Updater.cpp','src/Privacy.cpp','src/Content.cpp',
        'src/Documents.cpp','src/DocumentBar.cpp','src/DocumentHost.cpp','src/Viewers.cpp',
        'tests/mirror_cursor_guard_regression.cpp','src/MeetingRecorder.cpp','src/MeetingTranscriber.cpp','src/SpeechRuntime.cpp')
    $includes = @('-Ivendor/webview2/build/native/include','-Ivendor/viewers/scintilla/include',
        '-Ivendor/viewers/lexilla/include','-Ivendor/viewers/pdfium/include')
    $libraries = @('-lcomctl32','-ldwmapi','-lcrypt32','-lshell32','-luser32','-lgdi32','-luxtheme','-lcomdlg32',
        '-lwindowscodecs','-lole32','-luuid','-lmsimg32','-lgdiplus','-ld3d11','-ldxgi','-lruntimeobject','-lsapi',
        '-lwinhttp','-ladvapi32','-lkernel32','-lntdll','-luserenv','-lws2_32','-ldbghelp','-lsynchronization')
    & (Join-Path $CompilerRoot 'g++.exe') '-std=c++17' '-O2' '-s' '-static' '-municode' '-mwindows' '-DUNICODE' '-D_UNICODE' '-D_WIN32_WINNT=0x0A00' '-DQUIETSHARE_CURSOR_UI_FIXTURE' @sources @includes 'build/app.res' 'build/rust-tab-decoder/release/libquietshare_tab_decoder.a' '-o' $exe @libraries
    if ($LASTEXITCODE) { throw 'Cursor UI fixture compilation failed.' }
    if (!$BuildOnly) {
        python -B tests/cursor_ui_integration.py
        if ($LASTEXITCODE) { throw 'Cursor UI integration failed.' }
    }
} finally { Pop-Location; $env:PATH = $previousPath }
