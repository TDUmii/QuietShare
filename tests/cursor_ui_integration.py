"""Exercise the live presentation board with intercepted mouse calls.

Run tests/run-cursor-ui.ps1 on a single-display Windows desktop. The input
screen and WGC/D3D code are real. Only the test executable sees an additional
off-desktop target. This supplemental run never sends global mouse input.
"""
import ctypes
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import threading
import time
import uuid

import production_integration as api
from presentation_integration import mouse_bounds

U = api.USER32
OUT = api.ROOT / "artifacts/qa-cursor-ui"
EXE = OUT / "QuietShare-Cursor-UI-Test.exe"


def window_source(title, ready, done):
    """Keep an owned external HWND responsive while QuietShare captures it."""
    sample = U.CreateWindowExW(0x08040000, "STATIC", title, 0x80000000,
                               8, 8, 320, 180, None, None, None, None)
    if not sample:
        return
    try:
        U.ShowWindow(sample, 4)
        ready.set()
        msg = api.wintypes.MSG()
        while not done.wait(.01):
            while U.PeekMessageW(ctypes.byref(msg), None, 0, 0, 1):
                U.TranslateMessage(ctypes.byref(msg))
                U.DispatchMessageW(ctypes.byref(msg))
    finally:
        U.DestroyWindow(sample)


def main():
    if U.GetSystemMetrics(80) != 1:  # SM_CMONITORS
        raise RuntimeError("The off-desktop fixture requires one real display")
    if api.native.app_windows():
        raise RuntimeError("A QuietShare window is already open")
    profile = OUT / uuid.uuid4().hex
    profile.mkdir()
    env = dict(os.environ, LOCALAPPDATA=str(profile), TEMP=str(profile), TMP=str(profile))
    initial_clip = mouse_bounds()
    checks = {}

    def check(name, result):
        checks[name] = bool(result)
        print(("PASS " if result else "FAIL ") + name, flush=True)
        if not result:
            raise AssertionError(name)

    def ctl(identifier):
        return U.GetDlgItem(hwnd, identifier)

    def cmd(identifier):
        return api.send(hwnd, api.WM_COMMAND, identifier, timeout=15000)

    def query(identifier):
        return api.send(hwnd, api.QUERY, identifier, timeout=6000)

    def label(identifier):
        return api.native.control_text(ctl(identifier))

    def visible(identifier):
        return api.visible(ctl(identifier))

    def projector():
        return api.owned_popup(process.pid, "QuietSharePublicProjector")

    def held():
        return "Chuột ở màn nguồn" in label(293)

    def toggle():
        api.send(ctl(392), 0x00F5, timeout=8000)  # BM_CLICK

    def verify():
        return api.wait_for(lambda: api.send(hwnd, api.GATE, timeout=6000), 20)

    def start_screen(mark):
        cmd(139)
        cmd(141)
        cmd(381)
        check(mark + " picker alone does not project", visible(384) and visible(392) and not query(25))
        check(mark + " target is the off-desktop test output",
              U.GetSystemMetrics(80) == 1 and query(30) == 2 and api.send(ctl(161), 0x147) == 1)
        api.send(ctl(384), 0x186, 0)  # LB_SETCURSEL
        api.send(hwnd, api.WM_COMMAND, 384 | (1 << 16), ctl(384))  # LBN_SELCHANGE
        check(mark + " confirmation enabled", U.IsWindowEnabled(ctl(385)))
        U.PostMessageW(hwnd, api.WM_COMMAND, 385, 0)
        check(mark + " real WGC screen share starts",
              api.wait_for(lambda: query(25) and visible(293) and not visible(384), 18))

    def share_scoped_source(kind, title):
        mark = "Window" if kind == 382 else "Built-in tab"
        cmd(139)
        cmd(141)
        cmd(kind)
        check(mark + " picker shows the default lock before confirmation",
              visible(392) and label(392) == "Giữ chuột: Bật" and not query(25))
        listing = ctl(384)
        count = api.send(listing, 0x18B)
        if kind == 382:
            # Match our own unique title without retrieving unrelated window titles.
            key = ctypes.create_unicode_buffer(title)
            index = api.send(listing, 0x1A2, -1, ctypes.addressof(key))  # LB_FINDSTRINGEXACT
            check(mark + " exact owned source is listed", index < count < 10000)
        else:
            check(mark + " is the only tab in the isolated profile", count == 1)
            index = 0
        api.send(listing, 0x186, index)
        api.send(hwnd, api.WM_COMMAND, 384 | (1 << 16), listing)
        check(mark + " requires explicit confirmation", U.IsWindowEnabled(ctl(385)) and not query(25))
        U.PostMessageW(hwnd, api.WM_COMMAND, 385, 0)
        started = api.wait_for(lambda: query(25) and visible(293) and visible(392)
                               and held() and label(392) == "Thả chuột", 18)
        if not started:
            print(mark, "running, browser, board, preview:", [query(i) for i in (25, 10, 68, 67)],
                  "status, picker hint, control:", [(n, visible(n), ascii(label(n))) for n in (293, 388, 392)])
        check(mark + " starts with the lock and release button visible", started)
        target = projector()
        check(mark + " private preview receives a frame from the selected source",
              target and api.wait_for(lambda: query(67) and title in label(293), 12))
        check(mark + " first line shows lock before the source title",
              "Chuột ở màn nguồn" in label(293).splitlines()[0])
        cmd(107)
        check(mark + " language switch preserves source name and mouse state",
              title in label(293) and "Mouse on source" in label(293) and label(392) == "Release mouse")
        cmd(107)
        U.SetWindowPos(hwnd, None, 0, 0, round(430*scale), round(320*scale), 0x16)
        check(mark + " compact board keeps the lock status and control",
              api.wait_for(lambda: visible(392) and held() and "\n" not in label(293))
              and api.rect(ctl(293), hwnd)[2] <= api.rect(ctl(392), hwnd)[0])
        toggle()
        check(mark + " releases without interrupting the session",
              query(25) and projector() == target and label(392) == "Giữ chuột" and "Chuột tự do" in label(293))
        toggle()
        check(mark + " relocks without restarting the projector",
              held() and projector() == target and query(25))
        U.SetWindowPos(hwnd, None, 0, 0, round(840*scale), round(560*scale), 0x16)
        if kind == 383:
            cmd(154)
            cmd(190)
            check("Opening a second tab preserves the current projector",
                  api.wait_for(lambda: query(34) == 2 and query(12) and query(13)
                               and not query(37) and query(25) and projector() == target, 25))
            cmd(389)  # Browser menu > Share this tab
            check("Share this tab selects the second tab and shows the lock",
                  visible(392) and label(392) == "Giữ chuột: Bật" and api.send(ctl(384), 0x188) == 1)
            cmd(385)
            cmd(139)
            check("Live tab switch keeps the lock on the original projector",
                  api.wait_for(lambda: query(25) and projector() == target and query(67)
                               and "Tab 2" in label(293) and visible(392) and held(), 15))
            toggle()
            cmd(141)
            cmd(383)
            api.send(ctl(384), 0x186, 0)
            api.send(hwnd, api.WM_COMMAND, 384 | (1 << 16), ctl(384))
            cmd(385)
            check("Switching back honors a live mouse opt-out",
                  api.wait_for(lambda: query(25) and query(67) and projector() == target
                               and "Tab 1" in label(293) and "Chuột tự do" in label(293), 15))
            toggle()
            check("Relock after switching tabs is immediate", held() and query(25) and projector() == target)
        cmd(142)
        check(mark + " stop retires the control and the projector",
              not query(25) and not visible(392) and not projector() and mouse_bounds() == initial_clip)
        U.PostMessageW(hwnd, api.WM_COMMAND, 140, 0)
        check(mark + " privacy verification restored after stop", verify())

    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 4  # SW_SHOWNOACTIVATE
    process = subprocess.Popen([str(EXE)], cwd=OUT, env=env, startupinfo=startup)
    try:
        hwnd = api.wait_for(lambda: next(iter(api.native.app_windows(process.pid)), None), 12)
        check("owned UI window", hwnd)
        check("real WGC privacy preflight", verify())
        start_screen("Default")
        original = projector()

        def same_session():
            return query(25) and projector() == original

        check("locked status and release button visible",
              original and api.wait_for(lambda: held() and label(392) == "Thả chuột" and visible(392)))
        scale = U.GetDpiForWindow(hwnd) / 96
        for language in ("VI", "EN"):
            for width, height in ((430, 320), (540, 420), (680, 500), (840, 560), (1080, 780)):
                U.SetWindowPos(hwnd, None, 0, 0, round(width*scale), round(height*scale), 0x16)
                time.sleep(.1)
                state, action, footer = [api.rect(ctl(n), hwnd) for n in (293, 392, 291)]
                check(f"{language} live toggle fits {width}x{height}", visible(392)
                      and state[2] <= action[0] and action[3] <= footer[1] and same_session())
                if width == 430:
                    check(language + " compact status fits one line",
                          visible(295) and "\n" not in label(293) and "FPS" in label(293))
                    toggle()
                    check(language + " compact release preserves session",
                          label(392) in ("Giữ chuột", "Lock mouse") and same_session())
                    check(language + " compact release explicitly reports a free mouse",
                          ("Chuột tự do" if language == "VI" else "Mouse free") in label(293))
                    toggle()
                    check(language + " compact relock preserves session",
                          label(392) in ("Thả chuột", "Release mouse") and same_session())
            cmd(107)
        toggle()
        check("live release keeps the current projector", label(392) == "Giữ chuột" and not held() and same_session())
        toggle()
        check("live relock keeps the current projector", held() and same_session())
        cmd(107)
        check("English status, source and button are actionable",
              "Mouse on source" in label(293) and "Display " in label(293)
              and label(392) == "Release mouse" and same_session())
        cmd(107)
        cmd(203)
        check("projection settings agree with live status", "Bật" in label(392) and same_session())
        toggle()
        cmd(139)
        check("release from Settings immediately updates board", label(392) == "Giữ chuột" and not held() and same_session())
        toggle()
        prefs = profile / "QuietShare/preferences.dat"
        check("board selection saved", held() and struct.unpack("<36I", prefs.read_bytes())[35] == 1)
        cmd(141)
        cmd(383)
        cmd(386)
        check("cancelling a tab switch keeps screen and guard", same_session() and visible(392) and held())
        cmd(290)
        check("hiding preview does not release the mouse", same_session() and held())
        cmd(290)
        U.ShowWindow(hwnd, 7)
        time.sleep(.4)
        check("minimizing controller keeps projector and session", U.IsIconic(hwnd) and same_session())
        U.ShowWindow(hwnd, 4)
        check("restore retains the guard", api.wait_for(lambda: not U.IsIconic(hwnd) and held() and visible(392)) and same_session())
        cmd(140)
        check("checking a running session leaves the guard active", held() and same_session())
        cmd(142)
        check("Stop removes projector and live control", not projector() and not visible(392) and not held())
        U.PostMessageW(hwnd, api.WM_COMMAND, 140, 0)
        check("verification after stop", verify())
        title = "QuietShare-" + uuid.uuid4().hex + " test title" * 18
        ready, done = threading.Event(), threading.Event()
        source = threading.Thread(target=window_source, args=(title, ready, done), daemon=True)
        source.start()
        try:
            check("responsive external window ready", ready.wait(5))
            share_scoped_source(382, title)
        finally:
            done.set()
            source.join(5)
        check("external window retired", not source.is_alive())
        cmd(154)
        cmd(155)
        check("isolated built-in browser renders its local new tab",
              api.wait_for(lambda: query(10) == 2 and query(12) and query(13), 25))
        share_scoped_source(383, "Tab 1")
        cmd(154)
        cmd(155)
        check("isolated browser closes after the tab share", api.wait_for(lambda: not query(10)))
        cmd(203)
        cmd(143)
        check("captured pointer switched off", "Tắt" in label(143))
        start_screen("Overlay off")
        check("guard remains active with hidden WGC pointer", api.wait_for(held))
        cmd(203)
        blocked = prefs.with_suffix(".dat.tmp")
        blocked.mkdir()
        toggle()
        check("read-only settings still allow immediate release", "Tắt" in label(392) and query(25))
        blocked.rmdir()
        cmd(139)
        check("unsaved release is reflected on the board", label(392) == "Giữ chuột" and not held())
        toggle()
        check("re-enable after storage recovery", held() and query(25))
        api.send(hwnd, 0x312, 2, 0, timeout=8000)  # Owned F8 handler, no system keystroke.
        check("F8 masks and removes projector", not projector() and not visible(392))
        api.send(hwnd, 0x312, 2, 0, timeout=8000)
        check("unmask cannot silently restart projection", not projector() and not visible(392))
        U.PostMessageW(hwnd, api.WM_COMMAND, 140, 0)
        check("full privacy preflight restored", verify())
        start_screen("Restart")
        check("new share after mask starts locked", api.wait_for(held))
        check("actual desktop clip unchanged during simulation", mouse_bounds() == initial_clip)
        U.PostMessageW(hwnd, 0x10, 0, 0)
        check("close while sharing exits cleanly", process.wait(timeout=20) == 0)
        check("no projector or desktop restriction after exit", not projector() and mouse_bounds() == initial_clip)
    finally:
        if process.poll() is None:
            for window in api.native.app_windows(process.pid):
                U.PostMessageW(window, 0x10, 0, 0)
            try:
                process.wait(timeout=10)
            except subprocess.TimeoutExpired:
                process.terminate()
                process.wait(timeout=10)
    paths = ("src/main.cpp", "src/Mirror.cpp", "src/Mirror.h", "src/ScreenCursorGuard.h", "src/Preferences.h",
             "tests/mirror_cursor_guard_regression.cpp", "tests/cursor_ui_integration.py", "tests/run-cursor-ui.ps1")
    report = {"syntheticOutput": True, "syntheticClipApi": True, "physicalTwoDisplayTest": False,
              "passed": sum(checks.values()), "failed": sum(not v for v in checks.values()), "checks": checks,
              "fixtureSha256": hashlib.sha256(EXE.read_bytes()).hexdigest(),
              "sourceSha256": {n: hashlib.sha256((api.ROOT / n).read_bytes()).hexdigest() for n in paths}}
    (OUT / "result.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print("Cursor UI checks passed:", report["passed"])


if __name__ == "__main__":
    main()
