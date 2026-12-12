// Include the production renderer in this focused native test translation unit
// so no test API or projection bypass is shipped in the application.
#define QUIETSHARE_MIRROR_REGRESSION
#include "../src/Mirror.h"
namespace
{
unsigned guardBeeps=0,guardRestores=0,guardWakeups=0;
UINT guardSound=0;
HWND guardTarget=nullptr;
int guardCommand=0;
bool allowRestore=true;
BOOL WINAPI RecordAlert(UINT type)
{
    ++guardBeeps;guardSound=type;return TRUE;
}
BOOL WINAPI RecordRestore(HWND target,int command)
{
    if(command==SW_SHOWMINNOACTIVE)++guardWakeups;
    else ++guardRestores;
    guardTarget=target;guardCommand=command;
    return allowRestore&&ShowWindowAsync(target,command);
}
}
// Count production requests without playing a sound during automated QA.
// The native restore is real except in the explicit refusal fixture.
#define MessageBeep RecordAlert
#define ShowWindowAsync RecordRestore
#include "../src/Mirror.cpp"
#undef ShowWindowAsync
#undef MessageBeep
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <psapi.h>

using namespace quietshare;
namespace
{
int passed=0,failed=0;
struct SoakMetrics
{
    bool actualWgcCanary=false;
    size_t monitorCount=0;
    ULONGLONG elapsedMs=0,workingSetStart=0,workingSetEnd=0,workingSetMin=0,workingSetMax=0;
    unsigned framesPresented=0,samples=0;
    DWORD gdiStart=0,gdiEnd=0;
    bool minimized=false,restored=false;
} soak;
ULONGLONG WorkingSetBytes()
{
    using Query=BOOL(WINAPI *)(HANDLE,PPROCESS_MEMORY_COUNTERS,DWORD);
    const auto query=Procedure<Query>(GetModuleHandleW(L"kernel32.dll"),"K32GetProcessMemoryInfo");
    PROCESS_MEMORY_COUNTERS info{};info.cb=sizeof(info);
    return query&&query(GetCurrentProcess(),&info,sizeof(info))?info.WorkingSetSize:0;
}
void Check(bool result,const char *name)
{
    std::cout<<(result?"PASS ":"FAIL ")<<name<<'\n';if(result)++passed;else++failed;
}
struct TimestampFrame final : CaptureFrame
{
    INT64 timestamp=0;
    HRESULT result=S_OK;
    Size32 size{};
    HRESULT sizeResult=E_NOTIMPL;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void **value) override {if(value)*value=nullptr;return E_NOINTERFACE;}
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE Surface(IInspectable **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE SystemRelativeTime(INT64 *time) override {*time=timestamp;return result;}
    HRESULT STDMETHODCALLTYPE ContentSize(Size32 *value) override {*value=size;return sizeResult;}
};
struct ResizePool final : FramePool
{
    CaptureFrame *next=nullptr;
    unsigned recreates=0;
    Size32 recreated{};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void **value) override {if(value)*value=nullptr;return E_NOINTERFACE;}
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE Recreate(IInspectable *,INT32,INT32,Size32 size) override {++recreates;recreated=size;return S_OK;}
    HRESULT STDMETHODCALLTYPE TryGetNextFrame(CaptureFrame **value) override {*value=next;if(next)next->AddRef();next=nullptr;return S_OK;}
    HRESULT STDMETHODCALLTYPE FrameArrived(IUnknown *,INT64 *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE RemoveFrameArrived(INT64) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE CreateCaptureSession(CaptureItem *,CaptureSession **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE DispatcherQueue(IInspectable **) override {return E_NOTIMPL;}
};
void CheckResizeFrames()
{
    Capture capture;ResizePool pool;TimestampFrame supplied;supplied.timestamp=1;supplied.sizeResult=S_OK;
    capture.size=capture.poolSize={640,480};*capture.pool.put()=&pool;
    Com<CaptureFrame> frame;Com<ID3D11Texture2D> texture;
    for(const Size32 size:{Size32{0,0},Size32{0,480},Size32{640,0}}){
        supplied.size=size;pool.next=&supplied;
        Check(capture.Next(frame,texture,0,true)==S_FALSE&&!frame&&!texture&&!pool.recreates&&
              capture.size.Width==640&&capture.size.Height==480,
              "fullscreen empty window frame pauses without changing the capture source or pool");
    }
    supplied.size={0,0};pool.next=&supplied;
    Check(FAILED(capture.Next(frame,texture,0,false)),"empty monitor frame still fails closed");
    frame.reset();supplied.size={-1,480};pool.next=&supplied;
    Check(FAILED(capture.Next(frame,texture,0,true)),"negative window frame size still fails closed");
    frame.reset();supplied.size={1920,1080};pool.next=&supplied;
    Check(capture.Next(frame,texture,0,true)==S_FALSE&&!frame&&!texture&&!pool.recreates&&
          capture.size.Width==1920&&capture.size.Height==1080,
          "growing fullscreen dimensions wait for a full-sized buffer without presenting clipped pixels");
    Check(SUCCEEDED(capture.Next(frame,texture,0,true))&&!frame&&pool.recreates==1&&
          pool.recreated.Width==1920&&pool.recreated.Height==1080,
          "fullscreen pool recreation waits until the prior frame has been retired");
    capture.pool.reset();
}
struct TestSession final : CaptureSession
{
    ULONG releases=0;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void **value) override {if(value)*value=nullptr;return E_NOINTERFACE;}
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return ++releases;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE StartCapture() override {return E_NOTIMPL;}
};
void CheckFrameTiming()
{
    Check(CounterTime100ns(123456789,10000000)==123456789,"QPC native 10 MHz maps to capture TimeSpan ticks");
    Check(CounterTime100ns(30000000,3000000)==100000000,"QPC frequency conversion preserves seconds");
    Check(!CounterTime100ns(0,10000000)&&!CounterTime100ns(1000,0),"missing QPC time fails closed");
    for(unsigned fps:{15u,30u,60u})
    {
        INT64 next=0;unsigned frames=0;
        for(INT64 now=1;now<100000000;now+=80000)if(FrameDue(now,fps,next))++frames;
        Check(frames>=fps*10-1&&frames<=fps*10+1,"8 ms timer honors each average frame budget without integer-ms loss");
        INT64 late=0;FrameDue(1,fps,late);
        Check(FrameDue(100000000,fps,late)&&!FrameDue(100000000,fps,late),"paused UI resumes without a same-tick catch-up burst");
        Check(!FrameDue(0,fps,late),"missing frame clock cannot release a frame");
    }
    TimestampFrame frame;
    frame.timestamp=99;Check(FrameAfter(&frame,100)==S_FALSE,"queued positive canary frame before teardown never presents");
    frame.timestamp=100;Check(FrameAfter(&frame,100)==S_FALSE,"frame at teardown barrier stays excluded");
    frame.timestamp=101;Check(FrameAfter(&frame,100)==S_OK,"only compositor frames strictly after teardown can present");
    frame.result=E_FAIL;Check(FAILED(FrameAfter(&frame,100)),"unreadable compositor timestamp fails closed");
    Check(FAILED(FrameAfter(nullptr,100)),"missing capture frame fails closed");
}
EXECUTION_STATE ExecutionState()
{
    const auto previous=SetThreadExecutionState(ES_CONTINUOUS);
    if(previous)SetThreadExecutionState(previous|ES_CONTINUOUS);
    return previous;
}
void CheckExecutionRequest()
{
    const auto baseline=ExecutionState();
    Check(baseline!=0,"thread execution state can be inspected and restored");
    ProjectionExecutionRequest request;
    Check(request.Acquire(),"projection acquires its own system/display execution request");
    constexpr EXECUTION_STATE required=ES_SYSTEM_REQUIRED|ES_DISPLAY_REQUIRED;
    Check((ExecutionState()&required)==required,"active projection requests both system and display awake");
    Check(request.Acquire(),"repeated projection acquisition keeps the original restoration state");
    request.Release();
    Check(ExecutionState()==baseline,"projection release restores the prior UI thread execution state");
    request.Release();
    Check(ExecutionState()==baseline,"repeated release does not alter another execution request");
}
bool ReadBack(Capture &capture,Renderer &renderer,std::vector<unsigned char>&out)
{
    Com<ID3D11Texture2D> buffer,stage;
    if(FAILED(renderer.swap->GetBuffer(0,IID_ID3D11Texture2D,reinterpret_cast<void **>(buffer.put()))))return false;
    D3D11_TEXTURE2D_DESC desc{};buffer->GetDesc(&desc);desc.Usage=D3D11_USAGE_STAGING;
    desc.BindFlags=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;desc.MiscFlags=0;
    if(FAILED(capture.device->CreateTexture2D(&desc,nullptr,stage.put())))return false;
    capture.context->CopyResource(stage.get(),buffer.get());D3D11_MAPPED_SUBRESOURCE map{};
    if(FAILED(capture.context->Map(stage.get(),0,D3D11_MAP_READ,0,&map)))return false;
    out.resize(desc.Width*desc.Height*4);
    for(UINT y=0;y<desc.Height;++y)
        std::memcpy(out.data()+y*desc.Width*4,static_cast<unsigned char *>(map.pData)+y*map.RowPitch,desc.Width*4);
    capture.context->Unmap(stage.get(),0);return true;
}
bool ColorAt(const std::vector<unsigned char> &pixels,int width,int x,int y,COLORREF color)
{
    const size_t index=(static_cast<size_t>(y)*width+x)*4;
    return index+4<=pixels.size()&&Near(pixels.data()+index,color);
}
void CheckWindowCapture(HWND output)
{
    const auto monitors=EnumerateMonitors();
    if(monitors.empty()){Check(false,"window capture fixture has a display");return;}
    MirrorController apartment;
    const auto &monitor=monitors.front();
    const auto instance=GetModuleHandleW(nullptr);
    constexpr COLORREF selectedColor=RGB(190,24,30), coveringColor=RGB(22,175,80);
    const HBRUSH selectedBrush=CreateSolidBrush(selectedColor),coveringBrush=CreateSolidBrush(coveringColor);
    WNDCLASSW wc{};
    wc.lpfnWndProc=DefWindowProcW;wc.hInstance=instance;wc.hbrBackground=selectedBrush;
    wc.lpszClassName=L"QuietShareSyntheticCaptureTarget";RegisterClassW(&wc);
    wc.hbrBackground=coveringBrush;wc.lpszClassName=L"QuietShareSyntheticCaptureCover";RegisterClassW(&wc);
    const int x=monitor.bounds.left+180,y=monitor.bounds.top+135;
    const HWND selected=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"QuietShareSyntheticCaptureTarget",
        L"Synthetic selected window",WS_POPUP|WS_VISIBLE,x,y,280,168,nullptr,nullptr,instance,nullptr);
    const HWND cover=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_TOPMOST,L"QuietShareSyntheticCaptureCover",
        L"Synthetic covering window",WS_POPUP|WS_VISIBLE,x,y,280,168,nullptr,nullptr,instance,nullptr);
    UpdateWindow(selected);UpdateWindow(cover);DwmFlush();
    Capture capture;
    Renderer renderer;
    const bool started=selected&&cover&&capture.Create(monitor,false,selected)&&renderer.Create(capture,output,640,480);
    Check(started&&capture.size.Width==280&&capture.size.Height==168,
          "native window capture uses selected HWND dimensions");
    bool matched=false;
    if(started){
        const auto stopAt=GetTickCount64()+3000;
        while(!matched&&GetTickCount64()<stopAt){
            MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
            Com<CaptureFrame> frame;Com<ID3D11Texture2D> texture;
            std::vector<unsigned char> pixels;
            const auto hr=capture.Next(frame,texture);
            if(SUCCEEDED(hr)&&frame&&texture&&renderer.Present(capture,texture.get())&&ReadBack(capture,renderer,pixels))
                matched=ColorAt(pixels,640,320,240,selectedColor);
            CloseObject(frame.get());
            if(!matched)Sleep(15);
        }
    }
    Check(matched,"covering window pixels never replace selected HWND pixels");
    auto resizeAndRead=[&](int width,int height){
        SetWindowPos(selected,nullptr,x,y,width,height,SWP_NOZORDER|SWP_NOACTIVATE);UpdateWindow(selected);DwmFlush();
        const auto stopAt=GetTickCount64()+3000;
        unsigned available=0,presented=0;HRESULT last=S_OK;
        while(GetTickCount64()<stopAt){
            MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
            // Recreate needs a fresh compositor commit after a growing source.
            // Keep the synthetic source painting as a running browser/game does.
            InvalidateRect(selected,nullptr,TRUE);UpdateWindow(selected);
            Com<CaptureFrame> frame;Com<ID3D11Texture2D> texture;std::vector<unsigned char> pixels;
            const auto hr=capture.Next(frame,texture,0,true);
            last=hr;if(frame&&texture)++available;
            const bool rendered=SUCCEEDED(hr)&&frame&&texture&&renderer.Present(capture,texture.get());
            if(rendered)++presented;
            const bool ok=SUCCEEDED(hr)&&frame&&texture&&capture.size.Width==width&&capture.size.Height==height&&
                rendered&&ReadBack(capture,renderer,pixels)&&ColorAt(pixels,640,320,240,selectedColor);
            CloseObject(frame.get());if(FAILED(hr))return false;if(ok)return true;Sleep(15);
        }
        std::cerr<<"resize target="<<width<<"x"<<height<<" pool="<<capture.size.Width<<"x"<<capture.size.Height
                 <<" last="<<std::hex<<last<<std::dec<<" available="<<available<<" presented="<<presented<<'\n';
        return false;
    };
    Check(started&&resizeAndRead(monitor.bounds.right-monitor.bounds.left,monitor.bounds.bottom-monitor.bounds.top),
          "real WGC window capture survives fullscreen-sized source resize with the same HWND");
    Check(started&&resizeAndRead(280,168),"real WGC window capture returns from fullscreen size to its original size");
    renderer.Clear();capture.Clear();DestroyWindow(cover);DestroyWindow(selected);
    UnregisterClassW(L"QuietShareSyntheticCaptureCover",instance);
    UnregisterClassW(L"QuietShareSyntheticCaptureTarget",instance);
    DeleteObject(coveringBrush);DeleteObject(selectedBrush);
}
LRESULT CALLBACK TestProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_ERASEBKGND)return 1;
    if(msg==WM_PAINT){PAINTSTRUCT ps;BeginPaint(hwnd,&ps);EndPaint(hwnd,&ps);return 0;}
    return DefWindowProcW(hwnd,msg,wp,lp);
}
void CheckPrivateWindowLocation(HWND window)
{
    MonitorInfo source{};GetWindowRect(window,&source.bounds);
    Check(WithinMonitor(window,source)&&PrivateWindowLocationSafe(window,source),
          "visible private window must remain wholly inside its source bounds");
    Check(!PrivateWindowLocationSafe(nullptr,source),"invalid private window never passes location policy");
    ShowWindow(window,SW_SHOWMINNOACTIVE);
    Check(IsIconic(window)&&!WithinMonitor(window,source),
          "native minimize parks the private HWND outside its source bounds");
    Check(PrivateWindowLocationSafe(window,source),
          "minimized private window does not revoke an existing projection location");
    ShowWindow(window,SW_SHOWNOACTIVATE);
    Check(!IsIconic(window)&&PrivateWindowLocationSafe(window,source),
          "restored private window is checked against its source bounds again");
    SetWindowPos(window,nullptr,source.bounds.left+1,source.bounds.top,0,0,
                 SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
    Check(!PrivateWindowLocationSafe(window,source),
          "visible private window partly beyond the source still fails closed");
    SetWindowPos(window,nullptr,source.bounds.left,source.bounds.top,0,0,
                 SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
}
}
namespace quietshare
{
// Compile-only friendship exposes state to this harness, never to a shipped EXE.
struct MirrorRegressionAccess
{
    static void CheckGuardedSource(HWND window,HWND target,COLORREF expected,bool edge=false)
    {
        const auto monitors=EnumerateMonitors();if(monitors.empty()||!target)return;
        MirrorController controller;auto &s=*controller.impl;
        s.privateWindow=window;s.source=monitors.front();s.topology=monitors;
        s.kind=MirrorController::Source::Window;s.capturedWindow=target;
        s.capturedThread=ShareableWindowThread(target,s.capturedProcess);
        const bool created=s.capturedThread&&s.capture.Create(s.source,false,target)&&s.renderer.Create(s.capture,window,640,480);
        Check(created,"minimize guard uses the selected external HWND with live WGC and a D3D renderer");
        if(!created)return;
        s.verified=s.running=true;s.state=State::Running;s.checkTick=s.framesTick=s.Now();
        Check(s.EnableFrameWake()&&s.windowEvents.minimize&&s.windowEvents.visibility,
              "source-specific Windows event subscriptions are active alongside frame wakeups");
        if(!s.frameWake)return;
        const auto serial=s.frameWake->serial,epoch=s.epoch;
        const auto session=s.capture.session.get();
        WindowEventWake::Changed(s.windowEvents.visibility,EVENT_OBJECT_DESTROY,window,OBJID_WINDOW,CHILDID_SELF,0,0);
        WindowEventWake::Changed(s.windowEvents.visibility,EVENT_OBJECT_DESTROY,target,OBJID_CLIENT,CHILDID_SELF,0,0);
        Check(s.SameCapturedWindow(),"events for a different HWND or a child object leave the selected window intact");
        std::vector<unsigned char> pixels;
        auto rendered=[&]{
            return s.running&&!s.windowPauseAt&&!s.windowBlank&&s.testPresentedFrames&&
                ReadBack(s.capture,s.renderer,pixels)&&ColorAt(pixels,640,320,240,expected);
        };
        auto waitFor=[&](auto ready,DWORD timeout){
            const auto deadline=GetTickCount64()+timeout;
            auto watchdog=GetTickCount64()+controller.TickIntervalMs();
            do{
                MSG message{};
                while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){
                    if(message.hwnd==window&&message.message==MirrorFrameReadyMessage)
                        controller.HandleFrameReady(unsigned(message.wParam));
                    else{TranslateMessage(&message);DispatchMessageW(&message);}
                }
                if(GetTickCount64()>=watchdog){controller.Tick();watchdog=GetTickCount64()+controller.TickIntervalMs();}
                if(ready())return true;
                Sleep(5);
            }while(s.running&&GetTickCount64()<deadline);
            return false;
        };
        Check(waitFor(rendered,4000),"real initial source pixels reach the guarded renderer");
        for(int action=0;action<4;++action)
        {
            const unsigned before=s.testPresentedFrames,alerts=guardBeeps,restores=guardRestores,wakeups=guardWakeups;
            const auto begin=GetTickCount64();
            if(!edge)s.testElapsed+=2000;
            if(action==0)PostMessageW(target,WM_SYSCOMMAND,SC_MINIMIZE,0);
            else ShowWindowAsync(target,action==1?SW_SHOWMINNOACTIVE:action==2?SW_MINIMIZE:SW_HIDE);
            const bool resumed=waitFor([&]{
                return guardRestores>restores&&s.testPresentedFrames>before&&rendered();
            },5000);
            std::cout<<"GUARD action="<<action<<" elapsedMs="<<GetTickCount64()-begin
                     <<" resumed="<<resumed<<" alerts="<<guardBeeps-alerts<<" restores="<<guardRestores-restores
                     <<" frames="<<s.testPresentedFrames-before<<" size="<<s.capture.size.Width<<"x"<<s.capture.size.Height
                     <<" iconic="<<IsIconic(target)<<" visible="<<IsWindowVisible(target)<<" zoomed="<<IsZoomed(target)
                     <<" blank="<<s.windowBlank<<" paused="<<bool(s.windowPauseAt);
            if(!pixels.empty()){
                const auto *p=pixels.data()+(240*640+320)*4;
                std::cout<<" RGB="<<int(p[2])<<","<<int(p[1])<<","<<int(p[0]);
            }
            std::cout<<'\n';
            Check(resumed&&IsWindowVisible(target)&&!IsIconic(target)&&s.capture.session.get()==session&&
                  s.verified&&s.epoch==epoch&&s.capturedWindow==target&&controller.ErrorCode().empty(),
                  action==0?"native minimize command restores fresh source pixels in the original session":
                  action==1?"nonactivating minimize restores fresh source pixels in the original session":
                  action==2?"standard minimize restores fresh source pixels in the original session":
                            "persistent hide recovers fresh source pixels after the fullscreen grace interval");
            const bool wakeChromium=action==3&&edge;
            Check(guardBeeps==alerts+1&&guardSound==MB_ICONEXCLAMATION&&guardRestores==restores+1&&
                  guardWakeups==wakeups+unsigned(wakeChromium)&&guardTarget==target&&
                  guardCommand==(edge?SW_RESTORE:action==3?SW_SHOWNA:SW_SHOWNOACTIVATE),
                  "one Windows alert and one restore target only the pinned source");
            Check(controller.WindowGuardStatus(false).find(L"Đã khôi phục")!=std::wstring::npos&&
                  controller.WindowGuardStatus(true).find(L"resumed")!=std::wstring::npos,
                  "recovery feedback follows actual rendered pixels in both languages");
            if(!resumed)break;
            if(edge)
            {
                const auto recovered=GetTickCount64();
                const unsigned first=s.testPresentedFrames;
                const bool moving=waitFor([&]{
                    return GetTickCount64()-recovered>=1100&&s.testPresentedFrames>=first+5&&rendered();
                },3500);
                wchar_t title[256]{};GetWindowTextW(target,title,256);
                std::cout<<"MOTION action="<<action<<" frames="<<s.testPresentedFrames-first
                         <<" visiblePage="<<bool(std::wcsstr(title,L"visible-"))
                         <<" hiddenPage="<<bool(std::wcsstr(title,L"hidden-"))
                         <<" sourceForeground="<<(GetForegroundWindow()==target)
                         <<" alerts="<<guardBeeps-alerts<<" restores="<<guardRestores-restores<<'\n';
                Check(moving&&std::wcsstr(title,L"visible-")&&guardRestores==restores+1&&guardBeeps==alerts+1&&s.epoch==epoch,
                      "animated Edge continues sending fresh expected pixels after recovery with no extra alerts");
            }
        }
        controller.Stop();
        const auto restores=guardRestores,alerts=guardBeeps;
        ShowWindow(target,SW_SHOWMINNOACTIVE);controller.HandleFrameReady(serial);controller.Tick();
        Check(!s.windowEvents.minimize&&!s.windowEvents.visibility&&WindowEventWake::active==nullptr&&
               !s.running&&IsIconic(target)&&guardRestores==restores&&guardBeeps==alerts&&controller.WindowGuardStatus().empty(),
               "Stop unhooks the source and a late notification cannot restore or alert");
        ShowWindow(target,SW_SHOWNOACTIVATE);
    }
    static void CheckStaticWindowResume(HWND window,HWND target)
    {
        const auto monitors=EnumerateMonitors();if(monitors.empty()||!target)return;
        MirrorController controller;auto &s=*controller.impl;
        s.privateWindow=window;s.source=monitors.front();s.topology=monitors;
        s.kind=MirrorController::Source::Window;s.capturedWindow=target;
        s.capturedThread=ShareableWindowThread(target,s.capturedProcess);
        const bool created=s.capturedThread&&s.capture.Create(s.source,false,target)&&s.renderer.Create(s.capture,window,640,480);
        Check(created,"static external-window recovery fixture uses actual WGC and the production renderer");
        if(!created)return;
        s.verified=s.running=true;s.state=State::Running;s.checkTick=s.framesTick=s.Now();
        const auto firstDeadline=GetTickCount64()+2000;
        while(!s.testPresentedFrames&&GetTickCount64()<firstDeadline){controller.Tick();Sleep(15);}
        Check(s.testPresentedFrames>0,"static external source supplies an actual initial outgoing frame");
        const auto holdDeadline=GetTickCount64()+2200;
        while(GetTickCount64()<holdDeadline){controller.Tick();Sleep(20);}
        std::vector<unsigned char> pixels;
        Check(s.running&&!s.windowBlank&&ReadBack(s.capture,s.renderer,pixels)&&ColorAt(pixels,640,320,240,RGB(255,255,255)),
              "visible static source keeps its actual outgoing pixels beyond two seconds without a repaint");
        ShowWindow(target,SW_HIDE);controller.Tick();const auto barrier=s.presentAfter;
        Check(s.windowPauseAt&&s.windowBlank&&ReadBack(s.capture,s.renderer,pixels)&&ColorAt(pixels,640,320,240,0),
              "hidden static external source actually blanks the outgoing renderer");
        // Drain old buffers, show the static source once, then retain the actual
        // post-show WGC frame until a later resume-detection Tick. No animation
        // or fresh source damage can mask a wrongly advanced timestamp barrier.
        for(int i=0;i<2;++i){Com<CaptureFrame> old;s.capture.pool->TryGetNextFrame(old.put());CloseObject(old.get());}
        ShowWindow(target,SW_SHOWNOACTIVATE);UpdateWindow(target);DwmFlush();
        Com<CaptureFrame> restored;const auto frameDeadline=GetTickCount64()+2000;
        auto expectedStaticFrame=[&](CaptureFrame *frame){
            Com<IInspectable> surface;Com<DxgiAccess> access;Com<ID3D11Texture2D> texture,stage;Size32 size{};
            if(FAILED(frame->ContentSize(&size))||size.Width<=0||size.Height<=0||FAILED(frame->Surface(surface.put()))||
               FAILED(surface->QueryInterface(kAccess,reinterpret_cast<void **>(access.put())))||
               FAILED(access->GetInterface(IID_ID3D11Texture2D,reinterpret_cast<void **>(texture.put()))))return false;
            D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
            desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
            if(FAILED(s.capture.device->CreateTexture2D(&desc,nullptr,stage.put())))return false;
            const UINT x=UINT(size.Width/2),y=UINT(size.Height/2);D3D11_BOX box{x,y,0,x+1,y+1,1};
            s.capture.context->CopySubresourceRegion(stage.get(),0,0,0,0,texture.get(),0,&box);
            D3D11_MAPPED_SUBRESOURCE mapped{};if(FAILED(s.capture.context->Map(stage.get(),0,D3D11_MAP_READ,0,&mapped)))return false;
            const bool white=Near(static_cast<const unsigned char *>(mapped.pData),RGB(255,255,255));
            s.capture.context->Unmap(stage.get(),0);return white;
        };
        while(!restored&&GetTickCount64()<frameDeadline){
            s.capture.pool->TryGetNextFrame(restored.put());
            if(restored&&(FrameAfter(restored.get(),barrier)!=S_OK||!expectedStaticFrame(restored.get())))
            {CloseObject(restored.get());restored.reset();}
            if(!restored)Sleep(10);
        }
        Check(bool(restored),"static source restoration queues an actual post-show WGC frame before resume detection");
        if(!restored)return;
        Com<FramePool> nativePool;s.capture.pool->AddRef();*nativePool.put()=s.capture.pool.get();
        ResizePool queued;queued.next=restored.get();s.capture.pool.reset();*s.capture.pool.put()=&queued;
        Sleep(80);const unsigned before=s.testPresentedFrames;s.nextFrameAt=0;controller.Tick();
        const bool read=ReadBack(s.capture,s.renderer,pixels);
        const bool restoredOutput=s.running&&!s.windowPauseAt&&!s.windowBlank&&s.testPresentedFrames==before+1&&
              read&&ColorAt(pixels,640,320,240,RGB(255,255,255));
        if(!restoredOutput)std::cerr<<"static restore running="<<s.running<<" pause="<<s.windowPauseAt<<" blank="<<s.windowBlank
              <<" frames="<<before<<"->"<<s.testPresentedFrames<<" read="<<read<<" size="<<s.capture.size.Width<<"x"<<s.capture.size.Height
              <<" center="<<(pixels.empty()?-1:int(pixels[(240*640+320)*4]))<<'\n';
        Check(restoredOutput,
              "a static post-show frame queued before resume detection restores actual output without another repaint");
        s.capture.pool.reset();nativePool->AddRef();*s.capture.pool.put()=nativePool.get();
    }
    static void CheckWindowVisibilityTransitions(HWND window,ID3D11Device *device,HWND target)
    {
        const auto monitors=EnumerateMonitors();if(monitors.empty()||!target)return;
        MirrorController controller;auto &s=*controller.impl;
        auto prepare=[&]{
            controller.Stop();ShowWindow(target,SW_SHOWNOACTIVATE);
            s.privateWindow=window;s.source=monitors.front();s.topology=monitors;
            s.kind=MirrorController::Source::Window;s.capturedWindow=target;
            s.capturedThread=ShareableWindowThread(target,s.capturedProcess);
            device->AddRef();*s.capture.device.put()=device;
            s.verified=s.running=true;s.state=State::Running;s.testElapsed=0;
            s.checkTick=s.framesTick=s.Now();s.nextFrameAt=CaptureClock()+100000000;
            return s.capturedThread!=0;
        };
        Check(prepare(),"external-process target has a pinned visible window identity");
        const auto originalEpoch=s.epoch;
        const auto initialAlerts=guardBeeps,initialRestores=guardRestores;
        ShowWindow(target,SW_HIDE);controller.Tick();
        Check(s.running&&s.verified&&s.epoch==originalEpoch&&s.windowPauseAt&&s.windowBlank,
              "brief fullscreen HWND hiding blanks output and preserves the exact verified session");
        ShowWindow(target,SW_SHOWNOACTIVATE);controller.Tick();
        Check(s.running&&!s.windowPauseAt&&s.presentAfter&&s.epoch==originalEpoch&&s.capturedWindow==target,
              "fullscreen HWND restoration resumes only post-transition frames from the pinned source");
        Check(guardBeeps==initialAlerts&&guardRestores==initialRestores,
              "a brief fullscreen transition never sounds or forces a restore");
        allowRestore=false;
        prepare();ShowWindow(target,SW_HIDE);controller.Tick();s.testElapsed=1000;controller.Tick();
        Check(s.running&&s.windowPauseAt&&guardBeeps==initialAlerts&&guardRestores==initialRestores,
              "same hidden HWND remains silently paused inside the fullscreen grace period");
        s.testElapsed=1600;controller.Tick();
        const auto pausedEpoch=s.epoch;
        Check(s.running&&s.windowBlank&&s.windowPauseAt&&controller.TickIntervalMs()==250&&
              guardBeeps==initialAlerts+1&&guardRestores==initialRestores+1,
              "blocked automatic restore blanks output and keeps the original session");
        s.testElapsed=600000;controller.Tick();controller.Tick();
        Check(s.running&&s.epoch==pausedEpoch&&s.windowBlank&&guardBeeps==initialAlerts+1&&guardRestores==initialRestores+1&&
              controller.WindowGuardStatus().find(L"Mở lại")!=std::wstring::npos&&!s.stoppedNoticePending,
              "a long pause retains the source with a manual recovery hint and no repeated alarm");
        ShowWindow(target,SW_SHOWNOACTIVATE);controller.Tick();
        Check(s.running&&!s.windowPauseAt&&s.epoch==pausedEpoch&&s.capturedWindow==target&&s.windowBlank,
              "manual restore of the pinned HWND waits for fresh pixels without a new session");
        prepare();ShowWindow(target,SW_SHOWMINNOACTIVE);controller.Tick();
        Check(s.running&&s.windowPauseAt&&s.windowBlank&&guardBeeps==initialAlerts+2&&guardRestores==initialRestores+2,
              "an actual minimize gives immediate feedback even if the OS refuses restoration");
        DWORD process=0;
        Check(!ShareableWindowThread(target,process)&&s.SameCapturedWindow(),
              "a minimized source cannot be picked for a new share but retains its original identity");
        s.capturedThread++;controller.Tick();
        Check(!s.running&&controller.ErrorCode()==L"QS-P025"&&guardRestores==initialRestores+2,
              "identity mismatch while minimized ends the session without touching a replacement");
        prepare();s.windowEvents.destroyed=true;ShowWindow(target,SW_SHOWMINNOACTIVE);controller.Tick();
        Check(!s.running&&controller.ErrorCode()==L"QS-P025"&&guardRestores==initialRestores+2,
              "a destroyed selection cannot be restored even if the same GUI thread reuses its handle");
        prepare();ShowWindow(target,SW_SHOWMINNOACTIVE);controller.Tick();
        ShowWindow(target,SW_SHOWNOACTIVATE);controller.Tick();
        ShowWindow(target,SW_SHOWMINNOACTIVE);controller.Tick();
        Check(s.running&&s.windowBlank&&guardBeeps==initialAlerts+3&&guardRestores==initialRestores+4,
              "rapid repeat minimizes still get a restore without a burst of alert sounds");
        const auto beforeStop=guardRestores;
        controller.Stop();ShowWindow(target,SW_SHOWNOACTIVATE);controller.Tick();
        Check(!s.running&&!s.windowPauseAt&&!s.windowGuardAt&&!s.windowResumeAt&&!s.windowFramesToSettle&&
              !s.lastWindowAlert&&guardRestores==beforeStop,
              "manual Stop during blocked recovery discards all pending guard and timing state");
        allowRestore=true;
        prepare();ShowWindow(target,SW_SHOWMINNOACTIVE);SetWindowDisplayAffinity(window,0);controller.Tick();
        Check(!s.running&&s.state==State::Unsafe&&IsIconic(target)&&guardBeeps==initialAlerts+3&&guardRestores==beforeStop,
              "lost capture exclusion takes priority over a minimize alert or restore");
        Check(ApplyPrivacy(window).applied,"restore exclusion after minimized source safety test");
        prepare();ShowWindow(target,SW_HIDE);SetWindowDisplayAffinity(window,0);controller.Tick();
        Check(!s.running&&s.state==State::Unsafe,"fullscreen grace cannot bypass a lost private-window capture exclusion");
        Check(ApplyPrivacy(window).applied,"private-window exclusion is restored after fullscreen safety fixture");
        prepare();PostMessageW(target,WM_CLOSE,0,0);
        const auto deadline=GetTickCount64()+2000;while(IsWindow(target)&&GetTickCount64()<deadline)Sleep(10);
        controller.Tick();
        Check(!IsWindow(target)&&!s.running&&controller.ErrorCode()==L"QS-P025","closing the captured external HWND still stops immediately");
    }
    static void CheckSuppliedFrames(HWND window,Capture &shared)
    {
        const auto monitors=EnumerateMonitors();
        if(monitors.empty())return;
        MirrorController controller;
        auto &s=*controller.impl;
        s.privateWindow=window;s.source=monitors.front();s.topology=monitors;
        s.kind=MirrorController::Source::Frames;
        s.running=s.verified=true;s.checkTick=s.Now();
        shared.device->AddRef();*s.capture.device.put()=shared.device.get();
        shared.context->AddRef();*s.capture.context.put()=shared.context.get();
        if(!s.renderer.Create(s.capture,window,640,480)){
            Check(false,"supplied-frame renderer creates its software D3D output");
            return;
        }
        constexpr unsigned width=4,height=2,stride=20;
        const unsigned char bgra[stride*height]={
            54,178,31,255,54,178,31,255,54,178,31,255,54,178,31,255,0,0,0,0,
            54,178,31,255,54,178,31,255,54,178,31,255,54,178,31,255,0,0,0,0,
        };
        std::vector<unsigned char> pixels;
        Check(controller.SubmitFrame(bgra,width,height,stride)&&ReadBack(s.capture,s.renderer,pixels)&&
              ColorAt(pixels,640,320,240,RGB(31,178,54))&&ColorAt(pixels,640,320,20,0)&&!s.capture.session,
              "supplied BGRA frames render with row padding and fitting without a desktop capture session");
        Check(!controller.SubmitFrame(bgra,width,height,width*4-1)&&
              !controller.SubmitFrame(bgra,16385,1,stride)&&!controller.SubmitFrame(nullptr,width,height,stride),
              "malformed supplied frames are rejected before buffer upload");
        controller.BlankFrame();
        Check(ReadBack(s.capture,s.renderer,pixels)&&ColorAt(pixels,640,320,240,0)&&controller.Running(),
              "blanking a supplied source removes its prior frame while keeping the session running");
        controller.Stop();
        Check(!controller.SubmitFrame(bgra,width,height,stride)&&!controller.Running(),
              "stale supplied frames cannot restore output after Stop");
    }
    static void CheckPreview(HWND window,Capture& shared,ID3D11Texture2D* texture)
    {
        MirrorController controller;auto& s=*controller.impl;s.privateWindow=window;
        shared.device->AddRef();*s.capture.device.put()=shared.device.get();
        shared.context->AddRef();*s.capture.context.put()=shared.context.get();s.capture.size=shared.size;
        HWND child=CreateWindowExW(0,L"STATIC",L"Synthetic preview",WS_CHILD|WS_VISIBLE,0,0,128,96,window,nullptr,GetModuleHandleW(nullptr),nullptr);
        Check(s.renderer.Create(s.capture,window,640,480)&&s.renderer.Present(s.capture,texture),"preview fixture uses an outgoing production GPU frame");
        s.running=s.verified=true;controller.SetPreviewWindow(child);s.PresentPreview(1000);
        Check(controller.PreviewHasFrame()&&s.previewRenderer.swap&&!s.previewRenderer.copy&&!s.capture.session,
            "preview shares outgoing GPU resource without another capture, texture copy or CPU readback");
        std::vector<unsigned char> pixels;
        Check(ReadBack(s.capture,s.previewRenderer,pixels)&&ColorAt(pixels,128,64,48,RGB(31,178,54))&&ColorAt(pixels,128,64,3,0),
            "preview displays the same public frame with matching aspect and black letterbox");
        s.PresentPreview(1050);Check(s.previewAt==1000,"preview updates are capped at ten per second");
        ShowWindow(child,SW_HIDE);s.PresentPreview(1200);Check(s.previewAt==1000,"hidden preview does no rendering work");
        controller.SetPreviewWindow(nullptr);Check(!controller.PreviewHasFrame()&&!s.previewRenderer.swap,"closing preview immediately releases its GPU renderer");
        ShowWindow(child,SW_SHOW);controller.SetPreviewWindow(child);s.PresentPreview(1300);
        {MirrorController::Impl::Operation operation(s);controller.SetPreviewWindow(nullptr);
            Check(s.previewChangePending,"preview off is queued safely during an active operation");}
        Check(!s.previewRenderer.swap&&controller.PreviewSurfaceBytes()==0,"queued preview off releases resources when the operation unwinds");
        controller.SetPreviewWindow(window);Check(!s.previewWindow,"preview rejects a public top-level window");
        ShowWindow(child,SW_SHOW);controller.SetPreviewWindow(child);s.PresentPreview(1400);controller.Invalidate();
        Check(!controller.PreviewHasFrame()&&!s.previewRenderer.swap&&!controller.Running(),"safety invalidation revokes and releases preview with public output");
        Check(controller.ErrorCode()==L"QS-P015"&&!controller.Recovery(true).empty()&&!controller.Recovery(false).empty(),"projection failure exposes stable code and bilingual recovery action");
        controller.SetPreviewWindow(nullptr);DestroyWindow(child);
    }
    static void CheckDisplayNotifications(HWND window,ID3D11Device *device,const wchar_t *reportPath)
    {
        const auto monitors=EnumerateMonitors();
        Check(!monitors.empty(),"display-notification fixture has native monitor inventory");
        if(monitors.empty())return;
        const auto source=monitors.front();
        SetWindowPos(window,nullptr,source.bounds.left+16,source.bounds.top+16,0,0,
                     SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
        MirrorController controller;
        auto &s=*controller.impl;
        const std::wstring diagnostic=reportPath?std::wstring(reportPath)+L".stop.json":L"";
        controller.SetDiagnosticPath(diagnostic);
        WNDCLASSW wc{};wc.lpfnWndProc=MirrorController::Impl::ProjectorProc;wc.hInstance=GetModuleHandleW(nullptr);
        wc.lpszClassName=L"QuietShareSyntheticDisplayNotification";RegisterClassW(&wc);
        auto prepare=[&]() {
            controller.Stop();
            s.privateWindow=window;s.source=source;s.sourceId=source.stableId;s.topology=EnumerateMonitors();
            s.checkTick=s.Now();s.framesTick=s.checkTick;s.sessionStarted=s.checkTick-1234;
            s.nextFrameAt=CaptureClock()+100000000;
            device->AddRef();*s.capture.device.put()=device;
            s.projector=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,wc.lpszClassName,L"Synthetic public notification target",
                WS_POPUP,source.bounds.left+16,source.bounds.top+16,64,64,nullptr,nullptr,wc.hInstance,&s);
            Check(s.projector&&ApplyPrivacy(s.projector).applied,"native projector callback fixture is protected before display notifications");
            s.verified=true;s.running=true;s.state=State::Running;
            return s.projector!=nullptr;
        };
        if(!prepare())return;
        const auto original=s.projector;const unsigned epoch=s.epoch;
        for(int i=0;i<3;++i)SendMessageW(original,WM_DISPLAYCHANGE,32,MAKELPARAM(source.bounds.right-source.bounds.left,
                                                                               source.bounds.bottom-source.bounds.top));
        Check(s.running&&s.verified&&s.projector==original&&s.epoch==epoch,
              "unchanged WM_DISPLAYCHANGE broadcasts keep the exact native projector and verified session");
        Check(controller.HandleDisplayChange()&&s.running&&s.projector==original&&s.epoch==epoch,
              "control-window display notification validates invariants without replacing a healthy session");
        ShowWindow(window,SW_SHOWMINNOACTIVE);
        Check(controller.HandleDisplayChange()&&s.running&&s.epoch==epoch,
              "unchanged display notification does not revoke a minimized source");
        ShowWindow(window,SW_SHOWNOACTIVATE);
        s.topology.front().bounds.right+=1;
        SendMessageW(original,WM_DISPLAYCHANGE,32,0);
        Check(!s.running&&!s.verified&&!s.projector&&s.state==State::Changed,
              "actual topology mismatch still synchronously revokes output after a display notification");
        Check(!controller.HandleDisplayChange()&&!s.running&&!s.projector,
              "later display notifications never automatically restart a failed session");
        auto readDiagnostic=[&]() {
            std::ifstream file(diagnostic.c_str(),std::ios::binary);
            return std::string(std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>());
        };
        if(reportPath) {
            const auto record=readDiagnostic();
            Check(!record.empty()&&record.size()<512&&record.find("\"reason\":\"display-topology\"")!=std::string::npos&&
                  record.find("\"sessionMs\":")!=std::string::npos&&record.find("\"utc\":")!=std::string::npos,
                  "unexpected stop persists one bounded record with fixed reason, UTC and session duration");
            Check(record.find("\"path\"")==std::string::npos&&record.find("\"source\"")==std::string::npos&&
                  record.find("\"destination\"")==std::string::npos&&record.find("\"url\"")==std::string::npos,
                  "projection diagnostic excludes private paths, URLs and display identifiers");
            const auto readable=controller.LastFailureDiagnostic();
            Check(readable.find(L"QS-P015")!=std::wstring::npos&&readable.find(L"Reason: display-topology")!=std::wstring::npos&&readable.find(L"UTC:")!=std::wstring::npos,
                  "last stop is readable through the bounded production diagnostic parser");
            MirrorController afterRestart;afterRestart.SetDiagnosticPath(diagnostic);
            Check(afterRestart.LastFailureDiagnostic()==readable,"last stop remains available after a new controller without starting capture");
            {std::ofstream corrupted(diagnostic.c_str(),std::ios::binary|std::ios::trunc);corrupted<<record<<"private-injected-content";}
            Check(controller.LastFailureDiagnostic().empty(),"diagnostic parser rejects appended arbitrary content instead of displaying or copying it");
            {std::ofstream restored(diagnostic.c_str(),std::ios::binary|std::ios::trunc);restored<<record;}
            Check(controller.Status(true).find(L"[display-topology]")!=std::wstring::npos,
                  "presenter status identifies the exact unexpected-stop reason code");
        }
        if(!prepare())return;
        SetWindowDisplayAffinity(window,0);
        Check(!controller.HandleDisplayChange()&&!s.running&&!s.projector&&s.state==State::Unsafe&&
              controller.Status(true).find(L"[control-affinity]")!=std::wstring::npos,
              "unchanged topology cannot bypass a lost private-window capture exclusion");
        Check(ApplyPrivacy(window).applied,"private-window exclusion is restored for independent native fixtures");
        if(!prepare())return;
        HWND popup=CreateWindowExW(WS_EX_TOOLWINDOW,L"STATIC",L"Synthetic unprotected popup",WS_POPUP,
            source.bounds.left+16,source.bounds.top+16,64,64,nullptr,nullptr,wc.hInstance,nullptr);
        ShowWindow(popup,SW_SHOWNOACTIVATE);
        Check(!controller.HandleDisplayChange()&&!s.running&&s.state==State::Unsafe&&
              controller.Status(true).find(L"[private-popup-affinity]")!=std::wstring::npos,
              "unchanged notification still revokes on an unprotected private popup");
        DestroyWindow(popup);
        if(!prepare())return;
        s.capture.device.reset();
        Check(!controller.HandleDisplayChange()&&!s.running&&!s.projector&&
              controller.Status(true).find(L"[device-removed]")!=std::wstring::npos,
              "unavailable capture device fails closed with a distinct device diagnostic");
        if(reportPath) {
            const auto record=readDiagnostic();
            Check(record.find("\"reason\":\"device-removed\"")!=std::string::npos&&
                  record.find("\"hresult\":\"0x80004003\"")!=std::string::npos&&
                  record.find("display-topology")==std::string::npos,
                  "latest stop replaces the earlier bounded record and retains the numeric HRESULT");
            if(!prepare())return;
            controller.Stop();
            Check(readDiagnostic()==record,"explicit Stop preserves the most recent unexpected-stop evidence");
            Check(!controller.Start(source.stableId,source.stableId)&&!controller.IsVerified()&&!controller.Running(),
                  "failed projection start remains locked without requiring a running session");
            const auto startRecord=readDiagnostic();
            Check(startRecord.find("\"phase\":\"start\"")!=std::string::npos&&
                  startRecord.find("\"code\":\"QS-P00")!=std::string::npos&&
                  startRecord.find("\"sessionMs\":0")!=std::string::npos,
                  "failed start writes its handbook code and start phase before any projection runs");
            s.busy=true;s.Fail(State::CanaryFailed);s.busy=false;
            const auto verifyRecord=readDiagnostic();
            Check(verifyRecord.find("\"phase\":\"verification\"")!=std::string::npos&&
                  verifyRecord.find("\"code\":\"QS-P013\"")!=std::string::npos&&
                  controller.Status(true).find(L"[QS-P013] [canary-failed]")!=std::wstring::npos,
                  "verification failure persists a stable public code and retains the internal reason");
            Check(!s.stoppedNoticePending,"preflight failures never raise a running-session stop alarm");

        }
        controller.Stop();
    }
    static void CheckMinimizedTick(HWND window,ID3D11Device *device)
    {
        MirrorController controller;
        auto &s=*controller.impl;
        MonitorInfo source{};GetWindowRect(window,&source.bounds);
        Check(ApplyPrivacy(window).applied,"native minimize fixture keeps capture exclusion applied");
        auto prepare=[&]() {
            s.CancelStoppedNotice();s.testElapsed=0;
            s.privateWindow=window;s.source=source;s.verified=true;s.running=true;s.state=State::Running;
            s.checkTick=s.Now();s.framesTick=s.checkTick;s.topology=EnumerateMonitors();
            // Exercise the production safety branch without fabricating a WGC
            // frame or needing a second physical destination.
            s.nextFrameAt=CaptureClock()+100000000;
            device->AddRef();*s.capture.device.put()=device;
            Check(s.execution.Acquire(),"running fixture acquires a scoped execution request");
        };
        prepare();const unsigned epoch=s.epoch;
        ShowWindow(window,SW_SHOWMINNOACTIVE);controller.Tick();
        Check(IsIconic(window)&&s.running&&controller.IsVerified()&&s.epoch==epoch,
              "production Tick preserves a minimized projection after every other safety guard");
        ShowWindow(window,SW_SHOWNOACTIVATE);
        SetWindowPos(window,nullptr,source.bounds.left+1,source.bounds.top,0,0,
                     SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
        Check(s.running&&!controller.IsVerified(),
              "restored wrong-source window cannot reveal private content before the next Tick");
        controller.Tick();
        Check(!s.running&&!s.verified&&s.state==State::WrongLocation,
              "production Tick revokes projection restored partly outside its source");
        Check(!s.execution.previous,"unsafe location releases the projection execution request");
        const unsigned wrongLocationSerial=s.stoppedSerial;
        Check(controller.ConsumeStoppedNotice(wrongLocationSerial)&&!controller.ConsumeStoppedNotice(wrongLocationSerial),
              "unexpected failure notice is serial guarded and consumed only once");
        SetWindowPos(window,nullptr,source.bounds.left,source.bounds.top,0,0,
                     SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
        for(bool minimized:{false,true})
        {
            prepare();ShowWindow(window,minimized?SW_SHOWMINNOACTIVE:SW_SHOWNOACTIVATE);
            const unsigned stableEpoch=s.epoch;
            for(ULONGLONG elapsed:{299999ull,300000ull,600000ull,3600000ull,86400000ull})
            {
                s.testElapsed=elapsed;s.nextFrameAt=CaptureClock()+100000000;controller.Tick();
                Check(s.running&&controller.IsVerified()&&s.epoch==stableEpoch&&s.execution.previous,
                      minimized?"healthy minimized capture survives former five/ten-minute and long-session boundaries":
                                "healthy visible capture survives former five/ten-minute and long-session boundaries");
            }
            ShowWindow(window,SW_SHOWNOACTIVATE);controller.Tick();
            Check(s.running&&controller.IsVerified(),"restoring a healthy long-running session does not restart or revoke it");
        }
        prepare();ShowWindow(window,SW_SHOWMINNOACTIVE);controller.Invalidate();
        Check(!s.running&&!s.verified,"F8/topology invalidation still revokes while minimized");
        Check(!s.execution.previous,"invalidation releases the execution request immediately");
        const unsigned staleSerial=s.stoppedSerial;controller.Stop();
        Check(!controller.ConsumeStoppedNotice(staleSerial),"explicit Stop cancels an older queued failure notice");
        prepare();controller.Stop();
        Check(!s.running&&!s.verified&&!s.execution.previous,"explicit Stop still revokes while minimized and releases awake state");
        prepare();unsigned deferredSerial=0;
        {
            MirrorController::Impl::Operation operation(s);
            controller.Invalidate();deferredSerial=s.stoppedSerial;
            Check(s.clearPending&&!s.execution.previous,"deferred native teardown still releases the execution request at revocation");
        }
        Check(controller.ConsumeStoppedNotice(deferredSerial),"deferred COM teardown retains the matching unexpected-stop notice");
        prepare();controller.Invalidate();const unsigned oldSerial=s.stoppedSerial;
        s.BeginVerification(window,L"synthetic source",false);s.busy=false;
        Check(!controller.ConsumeStoppedNotice(oldSerial),"fresh verification cancels an older queued failure notice");
        ShowWindow(window,SW_SHOWNOACTIVATE);
    }
    static void RunSoak(HWND window,unsigned seconds)
    {
        const auto monitors=EnumerateMonitors();
        soak.monitorCount=monitors.size();
        Check(!monitors.empty(),"soak has a real WGC source display");
        if(monitors.empty())return;
        const auto source=monitors.front();
        SetWindowPos(window,nullptr,source.bounds.left+16,source.bounds.top+16,350,260,
                     SWP_NOZORDER|SWP_NOACTIVATE);
        MirrorController controller;
        soak.actualWgcCanary=controller.Verify(window,source.stableId);
        Check(soak.actualWgcCanary,"soak performs a fresh real WGC positive/exclusion proof");
        if(!controller.IsVerified())return;
        auto &s=*controller.impl;
        // This harness alone mounts a small protected synthetic destination on
        // the available source monitor. Production Start still requires two
        // distinct same-GPU Extend displays and exposes no bypass.
        s.destination=source;s.destinationId=source.stableId;
        s.destination.bounds={source.bounds.right-336,source.bounds.top+16,source.bounds.right-16,source.bounds.top+196};
        const bool created=s.CreateProjector();
        Check(created,"soak creates the production renderer on an explicitly synthetic destination");
        if(!created)return;
        Check(s.execution.Acquire(),"soak acquires the real scoped awake request");
        if(!s.execution.previous)return;
        s.running=true;s.state=State::Running;s.framesTick=s.Now();
        CanaryWindows scene;
        const bool sceneReady=scene.Create(source)&&ApplyPrivacy(scene.overlay).applied;
        Check(sceneReady,"synthetic public animation keeps the real source capture active");
        if(!sceneReady)return;
        const auto started=GetTickCount64();
        auto lastReport=started,lastPaint=started;
        soak.workingSetStart=WorkingSetBytes();soak.workingSetMin=soak.workingSetMax=soak.workingSetStart;
        bool minimized=false,restored=false,healthy=true;
        soak.gdiStart=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
        while(GetTickCount64()-started<ULONGLONG(seconds)*1000)
        {
            const auto now=GetTickCount64(),elapsed=now-started;
            MSG message{};
            while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))
            {
                if(message.message==WM_QUIT){controller.Stop();healthy=false;break;}
                TranslateMessage(&message);DispatchMessageW(&message);
            }
            if(!healthy)break;
            if(!minimized&&elapsed>=ULONGLONG(seconds)*250)
            {ShowWindow(window,SW_SHOWMINNOACTIVE);minimized=true;}
            if(!restored&&elapsed>=ULONGLONG(seconds)*750)
            {ShowWindow(window,SW_SHOWNOACTIVATE);restored=true;}
            if(now-lastPaint>=100)
            {
                lastPaint=now;std::swap(scene.publicPaint.a,scene.publicPaint.b);
                InvalidateRect(scene.underlay,nullptr,FALSE);UpdateWindow(scene.underlay);
            }
            controller.Tick();
            if(!controller.Running()||!controller.IsVerified()||!s.projector)
            {healthy=false;break;}
            if(now-lastReport>=30000)
            {
                lastReport=now;++soak.samples;
                const auto memory=WorkingSetBytes();
                soak.workingSetMin=std::min(soak.workingSetMin,memory);soak.workingSetMax=std::max(soak.workingSetMax,memory);
                std::cout<<"SOAK elapsedSeconds="<<elapsed/1000<<" frames="<<s.testPresentedFrames
                         <<" minimized="<<(IsIconic(window)?1:0)<<'\n';
            }
            Sleep(8);
        }
        soak.elapsedMs=GetTickCount64()-started;soak.framesPresented=s.testPresentedFrames;
        soak.minimized=minimized;soak.restored=restored;
        soak.gdiEnd=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
        soak.workingSetEnd=WorkingSetBytes();
        soak.workingSetMin=std::min(soak.workingSetMin,soak.workingSetEnd);
        soak.workingSetMax=std::max(soak.workingSetMax,soak.workingSetEnd);
        Check(healthy&&soak.elapsedMs>=ULONGLONG(seconds)*1000,
              "real WGC and production Tick remain running for the complete requested soak duration");
        Check(minimized&&restored,"real soak includes minimize and restore without restarting capture");
        Check(soak.framesPresented>=seconds,"real source continues delivering rendered frames throughout the soak");
        Check(soak.gdiEnd<=soak.gdiStart+2,
              "long-running production capture does not accumulate GDI objects");
        std::cout<<"SOAK durationSeconds="<<seconds<<" frames="<<soak.framesPresented<<" samples="<<soak.samples
                 <<" syntheticDestination=1 physicalExtend=NOT_TESTED\n";
        // A failure still revokes promptly after a long healthy session. No
        // automatic retry or projection resume is involved.
        SetWindowDisplayAffinity(window,0);controller.Tick();
        Check(!controller.Running()&&!controller.IsVerified()&&!controller.Projector()&&!s.execution.previous,
              "post-soak affinity loss immediately removes output and releases the awake request");
        const unsigned serial=s.stoppedSerial;
        Check(controller.ConsumeStoppedNotice(serial),"post-soak unexpected stop emits a consumable notice");
        controller.Stop();
        Check(!controller.ConsumeStoppedNotice(serial),"intentional Stop cannot replay the soak failure notice");
    }
    static void CheckProbePreparation()
    {
        TestSession session;
        MirrorController controller;
        auto &s=*controller.impl;
        const HWND synthetic=reinterpret_cast<HWND>(static_cast<INT_PTR>(-1));
        s.privateWindow=synthetic;s.projector=synthetic;s.sourceId=L"synthetic source";
        s.destinationId=L"synthetic destination";s.verified=true;s.running=true;
        *s.capture.session.put()=&session;
        const unsigned epoch=s.epoch;
        Check(s.BeginVerification(synthetic,s.sourceId,true),"running same-source mounted probe chooses preservation");
        Check(s.running&&s.busy&&s.projector==synthetic&&s.destinationId==L"synthetic destination"&&
              s.capture.session.get()==&session&&session.releases==0&&s.epoch==epoch,
              "browser probe entry preserves projector, destination and exact capture without Clear");
        {
            MirrorController::Impl::Operation operation(s,true);
            controller.Invalidate();
            Check(!s.running&&!s.verified&&s.epoch!=epoch&&s.clearPending&&session.releases==0,
                  "F8/invalidation revokes during a probe and defers active capture release");
        }
        Check(!s.busy&&!s.projector&&!s.capture.session&&session.releases==1,
              "probe cancellation releases deferred output and never auto-resumes");
        s.privateWindow=synthetic;s.projector=synthetic;s.sourceId=L"synthetic source";
        s.destinationId=L"synthetic destination";s.verified=true;s.running=true;
        Check(!s.BeginVerification(synthetic,s.sourceId,false)&&!s.running&&!s.projector&&s.destinationId.empty(),
              "native verification and Start still clear previous projection");
        s.busy=false;
        Check(!s.BeginVerification(synthetic,L"different source",true)&&!s.running,
              "a source change never preserves or auto-resumes output");
        s.busy=false;
    }
};
}
int wmain(int argc,wchar_t**argv)
{
    if(argc>3&&std::wcscmp(argv[1],L"--observe-window")==0){
        MirrorController apartment;const auto monitors=EnumerateMonitors();if(monitors.empty())return 2;
        const HWND target=reinterpret_cast<HWND>(std::wcstoull(argv[2],nullptr,10));
        DWORD process=0;const DWORD thread=ShareableWindowThread(target,process);
        Capture capture;if(!thread||!capture.Create(monitors.front(),false,target))return 3;
        D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
        desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
        Com<ID3D11Texture2D> pixel;if(FAILED(capture.device->CreateTexture2D(&desc,nullptr,pixel.put())))return 4;
        std::ofstream report(argv[3],std::ios::binary);report<<"{\"method\":\"actual external Edge HWND, production WGC Capture, synthetic local page\",\"frames\":[";
        const auto begin=GetTickCount64();unsigned frames=0,errors=0,transitionFrames=0;int previousWidth=0,previousHeight=0;
        bool previousValid=false;
        while(GetTickCount64()-begin<24000){
            MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){TranslateMessage(&message);DispatchMessageW(&message);}
            DWORD currentProcess=0;if(ShareableWindowThread(target,currentProcess,false)!=thread||currentProcess!=process){++errors;break;}
            Com<CaptureFrame> frame;Com<ID3D11Texture2D> texture;
            const HRESULT hr=capture.Next(frame,texture,0,true);
            if(FAILED(hr)){++errors;CloseObject(frame.get());break;}
            if(frame&&texture){
                const UINT x=UINT(capture.size.Width/2),y=UINT(capture.size.Height/2);D3D11_BOX box{x,y,0,x+1,y+1,1};
                capture.context->CopySubresourceRegion(pixel.get(),0,0,0,0,texture.get(),0,&box);
                D3D11_MAPPED_SUBRESOURCE mapped{};
                if(FAILED(capture.context->Map(pixel.get(),0,D3D11_MAP_READ,0,&mapped))){++errors;CloseObject(frame.get());break;}
                const auto *color=static_cast<const unsigned char *>(mapped.pData);
                const bool valid=Near(color,RGB(190,24,30));
                const unsigned red=color[2],green=color[1],blue=color[0];
                capture.context->Unmap(pixel.get(),0);if(!valid)++transitionFrames;
                if(capture.size.Width!=previousWidth||capture.size.Height!=previousHeight||valid!=previousValid){
                    report<<(frames?",":"")<<"{\"ms\":"<<GetTickCount64()-begin<<",\"width\":"<<capture.size.Width
                          <<",\"height\":"<<capture.size.Height<<",\"centerRGB\":["<<red<<","<<green<<","<<blue
                          <<"],\"expectedCenterPixel\":"<<(valid?"true":"false")<<"}";
                    report.flush();previousWidth=capture.size.Width;previousHeight=capture.size.Height;previousValid=valid;
                }
                ++frames;
            }
            CloseObject(frame.get());Sleep(8);
        }
        report<<"],\"capturedFrames\":"<<frames<<",\"errors\":"<<errors<<",\"transitionPixelFrames\":"<<transitionFrames
              <<",\"recoveredExpectedPixel\":"<<(previousValid?"true":"false")<<",\"sameWindow\":"<<(IsWindow(target)?"true":"false")<<"}\n";
        return frames&& !errors&&previousValid?0:1;
    }
    if(argc>1&&std::wcscmp(argv[1],L"--window-target")==0){
        WNDCLASSW targetClass{};targetClass.lpfnWndProc=DefWindowProcW;targetClass.hInstance=GetModuleHandleW(nullptr);
        targetClass.lpszClassName=L"QuietShareExternalCaptureTarget";targetClass.hbrBackground=static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));
        RegisterClassW(&targetClass);
        const HWND target=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,targetClass.lpszClassName,L"External capture regression target",
            WS_OVERLAPPEDWINDOW|WS_VISIBLE,80,80,320,240,nullptr,nullptr,targetClass.hInstance,nullptr);
        MSG message{};while(IsWindow(target)&&GetMessageW(&message,nullptr,0,0)>0){TranslateMessage(&message);DispatchMessageW(&message);}
        return 0;
    }
    std::cout.setf(std::ios::unitbuf);
    unsigned soakSeconds=0;
    const wchar_t *reportPath=argc>1?argv[1]:nullptr;
    if(argc>1&&std::wcscmp(argv[1],L"--soak-seconds")==0)
    {
        wchar_t *end=nullptr;
        const unsigned long requested=argc>2?std::wcstoul(argv[2],&end,10):0;
        Check(requested>0&&requested<=3600&&end&&!*end,"soak duration is explicitly bounded to 1-3600 seconds");
        if(failed)return 1;
        soakSeconds=static_cast<unsigned>(requested);reportPath=argc>3?argv[3]:nullptr;
    }
    const bool edge=argc>1&&std::wcscmp(argv[1],L"--guard-edge")==0;
    if(edge&&argc!=5)return 2;
    if(!edge){
        CheckFrameTiming();
        CheckResizeFrames();
        CheckExecutionRequest();
        Check(PinCaptureRuntime(),"system WGC module is pinned before asynchronous capture workers can start");
        MirrorRegressionAccess::CheckProbePreparation();
    }
    if(argc>1&&std::wcscmp(argv[1],L"--timing-only")==0)return failed?1:0;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{};wc.lpfnWndProc=TestProc;wc.hInstance=GetModuleHandleW(nullptr);
    wc.lpszClassName=L"QuietShareSyntheticRendererTest";RegisterClassW(&wc);
    HWND window=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"Synthetic D3D test",WS_POPUP,
        16,16,640,480,nullptr,nullptr,wc.hInstance,nullptr);
    ShowWindow(window,SW_SHOWNOACTIVATE);UpdateWindow(window);
    if(edge){
        const HWND target=reinterpret_cast<HWND>(std::wcstoull(argv[2],nullptr,10));
        wchar_t title[512]{};DWORD process=0;
        if(!GetWindowTextW(target,title,512)||!ShareableWindowThread(target,process)||
           process!=std::wcstoul(argv[3],nullptr,10)||std::wcslen(argv[4])!=32||
           !std::wcsstr(title,(std::wstring(L"QuietShareGuard-")+argv[4]).c_str()))return 3;
        Check(ApplyPrivacy(window).applied,"isolated Edge guard output is excluded from capture");
        MirrorRegressionAccess::CheckGuardedSource(window,target,RGB(190,24,30),true);
        DestroyWindow(window);
        std::cout<<"RESULT "<<passed<<" passed, "<<failed<<" failed\n";
        return failed?1:0;
    }
    CheckPrivateWindowLocation(window);
    Capture capture;D3D_FEATURE_LEVEL level{};
    Check(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,
        nullptr,0,D3D11_SDK_VERSION,capture.device.put(),&level,capture.context.put())),"software D3D11 device");
    if(!capture.device){DestroyWindow(window);return 1;}
    MirrorRegressionAccess::CheckMinimizedTick(window,capture.device.get());
    MirrorRegressionAccess::CheckDisplayNotifications(window,capture.device.get(),reportPath);
    wchar_t executable[32768]{};GetModuleFileNameW(nullptr,executable,32768);
    std::wstring targetCommand=L"\""+std::wstring(executable)+L"\" --window-target";
    STARTUPINFOW startup{};startup.cb=sizeof(startup);PROCESS_INFORMATION targetProcess{};
    const bool launched=CreateProcessW(executable,targetCommand.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&targetProcess)!=FALSE;
    Check(launched,"external window fixture launches in a separate process");
    HWND externalTarget=nullptr;
    if(launched){
        const auto deadline=GetTickCount64()+3000;
        struct FindTarget{DWORD process;HWND window=nullptr;} search{targetProcess.dwProcessId};
        do{
            EnumWindows([](HWND hwnd,LPARAM context)->BOOL{auto &find=*reinterpret_cast<FindTarget *>(context);DWORD process=0;
                GetWindowThreadProcessId(hwnd,&process);if(process==find.process&&IsWindowVisible(hwnd)){find.window=hwnd;return FALSE;}return TRUE;
            },reinterpret_cast<LPARAM>(&search));
            if(search.window)break;
            Sleep(10);
        }while(GetTickCount64()<deadline);
        externalTarget=search.window;
        Check(externalTarget!=nullptr,"separate-process capture target has a native visible HWND");
        MirrorRegressionAccess::CheckStaticWindowResume(window,externalTarget);
        MirrorRegressionAccess::CheckGuardedSource(window,externalTarget,RGB(255,255,255));
        MirrorRegressionAccess::CheckWindowVisibilityTransitions(window,capture.device.get(),externalTarget);
        if(IsWindow(externalTarget))PostMessageW(externalTarget,WM_CLOSE,0,0);
        if(WaitForSingleObject(targetProcess.hProcess,2000)==WAIT_TIMEOUT)TerminateProcess(targetProcess.hProcess,1);
        CloseHandle(targetProcess.hThread);CloseHandle(targetProcess.hProcess);
    }
    capture.size={400,200};
    std::vector<unsigned char> source(400*200*4);
    for(size_t i=0;i<source.size();i+=4){source[i]=54;source[i+1]=178;source[i+2]=31;source[i+3]=255;}
    D3D11_TEXTURE2D_DESC desc{};desc.Width=400;desc.Height=200;desc.MipLevels=1;desc.ArraySize=1;
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.SampleDesc.Count=1;desc.Usage=D3D11_USAGE_IMMUTABLE;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem=source.data();data.SysMemPitch=400*4;Com<ID3D11Texture2D> texture;
    Check(SUCCEEDED(capture.device->CreateTexture2D(&desc,&data,texture.put())),"public synthetic frame texture");
    Renderer renderer;
    Check(renderer.Create(capture,window,640,480),"production native shader and swapchain creation");
    if(!renderer.swap||!texture){DestroyWindow(window);return 1;}
    Check(renderer.Present(capture,texture.get()),"production D3D11 frame present");
    std::vector<unsigned char> pixels;
    Check(ReadBack(capture,renderer,pixels),"native swapchain readback");
    const COLORREF publicColor=RGB(31,178,54);
    Check(ColorAt(pixels,640,320,240,publicColor),"public frame appears in destination center");
    Check(ColorAt(pixels,640,320,20,0),"letterbox top is black");
    Check(ColorAt(pixels,640,320,460,0),"letterbox bottom is black");
    Check(ColorAt(pixels,640,20,240,publicColor),"aspect-preserving frame fills fitted width");
    renderer.Blank(capture);Check(ReadBack(capture,renderer,pixels)&&ColorAt(pixels,640,320,240,0),
        "stop/lock blanks old public output");
    capture.size={200,200};
    Check(renderer.Present(capture,texture.get())&&renderer.sourceWidth==200&&renderer.sourceHeight==200&&
          ReadBack(capture,renderer,pixels)&&ColorAt(pixels,640,320,240,publicColor)&&ColorAt(pixels,640,20,240,0),
          "shrinking content crops the valid region from a larger WGC texture without exposing padding");
    capture.size={401,200};
    Check(!renderer.Present(capture,texture.get()),"unexpected frame size cannot project");
    capture.size={400,200};capture.context->ClearState();renderer.Clear();
    MirrorRegressionAccess::CheckPreview(window,capture,texture.get());
    MirrorRegressionAccess::CheckSuppliedFrames(window,capture);
    CheckWindowCapture(window);
    SetWindowPos(window,nullptr,0,0,800,200,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
    Check(renderer.Create(capture,window,800,200),"wide target shader and swapchain recreation");
    Check(renderer.Present(capture,texture.get())&&ReadBack(capture,renderer,pixels),"wide target frame rendered");
    Check(ColorAt(pixels,800,400,100,publicColor),"wide target preserves public center");
    Check(ColorAt(pixels,800,50,100,0)&&ColorAt(pixels,800,750,100,0),"pillarbox left and right are black");
    capture.context->ClearState();renderer.Clear();
    Check(!renderer.swap&&!renderer.target&&!renderer.copy&&!renderer.resource,"renderer releases all owned GPU resources");
    if(soakSeconds)MirrorRegressionAccess::RunSoak(window,soakSeconds);
    DestroyWindow(window);
    if(reportPath)
    {
        std::ofstream report(reportPath,std::ios::binary);
        report<<"{\"passed\":"<<passed<<",\"failed\":"<<failed
              <<",\"adapter\":\"WARP software renderer checks; real source GPU for optional soak\",\"soakSeconds\":"<<soakSeconds
              <<",\"elapsedSeconds\":"<<soak.elapsedMs/1000.0<<",\"actualWgcCanary\":"<<(soak.actualWgcCanary?"true":"false")
              <<",\"framesPresented\":"<<soak.framesPresented<<",\"monitorCount\":"<<soak.monitorCount
              <<",\"workingSetStartBytes\":"<<soak.workingSetStart<<",\"workingSetEndBytes\":"<<soak.workingSetEnd
              <<",\"workingSetMinBytes\":"<<soak.workingSetMin<<",\"workingSetMaxBytes\":"<<soak.workingSetMax
              <<",\"samples\":"<<soak.samples<<",\"minimized\":"<<(soak.minimized?"true":"false")
              <<",\"restored\":"<<(soak.restored?"true":"false")<<",\"gdiStart\":"<<soak.gdiStart<<",\"gdiEnd\":"<<soak.gdiEnd
              <<",\"physicalDestination\":\"NOT TESTED\",\"fixtureSingleMonitor\":true}\n";
    }
    return failed?1:0;
}
