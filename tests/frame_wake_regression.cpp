// Exercise the production event/deadline path with hidden windows and fake WGC
// objects. The WARP device supplies real COM textures, never captured pixels.
#define QUIETSHARE_MIRROR_REGRESSION
#include "../src/Mirror.cpp"
#include <deque>
#include <fstream>
#include <iostream>
#include <thread>

using namespace quietshare;
namespace
{
int passed=0,failed=0;
void Check(bool result,const char *name)
{
    std::cout<<(result?"PASS ":"FAIL ")<<name<<'\n';if(result)++passed;else ++failed;
}
unsigned Messages(HWND window,unsigned serial=0)
{
    MSG message{};unsigned count=0;
    while(PeekMessageW(&message,window,MirrorFrameReadyMessage,MirrorFrameReadyMessage,PM_REMOVE))
        if(!serial||message.wParam==serial)++count;
    return count;
}
bool DeadlineMessage(HWND window,unsigned serial,DWORD timeout)
{
    const auto until=GetTickCount64()+timeout;
    while(GetTickCount64()<until){
        MSG message{};
        while(PeekMessageW(&message,window,0,0,PM_REMOVE)){
            if(message.message==MirrorFrameReadyMessage&&message.wParam==serial&&message.lParam==1)return true;
            TranslateMessage(&message);DispatchMessageW(&message);
        }
        const auto remaining=until-GetTickCount64();
        if(remaining>timeout)break;
        MsgWaitForMultipleObjectsEx(0,nullptr,static_cast<DWORD>(remaining),QS_ALLINPUT,MWMO_INPUTAVAILABLE);
    }
    return false;
}
struct TestPool final : FramePool
{
    Com<FrameArrivedHandler> handler;
    std::deque<CaptureFrame *> frames;
    unsigned subscribes=0,removes=0,reads=0,recreates=0;
    INT64 token=71,removedToken=0;
    HRESULT subscribeResult=S_OK;
    Size32 recreated{};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void **out) override {if(out)*out=nullptr;return E_NOINTERFACE;}
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE Recreate(IInspectable *,INT32,INT32,Size32 size) override {++recreates;recreated=size;return S_OK;}
    HRESULT STDMETHODCALLTYPE TryGetNextFrame(CaptureFrame **out) override
    {
        ++reads;*out=nullptr;
        if(!frames.empty()){*out=frames.front();frames.pop_front();(*out)->AddRef();}
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE FrameArrived(IUnknown *value,INT64 *out) override
    {
        ++subscribes;*out=token;
        return FAILED(subscribeResult)?subscribeResult:value->QueryInterface(kFrameArrivedHandler,reinterpret_cast<void **>(handler.put()));
    }
    HRESULT STDMETHODCALLTYPE RemoveFrameArrived(INT64 value) override {++removes;removedToken=value;handler.reset();return S_OK;}
    HRESULT STDMETHODCALLTYPE CreateCaptureSession(CaptureItem *,CaptureSession **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE DispatcherQueue(IInspectable **) override {return E_NOTIMPL;}
    void Fire() {if(handler)handler->Invoke(nullptr,nullptr);}
};
struct TestSurface final : IInspectable,DxgiAccess
{
    ID3D11Texture2D *texture=nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void **out) override
    {
        if(!out)return E_POINTER;
        *out=nullptr;
        constexpr GUID inspectable={0xaf86e2e0,0xb12d,0x4c6a,{0x9c,0x5a,0xd7,0xaa,0x65,0x10,0x1e,0x90}};
        if(iid==kAccess)*out=static_cast<DxgiAccess *>(this);
        else if(iid==IID_IUnknown||iid==inspectable)*out=static_cast<IInspectable *>(this);
        return *out?S_OK:E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetInterface(REFIID iid,void **out) override {return texture?texture->QueryInterface(iid,out):E_POINTER;}
};
struct TestFrame final : CaptureFrame
{
    TestSurface surface;
    Size32 size{64,48};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void **out) override {if(out)*out=nullptr;return E_NOINTERFACE;}
    ULONG STDMETHODCALLTYPE AddRef() override {return 1;}
    ULONG STDMETHODCALLTYPE Release() override {return 1;}
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *,IID **) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *) override {return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE Surface(IInspectable **out) override {*out=static_cast<IInspectable *>(&surface);return S_OK;}
    HRESULT STDMETHODCALLTYPE SystemRelativeTime(INT64 *out) override {*out=CaptureClock();return S_OK;}
    HRESULT STDMETHODCALLTYPE ContentSize(Size32 *out) override {*out=size;return S_OK;}
};
void CheckDelegate(HWND window)
{
    auto wake=std::make_shared<FrameWake>(window);const unsigned serial=wake->serial;
    std::weak_ptr<FrameWake> weak=wake;
    Com<FrameArrivedHandler> handler;*handler.put()=new FrameWakeHandler(wake);
    Check(handler->QueryInterface(IID_IUnknown,nullptr)==E_POINTER,"delegate rejects a null QI output");
    for(const GUID iid:{IID_IUnknown,kFrameArrivedHandler,kAgileObject,IID_IMarshal})
    {
        Com<IUnknown> result;
        Check(SUCCEEDED(handler->QueryInterface(iid,reinterpret_cast<void **>(result.put())))&&result,
              "delegate exposes IUnknown, exact typed IID, agility and free-threaded marshaling");
    }
    void *unknown=reinterpret_cast<void *>(1);
    Check(handler->QueryInterface(IID_ID3D11Device,&unknown)==E_NOINTERFACE&&!unknown,"delegate clears unsupported QI outputs");
    std::vector<std::thread> producers;
    for(unsigned i=0;i<8;++i)producers.emplace_back([&]{for(unsigned n=0;n<1000;++n)handler->Invoke(nullptr,nullptr);});
    for(auto &producer:producers)producer.join();
    Check(wake->posted&&Messages(window,serial)==1,"8000 concurrent worker callbacks coalesce into one UI notification");
    wake->posted=false;handler->Invoke(nullptr,nullptr);
    Check(Messages(window,serial)==1,"a new frame can notify after the previous pending frame is consumed");
    wake->enabled=false;wake->posted=false;handler->Invoke(nullptr,nullptr);
    Check(!wake->posted&&!Messages(window),"disabled callbacks never queue UI notifications");
    wake.reset();Check(!weak.expired(),"delegate retains only the independent wake state after its caller releases it");
    handler.reset();Check(weak.expired(),"last delegate release frees its wake state without a controller cycle");
    auto absent=std::make_shared<FrameWake>(reinterpret_cast<HWND>(UINT_PTR(1)));absent->Signal();
    Check(!absent->posted,"failed PostMessage permits a later retry");
}
void CheckSubscription(HWND window)
{
    TestPool pool;Capture capture;*capture.pool.put()=&pool;
    auto wake=std::make_shared<FrameWake>(window);
    Check(capture.AddFrameWake(wake)&&pool.subscribes==1&&capture.frameSubscribed,"capture subscribes through the published typed delegate ABI");
    pool.Fire();Check(Messages(window,wake->serial)==1,"fake frame-pool event reaches the real hidden-window queue");
    wake->enabled=false;capture.RemoveFrameWake();capture.RemoveFrameWake();
    Check(pool.removes==1&&pool.removedToken==pool.token&&!pool.handler&&!capture.frameHandler,"subscription removal uses its token exactly once");
    pool.subscribeResult=E_FAIL;
    Check(!capture.AddFrameWake(wake)&&!capture.frameSubscribed&&!capture.frameHandler,"subscription failure releases the delegate for polling fallback");
    capture.pool.reset();
}
}
namespace quietshare
{
struct MirrorRegressionAccess
{
    static void Run(HWND window,ID3D11Device *device,ID3D11Texture2D *texture)
    {
        TestPool pool;MirrorController controller;auto &s=*controller.impl;
        const auto prepare=[&]{
            controller.Stop();Messages(window);pool.frames.clear();
            s.privateWindow=window;s.kind=MirrorController::Source::Window;
            device->AddRef();*s.capture.device.put()=device;*s.capture.pool.put()=&pool;
            s.capture.size=s.capture.poolSize={64,48};s.verified=true;s.running=false;
            s.checkTick=s.framesTick=s.Now();s.nextFrameAt=0;
            return s.EnableFrameWake();
        };
        Check(prepare(),"event capture fixture enables a real high-resolution one-shot timer with a fake WGC pool");
        if(!s.frameWake)return;
        auto wake=s.frameWake;
        Check(controller.TickIntervalMs()==250&&wake->posted&&Messages(window,wake->serial)==1,
              "event capture posts an initial static-frame wake and reduces polling to the safety watchdog");
        const auto reads=pool.reads;controller.HandleFrameReady(wake->serial);
        Check(s.verified&&pool.reads==reads+1&&!wake->posted&&!s.nextFrameAt,
              "an empty event drain consumes its wake without spending the next actual frame budget");
        const auto emptyReads=pool.reads;controller.Tick();
        Check(s.verified&&pool.reads==emptyReads+1&&!s.nextFrameAt,"the bounded static watchdog recovers missed events without spending an empty frame budget");
        TestFrame frame;frame.surface.texture=texture;
        pool.frames.push_back(&frame);wake->Signal();Messages(window);controller.HandleFrameReady(wake->serial);
        Check(s.verified&&s.nextFrameAt>0&&!wake->posted,"a valid synthetic GPU frame advances the FPS deadline");
        s.nextFrameAt=CaptureClock()+1000000;wake->Signal();Messages(window);const auto earlyReads=pool.reads;
        controller.HandleFrameReady(wake->serial);HANDLE timer=s.frameTimerArmed?s.frameTimer:nullptr;
        Check(timer&&s.frameTimerArmed&&wake->posted&&pool.reads==earlyReads,"early frame arrival stays pending behind a one-shot deadline");
        for(unsigned n=0;n<1000;++n)pool.Fire();
        Check(!Messages(window),"additional early arrivals coalesce while the timer is armed");
        Check(timer&&DeadlineMessage(window,wake->serial,1000),"one-shot deadline posts a message that a modal message pump can receive");
        controller.HandleFrameReady(wake->serial);
        Check(s.verified&&!s.frameTimerArmed&&!wake->posted&&pool.reads==earlyReads+1,
              "deadline message drains once on the owner thread and disarms itself");
        s.nextFrameAt=CaptureClock()+2000000;wake->Signal();Messages(window);controller.HandleFrameReady(wake->serial);
        controller.SetResourceMode(1);
        Check(!s.frameTimerArmed&&!s.nextFrameAt&&wake->posted&&Messages(window,wake->serial)==1,
              "resource-mode change cancels the old deadline and re-notifies the pending frame");
        controller.HandleFrameReady(wake->serial);
        s.nextFrameAt=0;s.capture.size={128,96};const auto oldRecreates=pool.recreates;controller.Tick();
        Check(s.verified&&pool.recreates==oldRecreates+1&&pool.recreated.Width==128&&!s.nextFrameAt,
              "watchdog recreates a resized static pool without burning an empty frame budget");
        s.capture.size=s.capture.poolSize={64,48};frame.size={128,96};pool.frames.push_back(&frame);
        wake->Signal();Messages(window);controller.HandleFrameReady(wake->serial);
        Check(s.verified&&s.capture.size.Width==128&&s.capture.poolSize.Width==64&&!s.nextFrameAt&&wake->posted&&Messages(window,wake->serial)==1,
              "growing fullscreen frame schedules deferred recreation even when the source becomes static");
        controller.HandleFrameReady(wake->serial);
        Check(s.capture.poolSize.Width==128&&!s.nextFrameAt&&!wake->posted,"deferred fullscreen recreation retires the frame before resizing the pool");
        s.capture.size=s.capture.poolSize={64,48};frame.size={0,0};pool.frames.push_back(&frame);
        wake->Signal();Messages(window);controller.HandleFrameReady(wake->serial);
        Check(s.verified&&s.windowBlank&&!s.nextFrameAt,"empty fullscreen transition frame requests blanking without spending the next valid frame budget");
        s.windowBlank=false;s.busy=true;wake->Signal();Messages(window);const auto blockedReads=pool.reads;
        controller.HandleFrameReady(wake->serial);
        Check(wake->posted&&pool.reads==blockedReads,"busy verification preserves a consumed message's pending notification");
        s.busy=false;controller.Tick();
        Check(!wake->posted&&pool.reads==blockedReads+1,"the next watchdog drains the preserved notification after verification");
        {
            MirrorController::Impl::Operation operation(s);wake->Signal();Messages(window);controller.HandleFrameReady(wake->serial);
            Check(wake->posted&&pool.reads==blockedReads+1,"reentrant operation guards preserve pending frame notifications");
        }
        controller.Tick();Check(!wake->posted&&pool.reads==blockedReads+2,"pending notification survives until the outer operation unwinds");
        const unsigned oldSerial=wake->serial;const auto removals=pool.removes;
        {
            MirrorController::Impl::Operation operation(s);controller.Stop();
            Check(!wake->enabled&&!s.frameWake&&!s.frameTimerArmed&&pool.removes==removals,
                  "Stop disables callbacks immediately while native teardown remains deferred");
            wake->posted=false;pool.Fire();Check(!wake->posted&&!Messages(window),"late callbacks cannot revive a deferred stopped session");
        }
        Check(pool.removes==removals+1&&!pool.handler,"outer operation completion revokes the old frame-pool subscription");
        Check(prepare(),"a new capture session can re-enable event delivery after Stop");
        auto current=s.frameWake;
        if(current){
            Messages(window);const auto beforeStale=pool.reads;controller.HandleFrameReady(oldSerial);
            Check(current->serial!=oldSerial&&current->posted&&pool.reads==beforeStale,"old-session messages cannot consume the new session's wake");
            controller.HandleFrameReady(current->serial);Check(!current->posted&&pool.reads==beforeStale+1,"the current session's notification still drains normally");
            s.nextFrameAt=CaptureClock()+2000000;current->Signal();Messages(window);controller.HandleFrameReady(current->serial);
            Check(s.frameTimerArmed,"Stop-cancel fixture has an armed deadline");
            controller.Stop();Check(!current->enabled&&!s.frameTimerArmed&&!current->deadlineWait,"Stop cancels an armed one-shot and closes its threadpool wait");
            controller.HandleFrameReady(current->serial);Check(!controller.Running()&&!controller.IsVerified(),"late deadline messages cannot restart or reverify a stopped capture");
        }
        Check(prepare(),"privacy-revocation fixture starts with an event-enabled capture");
        current=s.frameWake;
        if(current){
            Messages(window);const auto beforeUnsafe=pool.reads;
            Check(SetWindowDisplayAffinity(window,0)!=FALSE,"privacy fixture can revoke its hidden owner's capture exclusion");
            controller.HandleFrameReady(current->serial);
            Check(!s.verified&&!current->enabled&&pool.reads==beforeUnsafe&&controller.ErrorCode()==L"QS-P008",
                  "an event wake still revokes unsafe capture before reading or presenting the next frame");
            Check(ApplyPrivacy(window).applied,"hidden owner privacy is restored after the revocation test");
        }
    }
};
}
int wmain(int argc,wchar_t **argv)
{
    std::cout.setf(std::ios::unitbuf);
    MirrorController apartment;
    WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.lpfnWndProc=DefWindowProcW;wc.lpszClassName=L"QuietShareHiddenFrameWakeRegression";
    RegisterClassW(&wc);
    HWND window=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"",WS_POPUP,0,0,64,48,nullptr,nullptr,wc.hInstance,nullptr);
    Check(window&&!IsWindowVisible(window)&&ApplyPrivacy(window).applied,"fixture owner stays hidden and retains production capture-exclusion protection");
    CheckDelegate(window);CheckSubscription(window);
    Com<ID3D11Device> device;Com<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};
    const bool created=SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,device.put(),&level,context.put()));
    Check(created,"WARP fixture creates a software GPU device without capture or visible output");
    Com<ID3D11Texture2D> texture;
    if(created){
        D3D11_TEXTURE2D_DESC desc{};desc.Width=64;desc.Height=48;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
        Check(SUCCEEDED(device->CreateTexture2D(&desc,nullptr,texture.put())),"synthetic frame uses an actual COM texture");
        if(texture)MirrorRegressionAccess::Run(window,device.get(),texture.get());
    }
    Check(!IsWindowVisible(window),"all event and deadline regressions finish without showing a window");
    DestroyWindow(window);UnregisterClassW(wc.lpszClassName,wc.hInstance);
    if(argc>1){std::ofstream report(argv[1],std::ios::binary);report<<"{\"passed\":"<<passed<<",\"failed\":"<<failed<<",\"visibleWindows\":false,\"actualWgcCapture\":false,\"device\":\"WARP\"}\n";}
    std::cout<<"RESULT "<<passed<<" passed, "<<failed<<" failed\n";
    return failed?1:0;
}
