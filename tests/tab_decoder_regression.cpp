#include "../src/TabDecoder.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace {
unsigned passed=0,failed=0,seed=0x4a27113;
unsigned Random(){seed=1664525*seed+1013904223;return seed;}
std::wstring Encode(const std::vector<unsigned char>& bytes){
    if(bytes.empty())return L"";
    DWORD length=0;
    if(!CryptBinaryToStringW(bytes.data(),DWORD(bytes.size()),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,nullptr,&length))return L"";
    std::wstring result(length,L'\0');
    if(!CryptBinaryToStringW(bytes.data(),DWORD(bytes.size()),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,result.data(),&length))return L"";
    result.resize(wcslen(result.c_str()));return result;
}
std::vector<unsigned char> Original(const wchar_t* json,bool onePass=false){
    std::vector<unsigned char> jpeg;
    if(!json)return jpeg;
    const wchar_t* field=wcsstr(json,L"\"data\"");
    const wchar_t* colon=field?wcschr(field+6,L':'):nullptr;
    const wchar_t* start=colon?wcschr(colon+1,L'"'):nullptr;
    const wchar_t* end=start?wcschr(++start,L'"'):nullptr;
    if(end&&end>start&&end-start<=12*1024*1024){
        DWORD length=static_cast<DWORD>(end-start),bytes=0;
        if(onePass){
            bytes=length/4*3+3;jpeg.resize(bytes);
            if(CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,jpeg.data(),&bytes,nullptr,nullptr))jpeg.resize(bytes);
            else jpeg.clear();
        }else if(CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,nullptr,&bytes,nullptr,nullptr)&&bytes){
            jpeg.resize(bytes);
            if(!CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,jpeg.data(),&bytes,nullptr,nullptr))jpeg.clear();
            else jpeg.resize(bytes);
        }
    }
    return jpeg;
}
void Check(const char* name,bool ok){++(ok?passed:failed);if(!ok)std::fprintf(stderr,"FAIL %s\n",name);}
void Same(const std::wstring& json){Check("legacyExactBytes",Original(json.c_str())==quietshare::DecodeTabFrameData(json.c_str()));}
void CheckChunkBoundaries(){
    constexpr size_t chunk=16*1024;
    // Test the ABI directly too. WinCrypt fallback could hide a Rust rejection
    // of a valid block or accept a prefix when the padding is misplaced.
    auto probe=[](const std::wstring& encoded,const std::vector<unsigned char>& expected={}){
        const size_t capacity=encoded.size()/4*3;
        std::vector<unsigned char> guarded(capacity+2,0xa5);
        const auto count=quietshare_base64_decode_utf16(reinterpret_cast<const std::uint16_t*>(encoded.data()),
            encoded.size(),guarded.data()+1,capacity);
        Check("chunkAbiExactBytesOrRejection",count==expected.size()&&std::equal(expected.begin(),expected.end(),guarded.begin()+1));
        Check("chunkAbiOutputGuards",guarded.front()==0xa5&&guarded.back()==0xa5);
        Same(L"{\"data\":\""+encoded+L"\"}");
    };
    for(size_t boundary:{chunk,2*chunk}){
        for(size_t length:{boundary-4,boundary,boundary+4})for(size_t padding=0;padding<=2;++padding){
            std::vector<unsigned char> bytes(length/4*3-padding);
            for(size_t i=0;i<bytes.size();++i)bytes[i]=static_cast<unsigned char>(i*31+i/257);
            const auto encoded=Encode(bytes);
            Check("chunkFixtureLength",encoded.size()==length);
            if(encoded.size()==length)probe(encoded,bytes);
        }
        const std::wstring prefix(boundary-4,L'A');
        for(const auto* end:{L"Zg==",L"Zm8="})probe(prefix+end+L"Zm9v");
        for(const auto* tail:{L"\u0141AAA",L"Zh==",L"Zm9=",L"\r\n  Zm9v"})probe(prefix+L"AAAA"+tail);
    }
}
volatile std::size_t consumed=0;
struct Times{std::vector<double> old,one,rust;};
template<class F> double Run(F function,int count){
    const auto begin=std::chrono::steady_clock::now();
    for(int i=0;i<count;++i)consumed+=function().size();
    return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count()/count;
}
double Median(std::vector<double> values){std::sort(values.begin(),values.end());return values[values.size()/2];}
}
int main(){
    Check("nullJsonRejected",quietshare::DecodeTabFrameData(nullptr).empty());
    CheckChunkBoundaries();
    for(size_t length=0;length<=257;++length){
        std::vector<unsigned char> bytes(length);for(auto& b:bytes)b=static_cast<unsigned char>(Random()>>24);
        const auto encoded=Encode(bytes);const std::wstring json=L"{\"data\":\""+encoded+L"\"}";
        Check("generatedBinaryExactBytes",quietshare::DecodeTabFrameData(json.c_str())==bytes);
        Same(json);Same(L"ignored \"data\" :  \""+encoded+L"\" ignored");
        if(!encoded.empty()){Same(L"{\"data\":\" \r\n"+encoded+L"\t\"}");Same(L"{\"data\":\""+encoded+L"garbage\"}");}
    }
    for(const auto* value:{L"",L"{}",L"data",L"\"data\"",L"\"data\":",L"\"data\":\"",L"{\"data\":\"\"}",
        L"{\"data\":\"Zg\"}",L"{\"data\":\"Zg=\"}",L"{\"data\":\"Zh==\"}",L"{\"data\":\"Zm9=\"}",
        L"{\"data\":\"Zg====junk\"}",L"{\"data\":\"____\"}",L"{\"data\":\"éAAA\"}",
        L"{\"data\":null,\"next\":\"Zm9v\"}",L"{\"data\":\"====\"}",L"{\"data\":\"Zm9v\\n\"}",
        L"{\"data\":\"Zg==\",\"data\":\"Zm9v\"}",L"{\"data\":\"A\"}"})Same(value);
    const wchar_t alphabet[]=L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/= \t\r\n%?_-";
    for(unsigned test=0;test<1500;++test){
        const unsigned length=Random()%160;std::wstring encoded;
        for(unsigned i=0;i<length;++i)encoded+=test%13?alphabet[Random()%(sizeof(alphabet)/sizeof(*alphabet)-1)]:wchar_t(Random()&65535);
        Same(L"{\"data\":\""+encoded+L"\"}");
    }
    std::wstring bounded(12*1024*1024,L'A');
    Same(L"{\"data\":\""+bounded+L"\"}");
    Check("maximumDecodedTransportSize",quietshare::DecodeTabFrameData((L"{\"data\":\""+bounded+L"\"}").c_str()).size()==9*1024*1024);
    bounded+=L"AAAA";Same(L"{\"data\":\""+bounded+L"\"}");
    const std::uint16_t source[]={L'Z',L'g',L'=',L'='};unsigned char output[8]={17,17,17,17,17,17,17,17};
    Check("nullSource",quietshare_base64_decode_utf16(nullptr,4,output+1,3)==0);
    Check("nullOutput",quietshare_base64_decode_utf16(source,4,nullptr,3)==0);
    Check("shortCapacity",quietshare_base64_decode_utf16(source,4,output+1,2)==0);
    Check("longInput",quietshare_base64_decode_utf16(source,12*1024*1024+4,output+1,3)==0);
    Check("unalignedSource",quietshare_base64_decode_utf16(reinterpret_cast<const std::uint16_t*>(reinterpret_cast<const unsigned char*>(source)+1),4,output+1,3)==0);
    Check("overlapRejected",quietshare_base64_decode_utf16(source,4,reinterpret_cast<unsigned char*>(const_cast<std::uint16_t*>(source)),3)==0);
    Check("oneByteOutput",quietshare_base64_decode_utf16(source,4,output+1,3)==1&&output[1]=='f');
    Check("guardBytes",output[0]==17&&output[4]==17&&output[7]==17);
    std::printf("{\"method\":\"Exact legacy Windows UTF-16 CDP decoder parity; C ABI and caller allocations included; alternate order; seven rounds\",\"benchmarks\":[");
    bool first=true;
    for(const size_t size:{size_t(128),size_t(139554),size_t(1247912),size_t(4985532)}){
        std::vector<unsigned char> bytes(size);for(auto& b:bytes)b=static_cast<unsigned char>(Random()>>24);
        const auto json=L"{\"data\":\""+Encode(bytes)+L"\"}";Same(json);
        Check("benchmarkInputRoundtrip",Original(json.c_str())==bytes&&quietshare::DecodeTabFrameData(json.c_str())==bytes);
        const int count=size>2000000?5:size>100000?12:1000;Times times;
        for(int round=0;round<7;++round){
            auto old=[&]{return Original(json.c_str());};auto one=[&]{return Original(json.c_str(),true);};auto rust=[&]{return quietshare::DecodeTabFrameData(json.c_str());};
            if(round%2){times.rust.push_back(Run(rust,count));times.one.push_back(Run(one,count));times.old.push_back(Run(old,count));}
            else{times.old.push_back(Run(old,count));times.one.push_back(Run(one,count));times.rust.push_back(Run(rust,count));}
        }
        const auto old=Median(times.old),one=Median(times.one),rust=Median(times.rust);
        std::printf("%s{\"decodedBytes\":%zu,\"legacyMs\":%.6f,\"onePassWindowsMs\":%.6f,\"rustBridgeMs\":%.6f,\"legacySpeedup\":%.3f,\"onePassSpeedup\":%.3f}",first?"":",\n",size,old,one,rust,old/rust,one/rust);first=false;
    }
    std::printf("\n],\"passed\":%u,\"failed\":%u}\n",passed,failed);return failed?1:0;
}
