#include "../src/Updater.h"
#include <cstdio>
#include <thread>
#include <chrono>

using namespace quietshare;
namespace {
std::string Release(const std::string& changes="") {
    return "{\"tag_name\":\"v0.26.0\",\"draft\":false,\"prerelease\":false,\"body\":\"A \\uD83D\\uDE80 release\",\"assets\":[{\"name\":\"QuietShare-Setup.exe\",\"size\":14027264,\"digest\":\"sha256:bef309c8e5313cf1c7c99711abb528ea34b8aa96665898e0f641206396790037\",\"browser_download_url\":\"https://github.com/TDUmii/QuietShare/releases/download/v0.26.0/QuietShare-Setup.exe\"}]"+changes+"}";
}
std::string Replace(std::string value,const std::string& old,const std::string& replacement) {
    const auto at=value.find(old);if(at!=std::string::npos)value.replace(at,old.size(),replacement);return value;
}
}
int wmain(int argc,wchar_t** argv) {
    unsigned passed=0,failed=0;bool first=true;std::puts("{\"checks\":[");
    auto check=[&](const char* name,bool ok){std::printf("%s{\"name\":\"%s\",\"passed\":%s}",first?"":",\n",name,ok?"true":"false");first=false;ok?++passed:++failed;};
    check("newerMinor",IsNewerUpdateVersion(L"0.26.0",L"0.25.0"));
    check("newerPatch",IsNewerUpdateVersion(L"v0.25.1",L"0.25.0"));
    check("numericComparison",IsNewerUpdateVersion(L"0.100.0",L"0.99.9"));
    check("sameVersionIgnored",!IsNewerUpdateVersion(L"v0.25.0",L"0.25.0"));
    check("downgradeIgnored",!IsNewerUpdateVersion(L"0.24.0",L"0.25.0"));
    check("previewIgnored",!IsNewerUpdateVersion(L"0.26.0-beta.1",L"0.25.0"));
    check("missingPartIgnored",!IsNewerUpdateVersion(L"0.26",L"0.25.0"));
    check("leadingZeroIgnored",!IsNewerUpdateVersion(L"0.026.0",L"0.25.0"));
    check("overflowIgnored",!IsNewerUpdateVersion(L"9999999999999999999.0.0",L"0.25.0"));
    check("invalidCurrentIgnored",!IsNewerUpdateVersion(L"0.26.0",L"unknown"));
    UpdateRelease release;std::wstring error;
    check("officialStableInstallerAccepted",ParseUpdateRelease(Release(),release,error)&&release.version==L"0.26.0"&&release.bytes==14027264&&release.sha256.size()==64&&error.empty());
    auto reject=[&](const char* name,const std::string& json){check(name,!ParseUpdateRelease(json,release,error)&&!error.empty()&&release.url.empty());};
    reject("malformedJson",Release().substr(0,50));
    reject("duplicateKeys",Release(",\"tag_name\":\"v9.0.0\""));
    reject("trailingGarbage",Release()+" bad");
    reject("draftRejected",Replace(Release(),"\"draft\":false","\"draft\":true"));
    reject("prereleaseRejected",Replace(Release(),"\"prerelease\":false","\"prerelease\":true"));
    reject("missingBooleanRejected",Replace(Release(),"\"draft\":false,",""));
    reject("versionSuffixRejected",Replace(Release(),"v0.26.0","v0.26.0-rc.1"));
    reject("foreignRepositoryRejected",Replace(Release(),"github.com/TDUmii/QuietShare/","github.com/attacker/QuietShare/"));
    reject("httpRejected",Replace(Release(),"https://","http://"));
    reject("queryUrlRejected",Replace(Release(),"Setup.exe\"}]","Setup.exe?x=1\"}]"));
    reject("missingHashRejected",Replace(Release(),"\"digest\":\"sha256:bef309c8e5313cf1c7c99711abb528ea34b8aa96665898e0f641206396790037\",",""));
    reject("badHashRejected",Replace(Release(),"sha256:bef3","sha256:zzzz"));
    reject("zeroSizeRejected",Replace(Release(),"14027264","0"));
    reject("oversizeRejected",Replace(Release(),"14027264","536870913"));
    reject("negativeSizeRejected",Replace(Release(),"14027264","-1"));
    reject("fractionalSizeRejected",Replace(Release(),"14027264","123.5"));
    reject("wrongInstallerNameRejected",Replace(Release(),"\"name\":\"QuietShare-Setup.exe\"","\"name\":\"Other-Setup.exe\""));
    reject("nestedFakeAssetRejected","{\"tag_name\":\"v0.26.0\",\"draft\":false,\"prerelease\":false,\"assets\":[],\"body\":"+Release()+"}");
    reject("unpairedSurrogateRejected",Replace(Release(),"\\uD83D\\uDE80","\\uD83D"));
    reject("metadataSizeBound",std::string(1024*1024+1,' '));
    const auto duplicate=Replace(Release(),"}]}","},"+Release().substr(Release().find("[{" )+1,Release().rfind("]")-Release().find("[{")-1)+"]}");
    reject("duplicateInstallerRejected",duplicate);
    wchar_t temp[MAX_PATH]{},path[MAX_PATH]{};GetTempPathW(MAX_PATH,temp);GetTempFileNameW(temp,L"QST",0,path);
    HANDLE file=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);DWORD n=0;const bool wrote=file!=INVALID_HANDLE_VALUE&&WriteFile(file,"abc",3,&n,nullptr)&&n==3;if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);
    check("sha256KnownVector",wrote&&UpdateFileSha256(path)==L"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    HANDLE write=CreateFileW(path,GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    check("verificationReadLockBlocksReplacement",file!=INVALID_HANDLE_VALUE&&write==INVALID_HANDLE_VALUE&&!UpdateFileSha256(path).empty());
    if(write!=INVALID_HANDLE_VALUE)CloseHandle(write);if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);DeleteFileW(path);
    check("missingFileHashEmpty",UpdateFileSha256(path).empty());
    Updater updater;
    check("startsIdle",updater.Snapshot().state==UpdateState::Idle);
    check("downloadNeedsAvailableRelease",!updater.Download(nullptr,WM_APP+400));
    check("installerNeedsVerifiedDownload",!updater.LaunchInstaller(false,error)&&!error.empty());
    if(argc>1&&std::wstring(argv[1])==L"--live"){
        check("liveCheckStarted",updater.Check(nullptr,WM_APP+400));
        check("parallelCheckRejected",!updater.Check(nullptr,WM_APP+400));
        const auto end=std::chrono::steady_clock::now()+std::chrono::seconds(50);
        while(updater.Snapshot().state==UpdateState::Checking&&std::chrono::steady_clock::now()<end)std::this_thread::sleep_for(std::chrono::milliseconds(50));
        const auto result=updater.Snapshot();
        check("liveGitHubMetadataVerified",(result.state==UpdateState::Current||result.state==UpdateState::Available)&&!result.version.empty()&&result.total>0);
        if(result.state==UpdateState::Error)std::fwprintf(stderr,L"Live update error: %ls\n",result.error.c_str());
        // Use the same production downloader, with an older installed-version fixture.
        Updater download(L"0.0.0");check("liveOlderVersionCheckStarted",download.Check(nullptr,WM_APP+400));
        auto wait=[&](UpdateState busy,unsigned seconds){const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(seconds);
            while(download.Snapshot().state==busy&&std::chrono::steady_clock::now()<until)std::this_thread::sleep_for(std::chrono::milliseconds(50));};
        wait(UpdateState::Checking,50);check("liveDownloadAvailable",download.Snapshot().state==UpdateState::Available);
        check("liveDirectDownloadStarted",download.Download(nullptr,WM_APP+400));wait(UpdateState::Downloading,60);
        const auto installed=download.Snapshot();check("liveInstallerDownloadedAndVerified",installed.state==UpdateState::Ready&&installed.downloaded==installed.total&&installed.total>0&&!installed.installerPath.empty());
        check("liveDownloadedImageHasSha256",installed.state==UpdateState::Ready&&UpdateFileSha256(installed.installerPath).size()==64);
        if(installed.state==UpdateState::Error)std::fwprintf(stderr,L"Live download error: %ls\n",installed.error.c_str());
        download.Shutdown();
        const auto before=std::chrono::steady_clock::now();Updater cancel;cancel.Check(nullptr,WM_APP+400);cancel.Shutdown();
        check("shutdownDoesNotBlockOnNetwork",std::chrono::steady_clock::now()-before<std::chrono::seconds(1));
    }
    updater.Shutdown();check("shutdownRejectsWork",!updater.Check(nullptr,WM_APP+400)&&!updater.Download(nullptr,WM_APP+400));
    std::printf("\n],\"passed\":%u,\"failed\":%u}\n",passed,failed);return failed?1:0;
}
