#define NOMINMAX
#include <windows.h>
#include <wincodec.h>
#include <wincrypt.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>
#include "../src/Content.h"
#include "../src/TabDecoder.h"

template<class T> struct Com { T* p=nullptr; ~Com(){if(p)p->Release();} };
std::vector<unsigned char> Jpeg(unsigned w,unsigned h) {
    Com<IWICImagingFactory> factory;Com<IWICBitmapEncoder> encoder;
    Com<IWICBitmapFrameEncode> frame;Com<IStream> stream;Com<IPropertyBag2> options;
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
        IID_IWICImagingFactory,(void**)&factory.p))||FAILED(CreateStreamOnHGlobal(nullptr,TRUE,&stream.p))||
        FAILED(factory.p->CreateEncoder(GUID_ContainerFormatJpeg,nullptr,&encoder.p))||
        FAILED(encoder.p->Initialize(stream.p,WICBitmapEncoderNoCache))||
        FAILED(encoder.p->CreateNewFrame(&frame.p,&options.p)))return {};
    PROPBAG2 property{};property.pstrName=const_cast<wchar_t*>(L"ImageQuality");
    VARIANT quality{};quality.vt=VT_R4;quality.fltVal=.75f;
    if(FAILED(options.p->Write(1,&property,&quality))||FAILED(frame.p->Initialize(options.p))||
        FAILED(frame.p->SetSize(w,h)))return {};
    WICPixelFormatGUID format=GUID_WICPixelFormat24bppBGR;
    if(FAILED(frame.p->SetPixelFormat(&format))||!IsEqualGUID(format,GUID_WICPixelFormat24bppBGR))return {};
    std::vector<unsigned char> pixels(size_t(w)*h*3);unsigned seed=0x1978abcd;
    for(size_t i=0;i<pixels.size();++i){seed=1664525*seed+1013904223;pixels[i]=static_cast<unsigned char>((seed>>24)&255);}
    if(FAILED(frame.p->WritePixels(h,w*3,DWORD(pixels.size()),pixels.data()))||
        FAILED(frame.p->Commit())||FAILED(encoder.p->Commit()))return {};
    HGLOBAL handle=nullptr;if(FAILED(GetHGlobalFromStream(stream.p,&handle)))return {};
    STATSTG stat{};if(FAILED(stream.p->Stat(&stat,STATFLAG_NONAME)))return {};
    const auto* bytes=static_cast<const unsigned char*>(GlobalLock(handle));if(!bytes)return {};
    std::vector<unsigned char> result(bytes,bytes+stat.cbSize.QuadPart);GlobalUnlock(handle);return result;
}
std::vector<unsigned char> Decode(const std::wstring& json) {
    std::vector<unsigned char> jpeg;
    const wchar_t* field=wcsstr(json.c_str(),L"\"data\"");
    const wchar_t* colon=field?wcschr(field+6,L':'):nullptr;
    const wchar_t* start=colon?wcschr(colon+1,L'"'):nullptr;
    const wchar_t* end=start?wcschr(++start,L'"'):nullptr;
    if(end&&end>start&&end-start<=12*1024*1024){
        DWORD length=static_cast<DWORD>(end-start),bytes=0;
        if(CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,nullptr,&bytes,nullptr,nullptr)&&bytes){
            jpeg.resize(bytes);
            if(!CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,jpeg.data(),&bytes,nullptr,nullptr))jpeg.clear();
            else jpeg.resize(bytes);
        }
    }
    return jpeg;
}
std::vector<unsigned char> DecodeOnePass(const std::wstring& json) {
    const wchar_t* field=wcsstr(json.c_str(),L"\"data\"");
    const wchar_t* colon=field?wcschr(field+6,L':'):nullptr;
    const wchar_t* start=colon?wcschr(colon+1,L'"'):nullptr;
    const wchar_t* end=start?wcschr(++start,L'"'):nullptr;
    if(!end||end<=start||end-start>12*1024*1024)return {};
    const DWORD length=DWORD(end-start);DWORD count=(length/4)*3+3;
    std::vector<unsigned char> result(count);
    if(!CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,result.data(),&count,nullptr,nullptr))return {};
    result.resize(count);return result;
}
template<class F> double Measure(F run,int count){
    std::vector<double> rounds;
    for(int round=0;round<7;++round){const auto begin=std::chrono::steady_clock::now();
        for(int i=0;i<count;++i)if(!run())return -1;
        rounds.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count()/count);}
    std::sort(rounds.begin(),rounds.end());return rounds[3];
}
int main(){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 1;
    std::puts("{\"method\":\"native current C++ CDP decode and production WIC JPEG decode; synthetic noisy frames; median of 7 rounds; GPU and CDP capture time excluded\",\"cases\":[");
    bool first=true;int failed=0;
    for(const auto dims:{std::pair<unsigned,unsigned>{640,360},{1920,1080},{3840,2160}}){
        auto jpeg=Jpeg(dims.first,dims.second);if(jpeg.empty()){failed=1;break;}
        DWORD size=0;CryptBinaryToStringW(jpeg.data(),DWORD(jpeg.size()),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,nullptr,&size);
        std::wstring encoded(size,L'\0');
        if(!CryptBinaryToStringW(jpeg.data(),DWORD(jpeg.size()),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,encoded.data(),&size)){failed=1;break;}
        encoded.resize(wcslen(encoded.c_str()));const std::wstring json=L"{\"data\":\""+encoded+L"\"}";
        const bool parity=Decode(json)==jpeg&&DecodeOnePass(json)==jpeg&&quietshare::DecodeTabFrameData(json.c_str())==jpeg;quietshare::LoadedContent probe;
        const bool decoded=quietshare::DecodeBrowserFrame(jpeg,probe)&&probe.width==int(dims.first)&&probe.height==int(dims.second);
        if(!parity||!decoded){failed=1;break;}
        const int count=dims.first>=3840?3:8;
        const double base64=Measure([&]{return Decode(json).size()==jpeg.size();},count);
        const double onePass=Measure([&]{return DecodeOnePass(json).size()==jpeg.size();},count);
        const double rust=Measure([&]{return quietshare::DecodeTabFrameData(json.c_str()).size()==jpeg.size();},count);
        const double image=Measure([&]{quietshare::LoadedContent content;return quietshare::DecodeBrowserFrame(jpeg,content);},count);
        const double combined=Measure([&]{auto bytes=Decode(json);quietshare::LoadedContent content;return quietshare::DecodeBrowserFrame(bytes,content);},count);
        const double rustCombined=Measure([&]{auto bytes=quietshare::DecodeTabFrameData(json.c_str());quietshare::LoadedContent content;return quietshare::DecodeBrowserFrame(bytes,content);},count);
        std::printf("%s{\"width\":%u,\"height\":%u,\"jpegBytes\":%zu,\"base64Ms\":%.6f,\"onePassWindowsMs\":%.6f,\"rustBridgeMs\":%.6f,\"wicJpegMs\":%.6f,\"combinedMs\":%.6f,\"rustCombinedMs\":%.6f,\"base64Share\":%.6f,\"correctPixelsSize\":true}",first?"":",\n",dims.first,dims.second,jpeg.size(),base64,onePass,rust,image,combined,rustCombined,base64/combined);
        first=false;
    }
    std::printf("\n],\"failed\":%d}\n",failed);CoUninitialize();return failed;
}
