"""Optional live Edge source regression. Run tests/run-mirror.ps1 first.

Only a uniquely titled local page in a new Edge profile is touched. The
native fixture observes actual WGC output on one display and records sound
requests without playing them. No global keyboard or mouse input is sent.
"""
from pathlib import Path
from ctypes import byref, create_unicode_buffer, POINTER, wintypes
import hashlib
import json
import os
import re
import subprocess
import tempfile
import time
import uuid

import lifecycle_regression as native

ROOT = native.ROOT
U = native.USER32
U.IsZoomed.argtypes = [wintypes.HWND]
U.IsZoomed.restype = wintypes.BOOL
U.GetWindowRect.argtypes = [wintypes.HWND, POINTER(wintypes.RECT)]
U.GetWindowRect.restype = wintypes.BOOL
FIXTURE = ROOT / "artifacts/qa-mirror/mirror-render-regression.exe"
OUT = ROOT / "artifacts/qa-edge-window-guard"


def find_target(pid, title):
    matches = []

    @native.ENUM_PROC
    def visit(hwnd, _):
        if native.window_pid(hwnd) == pid:
            name = create_unicode_buffer(512)
            U.GetWindowTextW(hwnd, name, len(name))
            if title in name.value:
                matches.append(hwnd)
        return True

    U.EnumWindows(visit, 0)
    return matches[0] if len(matches) == 1 else None


def bounds(hwnd):
    rect = wintypes.RECT()
    if not U.GetWindowRect(hwnd, byref(rect)):
        raise RuntimeError("Cannot inspect the isolated source bounds")
    return [rect.left, rect.top, rect.right, rect.bottom]


def exercise(edge, mode):
    OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=OUT, prefix="edge-", ignore_cleanup_errors=True) as work:
        return run_profile(edge, mode, Path(work))


def run_profile(edge, mode, work):
    nonce = uuid.uuid4().hex
    title = "QuietShareGuard-" + nonce
    page = work / "fixture.html"
    page.write_text(f"""<!doctype html><title>{title}</title>
    <style>html,body{{margin:0;background:rgb(190,24,30)}}
    div{{height:20px;width:20px;background:white;animation:m 1s infinite alternate}}
    @keyframes m{{to{{transform:translateX(100px)}}}}</style><div></div>
    <script>
    function statusLabel() {{ document.title = "{title} " + document.visibilityState + "-page"; }}
    statusLabel();
    document.addEventListener("visibilitychange", statusLabel);
    </script>""", encoding="utf-8")
    # Keep this isolated browser on the PID we launch. Newer Edge versions
    # otherwise relaunch and leave the test watching the short-lived parent.
    arguments = [str(edge), "--user-data-dir=" + str(work / "profile"), "--no-first-run",
                 "--edge-skip-compat-layer-relaunch",
                 "--no-default-browser-check", "--disable-background-mode", "--disable-sync",
                 "--disable-features=msEdgeFirstRunExperience", "--disable-extensions"]
    if mode == "fullscreen":
        arguments += ["--start-fullscreen"]
    elif mode == "maximized":
        arguments += ["--start-maximized"]
    else:
        arguments += ["--window-size=900,650", "--window-position=20,20"]
    arguments += ["--new-window", page.as_uri()]
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 4  # SW_SHOWNOACTIVATE
    process = subprocess.Popen(arguments, startupinfo=startup, stdout=subprocess.DEVNULL,
                               stderr=subprocess.DEVNULL)
    try:
        deadline = time.monotonic() + 20
        hwnd = None
        while time.monotonic() < deadline and process.poll() is None:
            hwnd = find_target(process.pid, title)
            if hwnd and U.IsWindowVisible(hwnd):
                break
            time.sleep(0.1)
        if not hwnd or not U.IsWindowVisible(hwnd):
            raise RuntimeError("The isolated Edge window did not open")
        time.sleep(1)
        if find_target(process.pid, title) != hwnd:
            raise RuntimeError("The isolated Edge source changed before capture")
        start_maximized = bool(U.IsZoomed(hwnd))
        initial_bounds = bounds(hwnd)
        if mode == "maximized" and not start_maximized:
            raise RuntimeError("Edge did not enter the requested maximized state")
        if mode == "fullscreen" and initial_bounds != [0, 0, U.GetSystemMetrics(0), U.GetSystemMetrics(1)]:
            raise RuntimeError("Edge did not cover the primary display")
        result = subprocess.run([str(FIXTURE), "--guard-edge", str(hwnd), str(process.pid), nonce], timeout=40,
                                capture_output=True, text=True)
        print(result.stdout, flush=True)
        if result.returncode:
            raise RuntimeError(f"Edge guard fixture failed with {result.returncode}: {result.stderr}")
        events = re.findall(r"GUARD action=(\d+) elapsedMs=(\d+) resumed=1 alerts=1 restores=1", result.stdout)
        motion = re.findall(r"MOTION action=(\d+) frames=(\d+) visiblePage=1 hiddenPage=0", result.stdout)
        if (sorted(dict(events)) != list("0123") or sorted(dict(motion)) != list("0123")
                or find_target(process.pid, title) != hwnd):
            raise AssertionError("Incomplete recovery or a different Edge HWND")
        if bool(U.IsZoomed(hwnd)) != start_maximized or initial_bounds != bounds(hwnd):
            raise AssertionError(f"Edge placement changed in {mode}: {initial_bounds} -> {bounds(hwnd)}")
        names = ["systemCommand", "showMinNoActivate", "minimize", "hide"]
        return {"mode": mode, "bounds": initial_bounds, "sameWindow": True,
                "recoveryMs": {names[int(key)]: int(ms) for key, ms in events},
                "postRecoveryFrames": {names[int(key)]: int(count) for key, count in motion},
                "passed": result.stdout.count("PASS "), "failed": 0}
    finally:
        if process.poll() is None:
            hwnd = find_target(process.pid, title)
            if hwnd:
                U.PostMessageW(hwnd, 0x10, 0, 0)
            try:
                process.wait(timeout=8)
            except subprocess.TimeoutExpired:
                process.terminate()
                process.wait(timeout=5)


def main():
    candidates = [Path(os.environ[key]) / "Microsoft/Edge/Application/msedge.exe"
                  for key in ("ProgramFiles(x86)", "ProgramFiles", "LOCALAPPDATA") if key in os.environ]
    edge = next(path for path in candidates if path.is_file())
    sources = ["src/Mirror.cpp", "src/Mirror.h", "src/ScreenCursorGuard.h", "src/Privacy.cpp", "tests/mirror_render_regression.cpp"]
    if not FIXTURE.exists() or any((ROOT / name).stat().st_mtime_ns > FIXTURE.stat().st_mtime_ns for name in sources):
        raise RuntimeError("Build the current fixture with tests/run-mirror.ps1 before this test")
    report = {"method": "Isolated Edge local page, real WGC/D3D source pixel readback, intercepted Windows alert",
              "physicalDestination": "NOT TESTED", "authenticatedSites": "NOT TESTED",
              "sourceSha256": {name: hashlib.sha256((ROOT / name).read_bytes()).hexdigest() for name in sources},
              "scriptSha256": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
              "fixtureSha256": hashlib.sha256(FIXTURE.read_bytes()).hexdigest(),
              "runs": [exercise(edge, mode) for mode in ("normal", "fullscreen", "maximized")]}
    (OUT / "result.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(json.dumps(report["runs"]))


if __name__ == "__main__":
    main()
