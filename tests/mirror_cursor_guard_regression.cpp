// Only this translation unit substitutes a deterministic desktop. The normal
// suite neither moves nor confines the real mouse. --native probes readback
// on a one-pixel inset at the edge furthest from the cursor, then releases it.
#define QUIETSHARE_MIRROR_REGRESSION
#include "../src/Mirror.h"
#include <fstream>
#include <iostream>
#include <cwchar>
#include <atomic>
#include <random>

namespace
{
struct ClipFixture {
    RECT desktop{},current{};
    POINT actual{};
    unsigned reads=0,acquires=0,releases=0,positionReads=0,moves=0,passedThrough=0;
    bool refuseRead=false,refuseSet=false,refuseRelease=false,replaceOnSet=false,real=false;
    bool refuseHook=false,refuseMove=false,refusePosition=false,ignoreMove=false;
} fixture;
std::atomic<HWND> filterWindow{nullptr};
std::atomic<unsigned> installs{0},removals{0};
struct ProposedMove { int code; WPARAM message; MSLLHOOKSTRUCT input; };
constexpr UINT TestMovement=WM_APP+487;
constexpr LRESULT Forwarded=73;

// A message-only window on the real worker thread delivers test moves to
// the production callback. No system-wide mouse movement is generated.
LRESULT CALLBACK FixtureProc(HWND h,UINT message,WPARAM wp,LPARAM lp)
{
    if(message==TestMovement) {
        const auto hook=reinterpret_cast<HOOKPROC>(GetWindowLongPtrW(h,GWLP_USERDATA));
        const auto &move=*reinterpret_cast<const ProposedMove *>(lp);
        return hook(move.code,move.message,reinterpret_cast<LPARAM>(&move.input));
    }
    return DefWindowProcW(h,message,wp,lp);
}
HHOOK WINAPI InstallFilter(int kind,HOOKPROC hook,HINSTANCE module,DWORD thread)
{
    if(kind!=WH_MOUSE_LL||!hook||!module||thread||fixture.refuseHook)return nullptr;
    if(fixture.real) {
        const HHOOK installed=SetWindowsHookExW(kind,hook,module,thread);
        if(installed)++installs;
        return installed;
    }
    HWND h=CreateWindowExW(0,L"STATIC",L"",0,0,0,0,0,HWND_MESSAGE,nullptr,module,nullptr);
    if(!h)return nullptr;
    SetWindowLongPtrW(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(hook));
    SetWindowLongPtrW(h,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(FixtureProc));
    filterWindow=h;++installs;
    return reinterpret_cast<HHOOK>(h);
}
BOOL WINAPI RemoveFilter(HHOOK hook)
{
    if(fixture.real) {
        const BOOL removed=UnhookWindowsHookEx(hook);
        if(removed)++removals;
        return removed;
    }
    filterWindow=nullptr;++removals;
    return DestroyWindow(reinterpret_cast<HWND>(hook));
}
LRESULT WINAPI NextFilter(HHOOK hook,int code,WPARAM wp,LPARAM lp)
{
    if(fixture.real)return CallNextHookEx(hook,code,wp,lp);
    ++fixture.passedThrough;return Forwarded;
}
BOOL WINAPI ReadPhysical(LPPOINT point)
{
    if(fixture.real)return GetPhysicalCursorPos(point);
    ++fixture.positionReads;
    if(fixture.refusePosition)return FALSE;
    *point=fixture.actual;return TRUE;
}
BOOL WINAPI WritePhysical(int x,int y)
{
    if(fixture.real)return FALSE; // No test can reposition the user's mouse.
    ++fixture.moves;
    if(fixture.refuseMove)return FALSE;
    if(!fixture.ignoreMove)fixture.actual={x,y};
    return TRUE;
}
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
#define SetWindowsHookExW InstallFilter
#define UnhookWindowsHookEx RemoveFilter
#define CallNextHookEx NextFilter
#define GetPhysicalCursorPos ReadPhysical
#define SetPhysicalCursorPos WritePhysical
#define EnumDisplayMonitors TestEnumerate
#define GetMonitorInfoW TestMonitorInfo
#include "../src/Mirror.cpp"
#undef GetMonitorInfoW
#undef EnumDisplayMonitors
#undef ClipCursor
#undef GetClipCursor
#undef SetWindowsHookExW
#undef UnhookWindowsHookEx
#undef CallNextHookEx
#undef GetPhysicalCursorPos
#undef SetPhysicalCursorPos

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
LRESULT Propose(POINT point,WPARAM message=WM_MOUSEMOVE,int code=HC_ACTION,DWORD flags=0)
{
    const HWND target=filterWindow.load();
    if(!target)return -1;
    ProposedMove move{code,message,{}};
    move.input.pt=point;move.input.flags=flags;
    DWORD_PTR result=0;
    if(!SendMessageTimeoutW(target,TestMovement,0,reinterpret_cast<LPARAM>(&move),
                            SMTO_ABORTIFHUNG|SMTO_BLOCK,2000,&result))return -2;
    return static_cast<LRESULT>(result);
}
bool At(POINT expected){return expected.x==fixture.actual.x&&expected.y==fixture.actual.y;}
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
    for(unsigned i=0;i<16;++i)guard.Refresh(true,300+i);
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
    Check(guard.Held()&&Free()&&fixture.acquires==1&&Propose({1920,330})==1&&At({1919,330}),
          "clip denial backs off while the movement filter protects the right edge");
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
void CheckPointerMotion()
{
    const auto src=Monitor(L"main",{0,0,1920,1080}),dst=Monitor(L"right",{1920,0,3840,1080});
    const RECT desktop{0,0,3840,1080};
    ScreenCursorGuard guard;
    Reset(desktop);fixture.actual={1918,400};
    guard.Start(src,{src,dst});
    Check(!filterWindow&&fixture.actual.x==1918,"no input filter before confirmed enabled share");
    guard.Refresh(true,100);
    Check(filterWindow&&guard.Held(),"screen lock starts a dedicated movement thread");
    const auto reads=fixture.reads;
    Check(Propose({1919,400})==Forwarded&&!fixture.moves&&fixture.reads==reads,
          "last pixel on source is usable without a cursor write");
    fixture.current=desktop; // Task switch one millisecond into the refresh interval.
    guard.Refresh(true,101);
    Check(Free()&&Propose({1920,400})==1&&At({1919,400}),
          "right edge rejects x=1920 before the next watchdog tick");
    Check(Propose({3839,849})==1&&At({1919,849}),"fast flick across right display slides down the source edge");
    Check(Propose({1920,0})==1&&At({1919,0}),"right top corner stays accessible");
    Check(Propose({1920,1079})==1&&At({1919,1079}),"right taskbar corner stays accessible");
    const unsigned writes=fixture.moves;
    Check(Propose({3900,1200})==1&&At({1919,1079})&&fixture.moves==writes,
          "repeated push against right bottom does not churn the pointer");
    Check(Propose({1920,180},WM_MOUSEMOVE,HC_ACTION,LLMHF_INJECTED)==1&&At({1919,180}),
          "absolute and injected movement cannot cross the right edge");
    Check(Propose({1500,120})==Forwarded,"return motion into source is not swallowed");
    Check(Propose({-1,655})==1&&At({0,655})&&Propose({580,-1})==1&&At({580,0})&&
          Propose({620,1080})==1&&At({620,1079}),"left top and bottom clamp without losing motion parallel to edge");
    bool passes=true;
    const auto before=fixture.moves;
    for(WPARAM message:{WM_LBUTTONDOWN,WM_LBUTTONUP,WM_RBUTTONDOWN,WM_RBUTTONUP,
        WM_MBUTTONDOWN,WM_MBUTTONUP,WM_XBUTTONDOWN,WM_XBUTTONUP,WM_MOUSEWHEEL,WM_MOUSEHWHEEL}) {
        passes=passes&&Propose({2000,200},message)==Forwarded;
    }
    Check(passes&&fixture.moves==before,"button presses releases and wheel messages always pass");
    Check(Propose({2870,310},WM_MOUSEMOVE,-1)==Forwarded&&fixture.moves==before,"negative hook codes pass without reading coordinates");
    fixture.current=src.bounds;
    fixture.actual={2180,915};
    guard.Refresh(true,117);
    Check(guard.Held()&&At({1919,915}),"physical escape is corrected even if Windows still reports the requested rectangle");
    fixture.actual={2100,430};fixture.ignoreMove=true;guard.Refresh(true,140);
    Check(!guard.Held()&&At({2100,430}),"successful write without actual correction is not reported as locked");
    fixture.ignoreMove=false;fixture.refuseMove=true;guard.Refresh(true,160);
    Check(!guard.Held(),"failed physical correction is reported");
    fixture.refuseMove=false;guard.Refresh(true,180);
    Check(guard.Held()&&At({1919,430}),"pointer correction recovers without restarting share");
    fixture.refusePosition=true;guard.Refresh(true,200);
    Check(!guard.Held()&&Propose({1920,570})==1,"unreadable actual position cannot create a false success or let an edge move through");
    fixture.refusePosition=false;
    fixture.current={10,12,720,420};
    const auto foreignWrites=fixture.moves;
    Check(Propose({2201,98})==Forwarded&&fixture.moves==foreignWrites,
          "a new narrow foreign clip wins even before the next tick");
    guard.Refresh(true,220);
    Check(!filterWindow&&!guard.Held(),"narrow competing application suspends movement filter");
    fixture.current=desktop;guard.Refresh(true,240);
    Check(guard.Held()&&Propose({1920,300})==1&&At({1919,300}),"screen guard resumes after competing restriction ends");
    guard.Refresh(false,241);
    Check(!filterWindow&&!guard.Held()&&Free()&&Propose({1920,540})==-1,"release removes the worker and the system clip immediately");
    guard.Stop();

    Reset(desktop);fixture.current={-1,-1,3841,1081};
    guard.Start(src,{dst,src});guard.Refresh(true,10);
    Check(guard.Held()&&!fixture.acquires&&Propose({2040,83})==1&&At({1919,83}),
          "oversized Windows readback cannot disable right boundary");
    guard.Stop();
    Check(!fixture.releases&&fixture.current.right==3841,"unowned larger desktop readback is preserved");
    Reset(desktop);fixture.current={0,14,2800,1040};
    guard.Start(src,{src,dst});guard.Refresh(true,1);
    Check(guard.Held()&&Propose({2456,1061})==1&&At({1919,1039})&&!fixture.acquires,
          "cross-monitor work-area constraint still blocks right movement without widening it");
    guard.Stop();Check(!fixture.releases&&fixture.current.right==2800,"work-area constraint is left intact");
    Reset(desktop);fixture.current=dst.bounds;
    guard.Start(src,{src,dst});guard.Refresh(true,1);
    Check(!guard.Held()&&!filterWindow&&!fixture.acquires&&!fixture.moves,"constraint entirely outside source is never fought");
    guard.Stop();
    Reset(desktop);fixture.refuseHook=true;
    guard.Start(src,{src,dst});guard.Refresh(true,1);
    Check(guard.Held()&&!filterWindow&&SameRect(fixture.current,src.bounds),"native clipping remains available if filter creation fails");
    fixture.actual={1940,201};guard.Refresh(true,40);
    Check(At({1919,201})&&guard.Held(),"watchdog catches right escape without a hook");
    fixture.refuseHook=false;guard.Refresh(true,1100);
    Check(guard.Held()&&filterWindow,"failed movement filter installation retries with backoff");
    guard.Stop();
    Reset(desktop);fixture.refuseSet=true;fixture.refuseHook=true;
    guard.Start(src,{src,dst});guard.Refresh(true,20);
    Check(!guard.Held()&&!filterWindow&&Free(),"failure of both mechanisms is visible and leaves no false lock");
    guard.Stop();
    Reset(desktop);fixture.current=src.bounds;
    guard.Start(src,{src,dst});guard.Refresh(true,30);
    Check(guard.Held()&&Propose({1920,123})==1&&At({1919,123})&&!fixture.acquires,
          "existing source-sized clip gets right-edge protection without taking ownership");
    guard.Stop();Check(!fixture.releases&&!filterWindow,"matching pre-existing clip is never cleared");

    unsigned trials=0;
    for(const RECT source:{RECT{0,0,1920,1080},RECT{-2560,-240,0,1200},RECT{1920,0,5760,2160},
                           RECT{-1080,-200,0,1720},RECT{0,0,1366,768},RECT{-1600,-900,0,0}}) {
        const auto origin=Monitor(L"a",source);
        const auto right=Monitor(L"b",{source.right,source.top,source.right+1920,source.bottom});
        RECT all{};UnionRect(&all,&source,&right.bounds);
        Reset(all);fixture.actual={source.left,source.top};guard.Start(origin,{right,origin});guard.Refresh(true,10);
        fixture.current=all;
        bool correct=guard.Held();
        for(LONG y=source.top;y<source.bottom;++y) {
            const LONG x=source.right+((y-source.top)*107)%1920;
            const auto result=Propose({x,y});
            correct=correct&&result==1&&At({source.right-1,y});++trials;
        }
        Check(correct,"full right seam protects every scanline in layout "+std::to_string(trials));
        guard.Stop();
    }
    Check(trials==8268&&!filterWindow&&installs.load()==removals.load(),
          "8268 right crossings leave no worker after teardown");
}
// Optional deterministic stress run. Only the test message window receives
// input. Vary placement, resolution, order, ownership and speed independently.
int StressRightEdge()
{
    constexpr unsigned seed=267,layouts=20000;
    constexpr LONG sizes[][2]={{1366,768},{1920,1080},{1024,768},{1280,720},{1080,1920},
                                {2560,1440},{3840,2160},{2160,3840},{1440,900},{5120,1440},{7680,4320}};
    std::mt19937 rng(seed);
    unsigned resets=0,escapes=0,blocked=0,fast=0,negative=0,portrait=0,three=0,denied=0;
    for(unsigned i=0;i<layouts;++i) {
        const auto &srcSize=sizes[rng()%std::size(sizes)], &dstSize=sizes[rng()%std::size(sizes)];
        const LONG width=srcSize[0],height=srcSize[1],dx=dstSize[0],dy=dstSize[1];
        const LONG offset=static_cast<LONG>(rng()%(height+dy-1))-dy+1;
        const LONG left=i%3==0?-width:0,top=left?-offset:0;
        const RECT src{left,top,left+width,top+height};
        const auto source=Monitor(L"source",src);
        std::vector<MonitorInfo> monitors{source,Monitor(L"right",{src.right,top+offset,src.right+dx,top+offset+dy})};
        if(i%4==0){monitors.push_back(Monitor(L"third",{left-1280,-400,left,680}));++three;}
        std::shuffle(monitors.begin(),monitors.end(),rng);
        RECT desktop{};
        for(const auto &item:monitors)UnionRect(&desktop,&desktop,&item.bounds);
        negative+=left<0;portrait+=height>width;
        Reset(desktop);
        fixture.actual={src.right-8,top+height/2};
        fixture.refuseSet=i%7==0;denied+=fixture.refuseSet;
        ScreenCursorGuard guard;
        guard.Start(source,monitors);guard.Refresh(true,100);
        auto fail=[i](const char *reason) {
            std::cerr<<"FAIL layout "<<i<<": "<<reason<<'\n';return 1;
        };
        if(!guard.Held()||!filterWindow)return fail("initial lock");
        for(int j=0;j<20;++j) {
            const LONG y=top+static_cast<LONG>(rng()%height),overshoot=static_cast<LONG>(rng()%dx);
            if(j%4==0){fixture.current=desktop;++resets;}
            if(j%7==0) {
                fixture.current=src;fixture.actual={src.right+overshoot,y};
                guard.Refresh(true,160+50*j);
                if(!At({src.right-1,y})||!guard.Held())return fail("stale clip readback");
                ++escapes;
            }
            const LONG x=src.right+(j%3?overshoot:0);
            if(Propose({x,y},WM_MOUSEMOVE,HC_ACTION,j%2?LLMHF_INJECTED:0)!=1||!At({src.right-1,y}))
                return fail("right edge");
            ++blocked;fast+=x>src.right+50;
            if(Propose({src.right-1,y})!=Forwarded||Propose({x,y},WM_MOUSEWHEEL)!=Forwarded)
                return fail("valid motion or wheel swallowed");
        }
        guard.Refresh(false,2000);
        if(guard.Held()||filterWindow||installs.load()!=removals.load())return fail("release");
    }
    std::cout<<"{\"seed\":"<<seed<<",\"simulatedRightLayouts\":"<<layouts<<",\"threeScreens\":"<<three
             <<",\"negativeSources\":"<<negative<<",\"portraitSources\":"<<portrait<<",\"clipDeniedAtStart\":"<<denied
             <<",\"clipResets\":"<<resets<<",\"staleReadbackEscapesRepaired\":"<<escapes
             <<",\"rightCrossingsBlocked\":"<<blocked<<",\"fastCrossings\":"<<fast
             <<",\"validMovesPassed\":"<<blocked<<",\"wheelEventsPassed\":"<<blocked<<",\"installed\":"<<installs.load()
             <<",\"removed\":"<<removals.load()<<",\"failed\":0}\n";
    return 0;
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
    RECT during{};POINT actual{};
    const bool applied=guard.Held()&&GetClipCursor(&during)&&SameRect(during,src.bounds);
    const bool inside=GetPhysicalCursorPos(&actual)&&PtInRect(&src.bounds,actual);
    const bool installed=installs.load()==1&&removals.load()==0;
    guard.Stop();
    const bool restored=GetClipCursor(&after)&&SameRect(after,before);
    Check(applied,"Windows accepted the one-pixel inset and returned the exact requested bounds");
    Check(inside,"Windows reports actual pointer inside requested physical coordinates");
    Check(installed,"Windows installed the real movement-only filter on the worker thread");
    Check(removals.load()==1,"worker unhooked before Stop returned");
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
                fixture.current=fixture.desktop;
                const LONG y=primary->bounds.top+80;
                Check(Propose({primary->bounds.right,y})==1&&At({primary->bounds.right-1,y}),
                      "real WGC running with simulated right movement before the next render tick");
                fixture.actual={primary->bounds.right+42,y+11};
                fixture.current=primary->bounds;s.testElapsed+=24;controller.Tick();
                Check(controller.CursorHeldOnSource()&&At({primary->bounds.right-1,y+11}),
                      "live WGC watchdog repairs an escaped pointer with stale successful clip readback");
                Check(projector&&session&&controller.HandleDisplayChange()&&controller.CursorHeldOnSource(),
                      "unchanged display notification preserves the live guard");
                controller.SetKeepCursorOnSource(false);
                Check(!filterWindow&&Propose({primary->bounds.right,y})==-1,
                      "live release detaches edge protection with the projector still running");
                Check(Free()&&controller.Projector()==projector&&s.capture.session.get()==session,"live release preserves projector and WGC session");
                controller.SetKeepCursorOnSource(true);
                Check(controller.CursorHeldOnSource()&&s.capture.session.get()==session,"live re-enable keeps capture identity");
                ShowWindow(owner,SW_SHOWMINNOACTIVE);
                fixture.current=fixture.desktop;
                Check(Propose({primary->bounds.right+300,y+39})==1&&At({primary->bounds.right-1,y+39}),
                      "minimized WGC controller rejects a large right flick without waiting for a frame");
                s.testElapsed+=100;controller.Tick();
                Check(IsIconic(owner)&&controller.Running()&&controller.CursorHeldOnSource()&&SameRect(fixture.current,primary->bounds),
                      "live minimized controller recovers an OS-cleared clip");
                ShowWindow(owner,SW_SHOWNOACTIVATE);
                controller.Tick();
                Check(controller.Running()&&controller.CursorHeldOnSource(),"live restore retains the source bound");
                if(overlay) {
                    const bool switched=controller.StartFrames(primary->stableId,target.stableId);
                    Check(switched&&controller.Running()&&controller.CursorHeldOnSource()&&SameRect(fixture.current,primary->bounds)&&filterWindow,"live switch to tab frame projection keeps the source mouse boundary");
                    controller.Stop();
                } else {
                    appendOutput=false;
                    Check(!controller.HandleDisplayChange()&&!controller.Running()&&!controller.CursorHeldOnSource()&&Free()&&!filterWindow,
                          "loss of the simulated target revokes live output and frees the mouse");
                    appendOutput=true;
                }
            }
            const bool restarted=controller.Start(primary->stableId,target.stableId);
            Check(restarted&&controller.CursorHeldOnSource(),"fresh Start after output recovery re-arms guard");
            if(restarted) {
                SendMessageW(controller.Projector(),WM_POWERBROADCAST,PBT_APMSUSPEND,0);
                Check(!controller.Running()&&!controller.CursorHeldOnSource()&&Free()&&!filterWindow,"actual suspend message releases cursor and stops projector");
            }
            controller.SetKeepCursorOnSource(false);
            const auto changes=fixture.acquires;
            Check(controller.Start(primary->stableId,target.stableId)&&controller.Running()&&Free()&&changes==fixture.acquires,
                  "live Start respects an opt-out set before confirmation");
            controller.SetKeepCursorOnSource(true);
            if(controller.Projector())SendMessageW(controller.Projector(),WM_CLOSE,0,0);
            Check(!controller.Running()&&!controller.CursorHeldOnSource()&&Free()&&!filterWindow,"closing the real projector HWND releases the clip");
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
            const std::string name=kind==Source::Window?"external window":"built-in tab";
            start(kind);
            Check(controller.CursorHeldOnSource()&&SameRect(fixture.current,src.bounds)&&filterWindow,
                  name+" starts locked without a manual toggle");
            fixture.current=fixture.desktop;
            Check(Propose({1920,444})==1&&At({1919,444})&&Propose({3800,1079})==1&&At({1919,1079}),
                  name+" blocks the first right pixel and a fast flick after a focus change");
            controller.SetKeepCursorOnSource(false);
            Check(controller.Running()&&!controller.CursorHeldOnSource()&&Free()&&!filterWindow&&Propose({1920,444})==-1,
                  name+" releases immediately without interrupting projection");
            controller.SetKeepCursorOnSource(true);
            Check(controller.CursorHeldOnSource()&&SameRect(fixture.current,src.bounds),kind==Source::Window?"external window keeps the source mouse boundary":"built-in tab keeps the source mouse boundary");
            controller.Stop();
            Check(Free()&&!filterWindow&&!controller.CursorHeldOnSource(),name+" stops without a residual boundary");
        }
        controller.SetKeepCursorOnSource(false);start(Source::Monitor);
        Check(controller.Running()&&!controller.CursorHeldOnSource()&&Free(),"saved opt-out bypasses monitor confinement");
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
        Check(controller.CursorHeldOnSource()&&SameRect(fixture.current,src.bounds),"switch from screen to window keeps the source mouse boundary");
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
    if(argc==2&&std::wstring(argv[1])==L"--stress")return StressRightEdge();
    if(argc!=2)return 2;
    report.open(argv[1],std::ios::binary);
    if(!report)return 2;
    report<<"{\"physicalTwoDisplayTest\":false,\"syntheticClipApi\":true,\"syntheticPointerMotion\":true,\"checks\":[\n";
    CheckLayouts();CheckOwnership();CheckPointerMotion();MirrorRegressionAccess::CheckLifecycle();
    Check(Free(),"controller destruction releases active confinement");
    MirrorRegressionAccess::CheckLiveCapture();
    Check(!filterWindow&&installs.load()==removals.load(),"all movement workers retired after live WGC teardown");
    report<<"\n],\"passed\":"<<passed<<",\"failed\":"<<failed<<"}\n";
    return failed?1:0;
}
#endif
