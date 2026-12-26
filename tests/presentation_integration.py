"""Exercise shipping presentation sets and source selection with an isolated profile."""
import ctypes
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time
import uuid
import production_integration as api

U,send=api.USER32,api.send
U.SetWindowTextW.argtypes=[ctypes.c_void_p,ctypes.c_wchar_p]
U.SetWindowTextW.restype=ctypes.c_int
U.CreateWindowExW.argtypes=[api.wintypes.DWORD,ctypes.c_wchar_p,ctypes.c_wchar_p,api.wintypes.DWORD,
                           ctypes.c_int,ctypes.c_int,ctypes.c_int,ctypes.c_int,
                           api.wintypes.HWND,api.wintypes.HMENU,api.wintypes.HINSTANCE,ctypes.c_void_p]
U.CreateWindowExW.restype=api.wintypes.HWND
U.DestroyWindow.argtypes=[api.wintypes.HWND]
U.GetClipCursor.argtypes=[ctypes.POINTER(api.wintypes.RECT)]
U.GetClipCursor.restype=api.wintypes.BOOL

def mouse_bounds():
    bounds=api.wintypes.RECT()
    if not U.GetClipCursor(ctypes.byref(bounds)):
        raise ctypes.WinError(ctypes.get_last_error())
    return bounds.left,bounds.top,bounds.right,bounds.bottom

def main():
    checks=[];process=None;window=None
    root=api.ROOT/'artifacts'/'qa-presentation'/uuid.uuid4().hex
    root.mkdir(parents=True);profile=root/'User';profile.mkdir()
    env=os.environ.copy();env['LOCALAPPDATA']=str(profile)
    def check(name,ok):
        checks.append({'name':name,'passed':bool(ok)})
        print(('PASS ' if ok else 'FAIL ')+name,flush=True)
        if not ok:raise AssertionError(name)
    def launch():
        nonlocal process,window
        process=subprocess.Popen([str(api.EXE)],cwd=str(api.EXE.parent),env=env)
        window=api.wait_for(lambda:next(iter(api.native.app_windows(process.pid)),None),10)
        check('owned production window starts',window)
        check('real WGC gate passes before private actions',api.wait_for(lambda:send(window,api.GATE,timeout=6000),20))
    def cmd(n):send(window,api.WM_COMMAND,n,timeout=10000)
    def ctl(n):return U.GetDlgItem(window,n)
    def q(n):return send(window,api.QUERY,n)
    def select_source(index):
        listing=ctl(384)
        selection=send(listing,0x186,index)  # LB_SETCURSEL
        send(window,api.WM_COMMAND,384|(1<<16),listing)  # LBN_SELCHANGE
        return selection
    def text(n,value):check('native text input succeeds',api.native.set_control_text(ctl(n),value))
    def approved(n):
        U.PostMessageW(window,api.WM_COMMAND,n,0)
        popup=api.wait_for(lambda:api.owned_popup(process.pid),5)
        check('replacement requires an owned confirmation',popup)
        U.PostMessageW(popup,0x200,0,(10<<16)|10)
        U.PostMessageW(popup,0x100,0x0D,0)
        check('confirmation closes',api.wait_for(lambda:not api.owned_popup(process.pid),5))
        time.sleep(.15)
    try:
        check('personal application session is untouched',not api.native.app_windows())
        original_clip=mouse_bounds()
        launch();data=profile/'QuietShare'
        first=root/'chapter-one.txt';first.write_text('First document\n'+'line\n'*120,encoding='utf-8')
        second=root/'chapter-two.py';second.write_text('value = 2\n',encoding='utf-8')
        cmd(127);text(110,'PRIVATE_SYNTHETIC_SCRIPT Vietnamese notes')
        api.multi_drop(window,[first]);send(ctl(163),0x7);text(163,'37');send(ctl(163),api.WM_KEYDOWN,0x0D)
        check('manual document size is committed',send(window,api.QUERY,4)==37*100//24)
        api.multi_drop(window,[second]);active=send(window,api.QUERY,2)
        send(ctl(170),0x102,ord('x'))
        cmd(285);cmd(287)
        check('empty name reports a handbook code','QS-W002' in api.native.control_text(ctl(294)))
        text(286,'Weekly presentation');cmd(287)
        check('set save refuses unsaved file edits',send(window,api.QUERY,66)==0 and 'value = 2' in second.read_text())
        check('save refusal has a handbook code without relying on footer',api.visible(ctl(294)) and 'QS-W003' in api.native.control_text(ctl(294)))
        cmd(251);cmd(287)
        check('set is saved through the real interface',send(window,api.QUERY,66)==1)
        encrypted=(data/'presentations.dpapi').read_bytes()
        check('saved library contains no plaintext paths or script',all(x not in encrypted for x in (b'chapter-one',b'PRIVATE_SYNTHETIC_SCRIPT','Weekly presentation'.encode('utf-16-le'))))
        cmd(280);text(281,'chapter-one')
        check('quick switch filters by filename',send(ctl(282),0x18B)==1)
        cmd(283);check('quick switch activates a different real document',send(window,api.QUERY,2)!=active and send(window,api.QUERY,1)==3)
        cmd(280);text(281,str(second));check('quick switch searches full paths',send(ctl(282),0x18B)==1)
        cmd(283);check('quick switch preserves other document tabs',send(window,api.QUERY,2)==active and send(window,api.QUERY,1)==3)
        cmd(285);text(281,'no matching collection')
        check('empty filtered results remain explanatory',send(ctl(282),0x18B)==1)
        check('empty result disables Open instead of accepting a dead click',not U.IsWindowEnabled(ctl(283)))
        cmd(283);check('empty result does not open a command',api.visible(ctl(281)))
        cmd(284);cmd(122)
        U.PostMessageW(window,0x10,0,0);process.wait(timeout=10);check('owned app exits cleanly',process.returncode==0);process=None
        second.rename(root/'moved-chapter-two.py')
        launch();check('saved sets survive application restart',send(window,api.QUERY,66)==1)
        cmd(127);text(110,'CURRENT_SCRIPT_BEFORE_RESTORE')
        backup=data/'notes-before-set.dpapi';backup.mkdir()
        cmd(285);approved(283)
        check('backup failure reports a handbook code','QS-W006' in api.native.control_text(ctl(294)))
        check('backup failure preserves the outgoing session',send(window,api.QUERY,1)==1 and api.native.control_text(ctl(110))=='CURRENT_SCRIPT_BEFORE_RESTORE')
        backup.rmdir();approved(283)
        check('missing file is skipped while available file opens',send(window,api.QUERY,1)==2)
        cmd(127);check('saved script is restored exactly',api.native.control_text(ctl(110))=='PRIVATE_SYNTHETIC_SCRIPT Vietnamese notes')
        cmd(280);text(281,'chapter-one');cmd(283)
        check('saved reading size survives actual application restart',send(window,api.QUERY,4)==37*100//24)
        check('previous script receives an exact encrypted recovery copy',backup.is_file() and api.native.decrypt(backup)=='CURRENT_SCRIPT_BEFORE_RESTORE')
        cmd(285);approved(288)
        check('deleting set keeps original files',send(window,api.QUERY,66)==0 and first.is_file() and (root/'moved-chapter-two.py').is_file())
        cmd(139)
        check('projection board exposes both monitor selectors',api.visible(ctl(160)) and api.visible(ctl(161)))
        check('projection board exposes recovery and preview controls',api.visible(ctl(289)) and api.visible(ctl(290)) and api.visible(ctl(291)))
        for width,height in ((430,320),(800,680)):
            scale=U.GetDpiForWindow(window)/96
            U.SetWindowPos(window,None,0,0,round(width*scale),round(height*scale),0x16)
            time.sleep(.1)
            a,b,c,d=[api.rect(ctl(n),window) for n in (289,140,141,142)]
            check(f'projection actions do not overlap at {width}x{height}',a[2]<=b[0] and b[2]<=c[0] and c[2]<=d[0])
            check(f'preview remains available at {width}x{height}',api.visible(ctl(295)))
            cmd(291);check(f'recovery is accessible at {width}x{height}',api.visible(ctl(293)) and bool(api.native.control_text(ctl(293))))
            cmd(291)
        preview_before=q(71)
        cmd(141)
        check('Start opens the protected picker with all three source types',
              all(api.visible(ctl(n)) for n in (381,382,383,384,385,386,387)))
        affinity=api.wintypes.DWORD()
        check('source picker inherits the real WGC capture exclusion',
              U.GetWindowDisplayAffinity(window,ctypes.byref(affinity)) and affinity.value==0x11
              and send(window,api.GATE,timeout=6000)==1)
        check('the picker requires an explicit source selection',
              not U.IsWindowEnabled(ctl(385)) and q(25)==0 and q(71)==preview_before)
        cmd(385)
        check('confirm without a selection cannot start output',q(25)==0 and api.visible(ctl(384)))
        cmd(381)
        check('screen picker lists the enumerated displays except the active target',
              send(ctl(384),0x18B)==q(30)-(q(30)>1))
        check('screen picker announces default cursor confinement in Vietnamese',
              api.visible(ctl(392)) and 'ở lại' in api.native.control_text(ctl(388)) and api.native.control_text(ctl(392))=='Giữ chuột: Bật')
        check('mouse button fits between hint and list',
              api.rect(ctl(388),window)[2]<=api.rect(ctl(392),window)[0] and api.rect(ctl(392),window)[3]<=api.rect(ctl(384),window)[1])
        cmd(107)
        screen_label=ctypes.create_unicode_buffer(256)
        send(ctl(384),0x189,0,ctypes.addressof(screen_label))  # LB_GETTEXT, display rows only
        check('screen picker and mouse control support English',
              'mouse will stay' in api.native.control_text(ctl(388)) and api.native.control_text(ctl(392))=='Mouse lock: On'
              and screen_label.value.startswith('Display '))
        for width,height in ((430,320),(540,420),(800,680)):
            U.SetWindowPos(window,None,0,0,round(width*scale),round(height*scale),0x16)
            hint,button,listing=[api.rect(ctl(n),window) for n in (388,392,384)]
            check(f'screen lock remains reachable at {width}x{height}',api.visible(ctl(392))
                  and hint[2]<=button[0] and button[3]<=listing[1] and button[2]<=listing[2])
        cmd(107)
        check('selecting a screen alone does not start output',
              select_source(0)==0 and U.IsWindowEnabled(ctl(385)) and q(25)==0 and q(71)==preview_before)
        cmd(107);cmd(107)
        check('translating the screen list preserves only the chosen display',
              send(ctl(384),0x188)==0 and U.IsWindowEnabled(ctl(385)) and not q(25) and mouse_bounds()==original_clip)
        cmd(392)
        check('opt-out preserves selection and changes no desktop bounds before Share',
              api.native.control_text(ctl(392))=='Giữ chuột: Tắt' and 'sang màn khác' in api.native.control_text(ctl(388))
              and U.IsWindowEnabled(ctl(385)) and q(25)==0 and mouse_bounds()==original_clip)
        cmd(386)
        check('cancelling a selected source produces no output',
              not api.visible(ctl(384)) and q(25)==0 and q(71)==preview_before)
        cmd(141)
        check('reopening the picker requires fresh consent',not U.IsWindowEnabled(ctl(385)))
        check('reopening the picker retains the opt-out',api.native.control_text(ctl(392))=='Giữ chuột: Tắt')
        cmd(392)
        cmd(381)
        select_source(0)
        # Make the window category deterministic without inspecting other apps'
        # titles. Merely opening the picker must not arm the minimize guard.
        sample=U.CreateWindowExW(0x08040000,'STATIC','QuietShare source fixture',0x80000000,
                                  8,8,180,70,None,None,None,None)
        check('a synthetic external source is available',sample)
        try:
            U.ShowWindow(sample,4)
            cmd(382)
            check('switching to windows requires an explicit selection',not U.IsWindowEnabled(ctl(385)))
            check('window picker exposes the source screen lock',api.visible(ctl(392)))
            hint=api.native.control_text(ctl(388))
            check('window picker explains the alert and restore before confirmation',
                  api.visible(ctl(388)) and 'âm báo' in hint and 'hiện lại' in hint)
            cmd(107)
            hint=api.native.control_text(ctl(388))
            check('window guard hint is available in English','alert' in hint and 'reopens' in hint)
            cmd(107)
            U.ShowWindow(sample,7)
            time.sleep(.35)
            check('a window listed but never shared stays minimized',U.IsIconic(sample) and not q(25))
        finally:
            U.DestroyWindow(sample)
        cmd(383)
        check('switching to browser tabs requires an explicit selection',not U.IsWindowEnabled(ctl(385)))
        check('tab share picker exposes the source screen lock',api.visible(ctl(392)))
        check('built-in tabs have no external window warning','âm báo' not in api.native.control_text(ctl(388)))
        cmd(381)
        check('returning to screens clears the previous selection',not U.IsWindowEnabled(ctl(385)))
        select_source(0)
        cmd(139)
        cmd(141)
        check('leaving the picker clears pending consent',not U.IsWindowEnabled(ctl(385)) and not q(25))
        if q(30)==1:
            check('single-display failure is tested after explicit screen selection',select_source(0)==0)
            U.PostMessageW(window,api.WM_COMMAND,385,0)
            check('failed Start opens the actionable diagnostic board',
                  api.wait_for(lambda:api.visible(ctl(291)) and 'QS-P001' in api.native.control_text(ctl(293)),10))
            cmd(291);check('error recovery names Extend','Extend' in api.native.control_text(ctl(293)))
            check('failed single-screen share does not confine the cursor',mouse_bounds()==original_clip and not q(25))
        else:
            cmd(386)
        cmd(203)
        pointer=api.native.control_text(ctl(143))
        check('projection settings show the separate enabled source mouse switch',
              api.visible(ctl(392)) and 'Giữ chuột ở màn nguồn' in api.native.control_text(ctl(392))
              and 'Bật' in api.native.control_text(ctl(392)))
        cmd(392)
        check('switch does not change captured pointer visibility or idle desktop',
              'Tắt' in api.native.control_text(ctl(392)) and api.native.control_text(ctl(143))==pointer and mouse_bounds()==original_clip)
        cmd(143)
        check('changing pointer visibility cannot re-enable confinement',
              'Tắt' in api.native.control_text(ctl(392)) and api.native.control_text(ctl(143))!=pointer)
        cmd(143)
        U.PostMessageW(window,0x10,0,0);process.wait(timeout=10);check('owned app exits cleanly',process.returncode==0);process=None
        corrupt=encrypted[:len(encrypted)//2];(data/'presentations.dpapi').write_bytes(corrupt)
        launch();cmd(203)
        check('shipping restart restores mouse opt-out without changing the desktop',
              'Tắt' in api.native.control_text(ctl(392)) and mouse_bounds()==original_clip)
        cmd(392)
        check('mouse guard can be restored after restart','Bật' in api.native.control_text(ctl(392)) and not q(25))
        cmd(285)
        check('unreadable library reports a handbook code','QS-W001' in api.native.control_text(ctl(294)))
        check('unreadable library disables replacement',not U.IsWindowEnabled(ctl(287)))
        cmd(287);check('unreadable library is preserved byte for byte',(data/'presentations.dpapi').read_bytes()==corrupt)
        U.PostMessageW(window,0x10,0,0);process.wait(timeout=10);check('owned app exits cleanly',process.returncode==0);process=None
    finally:
        if process and process.poll() is None:
            for h in api.native.app_windows(process.pid):U.PostMessageW(h,0x10,0,0)
            try:process.wait(timeout=8)
            except subprocess.TimeoutExpired:process.terminate();process.wait(timeout=5)
        report={'passed':sum(x['passed'] for x in checks),'failed':sum(not x['passed'] for x in checks),'checks':checks,'exeSha256':hashlib.sha256(api.EXE.read_bytes()).hexdigest(),'profile':'isolated synthetic profile','physicalReceiver':'not tested'}
        (api.ROOT/'artifacts'/'presentation-integration.json').write_text(json.dumps(report,indent=2),encoding='utf-8')

if __name__=='__main__':main()
