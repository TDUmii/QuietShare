#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#include <cstddef>
#include <cstdint>
#include <cwchar>
#include <vector>

extern "C" std::size_t quietshare_base64_decode_utf16(
    const std::uint16_t* input,std::size_t length,unsigned char* output,std::size_t capacity);

namespace quietshare {
inline std::vector<unsigned char> DecodeTabFrameData(const wchar_t* json)
{
    std::vector<unsigned char> jpeg;
    if(!json)return jpeg;
    // Preserve the existing flat CDP data-field extraction and 12 MiB ceiling.
    const wchar_t* field=wcsstr(json,L"\"data\"");
    const wchar_t* colon=field?wcschr(field+6,L':'):nullptr;
    const wchar_t* start=colon?wcschr(colon+1,L'"'):nullptr;
    const wchar_t* end=start?wcschr(++start,L'"'):nullptr;
    if(!end||end<=start||end-start>12*1024*1024)return jpeg;
    const DWORD length=static_cast<DWORD>(end-start);
    jpeg.resize(static_cast<std::size_t>(length/4)*3+3);
    static_assert(sizeof(wchar_t)==sizeof(std::uint16_t),"CDP uses Windows UTF-16");
    const auto decoded=quietshare_base64_decode_utf16(
        reinterpret_cast<const std::uint16_t*>(start),length,jpeg.data(),jpeg.size());
    if(decoded&&decoded<=jpeg.size()){
        jpeg.resize(decoded);return jpeg;
    }
    // WinCrypt accepts some noncanonical input. Keep that behavior outside the
    // normal, padded base64 emitted by CDP, including malformed/error responses.
    DWORD bytes=0;
    if(CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,nullptr,&bytes,nullptr,nullptr)&&bytes){
        jpeg.resize(bytes);
        if(CryptStringToBinaryW(start,length,CRYPT_STRING_BASE64,jpeg.data(),&bytes,nullptr,nullptr)){
            jpeg.resize(bytes);return jpeg;
        }
    }
    jpeg.clear();return jpeg;
}
}
