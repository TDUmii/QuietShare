"""Export only sanitized test names/results and release metadata, never fixture data."""
from pathlib import Path
import hashlib
import json
import sys
import os
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
VERSION = '0.26.7'

def sha256(path):
    return hashlib.sha256((ROOT / path).read_bytes()).hexdigest()

def read(name):
    return json.loads((ROOT / 'artifacts' / name).read_text(encoding='utf-8-sig'))

def checks(value):
    entries = value.get('checks', {})
    if isinstance(entries, dict):
        return [{'name': name, 'status': 'PASS' if result else 'FAIL'} for name, result in entries.items()]
    return [{'name': entry.get('name', entry.get('check')), 'status': entry.get('status',
             'PASS' if entry.get('passed') is True else 'NOT TESTED' if entry.get('passed') is None else 'FAIL')}
            for entry in entries]

# These local archives are not produced by run-all.ps1. Only include the exact
# previously reviewed, sanitized reports, and only while all their recorded
# source and fixture hashes still match. They never contribute to current PASS.
HISTORICAL_REPORTS = {
    '0.26.2': {
        'externalEdgeFullscreen': ('qa-edge-fullscreen/edge-wgc-fullscreen.json', '13e55cca9585875cff831fe8fc3102f9ed957cc349d1fc91ce6ec5b73229f006'),
        'externalEdgeBindings': ('qa-edge-fullscreen/edge-wgc-source.json', 'd51c3e7ae6377856ee5e7143ffa3b9694afa5f9ea4173b9f3058178bfe9f5bf6'),
        'externalWindowPerformance': ('edge-optimization/window-performance.json', '1615746d98480ed709cd3b21429afdac10584b177b1a5600ecfb3e3ababbd54f'),
    },
    '0.26.3': {
        'rustDecoderComparison': ('rust-round2/ab/comparison.json', 'a62438c835e3ebd390fbf56fec4c4e2d873ef69c49f0c5a80039f940538dcd28'),
        'tabScreenshotParity': ('rust-round2/ab/cdp/results.json', '4b5d84839c0d29960a9ad836f5d8be04af280f79e02a184d22117452c6b7d124'),
    },
}

def historical_evidence():
    history = {}
    for version, reports in HISTORICAL_REPORTS.items():
        group = {'includedInCurrentCounts': False, 'reportSha256': {}}
        try:
            for key, (name, expected) in reports.items():
                raw = (ROOT / 'artifacts' / name).read_bytes()
                if hashlib.sha256(raw).hexdigest() != expected:
                    raise ValueError(name)
                data = json.loads(raw.decode('utf-8-sig'))
                for path, digest in data.get('sourceSha256', {}).items():
                    if sha256(path) != digest:
                        raise ValueError(path)
                group[key] = data
                group['reportSha256'][name] = expected
        except (OSError, ValueError):
            print(f'Skipping optional v{version} history. An archived report or bound file is missing or changed.')
            continue
        history[version] = group
    return history

def historical_summary(history):
    lines = ['## Historical measurements',
             'These optional records are excluded from the current check count. They do not verify the current UI, authenticated Canva or Logiscool, or a physical receiver.']
    if '0.26.2' in history:
        edge = history['0.26.2']['externalEdgeFullscreen']
        perf = history['0.26.2']['externalWindowPerformance']
        fps = perf['comparisons']['actualEdgeFullscreen']
        old, new = fps['baseline'], fps['candidate']
        lines.append(
            f"- **v0.26.2 external Edge window.** An isolated local CSS animation ran at {old['presentFps']:.2f} and {new['presentFps']:.2f} FPS "
            f"in sequential fullscreen samples before and after the change. Host CPU went from {old['cpuOneCorePercent']:.2f}% to {new['cpuOneCorePercent']:.2f}% "
            f"of one logical core, excluding Edge processes. The p95 frame interval increased from {old['frameIntervalP95Ms']:.2f} to {new['frameIntervalP95Ms']:.2f} ms. "
            f"A separate WGC observation captured {edge['capturedFrames']:,} frames through fullscreen and restore. "
            f"During the transition, {edge['transitionPixelFrames']} frame showed a different pixel. The expected color returned after restore.")
    if '0.26.3' in history:
        comparison = history['0.26.3']['rustDecoderComparison']
        cdp = history['0.26.3']['tabScreenshotParity']
        lines.append(
            f"- **v0.26.3 internal tab decoder.** The paired comparison with v0.26.2 matched {comparison['parity']['matched']:,} cases for returned data, WinCrypt fallback and bounds. "
            f"On {comparison['parity']['discardedScratchDifferencesOnFailure']} rejected inputs, discarded scratch bytes differed after a zero return. "
            f"The Rust decoder made no heap requests across {len(comparison['cases'])} synthetic frames. "
            f"The {len(cdp['cases'])} Chromium screenshot responses from synthetic pages matched over {cdp['totalPixels']:,} decoded pixels.")
    return '\n\n'.join(lines) if history else ''

def current_cursor_ui():
    """Keep this single-display fixture separate from the shipping EXE suite."""
    try:
        receipt = read('qa-cursor-ui/result.json')
        paths = ('src/main.cpp', 'src/Mirror.cpp', 'src/Mirror.h', 'src/ScreenCursorGuard.h', 'src/Preferences.h',
                 'tests/mirror_cursor_guard_regression.cpp', 'tests/cursor_ui_integration.py', 'tests/run-cursor-ui.ps1')
        if (receipt['sourceSha256'] != {name: sha256(name) for name in paths}
                or receipt['fixtureSha256'] != sha256('artifacts/qa-cursor-ui/QuietShare-Cursor-UI-Test.exe')
                or not receipt['syntheticOutput'] or not receipt['syntheticClipApi'] or receipt['physicalTwoDisplayTest']
                or receipt['failed'] or receipt['passed'] < 91 or receipt['passed'] != len(receipt['checks'])
                or not receipt['checks'].get('Live tab switch keeps the lock on the original projector')
                or not receipt['checks'].get('Switching back honors a live mouse opt-out')
                or not all(receipt['checks'].get(kind + ' starts with the lock and release button visible')
                           for kind in ('Window', 'Built-in tab'))
                or not all(receipt['checks'].values())):
            return None
        return {'includedInCurrentCounts': False, 'passed': receipt['passed'],
                'reportSha256': sha256('artifacts/qa-cursor-ui/result.json'), 'checks': receipt['checks']}
    except (OSError, ValueError, KeyError, TypeError):
        return None


def current_edge_guard():
    """Include the optional live test only when it matches this exact build."""
    try:
        receipt = read('qa-edge-window-guard/result.json')
        paths = ('src/Mirror.cpp', 'src/Mirror.h', 'src/ScreenCursorGuard.h', 'src/Privacy.cpp', 'tests/mirror_render_regression.cpp')
        if (receipt['sourceSha256'] != {name: sha256(name) for name in paths}
                or receipt['fixtureSha256'] != sha256('artifacts/qa-mirror/mirror-render-regression.exe')
                or receipt['scriptSha256'] != sha256('tests/edge_window_guard_integration.py')):
            return None
        runs = receipt['runs']
        actions = {'systemCommand', 'showMinNoActivate', 'minimize', 'hide'}
        if [item['mode'] for item in runs] != ['normal', 'fullscreen', 'maximized']:
            return None
        for item in runs:
            if (item['failed'] or not item['sameWindow'] or item['passed'] < 20
                    or set(item['recoveryMs']) != actions or set(item['postRecoveryFrames']) != actions
                    or min(item['postRecoveryFrames'].values()) < 5):
                return None
        return {'includedInCurrentCounts': False,
                'reportSha256': sha256('artifacts/qa-edge-window-guard/result.json'),
                'runs': [{key: item[key] for key in ('mode', 'passed', 'recoveryMs', 'postRecoveryFrames')}
                         for item in runs]}
    except (OSError, ValueError, KeyError, TypeError):
        return None


def main():
    inventory = read('release-inventory.json')
    production = read('production-integration.json')
    workspace = read('workspace-integration.json')
    presentation = read('presentation-integration.json')
    reading_meeting = read('reading-meeting-integration.json')
    shutdown = read('capture-shutdown.json')
    life = read('lifecycle-check.json')
    browser = read('qa-browser/browser-regression.json')
    settings = read('qa-settings/settings-regression.json')
    upgrade = read('settings-browser-upgrade.json')
    resources = read('browser-resource-regression.json')
    ram_pdf_history = read('ram-pdf-history-integration.json')
    scrolling = read('browser-scrolling-integration.json')
    navigation_picker = read('navigation-picker-integration.json')
    handoff = read('update-handoff.json')
    history = historical_evidence()
    edge_guard = current_edge_guard()
    cursor_ui = current_cursor_ui()
    wake = read('qa-frame-wake/frame-wake-regression.json')
    wake_binding = read('qa-frame-wake/frame-wake-source.json')
    decoder = read('qa-tab-decoder/tab-decoder-regression.json')
    documentation = read('docs-regression.json')
    manuals = read('manuals-regression.json')
    scrollbar = read('scrollbar-check.json')
    local_ui = read('local-qa-report.json')
    guard = read('qa-mirror-window-guard/mirror-window-guard-regression.json')
    cursor = read('qa-mirror/mirror-cursor-guard-regression.json')
    assert cursor['syntheticClipApi'] and not cursor['physicalTwoDisplayTest']
    assert cursor['syntheticPointerMotion'] and cursor['passed'] >= 166 and not cursor['failed']
    for expected in ('right edge rejects x=1920', '8268 right crossings', 'live WGC watchdog repairs',
                     'external window blocks the first right pixel', 'built-in tab blocks the first right pixel',
                     'all movement workers retired'):
        assert any(item['name'].startswith(expected) and item['passed'] for item in cursor['checks']), expected
    assert any(item['name'].startswith('live switch to tab') and item['passed'] for item in cursor['checks'])
    newtab = read('qa-browser-newtab/browser-newtab-fixture.json')
    actual_hash = sha256('dist/QuietShare.exe')
    qa_hash = sha256('build/QuietShare-QA.exe')
    assert inventory['passed'] and inventory['version'] == VERSION
    for name, payload in inventory['files'].items():
        assert sha256('dist/' + name) == payload['sha256'], name
    assert production['exeSha256'] == life['exeSha256'] == actual_hash
    assert workspace['exeSha256']==actual_hash and not workspace['failure'] and workspace['failed']==0
    assert presentation['exeSha256']==actual_hash and presentation['failed']==0
    assert reading_meeting['exeSha256']==actual_hash and reading_meeting['failed']==0 and not reading_meeting['failure']
    assert shutdown['exeSha256']==actual_hash and shutdown['failed']==0
    assert not production.get('failure') and not life.get('failure'), 'Incomplete shipping integration evidence'
    assert browser['exeSha256']==actual_hash and not browser['failure']
    assert upgrade['exeSha256']==actual_hash and upgrade['failed']==0 and not upgrade['failure']
    assert resources['exeSha256']==actual_hash and resources['failed']==0
    assert ram_pdf_history['exeSha256']==actual_hash and ram_pdf_history['failed']==0 and not ram_pdf_history['failure']
    assert scrolling['exeSha256']==actual_hash and scrolling['failed']==0 and not scrolling['failure']
    assert navigation_picker['exeSha256']==actual_hash and navigation_picker['failed']==0 and not navigation_picker['failure']
    assert handoff['exeSha256']==actual_hash and handoff['setupSha256']==sha256('dist/QuietShare-Setup.exe') and handoff['failed']==0 and not handoff.get('failure')
    assert wake['failed']==0 and wake['passed']>30
    for path, expected in wake_binding.items():
        if path!='testBinarySha256':assert sha256(path)==expected, path
    assert sha256('artifacts/qa-frame-wake/frame-wake-regression.exe')==wake_binding['testBinarySha256']
    assert decoder['failed']==0 and decoder['passed']>=2935 and all(decoder['rustChecks'].values())
    assert decoder['pipeline']['failed']==0 and all(0<item['rustCombinedMs']<item['combinedMs'] for item in decoder['pipeline']['cases'])
    for path, expected in decoder['sourceSha256'].items():
        assert sha256(path)==expected, path
    assert sha256('artifacts/qa-tab-decoder/tab-decoder-regression.exe')==decoder['fixtureSha256']
    assert sha256('build/rust-tab-decoder/release/libquietshare_tab_decoder.a')==decoder['librarySha256']
    assert documentation['failed']==manuals['failed']==0 and manuals['version']==VERSION
    for path, expected in documentation['sourceSha256'].items():
        assert sha256(path)==expected, path
    for name, details in manuals['files'].items():
        assert sha256('docs/'+name)==details['sha256'], name
    assert settings['testedBinarySha256'] == scrollbar['testedBinarySha256'] == qa_hash and not settings['failure']
    assert local_ui['passed'] and local_ui['applicationVersion'] == VERSION
    local_binary = next(item for item in local_ui['checks'] if item.get('check') == 'binary.x64PE')
    assert local_binary['details']['sha256'] == actual_hash, 'Local UI evidence predates shipping binary'
    qa_timestamp = (ROOT/'build/QuietShare-QA.exe').stat().st_mtime_ns
    for capture, details in local_ui['captures'].items():
        path = ROOT/'artifacts'/capture
        assert path.stat().st_mtime_ns >= qa_timestamp, capture
        assert sha256(path) == details['sha256'], capture
    for folder in ('qa-visible', 'qa-excluded', 'qa-storage'):
        assert (ROOT/'artifacts'/folder/'diagnostics.json').stat().st_mtime_ns >= qa_timestamp, folder
    assert guard['physicalTwoDisplayTest'] is False
    for path, expected_hash in newtab['sourceSha256'].items():
        assert sha256(path) == expected_hash, path
    assert sha256('artifacts/qa-browser-newtab/browser-newtab-fixture.exe') == newtab['fixtureSha256']
    for preview in newtab['screenshots']:
        assert sha256('artifacts/qa-browser-newtab/' + preview['name']) == preview['sha256']
    assert (ROOT/'artifacts/qa-installer-smoke/installer-smoke.json').stat().st_mtime_ns >= max(
        (ROOT/'dist/QuietShare.exe').stat().st_mtime_ns,
        (ROOT/'dist/QuietShare-Setup.exe').stat().st_mtime_ns), 'Installer evidence predates release binaries'
    # These native fixtures do not carry a product EXE hash. Bind their fresh
    # reports to rebuilt fixture binaries and current sources before packaging.
    native_bindings = {}
    native_sources = sorted([*ROOT.glob('src/*.cpp'), *ROOT.glob('src/*.h')])
    for folder, stem, fixture in (
        ('qa-preferences', 'preferences-regression', 'preferences_regression.cpp'),
        ('qa-diagnostic-history', 'diagnostic-history-regression', 'diagnostic_history_regression.cpp'),
        ('qa-workspace', 'workspace-regression', 'workspace_regression.cpp'),
        ('qa-mirror', 'mirror-regression', 'mirror_regression.cpp'),
        ('qa-mirror', 'mirror-render-regression', 'mirror_render_regression.cpp'),
        ('qa-mirror', 'mirror-cursor-guard-regression', 'mirror_cursor_guard_regression.cpp'),
        ('qa-frame-wake','frame-wake-regression','frame_wake_regression.cpp'),
        ('qa-mirror-window-guard', 'mirror-window-guard-regression', 'mirror_window_guard_regression.cpp'),
        ('qa-projection-notice', 'projection-notice-regression', 'projection_notice_regression.cpp'),
        ('qa-updater', 'updater-regression', 'updater_regression.cpp'),
        ('qa-tab-decoder','tab-decoder-regression','tab_decoder_regression.cpp'),
        ('qa-reading-meeting', 'reading-meeting-regression', 'reading_meeting_regression.cpp'),
        ('qa-speech', 'speech-runtime-regression', 'speech_runtime_regression.cpp'),
        ('qa-workspace-profiles','workspace-profiles-regression','workspace_profiles_regression.cpp')):
        executable = ROOT/'artifacts'/folder/(stem + '.exe')
        report = ROOT/'artifacts'/folder/(stem + '.json')
        sources = [*native_sources, ROOT/'tests'/fixture]
        # Only the projection notice fixture includes the application entry
        # point. Other native fixtures do not compile main.cpp. Its shipping
        # behavior is bound separately to the production EXE and QA EXE hashes.
        compiled_sources=[path for path in sources if path.name!='main.cpp' or stem=='projection-notice-regression']
        assert executable.stat().st_mtime_ns >= max(path.stat().st_mtime_ns for path in compiled_sources), fixture
        assert report.stat().st_mtime_ns >= executable.stat().st_mtime_ns, report
        native_bindings[stem] = {'testBinarySha256': sha256(executable),
                                'reportSha256': sha256(report),
                                'sourceSha256': {path.relative_to(ROOT).as_posix(): sha256(path) for path in sources}}
    reports = [
        ('Content / file policy','qa-content/content-regression.json'),
        ('Bounded fixed-field diagnostic journal / restart / corruption','qa-diagnostic-history/diagnostic-history-regression.json'),
        ('Shipping continuous PDF / private JSON error export','ram-pdf-history-integration.json'),
        ('Shipping web scrolling / native responsiveness / stalled renderer recovery','browser-scrolling-integration.json'),
        ('Shipping preview discovery / direct Settings / picker sorting and wheel','navigation-picker-integration.json'),
        ('Workspace / encrypted history / editing','qa-workspace/workspace-regression.json'),
        ('Preferences / atomic shortcuts / validation','qa-preferences/preferences-regression.json'),
        ('Workspace profiles / encrypted bounds / atomic recovery','qa-workspace-profiles/workspace-profiles-regression.json'),
        ('Tabs / lazy project tree','qa-documents/documents-regression.json'),
        ('Scintilla / Lexilla / PDFium','qa-viewers/viewer-regression.json'),
        ('WGC / canary / cancellation','qa-mirror/mirror-regression.json'),
        ('D3D11 production renderer / WARP','qa-mirror/mirror-render-regression.json'),
        ('Screen cursor guard / signed layouts / ownership / cleanup','qa-mirror/mirror-cursor-guard-regression.json'),
        ('Window capture event coalescing / modal deadlines / stale callbacks / privacy','qa-frame-wake/frame-wake-regression.json'),
        ('Source window / geometry / native move and resize guard','qa-mirror-window-guard/mirror-window-guard-regression.json'),
        ('Projection interruption / native shell notice','qa-projection-notice/projection-notice-regression.json'),
        ('Official update metadata / direct setup download / SHA-256 / cancellation','qa-updater/updater-regression.json'),
        ('Rust tab decoder / exact legacy parity / ABI boundaries / native benchmarks','qa-tab-decoder/tab-decoder-regression.json'),
        ('Native UI / fixtures / DPAPI / resources','local-qa-report.json'),
        ('Release PE / imports / embedded payloads','release-inventory.json'),
        ('Shipping EXE / script lifecycle','lifecycle-check.json'),
        ('Shipping workspace / recent / editing / size','workspace-integration.json'),
        ('Shipping quick switch / encrypted presentation sets / recovery','presentation-integration.json'),
        ('PDF cues / encrypted notebook / provider VTT / exports','qa-reading-meeting/reading-meeting-regression.json'),
        ('Optional CPU runtime / integrity / cancellation / speech fixtures','qa-speech/speech-runtime-regression.json'),
        ('Shipping PDF tools / notebook / preview preference','reading-meeting-integration.json'),
        ('Real WGC / repeated process shutdown','capture-shutdown.json'),
        ('Native scrollbar / separate QA EXE','scrollbar-check.json'),
        ('Shipping EXE / multi-view integration','production-integration.json'),
        ('Optional browser / rendered WGC surface / lifecycle','qa-browser/browser-regression.json'),
        ('New tab / synthetic DOM and rendering only','qa-browser-newtab/browser-newtab-fixture.json'),
        ('Tabbed Settings / validation / shortcuts / opacity / scrolling','qa-settings/settings-regression.json'),
        ('Settings categories / encrypted profiles / real browser crash recovery','settings-browser-upgrade.json'),
        ('Busy web feeds / bounded native refresh / hidden reader isolation','browser-resource-regression.json'),
        ('Installer / upgrade / uninstall / rollback','qa-installer-smoke/installer-smoke.json'),
        ('Real setup CLI / parent wait / in-place restart / unsaved draft preservation','update-handoff.json'),
        ('Bilingual guides / recovery code coverage / source links','docs-regression.json'),
        ('PDF manuals / Unicode / source fingerprints / page structure','manuals-regression.json')]
    suites=[]
    for name,path in reports:
        data=read(path)
        assert not data.get('failure'), (name, data.get('failure'))
        items=checks(data)
        if not items: # Mirror reports retain aggregate counts, with no private pixels/content.
            passed,failed=data['passed'],data['failed']
        else:
            passed=sum(item['status']=='PASS' for item in items)
            failed=sum(item['status']=='FAIL' for item in items)
        assert passed and not failed, (name,failed)
        suites.append({'name':name,'passed':passed,'failed':failed,
                       'notTested':sum(item['status']=='NOT TESTED' for item in items),'checks':items})
    total=sum(suite['passed'] for suite in suites)
    viewer=read('qa-viewers/viewer-regression.json')
    mirror=read('qa-mirror/mirror-regression.json')
    probe_env=os.environ.copy();probe_env.pop('PSModulePath',None)
    controllers=json.loads(subprocess.check_output([shutil.which('pwsh.exe') or 'powershell.exe','-NoProfile','-Command',
        'Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion | ConvertTo-Json -Compress'],
        env=probe_env,text=True))
    if isinstance(controllers,dict):controllers=[controllers]
    gpu_text='; '.join(f"{item['Name']} (driver {item['DriverVersion']})" for item in controllers)
    evidence={'version':VERSION,'platform':'win-x64','windowsBuild':sys.getwindowsversion().build,
              'baselineV03':{'nativeUI':179,'content':60,'lifecycle':29,'scrollbar':17,'releasePE':7,'status':'PASS before changes'},
              'passed':total,'failed':0,'suites':suites,'files':inventory['files'],
              'authenticode':inventory['authenticode'],'monitorCount':mirror['monitorCount'],
              'actualWgcCanary':mirror['actualWgcCanary'],'canaryElapsedMs':mirror['canaryElapsedMs'],
              'nativeSourceBindings':native_bindings,
              'longSession':{'status':'NOT RUN','reason':'No new physical receiver or long session soak requested; historical v0.9.1 soak is excluded from current release evidence and counts'},
              'sourceWindowGuard':guard,
              'cursorUiSupplement':cursor_ui,
              'externalWindowRecovery':edge_guard,
              'historicalEvidence':history,
              'rustTabDecoder':decoder,
              'optionalSpeech':read('qa-speech/speech-runtime-regression.json'),
              'readingMeetingResources':reading_meeting.get('metrics',{}),
              'listedVideoControllers':controllers,
              'pdfCooperativeBudgetMs':750,'pdfStressObservedMs':viewer['renderBudgetTestMilliseconds'],
              'browser':{'metrics':browser['metrics'],'notTested':browser['notTested'],'profile':'Separate local profile; never exported'},
              'settingsInteraction':{'metrics':settings.get('metrics',{}),'method':'Owned native-window wheel/focus/click messages; no physical touchpad observation'},
              'resourceProfiles':{'targetFps':[15,30,60],'fallbackPollIntervalMs':[33,16,8],'idleWatchdogMs':250,
                  'externalWindowScheduler':'WGC frame messages and one-shot high-resolution deadlines',
                  'default':'Performance 60','wgcProducerRate':'Not forced; profiles cap app polling/copy/render work',
                  'userReportedExtendFpsApprox':60,'physicalExtendIndependentlyVerified':False},
              'screenshots':'Native renderer with synthetic data in a separate QA build; not HTML mockups or receiver evidence'}
    cursor_detail = ''
    if cursor_ui:
        cursor_detail = (
            f" An additional {cursor_ui['passed']} checks exercised the active presentation board in English and "
            "Vietnamese at five window sizes, including 430 x 320. They confirmed actual preview frames from "
            "an owned external window and local WebView2 tabs, live switching with the lock on and off, the F8 handler, opt-out in "
            "a read-only profile and close during sharing. The separate UI test executable uses a simulated "
            "destination and cursor boundary. These supplemental checks are excluded from the suite total.")
    edge_detail = ''
    if edge_guard:
        timing = [value for item in edge_guard['runs'] for name, value in item['recoveryMs'].items() if name != 'hide']
        edge_detail = (
            " A separate isolated Edge run restored normal, fullscreen and maximized windows. "
            f"All nine minimize actions recovered the expected source pixels in {min(timing)} to {max(timing)} ms. "
            "All three persistent hides recovered after the transition grace period. The page stayed visible and "
            "continued producing frames. These optional checks use a local animated page and are excluded from the suite total.")
    internal = ROOT/'artifacts/qa-release'
    internal.mkdir(parents=True,exist_ok=True)
    (internal/f'test-evidence-v{VERSION}.json').write_text(json.dumps(evidence,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    rows='\n'.join(f"| {s['name']} | {s['passed']} | 0 | PASS |" for s in suites)
    hashes='\n'.join(f"| `{name}` | {file['bytes']:,} | `{file['sha256']}` |" for name,file in inventory['files'].items())
    decoder_summary = ('- **Internal tab decoder.** The Rust decoder uses one 16 KiB ASCII stack buffer and the existing C ABI. '
                       'Cargo and native tests cover UTF-16, block boundaries, padding and the WinCrypt fallback. '
                       'The handwritten C ABI is outside the generated bridge model of rust-anything 1.5.1. No CLI gate pass is claimed.')
    report=f'''# QuietShare v{VERSION} - Test report

Build and automated validation completed on Windows build {evidence['windowsBuild']} x64. **{total} checks PASS, 0 FAIL.** Physical receiver sign-off remains **NOT TESTED**. The original v0.3 baseline passed before changes; its results are retained in the sanitized evidence.

Host video controllers: {gpu_text}. WGC captured the enumerated desktop display; D3D renderer readback used WARP software. A physical destination and its controller mapping were not observed.

## Reproduce

Requires Windows, Python 3, MinGW-w64 GCC 13.1.0 (or compatible x64 toolchain) and internet for the pinned dependency bootstrap. The installed application itself runs offline.

```powershell
.\\build.ps1 -CompilerRoot "C:\\path\\to\\mingw64\\bin"
.\\tests\\run-all.ps1 -CompilerRoot "C:\\path\\to\\mingw64\\bin"
.\\package.ps1
```

`run-all.ps1` serializes GUI tests because the product is single-instance. Pixel checks measure edit/read changes in the native tab/toolbar rows below the caption; read-only state and control behavior are checked independently. White PDF paper is preserved and checked separately from the dark shell.

## Shared window recovery

The native test minimizes and hides a separate process's window. It checks the original WGC session, rendered pixels, a single Windows alert request, refusal to restore, later manual recovery and Stop. Alert requests are intercepted. No physical audio output, global keyboard input, authenticated Canva or Logiscool session or audience display was tested.{edge_detail}

## Mouse on the source screen

The cursor suite exercises the real movement callback on its worker thread using a private window and simulated pointer and clip calls. It tests 8,268 attempts to cross the right boundary across six layouts, including the first outside pixel, fast flicks during a focus change, diagonal motion and stale successful clip reports. It also covers other edges, the taskbar, signed and portrait coordinates, three displays, competing clips, denied calls, retries and 1,000 start/stop cycles. A real WGC session with a synthetic destination checks the right edge while minimized, with pointer capture on and off, and checks teardown on a source switch, output removal, suspend and close. These tests send no global mouse movement and do not verify a physical second display.{cursor_detail}

## Automated results

| Suite | PASS | FAIL | Result |
|---|---:|---:|---|
{rows}
| **Total** | **{total}** | **0** | **PASS** |

Detailed sanitized check names and payload metadata: [test-evidence-v{VERSION}.json](test-evidence-v{VERSION}.json). Raw fixtures, pixels, temporary profiles and diagnostics are local-only and excluded from Git and the portable package; temporary payloads can be cleaned after the final evidence is exported.

## What the checks establish

- **Core and persistence:** native plaintext script, Unicode DPAPI autosave/restart, corrupt-note recovery, single instance, editable text/code with explicit save, image orientation/transparency/zoom/pan and script preservation. Installer smoke installs, upgrades, rolls back and uninstalls in a fixed fixture, checks exact payload hashes, and verifies that the actual account's files, notes, shortcuts and registry are unchanged.
- **Tabs and project:** eight files plus script in the shipping EXE, invalid-file isolation, canonical case-insensitive deduplication, explicit reload/keep, close/middle-click/close-all, per-tab scroll/zoom/page, lazy folder expansion and hidden/heavy-directory filtering. Shipping checks cover two-level expansion, Enter file/folder actions, Ctrl+B, persistent side-by-side tree/content at narrow and medium widths, preserved branches on file/tab changes, splitter dragging and preferred-width recovery after resizing. Reparse/junction recursion and enumeration/tab/memory limits are checked in native module fixtures.
- **Code:** actual Scintilla class and Lexilla token-style IDs for Python, C++, JS, JSON, HTML and CSS; distinct comments/keywords/strings, contrast at least 4.5:1, Unicode/UTF-16 BOM input, line numbers, wrapping/find, Ctrl+wheel/reset and unknown-text null-lexer fallback. No code is executed.
- **PDF:** PDFium rendering inside the native canvas, 1-page and 120-page documents, image-only and mixed text/image PDFs, Vietnamese text-layer search/selection, invalid/password documents, zoom/fit/navigation/pan, 40 open/render/close cycles, bitmap/GDI release and recovery after size/time limits. Cross-thread sent close during render/find safely cancels; nested replacement/page/state changes are rejected until the active PDF call unwinds.
- **Focus and UI:** a minimal command strip with tabs and Windows caption hidden in F11; restored caption and user preferences on exit, compact exit action, overflowing tabs and content below controls at 826x553 and 430x320. Independent activity/tab/toolbar/status toggles, a protected Layout menu, local preference persistence and reset are exercised in the shipping EXE. Shell layouts cover VI/EN at simulated 96/120/144/192 DPI (320 normal-page/state combinations and 40 focus combinations), including the optional browser's off state. These are logical-scale tests, not physical multi-DPI monitor observations. The QA build captures native views of the pages, code, images, PDF, empty/error/masked states and focus for review.
- **Production privacy:** all four QA command-line switches are rejected by the shipping EXE. The separately compiled QA EXE uses only synthetic data. Production integration requires the actual WGC gate; F8 hides every host, tab/path/project/find surface and returns zero for gated numeric diagnostics. Ctrl+Tab/Shift+Tab/W travel through the real message loop using keyboard state shared only with the test-owned app; no global physical keystrokes are injected.
- **Recall:** the shipping Ctrl+Alt+Q handler is exercised through PID-bound WM_HOTKEY messages. Hidden/minimized restoration preserves foreground focus, keeps the unpinned style, retains capture exclusion, restores the real WGC gate and never clears F8 masking. Any required preflight is queued after restoration. Physical shortcut delivery while using another application is not part of these automated message tests.
- **Native pickers and Settings:** the shipping EXE opens capture-protected file/project pickers, multi-opens actual fixture files and loads a project tree on this host's single display. Battery and unrelated device notifications preserve the dialog; F8 closes it and locks content. Exact manual 37 / 91 pt input and invalid-size rejection with a hidden status bar are tested. The separate synthetic Settings suite covers native scrolling/clipping, focus-into-view handlers, 8-200 pt and 25-400% manual input, inline validation, category-based controls, layout reset and the Display shortcut. Caret-at-end on focus/first click, native subsequent editing, small wheel packets, fractional motion, reversal and edge clamping are covered. Shipping tab-strip checks compare a whole notch with ten and 120 smaller packets on each axis and preserve active-tab visibility. Settings moves existing rows in a deferred native batch instead of refreshing the document/browser workspace for each wheel packet. The removed font slider is absent. These HWND tests do not claim physical touchpad, Tab or pointer delivery.
- **WGC:** real positive-control capture sees an unprotected marker, then protected capture excludes it while public checkerboard pixels remain visible. Canary PASS on {mirror['monitorCount']} enumerated display, observed {mirror['canaryElapsedMs']} ms. Black/ambiguous/partial/invalid frames fail. Affinity loss, uncovered private popups, state invalidation, UI cancellation and synchronous close during WinRT initialization revoke confidence safely. The tools popup owns WDA 0x11 before it appears; real WGC tests confirm verification stays valid while open and after Esc. Only exact registered public monitor lists use the public-popup exception.
- **Capture pacing and resources:** Saver/Balanced/Performance cap projection processing at 15/30/60 FPS. External-window WGC arrivals wake the UI thread through a coalesced message, with a high-resolution one-shot deadline to retain fractional cadence without catch-up bursts. A 250 ms watchdog still validates safety and drains a pending frame, including static resize recovery. Fresh privacy and source-identity checks precede each presentation. Unsupported event/timer setup retains the 33/16/8 ms polling fallback, also used by screen capture. Performance 60 is the default, and profiles can change during projection. The independent 250 ms display-affinity/topology guard remains. These limits govern application processing, not the Windows WGC producer or website memory, and do not guarantee actual FPS. Shipping checks cover local preference V3 persistence with V1/V2 migration. Physical two-monitor FPS and latency were not independently measured on this one-monitor host.
{decoder_summary}
- **Browser verification during projection:** a same-owner/source mounted browser proof preserves the existing capture, destination and projector while presentation stays frozen on its last safe public frame. The positive control and two consecutive excluded frames still run. Canary unmount/destruction and DWM flush precede a compositor QPC timestamp barrier; queued positive/checker frames at or before that barrier cannot reach output. Focused native-state and frame-timestamp regressions cover preservation, cancellation, no automatic resurrection and stale-frame rejection. Failed/unsafe proofs still stop and lock output. The actual browser WGC proof is exercised on this host; the complete simultaneous browser-plus-physical-projector sequence remains unverified without a second display.
- **File icons and screen identity:** Explorer caches its type-icon image list per DPI, with distinct code/language/config/image/PDF/folder icons and matching document-tab icons. Native tests cover image-list reuse/replacement and folder expansion state. Display labels use the Windows display number, primary role and the current window's monitor, retaining distinct source/destination defaults even at equal resolutions. Single-monitor live identity is tested; the physical dual-monitor label mapping still needs receiver-side observation.
- **Optional browser:** the shipping EXE starts with browsing off and creates no web profile until explicit enable. The actual WebView2 SVG marker passes positive and excluded WGC capture; native black backing cannot satisfy its positive test. Local HTTP fixtures exercise navigation, Back/Forward/Reload, popup/script/credential-dialog suppression, geolocation denial, F8, actual background suspension/resume, process exit on disable, pending-enable cancellation, separate-profile cookies, restart-default-off and offline readers without the loader. Input checks cover domains, URLs, localhost ports, Vietnamese/emoji UTF-8 queries and unsafe-scheme rejection. Shipping checks observe explicit address-bar Vietnamese Google search and public HTTPS navigation. A separate synthetic New Tab DOM/render fixture covers add/edit/remove, persistence, unsafe URL rejection and VI/EN previews; its simulated gate is not privacy proof. Cold start plus browser canary on this host was {browser['metrics']['coldStartAndCanaryMs']} ms. Public ChatGPT HTTPS load observed: {browser['metrics'].get('chatgptPublicHttpsLoaded',False)}; public Google search HTTPS load observed: {browser['metrics'].get('googleSearchPublicHttpsLoaded',False)}. Authenticated ChatGPT messages, third-party OAuth, client certificates and clean-machine missing-runtime behavior are not verified. User web data and raw profiles are excluded from exported evidence and Git.
- **D3D11:** the production shader/swapchain renderer presents a synthetic public texture using WARP, with framebuffer readback for aspect-preserving letterbox/pillarbox, blanking and owned GPU resource release. This is real software D3D rendering, not evidence of a physical destination screen.
- **Source containment:** the current native fixture covers geometry and real HWND move/resize lifecycle to keep the controller within the verified source work area before Windows applies a position, including near-edge moves, resize, maximize and restore. Minimized owners remain permitted. These checks use synthetic monitor geometry and do not reproduce the reported TV disappearance or establish its cause.
- **Session lifetime:** the native clock checks cross the former five-minute boundary, ten minutes, one hour and 24 hours with visible and minimized owners. Affinity loss still stops output and releases the scoped execution request. Native notice checks cover a persistent translated caption, taskbar/sound requests, stale/duplicate rejection, intentional Stop/F8, and no focus or window restoration. The native request restores earlier thread execution flags; deliberate user sleep is not overridden. No new real-time soak or physical receiver test was run for this release. The historical v0.9.1 720-second run is excluded from the current evidence and check count.

{historical_summary(history)}

## PASS / FAIL / NOT TESTED matrix

| Area | Status | Evidence / boundary |
|---|---|---|
| Current Windows x64 build, all automated suites | PASS | {total} checks, final binaries and embedded installer payloads match |
| Native UI screenshots and compact layouts | PASS | Actual native renderer; harmless synthetic data; no simulated HTML screens |
| WDA apply/readback and actual local WGC canary | PASS | Protected/unprotected controls; same WGC capture method |
| Synthetic failure classification and cancellation | PASS | No manual physical-Duplicate claim |
| Two real monitors in Extend with an observed receiver | NOT TESTED | Only {mirror['monitorCount']} display enumerated on the test host |
| Physical Duplicate, disconnect/reconnect, source/destination switch | NOT TESTED | Fail-closed code and synthetic checks exist; no hardware observation |
| Zoom / Meet / Teams / OBS receiving side | NOT TESTED | API acceptance/canary does not certify another capture path |
| Physical keyboard, Explorer drag/drop, modal folder-picker keyboard | NOT TESTED | Message/HDROP/controller paths tested, no human device interaction |
| Real 125/150/200% monitors and cross-monitor DPI changes | NOT TESTED | Simulated logical shell geometry only |
| Clean machine, standard non-admin account, Windows 10, ARM64 emulation | NOT TESTED | Per-user/asInvoker implementation and isolated current-host smoke only |
| Actual account installation | NOT TESTED | User account payload/notes/registry preserved; no production install performed |
| Resistance to reverse engineering | NOT TESTED | Native optimized/stripped release; no unbreakable protection claim |

## Limits

- Projection requires two Extend displays on the same GPU, different source/destination and the whole private window on the verified source. Duplicate, unknown topology, failed or invalidated verification, uncovered private surfaces and capture/device changes lock content and stop output. No override toggle is provided. External cameras and other OS/driver capture paths are outside the verified scope.
- PDF renders one active full page, capped at 64 MiB source, 10,000 pages and 16 million rendered pixels / 64 MiB bitmap. Optional visible-row thumbnails have a separate 12-image / 2 MiB RAM cache released on hide. Bookmarks and script-page links use encrypted local metadata. Password PDFs, rotation and OCR are unsupported.
- Optional Whisper Small recognition ran locally against one English sample and one Vietnamese Google FLEURS validation clip. The sanitized evidence records observed durations and the single-clip word error rate. These fixtures do not establish accuracy across accents, noisy rooms or real multi-speaker meetings. Recognition uses two background CPU threads, a 2 GiB process memory ceiling, explicit setup and cancellation. No actual meeting participants or microphone input were recorded for this test.
- The 750 ms PDF budget is **cooperative**, not a hard real-time deadline. The stress fixture took **{viewer['renderBudgetTestMilliseconds']} ms** before rejecting unfinished output and recovering. A PDFium call may overrun a checkpoint.
- The EXE and Setup are **NotSigned** according to Windows Authenticode inspection. No signing certificate is bundled. Bundled DLLs are pinned AMD64 files and direct PE imports are Windows system libraries; clean-machine compatibility remains unverified.

## Final payload hashes

| File | Bytes | SHA-256 |
|---|---:|---|
{hashes}

Installer RCDATA 301-306 matches the portable EXE, four DLLs and full redistribution notices byte for byte. Only the 195 KB WebView2 loader is bundled; the shared Evergreen Runtime is separate and optional for offline readers. The portable ZIP is checked against every staged release file before publication. The current bilingual guides and sharing handbook are bundled; old Git releases/history are retained.
'''
    (internal/f'TEST_REPORT_v{VERSION}.md').write_text(report,encoding='utf-8')
    print(f'Internal validation exported: {total} PASS, 0 FAIL; shipping EXE {actual_hash}')

if __name__=='__main__':
    main()
