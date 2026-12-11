// Standalone synthetic/explicit-HWND benchmark. No production bypass is shipped.
#define QUIETSHARE_MIRROR_REGRESSION
#ifdef QUIETSHARE_BENCH_BASELINE
#include "../artifacts/qa-edge-capture-baseline/source/Mirror.cpp"
#else
#include "../src/Mirror.cpp"
#endif
#include <psapi.h>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>

using namespace quietshare;
namespace {
constexpr UINT AnimateMessage=WM_APP+201,StaticMessage=WM_APP+202;
bool sourceAnimated=true;
unsigned sourceFrame=0;
LRESULT CALLBACK SourceProc(HWND window,UINT message,WPARAM wp,LPARAM lp){
    if(message==AnimateMessage||message==StaticMessage){sourceAnimated=message==AnimateMessage;
        if(sourceAnimated)SetTimer(window,1,10,nullptr);else KillTimer(window,1);
        InvalidateRect(window,nullptr,TRUE);return 0;}
    if(message==WM_TIMER){if(sourceAnimated){++sourceFrame;InvalidateRect(window,nullptr,FALSE);}return 0;}
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(window,&ps);RECT r{};GetClientRect(window,&r);
        HBRUSH red=CreateSolidBrush(RGB(190,24,30));FillRect(dc,&r,red);DeleteObject(red);
        RECT bar{int(sourceFrame%unsigned(std::max(1L,r.right-80))),8,0,48};bar.right=bar.left+64;
        HBRUSH green=CreateSolidBrush(RGB(20,210,60));FillRect(dc,&bar,green);DeleteObject(green);EndPaint(window,&ps);return 0;}
    if(message==WM_CLOSE){DestroyWindow(window);return 0;}
    if(message==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProcW(window,message,wp,lp);
}
int SourceMain(int width,int height){
    WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.lpfnWndProc=SourceProc;wc.lpszClassName=L"QuietShareEdgeBenchmarkSource";RegisterClassW(&wc);
    HWND source=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,wc.lpszClassName,L"QuietShare synthetic external source",WS_POPUP|WS_VISIBLE,0,0,width,height,nullptr,nullptr,wc.hInstance,nullptr);
    if(!source)return 2;
    SetTimer(source,1,10,nullptr);UpdateWindow(source);
    MSG message{};while(GetMessageW(&message,nullptr,0,0)>0){TranslateMessage(&message);DispatchMessageW(&message);}return 0;
}
double Cpu(HANDLE process,bool thread=false){
    FILETIME start{},end{},kernel{},user{};
    if(!(thread?GetThreadTimes(process,&start,&end,&kernel,&user):GetProcessTimes(process,&start,&end,&kernel,&user)))return 0;
    const auto ticks=[](FILETIME f){return (UINT64(f.dwHighDateTime)<<32)|f.dwLowDateTime;};
    return double(ticks(kernel)+ticks(user))/10000000.0;
}
size_t PrivateBytes(){PROCESS_MEMORY_COUNTERS_EX value{};value.cb=sizeof(value);return GetProcessMemoryInfo(GetCurrentProcess(),reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&value),sizeof(value))?value.PrivateUsage:0;}
double Percentile(std::vector<double> values,double fraction){if(values.empty())return 0;std::sort(values.begin(),values.end());return values[std::min(values.size()-1,size_t(std::ceil(fraction*values.size())-1))];}
struct PoolObserver final:FramePool {
    FramePool* native=nullptr;
    unsigned polls=0,frames=0;
    INT64 latest=0;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** result)override{return native->QueryInterface(id,result);}
    ULONG STDMETHODCALLTYPE AddRef()override{return 1;}
    ULONG STDMETHODCALLTYPE Release()override{return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG* n,IID** p)override{return native->GetIids(n,p);}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* p)override{return native->GetRuntimeClassName(p);}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* p)override{return native->GetTrustLevel(p);}
    HRESULT STDMETHODCALLTYPE Recreate(IInspectable* d,INT32 f,INT32 n,Size32 s)override{return native->Recreate(d,f,n,s);}
    HRESULT STDMETHODCALLTYPE TryGetNextFrame(CaptureFrame** frame)override{++polls;HRESULT hr=native->TryGetNextFrame(frame);if(SUCCEEDED(hr)&&*frame){++frames;(*frame)->SystemRelativeTime(&latest);}return hr;}
    HRESULT STDMETHODCALLTYPE FrameArrived(IUnknown* h,INT64* token)override{return native->FrameArrived(h,token);}
    HRESULT STDMETHODCALLTYPE RemoveFrameArrived(INT64 token)override{return native->RemoveFrameArrived(token);}
    HRESULT STDMETHODCALLTYPE CreateCaptureSession(CaptureItem* item,CaptureSession** session)override{return native->CreateCaptureSession(item,session);}
    HRESULT STDMETHODCALLTYPE DispatcherQueue(IInspectable** p)override{return native->DispatcherQueue(p);}
};
struct Stage {
    const char* name="";double seconds=0,cpu=0,threadCpu=0,sourceCpu=0;
    unsigned timers=0,events=0,deadlines=0,presented=0,poolPolls=0,poolFrames=0,errors=0,skipped=0,futureTimestamps=0;
    std::vector<double> intervals,ages,tickTimes;
};
struct Benchmark;
Benchmark* active=nullptr;
LRESULT CALLBACK OutputProc(HWND,UINT,WPARAM,LPARAM);
}
namespace quietshare {
struct MirrorRegressionAccess {
    static bool Prime(MirrorController& controller,HWND owner,HWND source,unsigned fps,int width,int height){
        auto monitors=EnumerateMonitors();if(monitors.empty())return false;
        auto &s=*controller.impl;s.privateWindow=owner;s.source=monitors.front();s.topology=monitors;
        s.kind=MirrorController::Source::Window;s.capturedWindow=source;
        s.capturedThread=ShareableWindowThread(source,s.capturedProcess);
        controller.SetResourceMode(fps==15?0:fps==30?1:2);
        if(!s.capturedThread||!s.capture.Create(s.source,false,source)||!s.renderer.Create(s.capture,owner,width,height))return false;
        s.verified=s.running=true;s.state=State::Running;s.checkTick=s.framesTick=s.Now();return true;
    }
    static FramePool* Attach(MirrorController& controller,PoolObserver& observer){auto& pool=controller.impl->capture.pool;
        FramePool* original=pool.get();original->AddRef();observer.native=original;pool.reset();*pool.put()=&observer;return original;}
    static void Restore(MirrorController& controller,FramePool* original){auto& pool=controller.impl->capture.pool;pool.reset();*pool.put()=original;}
    static unsigned Presented(MirrorController& c){return c.impl->testPresentedFrames;}
    static Size32 Dimensions(MirrorController& c){return c.impl->capture.size;}
#ifndef QUIETSHARE_BENCH_BASELINE
    static bool Enable(MirrorController& c){return c.impl->EnableFrameWake();}
#endif
    static HRESULT Raw(MirrorController& controller,INT64& next){auto &s=*controller.impl;if(!FrameDue(CaptureClock(),controller.TargetFps(),next))return S_FALSE;
        Com<CaptureFrame> frame;Com<ID3D11Texture2D> texture;const HRESULT hr=s.capture.Next(frame,texture,0,true);
        if(frame&&texture){if(!s.renderer.Present(s.capture,texture.get())){CloseObject(frame.get());return E_FAIL;}++s.testPresentedFrames;}
        CloseObject(frame.get());return hr;}
    static bool Pixel(MirrorController& controller){auto &s=*controller.impl;
        if(!s.renderer.swap||!s.capture.device||!s.capture.context)return false;
        Com<ID3D11Texture2D> back,stage;if(FAILED(s.renderer.swap->GetBuffer(0,IID_ID3D11Texture2D,reinterpret_cast<void**>(back.put()))))return false;
        D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
        if(FAILED(s.capture.device->CreateTexture2D(&desc,nullptr,stage.put())))return false;
        const UINT x=UINT(s.renderer.width/2),y=UINT(s.renderer.height/2);D3D11_BOX box{x,y,0,x+1,y+1,1};
        s.capture.context->CopySubresourceRegion(stage.get(),0,0,0,0,back.get(),0,&box);D3D11_MAPPED_SUBRESOURCE mapped{};
        if(FAILED(s.capture.context->Map(stage.get(),0,D3D11_MAP_READ,0,&mapped)))return false;
        const bool ok=Near(static_cast<const unsigned char*>(mapped.pData),RGB(190,24,30));s.capture.context->Unmap(stage.get(),0);return ok;
    }
};
}
namespace {
struct Benchmark {
    MirrorController controller;PoolObserver observer;FramePool* original=nullptr;Stage* stage=nullptr;
    struct SizeEvent{ULONGLONG ms;int width,height;};std::vector<SizeEvent> sizes;
    bool raw=false,verify=true,eventsEnabled=false;INT64 previousPresent=0,previousSource=0,nextRaw=0;
    ULONGLONG started=GetTickCount64();Size32 lastSize{};
    void Tick(unsigned origin=0,unsigned serial=0){
        const INT64 begin=CaptureClock();const unsigned before=MirrorRegressionAccess::Presented(controller);
        if(raw){if(FAILED(MirrorRegressionAccess::Raw(controller,nextRaw))&&stage)++stage->errors;}
        else {
#ifndef QUIETSHARE_BENCH_BASELINE
            if(origin==1)controller.HandleFrameReady(serial);
            else
#else
            (void)origin;(void)serial;
#endif
            controller.Tick();
            // Match main.cpp: its WM_TIMER path rechecks IsVerified; native
            // frame/deadline messages already validate inside Tick itself.
            if(verify&&origin==0&&!controller.IsVerified()&&stage)++stage->errors;
        }
        const INT64 now=CaptureClock();
        if(MirrorRegressionAccess::Presented(controller)>before){const auto size=MirrorRegressionAccess::Dimensions(controller);
            if(size.Width!=lastSize.Width||size.Height!=lastSize.Height){sizes.push_back({GetTickCount64()-started,size.Width,size.Height});lastSize=size;}}
        if(stage){stage->tickTimes.push_back(double(now-begin)/10000.0);
            if(!controller.Running())++stage->errors;
            if(MirrorRegressionAccess::Presented(controller)>before){++stage->presented;
                if(previousPresent)stage->intervals.push_back(double(now-previousPresent)/10000.0);
                // WGC can timestamp a frame for a future compositor refresh.
                // Preserve the signed delta; this is not receiver/display latency.
                if(observer.latest>0){stage->ages.push_back(double(now-observer.latest)/10000.0);if(now<observer.latest)++stage->futureTimestamps;}
                if(previousSource&&observer.latest>previousSource){const auto gap=observer.latest-previousSource;const auto nominal=10000000/controller.TargetFps();if(gap>nominal*3/2)stage->skipped+=unsigned(gap/nominal-1);}
                previousPresent=now;previousSource=observer.latest;
            }
        }
    }
    void Finish(){if(original){MirrorRegressionAccess::Restore(controller,original);original=nullptr;}controller.Stop();}
    ~Benchmark(){Finish();}
};
LRESULT CALLBACK OutputProc(HWND window,UINT message,WPARAM wp,LPARAM lp){
    if(active&&message==WM_TIMER&&wp==1){if(active->stage)++active->stage->timers;active->Tick();return 0;}
#ifndef QUIETSHARE_BENCH_BASELINE
    if(active&&message==MirrorFrameReadyMessage){if(active->stage){if(lp)++active->stage->deadlines;else ++active->stage->events;}active->Tick(1,unsigned(wp));return 0;}
#endif
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_PAINT){PAINTSTRUCT ps;BeginPaint(window,&ps);EndPaint(window,&ps);return 0;}
    if(message==WM_CLOSE)return 0;
    return DefWindowProcW(window,message,wp,lp);
}
void Pump(DWORD milliseconds){const auto end=GetTickCount64()+milliseconds;while(GetTickCount64()<end){
    MSG msg{};if(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);continue;}
    const auto now=GetTickCount64();if(now>=end)break;
    MsgWaitForMultipleObjectsEx(0,nullptr,DWORD(end-now),QS_ALLINPUT,MWMO_INPUTAVAILABLE);
}}
struct FindChild {DWORD process=0;HWND window=nullptr;};
BOOL CALLBACK FindSource(HWND window,LPARAM raw){auto* value=reinterpret_cast<FindChild*>(raw);DWORD process=0;GetWindowThreadProcessId(window,&process);
    wchar_t name[100]{};GetClassNameW(window,name,100);if(process==value->process&&std::wcscmp(name,L"QuietShareEdgeBenchmarkSource")==0){value->window=window;return FALSE;}return TRUE;}
}
int wmain(int argc,wchar_t** argv){
    if(argc>3&&std::wcscmp(argv[1],L"--source")==0)return SourceMain(_wtoi(argv[2]),_wtoi(argv[3]));
    unsigned seconds=5,width=1280,height=720,fps=60;HWND source=nullptr;bool raw=false,verify=true,expectedRed=false;const wchar_t* output=L"edge-capture-benchmark.json";
    for(int i=1;i<argc;++i){const std::wstring flag=argv[i];if(flag==L"--raw")raw=true;else if(flag==L"--no-is-verified")verify=false;else if(flag==L"--expected-red")expectedRed=true;
        else if(i+1<argc){if(flag==L"--seconds")seconds=_wtoi(argv[++i]);else if(flag==L"--width")width=_wtoi(argv[++i]);else if(flag==L"--height")height=_wtoi(argv[++i]);
            else if(flag==L"--fps")fps=_wtoi(argv[++i]);else if(flag==L"--source-hwnd")source=reinterpret_cast<HWND>(std::wcstoull(argv[++i],nullptr,10));else if(flag==L"--output")output=argv[++i];else return 2;}else return 2;}
    if(seconds<1||seconds>60||width<320||height<200||width>3840||height>2160||(fps!=15&&fps!=30&&fps!=60))return 2;
    SetProcessDPIAware();PROCESS_INFORMATION child{};const bool owned=!source;
    if(owned){wchar_t path[32768]{};GetModuleFileNameW(nullptr,path,32768);std::wstring command=L"\""+std::wstring(path)+L"\" --source "+std::to_wstring(width)+L" "+std::to_wstring(height);
        STARTUPINFOW startup{};startup.cb=sizeof(startup);startup.dwFlags=STARTF_USESHOWWINDOW;startup.wShowWindow=SW_HIDE;
        if(!CreateProcessW(path,command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&startup,&child))return 3;
        FindChild found{child.dwProcessId,nullptr};const auto until=GetTickCount64()+5000;
        while(!found.window&&GetTickCount64()<until){EnumWindows(FindSource,reinterpret_cast<LPARAM>(&found));Sleep(10);}source=found.window;}
    int result=0;
    {
        Benchmark bench;bench.raw=raw;bench.verify=verify;active=&bench;
        WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.lpfnWndProc=OutputProc;wc.lpszClassName=L"QuietShareEdgeBenchmarkOutput";RegisterClassW(&wc);
        const HWND window=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,wc.lpszClassName,L"Synthetic WGC benchmark output",WS_POPUP|WS_VISIBLE,0,0,width,height,nullptr,nullptr,wc.hInstance,nullptr);
        const bool privacy=window&&ApplyPrivacy(window).applied;
        if(!source||!privacy||!MirrorRegressionAccess::Prime(bench.controller,window,source,fps,width,height)){result=4;}
        else{
            bench.original=MirrorRegressionAccess::Attach(bench.controller,bench.observer);
#ifndef QUIETSHARE_BENCH_BASELINE
            if(!raw)bench.eventsEnabled=MirrorRegressionAccess::Enable(bench.controller);
#endif
            SetTimer(window,1,bench.controller.TickIntervalMs(),nullptr);Pump(1000);
            std::vector<Stage> stages;bool pixel=true;
            const char* names[]={"animated","static","fullscreen","restored"};
            const unsigned phaseCount=owned?4:1;
            for(unsigned phase=0;phase<phaseCount;++phase){
                if(owned){PostMessageW(source,phase==1?StaticMessage:AnimateMessage,0,0);
                    const auto monitors=EnumerateMonitors();const auto& b=monitors.front().bounds;
                    if(phase==2)SetWindowPos(source,nullptr,b.left,b.top,b.right-b.left,b.bottom-b.top,SWP_NOZORDER|SWP_NOACTIVATE);
                    if(phase==3)SetWindowPos(source,nullptr,0,0,width,height,SWP_NOZORDER|SWP_NOACTIVATE);
                }
                Pump(600);Stage stage;stage.name=owned?names[phase]:"external-window";
                const unsigned polls=bench.observer.polls,frames=bench.observer.frames;const auto begin=CaptureClock();
                const auto cpu=Cpu(GetCurrentProcess()),thread=Cpu(GetCurrentThread(),true),producer=owned?Cpu(child.hProcess):0;
                bench.previousPresent=bench.previousSource=0;bench.stage=&stage;Pump(seconds*1000);bench.stage=nullptr;
                stage.seconds=double(CaptureClock()-begin)/10000000.0;stage.cpu=Cpu(GetCurrentProcess())-cpu;stage.threadCpu=Cpu(GetCurrentThread(),true)-thread;
                stage.sourceCpu=owned?Cpu(child.hProcess)-producer:0;stage.poolPolls=bench.observer.polls-polls;stage.poolFrames=bench.observer.frames-frames;
                if(owned||expectedRed)pixel=MirrorRegressionAccess::Pixel(bench.controller)&&pixel;
                stages.push_back(std::move(stage));
            }
            KillTimer(window,1);const auto memory=PrivateBytes();
            std::ofstream report(output,std::ios::binary);report<<std::fixed<<std::setprecision(4);
            report<<"{\"method\":\"Production Capture/Renderer and full MirrorController Tick plus optional IsVerified; regression-only primed single-monitor state, not physical Extend or a canary proof\",\"rawCaptureRendererOnly\":"<<(raw?"true":"false")
                  <<",\"postTickIsVerified\":"<<(verify&&!raw?"true":"false")<<",\"isVerifiedOnWatchdogOnly\":true,\"syntheticOwnedSource\":"<<(owned?"true":"false")<<",\"sourceCpuMeasured\":"<<(owned?"true":"false")<<",\"physicalDestination\":false,\"targetFps\":"<<fps<<",\"pollTimerMs\":"<<bench.controller.TickIntervalMs()<<",\"sourceTimerRequestedMs\":10,\"hostBusyPolling\":false,\"frameEventsEnabled\":"<<(bench.eventsEnabled?"true":"false")<<",\"sourceWidth\":"<<width<<",\"sourceHeight\":"<<height<<",\"processPrivateBytes\":"<<memory<<",\"sampledCenterPixelChecked\":"<<((owned||expectedRed)?"true":"false")<<",\"sampledCenterPixelCorrect\":"<<(pixel?"true":"false")<<",\"stages\":[";
            bool first=true;unsigned errors=0;for(const auto& stage:stages){errors+=stage.errors;
                report<<(first?"":",")<<"{\"name\":\""<<stage.name<<"\",\"seconds\":"<<stage.seconds<<",\"cpuSeconds\":"<<stage.cpu<<",\"threadCpuSeconds\":"<<stage.threadCpu<<",\"sourceCpuSeconds\":"<<stage.sourceCpu
                      <<",\"cpuOneCorePercent\":"<<100*stage.cpu/stage.seconds<<",\"timerWakeups\":"<<stage.timers<<",\"frameEvents\":"<<stage.events<<",\"deadlineWakeups\":"<<stage.deadlines
                      <<",\"presentedFrames\":"<<stage.presented<<",\"presentFps\":"<<stage.presented/stage.seconds<<",\"poolPolls\":"<<stage.poolPolls<<",\"poolFramesDequeued\":"<<stage.poolFrames
                      <<",\"frameIntervalP50Ms\":"<<Percentile(stage.intervals,.5)<<",\"frameIntervalP95Ms\":"<<Percentile(stage.intervals,.95)<<",\"signedCompositorTimestampAgeP50Ms\":"<<Percentile(stage.ages,.5)<<",\"signedCompositorTimestampAgeP95Ms\":"<<Percentile(stage.ages,.95)<<",\"timestampSamples\":"<<stage.ages.size()<<",\"futureCompositorTimestampSamples\":"<<stage.futureTimestamps
                      <<",\"tickP50Ms\":"<<Percentile(stage.tickTimes,.5)<<",\"tickP95Ms\":"<<Percentile(stage.tickTimes,.95)<<",\"estimatedSourceIntervalsSkipped\":"<<stage.skipped<<",\"errors\":"<<stage.errors<<"}";first=false;}
            report<<"],\"sourceSizeEvents\":[";first=true;for(const auto& size:bench.sizes){report<<(first?"":",")<<"{\"ms\":"<<size.ms<<",\"width\":"<<size.width<<",\"height\":"<<size.height<<"}";first=false;}
            report<<"],\"errors\":"<<errors<<",\"passed\":"<<(!errors&&pixel?"true":"false")<<"}\n";result=errors||!pixel?1:0;
        }
        bench.Finish();active=nullptr;if(window)DestroyWindow(window);
    }
    if(owned&&child.hProcess){if(IsWindow(source))PostMessageW(source,WM_CLOSE,0,0);if(WaitForSingleObject(child.hProcess,3000)!=WAIT_OBJECT_0)TerminateProcess(child.hProcess,77);CloseHandle(child.hThread);CloseHandle(child.hProcess);}
    return result;
}
