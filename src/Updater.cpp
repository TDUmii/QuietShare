#include "Updater.h"
#include "Version.h"
#include <winhttp.h>
#include <wincrypt.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <functional>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

namespace quietshare {
namespace {
constexpr uint64_t kMaxSetupBytes = 512ULL * 1024 * 1024;
bool Version(const std::wstring& text, std::array<unsigned,3>& parts) {
    size_t at = !text.empty() && text[0] == L'v' ? 1 : 0;
    for (size_t i = 0; i < parts.size(); ++i) {
        const auto start = at; unsigned value = 0;
        while (at < text.size() && text[at] >= L'0' && text[at] <= L'9') {
            if (value > 100000000) return false;
            value = value * 10 + unsigned(text[at++] - L'0');
        }
        if (at == start || (at - start > 1 && text[start] == L'0')) return false;
        parts[i] = value;
        if (i < 2 && (at >= text.size() || text[at++] != L'.')) return false;
    }
    return at == text.size();
}
std::wstring Wide(const std::string& s) { return std::wstring(s.begin(),s.end()); }
struct Json {
    enum Kind { Null, Boolean, String, Number, Object, Array } kind = Null;
    std::string text;
    std::map<std::string,Json> object;
    std::vector<Json> array;
    const Json* Get(const char* name) const {
        const auto it = object.find(name); return it == object.end() ? nullptr : &it->second;
    }
};
// GitHub metadata is bounded to 1 MiB; no dependency or regex parsing of nested JSON.
class JsonReader {
    const std::string& s; size_t p = 0;
    void Space() { while (p < s.size() && (s[p]==' '||s[p]=='\r'||s[p]=='\n'||s[p]=='\t')) ++p; }
    bool Take(char c) { Space(); if(p<s.size()&&s[p]==c){++p;return true;}return false; }
    bool Hex(unsigned& c) {
        c=0; for(int i=0;i<4;++i){if(p>=s.size())return false;const char x=s[p++];
            if(x>='0'&&x<='9')c=c*16+x-'0';else if(x>='a'&&x<='f')c=c*16+x-'a'+10;
            else if(x>='A'&&x<='F')c=c*16+x-'A'+10;else return false;}return true;
    }
    bool String(std::string& out) {
        if(!Take('"'))return false;
        while(p<s.size()) { unsigned char c=s[p++]; if(c=='"')return true; if(c<32)return false;
            if(c!='\\'){out+=char(c);continue;} if(p==s.size())return false;c=s[p++];
            if(c=='"'||c=='\\'||c=='/')out+=char(c);
            else if(c=='b')out+='\b';else if(c=='f')out+='\f';else if(c=='n')out+='\n';else if(c=='r')out+='\r';else if(c=='t')out+='\t';
            else if(c=='u'){unsigned code=0;if(!Hex(code))return false;
                if(code>=0xd800&&code<=0xdbff){if(p+2>s.size()||s[p++]!='\\'||s[p++]!='u')return false;unsigned low=0;
                    if(!Hex(low)||low<0xdc00||low>0xdfff)return false;code=0x10000+((code-0xd800)<<10)+(low-0xdc00);}
                else if(code>=0xdc00&&code<=0xdfff)return false;
                if(code<0x80)out+=char(code);else if(code<0x800){out+=char(0xc0|(code>>6));out+=char(0x80|(code&63));}
                else if(code<0x10000){out+=char(0xe0|(code>>12));out+=char(0x80|((code>>6)&63));out+=char(0x80|(code&63));}
                else{out+=char(0xf0|(code>>18));out+=char(0x80|((code>>12)&63));out+=char(0x80|((code>>6)&63));out+=char(0x80|(code&63));}}
            else return false;
        }return false;
    }
    bool Value(Json& out,unsigned depth) {
        Space();if(p>=s.size()||depth>32)return false;
        if(s[p]=='{'){++p;out.kind=Json::Object;if(Take('}'))return true;
            do{std::string key;Json child;if(!String(key)||!Take(':')||!Value(child,depth+1)||!out.object.emplace(key,std::move(child)).second)return false;
                if(Take('}'))return true;}while(Take(','));return false;}
        if(s[p]=='['){++p;out.kind=Json::Array;if(Take(']'))return true;
            do{Json child;if(!Value(child,depth+1))return false;out.array.push_back(std::move(child));if(Take(']'))return true;}while(Take(','));return false;}
        if(s[p]=='"'){out.kind=Json::String;return String(out.text);}
        for(const char* literal:{"true","false","null"}){const std::string t(literal);if(s.compare(p,t.size(),t)==0){p+=t.size();out.kind=t=="null"?Json::Null:Json::Boolean;out.text=t;return true;}}
        const size_t start=p;if(s[p]=='-')++p;if(p>=s.size())return false;
        if(s[p]=='0')++p;else{if(s[p]<'1'||s[p]>'9')return false;while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p;}
        if(p<s.size()&&s[p]=='.'){++p;const auto d=p;while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p;if(p==d)return false;}
        if(p<s.size()&&(s[p]=='e'||s[p]=='E')){++p;if(p<s.size()&&(s[p]=='+'||s[p]=='-'))++p;const auto d=p;while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p;if(p==d)return false;}
        out.kind=Json::Number;out.text=s.substr(start,p-start);return true;
    }
public:
    explicit JsonReader(const std::string& value):s(value){}
    bool Read(Json& out){return s.size()<=1024*1024&&Value(out,0)&&(Space(),p==s.size());}
};
bool Text(const Json* j, std::string& out) { if(!j||j->kind!=Json::String)return false;out=j->text;return true; }
bool False(const Json* j){return j&&j->kind==Json::Boolean&&j->text=="false";}
bool Size(const Json* j,uint64_t& out) {
    if(!j||j->kind!=Json::Number||j->text.empty())return false;out=0;
    for(char c:j->text){if(c<'0'||c>'9'||out>kMaxSetupBytes/10)return false;out=out*10+unsigned(c-'0');}
    return out>0&&out<=kMaxSetupBytes;
}
std::wstring HexDigest(HCRYPTHASH hash) {
    BYTE digest[32]{};DWORD n=sizeof(digest);if(!CryptGetHashParam(hash,HP_HASHVAL,digest,&n,0)||n!=32)return L"";
    constexpr wchar_t digits[]=L"0123456789abcdef";std::wstring out;
    for(BYTE b:digest){out+=digits[b>>4];out+=digits[b&15];}return out;
}
struct Internet {
    HINTERNET h=nullptr;
    explicit Internet(HINTERNET v=nullptr):h(v){}
    ~Internet(){if(h)WinHttpCloseHandle(h);}
    Internet(const Internet&)=delete;Internet& operator=(const Internet&)=delete;
};
std::wstring NetworkError(const wchar_t* operation,DWORD code=GetLastError()) {
    return std::wstring(operation)+L" (Windows "+std::to_wstring(code)+L").";
}
bool HttpGet(const std::wstring& url,uint64_t limit,const std::atomic<bool>& cancel,
             const std::function<bool(const BYTE*,DWORD)>& accept,std::wstring& error) {
    URL_COMPONENTS parts{};parts.dwStructSize=sizeof(parts);parts.dwHostNameLength=DWORD(-1);parts.dwUrlPathLength=DWORD(-1);parts.dwExtraInfoLength=DWORD(-1);
    if(!WinHttpCrackUrl(url.c_str(),0,0,&parts)||parts.nScheme!=INTERNET_SCHEME_HTTPS||parts.nPort!=443){error=L"Invalid HTTPS update address.";return false;}
    const std::wstring host(parts.lpszHostName,parts.dwHostNameLength),path=std::wstring(parts.lpszUrlPath,parts.dwUrlPathLength)+std::wstring(parts.lpszExtraInfo,parts.dwExtraInfoLength);
    Internet session(WinHttpOpen(L"QuietShare/" QUIETSHARE_VERSION_WIDE,WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0));
    if(!session.h){error=NetworkError(L"Cannot open update connection");return false;}
    WinHttpSetTimeouts(session.h,10000,10000,15000,15000);
    Internet connection(WinHttpConnect(session.h,host.c_str(),443,0));
    Internet request(connection.h?WinHttpOpenRequest(connection.h,L"GET",path.c_str(),nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE):nullptr);
    if(!request.h){error=NetworkError(L"Cannot create update request");return false;}
    DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
    if(!WinHttpSetOption(request.h,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy))){error=NetworkError(L"Cannot secure update redirects");return false;}
    const wchar_t* headers=L"Accept: application/vnd.github+json\r\nX-GitHub-Api-Version: 2022-11-28\r\n";
    if(cancel||!WinHttpSendRequest(request.h,headers,DWORD(-1),WINHTTP_NO_REQUEST_DATA,0,0,0)||!WinHttpReceiveResponse(request.h,nullptr)){error=NetworkError(L"Cannot reach update service");return false;}
    DWORD status=0,n=sizeof(status);
    if(!WinHttpQueryHeaders(request.h,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,&status,&n,WINHTTP_NO_HEADER_INDEX)||status!=200){error=L"Update service returned HTTP "+std::to_wstring(status)+L".";return false;}
    BYTE buffer[65536];uint64_t total=0;const auto deadline=std::chrono::steady_clock::now()+std::chrono::minutes(10);
    while(!cancel&&std::chrono::steady_clock::now()<deadline){DWORD read=0;
        if(!WinHttpReadData(request.h,buffer,sizeof(buffer),&read)){error=NetworkError(L"Update transfer failed");return false;}
        if(!read)return true;if(read>limit-total){error=L"Update transfer exceeds its expected size.";return false;}total+=read;
        if(!accept(buffer,read)){if(error.empty())error=L"Cannot save update data.";return false;}
    }error=L"Update cancelled or timed out.";return false;
}
std::wstring Quote(const std::wstring& s){std::wstring out=L"\"";size_t slashes=0;for(wchar_t c:s){if(c==L'\\'){++slashes;continue;}out.append(c==L'"'?slashes*2+1:slashes,L'\\');slashes=0;out+=c;}out.append(slashes*2,L'\\');return out+L"\"";}
}

bool IsNewerUpdateVersion(const std::wstring& candidate,const std::wstring& current) {
    std::array<unsigned,3> a{},b{};return Version(candidate,a)&&Version(current,b)&&a>b;
}
bool ParseUpdateRelease(const std::string& json,UpdateRelease& release,std::wstring& error) {
    release={};error.clear();Json root;std::string tag;
    if(!JsonReader(json).Read(root)||root.kind!=Json::Object||!Text(root.Get("tag_name"),tag)||!False(root.Get("draft"))||!False(root.Get("prerelease"))){error=L"Invalid stable release metadata.";return false;}
    std::array<unsigned,3> version{};if(!Version(Wide(tag),version)){error=L"Invalid update version.";return false;}
    const auto* assets=root.Get("assets");if(!assets||assets->kind!=Json::Array){error=L"Update has no downloadable assets.";return false;}
    bool found=false;UpdateRelease selected;
    for(const auto& asset:assets->array){std::string name;if(asset.kind!=Json::Object||!Text(asset.Get("name"),name))continue;if(name!="QuietShare-Setup.exe")continue;
        std::string url,digest;uint64_t bytes=0;const std::string expected="https://github.com/TDUmii/QuietShare/releases/download/"+tag+"/QuietShare-Setup.exe";
        if(found||!Text(asset.Get("browser_download_url"),url)||url!=expected||!Text(asset.Get("digest"),digest)||digest.size()!=71||digest.compare(0,7,"sha256:")||!Size(asset.Get("size"),bytes)){
            error=L"Update installer metadata or SHA-256 is missing or invalid.";return false;}
        for(size_t i=7;i<digest.size();++i)if(!std::isxdigit(static_cast<unsigned char>(digest[i]))){error=L"Invalid installer SHA-256.";return false;}
        std::transform(digest.begin(),digest.end(),digest.begin(),[](unsigned char c){return char(std::tolower(c));});
        selected={Wide(tag[0]=='v'?tag.substr(1):tag),Wide(url),Wide(digest.substr(7)),bytes};found=true;
    }
    if(!found)error=L"This release does not contain a verified Windows installer.";else release=std::move(selected);return found;
}
std::wstring UpdateFileSha256(const std::wstring& path) {
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return L"";HCRYPTPROV provider=0;HCRYPTHASH hash=0;std::wstring result;
    if(CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)&&CryptCreateHash(provider,CALG_SHA_256,0,0,&hash)){
        BYTE buffer[65536];DWORD n=0;bool ok=true;for(;;){if(!ReadFile(file,buffer,sizeof(buffer),&n,nullptr)){ok=false;break;}if(!n)break;if(!CryptHashData(hash,buffer,n,0)){ok=false;break;}}
        if(ok)result=HexDigest(hash);
    }if(hash)CryptDestroyHash(hash);if(provider)CryptReleaseContext(provider,0);CloseHandle(file);return result;
}

struct Updater::Impl {
    mutable std::mutex mutex;
    UpdateSnapshot snapshot;
    UpdateRelease release;
    std::wstring currentVersion;
    std::atomic<bool> cancel{false};
    HWND window=nullptr;UINT notification=0;
    bool launched=false;
    ~Impl(){if(!launched&&!snapshot.installerPath.empty())DeleteFileW(snapshot.installerPath.c_str());}
    void Notify(){if(window&&!cancel)PostMessageW(window,notification,0,0);}
    void Fail(const std::wstring& error){std::lock_guard<std::mutex> lock(mutex);snapshot.state=UpdateState::Error;snapshot.error=error;Notify();}
};
Updater::Updater(const std::wstring& currentVersion):impl_(std::make_shared<Impl>()){impl_->currentVersion=currentVersion.empty()?QUIETSHARE_VERSION_WIDE:currentVersion;}
Updater::~Updater(){Shutdown();}
UpdateSnapshot Updater::Snapshot() const {std::lock_guard<std::mutex> lock(impl_->mutex);return impl_->snapshot;}
void Updater::Shutdown(){std::lock_guard<std::mutex> lock(impl_->mutex);impl_->cancel=true;impl_->window=nullptr;}
bool Updater::Check(HWND window,UINT notification) {
    const auto data=impl_;{std::lock_guard<std::mutex> lock(data->mutex);
        if(data->cancel||data->snapshot.state==UpdateState::Checking||data->snapshot.state==UpdateState::Downloading||data->launched)return false;
        if(!data->snapshot.installerPath.empty())DeleteFileW(data->snapshot.installerPath.c_str());
        data->window=window;data->notification=notification;data->snapshot={};data->release={};data->snapshot.state=UpdateState::Checking;data->Notify();}
    try{std::thread([data]{try{
        std::string json;std::wstring error;UpdateRelease release;
        if(!HttpGet(L"https://api.github.com/repos/TDUmii/QuietShare/releases/latest",1024*1024,data->cancel,[&](const BYTE* bytes,DWORD n){json.append(reinterpret_cast<const char*>(bytes),n);return true;},error)||!ParseUpdateRelease(json,release,error)){data->Fail(error);return;}
        std::lock_guard<std::mutex> lock(data->mutex);data->release=release;data->snapshot.version=release.version;data->snapshot.total=release.bytes;
        data->snapshot.state=IsNewerUpdateVersion(release.version,data->currentVersion)?UpdateState::Available:UpdateState::Current;data->Notify();
    }catch(...){data->Fail(L"Cannot process the update response.");}}).detach();}
    catch(...){data->Fail(L"Cannot start the update check.");return false;}return true;
}
bool Updater::Download(HWND window,UINT notification) {
    const auto data=impl_;UpdateRelease release;{std::lock_guard<std::mutex> lock(data->mutex);
        if(data->cancel||(data->snapshot.state!=UpdateState::Available&&data->snapshot.state!=UpdateState::Error)||data->release.url.empty()||!IsNewerUpdateVersion(data->release.version,data->currentVersion)||data->launched)return false;
        release=data->release;data->window=window;data->notification=notification;data->snapshot.state=UpdateState::Downloading;data->snapshot.error.clear();data->snapshot.downloaded=0;data->Notify();}
    try{std::thread([data,release]{std::wstring path;HANDLE file=INVALID_HANDLE_VALUE;try{
        wchar_t folder[32768]{},temporary[MAX_PATH]{};const DWORD n=GetTempPathW(32768,folder);
        if(!n||n>=32768||!GetTempFileNameW(folder,L"QSU",0,temporary)){data->Fail(L"Cannot create an update staging file.");return;}
        path=std::wstring(temporary)+L".exe";file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);DeleteFileW(temporary);
        if(file==INVALID_HANDLE_VALUE){data->Fail(L"Cannot create the update installer file.");return;}
        auto lastNotification=std::chrono::steady_clock::now();
        std::wstring error;bool ok=HttpGet(release.url,release.bytes,data->cancel,[&](const BYTE* bytes,DWORD count){DWORD written=0;
            if(!WriteFile(file,bytes,count,&written,nullptr)||written!=count)return false;
            std::lock_guard<std::mutex> lock(data->mutex);data->snapshot.downloaded+=count;
            const auto now=std::chrono::steady_clock::now();
            if(now-lastNotification>=std::chrono::milliseconds(200)||data->snapshot.downloaded==release.bytes){lastNotification=now;data->Notify();}return true;},error);
        if(ok&&!FlushFileBuffers(file)){ok=false;error=L"Cannot finish saving the update installer.";}CloseHandle(file);file=INVALID_HANDLE_VALUE;
        uint64_t bytes=0;{std::lock_guard<std::mutex> lock(data->mutex);bytes=data->snapshot.downloaded;}
        if(ok&&(bytes!=release.bytes||UpdateFileSha256(path)!=release.sha256)){ok=false;error=L"Installer size or SHA-256 verification failed. Please try again.";}
        if(!ok||data->cancel){DeleteFileW(path.c_str());data->Fail(error.empty()?L"Update cancelled.":error);return;}
        std::lock_guard<std::mutex> lock(data->mutex);data->snapshot.installerPath=path;data->snapshot.state=UpdateState::Ready;data->Notify();
    }catch(...){if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);if(!path.empty())DeleteFileW(path.c_str());data->Fail(L"Cannot download the update installer.");}}).detach();}
    catch(...){data->Fail(L"Cannot start the update download.");return false;}return true;
}
bool Updater::LaunchInstaller(bool english,std::wstring& error) {
    std::lock_guard<std::mutex> lock(impl_->mutex);error.clear();
    if(impl_->snapshot.state!=UpdateState::Ready||impl_->cancel||impl_->launched){error=L"The verified update installer is not ready.";return false;}
    const auto& path=impl_->snapshot.installerPath;
    // Keep the verified image read-locked through CreateProcess to prevent replacement.
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE||UpdateFileSha256(path)!=impl_->release.sha256){if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);error=L"The update installer changed after verification. Please download it again.";return false;}
    wchar_t module[32768]{};const DWORD n=GetModuleFileNameW(nullptr,module,32768);std::wstring directory(module,n);
    const auto slash=directory.find_last_of(L"\\/");if(!n||n>=32768||slash==std::wstring::npos){CloseHandle(file);error=L"Cannot find QuietShare's current application folder.";return false;}directory.resize(slash);
    std::wstring command=Quote(path)+L" --update --install-path "+Quote(directory)+L" --wait-pid "+std::to_wstring(GetCurrentProcessId())+(english?L" --english":L"");
    STARTUPINFOW start{};start.cb=sizeof(start);PROCESS_INFORMATION child{};
    const BOOL ok=CreateProcessW(path.c_str(),command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&start,&child);const DWORD code=GetLastError();CloseHandle(file);
    if(!ok){error=NetworkError(L"Cannot launch the update installer",code);return false;}
    CloseHandle(child.hThread);CloseHandle(child.hProcess);impl_->launched=true;return true;
}
}
