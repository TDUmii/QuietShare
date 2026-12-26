// Only this translation unit substitutes a deterministic desktop. The normal
// suite neither moves nor confines the real mouse. --native probes readback
// on a one-pixel inset at the edge furthest from the cursor, then releases it.
#define QUIETSHARE_MIRROR_REGRESSION
#include "../src/Mirror.h"
#include <fstream>
#include <iostream>
#include <cwchar>

namespace
{
struct ClipFixture {
    RECT desktop{},current{};
    unsigned reads=0,acquires=0,releases=0;
    bool refuseRead=false,refuseSet=false,refuseRelease=false,replaceOnSet=false,real=false;
} fixture;
// Add a separate off-desktop output to this fixture's enumeration only. The
// capture source, privacy canary, GPU, frame processing and HWNDs remain real.
bool appendOutput=false,reportingOutput=false;
RECT outputBounds{};
BOOL WINAPI TestEnumerate(HDC dc,LPCRECT clip,MONITORENUMPROC visit,LPARAM data)
{
    if(!EnumDisplayMonitors(dc,clip,visit,data))return FALSE;
    if(!appendOutput)return TRUE;
    reportingOutput=true;
    const auto primary=MonitorFromPoint({0,0},MONITOR_DEFAULTTOPRIMARY);
    const BOOL result=visit(primary,dc,&outputBounds,data);
    reportingOutput=false;
    return result;
}
BOOL WINAPI TestMonitorInfo(HMONITOR monitor,LPMONITORINFO info)
{
    if(!reportingOutput)return GetMonitorInfoW(monitor,info);
    if(!info||info->cbSize!=sizeof(MONITORINFOEXW))return FALSE;
    auto &extended=*reinterpret_cast<MONITORINFOEXW *>(info);
    extended.rcMonitor=extended.rcWork=outputBounds;extended.dwFlags=0;
    std::wcscpy(extended.szDevice,L"QuietShareTestOutput");
    return TRUE;
}
BOOL WINAPI ReadClip(LPRECT rect)
{
    if(fixture.real)return GetClipCursor(rect);
    ++fixture.reads;
    if(fixture.refuseRead)return FALSE;
    *rect=fixture.current;return TRUE;
}
BOOL WINAPI WriteClip(const RECT *rect)
{
    if(fixture.real)return ClipCursor(rect);
    if(rect) {
        ++fixture.acquires;
        if(fixture.refuseSet)return FALSE;
        fixture.current=fixture.replaceOnSet?RECT{2,3,300,200}:*rect;
    } else {
        ++fixture.releases;
        if(fixture.refuseRelease)return FALSE;
        fixture.current=fixture.desktop;
    }
    return TRUE;
}
}
#define GetClipCursor ReadClip
#define ClipCursor WriteClip
#define EnumDisplayMonitors TestEnumerate
#define GetMonitorInfoW TestMonitorInfo
#include "../src/Mirror.cpp"
#undef GetMonitorInfoW
#undef EnumDisplayMonitors
#undef ClipCursor
#undef GetClipCursor

using namespace quietshare;
#if defined(QUIETSHARE_CURSOR_UI_FIXTURE)
// Link with the normal main.cpp only in the isolated UI test executable.
// The shipping target compiles Mirror.cpp directly and never includes this file.
namespace
{
struct TestDesktop
{
    TestDesktop()
    {
        RECT desktop{};
        const auto monitors=EnumerateMonitors();
        if(monitors.size()!=1)return;
        desktop=monitors.front().bounds;
        outputBounds={desktop.right,desktop.top,desktop.right+320,desktop.top+180};
        UnionRect(&fixture.desktop,&desktop,&outputBounds);
        fixture.current=fixture.desktop;
        appendOutput=true;
    }
} testDesktop;
}
#else
namespace
{
unsigned passed=0,failed=0;
std::ofstream report;
void Check(bool ok,const std::string &name)
{
    if(report.is_open()) {
        if(passed+failed)report<<",\n";
        report<<"{\"name\":\""<<name<<"\",\"passed\":"<<(ok?"true":"false")<<"}";
    }
    std::cout<<(ok?"PASS ":"FAIL ")<<name<<'\n';
    ok?++passed:++failed;
}
MonitorInfo Monitor(const wchar_t *id,RECT bounds)
{
    MonitorInfo m;m.stableId=id;m.bounds=bounds;return m;
}
void Reset(RECT rectangle)
{
    fixture={};fixture.desktop=fixture.current=rectangle;
}
bool Free(){return SameRect(fixture.current,fixture.desktop);}
void CheckLayouts()
{
    const RECT main{0,0,1920,1080};
    struct Layout {const char *label;RECT source,target;};
    for(const auto &layout:{
        Layout{"right",main,{1920,0,3840,1080}},
        Layout{"left",main,{-1366,0,0,768}},
        Layout{"above",main,{100,-1200,2020,0}},
        Layout{"below",main,{640,1080,1920,1800}},
        Layout{"negative nonprimary source",{-2560,-480,0,960},main},
        Layout{"vertical portrait source",{480,-1920,1560,0},main},
        Layout{"offset 4K source",{1920,-540,5760,1620},main},
        Layout{"projector primary below source",{-320,-1440,2240,0},main},
        Layout{"source below primary",{-200,1080,1720,2160},main}}) {
        const auto src=Monitor(L"a",layout.source),dst=Monitor(L"b",layout.target);
        RECT desktop{};UnionRect(&desktop,&src.bounds,&dst.bounds);
        Reset(desktop);
        const std::string label=layout.label;
        ScreenCursorGuard guard;
        guard.Start(src,{dst,src});guard.Refresh(true,100);
        Check(guard.Held()&&fixture.acquires==1&&SameRect(fixture.current,src.bounds),label+" pins exactly the full source");
        const auto &r=src.bounds;
        Check(PtInRect(&fixture.current,{r.left,r.top})&&PtInRect(&fixture.current,{r.right-1,r.bottom-1})&&
              PtInRect(&fixture.current,{r.left+1,r.bottom-1}),label+" preserves corners and taskbar");
        Check(!PtInRect(&fixture.current,{r.left-1,r.top})&&!PtInRect(&fixture.current,{r.right,r.top})&&
              !PtInRect(&fixture.current,{r.left,r.top-1})&&!PtInRect(&fixture.current,{r.left,r.bottom}),
              label+" excludes every outside edge");
        RECT overlap{};
        Check(!IntersectRect(&overlap,&fixture.current,&dst.bounds),label+" excludes all destination pixels");
        guard.Stop();guard.Stop();
        Check(Free()&&fixture.releases==1&&!guard.Held(),label+" stops once");
    }
    const auto src=Monitor(L"source",main),left=Monitor(L"left",{-1280,0,0,1024}),upper=Monitor(L"above",{50,-900,1650,0});
    Reset({-1280,-900,1920,1080});
    ScreenCursorGuard g;
    g.Start(src,{upper,left,src});g.Refresh(true,1);
    Check(g.Held()&&SameRect(fixture.current,main),"three displays retain only the chosen source");
    g.Stop();
    Reset(main);
    for(const auto &layout:std::vector<std::vector<MonitorInfo>>{{},{src},{src,src},{left,upper},{src,Monitor(L"bad",{1,1,0,0})}}) {
        g.Start(src,layout);g.Refresh(true,10);
    }
    g.Start(Monitor(L"bad",{}),{src,left});g.Refresh(true,20);
    Check(!g.Held()&&!fixture.reads&&!fixture.acquires,"missing single cloned mismatched and empty layouts do nothing");
}
void CheckOwnership()
{
    const auto src=Monitor(L"a",{0,0,1920,1080}),dst=Monitor(L"b",{1920,0,3840,1080});
    const RECT desktop{0,0,3840,1080},other{10,12,900,605};
    Reset(desktop);
    ScreenCursorGuard guard;
    guard.Start(src,{src,dst});guard.Refresh(false,1);
    Check(Free()&&!fixture.reads&&!fixture.acquires,"disabled guard leaves desktop untouched");
    fixture.current=other;guard.Refresh(true,100);
    Check(!guard.Held()&&!fixture.acquires&&SameRect(other,fixture.current),"pre-existing foreign clip is respected");
    fixture.current=src.bounds;guard.Refresh(true,200);guard.Refresh(false,201);
    Check(!fixture.releases&&!fixture.acquires&&SameRect(src.bounds,fixture.current),"identical pre-existing restriction is not claimed");
    fixture.current=desktop;guard.Refresh(true,300);
    Check(guard.Held()&&fixture.acquires==1,"acquires when a foreign restriction is removed");
    const auto reads=fixture.reads;
    for(unsigned i=0;i<50;++i)guard.Refresh(true,300+i);
    Check(fixture.reads==reads,"frame callbacks do not poll the desktop in a tight loop");
    for(unsigned i=1;i<100;++i)guard.Refresh(true,300+i*50);
    Check(guard.Held()&&fixture.acquires==1,"healthy presentation does not repeatedly write the clip");
    fixture.current=desktop;guard.Refresh(true,6000);
    Check(guard.Held()&&fixture.acquires==2&&SameRect(src.bounds,fixture.current),"task switch clearing the clip re-arms on the same source");
    fixture.current=other;guard.Refresh(true,6100);
    Check(!guard.Held()&&SameRect(other,fixture.current)&&fixture.acquires==2,"runtime foreign restriction wins");
    guard.Stop();
    Check(!fixture.releases&&SameRect(other,fixture.current),"stop never removes a replacement clip");
    Reset(desktop);
    guard.Start(src,{src,dst});guard.Refresh(true,10);fixture.current=other;guard.Stop();
    Check(!fixture.releases&&SameRect(other,fixture.current),"replacement just before stop is rechecked");
    Reset(desktop);
    guard.Start(src,{src,dst});fixture.refuseRead=true;guard.Refresh(true,10);
    Check(!guard.Held()&&!fixture.acquires,"unreadable shared resource is never overwritten");
    fixture.refuseRead=false;fixture.refuseSet=true;guard.Refresh(true,110);guard.Refresh(true,200);
    Check(!guard.Held()&&Free()&&fixture.acquires==1,"access denied backs off and reports guard unavailable");
    fixture.refuseSet=false;guard.Refresh(true,620);
    Check(guard.Held()&&fixture.acquires==2,"transient denial recovers");
    fixture.refuseRead=true;guard.Stop();
    Check(!fixture.releases&&!guard.Held(),"unreadable clip during stop is not blindly cleared");
    fixture.refuseRead=false;guard.Refresh(true,700);
    Check(Free()&&fixture.releases==1&&!guard.Held(),"idle retry releases a previously unreadable owned clip");
    Reset(desktop);
    guard.Start(src,{src,dst});fixture.replaceOnSet=true;guard.Refresh(true,10);guard.Stop();
    Check(!guard.Held()&&!fixture.releases&&fixture.current.left==2,"readback mismatch never clears a concurrent owner");
    Reset(desktop);
    guard.Start(src,{src,dst});guard.Refresh(true,10);guard.Start(dst,{dst,src});guard.Refresh(true,20);
    Check(guard.Held()&&SameRect(dst.bounds,fixture.current)&&fixture.releases==1,"reverse the selected source without retaining the old clip");
    guard.Stop();
    Reset(desktop);
    bool balanced=true;
    for(int i=0;i<1000;++i) {
        guard.Start(src,{src,dst});guard.Refresh(true,100);
        balanced=balanced&&guard.Held()&&SameRect(src.bounds,fixture.current);
        guard.Stop();balanced=balanced&&Free();
    }
    Check(balanced&&fixture.acquires==1000&&fixture.releases==1000,"1000 start-stop cycles leave no stale clip");
}
int NativeReadback()
{
    // Never move the pointer, synthesize input, or touch an existing restriction.
    // Keep this separate from deterministic CI and release report totals.
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RECT desktop{},before{},after{};POINT point{};
    for(const auto &m:EnumerateMonitors())UnionRect(&desktop,&desktop,&m.bounds);
    if(!GetClipCursor(&before)||!SameRect(before,desktop)||!GetCursorPos(&point)||
       desktop.right-desktop.left<500||!PtInRect(&desktop,point))return 2;
    auto src=Monitor(L"sample",desktop),edge=Monitor(L"edge",desktop);
    if(point.x<desktop.left+(desktop.right-desktop.left)/2)edge.bounds.left=--src.bounds.right;
    else edge.bounds.right=++src.bounds.left;
    fixture.real=true;
    ScreenCursorGuard guard;
    guard.Start(src,{src,edge});
    guard.Refresh(true,1);
    const bool applied=guard.Held();
    guard.Stop();
    const bool restored=GetClipCursor(&after)&&SameRect(after,before);
    Check(applied,"Windows accepted the one-pixel inset and returned the exact requested bounds");
    Check(restored,"Windows reports the original desktop immediately after release");
    return failed?1:0;
}
}
namespace quietshare
{
struct MirrorRegressionAccess
{
    static void CheckLiveCapture()
    {
        SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        const auto native=EnumerateMonitors();
        const auto primary=std::find_if(native.begin(),native.end(),[](const MonitorInfo &m){return m.primary;});
        Check(primary!=native.end()&&primary->adapterKnown,"WGC fixture has a real primary source and known GPU");
        if(primary==native.end()||!primary->adapterKnown)return;
        RECT desktop{};
        for(const auto &m:native)UnionRect(&desktop,&desktop,&m.bounds);
        outputBounds={desktop.right,desktop.top,desktop.right+320,desktop.top+180};
        UnionRect(&desktop,&desktop,&outputBounds);Reset(desktop);
        appendOutput=true;
        const auto monitors=EnumerateMonitors();
        Check(monitors.size()==native.size()+1&&monitors.back().adapterKnown,"synthetic output shares the real source GPU");
        const auto &target=monitors.back();
        const HWND owner=CreateWindowExW(WS_EX_TOOLWINDOW,L"STATIC",L"QuietShare cursor test",WS_POPUP,
            primary->bounds.left+20,primary->bounds.top+20,320,200,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        Check(owner!=nullptr,"native privacy fixture created");
        if(!owner){appendOutput=false;return;}
        ShowWindow(owner,SW_SHOWNOACTIVATE);UpdateWindow(owner);
        MirrorController controller;
        auto &s=*controller.impl;
        const bool verified=controller.Verify(owner,primary->stableId);
        Check(verified&&!fixture.acquires&&Free(),"real WGC preflight alone never acquires the cursor");
        if(verified) {
            for(bool overlay:{true,false}) {
                const bool started=controller.Start(primary->stableId,target.stableId,overlay);
                Check(started&&controller.Running()&&controller.CursorHeldOnSource()&&SameRect(fixture.current,primary->bounds),
                      overlay?"real screen Start with WGC cursor on locks the mouse":"real screen Start with WGC cursor off still locks the mouse");
                if(!started)break;
                const HWND projector=controller.Projector();
                const auto session=s.capture.session.get();
                Check(projector&&session&&controller.HandleDisplayChange()&&controller.CursorHeldOnSource(),
                      "unchanged display notification preserves the live guard");
                controller.SetKeepCursorOnSource(false);
                Check(Free()&&controller.Projector()==projector&&s.capture.session.get()==session,"live release preserves projector and WGC session");
                controller.SetKeepCursorOnSource(true);
                Check(controller.CursorHeldOnSource()&&s.capture.session.get()==session,"live re-enable keeps capture identity");
                ShowWindow(owner,SW_SHOWMINNOACTIVE);
                fixture.current=fixture.desktop;
                s.testElapsed+=100;controller.Tick();
                Check(IsIconic(owner)&&controller.Running()&&controller.CursorHeldOnSource()&&SameRect(fixture.current,primary->bounds),
                      "live minimized controller recovers an OS-cleared clip");
                ShowWindow(owner,SW_SHOWNOACTIVATE);
                controller.Tick();
                Check(controller.Running()&&controller.CursorHeldOnSource(),"live restore retains the source bound");
                if(overlay) {
                    const bool switched=controller.StartFrames(primary->stableId,target.stableId);
                    Check(switched&&controller.Running()&&!controller.CursorHeldOnSource()&&Free(),"live switch to tab frame projection releases mouse");
                    controller.Stop();
                } else {
                    appendOutput=false;
                    Check(!controller.HandleDisplayChange()&&!controller.Running()&&!controller.CursorHeldOnSource()&&Free(),
                          "loss of the simulated target revokes live output and frees the mouse");
                    appendOutput=true;
                }
            }
            const bool restarted=controller.Start(primary->stableId,target.stableId);
            Check(restarted&&controller.CursorHeldOnSource(),"fresh Start after output recovery re-arms guard");
            if(restarted) {
                SendMessageW(controller.Projector(),WM_POWERBROADCAST,PBT_APMSUSPEND,0);
                Check(!controller.Running()&&!controller.CursorHeldOnSource()&&Free(),"actual suspend message releases cursor and stops projector");
            }
            controller.SetKeepCursorOnSource(false);
            const auto changes=fixture.acquires;
            Check(controller.Start(primary->stableId,target.stableId)&&controller.Running()&&Free()&&changes==fixture.acquires,
                  "live Start respects an opt-out set before confirmation");
            controller.SetKeepCursorOnSource(true);
            if(controller.Projector())SendMessageW(controller.Projector(),WM_CLOSE,0,0);
            Check(!controller.Running()&&!controller.CursorHeldOnSource()&&Free(),"closing the real projector HWND releases the clip");
        }
        controller.Stop();
        DestroyWindow(owner);appendOutput=false;
    }
    static void CheckLifecycle()
    {
        const auto src=Monitor(L"src",{0,0,1920,1080}),dst=Monitor(L"dst",{1920,0,3840,1080});
        Reset({0,0,3840,1080});
        MirrorController controller;
        auto &s=*controller.impl;
        using Source=MirrorController::Source;
        auto start=[&](Source kind) {
            s.source=src;s.destination=dst;s.topology={src,dst};s.sourceId=src.stableId;
            s.kind=kind;s.running=s.verified=true;s.state=State::Running;
            s.StartCursorGuard();
        };
        controller.SetKeepCursorOnSource(true);controller.Tick();
        Check(!fixture.reads&&!controller.CursorHeldOnSource(),"idle configuration never touches the cursor");
        s.topology={src,dst};s.source=src;s.verified=true;s.StartCursorGuard();
        Check(!fixture.acquires,"verified but not sharing is not armed");
        s.verified=false;s.running=true;s.StartCursorGuard();
        Check(!fixture.acquires,"unverified session is not armed");
        controller.Stop();
        for(const auto kind:{Source::Window,Source::Frames}) {
            start(kind);controller.SetKeepCursorOnSource(false);controller.SetKeepCursorOnSource(true);
            Check(!fixture.acquires&&Free(),kind==Source::Window?"external window never restricts the mouse":"built-in tab never restricts the mouse");
            controller.Stop();
        }
        controller.SetKeepCursorOnSource(false);start(Source::Monitor);
        Check(controller.Running()&&Free()&&!fixture.acquires,"saved opt-out bypasses monitor confinement");
        controller.SetKeepCursorOnSource(true);
        Check(controller.CursorHeldOnSource()&&SameRect(src.bounds,fixture.current),"live enable applies immediately");
        controller.SetKeepCursorOnSource(false);
        Check(!controller.CursorHeldOnSource()&&controller.Running()&&Free(),"live release does not interrupt projection");
        controller.SetKeepCursorOnSource(true);
        const auto acquired=fixture.acquires;
        for(int mode:{0,1,2})controller.SetResourceMode(mode);
        Check(controller.CursorHeldOnSource()&&fixture.acquires==acquired,"FPS changes do not churn the cursor");
        controller.Stop();controller.Tick();controller.SetKeepCursorOnSource(true);
        Check(Free()&&!controller.CursorHeldOnSource()&&fixture.acquires==acquired,"Stop and late ticks cannot resurrect the clip");
        start(Source::Monitor);controller.Invalidate();
        Check(!controller.Running()&&Free(),"display invalidation releases immediately");
        start(Source::Monitor);s.Fail(State::Unsafe,"control-affinity");
        Check(!controller.Running()&&Free(),"privacy loss releases immediately");
        start(Source::Monitor);s.Fail(State::RenderFailed,"render-frame");
        Check(!controller.Running()&&Free(),"render failure releases immediately");
        start(Source::Monitor);s.Fail(State::CaptureFailed,"capture-frame");
        Check(!controller.Running()&&Free(),"capture failure releases immediately");
        start(Source::Monitor);
        {
            MirrorController::Impl::Operation operation(s);
            controller.Stop();
            Check(s.clearPending&&Free(),"reentrant Stop releases before deferred COM teardown");
        }
        start(Source::Monitor);
        s.BeginVerification(nullptr,L"src",false);s.busy=false;
        Check(!s.running&&Free(),"new verification releases the old screen before source switch");
        start(Source::Window);
        Check(Free()&&!controller.CursorHeldOnSource(),"switch from screen to window has no stale clip");
        controller.Stop();start(Source::Monitor);fixture.refuseRelease=true;controller.Stop();
        Check(!Free()&&!controller.Running(),"transient release denial keeps cleanup pending");
        fixture.refuseRelease=false;controller.Tick();
        Check(Free()&&!controller.CursorHeldOnSource(),"idle controller tick completes delayed release");
        start(Source::Monitor);fixture.refuseRelease=true;controller.Stop();
        fixture.refuseRelease=false;fixture.current={20,20,800,640};controller.Tick();
        Check(fixture.current.left==20,"delayed release does not disturb a new owner");
        fixture.current=fixture.desktop;
        start(Source::Monitor);
        Check(controller.CursorHeldOnSource(),"final active session ready for destructor cleanup");
    }
};
}
int wmain(int argc,wchar_t **argv)
{
    if(argc==2&&std::wstring(argv[1])==L"--native")return NativeReadback();
    if(argc!=2)return 2;
    report.open(argv[1],std::ios::binary);
    if(!report)return 2;
    report<<"{\"physicalTwoDisplayTest\":false,\"syntheticClipApi\":true,\"checks\":[\n";
    CheckLayouts();CheckOwnership();MirrorRegressionAccess::CheckLifecycle();
    Check(Free(),"controller destruction releases active confinement");
    MirrorRegressionAccess::CheckLiveCapture();
    report<<"\n],\"passed\":"<<passed<<",\"failed\":"<<failed<<"}\n";
    return failed?1:0;
}
#endif
