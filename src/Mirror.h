#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <memory>
#include <functional>
#include <string>
#include <vector>
#include <utility>

namespace quietshare
{
inline constexpr UINT MirrorStoppedMessage = WM_APP + 27;
inline constexpr UINT MirrorFrameReadyMessage = WM_APP + 29;
struct MonitorInfo
{
    HMONITOR handle = nullptr;
    std::wstring stableId;
    std::wstring name;
    RECT bounds{};
    LUID adapter{};
    bool adapterKnown = false;
    bool primary = false;
    int displayNumber = 0; // Native \\.\DISPLAYn number, separate from the stable device ID.
};
// Stable handbook code for a fixed internal projection reason. No private data.
const char *ProjectionErrorCode(const char *reason);
std::vector<MonitorInfo> EnumerateMonitors();
std::pair<int,int> SelectMonitorPair(const std::vector<MonitorInfo>& monitors,
                                   const std::wstring& source,const std::wstring& destination);

// This classifier examines only synthetic canary pixels, never notes or files.
// It is shared by the real WGC preflight and positive/negative regression tests.
enum class CanaryResult { Ambiguous, MarkerPresent, MarkerExcluded };
CanaryResult ClassifyCanary(const unsigned char *bgra, int width, int height,
                           unsigned stride, COLORREF publicA, COLORREF publicB);

// All methods run on the owning UI thread. Tick runs before revealing a viewer
// and at TickIntervalMs while projecting. Window capture also wakes on new
// frames and pending FPS deadlines, including inside native modal UI loops.
// Status never includes private paths.
class MirrorController
{
public:
    MirrorController();
    ~MirrorController();
    MirrorController(const MirrorController &) = delete;
    MirrorController &operator=(const MirrorController &) = delete;
    bool Verify(HWND privateWindow, const std::wstring &sourceId,
                const std::function<bool(HWND)>& mountSurface = {});
    // A mounted surface probe freezes an existing same-source projection until
    // its positive/excluded controls and post-probe frame barrier both pass.
    // Any failed/cancelled probe still revokes and removes the public output.
    void SetResourceMode(int mode); // 0 Economy (15), 1 Balanced (30), 2 Performance (60).
    int ResourceMode() const;
    unsigned TargetFps() const;
    unsigned TickIntervalMs() const;
    // Only root-owned fixed-label monitor lists and the scoped fixed command
    // menu may bypass affinity checks. File-picker popup surfaces never do.
    void SetPublicPopups(const std::vector<HWND> &monitorLists);
    void SetPublicMenuOwner(HWND owner);
    bool IsVerified() const;
    void Invalidate();
    bool Start(const std::wstring &sourceId, const std::wstring &destinationId,
               bool capturePointer = true);
    bool StartWindow(const std::wstring &sourceId, const std::wstring &destinationId,
                     HWND window, bool capturePointer = true);
    bool StartFrames(const std::wstring &sourceId, const std::wstring &destinationId);
    // Physical cursor confinement is independent of the WGC pointer overlay.
    // Screen, window and tab shares use the verified control display.
    void SetKeepCursorOnSource(bool enabled);
    bool CursorHeldOnSource() const;
    // Submit only the current source's decoded BGRA pixels on the owner thread.
    bool SubmitFrame(const void *bgra, unsigned width, unsigned height, unsigned stride);
    void BlankFrame();
    void Stop();
    // Only an unexpected running-to-stopped transition posts a notice. A new
    // verification/start or explicit Stop invalidates any queued old notice.
    bool ConsumeStoppedNotice(unsigned serial);
    // A display notification alone is not a topology change. Validate the
    // current capture/privacy invariants before revoking a healthy session.
    bool HandleDisplayChange();
    // Optional local-only, overwritten last-failure record. Contains fixed
    // reason codes/timing only, never screen pixels, paths, URLs or device IDs.
    void SetDiagnosticPath(const std::wstring &path);
    std::wstring LastFailureDiagnostic() const;
    void Tick();
    void HandleFrameReady(unsigned serial);
    // Apply before Windows commits a move/resize. A running projection pins the
    // private control window to its verified source display, never the output.
    bool ConstrainPrivateWindowRect(RECT &proposed);
    void ConstrainPrivateWindowPosition(WINDOWPOS &proposed);
    bool Running() const;
    bool Busy() const;
    double Fps() const;
    HWND Projector() const;
    // Optional private child surface. Reuses the outgoing GPU frame at <=10 FPS.
    // No capture session, readback, screenshot or disk storage is created.
    void SetPreviewWindow(HWND child);
    bool PreviewHasFrame() const;
    size_t PreviewSurfaceBytes() const;
    std::wstring ErrorCode() const;
    std::wstring Recovery(bool english = false) const;
    // Brief feedback for a protected external source; no private window title.
    std::wstring WindowGuardStatus(bool english = false) const;
    std::wstring Status(bool english = false) const;
private:
    enum class Source { Monitor, Window, Frames };
    bool StartSource(const std::wstring &sourceId, const std::wstring &destinationId,
                     Source kind, HWND window, bool pointer);
#if defined(QUIETSHARE_MIRROR_REGRESSION)
    friend struct MirrorRegressionAccess;
#endif
    struct Impl;
    std::shared_ptr<Impl> impl;
};
} // namespace quietshare
