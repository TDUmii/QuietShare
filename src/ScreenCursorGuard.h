#pragma once
#include "Mirror.h"
#include <algorithm>
#include <atomic>
#include <thread>

namespace quietshare::mirror_detail
{
// Windows uses half-open monitor rectangles. The first pixel of the display
// to the right is source.right, not source.right + 1. Preserve the other
// coordinate so the user can still slide along the edge and use the taskbar.
inline POINT SourcePixel(RECT source,POINT point)
{
    return {std::clamp(point.x,source.left,source.right-1),
            std::clamp(point.y,source.top,source.bottom-1)};
}
// A broad existing restriction can span more than one display, e.g. while
// dragging a window. Restrict movement to its overlap with the source, but
// never widen or replace it. Leave disjoint or already narrower clips alone.
inline bool MovementBounds(const RECT &clip,const RECT &source,RECT &allowed)
{
    if(!IntersectRect(&allowed,&source,&clip))return false;
    if(EqualRect(&allowed,&source))return true;
    const POINT center{source.left+(source.right-source.left)/2,source.top+(source.bottom-source.top)/2};
    return !EqualRect(&allowed,&clip)&&PtInRect(&allowed,center);
}

// A focus change can remove ClipCursor between two renderer ticks. Keep a
// movement-only boundary on a dedicated message thread for that gap. There
// is no keyboard hook, input history, window enumeration or UI work here.
class ScreenEdgeFilter
{
    struct Session
    {
        const RECT source;
        const HMONITOR monitor;
        HANDLE stop=CreateEventW(nullptr,TRUE,FALSE,nullptr);
        HANDLE ready=CreateEventW(nullptr,TRUE,FALSE,nullptr);
        std::atomic<bool> active{true},installed{false};
        bool correcting=false; // hook thread only
        Session(RECT src,HMONITOR handle):source(src),monitor(handle){}
        ~Session(){if(stop)CloseHandle(stop);if(ready)CloseHandle(ready);}
    };
    std::unique_ptr<Session> session;
    std::thread worker;
    static inline thread_local Session *local=nullptr;
    ULONGLONG nextAttempt=0;

    static LRESULT CALLBACK Move(int code,WPARAM message,LPARAM data)
    {
        Session *s=local;
        if(code==HC_ACTION&&message==WM_MOUSEMOVE&&data&&s&&s->active&&!s->correcting) {
            const POINT proposed=reinterpret_cast<const MSLLHOOKSTRUCT *>(data)->pt;
            if(!PtInRect(&s->source,proposed)) {
                RECT current{},allowed{};
                if(GetClipCursor(&current)&&MovementBounds(current,s->source,allowed)&&
                   MonitorUnchanged(s->monitor,s->source)&&s->active) {
                    const POINT edge=SourcePixel(allowed,proposed);
                    POINT actual{};
                    if(GetPhysicalCursorPos(&actual)&&(actual.x!=edge.x||actual.y!=edge.y)&&s->active) {
                        s->correcting=true;
                        SetPhysicalCursorPos(edge.x,edge.y);
                        s->correcting=false;
                    }
                    return 1; // Reject only this out-of-bounds movement.
                }
            }
        }
        return CallNextHookEx(nullptr,code,message,data);
    }
    static void Run(Session *s)
    {
        local=s;
        const HHOOK hook=SetWindowsHookExW(WH_MOUSE_LL,Move,GetModuleHandleW(nullptr),0);
        s->installed=hook!=nullptr;
        SetEvent(s->ready);
        if(hook) {
            while(s->active&&MsgWaitForMultipleObjectsEx(1,&s->stop,INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE)==WAIT_OBJECT_0+1) {
                MSG msg{};
                while(s->active&&PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
                    if(msg.message==WM_QUIT){s->active=false;break;}
                    DispatchMessageW(&msg);
                }
            }
            UnhookWindowsHookEx(hook);
        }
        s->installed=false;
        local=nullptr;
    }
public:
    ~ScreenEdgeFilter(){Stop();}
    static bool MonitorUnchanged(HMONITOR handle,const RECT &bounds)
    {
        if(!handle)return true; // Geometry-only test layouts have no monitor handle.
        MONITORINFO info{};info.cbSize=sizeof(info);
        return GetMonitorInfoW(handle,&info)&&EqualRect(&bounds,&info.rcMonitor);
    }
    bool Running() const {return session&&session->installed&&session->active;}
    void Stop()
    {
        if(session){session->active=false;if(session->stop)SetEvent(session->stop);}
        if(worker.joinable())worker.join();
        session.reset();nextAttempt=0;
    }
    void Ensure(const RECT &source,HMONITOR handle,ULONGLONG now)
    {
        if(Running()||now<nextAttempt)return;
        Stop();nextAttempt=now+1000;
        try {
            session=std::make_unique<Session>(source,handle);
            if(!session->stop||!session->ready)return;
            worker=std::thread(Run,session.get());
            // The normal OS clip remains available if the filter cannot start.
            WaitForSingleObject(session->ready,150);
        } catch(...) {session.reset();}
    }
};

class ScreenCursorGuard
{
    RECT source{},desktop{},owned{};
    HMONITOR monitor=nullptr;
    ScreenEdgeFilter filter;
    bool held=false;
    ULONGLONG nextCheck=0,nextAcquire=0;

    // Also cover cursor warps which can bypass the input message path. Never
    // accept a successful clip readback as proof of the pointer's position.
    bool CheckPosition() const
    {
        POINT p{};
        if(!GetPhysicalCursorPos(&p))return false;
        if(PtInRect(&source,p))return true;
        RECT current{},allowed{};
        if(!ScreenEdgeFilter::MonitorUnchanged(monitor,source)||!GetClipCursor(&current)||
           !MovementBounds(current,source,allowed))return false;
        const POINT edge=SourcePixel(allowed,p);
        return SetPhysicalCursorPos(edge.x,edge.y)&&GetPhysicalCursorPos(&p)&&PtInRect(&source,p);
    }
public:
    ScreenCursorGuard()=default;
    ScreenCursorGuard(const ScreenCursorGuard&)=delete;
    ScreenCursorGuard& operator=(const ScreenCursorGuard&)=delete;
    ~ScreenCursorGuard(){Stop();}
    bool Held() const {return held;}
    void Release()
    {
        held=false;filter.Stop();nextCheck=nextAcquire=0;
        if(IsRectEmpty(&owned))return;
        RECT current{};
        // On a transient desktop switch, retain ownership and retry safely.
        if(!GetClipCursor(&current))return;
        if(EqualRect(&current,&owned)&&!ClipCursor(nullptr))return;
        owned={};
    }
    void Stop()
    {
        Release();source={};desktop={};monitor=nullptr;
    }
    void Start(const MonitorInfo &selected,const std::vector<MonitorInfo> &topology)
    {
        Stop();
        if(topology.size()<2||IsRectEmpty(&selected.bounds))return;
        bool found=false;
        for(const auto &item:topology) {
            if(IsRectEmpty(&item.bounds))return;
            if(item.stableId==selected.stableId&&EqualRect(&item.bounds,&selected.bounds))found=true;
            UnionRect(&desktop,&desktop,&item.bounds);
        }
        if(found&&!EqualRect(&desktop,&selected.bounds)){source=selected.bounds;monitor=selected.handle;}
    }
    void Refresh(bool enabled,ULONGLONG now,bool force=false)
    {
        if(!enabled||IsRectEmpty(&source)){Release();return;}
        if(!force&&now<nextCheck)return;
        nextCheck=now+16;
        if(!IsRectEmpty(&owned)&&!EqualRect(&owned,&source)) {
            Release();
            if(!IsRectEmpty(&owned))return;
        }
        RECT current{};
        held=false;
        if(!GetClipCursor(&current))return;
        if(!EqualRect(&current,&owned))owned={};
        // Write only over an unrestricted desktop. A larger readback can
        // already span every monitor; keep it intact and use the move filter.
        if(EqualRect(&current,&desktop)&&(force||now>=nextAcquire)) {
            nextAcquire=0;
            if(ClipCursor(&source)) {
                owned=source;
                if(!GetClipCursor(&current))return;
                if(!EqualRect(&current,&owned)){owned={};nextAcquire=now+500;}
            } else nextAcquire=now+500;
        }
        const bool clipped=EqualRect(&current,&source);
        RECT allowed{};
        if(!MovementBounds(current,source,allowed)){filter.Stop();return;}
        filter.Ensure(source,monitor,now);
        held=(clipped||filter.Running())&&CheckPosition();
    }
};
} // namespace quietshare::mirror_detail
