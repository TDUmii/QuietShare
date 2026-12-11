#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdint>
#include <memory>
#include <string>

namespace quietshare {
enum class UpdateState { Idle, Checking, Current, Available, Downloading, Ready, Error };
struct UpdateRelease {
    std::wstring version, url, sha256;
    uint64_t bytes = 0;
};
struct UpdateSnapshot {
    UpdateState state = UpdateState::Idle;
    std::wstring version, error, installerPath;
    uint64_t downloaded = 0, total = 0;
};
// Strict stable versions only. Preview builds never replace a stable release.
bool IsNewerUpdateVersion(const std::wstring& candidate, const std::wstring& current);
bool ParseUpdateRelease(const std::string& json, UpdateRelease& release, std::wstring& error);
std::wstring UpdateFileSha256(const std::wstring& path);

class Updater {
public:
    // An empty current version uses the running build's Version.h value.
    explicit Updater(const std::wstring& currentVersion = L"");
    ~Updater();
    Updater(const Updater&) = delete;
    Updater& operator=(const Updater&) = delete;
    bool Check(HWND window, UINT notification);
    bool Download(HWND window, UINT notification);
    UpdateSnapshot Snapshot() const;
    // Call after the normal unsaved-document/recording exit checks succeed.
    // On success the caller closes QuietShare; setup waits for that process.
    bool LaunchInstaller(bool english, std::wstring& error);
    void Shutdown();
private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};
}
