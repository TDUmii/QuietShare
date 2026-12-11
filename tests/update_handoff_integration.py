"""Real setup --update handoff in an isolated portable copy and LOCALAPPDATA.

Uses shipping binaries, owned PID messages and ordinary Windows APIs. Never
starts a QA app, modifies a personal installation or sends physical input.
"""
from __future__ import annotations

import ctypes
from ctypes import wintypes
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time
import uuid
import winreg

sys.dont_write_bytecode = True
import production_integration as api

ROOT, EXE = api.ROOT, api.EXE
SETUP = ROOT / "dist" / "QuietShare-Setup.exe"
U, K, send = api.USER32, api.KERNEL32, api.send
K.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
K.OpenProcess.restype = wintypes.HANDLE
K.QueryFullProcessImageNameW.argtypes = [wintypes.HANDLE, wintypes.DWORD,
                                       wintypes.LPWSTR, ctypes.POINTER(wintypes.DWORD)]
K.QueryFullProcessImageNameW.restype = wintypes.BOOL
K.WaitForSingleObject.argtypes = [wintypes.HANDLE, wintypes.DWORD]
K.WaitForSingleObject.restype = wintypes.DWORD
K.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
K.TerminateProcess.restype = wintypes.BOOL
K.CloseHandle.argtypes = [wintypes.HANDLE]
K.CloseHandle.restype = wintypes.BOOL
PAYLOADS = ("QuietShare.exe", "Scintilla.dll", "Lexilla.dll", "pdfium.dll",
            "WebView2Loader.dll", "THIRD-PARTY.md")


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def uninstall_state():
    """Read only this app's registry entry; do not export its values."""
    name = r"Software\Microsoft\Windows\CurrentVersion\Uninstall\QuietShare"
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, name, 0, winreg.KEY_READ) as key:
            values = []
            for index in range(winreg.QueryInfoKey(key)[1]):
                values.append(winreg.EnumValue(key, index))
            return sorted(values)
    except FileNotFoundError:
        return None


def verified_process(pid: int, expected: Path):
    """Keep a handle to exactly the image-verified process, avoiding PID reuse."""
    handle = K.OpenProcess(0x1000 | 0x100000 | 0x1, False, pid)
    if not handle:
        return None
    image = ctypes.create_unicode_buffer(32768)
    length = wintypes.DWORD(len(image))
    ok = (K.QueryFullProcessImageNameW(handle, 0, image, ctypes.byref(length))
          and os.path.normcase(os.path.abspath(image.value))
          == os.path.normcase(str(expected.resolve())))
    if not ok:
        K.CloseHandle(handle)
        return None
    return handle


def main() -> int:
    folder = ROOT / "artifacts" / "qa-update-handoff" / uuid.uuid4().hex
    app_dir, profile = folder / "App", folder / "User"
    target = app_dir / "QuietShare.exe"
    notes = profile / "QuietShare" / "notes.dpapi"
    report_path = ROOT / "artifacts" / "update-handoff.json"
    checks, owned, forced_cleanup = [], [], []
    old = helper = None
    restarted_pid = restarted_window = restarted_handle = None
    failure = None
    exe_hash = sha(EXE) if EXE.is_file() else None
    setup_hash = sha(SETUP) if SETUP.is_file() else None
    registry_before = uninstall_state()
    environment = os.environ.copy()
    environment["LOCALAPPDATA"] = str(profile)

    def check(name, passed, details=None):
        checks.append({"name": name, "passed": bool(passed), "details": details})
        print(("PASS " if passed else "FAIL ") + name, flush=True)
        if not passed:
            raise AssertionError(name)

    def start(command, cwd):
        startup = subprocess.STARTUPINFO()
        startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        startup.wShowWindow = 0
        process = subprocess.Popen(command, cwd=cwd, env=environment, startupinfo=startup,
                                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        owned.append(process)
        return process

    def wait_window(pid):
        return api.wait_for(lambda: next((w for w in api.native.app_windows(pid)
                                         if U.GetDlgItem(w, 110)), None), 10)

    def payload_state():
        return {file.name: (sha(file), file.stat().st_mtime_ns)
                for file in app_dir.iterdir() if file.is_file()}

    def find_restart():
        nonlocal restarted_pid, restarted_window, restarted_handle
        for candidate in api.native.app_windows():
            pid = api.native.window_pid(candidate)
            if old and pid == old.pid:
                continue
            handle = verified_process(pid, target)
            if handle:
                restarted_pid, restarted_window, restarted_handle = pid, candidate, handle
                return candidate
        return None

    try:
        check("no_existing_user_app_window", not api.native.app_windows())
        check("shipping_binaries_present", EXE.is_file() and SETUP.is_file())
        app_dir.mkdir(parents=True, exist_ok=False)
        notes.parent.mkdir(parents=True, exist_ok=False)
        check("fixture_is_outside_personal_application_folder",
              os.path.normcase(str(app_dir.resolve()))
              != os.path.normcase(str(Path(os.environ["LOCALAPPDATA"]) / "Programs" / "QuietShare")))
        for name in PAYLOADS:
            shutil.copy2(EXE.parent / name, app_dir / name)
        # An inert PE overlay makes a same-version replacement observable.
        with target.open("ab") as output:
            output.write(b"\nQUIETSHARE_HANDOFF_OLD_COPY_OVERLAY\n")
        app_marker, profile_marker = app_dir / "keep-user-file.txt", notes.parent / "keep-user-data.bin"
        app_marker.write_bytes(b"Portable user file must survive a real update.\n")
        profile_marker.write_bytes(bytes(range(256)))
        check("old_fixture_image_differs_from_shipping_payload", sha(target) != exe_hash)
        old = start([str(target)], app_dir)
        window = wait_window(old.pid)
        check("old_shipping_copy_starts_in_owned_process", bool(window), {"pid": old.pid})
        check("actual_wgc_gate_ready_before_editing",
              bool(api.wait_for(lambda: send(window, api.GATE, timeout=6000), 15)))
        before = payload_state()
        helper = start([str(SETUP), "--update", "--wait-pid", str(old.pid),
                        "--dir", str(app_dir)], SETUP.parent)
        time.sleep(1.2)
        check("real_installer_waits_for_live_parent", helper.poll() is None and old.poll() is None,
              {"appPid": old.pid, "setupPid": helper.pid})
        check("waiting_installer_has_not_changed_payloads", payload_state() == before)
        check("waiting_installer_has_not_staged_files", not list(app_dir.glob("*.installing"))
              and not list(app_dir.glob("*.rollback")))
        send(window, api.WM_COMMAND, 127)
        editor = U.GetDlgItem(window, 110)
        sample = "QUIETSHARE_REAL_UPDATE_UNSAVED_DRAFT\r\nLời nhắc tiếng Việt: giữ nội dung sau cập nhật."
        check("synthetic_unicode_draft_entered", api.native.set_control_text(editor, sample))
        expected = api.native.control_text(editor)
        check("draft_is_still_unsaved_before_close",
              bool(expected) and (not notes.exists() or api.native.decrypt(notes) != expected))
        check("normal_close_is_queued", U.PostMessageW(window, 0x10, 0, 0))
        old.wait(timeout=10)
        check("old_app_closes_normally_through_save_flow", old.returncode == 0)
        helper.wait(timeout=15)
        check("real_update_cli_completes_successfully", helper.returncode == 0,
              {"exitCode": helper.returncode})
        check("setup_restarts_same_portable_application_path", bool(api.wait_for(find_restart, 12)),
              {"pid": restarted_pid, "appPath": str(target)})
        check("updated_image_is_exact_shipping_payload", sha(target) == exe_hash)
        check("all_runtime_payloads_match_shipping_bytes",
              all(sha(app_dir / name) == sha(EXE.parent / name) for name in PAYLOADS))
        check("updater_copied_setup_for_future_updates", sha(app_dir / "QuietShare-Setup.exe") == setup_hash)
        check("updated_app_uses_same_isolated_profile",
              notes.exists() and api.native.decrypt(notes) == expected)
        check("restarted_wgc_gate_is_ready",
              bool(api.wait_for(lambda: send(restarted_window, api.GATE, timeout=6000), 15)))
        send(restarted_window, api.WM_COMMAND, 127)
        check("restarted_editor_restores_exact_unsaved_draft",
              api.native.control_text(U.GetDlgItem(restarted_window, 110)) == expected)
        check("portable_user_file_preserved", app_marker.read_bytes()
              == b"Portable user file must survive a real update.\n")
        check("profile_user_data_preserved", profile_marker.read_bytes() == bytes(range(256)))
        check("no_transaction_staging_or_rollback_leftovers", not list(app_dir.glob("*.installing"))
              and not list(app_dir.glob("*.rollback")))
        check("actual_uninstall_registry_untouched", uninstall_state() == registry_before)
        check("restarted_normal_close_is_queued", U.PostMessageW(restarted_window, 0x10, 0, 0))
        check("restarted_app_closes_normally", K.WaitForSingleObject(restarted_handle, 10000) == 0)
        check("shipping_exe_and_setup_remain_unchanged", sha(EXE) == exe_hash and sha(SETUP) == setup_hash)
    except Exception as error:
        failure = f"{type(error).__name__}: {error}"
        if not checks or checks[-1]["passed"]:
            checks.append({"name": "handoff_execution", "passed": False, "details": failure})
    finally:
        # Stop the exact Popen children first, so a still-waiting helper cannot
        # start another app after restart cleanup has already finished.
        for process in reversed(owned):
            if process.poll() is None:
                for owned_window in api.native.app_windows(process.pid):
                    U.PostMessageW(owned_window, 0x10, 0, 0)
                try:
                    process.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    forced_cleanup.append(process.pid)
                    process.terminate()
                    process.wait(timeout=5)
        if not restarted_handle and old and old.poll() is not None:
            api.wait_for(find_restart, 2)
        # A restarted child is ours only after exact image-path verification.
        if restarted_handle:
            if K.WaitForSingleObject(restarted_handle, 0) == 0x102:
                try:
                    if (restarted_window and api.native.window_pid(restarted_window) == restarted_pid):
                        U.PostMessageW(restarted_window, 0x10, 0, 0)
                    if K.WaitForSingleObject(restarted_handle, 6000) == 0x102:
                        forced_cleanup.append(restarted_pid)
                        K.TerminateProcess(restarted_handle, 77)
                        K.WaitForSingleObject(restarted_handle, 5000)
                finally:
                    K.CloseHandle(restarted_handle)
            else:
                K.CloseHandle(restarted_handle)
        report = {"generatedUtc": datetime.now(timezone.utc).isoformat(), "checks": checks,
                  "passed": sum(c["passed"] for c in checks),
                  "failed": sum(not c["passed"] for c in checks), "failure": failure,
                  "exeSha256": exe_hash, "setupSha256": setup_hash,
                  "fixture": str(folder), "forcedCleanupPids": forced_cleanup,
                  "scope": "Actual shipping setup CLI, live owned parent, normal save/close and automatic same-path portable restart; isolated LOCALAPPDATA. Backend network download/hash tested separately."}
        report_path.parent.mkdir(parents=True, exist_ok=True)
        report_path.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
        print(f"Update handoff: {report['passed']} passed, {report['failed']} failed; {report_path}", flush=True)
    return 1 if failure or any(not c["passed"] for c in checks) else 0


if __name__ == "__main__":
    raise SystemExit(main())
