#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include "Privacy.h"
#include "Content.h"
#include "Documents.h"
#include "DocumentBar.h"
#include "Viewers.h"
#include "DocumentHost.h"
#include "Mirror.h"
#include "ToolMenu.h"
#include "Workspace.h"
#include "PresentationSets.h"
#include "ReadingTools.h"
#include "WorkspaceProfiles.h"
#include "FileIcons.h"
#include "LocalPicker.h"
#include "Browser.h"
#include "MeetingRecorder.h"
#include "MeetingTranscriber.h"
#include "MeetingSettings.h"
#include "MeetingTranscriptImport.h"
#include "MeetingNotebook.h"
#include "SpeechRuntime.h"
#include "CustomTheme.h"
#include "Version.h"
#include "Updater.h"
#include "DiagnosticHistory.h"
#include "Preferences.h"
#include <algorithm>
#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <richedit.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include <utility>
#include <wincrypt.h>
#include <uxtheme.h>
#include <gdiplus.h>

using namespace quietshare;
namespace
{
// QuietShare design tokens. Keep these values in one place so the native shell,
// owner-drawn controls and RichEdit surface stay visually consistent.
const COLORREF& BG=theme.bg;
const COLORREF& SIDEBAR=theme.sidebar;
const COLORREF& CARD=theme.card;
const COLORREF& ELEVATED=theme.elevated;
const COLORREF& HOVER=theme.hover;
const COLORREF& ACCENT=theme.accent;
const COLORREF& ACCENT_DARK=theme.selection;
const COLORREF& TEXT=theme.text;
const COLORREF& MUTED=theme.muted;
const COLORREF& DIVIDER=theme.border;
const COLORREF& GREEN=theme.green;
const COLORREF& AMBER=theme.amber;
const COLORREF& DISABLED=theme.disabled;
const COLORREF& PIN_BG=theme.pin;
const COLORREF& HOME_BG=theme.home;
const COLORREF& HOME_CARD=theme.homeCard;
const COLORREF& HOME_RAIL=theme.rail;
constexpr int MODE = 100, PLAY = 101, SMALLER = 102, LARGER = 103, SPEED = 104, MASK = 105, TOPMOST = 106,
              LANGUAGE = 107, RESET_ZOOM = 108, EDITOR = 110, NAV_SCRIPT = 120, NAV_READ = 121,
              NAV_HOME = 122, NAV_SETTINGS = 123, OPEN_FILE = 124, FOCUS = 125, OPEN_DROP = 126,
              HOME_SCRIPT = 127, HOME_SETTINGS = 128, VIEW_FILE = 129, OPEN_FOLDER = 131, OVERFLOW = 132,
              FIND = 133, FIND_NEXT = 134, FIND_PREV = 135, FIND_CLOSE = 136,
              PDF_PREV = 137, PDF_NEXT = 138, NAV_PRESENTATION = 139,
              VERIFY_PRIVACY = 140, MIRROR_START = 141, MIRROR_STOP = 142, POINTER = 143,
              RELOAD_FILE = 144, KEEP_FILE = 145, WRAP = 146, FIT_WIDTH = 147,
              CLOSE_TAB = 148, CLOSE_OTHERS = 149, CLOSE_FILES = 150, SHOW_TREE = 151,
              INCLUDE_IGNORED = 152, CLOSE_APPLICATION = 153, NAV_BROWSER=154, BROWSER_TOGGLE=155,
              WEB_BACK=156,WEB_FORWARD=157,WEB_RELOAD=158,WEB_CHATGPT=159,
              SOURCE_MONITOR = 160, DEST_MONITOR = 161, FIND_INPUT = 162, SIZE_INPUT = 163, WEB_ADDRESS=164,WEB_GO=165,WEB_GOOGLE=166,
              WEB_ZOOM_OUT=167,WEB_ZOOM_RESET=168,WEB_ZOOM_IN=169,
              LAYOUT_MENU=180,SHOW_ACTIVITY=181,SHOW_TABS=182,SHOW_TOOLBAR=183,SHOW_STATUS=184,RESET_LAYOUT=185,
              OPEN_DISPLAY_SETTINGS=186,SETTINGS_SCROLL=187,PIN_WINDOW=188,RESOURCE_MODE=189,
              WEB_NEW_TAB=190,HOME_VERSION=192,SETTINGS_APPEARANCE=200,SETTINGS_READING=201,
              SETTINGS_WORKSPACE=202,SETTINGS_PROJECTION=203,SETTINGS_KEYS=204,OPACITY_INPUT=205,
              TEXT_WEIGHT=206,RESET_PREFERENCES=207,MIRROR_ACTION=211,WEB_MENU=212,WEB_AUDIO=213,MEETING_RECORD=214,SHORTCUT_FIRST=220,
              SETTINGS_BROWSER=240,ICON_SIZE_INPUT=241,OPACITY_LESS=242,OPACITY_MORE=243,
              ICON_SMALLER=244,ICON_LARGER=245,BROWSER_MUTED=246,BROWSER_CAMERA=247,BROWSER_MICROPHONE=248,REMEMBER_SIZE=249,ALLOW_EDIT=250,SAVE_FILE=251,RECENT_CLEAR=252,RECENT_NEXT=253,RECENT_PREV=254,THEME_SELECT=255,RECENT_FIRST=400;
constexpr int TRANSCRIPTION_LANGUAGE=256,SCRIPT_TAB_LABELS=257,BROWSER_TAB_LABELS=258,
              MEETING_TRANSCRIBE=259,MEETING_PROVIDER=260,MEETING_OUTPUT=261,MEETING_DIRECTORY=262,
              MEETING_IMPORT=263,CUSTOM_BACKGROUND=264,CUSTOM_PANEL=265,CUSTOM_TEXT=266,CUSTOM_ACCENT=267,
              CUSTOM_RESET=268,TRANSCRIPTION_VI=270,TRANSCRIPTION_EN=271,
              PROVIDER_LOCAL=272,PROVIDER_TEAMS=273,PROVIDER_ZOOM=274,PROVIDER_MEET=275,
              OUTPUT_WAV=276,OUTPUT_TRANSCRIPT=277,PDF_PAGE=278,THEME_TOGGLE=279,
              QUICK_SWITCH=280,QUICK_INPUT=281,QUICK_LIST=282,QUICK_OPEN=283,QUICK_BACK=284,
              SET_LIBRARY=285,SET_NAME=286,SET_SAVE=287,SET_DELETE=288,REFRESH_DISPLAYS=289,
              PREVIEW_TOGGLE=290,PROJECTION_HELP=291,PROJECTION_STATUS=293,
              WORKSPACE_STATUS=294,PREVIEW_CANVAS=295,QUICK_LABEL=296,SET_LABEL=297;
constexpr int PDF_TOOLS=300,PDF_PAGES=301,PDF_GOTO_INPUT=302,PDF_GOTO=303,PDF_BOOKMARK=304,PDF_BOOKMARKS=305,
    CUE_TOGGLE=306,CUE_SYNC=307,CUE_PREV=308,CUE_NEXT=309,CUE_LINK=310,CUE_READER=311,CUE_LIST=312,
    NAV_MEETING=313,CUE_SMALLER=314,CUE_LARGER=315;
constexpr int MEETING_LIST=320,MEETING_EDITOR=321,MEETING_SPEAKER=322,MEETING_BEGIN=323,MEETING_END=324,
    MEETING_SAVE=325,MEETING_DECISION=326,MEETING_ACTION=327,MEETING_EXPORT=328,MEETING_CHECK=329,
    SPEECH_SETUP=330,SPEECH_MODEL=331,MEETING_STATUS=332,SPEAKER_LABEL=333,TIME_LABEL=334,
    MEETING_ADD=335,MEETING_DELETE=336,MEETING_CANCEL=337,MEETING_SEARCH=338,MEETING_FILTER=339,
    MEETING_VIEW_LIST=340,MEETING_VIEW_EDIT=341,MEETING_VIEW_META=342;
constexpr int SETTINGS_MEETING=345,SETTINGS_DATA=346,SETTINGS_CATEGORY=347,SETTINGS_ADVANCED=348,
    THEME_DARK=349,THEME_LIGHT=350,PROFILE_SELECT=360,PROFILE_SAVE=361,PROFILE_APPLY=362,
    DIAGNOSTICS_OPEN=370,DIAGNOSTICS_COPY=371,DIAGNOSTICS_BACK=372,DIAGNOSTICS_TEXT=373,BROWSER_DIAGNOSTICS=374,BROWSER_RETRY=375,BROWSER_ERROR=376,BROWSER_SLEEP=377,DIAGNOSTICS_EXPORT=378,DIAGNOSTICS_FOLDER=379,HOME_PREVIEW=380;
constexpr int SHARE_DISPLAY=381, SHARE_WINDOW=382, SHARE_TAB=383, SHARE_LIST=384,
              SHARE_CONFIRM=385, SHARE_CANCEL=386, SHARE_REFRESH=387, SHARE_HINT=388,
              SHARE_CURRENT_TAB=389;
constexpr int SOFTWARE_UPDATE=390, SOFTWARE_UPDATE_STATUS=391, KEEP_CURSOR_ON_SOURCE=392;
constexpr UINT UpdateChangedMessage=WM_APP+60;
constexpr UINT_PTR UPDATE_TIMER=10;
constexpr UINT UPDATE_INTERVAL=6*60*60*1000;
Updater softwareUpdater;
bool installUpdateOnClose=false,updateNoticeShown=false;
const int SettingsCategoryIds[]={SETTINGS_APPEARANCE,SETTINGS_READING,SETTINGS_WORKSPACE,SETTINGS_PROJECTION,SETTINGS_KEYS,SETTINGS_BROWSER,SETTINGS_MEETING,SETTINGS_DATA};
const int SettingsCategoryOrder[]={0,1,3,5,6,2,4,7};
const wchar_t* SettingsCategoryVi[]={L"Giao diện",L"Đọc & tệp",L"Bố cục",L"Trình chiếu",L"Phím tắt",L"Trình duyệt",L"Cuộc họp",L"Dữ liệu"};
const wchar_t* SettingsCategoryEn[]={L"Appearance",L"Reading & files",L"Workspace",L"Projection",L"Shortcuts",L"Browser",L"Meetings",L"Data"};
int SettingsCategoryIndex(int id){for(int i=0;i<8;++i)if(SettingsCategoryIds[i]==id)return i;return -1;}
bool SettingsSwitch(int id){for(int n:{REMEMBER_SIZE,ALLOW_EDIT,TOPMOST,SHOW_ACTIVITY,SHOW_TREE,SHOW_TABS,SHOW_TOOLBAR,SHOW_STATUS,INCLUDE_IGNORED,BROWSER_TOGGLE,POINTER,KEEP_CURSOR_ON_SOURCE,WRAP,BROWSER_MUTED,BROWSER_CAMERA,BROWSER_MICROPHONE,MEETING_TRANSCRIBE,SCRIPT_TAB_LABELS,BROWSER_TAB_LABELS,PREVIEW_TOGGLE})if(n==id)return true;return false;}
bool settingsAdvanced=false,settingsWide=false;
WorkspaceProfiles workspaceProfiles;
int selectedProfile=0;bool profilesUnavailable=false;
constexpr int NORMAL_SIDEBAR = 172, COMPACT_SIDEBAR = 48;
constexpr UINT_PTR PRIVACY_TIMER = 1, SCROLL_TIMER = 2, SAVE_TIMER = 3, QA_TIMER = 4, MEETING_TIMER = 6;
constexpr UINT_PTR BROWSER_UI_TIMER=9;
bool browserUiPending=false,browserUiNeedsLayout=false;
unsigned browserUiGeneration=0,browserUiLayouts=0,browserTitleRefreshes=0;
HINSTANCE instance;
HWND window, editor, underlay, tooltips, hoveredButton, imageViewer, settingsScroll, filePicker,
     findInput, sourceMonitor, destinationMonitor, sizeInput, homeVersion;
bool updatingSize=false;
DocumentId sizeInputDocument=0;
std::wstring pickerFolder;
RecentWorkspace recentWorkspace;
PresentationSets presentationSets;
ReadingTools readingTools;
bool readingUnavailable=false,readingDirty=false,pdfBookmarksOnly=false,cuesDirty=true,updatingCues=false;
HWND pdfPages=nullptr,pdfGoto=nullptr,cueList=nullptr,cueReader=nullptr;
RECT pdfRailRect{},cueRect{};
std::vector<ScriptSection> scriptSections;
int selectedCue=0,lastCuePage=-1;
std::wstring lastCuePath,shownCueText;
HWND quickInput=nullptr,quickList=nullptr,setName=nullptr,projectionPreview=nullptr;
struct QuickEntry {std::wstring title,detail;int kind=0;std::uint64_t id=0;};
std::vector<QuickEntry> quickEntries;
std::wstring workspaceNotice;
bool previewEnabled=true,setsUnavailable=false,recoveryVisible=false;
RECT previewBounds{},projectionStatusBounds{},projectionStepsBounds{};
size_t recentOffset=0;
int recentRows=3;
RECT homeRecentRect{},homeProtectionRect{};
int homeRowHeight=56;bool homeCompact=false,homeRecentVisible=true;
bool closeConfirmation=false;

std::wstring sizeError;
TabManager documents;
DocumentBar documentBar;
DocumentBar browserTabBar;
ProjectTree projectTree;
Browser browser;
MeetingRecorder meetingRecorder;
MeetingTranscriber meetingTranscriber;
SpeechInstaller speechInstaller;
MeetingNotebook meetingNotebook;
HWND meetingList=nullptr,meetingEditor=nullptr,meetingSpeaker=nullptr,meetingBegin=nullptr,meetingEnd=nullptr;
HWND meetingSearch=nullptr;
std::vector<size_t> meetingRows;
int meetingFilter=0;
int meetingView=0;
bool notebookUnavailable=false,notebookDirty=false,updatingNotebook=false,speechReady=false,windowsSpeechReady=false,playbackReady=false,speechInstallSeen=true;
int notebookSelection=-1,preflightPeak=0;
RECT meetingEditorRect{};
std::wstring lastMeetingExport;
MeetingSettings meetingSettings;
std::wstring meetingRecordingPath;
unsigned displayedBrowserTab=0;
bool updatingWebAddress=false,webAddressEdited=false;
HWND webAddress=nullptr;
HWND opacityInput=nullptr,iconSizeInput=nullptr;
Preferences preferences=DefaultPreferences();
PreferenceGlobalHotkeys globalHotkeys;
int settingsCategory=0,capturingShortcut=-1;
bool updatingOpacity=false,updatingIconSize=false;
std::wstring preferenceError;
std::wstring transcriptionNotice;
bool transcriptionHandled=false;
DocumentHost documentHost;
CodeViewer &codeViewer=documentHost.code;
PdfViewer &pdfViewer=documentHost.pdf;
std::unique_ptr<MirrorController> mirror;
std::vector<MonitorInfo> monitors;
bool findVisible = false, treeVisible = true, mirrorPointer = true, verifying = false, renderedSafe = false;
bool activityVisible=true,tabsVisible=true,toolbarVisible=true,statusVisible=true,splitterDragging=false,splitterHovered=false;
int explorerWidth=208,resourceMode=2,mirrorTimerInterval=0;
HMONITOR labeledWindowMonitor=nullptr;
RECT explorerRect{},splitterRect{};
DocumentId reloadPending = 0;
std::wstring viewerError, findMessage;
constexpr UINT VerifyPrivacyMessage = WM_APP + 12;
HFONT uiFont, titleFont, brandFont, metaFont;
HBRUSH bgBrush, cardBrush,numberBrush;
UINT dpi = 96;
PrivacyResult privacy;
bool topologyKnown = false, cloned = true, masked = false, reading = false, running = false, loading = false,
     dirty = false, saveFailed = false, f8Registered = false, savedNoteRecovered = false,
     storageBlocked = false, topmost = true, english = false, recallRegistered = false;
int fontPoints = DefaultTextPoints, speed = 1;
double scrollRemainder = 0;
ULONGLONG lastScrollTick = 0;
std::wstring dataDir;
std::wstring diagnosticNotice,diagnosticFolder;
enum class Page { Home, Content, Settings, Presentation, Browser, Quick, Sets, Meeting, Diagnostics, ShareSources };
struct ShareSource {
    std::wstring label, monitorId;
    HWND hwnd=nullptr;
    DWORD process=0, thread=0;
    unsigned tabId=0;
};
struct TabProjection {
    unsigned id=0, serial=0;
    bool pending=false, blank=true;
    ULONGLONG nextRequest=0, lastFrame=0;
};
TabProjection tabProjection;
int sourceCategory=SHARE_DISPLAY, activeSourceCategory=0;
Page shareReturn=Page::Presentation;
HWND shareList=nullptr, shareReturnFocus=nullptr;
std::vector<ShareSource> shareSources;
std::wstring shareHint, activeSourceLabel, sharePreviousDestination, shareStopReason;
bool shareReturnFocusMode=false;
bool sharePickerOpen=false, confirmingSource=false;
Page diagnosticReturn=Page::Presentation;
HWND diagnosticsText=nullptr;
Page page = Page::Content;
Page quickReturn=Page::Home;
LoadedContent &ActiveContent() { return documents.Active().content; }
bool viewingFile = false, focusMode = false, scriptReading = false;
int codePoints = DefaultCodePoints, imageZoom = DefaultZoomPercent, panX = 0, panY = 0;
std::wstring scriptDraft, importError;
RECT dropRect{}, settingsCardRect{};
RECT fontLabelRect{};
RECT contentCardRect{};
RECT settingsViewport{},settingsSizeHint{};
struct SettingsLine {std::wstring text;RECT bounds;bool heading;int control=0;};
std::vector<SettingsLine> settingsLines;
struct NumericSetting {HWND input;int decrement,increment;RECT bounds;};
std::vector<NumericSetting> numericSettings;
std::vector<HWND> clippedSettingsControls;
int settingsOffset=0,settingsMaximum=0,settingsDisplayAnchor=0,settingsWheelRemainder=0;
bool settingsThumbDragging=false;
int settingsThumbGrab=0,settingsPointerY=0,settingsRepeatCode=-1;
int railWidth = NORMAL_SIDEBAR, contentLeft = NORMAL_SIDEBAR + 24, contentRight = 0;
bool compactUi = false;
int railDividerY = 0;
std::vector<HWND> buttons;
WNDPROC editorProc;
bool qa = false, qaVisual = false, qaStorage = false, qaInteractive = false, qaCaptureOk = true, qaPass = true;
bool projectionStoppedNotice=false,shuttingDown=false;
bool qaReading = false, qaReadOnly = false, qaFont = false, qaScrolled = false, qaPaused = false,
     qaMasked = false, qaCompact = false, qaUnchanged = false, qaEditReturned = false, qaLanguage = false;
bool qaRoundtrip = false, qaPlaintextAbsent = false, qaAutosave = false;
bool qaLayoutMatrix = true, qaHover = false, qaEmpty = false, qaNativeScrollbar = false;
bool qaFocus = false, qaHome = false, qaSettings = false, qaCodeFile = false, qaImageFile = false,
     qaPreviewKeepsScript = false, qaDropped = false, qaImageMask = false, qaImagePan = false,
     qaFocusRestored = false;
bool qaV04 = true;
int qaStage = 0;
LONG qaStartY = 0, qaEndY = 0, qaPausedY = 0;
std::wstring qaDir, qaContent;

const wchar_t *T(const wchar_t *vietnamese, const wchar_t *englishText)
{
    return english ? englishText : vietnamese;
}

std::wstring SoftwareUpdateLabel(const UpdateSnapshot& state)
{
    switch(state.state){
    case UpdateState::Checking:return T(L"Đang kiểm tra...",L"Checking...");
    case UpdateState::Current:return T(L"Đã là bản mới nhất",L"Up to date");
    case UpdateState::Available:return T(L"Cập nhật v",L"Update to v")+state.version;
    case UpdateState::Downloading:return T(L"Đang tải",L"Downloading")+std::wstring(state.total?
        L" "+std::to_wstring(state.downloaded*100/state.total)+L"%":L"...");
    case UpdateState::Ready:return T(L"Cài bản cập nhật",L"Install update");
    case UpdateState::Error:return T(L"Thử kiểm tra lại",L"Check again");
    default:return T(L"Kiểm tra cập nhật",L"Check for updates");
    }
}
std::wstring SoftwareUpdateStatus(const UpdateSnapshot& state)
{
    switch(state.state){
    case UpdateState::Checking:return T(L"Đang tìm bản mới trên GitHub.",L"Checking GitHub for a new release.");
    case UpdateState::Current:return T(L"QuietShare v",L"QuietShare v")+std::wstring(QUIETSHARE_VERSION_WIDE)+T(L" là bản mới nhất.",L" is up to date.");
    case UpdateState::Available:return T(L"Có bản mới. Bấm cập nhật để tải trực tiếp.",L"A new release is available. Select Update to download.");
    case UpdateState::Downloading:return T(L"Đang tải trực tiếp và kiểm tra SHA-256.",L"Downloading directly and verifying SHA-256.");
    case UpdateState::Ready:return T(L"Đã tải và xác minh. Bấm cài để đóng rồi mở lại QuietShare.",L"Download verified. Install to close and reopen QuietShare.");
    case UpdateState::Error:return T(L"Chưa cập nhật được: ",L"Update unavailable: ")+state.error;
    default:return T(L"Tự kiểm tra khi mở và mỗi 6 giờ. Chỉ cài khi bạn bấm.",L"Checks at startup and every 6 hours. Installs when you choose.");
    }
}
void RefreshSoftwareUpdate()
{
    const auto state=softwareUpdater.Snapshot();
    const auto label=SoftwareUpdateLabel(state),status=SoftwareUpdateStatus(state);
    SetWindowTextW(GetDlgItem(window,SOFTWARE_UPDATE),label.c_str());
    SetWindowTextW(GetDlgItem(window,SOFTWARE_UPDATE_STATUS),status.c_str());
    EnableWindow(GetDlgItem(window,SOFTWARE_UPDATE),!shuttingDown&&state.state!=UpdateState::Checking&&state.state!=UpdateState::Downloading);
}

void UpdateProjectionNoticeCaption()
{
    const auto state=softwareUpdater.Snapshot().state;
    if(window&&IsWindow(window))SetWindowTextW(window,projectionStoppedNotice?
        T(L"QuietShare - Trình chiếu đã dừng",L"QuietShare - Projection stopped"):
        state==UpdateState::Available||state==UpdateState::Ready?T(L"QuietShare - Có bản cập nhật",L"QuietShare - Update available"):L"QuietShare");
}
void UpdateProjectionStopButton()
{
    if(window&&IsWindow(window))EnableWindow(GetDlgItem(window,MIRROR_STOP),projectionStoppedNotice||(mirror&&mirror->Running()));
}
void ClearProjectionStoppedNotice()
{
    if(!projectionStoppedNotice)return;
    projectionStoppedNotice=false;UpdateProjectionNoticeCaption();UpdateProjectionStopButton();
    if(window&&IsWindow(window)&&!qa) {
        FLASHWINFO flash{sizeof(flash),window,FLASHW_STOP,0,0};FlashWindowEx(&flash);
    }
}
void ShowProjectionStoppedNotice()
{
    if(shuttingDown||masked||projectionStoppedNotice||!window||!IsWindow(window))return;
    projectionStoppedNotice=true;UpdateProjectionNoticeCaption();UpdateProjectionStopButton();InvalidateRect(window,nullptr,FALSE);
    // Fixed public text, sound and taskbar attention never restore or focus the
    // private window. The reason remains available on Overview/Presentation.
    if(!qa) {
        MessageBeep(MB_ICONEXCLAMATION);
        FLASHWINFO flash{sizeof(flash),window,FLASHW_TRAY,3,0};FlashWindowEx(&flash);
    }
}

void ApplyTextFormat();
void ApplyTextWrap();
void SyncSizeInput(bool force=false);
void CommitSizeInput();
void Pause();
void Layout();
void ScrollSettings(int position);
void EnsureSettingsVisible(HWND control);
void SetReading(bool value);
void ShowScript();
bool SaveActiveState();
bool SaveFile();
bool ConfirmFile(DocumentId id);
bool ConfirmFiles(DocumentId keep=static_cast<DocumentId>(-1));
void ActivateDocument(DocumentId id);
void CloseDocument(DocumentId id);
void ChooseFolder();
void OverflowMenu();
void VerifyPrivacy();
void UpdateDocumentBar();
void UpdateMonitors();
void UpdateMonitorLabels();
void UpdateMirrorTimer();
void UpdateSharePicker();
void ReleaseSharePicker(bool accepted);
void CloseSharePicker(bool accepted);
void ResetTabProjection();
void PumpTabProjection();
void HandleTranscriptionResult();
void ApplyWindowAppearance();
void PersistRecent();
bool StorePreferences(const Preferences &candidate);
void CommitOpacity();
void CommitIconSize();
void CaptureShortcut(UINT key,UINT modifiers);
bool DispatchPreferenceShortcut(UINT key,UINT modifiers);
void RunPreferenceCommand(PreferenceCommand command);
UINT ShortcutModifiers();
void RunFind(bool forward);
std::wstring SelectedMonitor(HWND combo);
bool OpenContentPath(const std::wstring &path);
void ChooseMeetingDirectory();
void ImportMeetingFile();
void ChooseCustomColor(int controlId);
void OpenQuick(bool sets=false);
void RefreshQuick();
void OpenQuickSelection();
void SavePresentationSet();
void LoadPresentationSet(size_t index);
void RefreshReadingTools();
void ReadingAction(int command);
void SyncCueToPage();
void SaveReadingTools();
void OpenMeeting();
void MeetingPreflight();
void UpdateMeetingReadout();
bool CommitMeeting();
bool SaveMeeting();
void FillMeetingList();
void SelectMeeting(int index);
void MeetingAction(int command);
bool AdoptMeeting(const std::wstring& text,const std::wstring& path,bool provider=false);
bool IsImage() { return viewingFile && ActiveContent().kind == ContentKind::Image; }
bool IsCode() { return viewingFile && (ActiveContent().kind == ContentKind::Code || documents.Active().language==L"md" || documents.Active().language==L"markdown"); }
bool IsPdf() { return viewingFile && ActiveContent().kind == ContentKind::Pdf; }
HWND ContentWindow() { return IsImage()?imageViewer:IsCode()?codeViewer.Window():IsPdf()?pdfViewer.Window():editor; }
int &ActiveTextSize() { return IsCode() ? codePoints : fontPoints; }

std::wstring ColorHex(COLORREF color)
{
    wchar_t value[16]{};
    swprintf_s(value,L"#%02X%02X%02X",GetRValue(color),GetGValue(color),GetBValue(color));
    return value;
}

const wchar_t *MeetingExportLabel(MeetingExportMode mode,bool english)
{
    return mode==MeetingExportMode::TranscriptOnly?
        (english?L"Transcript only (remove WAV after success)":L"Chỉ nội dung (xóa WAV sau khi thành công)"):
        (english?L"WAV + transcript":L"WAV + nội dung");
}

int S(int value)
{
    return MulDiv(value, dpi, 96);
}
void CenterInputText(HWND control)
{
    RECT bounds{};GetClientRect(control,&bounds);
    HDC dc=GetDC(control);if(!dc)return;
    HFONT font=(HFONT)SendMessageW(control,WM_GETFONT,0,0);
    auto old=font?SelectObject(dc,font):nullptr;TEXTMETRICW metrics{};GetTextMetricsW(dc,&metrics);
    if(old)SelectObject(dc,old);ReleaseDC(control,dc);
    RECT format{S(6),std::max(0L,(bounds.bottom-metrics.tmHeight)/2),
        std::max(S(7),int(bounds.right)-S(6)),0};
    format.bottom=format.top+metrics.tmHeight;
    RECT previous{};SendMessageW(control,EM_GETRECT,0,(LPARAM)&previous);
    if(!EqualRect(&format,&previous)){SendMessageW(control,EM_SETRECTNP,0,(LPARAM)&format);InvalidateRect(control,nullptr,FALSE);}
}
bool StepperButton(int id)
{
    return id==OPACITY_LESS||id==OPACITY_MORE||id==ICON_SMALLER||id==ICON_LARGER||
           (page==Page::Settings&&(id==SMALLER||id==LARGER));
}
std::wstring TextOf(HWND control)
{
    int length = GetWindowTextLengthW(control);
    std::wstring value(length + 1, L'\0');
    GetWindowTextW(control, value.data(), length + 1);
    value.resize(length);
    return value;
}
std::string Utf8(const std::wstring &value)
{
    int size = WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), result.data(), size, nullptr, nullptr);
    return result;
}
std::wstring FromUtf8(const std::vector<BYTE> &bytes)
{
    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)bytes.data(),
                                   (int)bytes.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    if (size)
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)bytes.data(), (int)bytes.size(),
                            result.data(), size);
    return result;
}
bool WriteBytes(const std::wstring &path, const void *bytes, DWORD size)
{
    HANDLE file =
        CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD written = 0;
    bool ok = WriteFile(file, bytes, size, &written, nullptr) && written == size;
    CloseHandle(file);
    return ok;
}
std::vector<BYTE> ReadBytes(const std::wstring &path)
{
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return {};
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart < 0 || size.QuadPart > 3 * 1024 * 1024)
    {
        CloseHandle(file);
        return {};
    }
    std::vector<BYTE> bytes((size_t)size.QuadPart);
    DWORD read = 0;
    bool ok = ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read, nullptr) && read == bytes.size();
    CloseHandle(file);
    return ok ? bytes : std::vector<BYTE>{};
}
bool SaveNotes()
{
    if (storageBlocked)
        return false;
    std::string plain = Utf8(viewingFile ? scriptDraft : TextOf(editor));
    DATA_BLOB input{(DWORD)plain.size(), (BYTE *)plain.data()}, encrypted{};
    if (!CryptProtectData(&input, L"QuietShare notes", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN,
                          &encrypted))
    {
        SecureZeroMemory(plain.data(), plain.size());
        dirty = true;
        saveFailed = true;
        InvalidateRect(window, nullptr, FALSE);
        return false;
    }
    std::wstring target = dataDir + L"\\notes.dpapi", temporary = target + L".tmp";
    bool ok = WriteBytes(temporary, encrypted.pbData, encrypted.cbData);
    LocalFree(encrypted.pbData);
    if (ok)
        ok = MoveFileExW(temporary.c_str(), target.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    SecureZeroMemory(plain.data(), plain.size());
    dirty = !ok;
    saveFailed = !ok;
    InvalidateRect(window, nullptr, FALSE);
    return ok;
}
bool AppendMeetingTranscript(const std::wstring &text,const std::wstring &sourcePath)
{
    if(text.empty()) {
        transcriptionNotice=T(L"Không nhận ra lời nói trong bản ghi.",L"No speech was recognized in the recording.");
        return false;
    }
    if(!viewingFile)SaveActiveState();
    if(!scriptDraft.empty())scriptDraft+=L"\r\n\r\n";
    scriptDraft+=text;
    if(auto* script=documents.Get(0))script->content.text=scriptDraft;
    if(!viewingFile){
        POINT scroll{};SendMessageW(editor,EM_GETSCROLLPOS,0,(LPARAM)&scroll);
        loading=true;SetWindowTextW(editor,scriptDraft.c_str());loading=false;
        SendMessageW(editor,EM_SETSCROLLPOS,0,(LPARAM)&scroll);ApplyTextFormat();ApplyTextWrap();
    }
    if(!SaveNotes()){
        transcriptionNotice=T(L"Đã chép lời nhưng không lưu được Lời nhắc.",L"Transcript created, but the notes could not be saved.");
        return false;
    }
    if(!sourcePath.empty()) {
        recentWorkspace.Touch(sourcePath,false);PersistRecent();
    }
    const auto slash=sourcePath.find_last_of(L"\\/");
    const auto name=slash==std::wstring::npos?sourcePath:sourcePath.substr(slash+1);
    transcriptionNotice=T(L"Đã chép lời vào Lời nhắc",L"Transcript added to notes");
    if(!name.empty())transcriptionNotice+=L" · "+name;
    return true;
}
void HandleTranscriptionResult()
{
    std::wstring text,path;
    if(!meetingTranscriber.TakeResult(text,path))return;
    if(meetingTranscriber.ErrorCode()!=0){transcriptionNotice=meetingTranscriber.Status(english);return;}
    if(AdoptMeeting(text,path)&&meetingSettings.exportMode==MeetingExportMode::TranscriptOnly&&!meetingRecordingPath.empty()){
        if(!DeleteFileW(meetingRecordingPath.c_str()))transcriptionNotice+=T(L" - Không xóa được WAV tạm",L" - Temporary WAV could not be removed");
        else meetingRecordingPath.clear();
    }
}

bool ReadNotes(std::wstring &text)
{
    auto bytes = ReadBytes(dataDir + L"\\notes.dpapi");
    if (bytes.empty())
        return false;
    DATA_BLOB input{(DWORD)bytes.size(), bytes.data()}, plain{};
    if (!CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &plain))
        return false;
    std::vector<BYTE> decoded(plain.pbData, plain.pbData + plain.cbData);
    text = FromUtf8(decoded);
    SecureZeroMemory(decoded.data(), decoded.size());
    SecureZeroMemory(plain.pbData, plain.cbData);
    LocalFree(plain.pbData);
    return true;
}
std::wstring InitialNotes()
{
    std::wstring restored;
    if (ReadNotes(restored))
        return restored;
    std::wstring original = dataDir + L"\\notes.dpapi";
    DWORD attributes = GetFileAttributesW(original.c_str());
    DWORD error = GetLastError();
    if (attributes != INVALID_FILE_ATTRIBUTES ||
        (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND))
    {
        FILETIME time{};
        GetSystemTimeAsFileTime(&time);
        ULARGE_INTEGER stamp{};
        stamp.LowPart = time.dwLowDateTime;
        stamp.HighPart = time.dwHighDateTime;
        std::wstring backup = original + L".recovery-" + std::to_wstring(stamp.QuadPart);
        // Preserve an unreadable existing document before allowing a new autosave.
        savedNoteRecovered = CopyFileW(original.c_str(), backup.c_str(), TRUE) != 0;
        storageBlocked = !savedNoteRecovered;
        return L"";
    }
    return L"";
}
bool IsPrivateContentSafe()
{
    // QA uses only synthetic fixtures; production has no privacy override.
    return !masked && !cloned && topologyKnown && privacy.applied && !storageBlocked &&
           !verifying && (qa || (mirror && mirror->IsVerified() && !mirror->Busy()));
}
bool Blocked() { return !IsPrivateContentSafe(); }
void SaveLayoutPreferences()
{
    if(qa)return;
    const DWORD values[]={2,activityVisible,tabsVisible,toolbarVisible,statusVisible,treeVisible,(DWORD)explorerWidth,(DWORD)resourceMode};
    const auto temporary=dataDir+L"\\layout.tmp";
    if(WriteBytes(temporary,values,sizeof(values)))
        MoveFileExW(temporary.c_str(),(dataDir+L"\\layout.dat").c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
void LoadLayoutPreferences()
{
    if(qa)return;
    const auto bytes=ReadBytes(dataDir+L"\\layout.dat");DWORD values[8]{};
    if(bytes.size()!=7*sizeof(DWORD)&&bytes.size()!=sizeof(values))return;
    CopyMemory(values,bytes.data(),bytes.size());
    if((values[0]!=1&&values[0]!=2)||values[6]<112||values[6]>420)return;
    if(values[0]==1&&bytes.size()!=7*sizeof(DWORD))return;
    if(values[0]==2&&(bytes.size()!=sizeof(values)||values[7]>2))return;
    for(int i=1;i<=5;i++)if(values[i]>1)return;
    activityVisible=values[1];tabsVisible=values[2];toolbarVisible=values[3];statusVisible=values[4];treeVisible=values[5];explorerWidth=values[6];
    if(values[0]==2)resourceMode=values[7];
}
void UpdateMirrorTimer()
{
    if(!window||qa||!mirror)return;
    const int interval=mirror->Running()?mirror->TickIntervalMs():250;
    if(interval!=mirrorTimerInterval){mirrorTimerInterval=interval;SetTimer(window,5,interval,nullptr);}
}
void SetTopmost(bool value)
{
    topmost = value;
    SetWindowPos(window, topmost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(window, nullptr, FALSE);
}
void RecallWindow()
{
    // Conceal all readers and metadata before restoring a minimized/covered HWND.
    // A recall never changes pinning, foreground focus or the explicit F8 mask.
    topologyKnown=false;
    documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);
    Layout();
    DWORD affinity=0;
    if(!GetWindowDisplayAffinity(window,&affinity)||affinity!=0x11) {
        privacy=ApplyPrivacy(window);
        if(mirror)mirror->Invalidate();
    }
    if(IsIconic(window)||!IsWindowVisible(window))ShowWindow(window,SW_SHOWNOACTIVATE);
    topologyKnown=TryGetDisplayCloned(cloned);
    if(mirror)mirror->Tick();
    if(mirror&&!mirror->IsVerified()&&!masked)PostMessageW(window,VerifyPrivacyMessage,0,0);
    Layout();
    SetWindowPos(window,HWND_TOP,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_SHOWWINDOW);
}
void AdjustFont(int delta)
{
    if (Blocked())
        return;
    sizeError.clear();Pause();
    if(IsCode()){codeViewer.SetZoom(std::clamp(codeViewer.GetState().zoom+(delta>0?10:-10),25,400));}
    else if (IsPdf()) { pdfViewer.SetZoom(std::clamp(pdfViewer.GetState().zoom+(delta>0?10:-10),25,400)); }
    else if (IsImage())
    {
        imageZoom = std::clamp(imageZoom + (delta > 0 ? 10 : -10), 25, 400);
        panX = panY = 0;
        InvalidateRect(imageViewer, nullptr, FALSE);
    }
    else { ActiveTextSize() = std::clamp(ActiveTextSize() + delta, 8, 200);
        if(IsCode())codeViewer.SetZoom(ActiveTextSize()*100/14); }
    ApplyTextFormat();
    SyncSizeInput(true);
}
void ResetFont()
{
    if (Blocked())
        return;
    sizeError.clear();Pause();
    if (IsPdf()) {pdfViewer.FitPage();pdfViewer.SetZoom(DefaultZoomPercent);}
    else if (IsImage())
    {
        imageZoom = DefaultZoomPercent;
        panX = panY = 0;
        InvalidateRect(imageViewer, nullptr, FALSE);
    }
    else
        ActiveTextSize() = IsCode() ? DefaultCodePoints : DefaultTextPoints;
    if(IsCode())codeViewer.SetZoom(DefaultZoomPercent);
    ApplyTextFormat();
    SyncSizeInput(true);
}
void DrawTextAt(HDC dc, const std::wstring &text, RECT rect, COLORREF color, HFONT selectedFont,
                UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE)
{
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    HGDIOBJ old = SelectObject(dc, selectedFont);
    DrawTextW(dc, text.c_str(), -1, &rect, flags);
    SelectObject(dc, old);
}
void FillRoundRect(HDC dc, const RECT &rect, COLORREF color, int radius)
{
    // GDI RoundRect has binary coverage; GDI+ keeps small switch curves smooth
    // at native resolution without allocating a supersampled bitmap per paint.
    static struct Smoothing {
        ULONG_PTR token=0;
        Smoothing(){Gdiplus::GdiplusStartupInput input;input.SuppressExternalCodecs=TRUE;
            if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)token=0;}
        ~Smoothing(){if(token)Gdiplus::GdiplusShutdown(token);}
    } smoothing;
    const int width=rect.right-rect.left,height=rect.bottom-rect.top;
    if(width<=0||height<=0)return;
    if(smoothing.token) {
        const Gdiplus::REAL x=(Gdiplus::REAL)rect.left,y=(Gdiplus::REAL)rect.top;
        const Gdiplus::REAL w=(Gdiplus::REAL)width,h=(Gdiplus::REAL)height;
        const Gdiplus::REAL d=(Gdiplus::REAL)std::clamp(radius,1,std::min(width,height));
        Gdiplus::Graphics graphics(dc);graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath path;
        path.AddArc(x,y,d,d,180,90);path.AddArc(x+w-d,y,d,d,270,90);
        path.AddArc(x+w-d,y+h-d,d,d,0,90);path.AddArc(x,y+h-d,d,d,90,90);path.CloseFigure();
        Gdiplus::SolidBrush fill(Gdiplus::Color(255,GetRValue(color),GetGValue(color),GetBValue(color)));
        if(graphics.FillPath(&fill,&path)==Gdiplus::Ok)return;
    }
    HBRUSH brush = CreateSolidBrush(color);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(brush);
}
void DrawSidebar(HDC dc, int sidebar, int height, bool compact)
{
    RECT rail{0, 0, S(sidebar), height};
    HBRUSH brush = CreateSolidBrush(page==Page::Home?HOME_RAIL:SIDEBAR);
    FillRect(dc, &rail, brush);
    DeleteObject(brush);
    RECT divider{S(sidebar - 1), 0, S(sidebar), height};
    brush = CreateSolidBrush(DIVIDER);
    FillRect(dc, &divider, brush);
    DeleteObject(brush);

    if(railDividerY) {
        const int inset=compact?10:16;
        RECT divider{S(inset),S(railDividerY),S(sidebar-inset),S(railDividerY)+1};
        HBRUSH line=CreateSolidBrush(DIVIDER);FillRect(dc,&divider,line);DeleteObject(line);
    }
    if(!compact) {
        const auto icon=reinterpret_cast<HICON>(GetClassLongPtrW(window,GCLP_HICON));
        DrawIconEx(dc,S(18),S(18),icon,S(22),S(22),0,nullptr,DI_NORMAL);
        DrawTextAt(dc,L"QuietShare",{S(50),S(12),S(sidebar-8),S(46)},TEXT,brandFont);
    }
}
void SetTip(int id, const wchar_t *text)
{
    if (!tooltips)
        return;
    TOOLINFOW tip{sizeof(tip)};
    tip.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
    tip.hwnd = window;
    tip.uId = (UINT_PTR)GetDlgItem(window, id);
    tip.lpszText = const_cast<wchar_t *>(text);
    SendMessageW(tooltips, TTM_UPDATETIPTEXTW, 0, (LPARAM)&tip);
}
void UpdateBrowserZoomControls()
{
    const auto value=std::to_wstring(browser.ZoomPercent())+L"%";
    if(TextOf(GetDlgItem(window,WEB_ZOOM_RESET))!=value)SetWindowTextW(GetDlgItem(window,WEB_ZOOM_RESET),value.c_str());
    EnableWindow(GetDlgItem(window,WEB_ZOOM_RESET),browser.Ready()&&!Blocked());
    EnableWindow(GetDlgItem(window,WEB_ZOOM_OUT),browser.Ready()&&!Blocked()&&browser.ZoomPercent()>25);
    EnableWindow(GetDlgItem(window,WEB_ZOOM_IN),browser.Ready()&&!Blocked()&&browser.ZoomPercent()<400);
}
void UpdateProjectionReadout()
{
    std::wstring projectionText=mirror?mirror->Status(english):L"";
    if(mirror&&!mirror->ErrorCode().empty())projectionText=mirror->ErrorCode()+L" - "+projectionText.substr(0,projectionText.find(L" ["));
    if(!shareStopReason.empty()&&(!mirror||!mirror->Running()))projectionText=shareStopReason;
    if(mirror&&mirror->Running()) {
        const auto guard=mirror->WindowGuardStatus(english);
        const bool oneLine=page==Page::Presentation&&
            projectionStatusBounds.bottom-projectionStatusBounds.top<S(36);
        const auto mouseState=!preferences.keepCursorOnSource?T(L"Chuột tự do",L"Mouse free"):
            mirror->CursorHeldOnSource()?T(L"Chuột ở màn nguồn",L"Mouse on source"):
                T(L"Chưa giữ được chuột",L"Mouse lock unavailable");
        // Long window and tab titles must not push the mouse state below the visible area.
        if(!guard.empty()) {
            projectionText=guard;
            if(!oneLine)projectionText+=std::wstring(L"\r\n")+mouseState;
        } else if(tabProjection.id&&tabProjection.blank) {
            projectionText=mouseState;
            projectionText+=oneLine?T(L" · Chờ tab…",L" · Waiting…"):
                T(L"\r\nĐang chờ khung hình của tab…",L"\r\nWaiting for a frame from this tab…");
        } else {
            projectionText=std::to_wstring((int)mirror->Fps())+L" FPS · "+mouseState;
            if(!oneLine)projectionText+=T(L"\r\nĐang chia sẻ: ",L"\r\nSharing: ")+activeSourceLabel;
        }
    }
    if(!previewEnabled)projectionText+=T(L"\r\nXem trước: đã tắt",L"\r\nPreview: off");
    if(recoveryVisible&&mirror)projectionText=mirror->ErrorCode()+L"\r\n"+mirror->Recovery(english);
    if(TextOf(GetDlgItem(window,PROJECTION_STATUS))!=projectionText)SetWindowTextW(GetDlgItem(window,PROJECTION_STATUS),projectionText.c_str());
}
std::wstring DiagnosticReport(){
    std::wstring report=L"QuietShare v" QUIETSHARE_VERSION_WIDE L"\r\n";
    report+=T(L"Báo cáo mã lỗi cục bộ. Không chứa URL, tên tab, nội dung hoặc định danh màn hình.",L"Local fixed-code report. No URLs, tab titles, content or display identifiers.");
    const auto memory=ReadDiagnosticMemory();if(memory.Known())report+=T(L"\r\nBộ nhớ cam kết còn: ",L"\r\nAvailable committed memory: ")+std::to_wstring(memory.availableCommitMiB)+L" / "+std::to_wstring(memory.commitLimitMiB)+T(L" MiB. RAM vật lý còn: ",L" MiB. Available physical RAM: ")+std::to_wstring(memory.availablePhysicalMiB)+L" / "+std::to_wstring(memory.physicalMiB)+L" MiB.";
    const auto projection=mirror?mirror->LastFailureDiagnostic():L"",web=browser.LastFailureDiagnostic();
    report+=T(L"\r\n\r\nLẦN DỪNG TRÌNH CHIẾU\r\n",L"\r\n\r\nLAST PROJECTION FAILURE\r\n")+(projection.empty()?T(L"Chưa có bản ghi hợp lệ.",L"No valid record yet."):projection);
    report+=T(L"\r\n\r\nSỰ CỐ TRÌNH DUYỆT GẦN NHẤT\r\n",L"\r\n\r\nLAST BROWSER PROCESS EVENT\r\n")+(web.empty()?T(L"Chưa ghi nhận.",L"No event recorded."):web);
    report+=T(L"\r\n\r\nLỗi tiến trình web và lỗi bảo vệ là hai sự kiện riêng. Đối chiếu thời gian UTC trước khi kết luận nguyên nhân.",L"Browser process events and protection failures are separate. Compare UTC timestamps before assigning a cause.");
    DiagnosticHistory history;report+=T(L"\r\n\r\nLỊCH SỬ LỖI (tối đa 100 sự kiện)\r\n",L"\r\n\r\nERROR HISTORY (up to 100 events)\r\n");
    if(history.Load(dataDir+L"\\error-history.dat"))report+=history.events.empty()?T(L"Chưa có sự kiện. Bản cũ chỉ lưu lỗi gần nhất.",L"No events yet. Older versions retained only the latest failure."):history.Text();
    else report+=T(L"QS-J001 - Không đọc được lịch sử. File được giữ nguyên.",L"QS-J001 - History is unreadable. Existing file preserved.");
    if(!diagnosticNotice.empty())report+=L"\r\n\r\n"+diagnosticNotice;
    if(DiagnosticWriteFailed())report+=T(L"\r\nQS-J002 - Có sự kiện chưa lưu được. Kiểm tra quyền ghi và dung lượng.",L"\r\nQS-J002 - Some events could not be saved. Check write access and free space.");
    return report;
}
void CollectDiagnosticErrors(){
    if(qa||dataDir.empty())return;static std::array<std::wstring,4> previous;
    const std::wstring* values[]={&preferenceError,&workspaceNotice,&transcriptionNotice,&importError};
    for(size_t i=0;i<4;++i){const auto& value=*values[i];std::wstring code;
        if(value.size()>=7&&value.rfind(L"QS-",0)==0&&value[4]>=L'0'&&value[4]<=L'9'&&value[5]>=L'0'&&value[5]<=L'9'&&value[6]>=L'0'&&value[6]<=L'9')code=value.substr(0,7);
        if(code!=previous[i]){previous[i]=code;if(!code.empty()){const unsigned n=(code[4]-L'0')*100+(code[5]-L'0')*10+code[6]-L'0';if(ValidDiagnosticCode(code[3],n))RecordDiagnostic(dataDir+L"\\ui-errors.dat",code[3],n,4);}}}
}
void ExportDiagnosticHistory(){
    CollectDiagnosticErrors();DiagnosticHistory history;
    if(!history.Load(dataDir+L"\\error-history.dat")){diagnosticNotice=T(L"QS-J001 - Không đọc được lịch sử. Bản lưu được giữ nguyên.",L"QS-J001 - History unreadable. Existing file preserved.");SetWindowTextW(diagnosticsText,DiagnosticReport().c_str());return;}
    OSVERSIONINFOW version{};version.dwOSVersionInfoSize=sizeof(version);using VersionFn=LONG(WINAPI*)(OSVERSIONINFOW*);auto getVersion=reinterpret_cast<VersionFn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));if(getVersion)getVersion(&version);
    unsigned long long browserBytes=0,hostBytes=0;const bool complete=browser.PrivateMemoryBytes(browserBytes),hostComplete=DiagnosticPrivateMemory(GetCurrentProcess(),hostBytes);
    DWORD affinity=0;const bool excluded=GetWindowDisplayAffinity(window,&affinity)&&affinity==0x11;bool reportCloned=false;const bool known=TryGetDisplayCloned(reportCloned);const auto displays=EnumerateMonitors();
    const auto memory=ReadDiagnosticMemory();
    std::string report="{\n\"schema\":2,\"application\":\"QuietShare\",\"version\":\"" QUIETSHARE_VERSION_TEXT "\",\"processArchitecture\":\"x64\",\"windowsBuild\":"+std::to_string(version.dwBuildNumber)+
        ",\"displayCount\":"+std::to_string(displays.size())+",\"topologyKnown\":"+(known?"true":"false")+",\"displayCloned\":"+(reportCloned?"true":"false")+",\"windowsCaptureExcluded\":"+(excluded?"true":"false")+",\"wgcVerified\":"+(mirror&&mirror->IsVerified()?"true":"false")+
        ",\"receiverVerified\":false,\"resourceMode\":"+std::to_string(resourceMode)+",\"browserTabs\":"+std::to_string(browser.Tabs().size())+",\"dormantTabs\":"+std::to_string(browser.DormantCount())+
        ",\"browserPrivateBytes\":"+std::to_string(browserBytes)+",\"browserMemoryComplete\":"+(complete?"true":"false")+",\"hostPrivateBytes\":"+std::to_string(hostBytes)+",\"hostMemoryComplete\":"+(hostComplete?"true":"false")+
        ",\"memoryKnown\":"+(memory.Known()?"true":"false")+",\"commitLimitMiB\":"+std::to_string(memory.commitLimitMiB)+",\"availableCommitMiB\":"+std::to_string(memory.availableCommitMiB)+",\"physicalMiB\":"+std::to_string(memory.physicalMiB)+",\"availablePhysicalMiB\":"+std::to_string(memory.availablePhysicalMiB)+",\"events\":"+history.Json()+"\n}\n";
    bool saved=false;std::wstring canonical,error;
    bool folderReady=!diagnosticFolder.empty()&&CanonicalLocalPath(diagnosticFolder,true,canonical,error);
    if(!folderReady){const auto split=diagnosticFolder.find_last_of(L"\\/");std::wstring parent;
        if(split!=std::wstring::npos&&diagnosticFolder.substr(split+1)==L"QuietShare-Diagnostics"&&CanonicalLocalPath(diagnosticFolder.substr(0,split),true,parent,error)){
            const auto target=parent+L"\\QuietShare-Diagnostics";if(CreateDirectoryW(target.c_str(),nullptr)||GetLastError()==ERROR_ALREADY_EXISTS)folderReady=CanonicalLocalPath(target,true,canonical,error);}}
    if(folderReady){
        SYSTEMTIME stamp{};GetSystemTime(&stamp);wchar_t name[128]{};swprintf_s(name,L"\\QuietShare-errors-%04u%02u%02u-%02u%02u%02u-%llu.json",stamp.wYear,stamp.wMonth,stamp.wDay,stamp.wHour,stamp.wMinute,stamp.wSecond,GetTickCount64());
        HANDLE file=CreateFileW((canonical+name).c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(file!=INVALID_HANDLE_VALUE){DWORD written=0;saved=WriteFile(file,report.data(),static_cast<DWORD>(report.size()),&written,nullptr)&&written==report.size()&&FlushFileBuffers(file);CloseHandle(file);}}
    diagnosticNotice=saved?T(L"Đã xuất JSON vào thư mục chẩn đoán đã chọn. Mặc định: Downloads / QuietShare-Diagnostics.",L"JSON exported to the selected diagnostics folder. Default: Downloads / QuietShare-Diagnostics."):T(L"QS-J003 - Không xuất được JSON. Kiểm tra thư mục, quyền ghi và dung lượng.",L"QS-J003 - JSON export failed. Check the folder, write access and free space.");
    if(!saved)RecordDiagnostic(dataDir+L"\\ui-errors.dat",'J',3,4);SetWindowTextW(diagnosticsText,DiagnosticReport().c_str());
}
void ChooseDiagnosticFolder(){
    if(Blocked())return;Pause();LocalPicker picker;auto paths=picker.Show(window,true,diagnosticFolder,english,uiFont,filePicker,importError);
    if(paths.empty())return;ProfileWords record;record.Put(1);record.Put(paths.front());
    if(WritePrivateProfile(dataDir+L"\\diagnostic-folder.dpapi",record)){diagnosticFolder=paths.front();diagnosticNotice.clear();}
    else importError=T(L"QS-J003 - Không lưu được thư mục chẩn đoán.",L"QS-J003 - Could not save the diagnostics folder.");Layout();
}
void SleepBrowserBackground(){
    if(Blocked()||!browser.Enabled()||browser.PendingTabCount())return;RECT anchor{};GetWindowRect(GetDlgItem(window,WEB_MENU),&anchor);ToolMenu menu;
    const int action=menu.Show(window,anchor,dpi,uiFont,{{0,T(L"Tab nền sẽ tải lại. Ô nhập chưa gửi có thể mất.",L"Background tabs will reload. Unsent form content may be lost."),false,0xea6c},
        {1,T(L"Cho tab nền nghỉ sâu để giải phóng RAM",L"Deep sleep background tabs to release RAM"),true,0xeb2c},{0,T(L"Hủy",L"Cancel"),true,0xea76}});
    if(action==1){const auto count=browser.SleepBackgroundTabs();preferenceError=std::to_wstring(count)+T(L" tab đã nghỉ sâu. Tab phát âm thanh hoặc dùng thiết bị được giữ.",L" tabs asleep. Audio/device tabs are retained.");Layout();}
}
void OpenDiagnostics(){Pause();focusMode=false;diagnosticReturn=page;page=Page::Diagnostics;SetWindowTextW(diagnosticsText,DiagnosticReport().c_str());Layout();}
void CopyDiagnosticReport(){const auto text=DiagnosticReport();if(!OpenClipboard(window))return;
    HGLOBAL memory=GlobalAlloc(GMEM_MOVEABLE,(text.size()+1)*sizeof(wchar_t));
    if(memory){auto target=GlobalLock(memory);if(target){memcpy(target,text.c_str(),(text.size()+1)*sizeof(wchar_t));GlobalUnlock(memory);EmptyClipboard();if(!SetClipboardData(CF_UNICODETEXT,memory))GlobalFree(memory);}else GlobalFree(memory);}CloseClipboard();}
const wchar_t* ProfileName(int index){const wchar_t* vi[]={L"Đọc trên laptop",L"Thuyết trình",L"Ghi chép cuộc họp"};const wchar_t* en[]={L"Laptop reading",L"Presentation",L"Meeting notes"};return english?en[index]:vi[index];}
bool PersistPreviewChoice(){DWORD record[]={0x50515357,1,previewEnabled?1u:0u};const auto target=dataDir+L"\\preview.dat",temp=target+L".tmp";
    return qa||(WriteBytes(temp,record,sizeof(record))&&MoveFileExW(temp.c_str(),target.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH));}
void SaveWorkspaceProfile(){if(Blocked()||profilesUnavailable||!SaveActiveState())return;WorkspaceProfile p;p.saved=true;
    p.theme=preferences.themeId;p.points=fontPoints;p.weight=preferences.textWeight;p.opacity=preferences.opacityPercent;p.icons=preferences.iconSize;p.zoom=IsPdf()?pdfViewer.GetState().zoom:IsCode()?codeViewer.GetState().zoom:IsImage()?imageZoom:DefaultZoomPercent;
    p.speed=speed;p.resource=resourceMode;p.explorer=explorerWidth;p.colors=customThemeColors;
    p.flags=(activityVisible?1u:0u)|(tabsVisible?2u:0u)|(toolbarVisible?4u:0u)|(statusVisible?8u:0u)|(treeVisible?16u:0u)|(previewEnabled?32u:0u)|(topmost?64u:0u)|((IsCode()?codeViewer.GetState().wrap:documents.Active().state.wrap)?128u:0u);
    auto next=workspaceProfiles;next.slots[selectedProfile]=p;
    if(next.Save(dataDir)){workspaceProfiles=next;preferenceError=T(L"Đã lưu hồ sơ hiện tại.",L"Current profile saved.");}
    else preferenceError=T(L"QS-W010 - Không lưu được hồ sơ. Kiểm tra quyền ghi và dung lượng.",L"QS-W010 - Profile save failed. Check write access and free space.");Layout();}
void ApplyWorkspaceProfile(){if(Blocked()||profilesUnavailable||!workspaceProfiles.slots[selectedProfile].saved||!SaveActiveState())return;
    const auto p=workspaceProfiles.slots[selectedProfile];auto candidate=preferences;candidate.themeId=p.theme;candidate.textWeight=p.weight;candidate.opacityPercent=p.opacity;candidate.iconSize=p.icons;
    if(p.theme==CustomThemeId&&!SaveCustomTheme(dataDir,p.colors)){preferenceError=T(L"QS-W010 - Chưa lưu được màu của hồ sơ.",L"QS-W010 - Profile colors could not be saved.");Layout();return;}
    const auto previousColors=customThemeColors;customThemeColors=p.colors;if(!StorePreferences(candidate)){customThemeColors=previousColors;if(p.theme==CustomThemeId)SaveCustomTheme(dataDir,previousColors);return;}
    activityVisible=p.flags&1;tabsVisible=p.flags&2;toolbarVisible=p.flags&4;statusVisible=p.flags&8;treeVisible=p.flags&16;previewEnabled=p.flags&32;SetTopmost(p.flags&64);
    speed=p.speed;resourceMode=p.resource;explorerWidth=p.explorer;fontPoints=p.points;documents.Active().state.textPoints=p.points;documents.Active().state.wrap=p.flags&128;
    if(IsCode()){auto state=codeViewer.GetState();state.wrap=p.flags&128;state.zoom=p.zoom;codeViewer.SetState(state);}
    else if(IsPdf())pdfViewer.SetZoom(p.zoom);else if(IsImage())imageZoom=p.zoom;
    if(mirror)mirror->SetResourceMode(resourceMode);ApplyTextFormat();ApplyTextWrap();SaveLayoutPreferences();
    if(!PersistPreviewChoice())preferenceError=T(L"QS-W008 - Lựa chọn xem trước chỉ áp dụng trong phiên này.",L"QS-W008 - Preview choice applies only to this session.");
    else preferenceError=T(L"Đã áp dụng hồ sơ. Không tự bắt đầu chiếu, trình duyệt hoặc ghi âm.",L"Profile applied. Projection, browsing and recording remain manually controlled.");Layout();}
void UpdateQuickActions()
{
    const auto n=SendMessageW(quickList,LB_GETCURSEL,0,0);
    const bool selected=n>=0&&static_cast<size_t>(n)<quickEntries.size();
    EnableWindow(GetDlgItem(window,QUICK_OPEN),!Blocked()&&selected&&quickEntries[n].kind!=4);
    EnableWindow(GetDlgItem(window,SET_DELETE),!Blocked()&&selected&&quickEntries[n].kind==2);
    EnableWindow(GetDlgItem(window,SET_SAVE),!Blocked()&&!setsUnavailable);
}
void UpdateButtons()
{
    RefreshSoftwareUpdate();
    CollectDiagnosticErrors();
    EnableWindow(GetDlgItem(window,DIAGNOSTICS_FOLDER),!Blocked());
    EnableWindow(GetDlgItem(window,BROWSER_SLEEP),!Blocked()&&browser.ControllerCount()>1&&!browser.PendingTabCount());
    browser.SetEnglish(english);
    std::vector<BrowserCommandShortcut> webShortcuts;
    for(unsigned i=0;i<PreferenceCommandCount;++i) {
        if(i<2&&globalHotkeys.Registered(static_cast<PreferenceCommand>(i)))continue;
        if(static_cast<PreferenceCommand>(i)==PreferenceCommand::AutoScroll)continue;
        webShortcuts.push_back({preferences.shortcuts[i].key,preferences.shortcuts[i].modifiers,i+1});
    }
    webShortcuts.push_back({L'L',MOD_CONTROL,PreferenceCommandCount+1});
    webShortcuts.push_back({L'K',MOD_CONTROL,PreferenceCommandCount+2});
    browser.SetCommandShortcuts(webShortcuts);
    if(!Blocked()&&browser.Enabled()) {
        const bool changed=displayedBrowserTab!=browser.ActiveTabId();
        if(changed||(!webAddressEdited&&GetFocus()!=webAddress)) {
            updatingWebAddress=true;SetWindowTextW(webAddress,browser.Address().c_str());updatingWebAddress=false;
        }
        if(changed)webAddressEdited=false;
        displayedBrowserTab=browser.ActiveTabId();
    }
    SetWindowTextW(GetDlgItem(window,BROWSER_TOGGLE),T(browser.Enabled()?L"Tắt trình duyệt":L"Bật trình duyệt",
        browser.Enabled()?L"Disable browser":L"Enable browser"));
    SetTip(BROWSER_TOGGLE,T(browser.Enabled()?L"Tắt trình duyệt":L"Bật trình duyệt",
        browser.Enabled()?L"Disable browser":L"Enable browser"));
    SetWindowTextW(GetDlgItem(window,WEB_AUDIO),T(preferences.browserMuted?L"Bật âm thanh":L"Tắt âm thanh",
        preferences.browserMuted?L"Unmute audio":L"Mute audio"));
    SetTip(WEB_AUDIO,T(preferences.browserMuted?L"Bật âm thanh web":L"Tắt âm thanh web",
        preferences.browserMuted?L"Unmute web audio":L"Mute web audio"));
    const bool transcribing=meetingTranscriber.Running();
    const bool willTranscribe=meetingSettings.transcriptionEnabled;
    SetWindowTextW(GetDlgItem(window,MEETING_RECORD),T(transcribing?L"Đang chép lời":meetingRecorder.Running()?L"Dừng ghi âm":willTranscribe?L"Ghi âm & chép lời":L"Ghi âm cuộc họp",
        transcribing?L"Transcribing":meetingRecorder.Running()?L"Stop recording":willTranscribe?L"Record & transcribe":L"Record meeting"));
    SetTip(MEETING_RECORD,T(transcribing?L"Đang chuyển âm thanh thành văn bản":meetingRecorder.Running()?L"Dừng ghi âm âm thanh máy":willTranscribe?L"Ghi âm âm thanh máy rồi chép lời":L"Ghi âm âm thanh máy, không chép lời",
        transcribing?L"Converting audio to text":meetingRecorder.Running()?L"Stop recording system audio":willTranscribe?L"Record system audio, then transcribe it":L"Record system audio without transcription"));
    SetWindowTextW(GetDlgItem(window,WEB_NEW_TAB),T(L"Tab web mới",L"New web tab"));
    EnableWindow(GetDlgItem(window,WEB_NEW_TAB),!Blocked()&&browser.CanNewTab());
    SetTip(WEB_NEW_TAB,T(L"Tab web mới · Ctrl+T",L"New web tab · Ctrl+T"));
    SetWindowTextW(GetDlgItem(window,WEB_GO),T(L"Mở",L"Go"));
    SetWindowTextW(GetDlgItem(window,WEB_ZOOM_OUT),L"−");SetWindowTextW(GetDlgItem(window,WEB_ZOOM_IN),L"+");
    UpdateBrowserZoomControls();
    const wchar_t* resourceNamesVi[]={L"Tiết kiệm · 15 FPS",L"Cân bằng · 30 FPS",L"Hiệu năng · 60 FPS"};
    const wchar_t* resourceNamesEn[]={L"Saver · 15 FPS",L"Balanced · 30 FPS",L"Performance · 60 FPS"};
    SetWindowTextW(GetDlgItem(window,RESOURCE_MODE),english?resourceNamesEn[resourceMode]:resourceNamesVi[resourceMode]);
    SetTip(RESOURCE_MODE,T(L"Bấm để đổi giới hạn FPS trình chiếu: 15 / 30 / 60. Trình duyệt tự nghỉ khi không xem.",
        L"Click to cycle presentation FPS: 15 / 30 / 60. Hidden browsing suspends automatically."));
    SetTip(WEB_ZOOM_OUT,T(L"Thu nhỏ web · Ctrl+-",L"Zoom out · Ctrl+-"));
    SetTip(WEB_ZOOM_IN,T(L"Phóng to web · Ctrl++",L"Zoom in · Ctrl++"));
    SetTip(WEB_ZOOM_RESET,T(L"Đặt lại zoom web · Ctrl+0",L"Reset web zoom · Ctrl+0"));
    SetTip(OPACITY_LESS,T(L"Giảm độ mờ 1%",L"Decrease opacity by 1%"));SetTip(OPACITY_MORE,T(L"Tăng độ mờ 1%",L"Increase opacity by 1%"));
    SetTip(ICON_SMALLER,T(L"Giảm kích thước icon 1 px",L"Decrease icon size by 1 px"));SetTip(ICON_LARGER,T(L"Tăng kích thước icon 1 px",L"Increase icon size by 1 px"));
    SetWindowTextW(GetDlgItem(window,NAV_BROWSER),T(L"Trình duyệt",L"Browser"));
    for(int id:{WEB_ADDRESS,WEB_GO,WEB_RELOAD,WEB_AUDIO,WEB_MENU})EnableWindow(GetDlgItem(window,id),browser.Ready()&&!Blocked());
    EnableWindow(GetDlgItem(window,WEB_RELOAD),(browser.Ready()||browser.CanRetry())&&!Blocked());
    EnableWindow(GetDlgItem(window,WEB_BACK),browser.Ready()&&!Blocked()&&browser.CanBack());
    EnableWindow(GetDlgItem(window,WEB_FORWARD),browser.Ready()&&!Blocked()&&browser.CanForward());
    EnableWindow(GetDlgItem(window,BROWSER_TOGGLE),browser.Enabled()||!Blocked());
    SetTip(NAV_BROWSER,T(L"Trình duyệt tùy chọn",L"Optional browser"));
    SetTip(WEB_BACK,T(L"Quay lại",L"Back"));SetTip(WEB_FORWARD,T(L"Tiến tới",L"Forward"));SetTip(WEB_RELOAD,T(L"Tải lại trang",L"Reload page"));
    for(const auto& item:std::vector<std::pair<int,const wchar_t*>>{{DIAGNOSTICS_OPEN,page==Page::Presentation?T(L"Chẩn đoán",L"Diagnostics"):T(L"Chẩn đoán lần dừng",L"Last-stop diagnostics")},{BROWSER_DIAGNOSTICS,T(L"Chẩn đoán trình duyệt",L"Browser diagnostics")},
        {DIAGNOSTICS_COPY,T(L"Sao chép báo cáo",L"Copy report")},{DIAGNOSTICS_EXPORT,T(L"Xuất lịch sử lỗi",L"Export error history")},{DIAGNOSTICS_FOLDER,T(L"Thư mục xuất chẩn đoán",L"Diagnostics export folder")},{BROWSER_SLEEP,T(L"Giải phóng RAM tab nền",L"Release background tab RAM")},{DIAGNOSTICS_BACK,T(L"Quay lại",L"Back")},{BROWSER_RETRY,T(L"Khôi phục tab",L"Recover tab")}})SetWindowTextW(GetDlgItem(window,item.first),item.second);
    SendMessageW(webAddress,EM_SETCUEBANNER,TRUE,(LPARAM)T(L"Tìm trên Google hoặc nhập địa chỉ web",L"Search Google or enter a web address"));
    SetWindowTextW(GetDlgItem(window,LAYOUT_MENU),T(L"Bố cục",L"Layout"));
    SetTip(LAYOUT_MENU,T(L"Bố cục: thanh bên, tab, công cụ, trạng thái",L"Layout: activity bar, tabs, toolbar and status bar"));
    SetTip(SHOW_TREE,T(L"Ẩn Explorer - Ctrl+B",L"Hide Explorer - Ctrl+B"));
    UpdateProjectionNoticeCaption();
    SetWindowTextW(GetDlgItem(window, MODE), T(reading ? L"Sửa lời" : L"Đọc", reading ? L"Edit" : L"Read"));
    SetWindowTextW(GetDlgItem(window, NAV_SCRIPT), T(L"Tệp đang mở", L"Open files"));
    SetWindowTextW(GetDlgItem(window, NAV_READ), T(L"Đọc", L"Read"));
    SetWindowTextW(GetDlgItem(window, NAV_HOME), T(L"Trang chủ", L"Home"));
    SetWindowTextW(GetDlgItem(window, NAV_SETTINGS), T(L"Cài đặt", L"Settings"));
    SetWindowTextW(GetDlgItem(window, NAV_PRESENTATION),T(L"Trình chiếu",L"Presentation"));SetWindowTextW(GetDlgItem(window,HOME_PREVIEW),T(L"Trình chiếu",L"Presentation"));
    SetWindowTextW(GetDlgItem(window, OPEN_FILE), T(L"Mở file", L"Open file"));
    SetWindowTextW(GetDlgItem(window, OPEN_DROP), T(L"Mở file", L"Open file"));
    SetWindowTextW(GetDlgItem(window, HOME_SCRIPT), T(L"Lời nhắc", L"Script"));
    SetWindowTextW(GetDlgItem(window, HOME_SETTINGS), T(L"Cài đặt", L"Settings"));
    SetWindowTextW(GetDlgItem(window, VIEW_FILE), T(L"Xem file", L"View file"));
    SetWindowTextW(GetDlgItem(window, FOCUS), T(focusMode?L"Thoát tập trung":L"Tập trung",focusMode?L"Exit focus":L"Focus"));
    SetWindowTextW(GetDlgItem(window, SMALLER), IsImage() ? L"-" : L"A-");
    SetWindowTextW(GetDlgItem(window, LARGER), IsImage() ? L"+" : L"A+");
    SetWindowTextW(GetDlgItem(window, PLAY), T(running ? L"Dừng" : L"Chạy", running ? L"Stop" : L"Start"));
    const wchar_t *speeds[] = {T(L"Chậm", L"Slow"), T(L"Vừa", L"Medium"), T(L"Nhanh", L"Fast")};
    SetWindowTextW(GetDlgItem(window, SPEED), speeds[speed]);
    const auto maskLabel=std::wstring(masked?T(L"Mở lại",L"Show"):T(L"Che",L"Hide"))+L" · "+ShortcutLabel(preferences.Key(PreferenceCommand::Mask));
    SetWindowTextW(GetDlgItem(window,MASK),maskLabel.c_str());
    SetWindowTextW(GetDlgItem(window, TOPMOST), topmost ? T(L"Ghim", L"Pin") : T(L"Thả", L"Free"));
    SetWindowTextW(GetDlgItem(window,PIN_WINDOW),T(topmost?L"Bỏ ghim cửa sổ":L"Ghim cửa sổ trên cùng",topmost?L"Unpin window":L"Pin window on top"));
    SetWindowTextW(GetDlgItem(window, LANGUAGE), english ? L"VI" : L"EN");
    int zoom=IsPdf()?pdfViewer.GetState().zoom:IsCode()?codeViewer.GetState().zoom:IsImage()?imageZoom:fontPoints*100/24;
    std::wstring zoomLabel=std::to_wstring(zoom)+L"%";
    SetWindowTextW(GetDlgItem(window, RESET_ZOOM),page==Page::Settings?T(L"Đặt lại",L"Reset"):zoomLabel.c_str());
    SetWindowTextW(GetDlgItem(window,PDF_PREV),T(L"Trang PDF trước",L"Previous PDF page"));
    SetWindowTextW(GetDlgItem(window,PDF_NEXT),T(L"Trang PDF sau",L"Next PDF page"));
    const auto pdfPageLabel=!Blocked()&&IsPdf()?std::to_wstring(pdfViewer.GetState().page+1)+L" / "+std::to_wstring(pdfViewer.PageCount()):L"";
    SetWindowTextW(GetDlgItem(window,PDF_PAGE),pdfPageLabel.c_str());
    EnableWindow(GetDlgItem(window,PDF_PREV),!Blocked()&&IsPdf()&&pdfViewer.GetState().page>0);
    EnableWindow(GetDlgItem(window,PDF_NEXT),!Blocked()&&IsPdf()&&pdfViewer.GetState().page+1<pdfViewer.PageCount());
    SetTip(PDF_PREV,T(L"Trang PDF trước - Page Up",L"Previous PDF page - Page Up"));
    SetTip(PDF_NEXT,T(L"Trang PDF sau - Page Down",L"Next PDF page - Page Down"));
    SetWindowTextW(GetDlgItem(window, OPEN_FOLDER),T(L"Mở dự án",L"Open project"));
    SetWindowTextW(GetDlgItem(window,SAVE_FILE),T(L"Lưu",L"Save"));
    SetWindowTextW(GetDlgItem(window,RECENT_CLEAR),T(L"Xóa lịch sử",L"Clear history"));
    SetWindowTextW(GetDlgItem(window,RECENT_PREV),T(L"Trang trước",L"Previous page"));SetWindowTextW(GetDlgItem(window,RECENT_NEXT),T(L"Trang sau",L"Next page"));
    SetWindowTextW(GetDlgItem(window,HOME_SETTINGS),T(L"Chi tiết",L"Details"));
    SetWindowTextW(GetDlgItem(window, VERIFY_PRIVACY),T(L"Kiểm tra WGC",page==Page::Presentation?L"Verify WGC":L"Verify WGC privacy"));
    SetWindowTextW(GetDlgItem(window,MIRROR_START),mirror&&mirror->Running()?T(L"Đổi nguồn",L"Change source"):T(L"Chọn nguồn",L"Choose source"));
    SetWindowTextW(GetDlgItem(window,SHARE_DISPLAY),T(L"Màn hình",L"Screen"));
    SetWindowTextW(GetDlgItem(window,SHARE_WINDOW),T(L"Cửa sổ",L"Window"));
    SetWindowTextW(GetDlgItem(window,SHARE_TAB),T(L"Tab nội bộ",L"Built-in tab"));
    SetWindowTextW(GetDlgItem(window,SHARE_CONFIRM),mirror&&mirror->Running()?T(L"Đổi nguồn",L"Switch source"):T(L"Chia sẻ",L"Share"));
    SetWindowTextW(GetDlgItem(window,SHARE_CANCEL),T(L"Hủy",L"Cancel"));
    SetWindowTextW(GetDlgItem(window,SHARE_REFRESH),T(L"Làm mới",L"Refresh"));
    SetWindowTextW(GetDlgItem(window, MIRROR_STOP),T(L"Dừng",L"Stop"));
    SetWindowTextW(GetDlgItem(window,MIRROR_ACTION),T(mirror&&mirror->Running()?L"Dừng trình chiếu":L"Bắt đầu trình chiếu",mirror&&mirror->Running()?L"Stop projection":L"Start projection"));
    SetTip(MIRROR_ACTION,T(mirror&&mirror->Running()?L"Dừng trình chiếu":L"Bắt đầu trình chiếu",mirror&&mirror->Running()?L"Stop projection":L"Start projection"));
    SetTip(VERIFY_PRIVACY,T(mirror&&mirror->Running()?L"Kiểm tra phiên WGC đang chiếu":L"Kiểm tra WGC",mirror&&mirror->Running()?L"Check the active WGC session":L"Verify WGC privacy"));
    SetWindowTextW(GetDlgItem(window, POINTER),T(mirrorPointer?L"Con trỏ: bật":L"Con trỏ: tắt",mirrorPointer?L"Pointer: on":L"Pointer: off"));
    if(page==Page::ShareSources)
        SetWindowTextW(GetDlgItem(window,KEEP_CURSOR_ON_SOURCE),preferences.keepCursorOnSource?
            T(L"Giữ chuột: Bật",L"Mouse lock: On"):T(L"Giữ chuột: Tắt",L"Mouse lock: Off"));
    else if(page==Page::Presentation)
        SetWindowTextW(GetDlgItem(window,KEEP_CURSOR_ON_SOURCE),preferences.keepCursorOnSource?
            T(L"Thả chuột",L"Release mouse"):T(L"Giữ chuột",L"Lock mouse"));
    SetTip(KEEP_CURSOR_ON_SOURCE,T(L"Giữ chuột trên màn có QuietShare khi chia sẻ màn hình, cửa sổ hoặc tab. QuietShare sẽ nhớ lựa chọn này.",
                                  L"Keep the mouse on the QuietShare display when sharing a screen, window or tab. QuietShare remembers this choice."));
    SetWindowTextW(GetDlgItem(window, RELOAD_FILE),T(L"Tải lại",L"Reload"));
    SetWindowTextW(GetDlgItem(window, KEEP_FILE),T(L"Giữ bản đang xem",L"Keep current preview"));
    SetWindowTextW(GetDlgItem(window, INCLUDE_IGNORED),T(projectTree.IncludeIgnored()?L"Ẩn thư mục nặng / ẩn":L"Hiện thư mục nặng / ẩn",projectTree.IncludeIgnored()?L"Ignore heavy / hidden folders":L"Include heavy / hidden folders"));
    for(int id:{OPEN_FOLDER,RELOAD_FILE,KEEP_FILE,INCLUDE_IGNORED,FIND_NEXT,FIND_PREV,FIND_INPUT})
        EnableWindow(GetDlgItem(window,id),!Blocked());
    EnableWindow(GetDlgItem(window,VERIFY_PRIVACY),!masked&&!verifying&&!storageBlocked);
    EnableWindow(GetDlgItem(window,MIRROR_START),!masked&&!verifying&&!storageBlocked);
    if(page==Page::ShareSources)UpdateSharePicker();
    EnableWindow(GetDlgItem(window,MIRROR_ACTION),(mirror&&mirror->Running())||(!masked&&!verifying&&!storageBlocked));
    EnableWindow(GetDlgItem(window,MEETING_RECORD),!shuttingDown&&!transcribing);
    UpdateProjectionStopButton();
    for (int id : {MODE, PLAY, SMALLER, LARGER, SPEED, RESET_ZOOM, NAV_SCRIPT, NAV_READ, OPEN_FILE, OPEN_DROP,
                   HOME_SCRIPT, VIEW_FILE})
        EnableWindow(GetDlgItem(window, id), !Blocked());
    EnableWindow(GetDlgItem(window, SMALLER), !Blocked() && (IsPdf()?pdfViewer.GetState().zoom>25:IsCode()?codeViewer.GetState().zoom>25:IsImage() ? imageZoom > 25 : ActiveTextSize() > 8));
    EnableWindow(GetDlgItem(window, LARGER), !Blocked() && (IsPdf()?pdfViewer.GetState().zoom<400:IsCode()?codeViewer.GetState().zoom<400:IsImage() ? imageZoom < 400 : ActiveTextSize() < 200));
    EnableWindow(GetDlgItem(window, PLAY), !Blocked() && !IsImage() && !IsCode()&&!IsPdf());
    EnableWindow(GetDlgItem(window, SPEED), !Blocked() && !IsImage() && !IsCode()&&!IsPdf());
    UpdateProjectionReadout();
    SetWindowTextW(GetDlgItem(window,THEME_SELECT),ThemeName(preferences.themeId,english));
    SetWindowTextW(GetDlgItem(window,THEME_TOGGLE),T(theme.dark?L"Giao diện sáng":L"Giao diện tối",theme.dark?L"Light appearance":L"Dark appearance"));
    SetTip(THEME_TOGGLE,T(L"Đổi sáng / tối",L"Switch light / dark appearance"));
    for(const auto& label:std::vector<std::pair<int,const wchar_t*>>{{PDF_TOOLS,T(L"Công cụ PDF",L"PDF tools")},{PDF_GOTO,T(L"Đến trang",L"Go to page")},
        {CUE_PREV,T(L"Phần trước",L"Previous section")},{CUE_NEXT,T(L"Phần sau",L"Next section")},{CUE_LINK,T(L"Gắn trang",L"Link page")},
        {CUE_SYNC,T(readingTools.sync?L"Tự: bật":L"Tự: tắt",readingTools.sync?L"Sync on":L"Sync off")},{CUE_SMALLER,L"A-"},{CUE_LARGER,L"A+"}}){
        SetWindowTextW(GetDlgItem(window,label.first),label.second);SetTip(label.first,label.second);}

    for(const auto& label:std::vector<std::pair<int,const wchar_t*>>{
        {QUICK_SWITCH,T(L"Chuyển nhanh - Ctrl+K",L"Quick switch - Ctrl+K")},{QUICK_OPEN,T(L"Mở",L"Open")},
        {QUICK_BACK,T(L"Quay lại",L"Back")},{SET_LIBRARY,T(L"Bộ thuyết trình",L"Presentation sets")},
        {SET_SAVE,T(L"Lưu bộ",L"Save set")},{SET_DELETE,T(L"Xóa bộ",L"Delete set")},
        {REFRESH_DISPLAYS,T(L"Làm mới",L"Refresh")},{PROJECTION_HELP,T(recoveryVisible?L"Quay lại":L"Hướng xử lý",recoveryVisible?L"Back":L"Recovery")},
        {PREVIEW_TOGGLE,T(previewEnabled&&!recoveryVisible?L"Ẩn xem trước":L"Hiện xem trước",previewEnabled&&!recoveryVisible?L"Hide preview":L"Show preview")}}){
        SetWindowTextW(GetDlgItem(window,label.first),label.second);SetTip(label.first,label.second);}
    SetWindowTextW(GetDlgItem(window,QUICK_LABEL),T(L"Tìm kiếm",L"Search"));
    SetWindowTextW(GetDlgItem(window,SET_LABEL),T(L"Tên bộ",L"Name"));
    if(TextOf(GetDlgItem(window,WORKSPACE_STATUS))!=workspaceNotice)SetWindowTextW(GetDlgItem(window,WORKSPACE_STATUS),workspaceNotice.c_str());
    SendMessageW(quickInput,EM_SETCUEBANNER,TRUE,reinterpret_cast<LPARAM>(T(L"Tìm tài liệu, tab hoặc lệnh...",L"Find a document, tab or command...")));
    SendMessageW(setName,EM_SETCUEBANNER,TRUE,reinterpret_cast<LPARAM>(T(L"Tên bộ thuyết trình",L"Presentation name")));
    SetWindowTextW(GetDlgItem(window,TEXT_WEIGHT),preferences.textWeight==700?T(L"Đậm",L"Bold"):preferences.textWeight==600?T(L"Vừa",L"Semibold"):T(L"Thường",L"Regular"));
    if(page==Page::Content) {
        SetWindowTextW(GetDlgItem(window,WRAP),T(L"Xuống dòng",L"Word wrap"));
        EnableWindow(GetDlgItem(window,WRAP),!Blocked()&&!IsImage()&&!IsPdf());
        EnableWindow(GetDlgItem(window,TEXT_WEIGHT),!Blocked()&&!IsCode()&&!IsImage()&&!IsPdf());
    }
    SetTip(SIZE_INPUT,T(L"Cỡ chữ (pt). Enter để áp dụng",L"Text size (pt). Enter to apply"));
    SetTip(TEXT_WEIGHT,T(L"Độ đậm chữ: thường / vừa / đậm",L"Text weight: regular / semibold / bold"));
    SetTip(WRAP,T(L"Bật / tắt tự xuống dòng",L"Toggle word wrap"));
    if(page==Page::Settings) {
        const wchar_t* compactVi[]={L"Giao diện",L"Đọc / tệp",L"Bố cục",L"Chiếu",L"Phím tắt",L"Web",L"Họp",L"Dữ liệu"};
    const wchar_t* compactEn[]={L"Appearance",L"Reading",L"Workspace",L"Projection",L"Shortcuts",L"Browser",L"Meetings",L"Data"};
    for(int i=0;i<8;++i){SetWindowTextW(GetDlgItem(window,SettingsCategoryIds[i]),settingsWide?T(SettingsCategoryVi[i],SettingsCategoryEn[i]):T(compactVi[i],compactEn[i]));SetTip(SettingsCategoryIds[i],T(SettingsCategoryVi[i],SettingsCategoryEn[i]));}
        SetWindowTextW(GetDlgItem(window,SETTINGS_CATEGORY),T(SettingsCategoryVi[settingsCategory],SettingsCategoryEn[settingsCategory]));
        SetWindowTextW(GetDlgItem(window,SETTINGS_ADVANCED),T(settingsAdvanced?L"Thu gọn nâng cao":L"Nâng cao",settingsAdvanced?L"Hide advanced":L"Advanced"));
        SetWindowTextW(GetDlgItem(window,THEME_DARK),T(L"Tối",L"Dark"));SetWindowTextW(GetDlgItem(window,THEME_LIGHT),T(L"Sáng",L"Light"));
        SetWindowTextW(GetDlgItem(window,PROFILE_SELECT),ProfileName(selectedProfile));
        SetWindowTextW(GetDlgItem(window,PROFILE_SAVE),T(L"Lưu hiện tại",L"Save current"));SetWindowTextW(GetDlgItem(window,PROFILE_APPLY),T(L"Áp dụng",L"Apply"));
        EnableWindow(GetDlgItem(window,PROFILE_SAVE),!Blocked()&&!profilesUnavailable);EnableWindow(GetDlgItem(window,PROFILE_APPLY),!Blocked()&&!profilesUnavailable&&workspaceProfiles.slots[selectedProfile].saved);
        if(opacityInput&&GetFocus()!=opacityInput){updatingOpacity=true;SetWindowTextW(opacityInput,std::to_wstring(preferences.opacityPercent).c_str());updatingOpacity=false;}
        if(iconSizeInput&&GetFocus()!=iconSizeInput){updatingIconSize=true;SetWindowTextW(iconSizeInput,std::to_wstring(preferences.iconSize).c_str());updatingIconSize=false;}
        EnableWindow(GetDlgItem(window,OPACITY_LESS),preferences.opacityPercent>40);
        EnableWindow(GetDlgItem(window,OPACITY_MORE),preferences.opacityPercent<100);
        EnableWindow(GetDlgItem(window,ICON_SMALLER),preferences.iconSize>12);
        EnableWindow(GetDlgItem(window,ICON_LARGER),preferences.iconSize<24);
        SetWindowTextW(GetDlgItem(window,RESET_PREFERENCES),T(L"Khôi phục mặc định",L"Restore defaults"));
        const wchar_t* keyNamesVi[]={L"Che / mở nội dung",L"Gọi cửa sổ",L"Kiểm tra WGC",L"Bắt đầu / dừng chiếu",L"Tập trung",L"Mở file",L"Mở thư mục",L"Ẩn / hiện Explorer",L"Soạn / đọc",L"Cuộn tự động"};
        const wchar_t* keyNamesEn[]={L"Hide / reveal content",L"Recall window",L"Verify WGC",L"Start / stop projection",L"Focus",L"Open files",L"Open folder",L"Toggle Explorer",L"Edit / read",L"Auto-scroll"};
        for(size_t i=0;i<preferences.shortcuts.size();++i){
            const std::wstring label=capturingShortcut==(int)i?T(L"Nhấn phím...",L"Press shortcut..."):ShortcutLabel(preferences.shortcuts[i]);
            SetWindowTextW(GetDlgItem(window,SHORTCUT_FIRST+(int)i),label.c_str());
            SetTip(SHORTCUT_FIRST+(int)i,T(keyNamesVi[i],keyNamesEn[i]));
        }
        SetWindowTextW(GetDlgItem(window,LANGUAGE),english?L"English":L"Tiếng Việt");
        SetWindowTextW(GetDlgItem(window,TRANSCRIPTION_LANGUAGE),preferences.transcriptionLanguage==1?T(L"Tiếng Anh",L"English"):T(L"Tiếng Việt",L"Vietnamese"));
        for(const auto setting:std::vector<std::pair<int,bool>>{{TOPMOST,topmost},{SHOW_ACTIVITY,activityVisible},{SHOW_TREE,treeVisible},
            {SHOW_TABS,tabsVisible},{SHOW_TOOLBAR,toolbarVisible},{SHOW_STATUS,statusVisible},{INCLUDE_IGNORED,projectTree.IncludeIgnored()},
            {BROWSER_TOGGLE,browser.Enabled()},{POINTER,mirrorPointer},{KEEP_CURSOR_ON_SOURCE,preferences.keepCursorOnSource},
            {WRAP,IsCode()?codeViewer.GetState().wrap:documents.Active().state.wrap},
            {BROWSER_MUTED,preferences.browserMuted},{BROWSER_CAMERA,preferences.browserAllowCamera},
            {BROWSER_MICROPHONE,preferences.browserAllowMicrophone},{SCRIPT_TAB_LABELS,preferences.numberedDocumentTabs},
            {BROWSER_TAB_LABELS,preferences.numberedBrowserTabs},{MEETING_TRANSCRIBE,meetingSettings.transcriptionEnabled}}) {
            std::wstring text=T(setting.second?L"Bật":L"Tắt",setting.second?L"On":L"Off");
            for(const auto& line:settingsLines)if(line.control==setting.first){text=line.text+L": "+text;break;}
            SetWindowTextW(GetDlgItem(window,setting.first),text.c_str());
        }
        SetWindowTextW(GetDlgItem(window,MEETING_PROVIDER),MeetingProviderLabel(meetingSettings.provider,english).c_str());
        SetWindowTextW(GetDlgItem(window,MEETING_OUTPUT),MeetingExportLabel(meetingSettings.exportMode,english));
        SetWindowTextW(GetDlgItem(window,MEETING_DIRECTORY),meetingSettings.outputDirectory.c_str());
        SetTip(MEETING_DIRECTORY,meetingSettings.outputDirectory.c_str());
        SetWindowTextW(GetDlgItem(window,MEETING_IMPORT),T(L"Nhập transcript Teams / Zoom / Meet",L"Import Teams / Zoom / Meet transcript"));
        const std::pair<int,COLORREF> customColors[]={{CUSTOM_BACKGROUND,customThemeColors.background},{CUSTOM_PANEL,customThemeColors.panel},
            {CUSTOM_TEXT,customThemeColors.text},{CUSTOM_ACCENT,customThemeColors.accent}};
        for(const auto [id,color]:customColors)SetWindowTextW(GetDlgItem(window,id),ColorHex(color).c_str());
        SetWindowTextW(GetDlgItem(window,RESET_LAYOUT),T(L"Đặt lại",L"Reset"));
        EnableWindow(GetDlgItem(window,WRAP),!Blocked()&&!IsImage()&&!IsPdf());
        EnableWindow(GetDlgItem(window,SPEED),!Blocked());
    }
    SetWindowTextW(GetDlgItem(window,OPEN_DISPLAY_SETTINGS),T(L"Thiết lập màn hình",L"Display settings"));
    if(sizeInput){EnableWindow(sizeInput,!Blocked());SyncSizeInput();}
    SetTip(SPEED, T(L"Chọn tốc độ cuộn", L"Choose scrolling speed"));
    SetTip(SMALLER, T(L"Giảm cỡ chữ - Ctrl+-", L"Smaller text - Ctrl+-"));
    SetTip(LARGER, T(L"Tăng cỡ chữ - Ctrl++", L"Larger text - Ctrl++"));
    SetTip(RESET_ZOOM, IsImage() ? T(L"Vừa khung - Ctrl+0", L"Fit to window - Ctrl+0")
                                : IsCode() ? T(L"Cỡ chữ mặc định 14 pt - Ctrl+0", L"Default size 14 pt - Ctrl+0")
                                           : T(L"Cỡ chữ mặc định 24 pt - Ctrl+0", L"Default size 24 pt - Ctrl+0"));
    SetTip(LANGUAGE, english ? L"Chuyển sang tiếng Việt" : L"Switch to English");
    SetTip(NAV_HOME, T(L"Trang chủ", L"Home"));
    SetTip(OPEN_DROP,T(L"Mở file hoặc kéo file vào cửa sổ này",L"Open a file or drop it here"));
    SetTip(HOME_SETTINGS,T(L"Mở cài đặt trình chiếu",L"Open presentation settings"));
    SetTip(NAV_SETTINGS, T(L"Cài đặt", L"Settings"));
    SetTip(NAV_PRESENTATION,T(L"Trình chiếu và xem trước",L"Presentation and preview"));SetTip(HOME_PREVIEW,T(L"Mở trình chiếu và xem trước",L"Open presentation and preview"));
    SetTip(NAV_SCRIPT,T(L"Tệp đang mở. Nhấp phải để chọn tệp hoặc soạn lời nhắc",L"Open files. Right-click to switch files or compose a script"));
    SetTip(OVERFLOW,T(L"Các lệnh và tab khác",L"More commands and tab actions"));
    SetTip(FIND_PREV,T(L"Kết quả trước",L"Previous match"));
    SetTip(FIND_NEXT,T(L"Kết quả sau - Enter",L"Next match - Enter"));
    SetTip(FIND_CLOSE,T(L"Đóng tìm kiếm - Esc",L"Close find - Esc"));
    static std::array<std::wstring,PreferenceCommandCount> currentTips;
    const int tipIds[]={MASK,PIN_WINDOW,VERIFY_PRIVACY,MIRROR_ACTION,FOCUS,OPEN_FILE,OPEN_FOLDER,SHOW_TREE,MODE,PLAY};
    const wchar_t* vi[]={L"Che / mở nội dung",L"Ghim cửa sổ. Gọi lại",L"Kiểm tra WGC",L"Bắt đầu / dừng chiếu",L"Tập trung",L"Mở file",L"Mở thư mục",L"Ẩn / hiện Explorer",L"Soạn / đọc",L"Cuộn tự động"};
    const wchar_t* en[]={L"Hide / reveal content",L"Pin window. Recall",L"Verify WGC",L"Start / stop projection",L"Focus",L"Open files",L"Open folder",L"Toggle Explorer",L"Edit / read",L"Auto-scroll"};
    for(unsigned i=0;i<PreferenceCommandCount;++i){
        currentTips[i]=std::wstring(T(vi[i],en[i]))+L" - "+ShortcutLabel(preferences.shortcuts[i]);
        if(i<2&&!qa&&!globalHotkeys.Registered(static_cast<PreferenceCommand>(i)))currentTips[i]+=T(L" (chỉ trong ứng dụng; phím toàn hệ thống chưa khả dụng)",L" (app only; global binding unavailable)");
        SetTip(tipIds[i],currentTips[i].c_str());
    }
    SetTip(TOPMOST,currentTips[1].c_str());
    SetTip(NAV_READ,currentTips[8].c_str());
    for (HWND button : buttons)
        InvalidateRect(button, nullptr, FALSE);
    UpdateQuickActions();UpdateMeetingReadout();
    InvalidateRect(window, nullptr, FALSE);
}
void Pause()
{
    running = false;
    KillTimer(window, SCROLL_TIMER);
    scrollRemainder = 0;
    UpdateButtons();
}
bool CanRefreshBrowserUi(bool layout)
{
    if(layout)return page==Page::Browser||(page==Page::Settings&&settingsCategory==5)||page==Page::Quick;
    return page==Page::Browser&&tabsVisible&&!preferences.numberedBrowserTabs&&!IsIconic(window)&&!Blocked();
}
void UpdateBrowserTabBar()
{
    std::vector<TabVisual> webTabs;
    if(!Blocked()) {
        size_t number=1;
        for(const auto& tab:browser.Tabs()) {
            std::wstring name=preferences.numberedBrowserTabs?
                std::wstring(L"Tab ")+std::to_wstring(number):
                tab.title.empty()?T(tab.loading?L"Đang mở…":L"Tab mới",tab.loading?L"Opening…":L"New tab"):tab.title;
            if(mirror&&mirror->Running()&&tab.id==tabProjection.id)
                name=T(L"Đang chia sẻ · ",L"Sharing · ")+name;
            webTabs.push_back({tab.id,name,tab.address,0,false});
            ++number;
        }
    }
    browserTabBar.Update(std::move(webTabs),browser.ActiveTabId(),!Blocked(),english,dpi,uiFont);
}
void UpdateDocumentBar()
{
    std::vector<TabVisual> tabs;
    if(!Blocked()) {
        size_t number=1;
        for(const auto &doc:documents.Items()) if(doc->id!=0) {
            const std::wstring name=preferences.numberedDocumentTabs?
                std::wstring(L"Tab ")+std::to_wstring(number):
                doc->displayName+(doc->dirty?L" *":L"");
            tabs.push_back({doc->id,name,doc->canonicalPath,(int)doc->type,false});
            ++number;
        }
    }
    documentBar.Update(std::move(tabs),documents.Active().id,!Blocked(),english,dpi,uiFont);
    UpdateBrowserTabBar();
}
void ClipSettingsControls(bool redraw=true)
{
    for(HWND control:clippedSettingsControls) {
        RECT bounds{};GetWindowRect(control,&bounds);MapWindowPoints(nullptr,window,(POINT*)&bounds,2);
        RECT clip{};IntersectRect(&clip,&bounds,&settingsViewport);
        HRGN region=CreateRectRgn(std::max(0L,clip.left-bounds.left),std::max(0L,clip.top-bounds.top),
            std::max(0L,clip.right-bounds.left),std::max(0L,clip.bottom-bounds.top));
        if(region&&!SetWindowRgn(control,region,redraw))DeleteObject(region);
    }
}
void Layout()
{
    if(!window || !editor) return;
    if(sharePickerOpen&&page!=Page::ShareSources)ReleaseSharePicker(false);
    if(Blocked())EnumThreadWindows(GetCurrentThreadId(),[](HWND popup,LPARAM owner)->BOOL {
        wchar_t name[64]{};GetClassNameW(popup,name,64);
        if(GetWindow(popup,GW_OWNER)==(HWND)owner&&wcscmp(name,L"QuietShareToolMenu")==0) {
            SendMessageW(popup,WM_CLOSE,0,0);
        }
        return TRUE;
    },(LPARAM)window);
    if(IsIconic(window)) {
        // Preserve viewer bounds and scroll state while Windows gives the
        // minimized owner an off-screen rectangle. Projection has its own HWND.
        if(GetCapture()==settingsScroll)SendMessageW(settingsScroll,WM_CANCELMODE,0,0);
        if(GetCapture()==window){ReleaseCapture();splitterDragging=splitterHovered=false;SaveLayoutPreferences();}
        browser.Show(false);documentHost.Hide();if(mirror)mirror->SetPreviewWindow(nullptr);ShowWindow(projectionPreview,SW_HIDE);SendMessageW(tooltips,TTM_POP,0,0);
        renderedSafe=!Blocked();UpdateButtons();UpdateMirrorTimer();return;
    }
    if(page!=Page::Settings&&GetCapture()==settingsScroll)SendMessageW(settingsScroll,WM_CANCELMODE,0,0);
    if(page!=Page::Settings)settingsWheelRemainder=0;
    for(HWND control:clippedSettingsControls)SetWindowRgn(control,nullptr,FALSE);
    clippedSettingsControls.clear();settingsLines.clear();numericSettings.clear();settingsSizeHint={};settingsViewport={};
    LONG_PTR style=GetWindowLongPtrW(window,GWL_STYLE);
    bool caption=(style&WS_CAPTION)==WS_CAPTION;
    if(caption==focusMode) {
        SetWindowLongPtrW(window,GWL_STYLE,focusMode?style&~WS_CAPTION:style|WS_CAPTION);
        SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
    }
    RECT client{};GetClientRect(window,&client);
    int width=MulDiv(client.right,96,dpi),height=MulDiv(client.bottom,96,dpi);
    // Keep the full document and browser viewport available while working.
    compactUi=width<750||height<400||
        (page!=Page::Home&&page!=Page::Presentation&&page!=Page::ShareSources);
    railWidth=focusMode||!activityVisible?0:compactUi?COMPACT_SIDEBAR:NORMAL_SIDEBAR;
    int gutter=8;
    contentLeft=railWidth+gutter;contentRight=width-gutter;
    std::vector<HWND> visibleControls;
    auto reveal=[&](HWND control){visibleControls.push_back(control);};
    fontLabelRect={};explorerRect={};splitterRect={};pdfRailRect={};cueRect={};
    const int bottom=height-(!focusMode&&statusVisible?20:4);
    auto move=[&](int id,int left,int top,int w,int h=32){
        HWND child=GetDlgItem(window,id);MoveWindow(child,S(left),S(top),S(w),S(h),FALSE);reveal(child);
    };
    if(!focusMode&&activityVisible) {
        const int inset=compactUi?6:10;
        const int step=compactUi?std::clamp((height-66)/7,24,40):std::min(44,(height-126)/7);
        const int itemHeight=std::min(compactUi?36:40,step-4);
        int y=compactUi?8:58;
        auto railItem=[&](int id){
            move(id,inset,y,railWidth-2*inset,itemHeight);y+=step;
        };
        for(int id:{NAV_HOME,NAV_SCRIPT,NAV_BROWSER,NAV_PRESENTATION,NAV_MEETING})railItem(id);
        railDividerY=y+(compactUi?1:7);
        y+=compactUi?6:18;
        // The projection board already has the verification control in its toolbar.
        if(page!=Page::Presentation)railItem(VERIFY_PRIVACY);
        if(page!=Page::ShareSources||(mirror&&mirror->Running()))railItem(MIRROR_ACTION);
        move(NAV_SETTINGS,inset,height-(compactUi?40:52),railWidth-2*inset,compactUi?32:40);
    }
    contentCardRect={S(contentLeft),S(48),S(contentRight),S(bottom)};
    if(page==Page::Content || focusMode) {
        int left=contentLeft;
        if(!focusMode && treeVisible && !projectTree.Root().empty() && !Blocked()) {
            const int treeWidth=std::clamp(explorerWidth,112,std::max(112,contentRight-left-192));
            explorerRect={S(left),S(4),S(left+treeWidth),S(bottom)};
            MoveWindow(projectTree.Handle(),S(left+4),S(40),S(treeWidth-8),S(std::max(80,bottom-44)),FALSE);
            reveal(projectTree.Handle());move(SHOW_TREE,left+treeWidth-28,6,24,24);
            splitterRect={S(left+treeWidth),S(4),S(left+treeWidth+8),S(bottom)};left+=treeWidth+8;
        }
        contentLeft=left;
        int x=contentRight;
        auto action=[&](int id,int w=24){x-=w;move(id,x,2,w,24);};
        action(OVERFLOW);action(MASK);action(FOCUS);action(PIN_WINDOW);
        if(viewingFile&&preferences.allowFileEditing&&!IsImage()&&!IsPdf())action(SAVE_FILE,52);
        if(!focusMode)action(LAYOUT_MENU);
        if(!focusMode&&tabsVisible) {
            MoveWindow(documentBar.Window(),S(contentLeft),0,S(std::max(64,x-contentLeft-4)),S(28),FALSE);
            reveal(documentBar.Window());
        }
        int bodyTop=32;
        if(IsPdf()||(!focusMode&&toolbarVisible)) {
            int toolX=contentLeft,toolY=30;
            auto tool=[&](int id,int w){
                if(toolX+w>contentRight){toolX=contentLeft;toolY+=28;}
                move(id,toolX,toolY,w,24);toolX+=w+4;
            };
            if(IsPdf()) {tool(PDF_PREV,24);tool(PDF_PAGE,84);tool(PDF_NEXT,24);tool(PDF_TOOLS,24);}
            if(!focusMode&&toolbarVisible) {
            tool(SMALLER,24);
            if(!IsCode()&&!IsImage()&&!IsPdf())tool(SIZE_INPUT,44);
            else tool(RESET_ZOOM,44);
            tool(LARGER,24);
            if(!IsCode()&&!IsImage()&&!IsPdf())tool(TEXT_WEIGHT,60);
            tool(THEME_SELECT,160);
            if(!IsImage()&&!IsPdf())tool(WRAP,84);
            if(!IsCode()&&!IsImage()&&!IsPdf())tool(RESET_ZOOM,44);
            tool(OPEN_FILE,24);
            if(!viewingFile)tool(MODE,24);
            if(reading&&!viewingFile)tool(PLAY,24);
            }
            bodyTop=toolY+30;
        }
        contentCardRect={S(contentLeft),S(bodyTop),S(contentRight),S(bottom)};
        if(findVisible && !reloadPending && !Blocked()) {
            int y=bodyTop, inputWidth=std::max(80,contentRight-contentLeft-104);
            MoveWindow(findInput,S(contentLeft),S(y),S(inputWidth),S(28),TRUE);reveal(findInput);
            move(FIND_PREV,contentRight-96,y,28,28);move(FIND_NEXT,contentRight-64,y,28,28);move(FIND_CLOSE,contentRight-32,y,28,28);
            contentCardRect.top=S(bodyTop+36);
        }
        if(reloadPending && !Blocked()) {
            const int w=std::min(112,(contentRight-contentLeft-8)/2);
            move(RELOAD_FILE,contentLeft,bodyTop,w,28);move(KEEP_FILE,contentLeft+w+8,bodyTop,contentRight-contentLeft-w-8,28);
            contentCardRect.top=S(bodyTop+36);
        }
    }
    else if(page==Page::Home) {
        const int padding=width<620?10:20,available=contentRight-contentLeft;
        const int homeWidth=std::min(800,available-padding*2);
        contentLeft+=(available-homeWidth)/2;contentRight=contentLeft+homeWidth;
        homeCompact=height<460;homeRowHeight=homeCompact?42:56;
        const int actionTop=homeCompact?44:64,actionHeight=homeCompact?34:44;
        const int gap=homeWidth<440?6:10,unit=(homeWidth-2*gap)/3;
        move(OPEN_DROP,contentLeft,actionTop,unit,actionHeight);
        move(OPEN_FOLDER,contentLeft+unit+gap,actionTop,unit,actionHeight);
        move(HOME_PREVIEW,contentLeft+2*(unit+gap),actionTop,homeWidth-2*(unit+gap),actionHeight);

        // Reserve the update and protection controls before sizing the history list.
        const int updateTop=bottom-(homeCompact?42:54),updateWidth=homeWidth>=460?188:homeWidth;
        move(SOFTWARE_UPDATE,contentLeft,updateTop,updateWidth,homeCompact?34:38);
        if(homeWidth>updateWidth) {
            const int w=homeWidth-updateWidth-14,h=homeCompact?34:38;
            const auto status=SoftwareUpdateStatus(softwareUpdater.Snapshot());
            RECT measure{0,0,S(w),0};
            HDC dc=GetDC(window);auto old=SelectObject(dc,metaFont);
            DrawTextW(dc,status.c_str(),-1,&measure,DT_CALCRECT|DT_WORDBREAK|DT_NOPREFIX);
            SelectObject(dc,old);ReleaseDC(window,dc);
            const int offset=std::max(0,(h-MulDiv(measure.bottom,96,dpi))/2);
            move(SOFTWARE_UPDATE_STATUS,contentLeft+updateWidth+14,updateTop+offset,w,h-offset);
        }
        const int protectionTop=updateTop-(homeCompact?90:120);
        homeProtectionRect={S(contentLeft),S(protectionTop),S(contentRight),S(updateTop-(homeCompact?8:14))};
        move(HOME_SETTINGS,contentRight-82,protectionTop+5,74,28);
        if(!activityVisible)move(VERIFY_PRIVACY,contentRight-204,protectionTop+5,118,28);
        const int recentTop=actionTop+actionHeight+(homeCompact?42:58);
        homeRecentVisible=protectionTop-recentTop>=homeRowHeight+8;
        homeRecentRect={S(contentLeft),S(recentTop),S(contentRight),S(std::max(recentTop,protectionTop-8))};
        recentRows=std::clamp(MulDiv(homeRecentRect.bottom-homeRecentRect.top,96,dpi)/homeRowHeight,0,6);
        for(int i=0;i<6;++i)SetWindowTextW(GetDlgItem(window,RECENT_FIRST+i*3),L"");
        if(recentOffset>=recentWorkspace.entries.size())recentOffset=0;
        if(homeRecentVisible&&!Blocked()&&!recentWorkspace.entries.empty()){
            move(RECENT_CLEAR,contentRight-96,recentTop-34,96,30);
            if(recentOffset||recentWorkspace.entries.size()>static_cast<size_t>(recentRows)){
                move(RECENT_PREV,contentRight-166,recentTop-34,30,30);
                move(RECENT_NEXT,contentRight-132,recentTop-34,30,30);
            }
        }
        EnableWindow(GetDlgItem(window,RECENT_PREV),!Blocked()&&recentOffset>0);
        EnableWindow(GetDlgItem(window,RECENT_NEXT),!Blocked()&&recentRows>0&&recentOffset+recentRows<recentWorkspace.entries.size());
        EnableWindow(GetDlgItem(window,RECENT_CLEAR),!Blocked()&&!recentWorkspace.entries.empty());
        if(!Blocked())for(int i=0;i<recentRows&&recentOffset+i<recentWorkspace.entries.size();++i){
            const auto& entry=recentWorkspace.entries[recentOffset+i];
            SetWindowTextW(GetDlgItem(window,RECENT_FIRST+i*3),entry.path.substr(entry.path.find_last_of(L"\\/")+1).c_str());
            SetWindowTextW(GetDlgItem(window,RECENT_FIRST+i*3+1),T(entry.pinned?L"Bỏ ghim":L"Ghim",entry.pinned?L"Unpin":L"Pin"));
            const int y=recentTop+i*homeRowHeight;
            move(RECENT_FIRST+i*3,contentLeft+4,y+2,contentRight-contentLeft-82,homeRowHeight-4);
            move(RECENT_FIRST+i*3+1,contentRight-74,y+(homeRowHeight-28)/2,32,28);
            move(RECENT_FIRST+i*3+2,contentRight-38,y+(homeRowHeight-28)/2,32,28);
        }
    }
    else if(page==Page::Settings) {
        settingsWide=contentRight-contentLeft>=700&&height>=440;
        const int navWidth=158,compactColumns=contentRight-contentLeft>=680?8:4;
        if(settingsWide){for(int i=0;i<8;++i)move(SettingsCategoryIds[SettingsCategoryOrder[i]],contentLeft,48+i*38,navWidth,34);}
        else {const int columns=compactColumns,gap=4,cell=(contentRight-contentLeft-gap*(columns-1))/columns;
            for(int i=0;i<8;++i)move(SettingsCategoryIds[SettingsCategoryOrder[i]],contentLeft+(i%columns)*(cell+gap),48+(i/columns)*32,cell,28);}
        const int available=contentRight-contentLeft-(settingsWide?navWidth+26:0);
        const int formWidth=std::min(660,available),formLeft=contentLeft+(settingsWide?navWidth+26:0)+(available-formWidth)/2;
        const int formTop=settingsWide?48:56+((8+compactColumns-1)/compactColumns)*32;
        settingsViewport={S(formLeft),S(formTop),S(formLeft+formWidth-18),S(bottom)};
        settingsCardRect=settingsViewport;
        const int left=formLeft,right=formLeft+formWidth-26;
        const bool stacked=right-left<420;
        int y=formTop+4-settingsOffset;
        auto heading=[&](const wchar_t* vn,const wchar_t* en){
            settingsLines.push_back({T(vn,en),{S(left),S(y),S(right),S(y+24)},true});y+=34;
        };
        auto row=[&](const wchar_t* vn,const wchar_t* en,int id,int valueWidth=112,int height=44){
            valueWidth=std::min(valueWidth,SettingsSwitch(id)?90:std::max(96,stacked?(right-left)*3/5:(right-left)/2));
            settingsLines.push_back({T(vn,en),{S(left),S(y),S(right-valueWidth-16),S(y+32)},false,id});
            move(id,right-valueWidth,y,valueWidth,id==SOURCE_MONITOR||id==DEST_MONITOR?160:32);
            clippedSettingsControls.push_back(GetDlgItem(window,id));y+=std::max(height,44);
            settingsLines.push_back({L"",{S(left),S(y-8),S(right),S(y-7)},false,-4});
        };
        auto number=[&](int id,int minus,int plus,int x){
            numericSettings.push_back({GetDlgItem(window,id),minus,plus,{S(x),S(y),S(x+128),S(y+32)}});
            move(minus,x+2,y+2,28,28);move(id,x+34,y+2,60,28);move(plus,x+98,y+2,28,28);
            for(int child:{minus,id,plus})clippedSettingsControls.push_back(GetDlgItem(window,child));
        };
        auto numberRow=[&](const wchar_t* vn,const wchar_t* en,int id,int minus,int plus){
            settingsLines.push_back({T(vn,en),{S(left),S(y),S(right-144),S(y+32)},false,id});
            number(id,minus,plus,right-128);y+=56;
            settingsLines.push_back({L"",{S(left),S(y-8),S(right),S(y-7)},false,-4});
        };
        if(settingsCategory==0) {
        heading(L"Giao diện",L"Appearance");
        if(height>=400){settingsLines.push_back({L"",{S(left),S(y),S(right),S(y+60)},false,-3});y+=72;}
        row(L"Chủ đề màu",L"Color theme",THEME_SELECT,180);
        move(THEME_DARK,left,y,72,28);move(THEME_LIGHT,left+80,y,72,28);y+=36;
        for(int id:{THEME_DARK,THEME_LIGHT})clippedSettingsControls.push_back(GetDlgItem(window,id));
        row(L"Ngôn ngữ",L"Language",LANGUAGE,128);
        y+=8;heading(L"Cửa sổ",L"Window");
        row(L"Ghim cửa sổ",L"Always on top",TOPMOST);
        row(L"Nhớ kích thước cửa sổ",L"Remember window size",REMEMBER_SIZE);
        row(L"",L"",SETTINGS_ADVANCED,180);
        if(settingsAdvanced){
        numberRow(L"Độ mờ cửa sổ (%)",L"Window opacity (%)",OPACITY_INPUT,OPACITY_LESS,OPACITY_MORE);
        numberRow(L"Kích thước icon (px)",L"Icon size (px)",ICON_SIZE_INPUT,ICON_SMALLER,ICON_LARGER);
        settingsLines.push_back({T(L"40-100%. Áp dụng cho cửa sổ điều khiển, kể cả chữ. Màn hình chiếu không đổi.",L"40-100%. Applies to the control window, including text. Projection stays opaque."),{S(left),S(y),S(right),S(y+56)},false});y+=64;
        heading(L"Theme tự thiết kế",L"Custom theme");
        row(L"Màu nền",L"Background color",CUSTOM_BACKGROUND,128);
        row(L"Màu bảng",L"Panel color",CUSTOM_PANEL,128);
        row(L"Màu chữ",L"Text color",CUSTOM_TEXT,128);
        row(L"Màu nhấn",L"Accent color",CUSTOM_ACCENT,128);
        row(L"Khôi phục màu theme mặc định",L"Reset custom colors",CUSTOM_RESET,180);
        row(L"",L"",RESET_PREFERENCES,180);
        }
        }
        if(settingsCategory==1) {
        heading(L"Đọc nội dung",L"Reading");
        row(L"Cho phép sửa file văn bản / code",L"Allow text / code editing",ALLOW_EDIT);
        const int valueLeft=stacked?left:right-204;
        settingsLines.push_back({IsCode()||IsImage()||IsPdf()?T(L"Thu/phóng (%)",L"Zoom (%)"):T(L"Cỡ chữ (pt)",L"Text size (pt)"),
            {S(left),S(y),S(stacked?right:valueLeft-12),S(y+(stacked?26:32))},false,SIZE_INPUT});
        if(stacked)y+=30;
        number(SIZE_INPUT,SMALLER,LARGER,valueLeft);move(RESET_ZOOM,right-68,y,68,32);
        clippedSettingsControls.push_back(GetDlgItem(window,RESET_ZOOM));
        settingsSizeHint={S(left),S(y+36),S(right),S(y+60)};y+=72;
        row(L"Độ đậm chữ",L"Text weight",TEXT_WEIGHT);
        row(L"Tốc độ lời nhắc",L"Script scrolling",SPEED);
        row(L"Tự xuống dòng",L"Word wrap",WRAP);
        }
        if(settingsCategory==6) {
        heading(L"Cuộc họp",L"Meetings");
        row(L"Tự chép lời sau khi ghi âm",L"Transcribe after recording",MEETING_TRANSCRIBE);
        row(L"Ngôn ngữ chép lời",L"Transcription language",TRANSCRIPTION_LANGUAGE,180);
        row(L"Mô hình Whisper cục bộ",L"Local Whisper model",SPEECH_MODEL,180);
        row(L"Cài bộ nhận dạng tùy chọn",L"Install optional recognizer",SPEECH_SETUP,180);
        row(L"Nền tảng cuộc họp",L"Meeting platform",MEETING_PROVIDER,200);
        row(L"Kiểu xuất cuộc họp",L"Meeting export",MEETING_OUTPUT,250);
        row(L"Thư mục lưu WAV / transcript",L"WAV / transcript folder",MEETING_DIRECTORY,260);
        row(L"Transcript có sẵn từ Teams / Zoom / Meet",L"Existing Teams / Zoom / Meet transcript",MEETING_IMPORT,260);
        }
        if(settingsCategory==2) {
        heading(L"Hồ sơ sử dụng",L"Usage profiles");
        row(L"Hồ sơ",L"Profile",PROFILE_SELECT,210);
        move(PROFILE_SAVE,left,y,140,30);move(PROFILE_APPLY,left+148,y,100,30);y+=44;
        for(int id:{PROFILE_SAVE,PROFILE_APPLY})clippedSettingsControls.push_back(GetDlgItem(window,id));
        if(profilesUnavailable){settingsLines.push_back({T(L"QS-W009 - Không đọc được hồ sơ cũ. File lưu được giữ nguyên.",L"QS-W009 - Previous profiles unreadable. Existing file preserved."),{S(left),S(y),S(right),S(y+64)},false});y+=72;}
        else if(!workspaceProfiles.slots[selectedProfile].saved){settingsLines.push_back({T(L"Chưa lưu. Chỉnh giao diện và bố cục rồi chọn Lưu hiện tại.",L"Not saved yet. Adjust the workspace, then choose Save current."),{S(left),S(y),S(right),S(y+56)},false});y+=64;}
        heading(L"Bố cục",L"Workspace");
        row(L"Thanh điều hướng",L"Activity bar",SHOW_ACTIVITY);
        row(L"Explorer",L"Explorer",SHOW_TREE);
        row(L"Thanh tab",L"Tab bar",SHOW_TABS);
        heading(L"Hiển thị tab dạng Tab 1, Tab 2, ...",L"Show tabs as Tab 1, Tab 2, ...");
        row(L"Lời nhắc",L"Script",SCRIPT_TAB_LABELS);
        row(L"Trình duyệt",L"Browser",BROWSER_TAB_LABELS);
        row(L"Thanh công cụ",L"Toolbar",SHOW_TOOLBAR);
        row(L"Thanh trạng thái",L"Status bar",SHOW_STATUS);
        row(L"Khôi phục bố cục",L"Reset layout",RESET_LAYOUT);
        y+=12;heading(L"Explorer",L"Explorer");
        row(L"Thư mục nặng / ẩn",L"Heavy / hidden folders",INCLUDE_IGNORED);
        }
        if(settingsCategory==3) {
        settingsDisplayAnchor=0;heading(L"Màn hình trình chiếu",L"Projection displays");
        const int monitorWidth=std::clamp((right-left)/2,160,280);
        row(L"Màn hình nguồn",L"Source display",SOURCE_MONITOR,monitorWidth);
        row(L"Màn hình đích",L"Destination",DEST_MONITOR,monitorWidth);
        row(L"Con trỏ khi chiếu",L"Presentation pointer",POINTER);
        row(L"Giữ chuột ở màn nguồn",L"Keep mouse on source",KEEP_CURSOR_ON_SOURCE);
        row(L"Xem trước luồng đang gửi",L"Outgoing preview",PREVIEW_TOGGLE,132);
        row(L"Tài nguyên",L"Resources",RESOURCE_MODE,std::min(188,right-left-100));
        y+=8;settingsLines.push_back({L"",{S(left),S(y),S(right),S(y+112)},false,-1});y+=122;
        row(L"",L"",DIAGNOSTICS_OPEN,200);
        }
        if(settingsCategory==4) {
        heading(L"Phím tắt",L"Keyboard shortcuts");
        const wchar_t* vn[]={L"Che / mở nội dung",L"Gọi cửa sổ",L"Kiểm tra WGC",L"Bắt đầu / dừng chiếu",L"Tập trung",L"Mở file",L"Mở thư mục",L"Ẩn / hiện Explorer",L"Soạn / đọc",L"Cuộn tự động"};
        const wchar_t* en[]={L"Hide / reveal content",L"Recall window",L"Verify WGC",L"Start / stop projection",L"Focus",L"Open files",L"Open folder",L"Toggle Explorer",L"Edit / read",L"Auto-scroll"};
        for(int i=0;i<(int)preferences.shortcuts.size();++i)row(vn[i],en[i],SHORTCUT_FIRST+i,std::min(152,(right-left)/2));
        settingsLines.push_back({T(L"Bấm một tổ hợp để đổi, Esc để hủy. Hai phím đầu hoạt động toàn hệ thống.",L"Click a binding to change it; Esc cancels. The first two work system-wide."),{S(left),S(y),S(right),S(y+56)},false});y+=64;
        }
        if(settingsCategory==5) {
        heading(L"Trình duyệt",L"Browser");
        row(L"Bật trình duyệt",L"Enable browser",BROWSER_TOGGLE);
        row(L"Tắt âm thanh",L"Mute audio",BROWSER_MUTED);
        row(L"",L"",BROWSER_DIAGNOSTICS,210);
        y+=12;heading(L"Quyền truy cập",L"Site permissions");
        row(L"Cho phép camera",L"Allow camera",BROWSER_CAMERA);
        row(L"Cho phép micro",L"Allow microphone",BROWSER_MICROPHONE);
        settingsLines.push_back({T(L"Camera và micro mặc định tắt. Khi bật, chỉ trang HTTPS đủ điều kiện mới được dùng, theo quyền Windows. Tắt quyền sẽ dừng luồng đang dùng và có thể tải lại tab.",
            L"Camera and microphone are off by default. When enabled, eligible HTTPS pages may use them, subject to Windows permissions. Turning access off stops active streams and may reload a tab."),
            {S(left),S(y),S(right),S(y+104)},false});y+=112;
        }
        if(settingsCategory==7){heading(L"Cập nhật QuietShare",L"QuietShare updates");
        row(L"Phiên bản " QUIETSHARE_VERSION_WIDE,L"Version " QUIETSHARE_VERSION_WIDE,SOFTWARE_UPDATE,std::min(240,right-left));
        settingsLines.push_back({SoftwareUpdateStatus(softwareUpdater.Snapshot()),{S(left),S(y),S(right),S(y+80)},false});y+=92;
        heading(L"Dữ liệu trên máy",L"Local data");
        row(L"Báo cáo hỗ trợ",L"Support report",DIAGNOSTICS_OPEN,200);
        row(L"Thư mục xuất",L"Export folder",DIAGNOSTICS_FOLDER,220);
            row(L"Lịch sử gần đây",L"Recent history",RECENT_CLEAR,std::min(180,right-left));
            settingsLines.push_back({T(L"Xóa lịch sử và ghim không xóa file gốc. Lời nhắc, bộ thuyết trình và ghi chép được lưu riêng.",L"Clearing history and pins does not delete originals. Scripts, sets and meeting notes are stored separately."),{S(left),S(y),S(right),S(y+80)},false});y+=88;
        }
        if(settingsCategory==4)row(L"",L"",RESET_PREFERENCES,std::min(188,right-left));
        if(!preferenceError.empty()){settingsLines.push_back({preferenceError,{S(left),S(y),S(right),S(y+64)},false});y+=72;}
        settingsMaximum=std::max(0,y+settingsOffset+8-bottom);
        if(settingsOffset>settingsMaximum){settingsOffset=settingsMaximum;Layout();return;}
        if(settingsMaximum) {
            move(SETTINGS_SCROLL,formLeft+formWidth-14,formTop,14,bottom-formTop);
            SCROLLINFO info{sizeof(info),SIF_RANGE|SIF_PAGE|SIF_POS};info.nMax=settingsMaximum+bottom-formTop-1;info.nPage=bottom-formTop;info.nPos=settingsOffset;
            SetScrollInfo(settingsScroll,SB_CTL,&info,FALSE);
        }
    }
    else if(page==Page::Diagnostics){
        const bool narrow=contentRight-contentLeft<550;
        move(DIAGNOSTICS_BACK,contentLeft,48,80,30);move(DIAGNOSTICS_COPY,narrow?contentLeft:contentRight-340,narrow?84:48,narrow?(contentRight-contentLeft-8)/2:160,30);
        move(DIAGNOSTICS_EXPORT,narrow?contentLeft+(contentRight-contentLeft)/2:contentRight-172,narrow?84:48,narrow?(contentRight-contentLeft-8)/2:172,30);
        const int top=narrow?124:90;MoveWindow(diagnosticsText,S(contentLeft),S(top),S(contentRight-contentLeft),S(std::max(40,bottom-top)),FALSE);reveal(diagnosticsText);
        contentCardRect={S(contentLeft),S(top),S(contentRight),S(bottom)};
    }
    else if(page==Page::Browser) {
        // Keep the address centred between navigation and the browser menu.
        if(browser.Enabled()) {
            const int actionsLeft=contentRight-78;
            if(tabsVisible) {
                MoveWindow(browserTabBar.Window(),S(contentLeft),0,S(std::max(64,actionsLeft-contentLeft-30)),S(28),FALSE);
                if(!Blocked())reveal(browserTabBar.Window());
            }
            if(!Blocked())move(WEB_NEW_TAB,actionsLeft-26,2,24,24);
            int x=contentLeft;
            for(int id:{WEB_BACK,WEB_FORWARD,WEB_RELOAD,WEB_AUDIO}){move(id,x,30,24,26);x+=26;}
            const int addressRight=contentRight-130,addressWidth=std::min(680,std::max(48,addressRight-x-4));
            MoveWindow(webAddress,S(x+4+(addressRight-x-4-addressWidth)/2),S(30),S(addressWidth),S(26),FALSE);
            if(!Blocked()){
                reveal(webAddress);move(WEB_ZOOM_OUT,contentRight-126,30,24,26);
                move(WEB_ZOOM_RESET,contentRight-100,30,44,26);move(WEB_ZOOM_IN,contentRight-54,30,24,26);
                move(WEB_MENU,contentRight-24,30,24,26);
            }
            contentCardRect={S(contentLeft),S(60),S(contentRight),S(bottom)};
            if(browser.State()==3&&!Blocked()){
                move(BROWSER_ERROR,contentLeft+12,88,contentRight-contentLeft-24,72);
                move(BROWSER_RETRY,contentLeft+12,168,120,30);move(BROWSER_DIAGNOSTICS,contentLeft+12,206,std::min(210,contentRight-contentLeft-24),30);
                SetWindowTextW(GetDlgItem(window,BROWSER_ERROR),browser.Status(english).c_str());EnableWindow(GetDlgItem(window,BROWSER_RETRY),browser.CanRetry());
            } else if(browser.Ready()&&!Blocked()&&(browser.CanRetry()||browser.MemoryPressure())){
                const bool retry=browser.CanRetry();const int actionWidth=retry?120:170;
                move(retry?BROWSER_RETRY:BROWSER_SLEEP,contentLeft+4,62,actionWidth,28);
                move(BROWSER_DIAGNOSTICS,contentLeft+actionWidth+12,62,std::min(175,contentRight-contentLeft-actionWidth-16),28);
                move(BROWSER_ERROR,contentLeft+4,94,contentRight-contentLeft-8,46);
                SetWindowTextW(GetDlgItem(window,BROWSER_ERROR),browser.Status(english).c_str());EnableWindow(GetDlgItem(window,BROWSER_RETRY),browser.CanRetry());
                contentCardRect.top=S(144);
            }
        } else {
            move(BROWSER_TOGGLE,contentLeft,48,std::min(164,contentRight-contentLeft),28);
            contentCardRect={S(contentLeft),S(84),S(contentRight),S(bottom)};
        }
    }
    else if(page==Page::Meeting) {
        int x=contentLeft,y=48;auto action=[&](int id,int w){if(x+w>contentRight){x=contentLeft;y+=30;}move(id,x,y,w,28);x+=w+4;};
        action(MEETING_RECORD,156);action(MEETING_EXPORT,120);if(meetingTranscriber.Running()||speechInstaller.Running())action(MEETING_CANCEL,104);
        int top=y+34;const bool compact=width<760||height<500;const int statusHeight=compact?36:48;
        move(MEETING_STATUS,contentLeft,top,contentRight-contentLeft,statusHeight);top+=statusHeight+6;
        if(compact){const int w=(contentRight-contentLeft-8)/3;move(MEETING_VIEW_LIST,contentLeft,top,w,26);move(MEETING_VIEW_EDIT,contentLeft+w+4,top,w,26);move(MEETING_VIEW_META,contentLeft+2*w+8,top,w,26);top+=32;}
        if(!Blocked()){
            const int listWidth=compact?contentRight-contentLeft:std::min(268,(contentRight-contentLeft)/3);
            if(!compact||meetingView==0){move(MEETING_FILTER,contentLeft,top,112,26);MoveWindow(meetingSearch,S(contentLeft+116),S(top),S(std::max(40,listWidth-116)),S(26),FALSE);reveal(meetingSearch);
                MoveWindow(meetingList,S(contentLeft),S(top+32),S(listWidth),S(std::max(32,bottom-top-32)),FALSE);reveal(meetingList);}
            if(!compact||meetingView!=0){
                int editLeft=compact?contentLeft:contentLeft+listWidth+8,editTop=top;const int ew=contentRight-editLeft;
                if(!compact||meetingView==2){
                    move(SPEAKER_LABEL,editLeft,editTop,64,26);MoveWindow(meetingSpeaker,S(editLeft+68),S(editTop),S(std::max(40,ew-68)),S(26),FALSE);reveal(meetingSpeaker);editTop+=30;
                    move(TIME_LABEL,editLeft,editTop,88,26);const int tw=std::max(70,(ew-96)/2);
                    MoveWindow(meetingBegin,S(editLeft+92),S(editTop),S(tw),S(26),FALSE);reveal(meetingBegin);
                    MoveWindow(meetingEnd,S(editLeft+96+tw),S(editTop),S(std::max(70,ew-96-tw)),S(26),FALSE);reveal(meetingEnd);editTop+=30;
                }
                int bx=editLeft,by=bottom-28;
                for(const auto& a:std::vector<std::pair<int,int>>{{MEETING_SAVE,88},{MEETING_DECISION,112},{MEETING_ACTION,124}}){if(bx+a.second>contentRight){bx=editLeft;by-=30;}move(a.first,bx,by,a.second,26);bx+=a.second+4;}
                if(!compact||meetingView==1){meetingEditorRect={S(editLeft),S(editTop),S(contentRight),S(std::max(editTop+24,by-6))};
                    MoveWindow(meetingEditor,meetingEditorRect.left,meetingEditorRect.top,meetingEditorRect.right-meetingEditorRect.left,meetingEditorRect.bottom-meetingEditorRect.top,FALSE);reveal(meetingEditor);}
            }
        }
        contentCardRect={S(contentLeft),S(top),S(contentRight),S(bottom)};
    }
    else if(page==Page::ShareSources) {
        if(contentRight-contentLeft>=480){contentLeft+=16;contentRight-=16;}
        const int w=contentRight-contentLeft;
        const bool roomy=height>=420;
        const int top=roomy?60:46,gap=roomy?8:4,buttonHeight=roomy?36:28,third=(w-2*gap)/3;
        move(SHARE_DISPLAY,contentLeft,top,third,buttonHeight);
        move(SHARE_WINDOW,contentLeft+third+gap,top,third,buttonHeight);
        move(SHARE_TAB,contentLeft+2*(third+gap),top,w-2*(third+gap),buttonHeight);
        const int targetY=top+buttonHeight+(roomy?14:6),hintY=targetY+(roomy?46:38);
        move(DEST_MONITOR,contentLeft,targetY,w,196);
        const bool mouseOption=!masked&&!cloned&&topologyKnown&&privacy.applied;
        const int mouseWidth=w>=460?124:112;
        move(SHARE_HINT,contentLeft,hintY,mouseOption?w-mouseWidth-gap:w,40);
        if(mouseOption)move(KEEP_CURSOR_ON_SOURCE,contentRight-mouseWidth,hintY,mouseWidth,buttonHeight);
        const int listY=hintY+(roomy?44:40),footerY=bottom-buttonHeight-(roomy?10:2);
        if(!masked&&privacy.applied&&topologyKnown&&!cloned&&(sourceCategory!=SHARE_TAB||!Blocked()))
            move(SHARE_LIST,contentLeft,listY,w,std::max(24,footerY-listY-(roomy?12:6)));
        const int confirmWidth=w>=480?144:116,cancelWidth=w>=480?96:76;
        move(SHARE_REFRESH,contentLeft,footerY,w>=480?104:84,buttonHeight);
        move(SHARE_CANCEL,contentRight-confirmWidth-gap-cancelWidth,footerY,cancelWidth,buttonHeight);
        move(SHARE_CONFIRM,contentRight-confirmWidth,footerY,confirmWidth,buttonHeight);
    }
    else if(page==Page::Presentation) {
        if(contentRight-contentLeft>=480){contentLeft+=16;contentRight-=16;}
        const int w=contentRight-contentLeft;
        const bool wide=w>=540,roomy=height>=420,stacked=!wide&&roomy;
        const int top=roomy?60:44,gap=wide?8:4,buttonHeight=roomy?36:28;
        const int sourceWidth=stacked?w:(w-gap)/2;
        // Win32 combo height includes the expanded list. The closed field uses its item height.
        move(SOURCE_MONITOR,contentLeft,top,sourceWidth,196);
        move(DEST_MONITOR,stacked?contentLeft:contentLeft+sourceWidth+gap,top+(stacked?42:0),stacked?w:w-sourceWidth-gap,196);
        const int startY=top+(stacked?42:0)+(roomy?46:36);
        const int refreshWidth=wide?100:72,verifyWidth=wide?134:102,stopWidth=wide?78:50;
        const int startWidth=std::min(wide?154:130,w-refreshWidth-verifyWidth-stopWidth-3*gap);
        move(REFRESH_DISPLAYS,contentLeft,startY,refreshWidth,buttonHeight);
        move(VERIFY_PRIVACY,contentLeft+refreshWidth+gap,startY,verifyWidth,buttonHeight);
        move(MIRROR_START,contentRight-stopWidth-gap-startWidth,startY,startWidth,buttonHeight);
        move(MIRROR_STOP,contentRight-stopWidth,startY,stopWidth,buttonHeight);
        const int stepsTop=startY+buttonHeight+(roomy?10:4),stepsBottom=stepsTop+(wide?26:38);
        projectionStepsBounds={S(contentLeft),S(stepsTop),S(contentRight),S(stepsBottom)};
        const int actionsY=bottom-buttonHeight-(roomy?10:2);
        const int helpWidth=wide?116:100,diagnosticsWidth=wide?124:100;
        move(PREVIEW_TOGGLE,contentLeft,actionsY,std::min(150,w-helpWidth-diagnosticsWidth-2*gap),buttonHeight);
        move(PROJECTION_HELP,contentRight-helpWidth-gap-diagnosticsWidth,actionsY,helpWidth,buttonHeight);
        move(DIAGNOSTICS_OPEN,contentRight-diagnosticsWidth,actionsY,diagnosticsWidth,buttonHeight);
        const int previewTop=stepsBottom+(roomy?10:2),statusGap=roomy?10:4;
        const int statusHeight=height>=500?60:roomy?44:height>=310?40:22;
        const int maxHeight=std::max(0,actionsY-previewTop-statusGap-statusHeight);
        double aspect=16.0/9;const int dst=static_cast<int>(SendMessageW(destinationMonitor,CB_GETCURSEL,0,0));
        if(dst>=0&&dst<static_cast<int>(monitors.size())){const auto& r=monitors[dst].bounds;aspect=double(r.right-r.left)/std::max(1L,r.bottom-r.top);}
        int pw=w,ph=maxHeight;
        if(previewEnabled&&mirror&&mirror->Running()){
            ph=static_cast<int>(pw/aspect);if(ph>maxHeight){ph=maxHeight;pw=static_cast<int>(ph*aspect);}
        }
        const int frameY=previewTop+(maxHeight-ph)/2;
        previewBounds={S(contentLeft+(w-pw)/2),S(frameY),S(contentLeft+(w+pw)/2),S(frameY+ph)};
        const bool showPreview=!recoveryVisible&&ph>=48&&!Blocked();
        if(showPreview){MoveWindow(projectionPreview,previewBounds.left,previewBounds.top,previewBounds.right-previewBounds.left,previewBounds.bottom-previewBounds.top,FALSE);reveal(projectionPreview);}
        const int statusTop=showPreview?previewTop+maxHeight+statusGap:previewTop;
        const int mouseHeight=std::min(buttonHeight,actionsY-statusTop),mouseWidth=w>=460?124:112;
        const bool mouseOption=mirror&&mirror->Running()&&activeSourceCategory!=0&&!recoveryVisible&&mouseHeight>=20;
        if(mouseOption)move(KEEP_CURSOR_ON_SOURCE,contentRight-mouseWidth,statusTop,mouseWidth,mouseHeight);
        projectionStatusBounds={S(contentLeft),S(statusTop),S(mouseOption?contentRight-mouseWidth-gap:contentRight),S(actionsY)};
        MoveWindow(GetDlgItem(window,PROJECTION_STATUS),projectionStatusBounds.left,projectionStatusBounds.top,projectionStatusBounds.right-projectionStatusBounds.left,projectionStatusBounds.bottom-projectionStatusBounds.top,FALSE);
        reveal(GetDlgItem(window,PROJECTION_STATUS));
    }
    else if(page==Page::Quick||page==Page::Sets) {
        move(QUICK_LABEL,contentLeft,50,68,30);move(QUICK_INPUT,contentLeft+72,50,contentRight-contentLeft-72,30);
        const int listBottom=std::max(116,bottom-(page==Page::Sets?108:80));
        move(QUICK_LIST,contentLeft,88,contentRight-contentLeft,listBottom-88);
        if(page==Page::Sets){move(SET_LABEL,contentLeft,listBottom+8,60,28);move(SET_NAME,contentLeft+64,listBottom+8,std::max(80,contentRight-contentLeft-158),28);move(SET_SAVE,contentRight-88,listBottom+8,88,28);
            move(SET_DELETE,contentLeft+80,listBottom+42,76,28);}
        else move(SET_LIBRARY,contentLeft+80,listBottom+8,144,28);
        move(QUICK_OPEN,contentLeft,listBottom+(page==Page::Sets?42:8),72,28);
        move(QUICK_BACK,contentRight-76,listBottom+(page==Page::Sets?42:8),76,28);
        move(WORKSPACE_STATUS,contentLeft,bottom-34,contentRight-contentLeft,32);
    }
    if(!focusMode&&page==Page::Browser) {
        move(LAYOUT_MENU,contentRight-24,2,24,24);
        move(PIN_WINDOW,contentRight-50,2,24,24);move(MASK,contentRight-76,2,24,24);
    } else if(!focusMode&&page!=Page::Content) {
        const int toolsTop=page==Page::Home&&!homeCompact?16:8;
        move(LAYOUT_MENU,contentRight-28,toolsTop,28,28);
        move(PIN_WINDOW,contentRight-60,toolsTop,28,28);
        if(page==Page::Home)move(THEME_TOGGLE,contentRight-92,toolsTop,28,28);
    }
    if(!focusMode&&page!=Page::Quick&&page!=Page::Sets) {
        const int x=contentRight-(page==Page::Home?124:92);
        // On content pages this command is also available in the overflow menu;
        // keep the existing tab strip clear at laptop widths.
        if(page!=Page::Content&&page!=Page::Browser)move(QUICK_SWITCH,x,page==Page::Home&&!homeCompact?16:8,28,28);
    }
    if(splitterRect.right<=splitterRect.left&&(splitterDragging||splitterHovered)) {
        splitterDragging=splitterHovered=false;
        if(GetCapture()==window)ReleaseCapture();
    }
    RECT body=contentCardRect;InflateRect(&body,-S(page==Page::Browser?2:4),-S(page==Page::Browser?2:4));
    if(page==Page::Content&&IsPdf()&&!Blocked()) {
        RefreshReadingTools();
        auto child=[&](HWND control,RECT r){MoveWindow(control,r.left,r.top,std::max(1L,r.right-r.left),std::max(1L,r.bottom-r.top),FALSE);reveal(control);};
        if(readingTools.cuesVisible){
            if(body.right-body.left>=S(720)){cueRect=body;cueRect.left=cueRect.right-S(248);body.right=cueRect.left-S(8);}
            else {cueRect=body;const int h=std::clamp<int>((body.bottom-body.top)/3,S(52),S(160));cueRect.top=cueRect.bottom-h;body.bottom=cueRect.top-S(6);}
            int x=MulDiv(cueRect.left,96,dpi),y=MulDiv(cueRect.top,96,dpi),right=MulDiv(cueRect.right,96,dpi);
            for(const auto& action:std::vector<std::pair<int,int>>{{CUE_PREV,24},{CUE_NEXT,24},{CUE_LINK,64},{CUE_SYNC,48},{CUE_SMALLER,24},{CUE_LARGER,24}}){
                if(x+action.second>right){x=MulDiv(cueRect.left,96,dpi);y+=26;}move(action.first,x,y,action.second,24);x+=action.second+2;}
            int textTop=S(y+28);
            if(cueRect.bottom-textTop>=S(180)){child(cueList,{cueRect.left,textTop,cueRect.right,textTop+S(84)});textTop+=S(90);}
            child(cueReader,{cueRect.left,textTop,cueRect.right,cueRect.bottom});
        }
        if(readingTools.pagesVisible&&body.right-body.left>=S(230)&&body.bottom-body.top>S(90)){
            pdfRailRect=body;pdfRailRect.right=pdfRailRect.left+S(108);body.left=pdfRailRect.right+S(8);
            child(pdfGoto,{pdfRailRect.left,pdfRailRect.top,pdfRailRect.right-S(32),pdfRailRect.top+S(26)});
            move(PDF_GOTO,MulDiv(pdfRailRect.right,96,dpi)-28,MulDiv(pdfRailRect.top,96,dpi),28,26);
            child(pdfPages,{pdfRailRect.left,pdfRailRect.top+S(32),pdfRailRect.right,pdfRailRect.bottom});
        } else pdfViewer.ClearThumbnails();
    } else pdfViewer.ClearThumbnails();
    std::vector<HWND> shellControls=buttons;
    for(HWND control:{settingsScroll,sizeInput,opacityInput,iconSizeInput,findInput,webAddress,sourceMonitor,destinationMonitor,documentBar.Window(),browserTabBar.Window(),homeVersion,projectTree.Handle(),quickInput,quickList,setName,shareList,projectionPreview,pdfPages,pdfGoto,cueList,cueReader,meetingList,meetingEditor,meetingSpeaker,meetingBegin,meetingEnd,meetingSearch,diagnosticsText})shellControls.push_back(control);
    for(HWND control:shellControls)if(control) {
        const bool visible=std::find(visibleControls.begin(),visibleControls.end(),control)!=visibleControls.end();
        const bool wasVisible=(GetWindowLongPtrW(control,GWL_STYLE)&WS_VISIBLE)!=0;
        if(visible!=wasVisible)ShowWindow(control,visible?SW_SHOW:SW_HIDE);
    }
    if(page==Page::Settings) {
        HWND previous=HWND_TOP;
        for(HWND control:clippedSettingsControls) {
            SetWindowPos(control,previous,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOREDRAW);previous=control;
        }
    }
    documentHost.SetBounds(body);
    for(HWND control:{sizeInput,opacityInput,iconSizeInput,webAddress})CenterInputText(control);
    RECT textRect{};GetClientRect(editor,&textRect);
    InflateRect(&textRect,-S(12),-S(8));SendMessageW(editor,EM_SETRECT,0,(LPARAM)&textRect);
    DocumentType displayType=IsCode()?DocumentType::Code:documents.Active().type;
    renderedSafe=!Blocked();
    documentHost.Show(displayType,renderedSafe,page==Page::Content);
    if(Blocked())for(HWND control:{pdfPages,pdfGoto,cueList,cueReader})ShowWindow(control,SW_HIDE);
    if(page==Page::Browser)browser.SetBounds(body);
    browser.Show(page==Page::Browser&&renderedSafe&&!IsIconic(window));
    if(mirror)mirror->SetPreviewWindow(page==Page::Presentation&&previewEnabled&&!Blocked()&&IsWindowVisible(projectionPreview)?projectionPreview:nullptr);
    for(HWND control:{quickInput,quickList,setName,meetingList,meetingEditor,meetingSpeaker,meetingBegin,meetingEnd,meetingSearch})if(control&&Blocked()){ShowWindow(control,SW_HIDE);}
    for(int id:{QUICK_OPEN,SET_SAVE,SET_DELETE,SET_LIBRARY,QUICK_SWITCH})EnableWindow(GetDlgItem(window,id),!Blocked());
    UpdateButtons();UpdateDocumentBar();
    UpdateMirrorTimer();
    // Native EDIT formatting/text updates can repaint immediately. Apply the
    // final viewport after those updates, repainting the area released by it.
    ClipSettingsControls();
    RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);
}
void ScrollSettings(int position)
{
    const int next=std::clamp(position,0,settingsMaximum);
    if(next==settingsOffset)return;
    const int dy=S(settingsOffset)-S(next);settingsOffset=next;
    SendMessageW(tooltips,TTM_POP,0,0);
    if(page!=Page::Settings||clippedSettingsControls.empty()){Layout();return;}
    // Scrolling changes only row positions, not document/browser state or text.
    HDWP batch=BeginDeferWindowPos((int)clippedSettingsControls.size());
    for(HWND control:clippedSettingsControls) {
        if(!batch)break;
        RECT bounds{};GetWindowRect(control,&bounds);MapWindowPoints(nullptr,window,(POINT*)&bounds,2);
        batch=DeferWindowPos(batch,control,nullptr,bounds.left,bounds.top+dy,0,0,
            SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOREDRAW);
    }
    if(!batch||!EndDeferWindowPos(batch)){Layout();return;}
    for(auto& line:settingsLines)OffsetRect(&line.bounds,0,dy);
    for(auto& setting:numericSettings)OffsetRect(&setting.bounds,0,dy);
    OffsetRect(&settingsSizeHint,0,dy);OffsetRect(&fontLabelRect,0,dy);
    SCROLLINFO info{sizeof(info),SIF_POS};info.nPos=settingsOffset;SetScrollInfo(settingsScroll,SB_CTL,&info,FALSE);
    ClipSettingsControls(false);
    RECT redraw=settingsViewport;redraw.right+=S(20);
    RedrawWindow(window,&redraw,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);
}
void EnsureSettingsVisible(HWND control)
{
    if(page!=Page::Settings||std::find(clippedSettingsControls.begin(),clippedSettingsControls.end(),control)==clippedSettingsControls.end())return;
    RECT bounds{};GetWindowRect(control,&bounds);MapWindowPoints(nullptr,window,(POINT*)&bounds,2);
    if(control==sizeInput)bounds.bottom+=S(28);
    if(bounds.top<settingsViewport.top+S(8))ScrollSettings(settingsOffset+MulDiv(bounds.top-settingsViewport.top,96,dpi)-8);
    else if(bounds.bottom>settingsViewport.bottom-S(8))ScrollSettings(settingsOffset+MulDiv(bounds.bottom-settingsViewport.bottom,96,dpi)+8);
}
struct TextViewport
{
    CHARRANGE selection{};
    LONG firstCharacter=0;
    TextViewport() {
        SendMessageW(editor,EM_EXGETSEL,0,(LPARAM)&selection);
        const auto firstLine=SendMessageW(editor,EM_GETFIRSTVISIBLELINE,0,0);
        firstCharacter=(LONG)SendMessageW(editor,EM_LINEINDEX,firstLine,0);
    }
    void Restore() const {
        SendMessageW(editor,EM_EXSETSEL,0,(LPARAM)&selection);
        // Reflow changes pixel offsets and line counts. Restore the line that
        // contains the original visible character, independently of the caret.
        // EM_LINESCROLL also avoids the 16-bit EM_GETSCROLLPOS coordinate limit.
        const auto target=SendMessageW(editor,EM_EXLINEFROMCHAR,0,std::max(0L,firstCharacter));
        const auto current=SendMessageW(editor,EM_GETFIRSTVISIBLELINE,0,0);
        SendMessageW(editor,EM_LINESCROLL,0,target-current);
    }
};
void ApplyTextWrap()
{
    if(IsCode()||IsImage()||IsPdf())return;
    const TextViewport viewport;
    const bool wrap=documents.Active().state.wrap;
    SendMessageW(editor,EM_SETTARGETDEVICE,0,wrap?0:1);
    SendMessageW(editor,EM_SHOWSCROLLBAR,SB_HORZ,!wrap);
    viewport.Restore();
}
void ApplyTextFormat()
{
    const TextViewport viewport;
    loading = true;
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_SIZE | CFM_COLOR | CFM_FACE | CFM_BOLD | CFM_WEIGHT;
    cf.wWeight=(WORD)preferences.textWeight;
    if(preferences.textWeight>=600)cf.dwEffects|=CFE_BOLD;
    cf.yHeight = ActiveTextSize() * 20;
    cf.crTextColor = TEXT;
    wcscpy_s(cf.szFaceName, IsCode() ? L"Consolas" : L"Segoe UI");
    SendMessageW(editor, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
    SendMessageW(editor, EM_SETSEL, 0, -1);
    PARAFORMAT2 pf{};
    pf.cbSize = sizeof(pf);
    pf.dwMask = PFM_LINESPACING | PFM_SPACEAFTER;
    pf.bLineSpacingRule = 5;
    pf.dyLineSpacing = IsCode() ? 22 : 26;
    pf.dySpaceAfter = IsCode() ? 0 : 100;
    SendMessageW(editor, EM_SETPARAFORMAT, 0, (LPARAM)&pf);
    viewport.Restore();
    loading = false;
    UpdateButtons();
}
void RefreshFonts()
{
    HFONT oldUi = uiFont, oldTitle = titleFont, oldBrand = brandFont, oldMeta = metaFont;
    uiFont = CreateFontW(-S(14), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                         CLEARTYPE_QUALITY, 0, L"Segoe UI");
    titleFont = CreateFontW(-S(22), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                            CLEARTYPE_QUALITY, 0, L"Segoe UI");
    brandFont = CreateFontW(-S(16), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                            CLEARTYPE_QUALITY, 0, L"Segoe UI");
    metaFont = CreateFontW(-S(13), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                           CLEARTYPE_QUALITY, 0, L"Segoe UI");
    for (HWND button : buttons)
        SendMessageW(button, WM_SETFONT, (WPARAM)uiFont, TRUE);
    for(HWND control:{findInput,sizeInput,opacityInput,iconSizeInput,webAddress,sourceMonitor,destinationMonitor,projectTree.Handle(),quickInput,quickList,setName,pdfPages,pdfGoto,cueList,meetingList,meetingEditor,meetingSpeaker,meetingBegin,meetingEnd,meetingSearch,diagnosticsText,shareList,GetDlgItem(window,SHARE_HINT)})if(control)SendMessageW(control,WM_SETFONT,(WPARAM)uiFont,TRUE);
    if(quickList)SendMessageW(quickList,LB_SETITEMHEIGHT,0,S(48));
    if(shareList)SendMessageW(shareList,LB_SETITEMHEIGHT,0,S(38));
    if(pdfPages)SendMessageW(pdfPages,LB_SETITEMHEIGHT,0,S(142));
    if(cueList)SendMessageW(cueList,LB_SETITEMHEIGHT,0,S(26));
    if(meetingList)SendMessageW(meetingList,LB_SETITEMHEIGHT,0,S(56));
    if(homeVersion)SendMessageW(homeVersion,WM_SETFONT,(WPARAM)metaFont,TRUE);
    SendDlgItemMessageW(window,SOFTWARE_UPDATE_STATUS,WM_SETFONT,(WPARAM)metaFont,TRUE);
    projectTree.SetDpi(dpi);
    if (oldUi)
        DeleteObject(oldUi);
    if (oldTitle)
        DeleteObject(oldTitle);
    if (oldBrand)
        DeleteObject(oldBrand);
    if (oldMeta)
        DeleteObject(oldMeta);
}
int CurrentSize()
{
    return IsPdf()?pdfViewer.GetState().zoom:IsCode()?codeViewer.GetState().zoom:IsImage()?imageZoom:ActiveTextSize();
}
void SyncSizeInput(bool force)
{
    if(!sizeInput||(!force&&GetFocus()==sizeInput))return;
    updatingSize=true;SetWindowTextW(sizeInput,std::to_wstring(CurrentSize()).c_str());updatingSize=false;
    if(GetFocus()==sizeInput) {
        const int end=GetWindowTextLengthW(sizeInput);SendMessageW(sizeInput,EM_SETSEL,end,end);
    }
}
void SetContentSize(int value,bool refresh=true)
{
    Pause();sizeError.clear();
    if(IsCode())codeViewer.SetZoom(value);
    else if(IsPdf())pdfViewer.SetZoom(value);
    else if(IsImage()){imageZoom=value;panX=panY=0;InvalidateRect(imageViewer,nullptr,FALSE);}
    else {
        const TextViewport viewport;
        ActiveTextSize()=value;
        CHARFORMAT2W format{};format.cbSize=sizeof(format);format.dwMask=CFM_SIZE;format.yHeight=value*20;
        loading=true;SendMessageW(editor,EM_SETCHARFORMAT,SCF_ALL,(LPARAM)&format);viewport.Restore();loading=false;
    }
    if(refresh)UpdateButtons();
    SyncSizeInput(true);InvalidateRect(window,&fontLabelRect,FALSE);
}
void CommitSizeInput()
{
    if(updatingSize||!sizeInput||Blocked()||(page!=Page::Settings&&page!=Page::Content)||sizeInputDocument!=documents.Active().id)return;
    const auto text=TextOf(sizeInput);int value=0;bool valid=!text.empty()&&text.size()<=4;
    for(wchar_t character:text){if(character<L'0'||character>L'9'){valid=false;break;}value=value*10+character-L'0';}
    int low=IsCode()||IsImage()||IsPdf()?25:8,high=IsCode()||IsImage()||IsPdf()?400:200;
    if(!valid||value<low||value>high) {
        sizeError=IsCode()||IsImage()||IsPdf()?T(L"Zoom: 25-400%.",L"Zoom: 25-400%."):T(L"Cỡ chữ: 8-200 pt.",L"Text size: 8-200 pt.");
        SyncSizeInput(true);InvalidateRect(window,nullptr,FALSE);return;
    }
    if(value!=CurrentSize())SetContentSize(value);
}
LRESULT CALLBACK SizeInputProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    if(message==WM_SIZE||message==WM_SETFONT) {
        auto result=DefSubclassProc(control,message,wp,lp);CenterInputText(control);return result;
    }
    if(message==WM_CHAR&&(wp==L'\r'||wp==L'\n'))return 0;
    if(message==WM_GETDLGCODE) {
        LRESULT code=DefSubclassProc(control,message,wp,lp);
        return wp==VK_RETURN||wp==VK_ESCAPE?code|DLGC_WANTMESSAGE:code;
    }
    if(message==WM_SETFOCUS) {
        LRESULT result=DefSubclassProc(control,message,wp,lp);
        EnsureSettingsVisible(control);sizeInputDocument=documents.Active().id;
        const int end=GetWindowTextLengthW(control);SendMessageW(control,EM_SETSEL,end,end);SendMessageW(control,EM_SCROLLCARET,0,0);
        InvalidateRect(window,nullptr,FALSE);return result;
    }
    if(message==WM_LBUTTONDOWN&&GetFocus()!=control) {
        LRESULT result=DefSubclassProc(control,message,wp,lp);
        const int end=GetWindowTextLengthW(control);SendMessageW(control,EM_SETSEL,end,end);SendMessageW(control,EM_SCROLLCARET,0,0);return result;
    }
    if(message==WM_MOUSEWHEEL&&page==Page::Settings)return SendMessageW(window,message,wp,lp);
    if(message==WM_SETFOCUS||message==WM_KILLFOCUS)InvalidateRect(window,nullptr,FALSE);
    if(message==WM_KEYDOWN&&wp==VK_RETURN){CommitSizeInput();return 0;}
    if(message==WM_KEYDOWN&&wp==VK_ESCAPE){sizeError.clear();SyncSizeInput(true);InvalidateRect(window,nullptr,FALSE);return 0;}
    return DefSubclassProc(control,message,wp,lp);
}
void SetReading(bool value)
{
    if (Blocked())
        return;
    if(viewingFile){
        if(IsImage()||IsPdf())return;
        reading=value||!preferences.allowFileEditing;
        SendMessageW(editor,EM_SETREADONLY,reading,0);codeViewer.SetEditable(!reading);Layout();return;
    }
    Pause();
    page = Page::Content;
    reading = value;
    if(!viewingFile)scriptReading=value;
    SendMessageW(editor, EM_SETREADONLY, reading || viewingFile, 0);
    SendMessageW(editor, EM_SETSEL, 0, 0);
    POINT origin{};
    SendMessageW(editor, EM_SETSCROLLPOS, 0, (LPARAM)&origin);
    Layout();
    SetFocus(ContentWindow());
}
void ToggleRun()
{
    if (!reading || Blocked() || IsImage() || IsCode() || IsPdf())
        return;
    if (running)
        Pause();
    else
    {
        running = true;
        lastScrollTick = GetTickCount64();
        scrollRemainder = 0;
        SetTimer(window, SCROLL_TIMER, 33, nullptr);
        UpdateButtons();
    }
}
void ScrollTick()
{
    if (!running || Blocked() || IsIconic(window) || !IsWindowVisible(window))
    {
        Pause();
        return;
    }
    ULONGLONG now = GetTickCount64();
    const int speeds[] = {18, 32, 52};
    scrollRemainder += S(speeds[speed]) * std::min<ULONGLONG>(now - lastScrollTick, 100) / 1000.0;
    lastScrollTick = now;
    int step = (int)scrollRemainder;
    if (step < 1)
        return;
    scrollRemainder -= step;
    POINT before{}, target{}, after{};
    SendMessageW(editor, EM_GETSCROLLPOS, 0, (LPARAM)&before);
    target = before;
    target.y += step;
    SendMessageW(editor, EM_SETSCROLLPOS, 0, (LPARAM)&target);
    SendMessageW(editor, EM_GETSCROLLPOS, 0, (LPARAM)&after);
    if (after.y <= before.y)
        Pause();
}
void ToggleMask()
{
    ClearProjectionStoppedNotice();
    masked = !masked;
    Pause();
    if(masked&&page==Page::ShareSources)CloseSharePicker(false);
    if(masked){browser.Lock();documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);}
    if (masked && filePicker)
    {
        ShowWindow(filePicker, SW_HIDE);
        PostMessageW(filePicker, WM_COMMAND, IDCANCEL, 0);
    }
    // Conceal labels, paths, queries and every viewer before native teardown.
    Layout();
    if(masked && mirror && (mirror->Running()||mirror->Busy())){mirror->Stop();ResetTabProjection();Layout();}
    RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}
void RefreshPrivacy()
{
    browser.Disable();
    topologyKnown=false;
    Pause();
    ShowWindow(editor, SW_HIDE);
    ShowWindow(imageViewer, SW_HIDE);
    documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);
    if(filePicker){ShowWindow(filePicker,SW_HIDE);PostMessageW(filePicker,WM_COMMAND,IDCANCEL,0);}
    Layout();
    if(mirror)mirror->Invalidate();
    privacy = ApplyPrivacy(window);
    topologyKnown = TryGetDisplayCloned(cloned);
    if (Blocked())
    {
        Pause();
        if (filePicker)
        {
            ShowWindow(filePicker, SW_HIDE);
            PostMessageW(filePicker, WM_COMMAND, IDCANCEL, 0);
        }
    }
    Layout();
    RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}
void PersistRecent(){if(!qa&&!recentWorkspace.Save(dataDir))importError=T(L"Không lưu được lịch sử cục bộ.",L"Could not save local history.");}
bool SaveActiveState()
{
    auto &doc=documents.Active();
    auto &state=doc.state;
    if(doc.id==0) {scriptDraft=TextOf(editor);doc.content.text=scriptDraft;scriptReading=reading;}
    if(doc.id&&(doc.type==DocumentType::Text||doc.type==DocumentType::Code)) {
        if((doc.type==DocumentType::Text&&doc.dirty)||(doc.type==DocumentType::Code&&(codeViewer.Modified()||doc.dirty))){
            if(doc.type==DocumentType::Code){
                if(!codeViewer.ReadText(doc.draft)){
                    doc.draftUnavailable=true;doc.dirty=true;
                    findMessage.clear();
                    importError=T(L"Code vượt giới hạn 5 MiB hoặc không hợp lệ. Giảm nội dung để lưu; file gốc được giữ nguyên.",L"Code exceeds 5 MiB or is invalid. Reduce it to save; the original file is preserved.");
                    InvalidateRect(window,nullptr,FALSE);return false;
                }
            }else doc.draft=TextOf(editor);
            doc.draftUnavailable=false;
            doc.dirty=!SameDocumentText(doc.draft,doc.content.text);
            if(!doc.dirty)doc.draft.clear();
        }
    }
    if(IsCode() || IsPdf()) {
        auto view=IsCode()?codeViewer.GetState():pdfViewer.GetState();
        state.scrollX=view.scrollX;state.scrollY=view.scrollY;state.zoom=view.zoom;
        state.page=view.page;state.panX=view.panX;state.panY=view.panY;state.wrap=view.wrap;state.fitWidth=view.fitWidth;state.scaleWidth=view.scaleWidth;state.scaleHeight=view.scaleHeight;
    } else {
        POINT scroll{};SendMessageW(editor,EM_GETSCROLLPOS,0,(LPARAM)&scroll);
        state.scrollX=scroll.x;state.scrollY=scroll.y;
        state.textPoints=ActiveTextSize();state.zoom=imageZoom;state.panX=panX;state.panY=panY;
    }
    return true;
}
bool SaveFile(){
    if(page==Page::Diagnostics){ExportDiagnosticHistory();return true;}
    if(Blocked()||!preferences.allowFileEditing||!viewingFile||IsImage()||IsPdf())return false;
    if(!SaveActiveState())return false;if(!documents.Active().dirty)return true;
    const bool saved=documents.Save(documents.Active().id,importError);if(!saved){importError=L"QS-F002 - "+importError;CollectDiagnosticErrors();}
    if(saved&&IsCode())codeViewer.MarkSaved();
    UpdateDocumentBar();InvalidateRect(window,nullptr,FALSE);return saved;
}
bool ConfirmFile(DocumentId id){
    auto* doc=documents.Get(id);if(!doc||!doc->dirty)return true;
    if(closeConfirmation)return false;
    closeConfirmation=true;
    RECT anchor{};GetWindowRect(window,&anchor);anchor.bottom=anchor.top+S(100);
    ToolMenu menu;const int action=menu.Show(window,anchor,dpi,uiFont,{
        {0,T(L"File có thay đổi chưa lưu",L"File has unsaved changes"),false,0xea7b},
        {1,T(L"Lưu thay đổi",L"Save changes"),!doc->draftUnavailable,0xeb4b},
        {2,T(L"Bỏ thay đổi",L"Discard changes"),true,0xea76},
        {0,T(L"Hủy thao tác",L"Cancel"),true,0xea76}});
    closeConfirmation=false;
    if(!window||!documents.Get(id))return false;
    if(action==1){if(!documents.Save(id,importError)){importError=L"QS-F002 - "+importError;CollectDiagnosticErrors();InvalidateRect(window,nullptr,FALSE);return false;}
        if(id==documents.Active().id&&IsCode())codeViewer.MarkSaved();return true;}
    return action==2;
}
bool ConfirmFiles(DocumentId keep){
    if(!SaveActiveState()&&keep==documents.Active().id)return false;
    std::vector<DocumentId> ids;
    for(const auto& doc:documents.Items())if(doc->id&&doc->id!=keep&&doc->dirty)ids.push_back(doc->id);
    for(auto id:ids)if(!ConfirmFile(id))return false;
    return true;
}
void RenderDocument()
{
    if(Blocked()) {Layout();return;}
    auto &doc=documents.Active();if(doc.draftUnavailable){Layout();return;}viewingFile=doc.id!=0;
    loading=true;SendMessageW(editor,EM_EXLIMITTEXT,0,viewingFile?5*1024*1024:500000);
    SetWindowTextW(editor,viewingFile?(doc.dirty?doc.draft.c_str():doc.content.text.c_str()):scriptDraft.c_str());loading=false;
    reading=viewingFile?!preferences.allowFileEditing:scriptReading;
    SendMessageW(editor,EM_SETREADONLY,viewingFile?!preferences.allowFileEditing:reading,0);
    fontPoints=doc.state.textPoints;codePoints=doc.state.textPoints;
    imageZoom=doc.state.zoom;panX=doc.state.panX;panY=doc.state.panY;
    if(IsCode()) {
        LoadedContent draft;draft.displayName=doc.content.displayName;draft.text=doc.dirty?doc.draft:doc.content.text;
        if(!codeViewer.Open(draft,viewerError)) {Layout();return;}
        codeViewer.SetEditable(preferences.allowFileEditing);
        codeViewer.SetState({doc.state.scrollX,doc.state.scrollY,doc.state.zoom,doc.state.page,doc.state.panX,doc.state.panY,doc.state.wrap});
    } else if(IsPdf()) {
        if(!pdfViewer.Open(doc.content,viewerError)) {Layout();return;}
        pdfViewer.SetState({doc.state.scrollX,doc.state.scrollY,doc.state.zoom,doc.state.page,doc.state.panX,doc.state.panY,doc.state.wrap,doc.state.fitWidth,doc.state.scaleWidth,doc.state.scaleHeight});
    }
    ApplyTextWrap();
    ApplyTextFormat();POINT scroll{doc.state.scrollX,doc.state.scrollY};SendMessageW(editor,EM_SETSCROLLPOS,0,(LPARAM)&scroll);
    page=Page::Content;Layout();SetFocus(ContentWindow());
}
void ActivateDocument(DocumentId id)
{
    if(Blocked())return;Pause();if(!SaveActiveState())return;documentHost.CloseExternal();
    if(!documents.Activate(id,importError)){RenderDocument();return;}
    viewingFile=id!=0;RenderDocument();documents.EvictInactiveHeavy();
}
void CloseDocument(DocumentId id)
{
    if(Blocked() || id==0)return;if(!SaveActiveState()&&id!=documents.Active().id)return;
    if(!ConfirmFile(id))return;if(reloadPending==id)reloadPending=0;Pause();documentHost.CloseExternal();
    documents.Close(id);viewingFile=documents.Active().id!=0;RenderDocument();documents.EvictInactiveHeavy();
}
void ShowScript()
{
    if(Blocked())return;if(!SaveActiveState())return;documentHost.CloseExternal();documents.Activate(0);
    viewingFile=false;focusMode=false;reading=false;scriptReading=false;RenderDocument();
}
void ShowOpenedFile()
{
    if(Blocked() || documents.Active().id==0)return;if(!SaveActiveState())return;RenderDocument();
}
bool OpenContentPath(const std::wstring &path)
{
    if(Blocked())return false;if(!SaveActiveState())return false;DocumentId previous=documents.Active().id;
    documentHost.CloseExternal();auto result=documents.Open(path,importError);
    if(result.status==OpenStatus::ReloadRequired) {
        reloadPending=result.id;findVisible=false;RenderDocument();return false;
    }
    if(!result) {importError=L"QS-F001 - "+importError;CollectDiagnosticErrors();RenderDocument();return false;}
    viewingFile=true;viewerError.clear();RenderDocument();
    if(!viewerError.empty()) {
        importError=L"QS-F003 - "+viewerError;CollectDiagnosticErrors();documentHost.CloseExternal();
        if(result.status==OpenStatus::Opened)documents.Close(result.id);
        documents.Activate(previous);viewingFile=previous!=0;viewerError.clear();RenderDocument();return false;
    }
    pickerFolder=LocalParentFolder(ActiveContent().path);
    importError.clear();recentWorkspace.Touch(documents.Active().canonicalPath,false);PersistRecent();documents.EvictInactiveHeavy();return true;
}
void ChooseFile()
{
    if(Blocked())return;
    Pause();LocalPicker picker;
    auto paths=picker.Show(window,false,pickerFolder,english,uiFont,filePicker,importError);
    if(!paths.empty()) {
        pickerFolder=LocalParentFolder(paths.front());
        if(mirror&&!mirror->IsVerified())VerifyPrivacy();
        for(const auto &path:paths)OpenContentPath(path);
    }
    Layout();
}
void ChooseFolder()
{
    if(Blocked())return;
    Pause();LocalPicker picker;
    auto paths=picker.Show(window,true,projectTree.Root().empty()?pickerFolder:projectTree.Root(),english,uiFont,filePicker,importError);
    if(!paths.empty()) {
        pickerFolder=paths.front();
        if(mirror&&!mirror->IsVerified())VerifyPrivacy();
        if(!Blocked()&&projectTree.OpenFolder(paths.front(),importError)) {
            recentWorkspace.Touch(projectTree.Root(),true);PersistRecent();treeVisible=true;page=Page::Content;focusMode=false;
            TreeView_Expand(projectTree.Handle(),TreeView_GetRoot(projectTree.Handle()),TVE_EXPAND);
        }
    }
    Layout();
    if(!Blocked()&&IsWindowVisible(projectTree.Handle()))SetFocus(projectTree.Handle());
}
void ChooseMeetingDirectory()
{
    if(Blocked())return;
    Pause();LocalPicker picker;
    auto paths=picker.Show(window,true,meetingSettings.outputDirectory,english,uiFont,filePicker,importError);
    if(!paths.empty()) {
        meetingSettings.outputDirectory=paths.front();
        if(!SaveMeetingSettings(dataDir,meetingSettings))
            importError=T(L"Không lưu được thư mục cuộc họp.",L"The meeting folder could not be saved.");
        else {
            importError.clear();
            transcriptionNotice=T(L"Đã đổi thư mục lưu cuộc họp",L"Meeting output folder changed");
        }
    }
    Layout();
}
void ImportMeetingFile()
{
    if(Blocked())return;
    Pause();LocalPicker picker;auto paths=picker.Show(window,false,meetingSettings.outputDirectory,english,uiFont,filePicker,importError);
    if(paths.empty()){Layout();return;}
    const auto bytes=ReadBytes(paths.front());
    if(bytes.empty()||!AdoptMeeting(DecodeMeetingTranscript(bytes),paths.front(),true)){
        if(transcriptionNotice.empty())transcriptionNotice=T(L"QS-N004 - Transcript không hợp lệ hoặc quá lớn.",L"QS-N004 - Transcript is invalid or too large.");
    }else OpenMeeting();
    Layout();
}

void ChooseCustomColor(int controlId)
{
    if(Blocked())return;
    COLORREF *target=nullptr;
    if(controlId==CUSTOM_BACKGROUND)target=&customThemeColors.background;
    else if(controlId==CUSTOM_PANEL)target=&customThemeColors.panel;
    else if(controlId==CUSTOM_TEXT)target=&customThemeColors.text;
    else if(controlId==CUSTOM_ACCENT)target=&customThemeColors.accent;
    if(!target)return;
    // Keep private content out of the native color dialog and redraw it only
    // after the protected owner window is visible again.
    documentHost.Hide();ShowWindow(editor,SW_HIDE);ShowWindow(imageViewer,SW_HIDE);
    if(mirror)mirror->Invalidate();
    static COLORREF customColors[16]{};
    CHOOSECOLORW chooser{sizeof(chooser)};
    chooser.hwndOwner=window;chooser.rgbResult=*target;chooser.lpCustColors=customColors;
    chooser.Flags=CC_FULLOPEN|CC_RGBINIT;
    if(ChooseColorW(&chooser)) {
        *target=chooser.rgbResult;
        SaveCustomTheme(dataDir,customThemeColors);
        auto candidate=preferences;candidate.themeId=CustomThemeId;StorePreferences(candidate);
    }
    Layout();
}
std::wstring SelectedMonitor(HWND combo)
{
    int index=(int)SendMessageW(combo,CB_GETCURSEL,0,0);
    return index>=0 && index<(int)monitors.size()?monitors[index].stableId:L"";
}
void SaveReadingTools()
{
    KillTimer(window,7);if(!readingDirty||readingUnavailable||qa)return;
    if(readingTools.Save(dataDir))readingDirty=false;
    else importError=T(L"QS-D002 - Không lưu được đánh dấu và liên kết trang.",L"QS-D002 - Could not save bookmarks and page links.");
}
void ReadingChanged(){readingDirty=true;if(window)SetTimer(window,7,800,nullptr);}
int PageFromRow(int row)
{
    if(row<0)return -1;
    if(!pdfBookmarksOnly)return row;
    const auto* f=readingTools.Find(documents.Active().canonicalPath);
    if(f)for(int n:f->bookmarks)if(n<pdfViewer.PageCount()&&row--==0)return n;
    return -1;
}
void RefreshReadingTools()
{
    if(!pdfPages||!cueList)return;
    static int shownSection=-1,shownPoints=-1,shownWeight=-1;static COLORREF shownColor=CLR_INVALID,shownBackground=CLR_INVALID;
    const bool textChanged=cuesDirty||shownSection!=selectedCue;
    if(cuesDirty){scriptSections=OutlineScript(scriptDraft);selectedCue=std::clamp(selectedCue,0,std::max(0,static_cast<int>(scriptSections.size())-1));
        updatingCues=true;SendMessageW(cueList,LB_RESETCONTENT,0,0);
        for(const auto& section:scriptSections)SendMessageW(cueList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>((section.title.empty()?T(L"Toàn bộ lời nhắc",L"Whole script"):section.title.c_str())));
        updatingCues=false;cuesDirty=false;}
    if(IsPdf()){
        const auto* f=readingTools.Find(documents.Active().canonicalPath);
        const int count=pdfBookmarksOnly?(f?static_cast<int>(std::count_if(f->bookmarks.begin(),f->bookmarks.end(),[](int n){return n<pdfViewer.PageCount();})):0):pdfViewer.PageCount();
        if(SendMessageW(pdfPages,LB_GETCOUNT,0,0)!=count)SendMessageW(pdfPages,LB_SETCOUNT,count,0);
        int row=pdfViewer.GetState().page;
        if(pdfBookmarksOnly){row=-1;int i=0;if(f)for(int n:f->bookmarks)if(n<pdfViewer.PageCount()){if(n==pdfViewer.GetState().page)row=i;++i;}}
        SendMessageW(pdfPages,LB_SETCURSEL,row,0);
        if(GetFocus()!=pdfGoto)SetWindowTextW(pdfGoto,std::to_wstring(pdfViewer.GetState().page+1).c_str());
    }
    SendMessageW(cueList,LB_SETCURSEL,scriptSections.empty()?-1:selectedCue,0);
    if(textChanged){std::wstring text;if(!scriptSections.empty()){const auto& section=scriptSections[selectedCue];text=scriptDraft.substr(section.begin,section.end-section.begin);}
        if(text!=shownCueText){shownCueText=text;SetWindowTextW(cueReader,text.c_str());SendMessageW(cueReader,EM_SETSEL,0,0);}shownSection=selectedCue;}
    if(!textChanged&&shownPoints==readingTools.cuePoints&&shownWeight==preferences.textWeight&&shownColor==TEXT&&shownBackground==CARD)return;
    shownPoints=readingTools.cuePoints;shownWeight=preferences.textWeight;shownColor=TEXT;shownBackground=CARD;SendMessageW(cueReader,EM_SETBKGNDCOLOR,0,CARD);
    CHARFORMAT2W fmt{};fmt.cbSize=sizeof(fmt);fmt.dwMask=CFM_SIZE|CFM_COLOR|CFM_FACE|CFM_WEIGHT;
    fmt.yHeight=readingTools.cuePoints*20;fmt.crTextColor=TEXT;fmt.wWeight=preferences.textWeight;wcscpy_s(fmt.szFaceName,L"Segoe UI");
    POINT pos{};SendMessageW(cueReader,EM_GETSCROLLPOS,0,reinterpret_cast<LPARAM>(&pos));
    SendMessageW(cueReader,EM_SETCHARFORMAT,SCF_ALL,reinterpret_cast<LPARAM>(&fmt));SendMessageW(cueReader,EM_SETSCROLLPOS,0,reinterpret_cast<LPARAM>(&pos));
}
void SyncCueToPage()
{
    if(Blocked()||!IsPdf()||!readingTools.sync)return;
    const auto& path=documents.Active().canonicalPath;const int pageNumber=pdfViewer.GetState().page;
    if(lastCuePath==path&&lastCuePage==pageNumber)return;
    lastCuePath=path;lastCuePage=pageNumber;RefreshReadingTools();int best=-1,bestPage=-1;
    for(size_t i=0;i<scriptSections.size();++i){const int linked=readingTools.LinkedPage(path,scriptSections[i]);if(linked>=0&&linked<=pageNumber&&linked>bestPage){best=static_cast<int>(i);bestPage=linked;}}
    if(best>=0){selectedCue=best;RefreshReadingTools();}
}
void ReadingAction(int command)
{
    if(Blocked()||!IsPdf())return;if(command!=PDF_GOTO)RefreshReadingTools();
    if(readingUnavailable)importError=T(L"QS-D001 - Không đọc được đánh dấu cũ. File lưu được giữ nguyên.",L"QS-D001 - Previous reading tools could not be read. Existing file preserved.");
    switch(command){
    case PDF_TOOLS:{
        RECT anchor{};GetWindowRect(GetDlgItem(window,PDF_TOOLS),&anchor);ToolMenu menu;
        const auto* f=readingTools.Find(documents.Active().canonicalPath);const int n=pdfViewer.GetState().page;
        const bool marked=f&&std::find(f->bookmarks.begin(),f->bookmarks.end(),n)!=f->bookmarks.end();
        const int chosen=menu.Show(window,anchor,dpi,uiFont,{
            {PDF_PAGES,T(L"Ảnh thu nhỏ các trang",L"Page thumbnails"),true,0xeaf0,readingTools.pagesVisible&&!pdfBookmarksOnly},
            {PDF_BOOKMARKS,T(L"Các trang đã đánh dấu",L"Bookmarked pages"),true,0xeaa5,pdfBookmarksOnly&&readingTools.pagesVisible},
            {PDF_BOOKMARK,T(marked?L"Bỏ đánh dấu trang này":L"Đánh dấu trang này",marked?L"Unbookmark this page":L"Bookmark this page"),!readingUnavailable,0xeaa5,marked},
            {PDF_PAGE,T(L"Đến trang...",L"Go to page..."),true,0xea9c},
            {CUE_TOGGLE,T(L"Lời nhắc theo trang",L"Page-linked script"),true,0xea73,readingTools.cuesVisible},
            {CUE_SYNC,T(L"Đồng bộ lời nhắc với PDF",L"Sync script with PDF"),true,0xeb37,readingTools.sync}});
        if(chosen)ReadingAction(chosen);return;}
    case PDF_PAGE:readingTools.pagesVisible=true;pdfBookmarksOnly=false;Layout();SetFocus(pdfGoto);SendMessageW(pdfGoto,EM_SETSEL,0,-1);return;
    case PDF_PAGES:readingTools.pagesVisible=!readingTools.pagesVisible||pdfBookmarksOnly;pdfBookmarksOnly=false;break;
    case PDF_BOOKMARKS:readingTools.pagesVisible=true;pdfBookmarksOnly=true;break;
    case PDF_BOOKMARK:{if(readingUnavailable)break;auto& marks=readingTools.For(documents.Active().canonicalPath).bookmarks;const int n=pdfViewer.GetState().page;
        auto found=std::find(marks.begin(),marks.end(),n);if(found!=marks.end())marks.erase(found);else if(marks.size()<64){marks.push_back(n);std::sort(marks.begin(),marks.end());}
        else {importError=T(L"QS-D002 - Tối đa 64 đánh dấu mỗi PDF.",L"QS-D002 - Up to 64 bookmarks per PDF.");break;}ReadingChanged();break;}
    case PDF_GOTO:{const auto value=TextOf(pdfGoto);unsigned n=0;bool valid=!value.empty()&&value.size()<=5;
        for(wchar_t c:value){if(c<L'0'||c>L'9'){valid=false;break;}n=n*10+c-L'0';}
        if(!valid||!n||n>static_cast<unsigned>(pdfViewer.PageCount()))importError=T(L"QS-D003 - Nhập số trang trong PDF hiện tại.",L"QS-D003 - Enter a page number within this PDF.");
        else {pdfViewer.GoToPage(static_cast<int>(n-1));importError.clear();SetFocus(pdfViewer.Window());SyncCueToPage();}break;}
    case CUE_TOGGLE:readingTools.cuesVisible=!readingTools.cuesVisible;ReadingChanged();break;
    case CUE_SYNC:readingTools.sync=!readingTools.sync;lastCuePage=-1;ReadingChanged();SyncCueToPage();break;
    case CUE_SMALLER:case CUE_LARGER:readingTools.cuePoints=std::clamp(readingTools.cuePoints+(command==CUE_LARGER?2:-2),8,200);ReadingChanged();break;
    case CUE_PREV:case CUE_NEXT:selectedCue=std::clamp(selectedCue+(command==CUE_NEXT?1:-1),0,std::max(0,static_cast<int>(scriptSections.size())-1));
        if(readingTools.sync&&!scriptSections.empty()){const auto linked=readingTools.LinkedPage(documents.Active().canonicalPath,scriptSections[selectedCue]);
            if(linked>=0&&linked<pdfViewer.PageCount()){lastCuePage=linked;lastCuePath=documents.Active().canonicalPath;pdfViewer.GoToPage(linked);}}break;
    case CUE_LINK:if(!scriptSections.empty()&&!readingUnavailable){readingTools.Link(documents.Active().canonicalPath,scriptSections[selectedCue],pdfViewer.GetState().page);ReadingChanged();
        importError=T(L"Đã gắn phần lời nhắc với trang PDF hiện tại.",L"Script section linked to the current PDF page.");}break;
    }
    if(!readingTools.pagesVisible)pdfViewer.ClearThumbnails();
    RefreshReadingTools();Layout();InvalidateRect(pdfPages,nullptr,FALSE);
}
void FillMeetingList()
{
    if(!meetingList)return;meetingRows.clear();auto query=TextOf(meetingSearch);if(!query.empty())CharLowerBuffW(query.data(),static_cast<DWORD>(query.size()));
    for(size_t i=0;i<meetingNotebook.segments.size();++i){const auto& segment=meetingNotebook.segments[i];
        if((meetingFilter==1&&!segment.decision)||(meetingFilter==2&&!segment.action))continue;
        auto hay=segment.speaker+L" "+segment.text;if(!hay.empty())CharLowerBuffW(hay.data(),static_cast<DWORD>(hay.size()));
        if(query.empty()||hay.find(query)!=std::wstring::npos)meetingRows.push_back(i);}
    SendMessageW(meetingList,LB_SETCOUNT,meetingRows.size(),0);int row=-1;for(size_t i=0;i<meetingRows.size();++i)if(static_cast<int>(meetingRows[i])==notebookSelection)row=static_cast<int>(i);
    SendMessageW(meetingList,LB_SETCURSEL,row,0);InvalidateRect(meetingList,nullptr,FALSE);
}
bool CommitMeeting()
{
    if(updatingNotebook||notebookSelection<0||static_cast<size_t>(notebookSelection)>=meetingNotebook.segments.size())return true;
    auto next=meetingNotebook.segments[notebookSelection];next.text=TextOf(meetingEditor);next.speaker=TrimMeetingLine(TextOf(meetingSpeaker));
    next.start=MeetingTime(TrimMeetingLine(TextOf(meetingBegin)));next.end=MeetingTime(TrimMeetingLine(TextOf(meetingEnd)));
    if(next.start< -1||next.end< -1||((next.start<0)!=(next.end<0))||(next.start>=0&&next.end<=next.start)){
        transcriptionNotice=T(L"QS-N002 - Nhập giờ bắt đầu/kết thúc HH:MM:SS.mmm, hoặc để trống cả hai.",L"QS-N002 - Enter start/end as HH:MM:SS.mmm, or leave both blank.");UpdateMeetingReadout();return false;}
    auto& old=meetingNotebook.segments[notebookSelection];
    if(old.text!=next.text||old.speaker!=next.speaker||old.start!=next.start||old.end!=next.end){old=std::move(next);notebookDirty=true;}
    return true;
}
bool SaveMeeting()
{
    KillTimer(window,8);if(notebookUnavailable)return true;if(!CommitMeeting())return false;
    if(!notebookDirty)return true;
    if(notebookUnavailable||!meetingNotebook.Valid()||!meetingNotebook.Save(dataDir)){
        transcriptionNotice=T(L"QS-N005 - Chưa lưu được ghi chép. Kiểm tra quyền ghi và dung lượng.",L"QS-N005 - Notes could not be saved. Check write access and free space.");UpdateMeetingReadout();return false;}
    notebookDirty=false;FillMeetingList();return true;
}
void SelectMeeting(int index)
{
    if(!CommitMeeting()){FillMeetingList();return;}
    notebookSelection=index>=0&&static_cast<size_t>(index)<meetingNotebook.segments.size()?index:-1;
    updatingNotebook=true;
    if(notebookSelection>=0){const auto& s=meetingNotebook.segments[notebookSelection];SetWindowTextW(meetingEditor,s.text.c_str());SetWindowTextW(meetingSpeaker,s.speaker.c_str());
        SetWindowTextW(meetingBegin,MeetingClock(s.start).c_str());SetWindowTextW(meetingEnd,MeetingClock(s.end).c_str());}
    else for(HWND c:{meetingEditor,meetingSpeaker,meetingBegin,meetingEnd})SetWindowTextW(c,L"");
    updatingNotebook=false;SendMessageW(meetingEditor,EM_SETREADONLY,notebookSelection<0||notebookUnavailable,0);FillMeetingList();UpdateMeetingReadout();
}
bool AdoptMeeting(const std::wstring& text,const std::wstring& path,bool provider)
{
    if(notebookUnavailable){transcriptionNotice=T(L"QS-N001 - Không đọc được ghi chép cũ. Bản lưu được giữ nguyên.",L"QS-N001 - Previous notes could not be read. Existing file preserved.");return false;}
    if(!SaveMeeting())return false;
    MeetingNotebook next;if(!next.Parse(text,path,provider&&meetingSettings.provider!=MeetingProvider::Generic)){transcriptionNotice=T(L"QS-N004 - Không có transcript hợp lệ hoặc vượt giới hạn.",L"QS-N004 - No valid transcript, or the input exceeds the limits.");return false;}
    const auto target=dataDir+L"\\meeting-notes.dpapi";
    if(GetFileAttributesW(target.c_str())!=INVALID_FILE_ATTRIBUTES&&!CopyFileW(target.c_str(),(dataDir+L"\\meeting-notes-before-import.dpapi").c_str(),FALSE)){
        transcriptionNotice=T(L"QS-N005 - Không tạo được bản dự phòng ghi chép.",L"QS-N005 - A notes recovery copy could not be created.");return false;}
    if(!next.Save(dataDir)){transcriptionNotice=T(L"QS-N005 - Không lưu được transcript mới. Giữ nguyên ghi chép cũ.",L"QS-N005 - The new transcript could not be saved. Previous notes preserved.");return false;}
    notebookSelection=-1;meetingNotebook=std::move(next);notebookDirty=false;lastMeetingExport=path;
    if(!path.empty()){recentWorkspace.Touch(path,false);PersistRecent();}SelectMeeting(meetingNotebook.segments.empty()?-1:0);
    transcriptionNotice=T(L"Đã lưu transcript trong Cuộc họp.",L"Transcript saved in Meetings.");return true;
}
void MeetingPreflight()
{
    playbackReady=MeetingRecorder::PlaybackAvailable(&preflightPeak);
    speechReady=SpeechRuntimeReady(dataDir,meetingSettings.speechModel);
    windowsSpeechReady=MeetingTranscriber::LanguageAvailable(preferences.transcriptionLanguage==1?TranscriptionLanguage::English:TranscriptionLanguage::Vietnamese);
    UpdateMeetingReadout();
}
void UpdateMeetingReadout()
{
    if(!window)return;
    SetWindowTextW(GetDlgItem(window,NAV_MEETING),T(L"Cuộc họp",L"Meetings"));SetTip(NAV_MEETING,T(L"Cuộc họp",L"Meetings"));
    if(meetingSearch)SendMessageW(meetingSearch,EM_SETCUEBANNER,TRUE,reinterpret_cast<LPARAM>(T(L"Tìm đoạn...",L"Find segments...")));
    static COLORREF editorColor=CLR_INVALID,editorBackground=CLR_INVALID;
    if(meetingEditor&&(editorColor!=TEXT||editorBackground!=CARD)){const bool previousUpdate=updatingNotebook;updatingNotebook=true;editorColor=TEXT;editorBackground=CARD;POINT pos{};SendMessageW(meetingEditor,EM_GETSCROLLPOS,0,reinterpret_cast<LPARAM>(&pos));
        SendMessageW(meetingEditor,EM_SETBKGNDCOLOR,0,CARD);CHARFORMAT2W format{};format.cbSize=sizeof(format);format.dwMask=CFM_COLOR;format.crTextColor=TEXT;
        SendMessageW(meetingEditor,EM_SETCHARFORMAT,SCF_ALL,reinterpret_cast<LPARAM>(&format));SendMessageW(meetingEditor,EM_SETSCROLLPOS,0,reinterpret_cast<LPARAM>(&pos));updatingNotebook=previousUpdate;}
    std::wstring state;
    if(speechInstaller.Running())state=T(L"Đang cài Whisper: ",L"Installing Whisper: ")+std::to_wstring(speechInstaller.Progress())+L"%";
    else if(meetingTranscriber.Running())state=meetingTranscriber.Status(english)+T(L" - Có thể dừng xử lý.",L" - Processing can be stopped.");
    else if(meetingRecorder.Running())state=meetingRecorder.Status(english)+L"\r\n"+T(L"Mức âm thanh: ",L"Playback level: ")+std::to_wstring(meetingRecorder.LevelPercent())+L"%";
    else state=(playbackReady?T(L"Đầu ra Windows: sẵn sàng",L"Windows playback: ready"):T(L"Đầu ra Windows: chưa sẵn sàng",L"Windows playback: unavailable"))+
        std::wstring(L" | ")+(speechReady?L"Whisper":windowsSpeechReady?L"Windows Speech":T(L"Chưa cài nhận dạng - QS-R004",L"Recognizer missing - QS-R004"));
    if(notebookUnavailable)state+=T(L"\r\nQS-N001 - Ghi chép cũ không đọc được, được giữ nguyên.",L"\r\nQS-N001 - Previous notes unreadable, existing file preserved.");
    else if(!transcriptionNotice.empty()){RECT r{};GetClientRect(window,&r);if(MulDiv(r.bottom,96,dpi)<420)state=transcriptionNotice;else state+=L"\r\n"+transcriptionNotice;}
    if(TextOf(GetDlgItem(window,MEETING_STATUS))!=state)SetWindowTextW(GetDlgItem(window,MEETING_STATUS),state.c_str());
    const bool busy=meetingRecorder.Running()||meetingTranscriber.Running()||speechInstaller.Running();
    EnableWindow(GetDlgItem(window,SPEECH_SETUP),!busy);EnableWindow(GetDlgItem(window,SPEECH_MODEL),!busy);
    EnableWindow(GetDlgItem(window,MEETING_CANCEL),meetingTranscriber.Running()||speechInstaller.Running());
    const bool editable=!Blocked()&&!notebookUnavailable&&notebookSelection>=0;
    for(int id:{MEETING_SAVE,MEETING_DECISION,MEETING_ACTION,MEETING_DELETE})EnableWindow(GetDlgItem(window,id),editable);
    for(HWND c:{meetingSpeaker,meetingBegin,meetingEnd})EnableWindow(c,editable);
    EnableWindow(GetDlgItem(window,MEETING_EXPORT),!shuttingDown);
    for(int id:{MEETING_ADD,MEETING_IMPORT})EnableWindow(GetDlgItem(window,id),!Blocked()&&!notebookUnavailable);
    const auto label=[&](int id,const wchar_t* vi,const wchar_t* en){SetWindowTextW(GetDlgItem(window,id),T(vi,en));};
    label(MEETING_VIEW_LIST,L"Các đoạn",L"Segments");label(MEETING_VIEW_EDIT,L"Nội dung",L"Content");label(MEETING_VIEW_META,L"Người / giờ",L"Speaker / time");
    label(MEETING_SAVE,L"Lưu đoạn",L"Save segment");label(MEETING_EXPORT,L"Xuất / thêm",L"Export / more");label(MEETING_CHECK,L"Kiểm tra",L"Check setup");
    label(SPEECH_SETUP,L"Cài Whisper",L"Install Whisper");label(SPEECH_MODEL,meetingSettings.speechModel?L"Small · 466 MiB":L"Base · 142 MiB",meetingSettings.speechModel?L"Small · 466 MiB":L"Base · 142 MiB");
    label(MEETING_ADD,L"Thêm đoạn",L"Add segment");label(MEETING_DELETE,L"Xóa đoạn",L"Delete segment");label(MEETING_CANCEL,L"Dừng xử lý",L"Cancel task");
    label(SPEAKER_LABEL,L"Người nói",L"Speaker");label(TIME_LABEL,L"Giờ đầu / cuối",L"Start / end");
    const MeetingSegment* s=editable?&meetingNotebook.segments[notebookSelection]:nullptr;
    label(MEETING_DECISION,s&&s->decision?L"Quyết định: có":L"Quyết định",s&&s->decision?L"Decision: on":L"Decision");
    label(MEETING_ACTION,s&&s->action?L"Việc: có":L"Việc cần làm",s&&s->action?L"Action: on":L"Action item");
    const wchar_t* filtersVi[]={L"Tất cả",L"Quyết định",L"Việc cần làm"};const wchar_t* filtersEn[]={L"All segments",L"Decisions",L"Action items"};
    SetWindowTextW(GetDlgItem(window,MEETING_FILTER),english?filtersEn[meetingFilter]:filtersVi[meetingFilter]);
}
void OpenMeeting(){Pause();focusMode=false;page=Page::Meeting;MeetingPreflight();FillMeetingList();if(notebookSelection<0&&!meetingNotebook.segments.empty())SelectMeeting(0);Layout();}
void ExportMeeting(int format)
{
    if(Blocked()||!SaveMeeting()||meetingNotebook.segments.empty())return;
    const auto text=format==1?meetingNotebook.Vtt():format==2?meetingNotebook.Minutes(english):meetingNotebook.Text();
    if(text.empty()){transcriptionNotice=T(L"QS-N003 - VTT cần giờ bắt đầu/kết thúc của mọi đoạn. Có thể xuất TXT.",L"QS-N003 - VTT needs start/end times for every segment. TXT remains available.");UpdateMeetingReadout();return;}
    CreateDirectoryW(meetingSettings.outputDirectory.c_str(),nullptr);std::wstring folder,error;
    if(!CanonicalLocalPath(meetingSettings.outputDirectory,true,folder,error)){transcriptionNotice=T(L"QS-N005 - Thư mục xuất chưa ghi được.",L"QS-N005 - Output folder is not writable.");UpdateMeetingReadout();return;}
    const auto target=folder+L"\\Meeting-notes-"+std::to_wstring(GetTickCount64())+(format==1?L".vtt":format==2?L".md":L".txt");
    const int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),nullptr,0,nullptr,nullptr);std::string bytes(std::max(0,n),'\0');
    bool ok=n>0&&WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),bytes.data(),n,nullptr,nullptr);
    HANDLE file=ok?CreateFileW(target.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr):INVALID_HANDLE_VALUE;DWORD written=0;
    if(file!=INVALID_HANDLE_VALUE){ok=WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr)&&written==bytes.size()&&FlushFileBuffers(file);CloseHandle(file);if(!ok)DeleteFileW(target.c_str());}else ok=false;
    if(ok){lastMeetingExport=target;recentWorkspace.Touch(target,false);PersistRecent();transcriptionNotice=T(L"Đã xuất: ",L"Exported: ")+target;}
    else transcriptionNotice=T(L"QS-N005 - Không lưu được file xuất. Kiểm tra quyền ghi và dung lượng.",L"QS-N005 - Export failed. Check write access and free space.");UpdateMeetingReadout();
}
void MeetingAction(int command)
{
    if(command==NAV_MEETING){OpenMeeting();return;}
    if(command==MEETING_CHECK){MeetingPreflight();return;}
    if(command==MEETING_CANCEL){meetingTranscriber.Stop();speechInstaller.Stop();transcriptionHandled=true;speechInstallSeen=true;transcriptionNotice=T(L"QS-R006 - Đã dừng xử lý. Bản ghi được giữ nguyên.",L"QS-R006 - Processing stopped. Recording preserved.");Layout();return;}
    if(command==SPEECH_SETUP){if(meetingRecorder.Running()||meetingTranscriber.Running()||speechInstaller.Running())return;
        if(speechInstaller.Start(dataDir,meetingSettings.speechModel)){speechInstallSeen=false;transcriptionNotice.clear();SetTimer(window,MEETING_TIMER,500,nullptr);}Layout();return;}
    if(command==SPEECH_MODEL){if(meetingRecorder.Running()||meetingTranscriber.Running()||speechInstaller.Running())return;
        meetingSettings.speechModel=1-meetingSettings.speechModel;SaveMeetingSettings(dataDir,meetingSettings);MeetingPreflight();return;}
    if(command==MEETING_EXPORT){
        RECT anchor{};GetWindowRect(GetDlgItem(window,MEETING_EXPORT),&anchor);ToolMenu menu;const bool safe=!Blocked()&&!notebookUnavailable;
        const int chosen=menu.Show(window,anchor,dpi,uiFont,{
            {1,T(L"Xuất transcript TXT",L"Export transcript TXT"),safe,0xeb4b},{2,T(L"Xuất transcript VTT",L"Export transcript VTT"),safe,0xeb4b},
            {3,T(L"Xuất biên bản: quyết định và việc cần làm",L"Export minutes: decisions and action items"),safe,0xeb4b},
            {4,T(L"Thêm transcript vào lời nhắc",L"Append transcript to the script"),safe,0xea73},{5,T(L"Mở file vừa xuất trong QuietShare",L"Open last export in QuietShare"),safe&&!lastMeetingExport.empty(),0xeaf0},
            {6,T(L"Thêm đoạn ghi chép",L"Add a notes segment"),safe,0xea60},{7,T(L"Xóa đoạn đang chọn",L"Delete selected segment"),safe&&notebookSelection>=0,0xea76},
            {8,T(L"Nhập transcript Teams / Zoom / Meet",L"Import Teams / Zoom / Meet transcript"),safe,0xeaf7},
            {9,T(L"Kiểm tra nguồn âm thanh và nhận dạng",L"Check playback and recognition"),true,0xeb77},
            {10,T(L"Cài / sửa Whisper cục bộ",L"Install / repair local Whisper"),!meetingRecorder.Running()&&!meetingTranscriber.Running()&&!speechInstaller.Running(),0xeb51},
            {11,T(L"Cài đặt cuộc họp",L"Meeting settings"),true,0xeb51}});
        if(chosen>=1&&chosen<=3)ExportMeeting(chosen-1);
        else if(chosen==4){if(CommitMeeting()&&meetingNotebook.Text().size()+scriptDraft.size()<=500000){AppendMeetingTranscript(meetingNotebook.Text(),L"");cuesDirty=true;}}
        else if(chosen==5)OpenContentPath(lastMeetingExport);
        else if(chosen==6||chosen==7)MeetingAction(chosen==6?MEETING_ADD:MEETING_DELETE);
        else if(chosen==8)ImportMeetingFile();else if(chosen==9)MeetingPreflight();else if(chosen==10)MeetingAction(SPEECH_SETUP);
        else if(chosen==11){settingsCategory=6;settingsOffset=0;page=Page::Settings;Layout();}
        return;
    }
    if(Blocked()||notebookUnavailable)return;
    if(command==MEETING_SAVE){SaveMeeting();UpdateMeetingReadout();return;}
    if(command==MEETING_FILTER){meetingFilter=(meetingFilter+1)%3;FillMeetingList();UpdateMeetingReadout();return;}
    if(!CommitMeeting())return;
    if(command==MEETING_ADD){if(meetingNotebook.segments.size()>=MeetingNotebook::Limit)return;meetingNotebook.segments.push_back({});notebookDirty=true;SelectMeeting(static_cast<int>(meetingNotebook.segments.size()-1));meetingView=1;Layout();SetFocus(meetingEditor);}
    else if(command==MEETING_DELETE&&notebookSelection>=0){meetingNotebook.segments.erase(meetingNotebook.segments.begin()+notebookSelection);notebookSelection=-1;notebookDirty=true;SelectMeeting(meetingNotebook.segments.empty()?-1:0);}
    else if((command==MEETING_DECISION||command==MEETING_ACTION)&&notebookSelection>=0){auto& s=meetingNotebook.segments[notebookSelection];if(command==MEETING_DECISION)s.decision=!s.decision;else s.action=!s.action;notebookDirty=true;FillMeetingList();UpdateMeetingReadout();}

    if(notebookDirty)SetTimer(window,8,1000,nullptr);UpdateMeetingReadout();
}
void RefreshQuick()
{
    if(!quickList)return;
    SendMessageW(quickList,LB_RESETCONTENT,0,0);quickEntries.clear();
    if(Blocked()||(page!=Page::Quick&&page!=Page::Sets))return;
    auto query=TextOf(quickInput);if(!query.empty())CharLowerBuffW(query.data(),static_cast<DWORD>(query.size()));
    auto add=[&](std::wstring title,std::wstring detail,int kind,std::uint64_t id){
        auto hay=title+L" "+detail;if(!hay.empty())CharLowerBuffW(hay.data(),static_cast<DWORD>(hay.size()));
        if(!query.empty()&&hay.find(query)==std::wstring::npos)return;
        quickEntries.push_back({std::move(title),std::move(detail),kind,id});
        SendMessageW(quickList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(quickEntries.back().title.c_str()));
    };
    if(page==Page::Quick) {
        for(const auto& d:documents.Items())if(d->id||!scriptDraft.empty())add(d->id?d->displayName:T(L"Lời nhắc",L"Script"),d->id?d->canonicalPath:T(L"Lời nhắc cục bộ",L"Local script"),0,d->id);
        for(const auto& t:browser.Tabs())add(t.title.empty()?t.address:t.title,t.address,1,t.id);
        add(T(L"Cuộc họp",L"Meetings"),T(L"Ghi âm, transcript, quyết định và việc cần làm",L"Recording, transcript, decisions and action items"),3,NAV_MEETING);
        add(T(L"Bộ thuyết trình",L"Presentation sets"),T(L"Lưu và mở lại bộ tài liệu",L"Save and reopen a collection"),3,SET_LIBRARY);
        add(T(L"Trình chiếu và xem trước",L"Projection and live preview"),T(L"Nguồn, đích, mã lỗi và cách xử lý",L"Source, destination, error and recovery"),3,NAV_PRESENTATION);
        add(T(L"Đổi sáng / tối",L"Toggle light / dark"),T(L"Chủ đề đơn sắc",L"Monochrome appearance"),3,THEME_TOGGLE);
        add(T(L"Mở file",L"Open file"),L"Ctrl+O",3,OPEN_FILE);
    }
    for(size_t i=0;i<presentationSets.items.size();++i){const auto& s=presentationSets.items[i];add(s.name,
        std::to_wstring(s.files.size())+T(L" tài liệu - Bộ thuyết trình",L" documents - Presentation set"),2,i);}
    if(quickEntries.empty()){
        quickEntries.push_back({page==Page::Sets?T(L"Chưa có bộ thuyết trình",L"No presentation sets yet"):T(L"Không có kết quả",L"No matches"),
            page==Page::Sets?T(L"Nhập tên bên dưới để lưu bộ hiện tại",L"Enter a name below to save the current set"):T(L"Thử tên hoặc đường dẫn khác",L"Try another name or path"),4,0});
        SendMessageW(quickList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(quickEntries.back().title.c_str()));
    }
    SendMessageW(quickList,LB_SETCURSEL,0,0);
    UpdateQuickActions();
}
void OpenQuick(bool sets)
{
    if(Blocked())return;
    if(page!=Page::Quick&&page!=Page::Sets)quickReturn=page;
    Pause();focusMode=false;page=sets?Page::Sets:Page::Quick;
    SetWindowTextW(quickInput,L"");workspaceNotice=setsUnavailable?T(L"QS-W001 - Không đọc được thư viện. Giữ nguyên bản lưu cũ.",L"QS-W001 - Cannot read the library. Existing file preserved."):L"";
    RefreshQuick();Layout();SetFocus(quickInput);
}
void SavePresentationSet()
{
    if(Blocked()||setsUnavailable||!SaveActiveState())return;
    auto name=TextOf(setName);const auto first=name.find_first_not_of(L" \t\r\n"),last=name.find_last_not_of(L" \t\r\n");
    name=first==std::wstring::npos?L"":name.substr(first,last-first+1);
    if(name.empty()||name.size()>80){workspaceNotice=T(L"QS-W002 - Nhập tên bộ (1-80 ký tự).",L"QS-W002 - Enter a set name (1-80 characters).");Layout();return;}
    // Snapshot paths and reading state. Unsaved file drafts stay in the current
    // session; saving a collection never writes over their original files.
    for(const auto& d:documents.Items())if(d->id&&d->dirty){workspaceNotice=T(L"QS-W003 - Lưu file đang sửa trước khi lưu bộ.",L"QS-W003 - Save modified files before saving the set.");Layout();return;}
    PresentationSet saved;saved.name=name;saved.folder=projectTree.Root();saved.script=scriptDraft;saved.scriptView=documents.Get(0)->state;
    for(const auto& d:documents.Items())if(d->id){saved.files.push_back({d->canonicalPath,d->state});if(d->id==documents.Active().id)saved.active=static_cast<unsigned>(saved.files.size());}
    auto next=presentationSets;auto found=std::find_if(next.items.begin(),next.items.end(),[&](const auto& s){return _wcsicmp(s.name.c_str(),name.c_str())==0;});
    if(found!=next.items.end()){
        RECT anchor{};GetWindowRect(setName,&anchor);ToolMenu menu;
        if(menu.Show(window,anchor,dpi,uiFont,{{1,T(L"Thay bộ trùng tên",L"Replace the set with this name"),true,0xeb4b},{0,T(L"Hủy",L"Cancel"),true,0xea76}})!=1||Blocked())return;
        *found=std::move(saved);
    }else if(next.items.size()<PresentationSets::Limit)next.items.push_back(std::move(saved));
    else {workspaceNotice=T(L"QS-W004 - Đã đủ 8 bộ. Xóa một bộ hoặc thay bộ trùng tên.",L"QS-W004 - Eight sets saved. Delete one or replace a matching name.");Layout();return;}
    if(next.Save(dataDir)){presentationSets=std::move(next);workspaceNotice=T(L"Đã lưu bộ thuyết trình trên máy.",L"Presentation set saved locally.");RefreshQuick();}
    else workspaceNotice=T(L"QS-W005 - Không lưu được bộ. Kiểm tra quyền ghi và dung lượng.",L"QS-W005 - Cannot save the set. Check write access and free space.");
    Layout();
}
void LoadPresentationSet(size_t index)
{
    if(Blocked()||index>=presentationSets.items.size()||!SaveActiveState())return;
    const auto saved=presentationSets.items[index];
    RECT anchor{};GetWindowRect(window,&anchor);anchor.bottom=anchor.top+S(72);ToolMenu menu;
    if(menu.Show(window,anchor,dpi,uiFont,{{1,T(L"Mở bộ và thay các tab hiện tại",L"Open set and replace current tabs"),true,0xeaf7},
        {0,T(L"Hủy - giữ phiên đang mở",L"Cancel - keep current session"),true,0xea76}})!=1||Blocked()||!ConfirmFiles())return;
    // Preserve the outgoing script as a DPAPI recovery file before replacing it.
    if(!SaveNotes()||!CopyFileW((dataDir+L"\\notes.dpapi").c_str(),(dataDir+L"\\notes-before-set.dpapi").c_str(),FALSE)){
        workspaceNotice=T(L"QS-W006 - Không tạo được bản dự phòng lời nhắc. Giữ nguyên phiên.",L"QS-W006 - Cannot back up the script. Current session preserved.");Layout();return;}
    Pause();documentHost.CloseExternal();documents.CloseAllFiles();reloadPending=0;findVisible=false;
    cuesDirty=true;scriptDraft=saved.script;auto* script=documents.Get(0);script->content.text=scriptDraft;script->state=saved.scriptView;scriptReading=false;
    unsigned missing=0;DocumentId active=0;
    for(size_t i=0;i<saved.files.size();++i){auto result=documents.Open(saved.files[i].path,importError);
        if(result){documents.Active().state=saved.files[i].view;recentWorkspace.Touch(documents.Active().canonicalPath,false);if(saved.active==i+1)active=result.id;}else ++missing;
        documents.EvictInactiveHeavy();}
    if(saved.folder.empty())projectTree.Clear();else if(!projectTree.OpenFolder(saved.folder,importError)){projectTree.Clear();++missing;}
    else recentWorkspace.Touch(projectTree.Root(),true);
    PersistRecent();
    documents.Activate(active,importError);viewingFile=documents.Active().id!=0;dirty=true;
    // SaveNotes must read this snapshot even when the old editor still exists.
    {const bool file=viewingFile;viewingFile=true;SaveNotes();viewingFile=file;}
    RenderDocument();documents.EvictInactiveHeavy();
    importError=missing?L"QS-W007 - "+std::to_wstring(missing)+T(L" mục không mở được. Kiểm tra lại đường dẫn.",L" items could not be opened. Check their paths."):
        T(L"Đã mở bộ. Lời nhắc trước đó được giữ tại notes-before-set.dpapi.",L"Set opened. Previous script retained in notes-before-set.dpapi.");Layout();
}
void OpenQuickSelection()
{
    if(Blocked())return;const auto index=SendMessageW(quickList,LB_GETCURSEL,0,0);
    if(index<0||static_cast<size_t>(index)>=quickEntries.size())return;const auto entry=quickEntries[index];
    if(entry.kind==0)ActivateDocument(entry.id);
    else if(entry.kind==1){page=Page::Browser;browser.ActivateTab(static_cast<unsigned>(entry.id));Layout();}
    else if(entry.kind==2)LoadPresentationSet(static_cast<size_t>(entry.id));
    else if(entry.id==SET_LIBRARY)OpenQuick(true);
    else if(entry.kind==3){page=quickReturn;SendMessageW(window,WM_COMMAND,static_cast<WPARAM>(entry.id),0);Layout();}
}
LRESULT CALLBACK ProjectionPreviewProc(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    if(msg==WM_ERASEBKGND)return 1;
    if(msg==WM_PAINT){PAINTSTRUCT ps{};auto dc=BeginPaint(h,&ps);
        if(!previewEnabled||!mirror||!mirror->PreviewHasFrame()){
            RECT r{};GetClientRect(h,&r);
            FillRect(dc,&r,bgBrush);FillRoundRect(dc,r,CARD,S(12));
            const bool sending=mirror&&mirror->Running();
            const auto heading=!previewEnabled?T(L"Đã tắt xem trước",L"Preview off"):
                sending?T(L"Đang chờ hình ảnh",L"Waiting for video"):T(L"Chưa chia sẻ",L"Not sharing yet");
            const auto hint=!previewEnabled?T(L"Bấm “Hiện xem trước” để bật lại.",L"Select “Show preview” to turn it back on."):
                sending?T(L"Hình ảnh sẽ xuất hiện khi nguồn sẵn sàng.",L"The preview will appear when the source is ready."):
                monitors.size()==1?T(L"Nhấn Win + P và chọn Extend để dùng màn hình thứ hai.",L"Press Win + P and choose Extend to use a second display."):
                T(L"Bấm “Chọn nguồn” để chia sẻ màn hình, cửa sổ hoặc tab.",L"Choose a source to share a screen, window or tab.");
            const bool showHint=r.right>=S(320)&&r.bottom>=S(98),showIcon=r.right>=S(220)&&r.bottom>=S(144);
            const int detailHeight=showHint?(r.right>=S(460)?S(24):S(42)):0;
            int y=(r.bottom-S(26)-detailHeight-(showIcon?S(44):0))/2;
            if(showIcon){
                DrawCodicon(dc,previewEnabled?0xea7a:0xeae7,{0,y,r.right,y+S(36)},MUTED,S(32),false);
                y+=S(44);
            }
            if(r.right<S(165))DrawCodicon(dc,previewEnabled?0xea7a:0xeae7,r,MUTED,S(22));
            else DrawTextAt(dc,heading,{S(6),y,r.right-S(6),y+S(26)},TEXT,showHint?brandFont:uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            if(showHint)DrawTextAt(dc,hint,{S(12),y+S(30),r.right-S(12),r.bottom-S(4)},MUTED,metaFont,DT_CENTER|DT_WORDBREAK);
        }
        EndPaint(h,&ps);return 0;}
    return DefSubclassProc(h,msg,wp,lp);
}
void UpdateMonitors()
{
    auto source=SelectedMonitor(sourceMonitor),destination=SelectedMonitor(destinationMonitor);
    monitors=EnumerateMonitors();
    const auto [src,dst]=SelectMonitorPair(monitors,source,destination);
    labeledWindowMonitor=nullptr;
    if(monitors.empty())for(HWND combo:{sourceMonitor,destinationMonitor})SendMessageW(combo,CB_RESETCONTENT,0,0);
    UpdateMonitorLabels();
    SendMessageW(sourceMonitor,CB_SETCURSEL,src,0);SendMessageW(destinationMonitor,CB_SETCURSEL,dst,0);
}
void UpdateMonitorLabels()
{
    if(!window||!sourceMonitor||!destinationMonitor||monitors.empty())return;
    const auto current=MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST);
    if(labeledWindowMonitor==current)return;
    labeledWindowMonitor=current;
    for(HWND combo:{sourceMonitor,destinationMonitor}) {
        const int selected=(int)SendMessageW(combo,CB_GETCURSEL,0,0);
        SendMessageW(combo,CB_RESETCONTENT,0,0);
        for(size_t i=0;i<monitors.size();++i) {
            const auto& monitor=monitors[i];
            std::wstring label=combo==sourceMonitor?T(L"Nguồn: Màn ",L"Source: Display "):T(L"Đích: Màn ",L"Target: Display ");
            label+=std::to_wstring(monitor.displayNumber?monitor.displayNumber:(int)i+1);
            if(monitor.primary)label+=T(L" · Chính",L" · Main");
            if(monitor.handle==current)label+=T(L" · Cửa sổ này",L" · This window");
            label+=L" · "+std::to_wstring(monitor.bounds.right-monitor.bounds.left)+L"x"+std::to_wstring(monitor.bounds.bottom-monitor.bounds.top);
            SendMessageW(combo,CB_ADDSTRING,0,(LPARAM)label.c_str());
        }
        SendMessageW(combo,CB_SETCURSEL,std::clamp(selected,0,(int)monitors.size()-1),0);
        SendMessageW(combo,CB_SETDROPPEDWIDTH,S(480),0);
    }
}
std::wstring ShareWindowName(HWND candidate,DWORD &process,DWORD &thread)
{
    if(!IsWindowVisible(candidate)||IsIconic(candidate)||candidate==GetShellWindow())return {};
    const auto flags=GetWindowLongPtrW(candidate,GWL_EXSTYLE);
    if((flags&WS_EX_TOOLWINDOW)||(!(flags&WS_EX_APPWINDOW)&&GetWindow(candidate,GW_OWNER)))return {};
    thread=GetWindowThreadProcessId(candidate,&process);
    if(!thread||!process||process==GetCurrentProcessId())return {};
    DWORD cloaked=0;
    if(SUCCEEDED(DwmGetWindowAttribute(candidate,DWMWA_CLOAKED,&cloaked,sizeof(cloaked)))&&cloaked)return {};
    wchar_t title[512]{};
    return GetWindowTextW(candidate,title,static_cast<int>(std::size(title)))>0?title:L"";
}
std::wstring ShareDisplayName(const MonitorInfo &monitor)
{
    return T(L"Màn hình ",L"Display ")+std::to_wstring(monitor.displayNumber)+L" · "+
        std::to_wstring(monitor.bounds.right-monitor.bounds.left)+L" × "+
        std::to_wstring(monitor.bounds.bottom-monitor.bounds.top);
}
std::wstring ShareTabName(const BrowserTab &tab,size_t index)
{
    const auto number=L"Tab "+std::to_wstring(index+1);
    return preferences.numberedBrowserTabs||tab.title.empty()?number:number+L" · "+tab.title.substr(0,150);
}
int ShareSelection()
{
    const int row=static_cast<int>(SendMessageW(shareList,LB_GETCURSEL,0,0));
    return row>=0&&row<static_cast<int>(shareSources.size())?row:-1;
}
bool CanChooseSource()
{
    return !masked&&!verifying&&!storageBlocked&&privacy.applied&&topologyKnown&&!cloned;
}
void UpdateSharePicker()
{
    const bool canList=CanChooseSource()&&(sourceCategory!=SHARE_TAB||!Blocked());
    const bool canConfirm=canList&&!confirmingSource&&ShareSelection()>=0;
    EnableWindow(GetDlgItem(window,SHARE_CONFIRM),canConfirm);
    EnableWindow(GetDlgItem(window,SHARE_REFRESH),canList);
    const wchar_t *hint=sourceCategory==SHARE_DISPLAY?
        (preferences.keepCursorOnSource?
            T(L"Chọn màn có QuietShare. Chuột sẽ ở lại màn này.",L"Choose the QuietShare screen. The mouse will stay on it."):
            T(L"Chọn màn có QuietShare. Chuột có thể sang màn khác.",L"Choose the QuietShare screen. The mouse can cross screens.")):
        sourceCategory==SHARE_WINDOW?
        T(L"Nếu thu nhỏ cửa sổ đang chia sẻ, bạn sẽ nghe âm báo và cửa sổ tự hiện lại.",
          L"If you minimize the shared window, an alert sounds and the window reopens."):
        T(L"Chọn một tab của QuietShare. Các tab khác vẫn riêng tư.",L"Choose a QuietShare tab. Other tabs stay private.");
    if(!canList)hint=T(L"Nguồn đang khóa. Kiểm tra WGC và chế độ mở rộng màn hình.",L"Sources are locked. Check WGC and extended display mode.");
    else if(shareSources.empty())hint=sourceCategory==SHARE_TAB?
        T(L"Mở một trang trong trình duyệt QuietShare rồi thử lại.",L"Open a page in the QuietShare browser, then try again."):
        T(L"Chưa có nguồn phù hợp. Chọn Làm mới để kiểm tra lại.",L"No eligible sources. Select Refresh to check again.");
    const auto text=shareHint.empty()||!canList?std::wstring(hint):shareHint;
    const HWND label=GetDlgItem(window,SHARE_HINT);
    if(TextOf(label)!=text)SetWindowTextW(label,text.c_str());
}
void FillShareSources(unsigned preferredTab=0)
{
    SendMessageW(shareList,LB_RESETCONTENT,0,0);
    shareSources.clear();
    if(CanChooseSource()) {
        if(sourceCategory==SHARE_DISPLAY) {
            const auto destination=SelectedMonitor(destinationMonitor);
            for(const auto &monitor:monitors) {
                if(monitors.size()>1&&monitor.stableId==destination)continue;
                shareSources.push_back({ShareDisplayName(monitor),monitor.stableId});
            }
        } else if(sourceCategory==SHARE_WINDOW) {
            EnumWindows([](HWND candidate,LPARAM)->BOOL {
                ShareSource source;
                source.label=ShareWindowName(candidate,source.process,source.thread);
                if(!source.label.empty()){source.hwnd=candidate;shareSources.push_back(std::move(source));}
                return TRUE;
            },0);
        } else if(!Blocked()) {
            const auto tabs=browser.Tabs();
            for(size_t i=0;i<tabs.size();++i)if(tabs[i].ready) {
                ShareSource source;
                source.label=ShareTabName(tabs[i],i);
                source.tabId=tabs[i].id;
                shareSources.push_back(std::move(source));
            }
        }
    }
    int select=-1;
    for(size_t i=0;i<shareSources.size();++i) {
        const auto &source=shareSources[i];
        auto label=source.label;
        if(source.tabId&&source.tabId==tabProjection.id&&mirror->Running())
            label+=T(L" · Đang chia sẻ",L" · Sharing");
        if(SendMessageW(shareList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()))!=static_cast<LRESULT>(i)){
            SendMessageW(shareList,LB_RESETCONTENT,0,0);shareSources.clear();select=-1;break;
        }
        if(preferredTab&&preferredTab==source.tabId)select=static_cast<int>(i);
    }
    if(select>=0)SendMessageW(shareList,LB_SETCURSEL,select,0);
    UpdateSharePicker();
}
void OpenSharePicker(int category)
{
    if(!mirror||masked||storageBlocked||verifying||confirmingSource||page==Page::ShareSources)return;
    shareReturn=page;shareReturnFocusMode=focusMode;shareReturnFocus=GetFocus();
    UpdateMonitors();
    sharePreviousDestination=SelectedMonitor(destinationMonitor);
    shareHint.clear();focusMode=false;page=Page::ShareSources;sharePickerOpen=true;
    sourceCategory=category;
    if(!sourceCategory)sourceCategory=mirror->Running()&&activeSourceCategory?activeSourceCategory:SHARE_DISPLAY;
    FillShareSources(category==SHARE_TAB?browser.ActiveTabId():0);
    Layout();
    SetFocus(IsWindowVisible(shareList)?shareList:GetDlgItem(window,SHARE_CANCEL));
}
void ReleaseSharePicker(bool accepted)
{
    sharePickerOpen=false;
    if(!accepted&&confirmingSource) {
        mirror->Stop();ResetTabProjection();browser.SetCaptureTab(0);
    }
    if(!accepted)for(size_t i=0;i<monitors.size();++i)if(monitors[i].stableId==sharePreviousDestination) {
        SendMessageW(destinationMonitor,CB_SETCURSEL,i,0);break;
    }
    SendMessageW(shareList,LB_RESETCONTENT,0,0);shareSources.clear();shareHint.clear();
}
void CloseSharePicker(bool accepted)
{
    ReleaseSharePicker(accepted);
    page=accepted&&shareReturn!=Page::Browser?Page::Presentation:shareReturn;
    focusMode=!accepted&&shareReturnFocusMode;
    Layout();
    if(IsWindowVisible(shareReturnFocus)&&IsWindowEnabled(shareReturnFocus))SetFocus(shareReturnFocus);
    else SetFocus(GetDlgItem(window,page==Page::Browser?WEB_MENU:MIRROR_START));
}
void ResetTabProjection()
{
    if(!tabProjection.id)return;
    const unsigned next=tabProjection.serial+1;
    tabProjection=TabProjection{};
    tabProjection.serial=next;
    browser.SetCaptureTab(0);
}
void PumpTabProjection()
{
    // The picker may already have pinned the next tab while verification
    // pumps messages. Do not interpret the previous tab's unpin as a close.
    if(!tabProjection.id||confirmingSource)return;
    if(!mirror->Running()){ResetTabProjection();return;}
    const unsigned id=tabProjection.id, serial=tabProjection.serial;
    if(!browser.HasCaptureTab(id)) {
        mirror->Stop();ResetTabProjection();
        shareStopReason=T(L"Tab đã đóng hoặc không còn khả dụng. Chọn nguồn để chia sẻ tiếp.",
                          L"The tab closed or became unavailable. Choose a source to share again.");
        ShowProjectionStoppedNotice();Layout();return;
    }
    const auto now=GetTickCount64();
    if(!tabProjection.blank&&now-tabProjection.lastFrame>=1200) {
        mirror->BlankFrame();tabProjection.blank=true;
    }
    if(tabProjection.pending||now<tabProjection.nextRequest||verifying)return;
    // Bound the JPEG encode/decode path to twelve requests per second.
    tabProjection.nextRequest=now+84;
    tabProjection.pending=browser.CaptureTabFrame(id,[id,serial](std::vector<unsigned char> jpeg){
        const auto current=[id,serial]{return tabProjection.id==id&&tabProjection.serial==serial&&
            mirror&&mirror->Running()&&browser.HasCaptureTab(id)&&!masked&&!verifying&&!shuttingDown;};
        if(tabProjection.serial!=serial)return;
        tabProjection.pending=false;
        LoadedContent decoded;
        BITMAP bitmap{};
        if(!current()||jpeg.empty()||!DecodeBrowserFrame(jpeg,decoded)||
            GetObjectW(decoded.image,sizeof(bitmap),&bitmap)!=sizeof(bitmap)||!bitmap.bmBits||!current())return;
        if(mirror->SubmitFrame(bitmap.bmBits,decoded.width,decoded.height,bitmap.bmWidthBytes)&&current()) {
            tabProjection.lastFrame=GetTickCount64();tabProjection.blank=false;
        }
    });
}
void ConfirmShareSource()
{
    const int row=ShareSelection();
    if(page!=Page::ShareSources||confirmingSource||!CanChooseSource()||row<0)return;
    const auto source=shareSources[row];
    if(sourceCategory==SHARE_WINDOW) {
        DWORD process=0,thread=0;
        if(ShareWindowName(source.hwnd,process,thread)!=source.label||process!=source.process||thread!=source.thread) {
            shareHint=T(L"Cửa sổ đã thay đổi. Hãy chọn lại nguồn.",L"The window changed. Choose a source again.");
            FillShareSources();return;
        }
    }
    if(sourceCategory==SHARE_TAB) {
        if(Blocked())return;
        const auto tabs=browser.Tabs();
        if(std::none_of(tabs.begin(),tabs.end(),[&](const BrowserTab &tab){return tab.id==source.tabId&&tab.ready;})) {
            shareHint=T(L"Tab đã thay đổi. Hãy chọn lại nguồn.",L"The tab changed. Choose a source again.");
            FillShareSources();return;
        }
    }
    const auto destination=SelectedMonitor(destinationMonitor);
    auto anchor=source.monitorId;
    if(anchor.empty()) {
        const auto current=MonitorFromWindow(window,MONITOR_DEFAULTTONULL);
        const auto monitor=std::find_if(monitors.begin(),monitors.end(),[current](const MonitorInfo &m){return m.handle==current;});
        if(monitor!=monitors.end())anchor=monitor->stableId;
    }
    const bool reuseTab=source.tabId&&tabProjection.id&&mirror->Running()&&destination==sharePreviousDestination;
    const unsigned previousTab=tabProjection.id;
    confirmingSource=true;
    if(source.tabId&&!browser.SetCaptureTab(source.tabId)) {
        confirmingSource=false;
        if(!sharePickerOpen)return;
        shareHint=T(L"Tab chưa sẵn sàng để chia sẻ.",L"This tab is not ready to share.");
        UpdateSharePicker();return;
    }
    if(!sharePickerOpen||shuttingDown||!window){confirmingSource=false;return;}
    if(reuseTab&&source.tabId!=previousTab)mirror->BlankFrame();
    documentHost.Hide();verifying=true;
    // Apply the same concealed layout as a manual WGC check before Start
    // pumps timers. Otherwise the timer sees a new privacy loss and unpins
    // the selected tab during an ordinary, successful verification.
    Layout();
    if(!sharePickerOpen||shuttingDown||!window){verifying=false;confirmingSource=false;return;}
    // Scoped sources never become monitor capture inputs. The monitor anchor
    // is used for the protected control window and the optional mouse boundary.
    bool started=reuseTab;
    if(!started) {
        if(source.tabId)started=mirror->StartFrames(anchor,destination);
        else if(source.hwnd)started=mirror->StartWindow(anchor,destination,source.hwnd,mirrorPointer);
        else started=mirror->Start(anchor,destination,mirrorPointer);
    }
    verifying=false;
    confirmingSource=false;
    if(!sharePickerOpen||shuttingDown||!window)return;
    if(!started) {
        if(Blocked())browser.Lock();
        if(previousTab&&mirror->Running())browser.SetCaptureTab(previousTab);
        else {ResetTabProjection();browser.SetCaptureTab(0);}
        shareStopReason.clear();shareReturn=Page::Presentation;CloseSharePicker(true);return;
    }
    if(source.tabId) {
        if(source.tabId!=previousTab||!reuseTab)
            tabProjection=TabProjection{source.tabId,tabProjection.serial+1};
    } else ResetTabProjection();
    for(size_t i=0;i<monitors.size();++i)if(monitors[i].stableId==anchor) {
        SendMessageW(sourceMonitor,CB_SETCURSEL,i,0);break;
    }
    activeSourceCategory=sourceCategory;activeSourceLabel=source.label;shareStopReason.clear();
    recoveryVisible=false;ClearProjectionStoppedNotice();CloseSharePicker(true);
    PumpTabProjection();
}
void VerifyPrivacy()
{
    if(qa || verifying || !mirror || masked || storageBlocked)return;
    if(mirror->Running()) {
        // A quick check validates the live session; a new canary would replace
        // its capture and deliberately stop an otherwise healthy projection.
        if(!mirror->HandleDisplayChange()){browser.Lock();documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);}
        Layout();return;
    }
    UpdateMonitors();
    verifying=true;documentHost.Hide();Layout();privacy=ApplyPrivacy(window);topologyKnown=TryGetDisplayCloned(cloned);
    mirror->Verify(window,SelectedMonitor(sourceMonitor));
    verifying=false;Layout();
}
void RunFind(bool forward)
{
    if(Blocked())return;std::wstring query=TextOf(findInput);if(query.empty())return;
    bool found=false;
    if(IsCode())found=codeViewer.Find(query,forward);
    else if(IsPdf())found=pdfViewer.Find(query,forward);
    else {
        CHARRANGE selection{};SendMessageW(editor,EM_EXGETSEL,0,(LPARAM)&selection);
        FINDTEXTEXW search{};search.chrg={forward?selection.cpMax:selection.cpMin,forward?-1:0};search.lpstrText=query.c_str();
        auto result=SendMessageW(editor,EM_FINDTEXTEXW,forward?FR_DOWN:0,(LPARAM)&search);
        if(result<0){search.chrg={forward?0:GetWindowTextLengthW(editor),forward?-1:0};result=SendMessageW(editor,EM_FINDTEXTEXW,forward?FR_DOWN:0,(LPARAM)&search);}
        if(result>=0){SendMessageW(editor,EM_EXSETSEL,0,(LPARAM)&search.chrgText);SendMessageW(editor,EM_SCROLLCARET,0,0);found=true;}
    }
    findMessage=found?L"":IsPdf()&&!pdfViewer.HasText()?T(L"PDF ảnh không có lớp chữ để tìm.",L"This scanned PDF has no searchable text."):
                                      T(L"Không tìm thấy. Thử từ khác.",L"No match. Try another term.");
    if(IsPdf())UpdateButtons();
    InvalidateRect(window,nullptr,FALSE);
}
void OverflowMenu()
{
    std::vector<ToolMenuItem> entries;bool safe=!Blocked();
    auto item=[&](int id,const wchar_t*vn,const wchar_t*en,bool enabled=true){
        wchar_t icon=id==OPEN_FILE?0xea7f:id==OPEN_FOLDER?0xeaf7:id==FIND?0xea6d:
            id==PLAY?0xeb2c:id==TOPMOST?0xeb2b:id==FOCUS?0xeb4c:
            id==CLOSE_APPLICATION||id==CLOSE_TAB||id==CLOSE_OTHERS||id==CLOSE_FILES?0xea76:0xeb51;
        std::wstring label=T(vn,en);
        const std::pair<int,PreferenceCommand> bindings[]={{OPEN_FILE,PreferenceCommand::OpenFile},{OPEN_FOLDER,PreferenceCommand::OpenFolder},
            {MODE,PreferenceCommand::Reading},{FOCUS,PreferenceCommand::Focus},{PLAY,PreferenceCommand::AutoScroll}};
        for(const auto& binding:bindings)if(id==binding.first)label=label.substr(0,label.find(L"   "))+L"   "+ShortcutLabel(preferences.Key(binding.second));
        entries.push_back({id,label,enabled,icon});};
    item(OPEN_FILE,L"Mở file...   Ctrl+O",L"Open files...   Ctrl+O",safe);
    item(QUICK_SWITCH,L"Chuyển nhanh   Ctrl+K",L"Quick switch   Ctrl+K",safe);
    item(SET_LIBRARY,L"Bộ thuyết trình",L"Presentation sets",safe);
    item(OPEN_FOLDER,L"Mở dự án...   Ctrl+Shift+O",L"Open project...   Ctrl+Shift+O",safe);
    item(SAVE_FILE,L"Lưu file   Ctrl+S",L"Save file   Ctrl+S",safe&&viewingFile&&preferences.allowFileEditing&&!IsImage()&&!IsPdf());
    item(HOME_SCRIPT,L"Soạn lời nhắc",L"Compose script",safe);
    item(WRAP,L"Tự xuống dòng",L"Word wrap",safe&&!IsImage()&&!IsPdf());
    if(!IsCode()&&!IsImage()&&!IsPdf())item(TEXT_WEIGHT,L"Độ đậm chữ",L"Text weight",safe);
    item(FIND,L"Tìm...   Ctrl+F",L"Find...   Ctrl+F",safe&&!IsImage());
    item(MODE,L"Soạn / Đọc   Ctrl+Enter",L"Edit / Read   Ctrl+Enter",safe);
    if(!IsImage()&&!IsCode()&&!IsPdf()) {
        item(PLAY,L"Chạy / Dừng cuộn   Space",L"Start / stop scrolling   Space",safe);
    }
    if(IsPdf()) {
        item(PDF_PREV,L"Trang PDF trước",L"Previous PDF page",safe&&pdfViewer.GetState().page>0);
        item(PDF_NEXT,L"Trang PDF sau",L"Next PDF page",safe&&pdfViewer.GetState().page+1<pdfViewer.PageCount());
        item(FIT_WIDTH,L"PDF vừa chiều ngang",L"Fit PDF width",safe);
    }
    item(FOCUS,L"Tập trung   F11",L"Focus   F11");
    item(VERIFY_PRIVACY,L"Kiểm tra WGC",L"Verify WGC",!masked&&!verifying);
    item(MIRROR_ACTION,mirror&&mirror->Running()?L"Dừng trình chiếu":L"Bắt đầu trình chiếu",mirror&&mirror->Running()?L"Stop projection":L"Start projection",IsWindowEnabled(GetDlgItem(window,MIRROR_ACTION)));
    item(NAV_SETTINGS,L"Cài đặt...",L"Settings...");
    item(CLOSE_TAB,L"Đóng tab   Ctrl+W",L"Close tab   Ctrl+W",safe&&viewingFile);
    item(CLOSE_OTHERS,L"Đóng các tab khác",L"Close other tabs",safe);
    item(CLOSE_FILES,L"Đóng mọi file",L"Close all file tabs",safe);
    item(VERIFY_PRIVACY,L"Kiểm tra WGC",L"Verify WGC privacy",!masked);
    item(CLOSE_APPLICATION,L"Đóng ứng dụng   Alt+F4",L"Close application   Alt+F4");
    RECT r{};GetWindowRect(GetDlgItem(window,OVERFLOW),&r);
    ToolMenu menu;
    int selected=menu.Show(window,r,dpi,uiFont,std::move(entries));
    if(selected)SendMessageW(window,WM_COMMAND,selected,0);
}
void OpenContentMenu()
{
    if(Blocked())return;
    std::vector<DocumentId> ids;
    for(const auto& doc:documents.Items())if(doc->id)ids.push_back(doc->id);
    size_t offset=0;
    while(!Blocked()) {
        std::vector<ToolMenuItem> entries;
        const size_t end=std::min(ids.size(),offset+8);
        for(size_t i=offset;i<end;++i)if(const auto* doc=documents.Get(ids[i]))
            entries.push_back({7000+int(i),doc->displayName+(doc->dirty?L" *":L""),true,
                               0xea7f,doc->id==documents.Active().id});
        if(offset)entries.push_back({6998,T(L"Tệp trước",L"Previous files"),true,0xea9b});
        if(end<ids.size())entries.push_back({6999,T(L"Tệp tiếp",L"More files"),true,0xea9c});
        entries.push_back({OPEN_FILE,T(L"Mở file…",L"Open files…"),true,0xea7f});
        entries.push_back({HOME_SCRIPT,T(L"Soạn lời nhắc",L"Compose script"),true,0xea73,documents.Active().id==0});
        RECT anchor{};GetWindowRect(GetDlgItem(window,NAV_SCRIPT),&anchor);
        ToolMenu menu;const int action=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
        if(Blocked())return;
        if(action==6998){offset-=8;continue;}
        if(action==6999){offset+=8;continue;}
        if(action>=7000&&size_t(action-7000)<ids.size()) {
            focusMode=false;
            if(ids[action-7000]==documents.Active().id){page=Page::Content;Layout();SetFocus(ContentWindow());}
            else ActivateDocument(ids[action-7000]);
        } else if(action)SendMessageW(window,WM_COMMAND,action,0);
        return;
    }
}
void LayoutMenu()
{
    std::vector<ToolMenuItem> entries={
        {QUICK_SWITCH,T(L"Chuyển nhanh   Ctrl+K",L"Quick switch   Ctrl+K"),!Blocked(),0xea6d},
        {SET_LIBRARY,T(L"Bộ thuyết trình",L"Presentation sets"),!Blocked(),0xeaf7},
        {SHOW_ACTIVITY,T(L"Thanh điều hướng",L"Activity bar"),true,0xeb51,activityVisible},
        {SHOW_TREE,T(L"Explorer   Ctrl+B",L"Explorer   Ctrl+B"),!Blocked(),0xeaf7,treeVisible},
        {SHOW_TABS,T(L"Thanh tab",L"Tab bar"),true,0xea7f,tabsVisible},
        {SHOW_TOOLBAR,T(L"Thanh công cụ",L"Toolbar"),true,0xeb51,toolbarVisible},
        {SHOW_STATUS,T(L"Thanh trạng thái",L"Status bar"),true,0xeb01,statusVisible},
        {RESET_LAYOUT,T(L"Khôi phục bố cục",L"Reset layout"),true,0xeb37},
        {NAV_HOME,T(L"Trang chủ",L"Home"),true,0xeb06},
        {NAV_SCRIPT,T(L"Tệp đang mở",L"Open files"),!Blocked(),0xeaf0},
        {HOME_SCRIPT,T(L"Soạn lời nhắc",L"Compose script"),!Blocked(),0xea73},
        {NAV_BROWSER,T(L"Trình duyệt",L"Browser"),true,0xeb01},
        {NAV_MEETING,T(L"Cuộc họp",L"Meetings"),true,0xeba7},
        {NAV_PRESENTATION,T(L"Trình chiếu",L"Presentation"),true,0xea7a},
        {NAV_SETTINGS,T(L"Cài đặt",L"Settings"),true,0xeb51}};
    RECT anchor{};GetWindowRect(GetDlgItem(window,LAYOUT_MENU),&anchor);
    ToolMenu menu;const int selected=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
    if(selected)SendMessageW(window,WM_COMMAND,selected,0);
}
void ToggleFocus()
{
    focusMode = !focusMode;
    if (focusMode && !Blocked()) { if(!viewingFile)SetReading(true); }
    page = Page::Content;
    Layout();
    SetFocus(ContentWindow());
}
LRESULT CALLBACK ImageProc(HWND h, UINT message, WPARAM wp, LPARAM lp)
{
    static POINT previous{};
    if (message == WM_PAINT)
    {
        PAINTSTRUCT paint{}; HDC dc = BeginPaint(h, &paint);
        RECT bounds{}; GetClientRect(h, &bounds);
        HDC buffer = CreateCompatibleDC(dc);
        HBITMAP bitmap = CreateCompatibleBitmap(dc, std::max(1L,bounds.right), std::max(1L,bounds.bottom));
        HGDIOBJ old = SelectObject(buffer, bitmap);
        FillRect(buffer, &bounds, cardBrush);
        if (!Blocked() && IsImage())
        {
            DrawImage(buffer, ActiveContent(), bounds, imageZoom, CARD, panX, panY);
        }
        BitBlt(dc,0,0,bounds.right,bounds.bottom,buffer,0,0,SRCCOPY);
        SelectObject(buffer,old); DeleteObject(bitmap); DeleteDC(buffer);
        EndPaint(h, &paint); return 0;
    }
    if (message == WM_ERASEBKGND) return 1;
    if (message == WM_LBUTTONDOWN && !Blocked())
    {
        SetFocus(h); SetCapture(h); previous = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)}; return 0;
    }
    if (message == WM_MOUSEMOVE && GetCapture() == h)
    {
        POINT now{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        panX += now.x - previous.x; panY += now.y - previous.y; previous = now;
        InvalidateRect(h,nullptr,FALSE); return 0;
    }
    if (message == WM_LBUTTONUP) { if(GetCapture()==h) ReleaseCapture(); return 0; }
    if (message == WM_MOUSEWHEEL)
    {
        if (GetKeyState(VK_CONTROL) & 0x8000) AdjustFont(GET_WHEEL_DELTA_WPARAM(wp)>0?2:-2);
        else { panY += GET_WHEEL_DELTA_WPARAM(wp)/2; InvalidateRect(h,nullptr,FALSE); }
        return 0;
    }
    if (message == WM_KEYDOWN)
    {
        if (wp==VK_ESCAPE && focusMode) { ToggleFocus(); return 0; }
        if (wp==L'0' && (GetKeyState(VK_CONTROL) & 0x8000)) { ResetFont(); return 0; }
        if (wp==VK_LEFT) panX += S(24); else if(wp==VK_RIGHT) panX -= S(24);
        else if(wp==VK_UP) panY += S(24); else if(wp==VK_DOWN) panY -= S(24);
        else if(wp==VK_ADD || wp==VK_OEM_PLUS) AdjustFont(2);
        else if(wp==VK_SUBTRACT || wp==VK_OEM_MINUS) AdjustFont(-2);
        else return DefWindowProcW(h,message,wp,lp);
        InvalidateRect(h,nullptr,FALSE); return 0;
    }
    return DefWindowProcW(h,message,wp,lp);
}
void DrawCenteredMessage(HDC dc, RECT bounds, const wchar_t *heading, const wchar_t *body)
{
    InflateRect(&bounds, -S(16), -S(12));
    RECT headingRect{0, 0, bounds.right - bounds.left, 0};
    RECT bodyRect = headingRect;
    HGDIOBJ old = SelectObject(dc, brandFont);
    DrawTextW(dc, heading, -1, &headingRect, DT_CENTER | DT_WORDBREAK | DT_CALCRECT);
    SelectObject(dc, metaFont);
    DrawTextW(dc, body, -1, &bodyRect, DT_CENTER | DT_WORDBREAK | DT_CALCRECT);
    SelectObject(dc, old);
    int total = headingRect.bottom + S(8) + bodyRect.bottom;
    int top = bounds.top + std::max(0L, (bounds.bottom - bounds.top - total) / 2);
    RECT headingDraw{bounds.left, top, bounds.right, top + headingRect.bottom};
    DrawTextAt(dc, heading, headingDraw, TEXT, brandFont, DT_CENTER | DT_WORDBREAK);
    RECT bodyDraw{bounds.left, headingDraw.bottom + S(8), bounds.right,
                  std::min(bounds.bottom, headingDraw.bottom + S(8) + bodyRect.bottom)};
    DrawTextAt(dc, body, bodyDraw, MUTED, metaFont, DT_CENTER | DT_WORDBREAK);
}
void Paint(HDC dc)
{
    RECT client{};GetClientRect(window,&client);
    if(page==Page::Home){HBRUSH home=CreateSolidBrush(HOME_BG);FillRect(dc,&client,home);DeleteObject(home);}else FillRect(dc,&client,bgBrush);
    if(!focusMode&&activityVisible)DrawSidebar(dc,railWidth,client.bottom,compactUi);
    RECT title{S(contentLeft),S(12),S(contentRight),S(40)};
    if(page==Page::Settings){title.left=S(contentLeft);title.right=S(contentRight-140);}
    if(page==Page::Presentation||page==Page::ShareSources)title.right=S(contentRight-100);
    if(page==Page::Home){title.right=S(contentRight-132);title.top=S(homeCompact?8:14);title.bottom=S(homeCompact?36:46);}
    if(!focusMode && page!=Page::Content && !(page==Page::Browser&&browser.Enabled()))DrawTextAt(dc,page==Page::Home?T(L"Trang chủ",L"Home"):
        page==Page::Settings?T(L"Cài đặt",L"Settings"):page==Page::Diagnostics?T(L"Chẩn đoán",L"Diagnostics"):page==Page::Meeting?T(L"Cuộc họp",L"Meetings"):page==Page::Browser?T(L"Trình duyệt",L"Browser"):page==Page::Quick?T(L"Chuyển nhanh",L"Quick switch"):
        page==Page::Sets?T(L"Bộ thuyết trình",L"Presentation sets"):page==Page::ShareSources?(mirror&&mirror->Running()?T(L"Đổi nguồn",L"Switch source"):T(L"Chọn nguồn",L"Choose source")):T(L"Trình chiếu",L"Presentation"),title,TEXT,page==Page::Home&&homeCompact?brandFont:titleFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
    if(page==Page::Content || focusMode) {
        FillRoundRect(dc,contentCardRect,CARD,S(2));
        if(explorerRect.right>explorerRect.left) {
            FillRoundRect(dc,explorerRect,CARD,S(2));
            RECT header=explorerRect;header.left+=S(12);header.right-=S(32);header.bottom=header.top+S(32);
            DrawTextAt(dc,L"Explorer",header,MUTED,metaFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            if(splitterHovered||splitterDragging) {
                RECT line=splitterRect;line.left+=S(3);line.right-=S(3);
                FillRoundRect(dc,line,ACCENT,S(2));
            }
        }
        if(Blocked()) {
            const auto revealHint=ShortcutLabel(preferences.Key(PreferenceCommand::Mask))+T(L" để mở lại.",L" to reveal.");
            const wchar_t *heading=storageBlocked?T(L"Lời nhắc đang khóa",L"Script locked"):
                masked?T(L"Đã che nội dung",L"Content hidden"):
                cloned?T(L"Đang dùng Duplicate",L"Duplicate display mode"):
                verifying?T(L"Đang kiểm tra WGC",L"Verifying WGC privacy"):
                !topologyKnown?T(L"Chưa xác định màn hình",L"Display layout unknown"):T(L"Chưa xác minh capture",L"Capture not verified");
            const wchar_t *body=storageBlocked?T(L"Bản lưu cũ được giữ nguyên. Kiểm tra quyền đọc tệp lời nhắc.",L"Old script preserved. Check access to the saved script."):
                masked?revealHint.c_str():
                cloned?T(L"Win+P > Extend, hoặc chia sẻ riêng một cửa sổ.",L"Use Win+P > Extend, or share an individual window."):
                T(L"Chọn Kiểm tra WGC trên thanh bên hoặc Trang chủ để mở nội dung.",L"Select Verify WGC in the sidebar or on Home to unlock your content.");
            DrawCenteredMessage(dc,contentCardRect,heading,body);
        }
    }
    else if(page==Page::Browser) {
        FillRoundRect(dc,contentCardRect,CARD,S(2));
        if(!Blocked()&&browser.Enabled()&&IsWindowVisible(webAddress)) {
            RECT input{};GetWindowRect(webAddress,&input);MapWindowPoints(nullptr,window,(POINT*)&input,2);InflateRect(&input,1,1);
            HPEN border=CreatePen(PS_SOLID,1,DIVIDER);auto old=SelectObject(dc,border),brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
            RoundRect(dc,input.left,input.top,input.right,input.bottom,S(6),S(6));SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(border);
        }
        const auto browserPrivacyHint=ShortcutLabel(preferences.Key(PreferenceCommand::Mask))+T(L" để mở lại hoặc kiểm tra WGC.",L" to reveal, or verify WGC.");
        if(Blocked()||(!browser.Ready()&&browser.State()!=3))DrawCenteredMessage(dc,contentCardRect,
            Blocked()?T(L"Nội dung đang che",L"Content hidden"):T(L"Web",L"Web"),
            Blocked()?browserPrivacyHint.c_str():browser.Status(english).c_str());
    }
    else if(page==Page::Home) {
        if(homeRecentVisible) {
            const RECT& list=homeRecentRect;
            DrawTextAt(dc,T(L"Gần đây",L"Recent"),{list.left,list.top-S(34),list.right-S(172),list.top-S(4)},TEXT,brandFont);
            if(Blocked()||recentWorkspace.entries.empty()) {
                const int mid=(list.top+list.bottom)/2;
                const bool tall=list.bottom-list.top>=S(112);
                if(tall)DrawCodicon(dc,Blocked()?0xeb53:0xea82,
                    {list.left,mid-S(46),list.right,mid-S(12)},MUTED,S(26));
                const int y=mid+(tall?4:0);
                const auto hint=Blocked()?T(L"Lịch sử đang khóa",L"History locked"):
                    T(L"Chưa có file hay dự án gần đây",L"No recent files or projects");
                DrawTextAt(dc,hint,{list.left,y-S(12),list.right,y+S(12)},TEXT,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                if(tall)DrawTextAt(dc,Blocked()?T(L"Kiểm tra WGC để xem lịch sử.",L"Verify WGC to view your history."):
                    T(L"Kéo file vào đây để mở.",L"Drop a file here to open it."),
                    {list.left,y+S(14),list.right,y+S(38)},MUTED,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            }
            const int count=Blocked()?0:std::min(recentRows,static_cast<int>(recentWorkspace.entries.size()-recentOffset));
            HBRUSH rule=CreateSolidBrush(DIVIDER);
            for(int i=0;i<std::max(1,count);++i) {
                const int y=list.top+S(i*homeRowHeight);
                RECT separator{list.left,y,list.right,y+1};FillRect(dc,&separator,rule);
            }
            DeleteObject(rule);
        }
        const RECT& panel=homeProtectionRect;
        FillRoundRect(dc,panel,HOME_CARD,S(16));
        const bool brief=panel.right-panel.left<S(420);
        const int inset=S(14);
        DrawTextAt(dc,brief?T(L"Bảo vệ",L"Protection"):T(L"Trạng thái bảo vệ",L"Protection status"),
            {panel.left+inset,panel.top+S(4),panel.right-S(activityVisible?86:208),panel.top+S(34)},TEXT,brandFont,
            DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        DWORD affinity=0;const bool excluded=GetWindowDisplayAffinity(window,&affinity)&&affinity==0x11;
        const int lineHeight=S(homeCompact?20:25);
        RECT line{panel.left+inset,panel.top+S(homeCompact?34:40),panel.right-inset,0};
        auto statusLine=[&](wchar_t glyph,const wchar_t* label,COLORREF icon,COLORREF ink) {
            line.bottom=line.top+lineHeight;
            DrawCodicon(dc,glyph,{line.left,line.top,line.left+S(18),line.bottom},icon,S(16));
            DrawTextAt(dc,label,{line.left+S(26),line.top,line.right,line.bottom},ink,uiFont,
                DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            line.top=line.bottom;
        };
        statusLine(excluded?0xeab2:0xea74,excluded?
            T(L"Windows đã chấp nhận loại trừ",L"Windows accepted exclusion"):
            T(L"Windows chưa loại trừ cửa sổ",L"Windows exclusion pending"),excluded?GREEN:AMBER,excluded?TEXT:AMBER);
        statusLine(0xea70,brief?T(L"Chưa xác minh phía người xem",L"Viewer unverified"):
            T(L"Chưa xác minh hình ảnh phía người xem",L"The viewer’s screen has not been verified"),MUTED,MUTED);
    }
    else if(page==Page::Settings) {
        FillRect(dc,&settingsCardRect,bgBrush);
        const int saved=SaveDC(dc);IntersectClipRect(dc,settingsViewport.left,settingsViewport.top,settingsViewport.right,settingsViewport.bottom);
        for(const auto& line:settingsLines) {
            if(line.control==-4){HBRUSH rule=CreateSolidBrush(DIVIDER);FillRect(dc,&line.bounds,rule);DeleteObject(rule);continue;}
            if(line.control==-3){FillRoundRect(dc,line.bounds,CARD,S(8));RECT sample=line.bounds;InflateRect(&sample,-S(14),-S(8));
                sample.bottom=sample.top+S(24);DrawTextAt(dc,T(L"Đọc rõ, tập trung hơn.",L"Clear text. Fewer distractions."),sample,TEXT,brandFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                sample.top+=S(28);sample.bottom+=S(28);DrawTextAt(dc,T(L"Xem trước màu và chữ của giao diện.",L"Preview the interface colors and text."),sample,MUTED,metaFont,DT_LEFT|DT_SINGLELINE|DT_END_ELLIPSIS);continue;}
            if(line.control==-1) {
                std::wstring status=(privacy.applied?T(L"Windows: đã nhận loại trừ capture",L"Windows: capture exclusion accepted"):T(L"Windows: chưa nhận loại trừ capture",L"Windows: capture exclusion not accepted"))+
                    std::wstring(L"\n")+(mirror&&mirror->IsVerified()?T(L"WGC: đã xác minh cục bộ",L"WGC: verified locally"):T(L"WGC: chưa xác minh",L"WGC: unverified"))+
                    L"\n"+T(L"Người xem: chưa được xác minh",L"Viewer: unverified");
                DrawTextAt(dc,status,line.bounds,MUTED,uiFont,DT_LEFT|DT_WORDBREAK);
                continue;
            }
            if(line.heading)DrawTextAt(dc,line.text,line.bounds,TEXT,brandFont);
            else {
                RECT measure{0,0,line.bounds.right-line.bounds.left,0};auto old=SelectObject(dc,uiFont);
                DrawTextW(dc,line.text.c_str(),-1,&measure,DT_LEFT|DT_WORDBREAK|DT_CALCRECT);SelectObject(dc,old);
                RECT label=line.bounds;label.top+=(label.bottom-label.top-measure.bottom)/2;label.bottom=label.top+measure.bottom;
                DrawTextAt(dc,line.text,label,TEXT,uiFont,DT_LEFT|DT_WORDBREAK);
            }
        }
        for(const auto& setting:numericSettings) {
            FillRoundRect(dc,setting.bounds,ELEVATED,S(8));
            const HWND focus=GetFocus();const bool focused=focus==setting.input||focus==GetDlgItem(window,setting.decrement)||focus==GetDlgItem(window,setting.increment);
            HPEN pen=CreatePen(PS_SOLID,1,setting.input==sizeInput&&!sizeError.empty()?AMBER:focused?ACCENT:DIVIDER);
            auto old=SelectObject(dc,pen),brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
            RoundRect(dc,setting.bounds.left,setting.bounds.top,setting.bounds.right,setting.bounds.bottom,S(8),S(8));
            SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(pen);
        }
        if(IsWindowVisible(sizeInput)) {
        DrawTextAt(dc,sizeError.empty()?(IsCode()||IsPdf()||IsImage()?L"25-400%":L"8-200 pt"):sizeError,
            settingsSizeHint,sizeError.empty()?MUTED:AMBER,metaFont,DT_RIGHT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        }
        RestoreDC(dc,saved);
    }
    else if(page==Page::Presentation) {
        DWORD affinity=0;const bool excluded=GetWindowDisplayAffinity(window,&affinity)&&affinity==0x11;
        const bool verified=mirror&&mirror->IsVerified(),wide=contentRight-contentLeft>=540;
        const RECT row=projectionStepsBounds;
        const int width=row.right-row.left,midY=wide?row.bottom:(row.top+row.bottom)/2;
        const int second=row.left+(wide?width*40/100:width-S(132)),third=wide?row.left+width*64/100:row.left;
        auto status=[&](RECT cell,bool ok,const wchar_t* label){
            RECT icon=cell;icon.right=icon.left+S(17);cell.left+=S(22);
            DrawCodicon(dc,ok?0xeab2:0xea74,icon,ok?GREEN:MUTED,S(14));
            DrawTextAt(dc,label,cell,MUTED,metaFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        };
        status({row.left,row.top,second,midY},excluded,excluded?
            T(L"Windows đã nhận loại trừ",L"Windows exclusion accepted"):
            T(L"Windows chưa loại trừ",L"Windows exclusion pending"));
        status({second,row.top,wide?third:row.right,midY},verified,verified?
            T(L"WGC đã đạt",L"WGC passed"):T(L"WGC chưa đạt",L"WGC unverified"));
        status({third,wide?row.top:midY,row.right,row.bottom},false,T(L"Đầu nhận chưa xác minh",L"Receiver unverified"));
        // The native status child exposes this fixed diagnostic text to assistive tools.
    }
    else if(page==Page::Meeting) {if(Blocked())DrawCenteredMessage(dc,contentCardRect,T(L"Transcript đang khóa",L"Transcript locked"),T(L"Kiểm tra WGC để xem nội dung.",L"Verify WGC to view the content."));}
    else if(page==Page::Quick||page==Page::Sets) {
        if(Blocked())DrawCenteredMessage(dc,contentCardRect,T(L"Nội dung đang khóa",L"Content locked"),T(L"Kiểm tra WGC để mở thư viện.",L"Verify WGC to open the library."));
        else if(quickEntries.empty()){RECT r{};GetWindowRect(quickList,&r);MapWindowPoints(nullptr,window,reinterpret_cast<POINT*>(&r),2);InflateRect(&r,-S(12),-S(12));
            DrawTextAt(dc,page==Page::Sets?T(L"Chưa lưu bộ nào. Nhập tên và chọn Lưu bộ.",L"No saved sets. Enter a name and select Save set."):T(L"Không có kết quả.",L"No matches."),r,MUTED,uiFont,DT_LEFT|DT_WORDBREAK);}
    }
    if(focusMode||!statusVisible)return;
    RECT footer{S(contentLeft),client.bottom-S(20),S(contentRight),client.bottom-S(2)};
    std::wstring label=projectionStoppedNotice?T(L"Trình chiếu đã dừng - xem Cài đặt > Trình chiếu.",L"Projection stopped - see Settings > Projection."):
        Blocked()?T(L"Nội dung đang khóa",L"Content locked"):
        page==Page::Settings&&!preferenceError.empty()?preferenceError:
        page==Page::Meeting?std::to_wstring(meetingNotebook.segments.size())+T(L" đoạn ghi chép",L" notes segments"):
        meetingTranscriber.Running()?meetingTranscriber.Status(english):!transcriptionNotice.empty()?transcriptionNotice:
        (meetingRecorder.Running()||meetingRecorder.ErrorCode()!=0)?meetingRecorder.Status(english):page==Page::Browser?(browser.Ready()?browser.Status(english):L""):
        (page==Page::Quick||page==Page::Sets)&&!workspaceNotice.empty()?workspaceNotice:
        saveFailed?T(L"Không lưu được lời nhắc",L"Script save failed"):
        savedNoteRecovered&&!dirty&&!reading?T(L"Đã giữ bản dự phòng lời nhắc cũ",L"Old script recovery copy preserved"):
        dirty?T(L"Đang lưu...",L"Saving..."):!sizeError.empty()?sizeError:!findMessage.empty()?findMessage:
        !importError.empty()?importError:IsPdf()?std::to_wstring(pdfViewer.GetState().page+1)+L" / "+std::to_wstring(pdfViewer.PageCount()):
        viewingFile?ActiveContent().displayName:L"";
    if(!projectionStoppedNotice&&!saveFailed&&importError.empty()) {
        if(page==Page::Home)label=L"QuietShare " QUIETSHARE_VERSION_WIDE;
        if(page==Page::Presentation||page==Page::ShareSources)
            label=mirror&&mirror->Running()?T(L"Đang chia sẻ",L"Sharing"):T(L"Chưa chia sẻ",L"Not sharing");
    }
    size_t split=label.find(L" / ");if(split!=std::wstring::npos && !IsPdf())label=english?label.substr(split+3):label.substr(0,split);
    DrawTextAt(dc,label,footer,projectionStoppedNotice||saveFailed||!importError.empty()?AMBER:MUTED,metaFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
}
void DrawActionIcon(HDC dc,int id,RECT r,COLORREF color)
{
    wchar_t glyph=id==SMALLER?0xeb3b:id==LARGER?0xea60:id==FOCUS?(focusMode?0xeb4d:0xeb4c):
        id==PDF_TOOLS?0xea7c:id==PDF_GOTO?0xea9c:id==CUE_PREV?0xeab5:id==CUE_NEXT?0xeab6:id==MASK?(masked?0xeae7:0xea70):id==QUICK_SWITCH?0xea6d:id==THEME_TOGGLE?0xeac6:id==WEB_NEW_TAB?0xea60:id==TOPMOST||id==PIN_WINDOW?0xeb2b:id==OPEN_FILE?0xea7f:
        id==PLAY?(running?0xead1:0xeb2c):id==MODE?0xea73:id==OVERFLOW||id==WEB_MENU?0xea7c:id==LAYOUT_MENU?0xebeb:id==SHOW_TREE?0xea76:
        id==BROWSER_TOGGLE||id==FIND_CLOSE?0xea76:id==WEB_GO?0xea9c:
        id==WEB_ZOOM_OUT||id==OPACITY_LESS||id==ICON_SMALLER?0xeb3b:
        id==WEB_ZOOM_IN||id==OPACITY_MORE||id==ICON_LARGER?0xea60:
        id==WEB_AUDIO?(preferences.browserMuted?0xeb24:0xeb75):
        id==MEETING_RECORD?(meetingRecorder.Running()?0xeba5:0xeba7):
        id==FIND_PREV?0xeab5:0xeab6;
    DrawCodicon(dc,glyph,r,color,S(14));
}
void DrawButtonContents(DRAWITEMSTRUCT *item)
{
    if(item->CtlID==PDF_PAGE) {
        FillRect(item->hDC,&item->rcItem,bgBrush);
        DrawTextAt(item->hDC,TextOf(item->hwndItem),item->rcItem,TEXT,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        return;
    }
    if(page==Page::Home&&(item->CtlID==OPEN_DROP||item->CtlID==OPEN_FOLDER||item->CtlID==HOME_PREVIEW||item->CtlID==SOFTWARE_UPDATE||(item->CtlID>=RECENT_FIRST&&item->CtlID<RECENT_FIRST+18))){
        const bool action=item->CtlID<RECENT_FIRST;
        const bool disabled=(item->itemState&ODS_DISABLED)!=0,hover=hoveredButton==item->hwndItem&&!disabled,pressed=(item->itemState&ODS_SELECTED)!=0;
        HBRUSH homeSurface=CreateSolidBrush(HOME_BG);FillRect(item->hDC,&item->rcItem,homeSurface);DeleteObject(homeSurface);
        RECT r=item->rcItem;InflateRect(&r,-1,-1);
        if(action){
            const bool update=item->CtlID==SOFTWARE_UPDATE;
            const auto state=update?softwareUpdater.Snapshot().state:UpdateState::Current;
            const bool primary=item->CtlID==OPEN_DROP||(update&&(state==UpdateState::Available||state==UpdateState::Ready));
            const COLORREF base=primary?ACCENT:HOME_CARD;
            const COLORREF surface=disabled?ELEVATED:pressed?ACCENT_DARK:hover?(primary?MixThemeColor(ACCENT,HOME_BG,14):HOVER):base;
            if(!primary) {
                FillRoundRect(item->hDC,r,MixThemeColor(DIVIDER,TEXT,12),S(14));
                InflateRect(&r,-1,-1);
            }
            FillRoundRect(item->hDC,r,surface,S(12));
            const COLORREF color=disabled?DISABLED:primary?(ThemeLuma(surface)>150?RGB(24,24,24):RGB(255,255,255)):TEXT;
            const auto label=TextOf(item->hwndItem);
            const auto font=!update&&r.right>=S(158)?brandFont:uiFont;
            auto old=SelectObject(item->hDC,font);SIZE text{};
            GetTextExtentPoint32W(item->hDC,label.c_str(),static_cast<int>(label.size()),&text);SelectObject(item->hDC,old);
            if((update||contentRight-contentLeft>=440)&&r.right-r.left>=text.cx+S(44)) {
                const int x=(r.right+r.left-text.cx-S(26))/2;
                DrawCodicon(item->hDC,update?0xea77:primary?0xea7f:item->CtlID==OPEN_FOLDER?0xeaf7:0xea70,
                    {x,r.top,x+S(18),r.bottom},color,S(17));
                r.left+=S(26);
            }
            DrawTextAt(item->hDC,label,r,color,font,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);
        }else if(!Blocked()){
            const size_t index=recentOffset+(item->CtlID-RECENT_FIRST)/3;const int part=(item->CtlID-RECENT_FIRST)%3;
            if(index<recentWorkspace.entries.size()){
                const auto& entry=recentWorkspace.entries[index];
                if(part) {
                    if(hover||(part==1&&entry.pinned))FillRoundRect(item->hDC,r,hover?HOVER:PIN_BG,S(8));
                    DrawCodicon(item->hDC,part==1?0xeb2b:0xea76,r,part==1&&entry.pinned?GREEN:MUTED,S(16));
                }
                else{
                    if(hover)FillRoundRect(item->hDC,r,HOVER,S(8));
                    const int mid=(r.top+r.bottom)/2;
                    RECT tile{S(4),mid-S(17),S(34),mid+S(17)};FillRoundRect(item->hDC,tile,ELEVATED,S(10));
                    DrawFileTypeIcon(item->hDC,FileIconForName(entry.path,entry.folder),{S(10),mid-S(9),S(28),mid+S(9)});
                    const auto name=entry.path.substr(entry.path.find_last_of(L"\\/")+1);
                    DrawTextAt(item->hDC,name,{S(44),S(2),r.right-S(6),S(homeCompact?20:28)},TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                    DrawTextAt(item->hDC,LocalParentFolder(entry.path),{S(44),S(homeCompact?20:28),r.right-S(6),S(homeCompact?36:48)},MUTED,metaFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                }
            }
        }
        if(GetFocus()==item->hwndItem&&!(SendMessageW(window,WM_QUERYUISTATE,0,0)&UISF_HIDEFOCUS)){
            RECT focus=item->rcItem;InflateRect(&focus,-4,-4);DrawFocusRect(item->hDC,&focus);
        }
        return;
    }
    if(page==Page::Settings&&(SettingsCategoryIndex(item->CtlID)>=0||item->CtlID==SETTINGS_CATEGORY)){
        const bool selected=SettingsCategoryIndex(item->CtlID)==settingsCategory;const bool hover=hoveredButton==item->hwndItem;RECT r=item->rcItem;
        FillRect(item->hDC,&r,bgBrush);if(selected||hover)FillRoundRect(item->hDC,r,selected?ACCENT_DARK:HOVER,S(7));
        const int category=item->CtlID==SETTINGS_CATEGORY?settingsCategory:SettingsCategoryIndex(item->CtlID);
        const unsigned icons[]={0xeb51,0xeaf0,0xeb7f,0xea7a,0xea65,0xeb01,0xeba7,0xea83};
        if(settingsWide||item->CtlID==SETTINGS_CATEGORY){RECT icon=r;icon.left+=S(10);icon.right=icon.left+S(18);DrawCodicon(item->hDC,icons[category],icon,MUTED,S(16));
            r.left+=S(38);r.right-=S(item->CtlID==SETTINGS_CATEGORY?30:8);DrawTextAt(item->hDC,TextOf(item->hwndItem),r,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);
        }else {InflateRect(&r,-S(3),0);DrawTextAt(item->hDC,TextOf(item->hwndItem),r,TEXT,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);}
        if(item->CtlID==SETTINGS_CATEGORY){RECT arrow=item->rcItem;arrow.left=arrow.right-S(28);DrawCodicon(item->hDC,0xeab4,arrow,MUTED,S(16));}
        if(item->itemState&ODS_FOCUS)DrawFocusRect(item->hDC,&item->rcItem);return;
    }
    if(page==Page::Settings && SettingsSwitch(item->CtlID)) {
        const int id=item->CtlID;const bool value=id==REMEMBER_SIZE?preferences.rememberWindowSize:id==ALLOW_EDIT?preferences.allowFileEditing:id==TOPMOST?topmost:id==SHOW_ACTIVITY?activityVisible:id==SHOW_TREE?treeVisible:
            id==SHOW_TABS?tabsVisible:id==SHOW_TOOLBAR?toolbarVisible:id==SHOW_STATUS?statusVisible:id==INCLUDE_IGNORED?projectTree.IncludeIgnored():
            id==BROWSER_TOGGLE?browser.Enabled():id==POINTER?mirrorPointer:id==KEEP_CURSOR_ON_SOURCE?preferences.keepCursorOnSource:id==BROWSER_MUTED?preferences.browserMuted:
            id==BROWSER_CAMERA?preferences.browserAllowCamera:id==BROWSER_MICROPHONE?preferences.browserAllowMicrophone:id==MEETING_TRANSCRIBE?meetingSettings.transcriptionEnabled:
            id==SCRIPT_TAB_LABELS?preferences.numberedDocumentTabs:id==BROWSER_TAB_LABELS?preferences.numberedBrowserTabs:id==PREVIEW_TOGGLE?previewEnabled:IsCode()?codeViewer.GetState().wrap:documents.Active().state.wrap;
        const bool disabled=item->itemState&ODS_DISABLED,hover=hoveredButton==item->hwndItem;
        FillRect(item->hDC,&item->rcItem,bgBrush);
        RECT button=item->rcItem;InflateRect(&button,-1,-1);
        if(hover&&!disabled)FillRoundRect(item->hDC,button,HOVER,S(8));
        RECT track{button.right-S(44),button.top+S(6),button.right-S(8),button.top+S(24)};
        const COLORREF trackColor=disabled?DIVIDER:value?(id==TOPMOST?PIN_BG:ACCENT):ELEVATED;
        FillRoundRect(item->hDC,track,trackColor,S(18));
        const int knobLeft=track.left+S(value?20:2);
        RECT knob{knobLeft,track.top+S(2),knobLeft+S(14),track.bottom-S(2)};
        const COLORREF knobColor=value?(ThemeLuma(trackColor)>150?RGB(24,24,24):RGB(255,255,255)):TEXT;
        FillRoundRect(item->hDC,knob,disabled?DISABLED:knobColor,S(14));
        RECT label=button;label.right=track.left-S(8);
        DrawTextAt(item->hDC,T(value?L"Bật":L"Tắt",value?L"On":L"Off"),label,disabled?DISABLED:MUTED,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        if(GetFocus()==item->hwndItem&&!(SendMessageW(window,WM_QUERYUISTATE,0,0)&UISF_HIDEFOCUS)) {
            HPEN pen=CreatePen(PS_SOLID,std::max(1,S(1)),ACCENT);auto old=SelectObject(item->hDC,pen),brush=SelectObject(item->hDC,GetStockObject(NULL_BRUSH));
            RoundRect(item->hDC,button.left,button.top,button.right,button.bottom,S(8),S(8));SelectObject(item->hDC,brush);SelectObject(item->hDC,old);DeleteObject(pen);
        }
        return;
    }
    if(page==Page::Settings && (item->CtlID==CUSTOM_BACKGROUND||item->CtlID==CUSTOM_PANEL||item->CtlID==CUSTOM_TEXT||item->CtlID==CUSTOM_ACCENT)) {
        const bool disabled=(item->itemState&ODS_DISABLED)!=0,hover=hoveredButton==item->hwndItem&&!disabled;
        FillRect(item->hDC,&item->rcItem,cardBrush);
        RECT button=item->rcItem;InflateRect(&button,-1,-1);if(hover)FillRoundRect(item->hDC,button,HOVER,S(8));
        COLORREF color=item->CtlID==CUSTOM_BACKGROUND?customThemeColors.background:item->CtlID==CUSTOM_PANEL?customThemeColors.panel:item->CtlID==CUSTOM_TEXT?customThemeColors.text:customThemeColors.accent;
        RECT swatch{button.left+S(8),button.top+S(7),button.left+S(38),button.bottom-S(7)};
        FillRoundRect(item->hDC,swatch,disabled?DISABLED:color,S(6));
        HPEN border=CreatePen(PS_SOLID,std::max(1,S(1)),disabled?DIVIDER:theme.border);auto oldPen=SelectObject(item->hDC,border),oldBrush=SelectObject(item->hDC,GetStockObject(NULL_BRUSH));
        RoundRect(item->hDC,swatch.left,swatch.top,swatch.right,swatch.bottom,S(6),S(6));SelectObject(item->hDC,oldBrush);SelectObject(item->hDC,oldPen);DeleteObject(border);
        DrawTextAt(item->hDC,ColorHex(color),{button.left+S(48),button.top,button.right-S(8),button.bottom},disabled?DISABLED:TEXT,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        if(GetFocus()==item->hwndItem&&!(SendMessageW(window,WM_QUERYUISTATE,0,0)&UISF_HIDEFOCUS)){RECT focus=button;InflateRect(&focus,-2,-2);DrawFocusRect(item->hDC,&focus);}
        return;
    }
    bool disabled = (item->itemState & ODS_DISABLED) != 0;
    const bool railAction=activityVisible&&(item->CtlID==MIRROR_ACTION||item->CtlID==NAV_MEETING||
        (item->CtlID==VERIFY_PRIVACY&&page!=Page::Presentation));
    const bool category=SettingsCategoryIndex(item->CtlID)>=0;
    bool nav = railAction||item->CtlID == NAV_SCRIPT || item->CtlID == NAV_READ || item->CtlID == NAV_HOME || item->CtlID == NAV_SETTINGS || item->CtlID==NAV_PRESENTATION || item->CtlID==NAV_BROWSER;
    bool activeNav = (item->CtlID == NAV_SCRIPT && page == Page::Content) ||
                     (item->CtlID == NAV_READ && page == Page::Content && reading) ||
                     (item->CtlID == NAV_HOME && page == Page::Home) ||
                     (item->CtlID == NAV_SETTINGS && page == Page::Settings) || (item->CtlID==NAV_PRESENTATION && (page==Page::Presentation||page==Page::ShareSources)) || (item->CtlID==NAV_BROWSER&&page==Page::Browser) ||
                     (category&&settingsCategory==SettingsCategoryIndex(item->CtlID))||(item->CtlID==MIRROR_ACTION&&mirror&&mirror->Running())||
                     (page==Page::ShareSources&&static_cast<int>(item->CtlID)==sourceCategory)||
                     (item->CtlID==NAV_MEETING&&(meetingRecorder.Running()||page==Page::Meeting))||
                     (page==Page::Meeting&&item->CtlID==MEETING_VIEW_LIST+meetingView);
    bool primary = item->CtlID == PLAY || item->CtlID == OPEN_FILE || (item->CtlID==BROWSER_TOGGLE&&!browser.Enabled()) ||
                   item->CtlID==MIRROR_START || item->CtlID==SHARE_CONFIRM;
    bool pressed = (item->itemState & ODS_SELECTED) != 0;
    bool hover = hoveredButton == item->hwndItem && !disabled;
    bool zoom = item->CtlID == SMALLER || item->CtlID == LARGER;
    const bool stepper=StepperButton(item->CtlID);
    const bool readingToggle=(item->CtlID==WRAP&&(IsCode()?codeViewer.GetState().wrap:documents.Active().state.wrap))||(item->CtlID==TEXT_WEIGHT&&preferences.textWeight>=600);
    const bool pinnedWindow=(item->CtlID==PIN_WINDOW||item->CtlID==TOPMOST)&&topmost;
    COLORREF color = disabled    ? CARD
                     : pressed   ? (primary ? ACCENT_DARK : DIVIDER)
                     : hover     ? HOVER
                     : activeNav ? (page==Page::Home?PIN_BG:ACCENT_DARK)
                     : primary   ? ACCENT
                     : nav       ? SIDEBAR
                                 : ELEVATED;
    if (primary && hover && !pressed)
        color = MixThemeColor(ACCENT,BG,12);
    if(page==Page::Browser&&!nav&&!(item->CtlID==BROWSER_TOGGLE&&!browser.Enabled())&&!hover&&!pressed)
        color=BG;
    const bool settingsRow=page==Page::Settings&&std::find(clippedSettingsControls.begin(),clippedSettingsControls.end(),item->hwndItem)!=clippedSettingsControls.end();
    const bool protectionLink=page==Page::Home&&(item->CtlID==HOME_SETTINGS||(!activityVisible&&item->CtlID==VERIFY_PRIVACY));
    if(page==Page::Home&&!nav&&!primary)color=pressed?DIVIDER:hover?HOVER:protectionLink?ELEVATED:HOME_BG;
    if(nav&&!activeNav&&!pressed&&!hover)color=page==Page::Home?HOME_RAIL:SIDEBAR;
    if(readingToggle&&!disabled)color=hover?HOVER:ACCENT_DARK;
    if(pinnedWindow&&!disabled)color=hover?HOVER:PIN_BG;
    const bool strip=page==Page::Content||page==Page::Browser||focusMode;
    if(strip&&!nav&&!primary&&!readingToggle&&!pinnedWindow&&!hover&&!pressed)color=BG;
    const COLORREF primaryText=ThemeLuma(color)>150?RGB(24,24,24):RGB(255,255,255);
    HBRUSH background = CreateSolidBrush(page==Page::Home?(nav?HOME_RAIL:protectionLink?HOME_CARD:HOME_BG):nav ? SIDEBAR : page==Page::Settings&&(zoom||stepper) ? ELEVATED : settingsRow ? CARD : BG);
    FillRect(item->hDC, &item->rcItem, background);
    DeleteObject(background);
    RECT button = item->rcItem;
    InflateRect(&button, -1, -1);
    if ((!zoom&&!stepper) || hover || pressed)
        FillRoundRect(item->hDC, button, color, S(8));
    if (nav)
    {
        COLORREF iconColor = disabled ? DISABLED : (activeNav ? TEXT : MUTED);
        wchar_t glyph=item->CtlID==NAV_HOME?0xeb06:item->CtlID==NAV_SCRIPT?0xeaf0:
            item->CtlID==NAV_SETTINGS?0xeb51:item->CtlID==NAV_PRESENTATION?0xea70:item->CtlID==NAV_BROWSER?0xeb01:item->CtlID==VERIFY_PRIVACY?0xeab2:
            item->CtlID==MIRROR_ACTION?(mirror&&mirror->Running()?0xead1:0xeb2c):
            item->CtlID==NAV_MEETING?(meetingRecorder.Running()?0xeba5:0xeba7):0xea7a;
        if(railAction&&!disabled&&((mirror&&mirror->IsVerified())||item->CtlID==NAV_MEETING))
            iconColor=item->CtlID==MIRROR_ACTION&&mirror->Running()?GREEN:
                item->CtlID==VERIFY_PRIVACY?GREEN:meetingRecorder.Running()?RGB(220,80,72):TEXT;
        if(activeNav&&!disabled){
            const int middle=(button.bottom+button.top)/2;
            FillRoundRect(item->hDC,{button.left,middle-S(8),button.left+S(3),middle+S(8)},TEXT,S(3));
        }
        if(compactUi)DrawCodicon(item->hDC,glyph,button,iconColor,S(17));
        else {
            DrawCodicon(item->hDC,glyph,{S(10),button.top,S(34),button.bottom},iconColor,S(18));
            const auto label=item->CtlID==MIRROR_ACTION?
                (mirror&&mirror->Running()?T(L"Dừng chiếu",L"Stop sharing"):T(L"Chia sẻ",L"Share")):
                item->CtlID==VERIFY_PRIVACY?T(L"Kiểm tra WGC",L"Verify WGC"):TextOf(item->hwndItem);
            DrawTextAt(item->hDC,label,{S(42),button.top,button.right-S(5),button.bottom},disabled?DISABLED:TEXT,
                uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);
        }
    }
    else if(page==Page::ShareSources&&item->CtlID>=SHARE_DISPLAY&&item->CtlID<=SHARE_TAB) {
        const auto label=TextOf(item->hwndItem);
        RECT textBounds=button;
        if(button.right-button.left>=S(140)){
            auto old=SelectObject(item->hDC,uiFont);SIZE textSize{};
            GetTextExtentPoint32W(item->hDC,label.c_str(),static_cast<int>(label.size()),&textSize);SelectObject(item->hDC,old);
            const int x=(button.left+button.right-textSize.cx-S(26))/2;
            DrawCodicon(item->hDC,item->CtlID==SHARE_DISPLAY?0xea7a:item->CtlID==SHARE_WINDOW?0xeb7f:0xeaae,
                {x,button.top,x+S(18),button.bottom},activeNav?TEXT:MUTED,S(16));
            textBounds.left+=S(26);
        }
        DrawTextAt(item->hDC,label,textBounds,activeNav?TEXT:MUTED,uiFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        if(activeNav){
            const int x=(button.left+button.right)/2;
            FillRoundRect(item->hDC,{x-S(18),button.bottom-S(3),x+S(18),button.bottom},ACCENT,S(3));
        }
    }
    else if(item->CtlID==WEB_BACK||item->CtlID==WEB_FORWARD||item->CtlID==WEB_RELOAD) {
        DrawCodicon(item->hDC,item->CtlID==WEB_BACK?0xea9b:item->CtlID==WEB_FORWARD?0xea9c:0xeb37,button,disabled?DISABLED:TEXT,S(14));
    }
    else if(item->CtlID==RECENT_PREV||item->CtlID==RECENT_NEXT||item->CtlID==PDF_PREV||item->CtlID==PDF_NEXT)
        DrawCodicon(item->hDC,item->CtlID==RECENT_PREV||item->CtlID==PDF_PREV?0xea9b:0xea9c,button,disabled?DISABLED:TEXT,S(16));
    else if(stepper||item->CtlID==WEB_MENU||item->CtlID==WEB_NEW_TAB||item->CtlID==WEB_GO||item->CtlID==WEB_ZOOM_OUT||item->CtlID==WEB_ZOOM_IN||item->CtlID==WEB_AUDIO||
        (item->CtlID==BROWSER_TOGGLE&&page==Page::Browser&&browser.Enabled())||
        item->CtlID==PDF_TOOLS||item->CtlID==PDF_GOTO||item->CtlID==CUE_PREV||item->CtlID==CUE_NEXT||item->CtlID==QUICK_SWITCH||item->CtlID==THEME_TOGGLE||item->CtlID==PIN_WINDOW||item->CtlID==LAYOUT_MENU||item->CtlID==SHOW_TREE || (strip && (item->CtlID==FOCUS || item->CtlID==MASK || item->CtlID==TOPMOST || item->CtlID==SMALLER || item->CtlID==LARGER || item->CtlID==MODE || item->CtlID==PLAY || item->CtlID==OPEN_FILE || item->CtlID==OVERFLOW || item->CtlID==FIND_CLOSE || item->CtlID==FIND_PREV || item->CtlID==FIND_NEXT)))
        DrawActionIcon(item->hDC,item->CtlID,button,disabled?DISABLED:
            (item->CtlID==PIN_WINDOW||item->CtlID==TOPMOST)?(topmost?GREEN:MUTED):
            item->CtlID==WEB_AUDIO?(preferences.browserMuted?AMBER:TEXT):
            item->CtlID==MEETING_RECORD?(meetingRecorder.Running()?RGB(220,80,72):TEXT):
            primary?primaryText:TEXT);
    else
    {
        DrawTextAt(item->hDC, TextOf(item->hwndItem), button,
                   disabled  ? DISABLED
                   : primary ? primaryText
                             : TEXT,
                   uiFont, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    bool focusVisible =
        GetFocus() == item->hwndItem && !(SendMessageW(window, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
    if (focusVisible || (item->CtlID == TOPMOST && topmost))
    {
        RECT focus = button;
        InflateRect(&focus, -2, -2);
        HPEN pen = CreatePen(PS_SOLID, std::max(1, S(focusVisible ? 2 : 1)),
                             primary        ? primaryText
                             : focusVisible ? GREEN
                                            : DIVIDER);
        HGDIOBJ oldPen = SelectObject(item->hDC, pen);
        HGDIOBJ oldBrush = SelectObject(item->hDC, GetStockObject(NULL_BRUSH));
        RoundRect(item->hDC, focus.left, focus.top, focus.right, focus.bottom, S(14), S(14));
        SelectObject(item->hDC, oldBrush);
        SelectObject(item->hDC, oldPen);
        DeleteObject(pen);
    }
}
void DrawButton(DRAWITEMSTRUCT *item)
{
    const int width=item->rcItem.right-item->rcItem.left,height=item->rcItem.bottom-item->rcItem.top;
    HDC buffer=CreateCompatibleDC(item->hDC);
    HBITMAP bitmap=width>0&&height>0?CreateCompatibleBitmap(item->hDC,width,height):nullptr;
    if(!buffer||!bitmap){if(bitmap)DeleteObject(bitmap);if(buffer)DeleteDC(buffer);DrawButtonContents(item);return;}
    auto previous=SelectObject(buffer,bitmap);SetViewportOrgEx(buffer,-item->rcItem.left,-item->rcItem.top,nullptr);
    auto copy=*item;copy.hDC=buffer;DrawButtonContents(&copy);
    BitBlt(item->hDC,item->rcItem.left,item->rcItem.top,width,height,buffer,item->rcItem.left,item->rcItem.top,SRCCOPY);
    SelectObject(buffer,previous);DeleteObject(bitmap);DeleteDC(buffer);
}
LRESULT CALLBACK ButtonProc(HWND control, UINT message, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR)
{
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_SETTEXT&&lp&&TextOf(control)==reinterpret_cast<const wchar_t*>(lp))return TRUE;
    if(capturingShortcut>=0&&GetDlgCtrlID(control)==SHORTCUT_FIRST+capturingShortcut) {
        if(message==WM_GETDLGCODE)return DLGC_WANTALLKEYS;
        if(message==WM_KEYDOWN||message==WM_SYSKEYDOWN){if(!(lp&(1L<<30)))CaptureShortcut((UINT)wp,ShortcutModifiers());return 0;}
        if(message==WM_KILLFOCUS){capturingShortcut=-1;UpdateButtons();}
    }
    if(message==WM_SETFOCUS)EnsureSettingsVisible(control);
    if(message==WM_MOUSEWHEEL&&page==Page::Settings)return SendMessageW(window,message,wp,lp);
    if (message == WM_MOUSEMOVE && IsWindowEnabled(control) && hoveredButton != control)
    {
        HWND previous = hoveredButton;
        hoveredButton = control;
        if (previous)
            InvalidateRect(previous, nullptr, FALSE);
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, control, 0};
        TrackMouseEvent(&track);
        InvalidateRect(control, nullptr, FALSE);
    }
    else if (message == WM_MOUSELEAVE && hoveredButton == control)
    {
        hoveredButton = nullptr;
        InvalidateRect(control, nullptr, FALSE);
    }
    else if (message == WM_LBUTTONDOWN)
        SendMessageW(window, WM_CHANGEUISTATE, MAKEWPARAM(UIS_SET, UISF_HIDEFOCUS), 0);
    else if (message == WM_KEYDOWN)
        SendMessageW(window, WM_CHANGEUISTATE, MAKEWPARAM(UIS_CLEAR, UISF_HIDEFOCUS), 0);
    LRESULT result = DefSubclassProc(control, message, wp, lp);
    if (message == WM_SETFOCUS || message == WM_KILLFOCUS || message == WM_UPDATEUISTATE)
        InvalidateRect(control, nullptr, FALSE);
    if(message==WM_SETFOCUS||message==WM_KILLFOCUS)for(const auto& setting:numericSettings)
        if(GetDlgCtrlID(control)==setting.decrement||GetDlgCtrlID(control)==setting.increment)
            InvalidateRect(window,&setting.bounds,FALSE);
    return result;
}
LRESULT CALLBACK SettingsScrollProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
#ifdef QUIETSHARE_QA
    // Isolated message-driven fixtures must not consume cursor moves generated
    // by SetCapture at the host's unrelated physical pointer position.
    if(qaInteractive&&message==WM_MOUSEMOVE&&!(InSendMessageEx(nullptr)&ISMEX_SEND))return 0;
#endif
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_MOUSEWHEEL)return SendMessageW(window,message,wp,lp);
    auto parts=[&](){SCROLLBARINFO info{};info.cbSize=sizeof(info);GetScrollBarInfo(control,OBJID_CLIENT,&info);return info;};
    auto hit=[&](int y){
        const auto info=parts();RECT bounds{};GetClientRect(control,&bounds);
        if(y<info.dxyLineButton)return SB_LINEUP;
        if(y>=bounds.bottom-info.dxyLineButton)return SB_LINEDOWN;
        if(y<info.xyThumbTop)return SB_PAGEUP;
        if(y>=info.xyThumbBottom)return SB_PAGEDOWN;
        return SB_THUMBTRACK;
    };
    auto cancel=[&](){settingsThumbDragging=false;settingsRepeatCode=-1;KillTimer(control,1);};
    // The native mouse tracker draws its own themed thumb directly. Own pointer
    // tracking so hover/drag use the same geometry and paint as the idle state.
    if(message==WM_LBUTTONDOWN||message==WM_LBUTTONDBLCLK) {
        SetFocus(control);SetCapture(control);settingsPointerY=GET_Y_LPARAM(lp);
        const auto info=parts();const int action=hit(settingsPointerY);
        settingsThumbDragging=action==SB_THUMBTRACK;
        if(settingsThumbDragging)settingsThumbGrab=settingsPointerY-info.xyThumbTop;
        else {settingsRepeatCode=action;SendMessageW(window,WM_VSCROLL,action,(LPARAM)control);SetTimer(control,1,400,nullptr);}
        InvalidateRect(control,nullptr,FALSE);return 0;
    }
    if(message==WM_MOUSEMOVE&&GetCapture()==control) {
        settingsPointerY=GET_Y_LPARAM(lp);
        if(settingsThumbDragging) {
            const auto info=parts();RECT bounds{};GetClientRect(control,&bounds);
            const int travel=bounds.bottom-2*info.dxyLineButton-(info.xyThumbBottom-info.xyThumbTop);
            if(travel>0)ScrollSettings(MulDiv(std::clamp(settingsPointerY-settingsThumbGrab-info.dxyLineButton,0,travel),settingsMaximum,travel));
        }
        InvalidateRect(control,nullptr,FALSE);return 0;
    }
    if(message==WM_TIMER&&wp==1) {
        if(GetCapture()!=control||settingsRepeatCode<0){KillTimer(control,1);return 0;}
        if(hit(settingsPointerY)==settingsRepeatCode)
            SendMessageW(window,WM_VSCROLL,settingsRepeatCode,(LPARAM)control);
        SetTimer(control,1,60,nullptr);return 0;
    }
    if(message==WM_LBUTTONUP||message==WM_CANCELMODE||message==WM_CAPTURECHANGED||message==WM_SIZE) {
        cancel();if(message!=WM_CAPTURECHANGED&&GetCapture()==control)ReleaseCapture();
        InvalidateRect(control,nullptr,FALSE);
        if(message!=WM_SIZE)return 0;
    }
    if(message==WM_KEYDOWN&&wp==VK_ESCAPE){cancel();if(GetCapture()==control)ReleaseCapture();InvalidateRect(control,nullptr,FALSE);return 0;}
    if(message==WM_PAINT) {
        PAINTSTRUCT paint{};HDC dc=BeginPaint(control,&paint);RECT bounds{};GetClientRect(control,&bounds);FillRect(dc,&bounds,bgBrush);
        SCROLLBARINFO info{};info.cbSize=sizeof(info);
        if(GetScrollBarInfo(control,OBJID_CLIENT,&info)) {
            RECT thumb{S(4),info.xyThumbTop,bounds.right-S(4),info.xyThumbBottom};
            if(thumb.bottom>thumb.top)FillRoundRect(dc,thumb,GetCapture()==control?MUTED:HOVER,S(6));
            RECT up{0,0,bounds.right,info.dxyLineButton},down{0,bounds.bottom-info.dxyLineButton,bounds.right,bounds.bottom};
            DrawCodicon(dc,0xeab7,up,MUTED,S(10));DrawCodicon(dc,0xeab4,down,MUTED,S(10));
        }
        EndPaint(control,&paint);return 0;
    }
    LRESULT result=DefSubclassProc(control,message,wp,lp);
    if(message==WM_SETFOCUS||message==WM_KILLFOCUS||message==WM_KEYDOWN)
        RedrawWindow(control,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW);
    return result;
}
LRESULT CALLBACK MonitorComboProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    if(message==WM_SETFOCUS)EnsureSettingsVisible(control);
    if(message==WM_MOUSEWHEEL&&page==Page::Settings&&!SendMessageW(control,CB_GETDROPPEDSTATE,0,0))return SendMessageW(window,message,wp,lp);
    if(message==WM_PAINT) {
        PAINTSTRUCT paint{};HDC dc=BeginPaint(control,&paint);RECT bounds{};GetClientRect(control,&bounds);
        FillRect(dc,&bounds,bgBrush);FillRoundRect(dc,bounds,ELEVATED,S(8));
        int index=(int)SendMessageW(control,CB_GETCURSEL,0,0);std::wstring text;
        if(index>=0) {
            int length=(int)SendMessageW(control,CB_GETLBTEXTLEN,index,0);
            if(length>=0 && length<512){text.resize(length+1);SendMessageW(control,CB_GETLBTEXT,index,(LPARAM)text.data());text.resize(length);}
        }
        RECT label=bounds;label.left+=S(10);label.right-=S(28);
        if(page==Page::Presentation||page==Page::ShareSources){
            // Keep the native full description in the drop-down and for assistive technology.
            const auto first=text.find(L" · "),last=text.rfind(L" · ");
            if(first!=std::wstring::npos){
                auto old=SelectObject(dc,uiFont);
                auto fits=[&]{SIZE size{};GetTextExtentPoint32W(dc,text.c_str(),static_cast<int>(text.size()),&size);return size.cx<=label.right-label.left;};
                if(!fits()&&last>first)text.erase(first,last-first);
                if(!fits())text.resize(first);
                SelectObject(dc,old);
            }
        }
        DrawTextAt(dc,text,label,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        int x=bounds.right-S(14),y=(bounds.top+bounds.bottom)/2;
        HPEN pen=CreatePen(PS_SOLID,std::max(1,S(1)),GetFocus()==control?ACCENT:DIVIDER);
        auto old=SelectObject(dc,pen),brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
        RoundRect(dc,bounds.left,bounds.top,bounds.right,bounds.bottom,S(8),S(8));
        SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(pen);
        pen=CreatePen(PS_SOLID,std::max(1,S(2)),MUTED);old=SelectObject(dc,pen);
        MoveToEx(dc,x-S(3),y-S(2),nullptr);LineTo(dc,x,y+S(2));LineTo(dc,x+S(3),y-S(2));
        SelectObject(dc,old);DeleteObject(pen);EndPaint(control,&paint);return 0;
    }
    if(message==WM_ERASEBKGND)return 1;
    LRESULT result=DefSubclassProc(control,message,wp,lp);
    if(message==WM_SETFOCUS || message==WM_KILLFOCUS || message==CB_SETCURSEL)InvalidateRect(control,nullptr,FALSE);
    return result;
}
LRESULT CALLBACK EditorProc(HWND control, UINT message, WPARAM wp, LPARAM lp)
{
    if((message==WM_KEYDOWN||message==WM_SYSKEYDOWN)&&!(lp&(1L<<30))&&DispatchPreferenceShortcut((UINT)wp,ShortcutModifiers()))return 0;
        if(message==WM_KEYDOWN&&wp==L'S'&&(GetKeyState(VK_CONTROL)&0x8000)){if(page==Page::Meeting)SaveMeeting();else SaveFile();return 0;}
    if(Blocked() && (message==WM_COPY || message==WM_CUT || message==WM_PASTE))return 0;
    if (message == WM_PASTE && (Blocked() || reading || (viewingFile&&!preferences.allowFileEditing))) return 0;
    if (message == WM_PASTE && !reading && (!viewingFile||preferences.allowFileEditing) && !Blocked())
    {
        if (OpenClipboard(window))
        {
            HANDLE clip = GetClipboardData(CF_UNICODETEXT);
            const wchar_t *plain = clip ? (const wchar_t *)GlobalLock(clip) : nullptr;
            if (plain)
            {
                SendMessageW(control, EM_REPLACESEL, TRUE, (LPARAM)plain);
                GlobalUnlock(clip);
                ApplyTextFormat();
            }
            CloseClipboard();
        }
        return 0;
    }
    if (message == WM_KEYDOWN && (GetKeyState(VK_CONTROL) & 0x8000) && (wp == VK_ADD || wp == VK_OEM_PLUS))
    {
        AdjustFont(2);
        return 0;
    }
    if (message == WM_KEYDOWN && (GetKeyState(VK_CONTROL) & 0x8000) &&
        (wp == VK_SUBTRACT || wp == VK_OEM_MINUS))
    {
        AdjustFont(-2);
        return 0;
    }
    if (message == WM_KEYDOWN && (GetKeyState(VK_CONTROL) & 0x8000) && wp == L'0')
    {
        ResetFont();
        return 0;
    }
    if (message == WM_MOUSEWHEEL && (GetKeyState(VK_CONTROL) & 0x8000))
    {
        AdjustFont(GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 2 : -2);
        return 0;
    }
    if (message == WM_KEYDOWN && wp == VK_ESCAPE && focusMode) { ToggleFocus(); return 0; }
    if ((message == WM_MOUSEWHEEL ||
         (message == WM_KEYDOWN && (wp == VK_UP || wp == VK_DOWN || wp == VK_PRIOR || wp == VK_NEXT ||
                                    wp == VK_HOME || wp == VK_END))) &&
        running)
        Pause();
    LRESULT result = CallWindowProcW(editorProc, control, message, wp, lp);
    if (message == WM_PAINT && GetWindowTextLengthW(control) == 0)
    {
        HDC dc = GetDC(control);
        RECT bounds{};
        GetClientRect(control, &bounds);
        const auto emptyReadingHint=std::wstring(T(L"Về Lời nhắc để nhập nội dung",L"Return to Script to add content"))+L" · "+ShortcutLabel(preferences.Key(PreferenceCommand::Reading));
        DrawCenteredMessage(dc, bounds,
                            reading ? T(L"Chưa có lời nhắc", L"No script yet")
                                    : T(L"Dán hoặc nhập lời nhắc", L"Paste or type your script"),
                            reading ? emptyReadingHint.c_str()
                                    : T(L"Ctrl+V để bắt đầu", L"Ctrl+V to begin"));
        ReleaseDC(control, dc);
    }
    if (message == WM_THEMECHANGED)
        RedrawWindow(control, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW);
    return result;
}
LRESULT CALLBACK UnderlayProc(HWND h, UINT message, WPARAM wp, LPARAM lp)
{
    if (message == WM_PAINT)
    {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(h, &paint);
        RECT rect{};
        GetClientRect(h, &rect);
        HBRUSH purple = CreateSolidBrush(RGB(124, 58, 237));
        FillRect(dc, &rect, purple);
        DeleteObject(purple);
        EndPaint(h, &paint);
        return 0;
    }
    return DefWindowProcW(h, message, wp, lp);
}
POINT ScrollPosition()
{
    POINT value{};
    SendMessageW(editor, EM_GETSCROLLPOS, 0, (LPARAM)&value);
    return value;
}
void Capture(const wchar_t *name)
{
#ifdef QUIETSHARE_QA
    // Documentation uses synthetic fixtures. Raise only this QA window so
    // unrelated desktop windows cannot obscure the captured illustration.
    if(qaVisual)SetWindowPos(window,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
    RECT rect{};
    RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    GetWindowRect(window, &rect);
    if (qaVisual)
    {
        RECT visibleFrame{};
        if (SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_EXTENDED_FRAME_BOUNDS, &visibleFrame,
                                            sizeof(visibleFrame))))
            rect = visibleFrame;
    }
    DwmFlush();
    // Documentation omits layered overlays; exclusion checks retain CAPTUREBLT.
    qaCaptureOk = CaptureRegionBmp(qaDir + L"\\" + name, rect, !qaVisual) && qaCaptureOk;
}
bool CompactFits()
{
    RECT client{};
    GetClientRect(window, &client);
    if(page==Page::Home) {
        HDC dc=GetDC(window);auto old=SelectObject(dc,homeCompact?brandFont:titleFont);
        SIZE label{};const auto text=T(L"Trang chủ",L"Home");
        GetTextExtentPoint32W(dc,text,lstrlenW(text),&label);SelectObject(dc,old);ReleaseDC(window,dc);
        if(label.cx>S(contentRight-contentLeft-132))return false;
    }
    std::vector<RECT> controls;
    std::vector<HWND> children=buttons;
    if(page==Page::Home)children.push_back(homeVersion);
    if(page==Page::Presentation)for(HWND child:{sourceMonitor,destinationMonitor,projectionPreview})children.push_back(child);
    // SHARE_HINT and the cursor toggle are already in the buttons collection.
    if(page==Page::ShareSources)for(HWND child:{destinationMonitor,shareList})children.push_back(child);
    if(page==Page::Browser){children.push_back(webAddress);if(browser.Enabled()&&tabsVisible)children.push_back(browserTabBar.Window());}
    if(page==Page::Settings)for(HWND control:{sizeInput,opacityInput,iconSizeInput,sourceMonitor,destinationMonitor,settingsScroll})children.push_back(control);
    for (HWND child : children)
    {
        if (!IsWindowVisible(child))
            continue;
        RECT rect{};
        GetWindowRect(child, &rect);
        MapWindowPoints(nullptr, window, (POINT *)&rect, 2);
        if(page==Page::Settings&&std::find(clippedSettingsControls.begin(),clippedSettingsControls.end(),child)!=clippedSettingsControls.end()) {
            RECT clipped{};if(!IntersectRect(&clipped,&rect,&settingsViewport))continue;rect=clipped;
        }
        if (rect.left < 0 || rect.top < 0 || rect.right > client.right || rect.bottom > client.bottom)
            return false;
        for (const RECT &previous : controls)
        {
            RECT overlap{};
            if (IntersectRect(&overlap, &rect, &previous))
                return false;
        }
        controls.push_back(rect);
    }
    if (page != Page::Content && page!=Page::Browser) return true;
    RECT rect{};
    if(page==Page::Browser){rect=contentCardRect;InflateRect(&rect,-S(2),-S(2));}
    else {GetWindowRect(IsImage() ? imageViewer : editor, &rect);MapWindowPoints(nullptr, window, (POINT *)&rect, 2);}
    for (const RECT &control : controls)
    {
        RECT overlap{};
        if (IntersectRect(&overlap, &rect, &control) && !focusMode)
            return false;
    }
    return rect.left >= 0 && rect.right <= client.right && rect.top >= 0 &&
           rect.bottom <= client.bottom - S(focusMode||!statusVisible ? 4 : 20) && rect.bottom - rect.top >= S(80);
}
void WriteQa()
{
    DWORD actual = 0;
    GetWindowDisplayAffinity(window, &actual);
    auto boolean = [](bool value) -> std::wstring { return value ? L"true" : L"false"; };
    std::wstring report =
        L"{\n  \"applicationVersion\": \"" QUIETSHARE_VERSION_WIDE L"\",\n  \"windowsBuild\": " + std::to_wstring(WindowsBuild()) +
        L",\n  \"displayCloned\": " + boolean(cloned) + L",\n  \"topologyKnown\": " + boolean(topologyKnown) +
        L",\n  \"privacyApplied\": " + boolean(privacy.applied) +
        L",\n  \"requestedAffinity\": 17,\n  \"actualAffinity\": " + std::to_wstring(actual) +
        L",\n  \"privacyError\": " + std::to_wstring(privacy.error) +
        L",\n  \"remoteReceiverVerified\": null,\n  \"visualMode\": " + boolean(qaVisual) +
        L",\n  \"captureFilesWritten\": " + boolean(qaCaptureOk) +
        L",\n  \"notesPersistenceTouched\": false,\n  \"readingModeEntered\": " + boolean(qaReading) +
        L",\n  \"editorReadOnly\": " + boolean(qaReadOnly) + L",\n  \"fontControlsApplied\": " +
        boolean(qaFont) + L",\n  \"scrollAdvanced\": " + boolean(qaScrolled) + L",\n  \"pauseStable\": " +
        boolean(qaPaused) + L",\n  \"maskApplied\": " + boolean(qaMasked) + L",\n  \"compactLayoutFits\": " +
        boolean(qaCompact) + L",\n  \"contentUnchanged\": " + boolean(qaUnchanged) +
        L",\n  \"editModeReturned\": " + boolean(qaEditReturned) + L",\n  \"languageToggleApplied\": " +
        boolean(qaLanguage) + L",\n  \"scrollStartY\": " + std::to_wstring(qaStartY) +
        L",\n  \"scrollEndY\": " + std::to_wstring(qaEndY) + L",\n  \"polishLayoutMatrixFits\": " +
        boolean(qaLayoutMatrix) + L",\n  \"hoverTrackingApplied\": " + boolean(qaHover) +
        L",\n  \"emptyScriptStayedEmpty\": " + boolean(qaEmpty) + L",\n  \"nativeScrollbarStillScrolls\": " +
        boolean(qaNativeScrollbar) +
        L",\n  \"focusHidesChrome\": " + boolean(qaFocus) +
        L",\n  \"homeControlsWork\": " + boolean(qaHome) +
        L",\n  \"settingsControlsWork\": " + boolean(qaSettings) +
        L",\n  \"codeFilePreview\": " + boolean(qaCodeFile) +
        L",\n  \"imageFilePreview\": " + boolean(qaImageFile) +
        L",\n  \"filePreviewPreservesScript\": " + boolean(qaPreviewKeepsScript) +
        L",\n  \"dropFileHandlerWorks\": " + boolean(qaDropped) +
        L",\n  \"imageMaskHidesCanvas\": " + boolean(qaImageMask) +
        L",\n  \"imageZoomAndPanWork\": " + boolean(qaImagePan) +
        L",\n  \"focusRestoreButtonWorks\": " + boolean(qaFocusRestored) +
        L",\n  \"v04TabsProjectPdfFocusFit\": " + boolean(qaV04) +
        L",\n  \"dpiMatrixMethod\": \"Simulated logical scaling at 96, 120, 144 and 192 DPI; not a physical "
        L"monitor test\"\n}\n";
    std::string bytes = Utf8(report);
    qaPass = WriteBytes(qaDir + L"\\diagnostics.json", bytes.data(), (DWORD)bytes.size()) && qaPass;
    if (qaStorage)
    {
        report = L"{\n  \"dpapiRoundTripPassed\": " + boolean(qaRoundtrip) +
                 L",\n  \"plaintextMarkerAbsent\": " + boolean(qaPlaintextAbsent) +
                 L",\n  \"autosavePassed\": " + boolean(qaAutosave) +
                 L",\n  \"notesExistingUntouched\": true\n}\n";
        bytes = Utf8(report);
        qaPass = WriteBytes(qaDir + L"\\storage-check.json", bytes.data(), (DWORD)bytes.size()) && qaPass;
    }
}
void FinishQa()
{
    Pause();
    SetWindowDisplayAffinity(window, 0x11);
    qaPass = qaPass && qaCaptureOk && privacy.applied && topologyKnown && !cloned;
    if (qaVisual)
        qaPass = qaPass && qaReading && qaReadOnly && qaFont && qaScrolled && qaPaused && qaMasked &&
                 qaCompact && qaUnchanged && qaEditReturned && qaLanguage && qaLayoutMatrix && qaHover &&
                 qaEmpty && qaNativeScrollbar && qaFocus && qaHome && qaSettings && qaCodeFile &&
                 qaImageFile && qaPreviewKeepsScript && qaDropped && qaImageMask && qaImagePan &&
                 qaFocusRestored && qaV04;
    if (qaStorage)
        qaPass = qaPass && qaRoundtrip && qaPlaintextAbsent && qaAutosave;
    WriteQa();
    DestroyWindow(window);
}
bool StorePreferences(const Preferences& candidate);
void QaTick()
{
    if (qaStorage)
    {
        if (qaStage++ == 0)
            return;
        std::wstring restored;
        qaRoundtrip = ReadNotes(restored) && restored == qaContent;
        auto encrypted = ReadBytes(dataDir + L"\\notes.dpapi");
        auto marker = Utf8(qaContent);
        qaPlaintextAbsent =
            !encrypted.empty() &&
            std::search(encrypted.begin(), encrypted.end(), marker.begin(), marker.end()) == encrypted.end();
        FinishQa();
        return;
    }
    if (!qaVisual)
    {
        Capture(L"excluded.bmp");
        FinishQa();
        return;
    }
    switch (qaStage++)
    {
    case 0:
        Capture(L"editing.bmp");
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(NAV_READ, BN_CLICKED), 0);
        qaReading = reading;
        qaReadOnly = (GetWindowLongPtrW(editor, GWL_STYLE) & ES_READONLY) != 0;
        break;
    case 1:
        Capture(L"visible.bmp");
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(LARGER, BN_CLICKED), 0);
        break;
    case 2: {
        CHARFORMAT2W format{};
        format.cbSize = sizeof(format);
        SendMessageW(editor, EM_GETCHARFORMAT, SCF_DEFAULT, (LPARAM)&format);
        LOGFONTW nativeFont{};GetObjectW(uiFont,sizeof(nativeFont),&nativeFont);
        qaFont = fontPoints == DefaultTextPoints+4 && format.yHeight == (DefaultTextPoints+4)*20 &&
                 nativeFont.lfQuality==CLEARTYPE_QUALITY && wcscmp(format.szFaceName,L"Segoe UI")==0;
        Capture(L"large-text.bmp");
        qaStartY = ScrollPosition().y;
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(PLAY, BN_CLICKED), 0);
        break;
    }
    case 3:
        qaEndY = ScrollPosition().y;
        qaScrolled = running && qaEndY > qaStartY;
        Capture(L"scrolling.bmp");
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(PLAY, BN_CLICKED), 0);
        qaPausedY = ScrollPosition().y;
        break;
    case 4:
        qaPaused = !running && ScrollPosition().y == qaPausedY;
        SendMessageW(window, WM_HOTKEY, 2, 0);
        qaMasked = masked && !IsWindowVisible(editor) && !running;
        break;
    case 5:
        Capture(L"masked.bmp");
        SendMessageW(window, WM_HOTKEY, 2, 0);
        SetWindowPos(window, HWND_TOPMOST, 0, 0, S(460), S(360), SWP_NOMOVE | SWP_NOACTIVATE);
        {
            POINT origin{};
            SendMessageW(editor, EM_SETSCROLLPOS, 0, (LPARAM)&origin);
        }
        qaCompact = CompactFits();
        break;
    case 6:
        Capture(L"compact.bmp");
        qaUnchanged = TextOf(editor) == qaContent;
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(LANGUAGE, BN_CLICKED), 0);
        qaLanguage = english && GetWindowTextLengthW(GetDlgItem(window, MODE)) > 0;
        Capture(L"english.bmp");
        break;
    case 7:
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(LANGUAGE, BN_CLICKED), 0);
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(HOME_SCRIPT, BN_CLICKED), 0);
        qaEditReturned = !reading && !(GetWindowLongPtrW(editor, GWL_STYLE) & ES_READONLY);
        {
            const UINT actualDpi = dpi;
            // Check real HWND geometry across both languages, every presentation
            // state, and three logical scales. This never changes user notes.
            for (UINT scale : {96U, 120U, 144U, 192U})
            {
                dpi = scale;
                RefreshFonts();
                for (bool language : {false, true})
                {
                    english = language;
                    for (int width : {430, 460, 640, 840, 1080})
                    {
                        // This synthetic matrix runs inside one QA timer tick.
                        // Drain paint/sent health checks between sizes so DWM
                        // never substitutes a stale ghost-window screenshot.
                        MSG paintMessage{};
                        while(PeekMessageW(&paintMessage,nullptr,WM_PAINT,WM_PAINT,PM_REMOVE))DispatchMessageW(&paintMessage);
                        SetWindowPos(window, nullptr, 0, 0, S(width), S(width < 500 ? 320 : 560),
                                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                        for (int state = 0; state < 3; ++state)
                        {
                            reading = state != 0;
                            masked = state == 2;
                            SendMessageW(editor, EM_SETREADONLY, reading, 0);
                            Layout();
                            qaLayoutMatrix = CompactFits() && qaLayoutMatrix;
                        }
                        masked = false;
                        for (Page surface : {Page::Home, Page::Settings, Page::Presentation,Page::Browser})
                        {
                            page = surface; Layout(); qaLayoutMatrix = CompactFits() && qaLayoutMatrix;
                            if(surface==Page::Settings) {
                                for(int category=0;category<8;++category){settingsCategory=category;settingsOffset=0;Layout();
                                    qaLayoutMatrix=CompactFits()&&qaLayoutMatrix;ScrollSettings(settingsMaximum);qaLayoutMatrix=CompactFits()&&qaLayoutMatrix;ScrollSettings(0);}
                                settingsCategory=0;
                            }
                        }
                        page = Page::Content;
                    }
                }
            }
            dpi = actualDpi;
            RefreshFonts();
            masked = false;
            english = false;
            reading = false;
            SendMessageW(editor, EM_SETREADONLY, FALSE, 0);
            SetWindowPos(window, nullptr, 0, 0, S(430), S(320), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            Layout();
            Capture(L"minimum-editing.bmp");
            reading = true;
            masked = true;
            Layout();
            Capture(L"minimum-masked.bmp");
            masked = false;
            SetWindowPos(window, nullptr, 0, 0, S(1080), S(560), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            Layout();
            POINT origin{};
            SendMessageW(editor, EM_SETSCROLLPOS, 0, (LPARAM)&origin);
            SendMessageW(editor, WM_VSCROLL, SB_LINEDOWN, 0);
            qaNativeScrollbar = ScrollPosition().y > 0;
            SendMessageW(editor, EM_SETSCROLLPOS, 0, (LPARAM)&origin);
            Capture(L"wide.bmp");
            SendMessageW(GetDlgItem(window, PLAY), WM_MOUSEMOVE, 0, MAKELPARAM(S(12), S(12)));
            qaHover = hoveredButton == GetDlgItem(window, PLAY);
            Capture(L"hover.bmp");
            SendMessageW(GetDlgItem(window, PLAY), BM_SETSTATE, TRUE, 0);
            Capture(L"pressed.bmp");
            SendMessageW(GetDlgItem(window, PLAY), BM_SETSTATE, FALSE, 0);
            SendMessageW(GetDlgItem(window, PLAY), WM_MOUSELEAVE, 0, 0);
            reading = false;
            english = true;
            SendMessageW(editor, EM_SETREADONLY, FALSE, 0);
            SetWindowPos(window, nullptr, 0, 0, S(720), S(560), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            Layout();
            Capture(L"english-editing.bmp");
            loading = true;
            SetWindowTextW(editor, L"");
            qaEmpty = GetWindowTextLengthW(editor) == 0;
            Capture(L"empty.bmp");
            SetReading(true);
            Capture(L"empty-reading.bmp");
            qaEmpty = qaEmpty && GetWindowTextLengthW(editor) == 0;
            SetReading(false);
            SetWindowTextW(editor, qaContent.c_str());
            loading = false;
            english = false;
            for (UINT scale : {120U, 144U})
            {
                dpi = scale;
                RefreshFonts();
                SetWindowPos(window, nullptr, 0, 0, S(720), S(560),
                             SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                Layout();
                Capture(scale == 120 ? L"dpi-125.bmp" : L"dpi-150.bmp");
            }
            dpi = actualDpi;
            RefreshFonts();
            Layout();
        }
        SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(NAV_HOME,BN_CLICKED),0);
        qaHome = page == Page::Home && IsWindowVisible(GetDlgItem(window,OPEN_DROP)) && !IsWindowVisible(editor);
        Capture(L"home.bmp");
        SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"home-minimum.bmp");
        const int savedIcon=preferences.iconSize;preferences.iconSize=24;SetInterfaceIconSize(24);Layout();Capture(L"home-minimum-icons.bmp");
        preferences.iconSize=savedIcon;SetInterfaceIconSize(savedIcon);
        SetWindowPos(window,nullptr,0,0,S(800),S(680),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"home-reference.bmp");
        english=true;Layout();Capture(L"home-reference-en.bmp");english=false;Layout();
        SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);Capture(L"home-light.bmp");
        SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"home-light-minimum.bmp");
        SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);
        SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();
        SendMessageW(window, WM_COMMAND, MAKEWPARAM(HOME_SETTINGS,BN_CLICKED),0);
        settingsCategory=0;settingsOffset=0;Layout();Capture(L"settings-appearance.bmp");
        SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);Capture(L"settings-appearance-light.bmp");
        SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);
        SendMessageW(window,WM_COMMAND,SETTINGS_BROWSER,0);Capture(L"settings-browser.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_READING,0);
        qaSettings = page == Page::Settings && IsWindowVisible(sizeInput) && !GetDlgItem(window,130);
        int beforeSize = ActiveTextSize();
        SetFocus(sizeInput);SetWindowTextW(sizeInput,L"32");CommitSizeInput();
        qaSettings = qaSettings && ActiveTextSize()==32;
        ActiveTextSize() = beforeSize; ApplyTextFormat();SyncSizeInput(true);
        Capture(L"settings.bmp");
        english=true;Layout();Capture(L"settings-en.bmp");english=false;Layout();
        SendMessageW(window,WM_COMMAND,SETTINGS_WORKSPACE,0);Capture(L"settings-workspace.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_PROJECTION,0);Capture(L"settings-display.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_KEYS,0);Capture(L"settings-shortcuts.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_MEETING,0);Capture(L"settings-meetings.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_DATA,0);Capture(L"settings-data.bmp");
        SendMessageW(window,WM_COMMAND,DIAGNOSTICS_OPEN,0);Capture(L"diagnostics.bmp");
        SendMessageW(window,WM_COMMAND,DIAGNOSTICS_BACK,0);
        SendMessageW(window,WM_COMMAND,SETTINGS_APPEARANCE,0);
        SendMessageW(window,WM_COMMAND,SETTINGS_ADVANCED,0);Capture(L"settings-advanced.bmp");
        SendMessageW(window,WM_COMMAND,SETTINGS_ADVANCED,0);
        RECT settingsSize{};GetWindowRect(window,&settingsSize);
        SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"settings-minimum.bmp");
        SetWindowPos(window,nullptr,0,0,settingsSize.right-settingsSize.left,settingsSize.bottom-settingsSize.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
        page=Page::Browser;Layout();Capture(L"browser-off.bmp");
        english=true;Layout();Capture(L"browser-off-en.bmp");english=false;
        RECT browserSize{};GetWindowRect(window,&browserSize);
        SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"browser-minimum.bmp");
        qaV04=CompactFits()&&!browser.Enabled()&&qaV04;
        SetWindowPos(window,nullptr,0,0,browserSize.right-browserSize.left,browserSize.bottom-browserSize.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
        ShowScript(); SetReading(true); ToggleFocus();
        RECT focusButton{};GetWindowRect(GetDlgItem(window,FOCUS),&focusButton);
        qaFocus = focusMode && !(GetWindowLongPtrW(window,GWL_STYLE)&WS_CAPTION) && !IsWindowVisible(GetDlgItem(window,NAV_SCRIPT)) &&
                  !IsWindowVisible(documentBar.Window()) && !IsWindowVisible(GetDlgItem(window,SMALLER)) &&
                  focusButton.right-focusButton.left==S(24) && CompactFits();
        Capture(L"focus.bmp");
        SendMessageW(window,WM_COMMAND,MAKEWPARAM(FOCUS,BN_CLICKED),0);
        qaFocusRestored = !focusMode && (GetWindowLongPtrW(window,GWL_STYLE)&WS_CAPTION)==WS_CAPTION && IsWindowVisible(GetDlgItem(window,NAV_SCRIPT)) &&
                          IsWindowVisible(GetDlgItem(window,PLAY));
        {
            const std::wstring codePath = qaDir + L"\\example.cpp";
            const std::string code = "#include <iostream>\n\n// Preview only - this file is never executed.\nint main() {\n    int total = 0;\n    for (int i = 1; i <= 5; ++i) {\n        total += i;\n        std::cout << total << '\\n';\n    }\n    return 0;\n}\n";
            WriteBytes(codePath,code.data(),(DWORD)code.size());
            HGLOBAL dropped = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,
                                          sizeof(DROPFILES)+(codePath.size()+2)*sizeof(wchar_t));
            if (dropped)
            {
                auto data = (DROPFILES *)GlobalLock(dropped);
                if (data)
                {
                    data->pFiles = sizeof(DROPFILES); data->fWide = TRUE;
                    CopyMemory((BYTE *)data+sizeof(DROPFILES),codePath.c_str(),
                               (codePath.size()+1)*sizeof(wchar_t));
                    GlobalUnlock(dropped);
                    SendMessageW(window,WM_DROPFILES,(WPARAM)dropped,0);
                    qaDropped = viewingFile && ActiveContent().displayName == L"example.cpp";
                }
                else GlobalFree(dropped);
            }
            qaCodeFile = qaDropped && IsCode() &&
                         !(GetWindowLongPtrW(editor,GWL_STYLE)&ES_READONLY);
            CHARFORMAT2W format{}; format.cbSize=sizeof(format);
            SendMessageW(editor,EM_GETCHARFORMAT,SCF_DEFAULT,(LPARAM)&format);
            qaCodeFile = qaCodeFile && std::wstring(format.szFaceName)==L"Consolas";
            Capture(L"code-file.bmp");
            qaImageFile = OpenContentPath(qaDir + L"\\..\\qa-content\\orientation.bmp") && IsImage() &&
                          IsWindowVisible(imageViewer) && !IsWindowVisible(editor);
            AdjustFont(2);
            SendMessageW(imageViewer,WM_KEYDOWN,VK_LEFT,0);
            qaImagePan = imageZoom == DefaultZoomPercent+10 && panX == S(24);
            ResetFont();
            qaImagePan = qaImagePan && imageZoom == DefaultZoomPercent && panX == 0 && panY == 0;
            ToggleMask();
            qaImageMask = Blocked() && !IsWindowVisible(imageViewer) && !IsWindowVisible(editor) &&
                          !OpenContentPath(codePath) && IsImage();
            ToggleMask();
            qaImageMask = qaImageMask && IsWindowVisible(imageViewer);
            Capture(L"image-file.bmp");
            SaveActiveState();page=Page::Home;Layout();Capture(L"home-recent.bmp");
            page=Page::Content;Layout();
            ToggleFocus(); Capture(L"image-focus.bmp"); ToggleFocus();
            ShowScript();
            qaPreviewKeepsScript = !viewingFile && TextOf(editor)==qaContent;
            bool fileFailure = !OpenContentPath(qaDir + L"\\missing.exe");
            qaPreviewKeepsScript = qaPreviewKeepsScript && fileFailure && TextOf(editor)==qaContent;
            Capture(L"file-error.bmp");
            importError.clear(); ShowScript();
        }
        {
            // Synthetic native renderer fixtures; the shipping EXE rejects QA switches.
            for(int n=0;n<8;n++) {
                const auto file=qaDir+L"\\sample-"+std::to_wstring(n)+L".py";
                const std::string text="# QuietShare sample\ndef explain(value):\n    return value + 1\n";
                WriteBytes(file,text.data(),(DWORD)text.size());
                qaV04=OpenContentPath(file)&&qaV04;
            }
            qaV04=documents.Count()>=9&&documentBar.Overflowing()&&qaV04;
            Capture(L"tabs-overflow.bmp");ToggleFocus();Capture(L"code-focus.bmp");
            const UINT actualDpi=dpi;
            for(UINT scale:{96U,120U,144U,192U})for(bool language:{false,true}) {
                dpi=scale;english=language;RefreshFonts();
                for(int width:{430,460,640,840,1080}) {
                    SetWindowPos(window,nullptr,0,0,S(width),S(width<500?320:560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
                    Layout();RECT exit{};GetClientRect(GetDlgItem(window,FOCUS),&exit);
                    qaV04=!IsWindowVisible(documentBar.Window())&&exit.bottom==S(24)&&CompactFits()&&qaV04;
                }
            }
            dpi=actualDpi;english=false;RefreshFonts();ToggleFocus();
            SetWindowPos(window,nullptr,0,0,S(1080),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
            const auto project=qaDir+L"\\demo-project";
            CreateDirectoryW(project.c_str(),nullptr);CreateDirectoryW((project+L"\\src").c_str(),nullptr);
            CreateDirectoryW((project+L"\\src\\utils").c_str(),nullptr);
            const std::string source="# QuietShare sample\ndef explain(value):\n    return value + 1\n";
            WriteBytes(project+L"\\src\\main.py",source.data(),(DWORD)source.size());
            WriteBytes(project+L"\\src\\utils\\helpers.py",source.data(),(DWORD)source.size());
            const std::string readme="# Demo project\nLocal read-only preview.\n";
            WriteBytes(project+L"\\README.md",readme.data(),(DWORD)readme.size());
            qaV04=projectTree.OpenFolder(project,importError)&&qaV04;
            treeVisible=true;TreeView_Expand(projectTree.Handle(),TreeView_GetRoot(projectTree.Handle()),TVE_EXPAND);Layout();
            auto sourceItem=TreeView_GetChild(projectTree.Handle(),TreeView_GetRoot(projectTree.Handle()));
            TreeView_Expand(projectTree.Handle(),sourceItem,TVE_EXPAND);
            TreeView_Expand(projectTree.Handle(),TreeView_GetChild(projectTree.Handle(),sourceItem),TVE_EXPAND);
            qaV04=OpenContentPath(project+L"\\src\\main.py")&&qaV04;
            Capture(L"project-wide.bmp");
            SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();
            qaV04=OpenContentPath(project+L"\\src\\main.py")&&treeVisible&&IsWindowVisible(projectTree.Handle())&&IsWindowVisible(codeViewer.Window())&&qaV04;
            Capture(L"project-medium.bmp");
            activityVisible=tabsVisible=toolbarVisible=statusVisible=false;Layout();
            qaV04=IsWindowVisible(codeViewer.Window())&&IsWindowVisible(projectTree.Handle())&&CompactFits()&&qaV04;
            Capture(L"layout-minimal.bmp");
            activityVisible=tabsVisible=toolbarVisible=statusVisible=true;Layout();
            SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();
            qaV04=treeVisible&&IsWindowVisible(projectTree.Handle())&&IsWindowVisible(codeViewer.Window())&&qaV04;Capture(L"project-minimum.bmp");
            for(UINT scale:{96U,120U,144U,192U})for(bool language:{false,true}) {
                dpi=scale;english=language;RefreshFonts();
                for(int width:{430,640,1080}) {
                    SetWindowPos(window,nullptr,0,0,S(width),S(width<500?320:560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();
                    qaV04=IsWindowVisible(projectTree.Handle())&&IsWindowVisible(codeViewer.Window())&&CompactFits()&&qaV04;
                }
            }
            dpi=actualDpi;english=false;RefreshFonts();
            treeVisible=false;SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
            qaV04=OpenContentPath(qaDir+L"\\..\\qa-viewers\\unicode.pdf")&&IsPdf()&&qaV04;
            Capture(L"pdf-file.bmp");ToggleFocus();Capture(L"pdf-focus.bmp");ToggleFocus();
            if(qaVisual){
                const auto savedScript=scriptDraft;const auto savedReading=readingTools;
                scriptDraft=L"# Mở đầu\r\nChào mừng mọi người. Hôm nay chúng ta xem kế hoạch quý tới.\r\n# Kết luận\r\nTổng hợp quyết định và các việc cần làm.";cuesDirty=true;
                readingTools.pagesVisible=readingTools.cuesVisible=true;Layout();Capture(L"pdf-tools.bmp");
                SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"pdf-tools-minimum.bmp");
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);Capture(L"pdf-tools-minimum-light.bmp");
                SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"pdf-tools-light.bmp");
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);readingTools=savedReading;scriptDraft=savedScript;cuesDirty=true;
                meetingNotebook.segments={{1000,4200,L"Minh",L"Chúng ta sẽ hoàn thành bản dùng thử vào thứ Sáu.",true,false},{5000,8200,L"An",L"Tôi sẽ gửi tài liệu hướng dẫn cho nhóm.",false,true}};
                notebookSelection=-1;SelectMeeting(0);page=Page::Meeting;Layout();Capture(L"meeting.bmp");
                SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
                for(int view=0;view<3;++view){meetingView=view;Layout();Capture((L"meeting-minimum-"+std::to_wstring(view)+L".bmp").c_str());}
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);Capture(L"meeting-minimum-light.bmp");
                SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"meeting-light.bmp");
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);meetingNotebook.segments.clear();notebookSelection=-1;SelectMeeting(-1);notebookDirty=false;
            }
            page=Page::Presentation;Layout();Capture(L"presentation.bmp");
            SendMessageW(window,WM_COMMAND,LANGUAGE,0);Capture(L"presentation-en.bmp");
            SendMessageW(window,WM_COMMAND,LANGUAGE,0);
            if(qaVisual){
                OpenSharePicker(0);Capture(L"share-sources.bmp");
                qaV04=CompactFits()&&qaV04;
                SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();
                Capture(L"share-sources-minimum.bmp");qaV04=CompactFits()&&qaV04;
                SendMessageW(window,WM_COMMAND,LANGUAGE,0);Capture(L"share-sources-minimum-en.bmp");
                qaV04=CompactFits()&&qaV04;
                SendMessageW(window,WM_COMMAND,LANGUAGE,0);
                SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
                CloseSharePicker(false);
                OpenQuick();Capture(L"quick-switch.bmp");OpenQuick(true);Capture(L"presentation-sets.bmp");
                page=Page::Presentation;Layout();
                SetWindowPos(window,nullptr,0,0,S(430),S(320),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"presentation-minimum.bmp");
                SendMessageW(window,WM_COMMAND,LANGUAGE,0);Capture(L"presentation-minimum-en.bmp");
                SendMessageW(window,WM_COMMAND,LANGUAGE,0);
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);Capture(L"presentation-minimum-light.bmp");
                SetWindowPos(window,nullptr,0,0,S(840),S(560),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);Layout();Capture(L"presentation-light.bmp");
                OpenQuick();Capture(L"quick-switch-light.bmp");OpenQuick(true);Capture(L"presentation-sets-light.bmp");
                SendMessageW(window,WM_COMMAND,THEME_TOGGLE,0);
            }
            english=false;page=Page::Content;Layout();ToggleMask();Capture(L"tabs-masked.bmp");ToggleMask();
            ShowScript();
        }
        if(qaVisual) {
            for(int id=0;id<static_cast<int>(Themes.size());++id) {
                auto candidate=preferences;candidate.themeId=id;StorePreferences(candidate);
                page=Page::Home;Layout();Capture((L"theme-"+std::to_wstring(id)+L"-home.bmp").c_str());
                page=Page::Content;Layout();Capture((L"theme-"+std::to_wstring(id)+L"-reader.bmp").c_str());
                page=Page::Settings;settingsCategory=0;settingsOffset=0;Layout();
                Capture((L"theme-"+std::to_wstring(id)+L"-settings.bmp").c_str());
            }
            auto candidate=preferences;candidate.themeId=0;StorePreferences(candidate);page=Page::Content;Layout();
        }
        FinishQa();
        break;
    }
}
void PublicThumbnail(HWND owner,int width,int height,bool live)
{
    width=std::clamp(width,64,512);height=std::clamp(height,48,320);
    HDC screen=GetDC(owner),dc=CreateCompatibleDC(screen);
    HBITMAP bitmap=CreateCompatibleBitmap(screen,width,height);auto old=SelectObject(dc,bitmap);
    RECT bounds{0,0,width,height};FillRect(dc,&bounds,bgBrush);
    DrawCodicon(dc,0xeaf0,bounds,ACCENT,S(28));
    if(live){POINT origin{};DwmSetIconicLivePreviewBitmap(owner,bitmap,&origin,DWM_SIT_DISPLAYFRAME);}
    else DwmSetIconicThumbnail(owner,bitmap,DWM_SIT_DISPLAYFRAME);
    SelectObject(dc,old);DeleteObject(bitmap);DeleteDC(dc);ReleaseDC(owner,screen);
}
UINT ShortcutModifiers()
{
    return ((GetKeyState(VK_CONTROL)&0x8000)?MOD_CONTROL:0)|((GetKeyState(VK_SHIFT)&0x8000)?MOD_SHIFT:0)|
           ((GetKeyState(VK_MENU)&0x8000)?MOD_ALT:0)|(((GetKeyState(VK_LWIN)|GetKeyState(VK_RWIN))&0x8000)?MOD_WIN:0);
}
std::wstring PreferenceErrorText(const std::wstring& error)
{
    if(error==L"duplicate")return T(L"Tổ hợp này đã được gán cho tác vụ khác.",L"This shortcut is already assigned to another action.");
    if(error==L"mask-conflict"||error==L"recall-conflict")return T(L"Phím đang được ứng dụng khác sử dụng. Đã giữ phím cũ.",L"Another app uses this shortcut. The previous binding is retained.");
    if(error==L"reserved")return T(L"Tổ hợp dành cho Windows, trình duyệt hoặc chỉnh sửa văn bản.",L"This combination is reserved for Windows, browsing or text editing.");
    return T(L"Dùng phím F1-F24 hoặc tổ hợp Ctrl / Alt / Shift hợp lệ.",L"Use F1-F24 or a valid Ctrl / Alt / Shift combination.");
}
void ApplyWindowAppearance()
{
    SetInterfaceIconSize(preferences.iconSize);
    projectTree.SetDpi(dpi);
    const auto style=GetWindowLongPtrW(window,GWL_EXSTYLE);
    BYTE previousAlpha=255;DWORD alphaFlags=0;
    if(!GetLayeredWindowAttributes(window,nullptr,&previousAlpha,&alphaFlags)||!(alphaFlags&LWA_ALPHA))previousAlpha=255;
    const BYTE requestedAlpha=(BYTE)MulDiv(255,preferences.opacityPercent,100);
    const bool opacityChanged=previousAlpha!=requestedAlpha||(!(style&WS_EX_LAYERED)&&requestedAlpha<255);
    auto lockAppearance=[&] {
        browser.Lock();documentHost.Hide();ShowWindow(editor,SW_HIDE);ShowWindow(imageViewer,SW_HIDE);SendMessageW(tooltips,TTM_POP,0,0);
        if(mirror)mirror->Invalidate();
    };
    if(requestedAlpha<255||(style&WS_EX_LAYERED)) {
        if(!(style&WS_EX_LAYERED))SetWindowLongPtrW(window,GWL_EXSTYLE,style|WS_EX_LAYERED);
        // Removing WS_EX_LAYERED can transiently revoke capture exclusion and
        // invalidate a healthy session. Alpha 255 restores opacity without
        // replacing the protected compositing surface.
        if(!SetLayeredWindowAttributes(window,0,requestedAlpha,LWA_ALPHA)) {
            if(SetLayeredWindowAttributes(window,0,255,LWA_ALPHA)) {
                preferences.opacityPercent=100;
                preferenceError=T(L"Windows chưa áp dụng được độ mờ. Đã giữ cửa sổ rõ hoàn toàn.",L"Windows could not apply opacity. The window remains fully opaque.");
            } else {
                preferences.opacityPercent=std::clamp(MulDiv(previousAlpha,100,255),40,100);
                preferenceError=T(L"Không áp dụng được độ mờ. Nội dung riêng đã khóa; hãy kiểm tra lại WGC.",L"Opacity could not be applied. Private content is locked; verify WGC again.");
                lockAppearance();
            }
        }
    }
    DWORD actualAffinity=0;
    if(!qa&&opacityChanged&&(!GetWindowDisplayAffinity(window,&actualAffinity)||actualAffinity!=0x11)) {
        privacy.applied=false;lockAppearance();
    } else if(opacityChanged&&mirror&&mirror->Running()&&!mirror->HandleDisplayChange()) {
        browser.Lock();documentHost.Hide();ShowWindow(editor,SW_HIDE);ShowWindow(imageViewer,SW_HIDE);SendMessageW(tooltips,TTM_POP,0,0);
    }
    ApplyTextFormat();RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);
}
bool StorePreferences(const Preferences& candidate)
{
    std::wstring error;
    if(!ValidatePreferences(candidate,error)||(!qa&&!globalHotkeys.Apply(candidate,error,[&]{return SavePreferences(dataDir,candidate);}))) {
        preferenceError=error==L"storage"?T(L"Không lưu được thiết lập. Cấu hình trước được giữ lại.",L"Could not save preferences. The previous settings are retained."):PreferenceErrorText(error);return false;
    }
    preferences=candidate;f8Registered=globalHotkeys.Registered(PreferenceCommand::Mask);recallRegistered=globalHotkeys.Registered(PreferenceCommand::Recall);
    preferenceError.clear();browser.SetMediaPreferences(preferences.browserMuted,preferences.browserAllowCamera,preferences.browserAllowMicrophone);
    const ThemePalette nextTheme=ThemePaletteFor(preferences.themeId);
    if(theme.vi!=nextTheme.vi || theme.bg!=nextTheme.bg || theme.card!=nextTheme.card || theme.accent!=nextTheme.accent || theme.text!=nextTheme.text) {
        theme=nextTheme;
        DeleteObject(bgBrush);DeleteObject(cardBrush);DeleteObject(numberBrush);
        bgBrush=CreateSolidBrush(BG);cardBrush=CreateSolidBrush(CARD);numberBrush=CreateSolidBrush(ELEVATED);
        SendMessageW(editor,EM_SETBKGNDCOLOR,0,BG);
        BOOL dark=theme.dark;DwmSetWindowAttribute(window,20,&dark,sizeof(dark));
        COLORREF border=DIVIDER;DwmSetWindowAttribute(window,34,&border,sizeof(border));
        EnumChildWindows(window,[](HWND child,LPARAM)->BOOL {
            SetWindowTheme(child,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);return TRUE;
        },0);
        codeViewer.RefreshTheme();projectTree.RefreshTheme();
    }
    ApplyWindowAppearance();return true;
}
void CommitOpacity()
{
    if(updatingOpacity||!opacityInput)return;
    const auto text=TextOf(opacityInput);wchar_t* end=nullptr;long value=wcstol(text.c_str(),&end,10);
    if(text.empty()||!end||*end||value<40||value>100)preferenceError=T(L"Độ mờ cần nằm trong khoảng 40-100%.",L"Opacity must be between 40 and 100%.");
    else {auto candidate=preferences;candidate.opacityPercent=(int)value;StorePreferences(candidate);}
    updatingOpacity=true;SetWindowTextW(opacityInput,std::to_wstring(preferences.opacityPercent).c_str());updatingOpacity=false;
    PostMessageW(window,WM_APP+31,0,0);
}
void CommitIconSize()
{
    if(updatingIconSize||!iconSizeInput)return;
    const auto text=TextOf(iconSizeInput);wchar_t* end=nullptr;long value=wcstol(text.c_str(),&end,10);
    if(text.empty()||!end||*end||value<12||value>24)preferenceError=T(L"Kích thước icon cần nằm trong khoảng 12-24 px.",L"Icon size must be between 12 and 24 px.");
    else {auto candidate=preferences;candidate.iconSize=(int)value;StorePreferences(candidate);}
    updatingIconSize=true;SetWindowTextW(iconSizeInput,std::to_wstring(preferences.iconSize).c_str());updatingIconSize=false;
    PostMessageW(window,WM_APP+31,0,0);
}
void CaptureShortcut(UINT key,UINT modifiers)
{
    if(capturingShortcut<0||key==VK_CONTROL||key==VK_SHIFT||key==VK_MENU||key==VK_LWIN||key==VK_RWIN)return;
    if(key==VK_ESCAPE){capturingShortcut=-1;preferenceError.clear();Layout();return;}
    auto candidate=preferences;candidate.shortcuts[(size_t)capturingShortcut]={(WORD)key,(WORD)modifiers};
    capturingShortcut=-1;StorePreferences(candidate);Layout();
}
void RunPreferenceCommand(PreferenceCommand command)
{
    if(command==PreferenceCommand::Mask){ToggleMask();return;}
    if(command==PreferenceCommand::Recall){RecallWindow();return;}
    const int commands[]={0,0,VERIFY_PRIVACY,MIRROR_ACTION,FOCUS,OPEN_FILE,OPEN_FOLDER,SHOW_TREE,MODE,PLAY};
    const auto index=static_cast<unsigned>(command);
    if(index<PreferenceCommandCount)SendMessageW(window,WM_COMMAND,commands[index],0);
}
bool DispatchPreferenceShortcut(UINT key,UINT modifiers)
{
    if(capturingShortcut>=0){CaptureShortcut(key,modifiers);return true;}
    for(unsigned i=0;i<PreferenceCommandCount;++i)if(MatchShortcut(preferences.shortcuts[i],key,modifiers)) {
        const auto command=static_cast<PreferenceCommand>(i);
        if(i<2&&globalHotkeys.Registered(command))return true;
        if(command==PreferenceCommand::AutoScroll&&(page!=Page::Content||!reading||viewingFile||GetFocus()!=editor))return false;
        RunPreferenceCommand(command);return true;
    }
    return false;
}
LRESULT CALLBACK AddressInputProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    if(message==WM_CHAR&&(wp==L'\r'||wp==L'\n'||wp==L'\t'))return 0;
    if(message==WM_KEYDOWN&&wp==VK_RETURN){PostMessageW(window,WM_COMMAND,WEB_GO,0);return 0;}
    if(message==WM_PASTE&&OpenClipboard(control)) {
        HANDLE clip=GetClipboardData(CF_UNICODETEXT);const auto text=clip?static_cast<const wchar_t*>(GlobalLock(clip)):nullptr;
        std::wstring value=text?text:L"";if(text)GlobalUnlock(clip);CloseClipboard();
        if(!value.empty()){
            for(auto& c:value)if(c==L'\r'||c==L'\n'||c==L'\t')c=L' ';
            SendMessageW(control,EM_REPLACESEL,TRUE,(LPARAM)value.c_str());
        }
        return 0;
    }
    if(message==WM_LBUTTONDOWN&&GetFocus()!=control) {
        SetFocus(control);SendMessageW(control,EM_SETSEL,0,-1);SetPropW(control,L"QuietShareSelectAll",(HANDLE)1);return 0;
    }
    if(message==WM_LBUTTONUP&&RemovePropW(control,L"QuietShareSelectAll"))return 0;
    const auto result=DefSubclassProc(control,message,wp,lp);
    if(message==WM_SIZE||message==WM_SETFONT)CenterInputText(control);
    if(message==WM_SETFOCUS)SendMessageW(control,EM_SETSEL,0,-1);
    if(message==WM_SETFOCUS||message==WM_KILLFOCUS)InvalidateRect(window,nullptr,FALSE);
    if(message==WM_PAINT&&GetWindowTextLengthW(control)==0&&GetFocus()!=control) {
        HDC dc=GetDC(control);RECT bounds{};GetClientRect(control,&bounds);bounds.left+=S(6);bounds.right-=S(6);
        DrawTextAt(dc,T(L"Tìm kiếm hoặc nhập URL",L"Search or enter URL"),bounds,MUTED,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        ReleaseDC(control,dc);
    }
    if(message==WM_NCDESTROY)RemovePropW(control,L"QuietShareSelectAll");
    return result;
}
LRESULT CALLBACK PrivateReaderInputProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    if(message==WM_CONTEXTMENU)return 0;
    if(Blocked()&&(message==WM_COPY||message==WM_CUT||message==WM_PASTE))return 0;
    if(message==WM_KEYDOWN&&wp==L'S'&&(GetKeyState(VK_CONTROL)&0x8000)&&page==Page::Meeting){if(!Blocked())SaveMeeting();return 0;}
    return DefSubclassProc(control,message,wp,lp);
}
LRESULT CALLBACK OpacityInputProc(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR)
{
    const bool icon=control==iconSizeInput;
    if(message==WM_LBUTTONDOWN&&GetFocus()!=control) {
        auto result=DefSubclassProc(control,message,wp,lp);const int end=GetWindowTextLengthW(control);SendMessageW(control,EM_SETSEL,end,end);return result;
    }
    if(message==WM_CHAR&&(wp==L'\r'||wp==L'\n'))return 0;
    if(message==WM_GETDLGCODE&&lp) {
        const auto key=reinterpret_cast<MSG*>(lp)->wParam;
        if(key==VK_RETURN||key==VK_ESCAPE)return DefSubclassProc(control,message,wp,lp)|DLGC_WANTMESSAGE;
    }
    if(message==WM_KEYDOWN&&wp==VK_RETURN){if(icon)CommitIconSize();else CommitOpacity();return 0;}
    if(message==WM_KEYDOWN&&wp==VK_ESCAPE){preferenceError.clear();auto& updating=icon?updatingIconSize:updatingOpacity;
        updating=true;SetWindowTextW(control,std::to_wstring(icon?preferences.iconSize:preferences.opacityPercent).c_str());updating=false;SendMessageW(control,EM_SETSEL,-1,-1);return 0;}
    if(message==WM_MOUSEWHEEL)return SendMessageW(window,message,wp,lp);
    const auto result=DefSubclassProc(control,message,wp,lp);
    if(message==WM_SETFOCUS){EnsureSettingsVisible(control);const int end=GetWindowTextLengthW(control);SendMessageW(control,EM_SETSEL,end,end);}
    if(message==WM_SIZE||message==WM_SETFONT)CenterInputText(control);
    if(message==WM_SETFOCUS||message==WM_KILLFOCUS)InvalidateRect(window,nullptr,FALSE);
    return result;
}
LRESULT CALLBACK Proc(HWND h, UINT message, WPARAM wp, LPARAM lp)
{
    switch (message)
    {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if(!(lp&(1L<<30))&&DispatchPreferenceShortcut((UINT)wp,ShortcutModifiers()))return 1;
        if(wp==L'S'&&(GetKeyState(VK_CONTROL)&0x8000)){SaveFile();return 0;}
        break;
    case WM_DWMSENDICONICTHUMBNAIL:PublicThumbnail(h,HIWORD(lp),LOWORD(lp),false);return 0;
    case WM_DWMSENDICONICLIVEPREVIEWBITMAP:PublicThumbnail(h,320,180,true);return 0;
    case WM_CREATE: {
        if(!LoadCodicons(instance))return -1;
        window = h;
        mirror=std::make_unique<MirrorController>();mirror->SetResourceMode(resourceMode);
        mirror->SetKeepCursorOnSource(preferences.keepCursorOnSource);
        if(!qa){mirror->SetDiagnosticPath(dataDir+L"\\projection-stop.json");browser.SetDiagnosticPath(dataDir+L"\\browser-fault.dat");pdfViewer.SetDiagnosticPath(dataDir+L"\\viewer-errors.dat");}
        privacy = ApplyPrivacy(h);
        topologyKnown = TryGetDisplayCloned(cloned);
        if (qaVisual)
            SetWindowDisplayAffinity(h, 0);
        std::vector<std::pair<int, const wchar_t *>> labels = {
            {NAV_HOME, L"Chuẩn bị"}, {NAV_SCRIPT, L"Lời nhắc"}, {NAV_READ, L"Đọc"}, {NAV_SETTINGS, L"Tùy chỉnh"},
            {MODE, L"Đọc"},   {PLAY, L"Chạy"},
            {SPEED, L"Vừa"},           {MASK, L"Che · F8"}, {SMALLER, L"A-"}, {LARGER, L"A+"},
            {RESET_ZOOM, L"100%"}, {TOPMOST, L"Ghim"}, {PIN_WINDOW,L"Ghim cửa sổ trên cùng"}, {LANGUAGE, L"EN"}, {FOCUS, L"Tập trung"},
            {OPEN_FILE, L"Mở file"}, {OPEN_DROP, L"Mở hoặc thả file"}, {HOME_SCRIPT, L"Lời nhắc"},
            {HOME_SETTINGS, L"Cài đặt"}, {VIEW_FILE, L"Xem file"},
            {OPEN_FOLDER,L"Mở dự án"},{OVERFLOW,L"Thêm"},{FIND,L"Tìm"},{FIND_PREV,L"Trước"},
            {FIND_NEXT,L"Sau"},{FIND_CLOSE,L"Đóng"},{PDF_PREV,L"Trang trước"},{PDF_NEXT,L"Trang sau"},{PDF_PAGE,L""},
            {HOME_PREVIEW,L"Trình chiếu"},{NAV_PRESENTATION,L"Trình chiếu"},{VERIFY_PRIVACY,L"Kiểm tra WGC"},{MIRROR_START,L"Bắt đầu"},
            {MIRROR_STOP,L"Dừng"},{POINTER,L"Con trỏ"},{KEEP_CURSOR_ON_SOURCE,L"Giữ chuột ở màn nguồn"},
            {RELOAD_FILE,L"Tải lại"},{KEEP_FILE,L"Giữ bản đang xem"},
            {INCLUDE_IGNORED,L"Hiện thư mục đang bỏ qua"},{NAV_BROWSER,L"Trình duyệt"},{BROWSER_TOGGLE,L"Bật trình duyệt"},
            {WEB_BACK,L"Quay lại"},{WEB_FORWARD,L"Tiến tới"},{WEB_RELOAD,L"Tải lại"},{WEB_AUDIO,L"Âm thanh web"},{WEB_GO,L"Mở"},{WEB_MENU,L"Menu trình duyệt"},
            {WEB_ZOOM_OUT,L"−"},{WEB_ZOOM_RESET,L"100%"},{WEB_ZOOM_IN,L"+"},{WEB_NEW_TAB,L"Tab web mới"},{RESOURCE_MODE,L"Hiệu năng · 60 FPS"},
            {LAYOUT_MENU,L"Bố cục"},{SHOW_TREE,L"Ẩn Explorer"},{SHOW_ACTIVITY,L"Thanh điều hướng"},{SHOW_TABS,L"Thanh tab"},
            {SHOW_TOOLBAR,L"Thanh công cụ"},{SHOW_STATUS,L"Thanh trạng thái"},{RESET_LAYOUT,L"Khôi phục bố cục"},
            {WRAP,L"Xuống dòng code"},{OPEN_DISPLAY_SETTINGS,L"Thiết lập màn hình"},
            {SETTINGS_APPEARANCE,L"Giao diện"},{SETTINGS_READING,L"Nội dung"},{SETTINGS_WORKSPACE,L"Bố cục"},
            {SETTINGS_PROJECTION,L"Trình chiếu"},{SETTINGS_KEYS,L"Phím tắt"},{TEXT_WEIGHT,L"Thường"},
            {SETTINGS_BROWSER,L"Trình duyệt"},{OPACITY_LESS,L"Giảm độ mờ"},{OPACITY_MORE,L"Tăng độ mờ"},{MEETING_RECORD,L"Ghi âm cuộc họp"},
            {ICON_SMALLER,L"Giảm kích thước icon"},{ICON_LARGER,L"Tăng kích thước icon"},
            {BROWSER_MUTED,L"Tắt âm thanh"},{BROWSER_CAMERA,L"Cho phép camera"},{BROWSER_MICROPHONE,L"Cho phép micro"},
            {RESET_PREFERENCES,L"Khôi phục mặc định"},{MIRROR_ACTION,L"Bắt đầu trình chiếu"},
            {220,L"F8"},{221,L"Ctrl+Alt+Q"},{222,L"F9"},{223,L"F10"},{224,L"F11"},
            {225,L"Ctrl+O"},{226,L"Ctrl+Shift+O"},{227,L"Ctrl+B"},{228,L"Ctrl+Enter"},{229,L"Space"}};
        labels.insert(labels.end(),{{BROWSER_SLEEP,L"Giải phóng RAM tab nền"},{DIAGNOSTICS_EXPORT,L"Xuất lịch sử lỗi"},{DIAGNOSTICS_FOLDER,L"Thư mục xuất chẩn đoán"},{SETTINGS_MEETING,L"Cuộc họp"},{SETTINGS_DATA,L"Dữ liệu"},{SETTINGS_CATEGORY,L"Giao diện"},{SETTINGS_ADVANCED,L"Nâng cao"},
            {THEME_DARK,L"Tối"},{THEME_LIGHT,L"Sáng"},{PROFILE_SELECT,L"Hồ sơ"},{PROFILE_SAVE,L"Lưu hồ sơ"},{PROFILE_APPLY,L"Áp dụng"},
            {DIAGNOSTICS_OPEN,L"Chẩn đoán lần dừng"},{DIAGNOSTICS_COPY,L"Sao chép báo cáo"},{DIAGNOSTICS_BACK,L"Quay lại"},{BROWSER_DIAGNOSTICS,L"Chẩn đoán trình duyệt"},{BROWSER_RETRY,L"Tải lại tab"},
            {NAV_MEETING,L"Cuộc họp"},{MEETING_SAVE,L"Lưu đoạn"},{MEETING_DECISION,L"Quyết định"},{MEETING_ACTION,L"Việc cần làm"},{MEETING_EXPORT,L"Xuất"},
            {MEETING_CHECK,L"Kiểm tra"},{SPEECH_SETUP,L"Cài Whisper"},{SPEECH_MODEL,L"Small"},{MEETING_ADD,L"Thêm đoạn"},{MEETING_DELETE,L"Xóa đoạn"},{MEETING_CANCEL,L"Dừng xử lý"},{MEETING_FILTER,L"Tất cả"},{MEETING_VIEW_LIST,L"Các đoạn"},{MEETING_VIEW_EDIT,L"Nội dung"},{MEETING_VIEW_META,L"Người / giờ"},{PDF_TOOLS,L"PDF"},{PDF_GOTO,L"Đến"},{CUE_PREV,L"Phần trước"},{CUE_NEXT,L"Phần sau"},{CUE_LINK,L"Gắn trang"},{CUE_SYNC,L"Đồng bộ"},{CUE_SMALLER,L"A-"},{CUE_LARGER,L"A+"},{QUICK_SWITCH,L"Chuyển nhanh"},{QUICK_OPEN,L"Mở"},{QUICK_BACK,L"Quay lại"},{SET_LIBRARY,L"Bộ thuyết trình"},{SET_SAVE,L"Lưu bộ"},{SET_DELETE,L"Xóa bộ"},
            {REFRESH_DISPLAYS,L"Làm mới"},{PREVIEW_TOGGLE,L"Xem trước"},{PROJECTION_HELP,L"Hướng xử lý"},{THEME_SELECT,L"Chủ đề màu"},{REMEMBER_SIZE,L"Nhớ kích thước cửa sổ"},{ALLOW_EDIT,L"Cho phép sửa file"},{SAVE_FILE,L"Lưu file"},
            {SHARE_DISPLAY,L"Màn hình"},{SHARE_WINDOW,L"Cửa sổ"},{SHARE_TAB,L"Tab nội bộ"},
            {SHARE_CONFIRM,L"Chia sẻ"},{SHARE_CANCEL,L"Hủy"},{SHARE_REFRESH,L"Làm mới"},
            {RECENT_CLEAR,L"Xóa lịch sử"},{RECENT_NEXT,L"Sau"},{RECENT_PREV,L"Trước"},{TRANSCRIPTION_LANGUAGE,L"Ngôn ngữ chép lời"},
            {SCRIPT_TAB_LABELS,L"Nhãn tab Lời nhắc"},{BROWSER_TAB_LABELS,L"Nhãn tab browser"},
            {MEETING_TRANSCRIBE,L"Tự chép lời sau khi ghi âm"},{MEETING_PROVIDER,L"Nền tảng cuộc họp"},
            {MEETING_OUTPUT,L"Kiểu xuất cuộc họp"},{MEETING_DIRECTORY,L"Thư mục lưu cuộc họp"},
            {MEETING_IMPORT,L"Nhập transcript nền tảng"},{CUSTOM_BACKGROUND,L"Màu nền theme"},
            {CUSTOM_PANEL,L"Màu bảng theme"},{CUSTOM_TEXT,L"Màu chữ theme"},{CUSTOM_ACCENT,L"Màu nhấn theme"},
            {CUSTOM_RESET,L"Khôi phục màu theme"},{THEME_TOGGLE,L"Đổi sáng / tối"},{SOFTWARE_UPDATE,L"Kiểm tra cập nhật"}});
        for(int i=0;i<6;++i){labels.push_back({RECENT_FIRST+i*3,L"Mở lại"});labels.push_back({RECENT_FIRST+i*3+1,L"Ghim / bỏ ghim"});labels.push_back({RECENT_FIRST+i*3+2,L"Xóa khỏi lịch sử"});}
        for (const auto &label : labels)
        {
            buttons.push_back(CreateWindowW(L"BUTTON", label.second,
                                            WS_CHILD | (label.first==PDF_PAGE?0:WS_TABSTOP) | WS_CLIPSIBLINGS | BS_OWNERDRAW, 0, 0, 0, 0, h,
                                            (HMENU)(INT_PTR)label.first, instance, nullptr));
            SetWindowSubclass(buttons.back(), ButtonProc, 1, 0);
            if(label.first==OPEN_FILE || label.first==OPEN_DROP || label.first==OPEN_FOLDER ||
               label.first==NAV_SCRIPT || label.first==HOME_SCRIPT || label.first==MODE ||
               label.first==PLAY || label.first==MIRROR_START)
                EnableWindow(buttons.back(),FALSE);
        }
        // Native tooltips preserve readable names for the automatic compact rail.
        tooltips =
            CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
                            0, 0, 0, 0, h, nullptr, instance, nullptr);
        SendMessageW(tooltips, TTM_SETMAXTIPWIDTH, 0, S(300));
        SendMessageW(tooltips, TTM_SETDELAYTIME, TTDT_INITIAL, 850);
        SendMessageW(tooltips, TTM_SETDELAYTIME, TTDT_RESHOW, 850);
        for (const auto &label : labels)
        {
            TOOLINFOW tip{sizeof(tip)};
            tip.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
            tip.hwnd = h;
            tip.uId = (UINT_PTR)GetDlgItem(h, label.first);
            tip.lpszText = const_cast<wchar_t *>(label.second);
            SendMessageW(tooltips, TTM_ADDTOOLW, 0, (LPARAM)&tip);
        }
        editor =
            CreateWindowExW(0, MSFTEDIT_CLASS, L"",
                            WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_NOHIDESEL,
                            0, 0, 0, 0, h, (HMENU)EDITOR, instance, nullptr);
        if (!editor)
            return -1;
        SetWindowTheme(editor, theme.dark?L"DarkMode_Explorer":L"Explorer", nullptr);
        imageViewer = CreateWindowExW(0, L"QuietShareImage", L"", WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS,
                                       0, 0, 0, 0, h, nullptr, instance, nullptr);
        sizeInput=CreateWindowExW(0,L"EDIT",L"24",WS_CHILD|WS_TABSTOP|WS_CLIPSIBLINGS|ES_CENTER|ES_NUMBER|ES_AUTOHSCROLL|ES_MULTILINE,
            0,0,0,0,h,(HMENU)SIZE_INPUT,instance,nullptr);
        SendMessageW(sizeInput,EM_SETLIMITTEXT,4,0);SetWindowTheme(sizeInput,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        SetWindowSubclass(sizeInput,SizeInputProc,1,0);
        opacityInput=CreateWindowExW(0,L"EDIT",L"100",WS_CHILD|WS_TABSTOP|WS_CLIPSIBLINGS|ES_CENTER|ES_NUMBER|ES_AUTOHSCROLL|ES_MULTILINE,
            0,0,0,0,h,(HMENU)OPACITY_INPUT,instance,nullptr);
        SendMessageW(opacityInput,EM_SETLIMITTEXT,3,0);SetWindowTheme(opacityInput,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        SetWindowSubclass(opacityInput,OpacityInputProc,1,0);
        iconSizeInput=CreateWindowExW(0,L"EDIT",L"16",WS_CHILD|WS_TABSTOP|WS_CLIPSIBLINGS|ES_CENTER|ES_NUMBER|ES_AUTOHSCROLL|ES_MULTILINE,
            0,0,0,0,h,(HMENU)ICON_SIZE_INPUT,instance,nullptr);
        SendMessageW(iconSizeInput,EM_SETLIMITTEXT,2,0);SetWindowTheme(iconSizeInput,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        SetWindowSubclass(iconSizeInput,OpacityInputProc,1,0);
        settingsScroll=CreateWindowExW(0,L"SCROLLBAR",L"",WS_CHILD|WS_TABSTOP|SBS_VERT,0,0,0,0,h,(HMENU)SETTINGS_SCROLL,instance,nullptr);
        SetWindowTheme(settingsScroll,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);SetWindowSubclass(settingsScroll,SettingsScrollProc,1,0);
        if(!documentHost.Create(h,editor,imageViewer,viewerError))return -1;
        if(!documentBar.Create(h,instance) || !browserTabBar.Create(h,instance,true) || !projectTree.Create(h,172))return -1;
        homeVersion=CreateWindowExW(0,L"STATIC",L"v" QUIETSHARE_VERSION_WIDE,WS_CHILD|WS_CLIPSIBLINGS|SS_RIGHT|SS_CENTERIMAGE,
                                   0,0,0,0,h,(HMENU)HOME_VERSION,instance,nullptr);
        HWND treeTip=TreeView_GetToolTips(projectTree.Handle());if(treeTip && !ApplyPrivacy(treeTip).applied)
            SetWindowLongPtrW(projectTree.Handle(),GWL_STYLE,GetWindowLongPtrW(projectTree.Handle(),GWL_STYLE)|TVS_NOTOOLTIPS);
        ApplyPrivacy(tooltips);
        findInput=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)FIND_INPUT,instance,nullptr);
        quickInput=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)QUICK_INPUT,instance,nullptr);
        SendMessageW(quickInput,EM_SETLIMITTEXT,256,0);
        pdfPages=CreateWindowExW(0,L"LISTBOX",L"PDF page thumbnails",WS_CHILD|WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NODATA|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED,0,0,0,0,h,(HMENU)PDF_PAGES,instance,nullptr);
        pdfGoto=CreateWindowExW(0,L"EDIT",L"1",WS_CHILD|WS_TABSTOP|ES_NUMBER|ES_CENTER|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)PDF_GOTO_INPUT,instance,nullptr);SendMessageW(pdfGoto,EM_SETLIMITTEXT,5,0);
        cueList=CreateWindowExW(0,L"LISTBOX",L"Script outline",WS_CHILD|WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS,0,0,0,0,h,(HMENU)CUE_LIST,instance,nullptr);
        cueReader=CreateWindowExW(0,MSFTEDIT_CLASS,L"",WS_CHILD|WS_VSCROLL|WS_TABSTOP|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY,0,0,0,0,h,(HMENU)CUE_READER,instance,nullptr);
        SendMessageW(cueReader,EM_EXLIMITTEXT,0,500000);for(HWND child:{pdfPages,pdfGoto,cueList})SetWindowTheme(child,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);

        shareList=CreateWindowExW(0,L"LISTBOX",L"",WS_CHILD|WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS,0,0,0,0,h,(HMENU)SHARE_LIST,instance,nullptr);
        SetWindowTheme(shareList,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        buttons.push_back(CreateWindowW(L"STATIC",L"",WS_CHILD|SS_LEFT,0,0,0,0,h,(HMENU)SHARE_HINT,instance,nullptr));
        quickList=CreateWindowExW(0,L"LISTBOX",L"",WS_CHILD|WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS,0,0,0,0,h,(HMENU)QUICK_LIST,instance,nullptr);
        setName=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)SET_NAME,instance,nullptr);
        SendMessageW(setName,EM_SETLIMITTEXT,80,0);
        meetingList=CreateWindowExW(0,L"LISTBOX",L"Meeting transcript segments",WS_CHILD|WS_TABSTOP|WS_VSCROLL|LBS_NODATA|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED,0,0,0,0,h,(HMENU)MEETING_LIST,instance,nullptr);
        meetingEditor=CreateWindowExW(0,MSFTEDIT_CLASS,L"",WS_CHILD|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL,0,0,0,0,h,(HMENU)MEETING_EDITOR,instance,nullptr);
        SendMessageW(meetingEditor,EM_EXLIMITTEXT,0,MeetingNotebook::SegmentLimit);SendMessageW(meetingEditor,EM_SETEVENTMASK,0,ENM_CHANGE);
        meetingSpeaker=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)MEETING_SPEAKER,instance,nullptr);SendMessageW(meetingSpeaker,EM_SETLIMITTEXT,100,0);
        meetingBegin=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)MEETING_BEGIN,instance,nullptr);
        meetingEnd=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)MEETING_END,instance,nullptr);
        for(HWND c:{meetingBegin,meetingEnd})SendMessageW(c,EM_SETLIMITTEXT,16,0);
        meetingSearch=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,0,0,0,0,h,(HMENU)MEETING_SEARCH,instance,nullptr);SendMessageW(meetingSearch,EM_SETLIMITTEXT,256,0);
        for(HWND c:{pdfPages,pdfGoto,cueList,cueReader,meetingList,meetingEditor,meetingSpeaker,meetingBegin,meetingEnd,meetingSearch})SetWindowSubclass(c,PrivateReaderInputProc,1,0);
        for(HWND c:{meetingEditor,cueReader})SendMessageW(c,EM_SETTEXTMODE,TM_PLAINTEXT|TM_MULTICODEPAGE,0);
        for(int id:{MEETING_STATUS,SPEAKER_LABEL,TIME_LABEL})buttons.push_back(CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_CLIPSIBLINGS|(id==MEETING_STATUS?SS_LEFT:SS_CENTERIMAGE),0,0,0,0,h,(HMENU)(INT_PTR)id,instance,nullptr));
        projectionPreview=CreateWindowExW(0,L"STATIC",L"Live projection preview",WS_CHILD|WS_CLIPSIBLINGS,0,0,0,0,h,(HMENU)PREVIEW_CANVAS,instance,nullptr);
        SetWindowSubclass(projectionPreview,ProjectionPreviewProc,1,0);
        HWND projectionStatus=CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_CLIPSIBLINGS|SS_LEFT,0,0,0,0,h,(HMENU)PROJECTION_STATUS,instance,nullptr);
        buttons.push_back(projectionStatus);
        for(int id:{WORKSPACE_STATUS,QUICK_LABEL,SET_LABEL})buttons.push_back(CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_CLIPSIBLINGS|(id==WORKSPACE_STATUS?SS_LEFT:SS_LEFT|SS_CENTERIMAGE),0,0,0,0,h,(HMENU)(INT_PTR)id,instance,nullptr));
        for(HWND child:{quickInput,quickList,setName})SetWindowTheme(child,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        buttons.push_back(CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_CLIPSIBLINGS|SS_LEFT,
            0,0,0,0,h,(HMENU)SOFTWARE_UPDATE_STATUS,instance,nullptr));
        webAddress=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|WS_CLIPSIBLINGS|ES_AUTOHSCROLL|ES_MULTILINE,0,0,0,0,h,(HMENU)WEB_ADDRESS,instance,nullptr);
        SendMessageW(webAddress,EM_SETLIMITTEXT,4096,0);SetWindowTheme(webAddress,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        SetWindowSubclass(webAddress,AddressInputProc,1,0);
        diagnosticsText=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY,0,0,0,0,h,(HMENU)DIAGNOSTICS_TEXT,instance,nullptr);
        SendMessageW(diagnosticsText,EM_SETLIMITTEXT,32768,0);SetWindowSubclass(diagnosticsText,PrivateReaderInputProc,1,0);
        buttons.push_back(CreateWindowExW(0,L"STATIC",L"",WS_CHILD|SS_LEFT,0,0,0,0,h,(HMENU)BROWSER_ERROR,instance,nullptr));
        sourceMonitor=CreateWindowExW(0,L"COMBOBOX",L"",WS_CHILD|WS_TABSTOP|CBS_DROPDOWNLIST|CBS_OWNERDRAWFIXED|CBS_HASSTRINGS|WS_VSCROLL,0,0,0,0,h,(HMENU)SOURCE_MONITOR,instance,nullptr);
        destinationMonitor=CreateWindowExW(0,L"COMBOBOX",L"",WS_CHILD|WS_TABSTOP|CBS_DROPDOWNLIST|CBS_OWNERDRAWFIXED|CBS_HASSTRINGS|WS_VSCROLL,0,0,0,0,h,(HMENU)DEST_MONITOR,instance,nullptr);
        for(HWND combo:{sourceMonitor,destinationMonitor})SetWindowSubclass(combo,MonitorComboProc,1,0);
        std::vector<HWND> publicLists;
        for(HWND combo:{sourceMonitor,destinationMonitor}) {
            COMBOBOXINFO info{};info.cbSize=sizeof(info);
            if(GetComboBoxInfo(combo,&info))publicLists.push_back(info.hwndList);
        }
        mirror->SetPublicPopups(publicLists);
        for(HWND control:{findInput,sourceMonitor,destinationMonitor})SetWindowTheme(control,theme.dark?L"DarkMode_Explorer":L"Explorer",nullptr);
        UpdateMonitors();
        DragAcceptFiles(h, TRUE);
        SendMessageW(editor, EM_SETTEXTMODE, TM_PLAINTEXT | TM_MULTICODEPAGE, 0);
        editorProc = (WNDPROC)SetWindowLongPtrW(editor, GWLP_WNDPROC, (LONG_PTR)EditorProc);
        SendMessageW(editor, EM_SETBKGNDCOLOR, 0, CARD);
        SendMessageW(editor, EM_EXLIMITTEXT, 0, 500000);
        SendMessageW(editor, EM_SETEVENTMASK, 0, ENM_CHANGE);
        loading = true;
        std::wstring content;
        if (qa)
        {
            content = L"MỞ ĐẦU\r\nChào mọi người. Hôm nay mình sẽ chia sẻ ba ý chính.\r\n\r\n";
            for (int i = 1; i <= 12; ++i)
                content += L"Ý " + std::to_wstring(i) +
                           L"\r\nNói ngắn gọn, thêm một ví dụ dễ hiểu. "
                           L"Dừng một nhịp trước khi chuyển sang phần tiếp theo.\r\n\r\n";
            if (qaStorage)
                content = L"QUIETSHARE_STORAGE_MARKER_7F31 - Nhắc chữ có dấu: tiếng Việt.";
        }
        else
            content = InitialNotes();
        SetWindowTextW(editor, content.c_str());
        scriptDraft=content;documents.Get(0)->content.text=content;
        loading = false;
        if(qa)qaContent = TextOf(editor);
        browser.SetMediaPreferences(preferences.browserMuted,preferences.browserAllowCamera,preferences.browserAllowMicrophone);
        RefreshFonts();
        ApplyTextFormat();
        page = qa ? Page::Content : Page::Home;
        SendMessageW(editor, EM_SETSEL, 0, 0);
        if (!qa)
        {
            std::wstring hotkeyError;
            if(!globalHotkeys.Initialize(h,preferences,hotkeyError))preferenceError=PreferenceErrorText(hotkeyError);
            f8Registered=globalHotkeys.Registered(PreferenceCommand::Mask);recallRegistered=globalHotkeys.Registered(PreferenceCommand::Recall);
            ApplyWindowAppearance();
            UpdateButtons();
            SetTimer(h, PRIVACY_TIMER, 250, nullptr);
            SetTimer(h,UPDATE_TIMER,8000,nullptr);
            UpdateMirrorTimer();
        }
        else
        {
            if (!qaInteractive) SetTimer(h, QA_TIMER, 900, nullptr);
            if (qaStorage)
            {
                SetWindowTextW(editor, (content + L" Tự lưu.").c_str());
                qaContent = TextOf(editor);
            }
        }
        return 0;
    }
    case UpdateChangedMessage: {
        if(shuttingDown)return 0;
        const auto state=softwareUpdater.Snapshot();
        RefreshSoftwareUpdate();UpdateProjectionNoticeCaption();
        if(!qa&&!updateNoticeShown&&state.state==UpdateState::Available){
            updateNoticeShown=true;FLASHWINFO flash{sizeof(flash),h,FLASHW_TRAY,3,0};FlashWindowEx(&flash);
        }
        if(page==Page::Home||(page==Page::Settings&&settingsCategory==7))Layout();
        return 0;
    }
    case BrowserProbeMessage: {
        if(wp!=browser.Generation()||!browser.Enabled()||!mirror)return 0;
        const unsigned token=(unsigned)lp;
        if(!token||token!=browser.ProbeToken())return 0;
        if(Blocked()){browser.Lock();return 0;}
        verifying=true;documentHost.Hide();Layout();
        const unsigned generation=browser.Generation();
        const bool passed=mirror->Verify(h,SelectedMonitor(sourceMonitor),[token](HWND probe){return browser.MountProbe(probe,token);});
        verifying=false;
        if(window&&browser.Enabled()&&generation==browser.Generation())browser.FinishProbe(passed&&!masked&&topologyKnown&&!cloned,token);
        Layout();return 0;
    }
    case BrowserChangedMessage: {
        if(wp!=browser.Generation())return 0;
        if(tabProjection.id&&!browser.HasCaptureTab(tabProjection.id))PumpTabProjection();
        const bool layout=browser.AcknowledgeChanged();
        // Keep a fixed refresh deadline. A state change takes precedence over titles.
        if(CanRefreshBrowserUi(layout)){
            if(browserUiGeneration!=wp)browserUiNeedsLayout=false;
            browserUiGeneration=static_cast<unsigned>(wp);
            browserUiNeedsLayout|=layout;
            if(!browserUiPending)browserUiPending=SetTimer(h,BROWSER_UI_TIMER,100,nullptr)!=0;
        }
        return 0;
    }
    case BrowserCommandMessage:
        if(wp==browser.Generation()&&page==Page::Browser&&!Blocked()) {
            if(lp>0&&lp<=PreferenceCommandCount)RunPreferenceCommand(static_cast<PreferenceCommand>(lp-1));
            else if(lp==PreferenceCommandCount+1){SetFocus(webAddress);SendMessageW(webAddress,EM_SETSEL,0,-1);}
            else if(lp==PreferenceCommandCount+2)OpenQuick();
        }
        return 0;
    case WM_APP+33:if(!DispatchPreferenceShortcut(L'S',ShortcutModifiers()))SaveFile();return 0;
    case MirrorStoppedMessage:
        if(!shuttingDown&&mirror&&mirror->ConsumeStoppedNotice((unsigned)wp)){
            ResetTabProjection();ShowProjectionStoppedNotice();UpdateDocumentBar();UpdateButtons();
        }
        return 0;
    case MirrorFrameReadyMessage:
        if(!shuttingDown&&mirror)mirror->HandleFrameReady((unsigned)wp);
        return 0;
    case BrowserTabActionMessage:
        if(wp==browser.Generation()&&page==Page::Browser&&!Blocked()) {
            browser.ProcessTabAction((int)lp);Layout();
        }
        else if(wp==browser.Generation())browser.ClearQueuedActions();
        return 0;
    case BrowserZoomMessage:
        if(wp==browser.Generation()&&page==Page::Browser&&!Blocked()&&browser.Ready()) {
            if(lp)browser.AdjustZoomPercent((int)lp);else browser.ResetZoom();UpdateBrowserZoomControls();
        }
        return 0;
    case BrowserZoomChangedMessage:
        if(wp==browser.Generation()&&!Blocked())UpdateBrowserZoomControls();
        return 0;
    case WM_MOVE:browser.ParentMoved();UpdateMonitorLabels();return 0;
    case WM_MOUSEWHEEL:
        if(page==Page::Settings) {
            const int distance=GET_WHEEL_DELTA_WPARAM(wp)*48+settingsWheelRemainder;
            const int movement=distance/WHEEL_DELTA;settingsWheelRemainder=distance%WHEEL_DELTA;
            ScrollSettings(settingsOffset-movement);
            if((settingsOffset==0&&distance>0)||(settingsOffset==settingsMaximum&&distance<0))settingsWheelRemainder=0;
            return 0;
        }
        break;
    case WM_VSCROLL:
        if(page==Page::Settings&&(HWND)lp==settingsScroll) {
            int next=settingsOffset;const int action=LOWORD(wp),visible=MulDiv(settingsViewport.bottom-settingsViewport.top,96,dpi);
            if(action==SB_LINEUP)next-=48;else if(action==SB_LINEDOWN)next+=48;
            else if(action==SB_PAGEUP)next-=std::max(48,visible-32);else if(action==SB_PAGEDOWN)next+=std::max(48,visible-32);
            else if(action==SB_TOP)next=0;else if(action==SB_BOTTOM)next=settingsMaximum;
            else if(action==SB_THUMBTRACK||action==SB_THUMBPOSITION)next=HIWORD(wp);
            ScrollSettings(next);return 0;
        }
        break;
    case WM_SETCURSOR:
        if(LOWORD(lp)==HTCLIENT) {
            POINT point{};GetCursorPos(&point);ScreenToClient(h,&point);
            if(splitterDragging||PtInRect(&splitterRect,point)){SetCursor(LoadCursorW(nullptr,IDC_SIZEWE));return TRUE;}
        }
        break;
    case WM_CONTEXTMENU:
        if((HWND)wp==GetDlgItem(h,NAV_SCRIPT)){OpenContentMenu();return 0;}
        break;
    case WM_LBUTTONDOWN: {
        POINT point{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
        if(!Blocked()&&PtInRect(&splitterRect,point)){splitterDragging=true;SetCapture(h);return 0;}
        if(focusMode&&point.y<S(32)){SendMessageW(h,WM_NCLBUTTONDOWN,HTCAPTION,0);return 0;}
        break;
    }
    case WM_MOUSEMOVE: {
        POINT point{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
        if(splitterDragging&&GetCapture()==h) {
            if(Blocked()||splitterRect.right<=splitterRect.left){ReleaseCapture();return 0;}
            const int left=MulDiv(explorerRect.left,96,dpi);
            const int next=std::clamp(MulDiv(point.x,96,dpi)-left,112,std::min(420,std::max(112,contentRight-left-192)));
            if(next!=explorerWidth){explorerWidth=next;Layout();}
            return 0;
        }
        const bool hover=PtInRect(&splitterRect,point);
        if(hover!=splitterHovered){splitterHovered=hover;InvalidateRect(h,&splitterRect,FALSE);}
        if(hover){TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,h,0};TrackMouseEvent(&track);}
        break;
    }
    case WM_MOUSELEAVE:
        if(splitterHovered){splitterHovered=false;InvalidateRect(h,&splitterRect,FALSE);}return 0;
    case WM_LBUTTONUP:
        if(splitterDragging){ReleaseCapture();SaveLayoutPreferences();return 0;}break;
    case WM_CAPTURECHANGED:
        if(splitterDragging){splitterDragging=false;InvalidateRect(h,&splitterRect,FALSE);}return 0;
    case WM_WINDOWPOSCHANGING: {
        // Windows applies its size constraints first; then keep the complete
        // private frame on this capture session's source before it can move.
        const auto result=DefWindowProcW(h,message,wp,lp);
        if(mirror)mirror->ConstrainPrivateWindowPosition(*reinterpret_cast<WINDOWPOS *>(lp));
        return result;
    }
    case WM_MOVING:
    case WM_SIZING:
        if(mirror&&mirror->ConstrainPrivateWindowRect(*reinterpret_cast<RECT *>(lp)))return TRUE;
        break;
    case WM_SIZE:
        if (wp == SIZE_MINIMIZED)
            Pause();
        // Revalidate restored bounds before a private viewer becomes visible.
        if(!qa&&mirror)mirror->Tick();
        Layout();
        return 0;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO *)lp)->ptMinTrackSize = {S(430), S(320)};
        return 0;
    case WM_DPICHANGED: {
        dpi = HIWORD(wp);
        RefreshFonts();
        auto rect = (RECT *)lp;
        SetWindowPos(h, nullptr, rect->left, rect->top, rect->right - rect->left, rect->bottom - rect->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        Layout();
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(h, &paint);
        RECT client{};
        GetClientRect(h, &client);
        HDC buffer = CreateCompatibleDC(dc);
        HBITMAP bitmap = CreateCompatibleBitmap(dc, std::max(1L, client.right), std::max(1L, client.bottom));
        HGDIOBJ old = SelectObject(buffer, bitmap);
        Paint(buffer);
        BitBlt(dc, 0, 0, client.right, client.bottom, buffer, 0, 0, SRCCOPY);
        SelectObject(buffer, old);
        DeleteObject(bitmap);
        DeleteDC(buffer);
        EndPaint(h, &paint);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_MEASUREITEM: {
        auto measure=(MEASUREITEMSTRUCT*)lp;
        if(measure->CtlType==ODT_MENU){measure->itemWidth=S(280);measure->itemHeight=S(28);return TRUE;}
        if(measure->CtlType==ODT_COMBOBOX){measure->itemHeight=S(28);return TRUE;}
        if(measure->CtlID==MEETING_LIST){measure->itemHeight=S(56);return TRUE;}
        if(measure->CtlID==CUE_LIST){measure->itemHeight=S(26);return TRUE;}
        if(measure->CtlID==PDF_PAGES){measure->itemHeight=S(142);return TRUE;}
        if(measure->CtlID==QUICK_LIST){measure->itemHeight=S(48);return TRUE;}
        if(measure->CtlID==SHARE_LIST){measure->itemHeight=S(38);return TRUE;}
        break;
    }
    case WM_DRAWITEM:
        if(((DRAWITEMSTRUCT*)lp)->CtlID==SHARE_LIST){
            auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lp);
            FillRect(d->hDC,&d->rcItem,cardBrush);
            if(d->itemID>=shareSources.size()||!CanChooseSource()||(sourceCategory==SHARE_TAB&&Blocked()))return TRUE;
            const bool selected=(d->itemState&ODS_SELECTED)!=0;
            RECT row=d->rcItem;InflateRect(&row,-S(3),-S(2));
            if(selected)FillRoundRect(d->hDC,row,ACCENT_DARK,S(7));
            const auto length=SendMessageW(d->hwndItem,LB_GETTEXTLEN,d->itemID,0);
            if(length>0&&length<1024){
                std::wstring title(static_cast<size_t>(length)+1,L'\0');
                SendMessageW(d->hwndItem,LB_GETTEXT,d->itemID,reinterpret_cast<LPARAM>(title.data()));title.resize(static_cast<size_t>(length));
                DrawCodicon(d->hDC,sourceCategory==SHARE_DISPLAY?0xea7a:sourceCategory==SHARE_WINDOW?0xeb7f:0xeaae,
                    {row.left+S(8),row.top,row.left+S(30),row.bottom},selected?TEXT:MUTED,S(17));
                RECT textBounds=row;textBounds.left+=S(38);textBounds.right-=S(34);
                DrawTextAt(d->hDC,title,textBounds,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);
                if(selected)DrawCodicon(d->hDC,0xeab2,{row.right-S(30),row.top,row.right-S(8),row.bottom},TEXT,S(16));
            }
            if(d->itemState&ODS_FOCUS)DrawFocusRect(d->hDC,&row);
            return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlID==CUE_LIST){
            auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lp);HBRUSH brush=CreateSolidBrush((d->itemState&ODS_SELECTED)?ACCENT_DARK:CARD);FillRect(d->hDC,&d->rcItem,brush);DeleteObject(brush);
            if(!Blocked()&&d->itemID<scriptSections.size()){RECT label=d->rcItem;label.left+=S(8);label.right-=S(8);const auto& title=scriptSections[d->itemID].title;
                DrawTextAt(d->hDC,title.empty()?T(L"Toàn bộ lời nhắc",L"Whole script"):title,label,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                if(d->itemState&ODS_FOCUS)DrawFocusRect(d->hDC,&d->rcItem);}return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlID==MEETING_LIST){
            auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lp);HBRUSH brush=CreateSolidBrush((d->itemState&ODS_SELECTED)?ACCENT_DARK:CARD);FillRect(d->hDC,&d->rcItem,brush);DeleteObject(brush);
            if(!Blocked()&&d->itemID<meetingRows.size()){const auto& segment=meetingNotebook.segments[meetingRows[d->itemID]];RECT label=d->rcItem;label.left+=S(8);label.right-=S(8);label.top+=S(4);label.bottom=label.top+S(22);
                std::wstring meta=segment.start>=0?MeetingClock(segment.start):T(L"Chưa có mốc giờ",L"Untimed");if(!segment.speaker.empty())meta+=L" · "+segment.speaker;
                if(segment.action)meta+=T(L" · Việc cần làm",L" · Action");if(segment.decision)meta+=T(L" · Quyết định",L" · Decision");
                DrawTextAt(d->hDC,meta,label,MUTED,metaFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                label.top+=S(24);label.bottom+=S(24);DrawTextAt(d->hDC,segment.text,label,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            }return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlID==PDF_PAGES){
            auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lp);const int n=PageFromRow(static_cast<int>(d->itemID));
            HBRUSH brush=CreateSolidBrush((d->itemState&ODS_SELECTED)?ACCENT_DARK:CARD);FillRect(d->hDC,&d->rcItem,brush);DeleteObject(brush);
            if(!Blocked()&&IsPdf()&&n>=0&&n<pdfViewer.PageCount()){
                RECT image=d->rcItem;image.left+=S(8);image.right-=S(8);image.top+=S(6);image.bottom-=S(24);
                pdfViewer.DrawThumbnail(n,d->hDC,image);RECT caption=d->rcItem;caption.top=caption.bottom-S(22);
                DrawTextAt(d->hDC,std::to_wstring(n+1),caption,TEXT,metaFont,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            }return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlID==QUICK_LIST){
            auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lp);const bool selected=d->itemState&ODS_SELECTED;
            HBRUSH brush=CreateSolidBrush(selected?ACCENT_DARK:CARD);FillRect(d->hDC,&d->rcItem,brush);DeleteObject(brush);
            if(!Blocked()&&d->itemID<quickEntries.size()){const auto& e=quickEntries[d->itemID];RECT icon=d->rcItem;icon.right=icon.left+S(32);
                DrawCodicon(d->hDC,e.kind==0?0xeaf0:e.kind==1?0xeb01:e.kind==2?0xeaf7:0xea6d,icon,MUTED,S(16));
                RECT top=d->rcItem;top.left+=S(36);top.right-=S(8);top.top+=S(5);top.bottom=top.top+S(20);
                DrawTextAt(d->hDC,e.title,top,TEXT,uiFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
                RECT sub=top;sub.top+=S(21);sub.bottom+=S(21);DrawTextAt(d->hDC,e.detail,sub,MUTED,metaFont,DT_LEFT|DT_SINGLELINE|DT_PATH_ELLIPSIS);
                if(d->itemState&ODS_FOCUS)DrawFocusRect(d->hDC,&d->rcItem);}
            return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlType==ODT_COMBOBOX) {
            auto draw=(DRAWITEMSTRUCT*)lp;bool selected=draw->itemState&ODS_SELECTED;
            HBRUSH brush=CreateSolidBrush(selected?ACCENT_DARK:ELEVATED);FillRect(draw->hDC,&draw->rcItem,brush);DeleteObject(brush);
            if(draw->itemID!=(UINT)-1) {
                wchar_t text[512]{};int length=(int)SendMessageW(draw->hwndItem,CB_GETLBTEXTLEN,draw->itemID,0);
                if(length>=0 && length<512)SendMessageW(draw->hwndItem,CB_GETLBTEXT,draw->itemID,(LPARAM)text);
                RECT label=draw->rcItem;label.left+=S(10);label.right-=S(10);DrawTextAt(draw->hDC,text,label,TEXT,uiFont);
            }
            return TRUE;
        }
        if(((DRAWITEMSTRUCT*)lp)->CtlType==ODT_MENU) {
            auto draw=(DRAWITEMSTRUCT*)lp;bool selected=draw->itemState&ODS_SELECTED;
            HBRUSH brush=CreateSolidBrush(selected?HOVER:CARD);FillRect(draw->hDC,&draw->rcItem,brush);DeleteObject(brush);
            RECT text=draw->rcItem;text.left+=S(12);text.right-=S(12);
            DrawTextAt(draw->hDC,(LPCWSTR)draw->itemData,text,draw->itemState&ODS_DISABLED?DISABLED:TEXT,uiFont);
            return TRUE;
        }
        DrawButton((DRAWITEMSTRUCT *)lp);
        return TRUE;
    case VerifyPrivacyMessage:VerifyPrivacy();return 0;
    case WM_APP+14:
        if(mirror && !qa)mirror->Tick();
        if(Blocked()) {
            documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);
            if(filePicker){ShowWindow(filePicker,SW_HIDE);PostMessageW(filePicker,WM_COMMAND,IDCANCEL,0);}
            if(renderedSafe)Layout();
            return 0;
        }
        return 1;
    case WM_APP+15:
        // Read-only diagnostics expose numeric state only after the common gate.
        if(Blocked())return 0;
        switch(wp) {
        case 1:return (LRESULT)documents.Count();
        case 2:return (LRESULT)documents.Active().id;
        case 3:return (LRESULT)documents.Active().type;
        case 4:return IsCode()?codeViewer.GetState().zoom:
            documents.Active().type==DocumentType::Pdf?pdfViewer.GetState().zoom:
            documents.Active().type==DocumentType::Image?imageZoom:fontPoints*100/24;
        case 5:return pdfViewer.GetState().page+1;
        case 6:return pdfViewer.PageCount();
        case 7:return documentBar.Offset();
        case 8:return 32;
        case 9:return (LRESULT)projectTree.NodeCount();
        case 10:return browser.State();
        case 11:return browser.BrowserProcessId();
        case 12:return browser.Verified()?1:0;
        case 13:return browser.Loaded()?1:0;
        case 14:return browser.ErrorCode();
        case 15:return browser.Suspended()?1:0;
        case 16:return (activityVisible?1:0)|(tabsVisible?2:0)|(toolbarVisible?4:0)|(statusVisible?8:0)|(treeVisible?16:0);
        case 17:return explorerWidth;
        case 18:return splitterDragging&&GetCapture()==h;
        case 19:return settingsOffset;
        case 20:return settingsMaximum;
        case 21:return page==Page::Settings;
        case 22:return !sizeError.empty();
        case 23:return running;
        case 24:return browser.ZoomPercent();
        case 25:return mirror&&mirror->Running();
        case 26:return resourceMode;
        case 27:return mirror?mirror->TargetFps():60;
        case 28:return mirrorTimerInterval;
        case 29:for(const auto& monitor:monitors)if(monitor.primary)return monitor.displayNumber;return 0;
        case 30:return monitors.size();
        case 31:case 32:case 33: {
            SCROLLBARINFO info{};info.cbSize=sizeof(info);
            if(!GetScrollBarInfo(settingsScroll,OBJID_CLIENT,&info))return 0;
            return wp==31?info.xyThumbBottom-info.xyThumbTop:wp==32?info.xyThumbTop:info.dxyLineButton;
        }
        case 34:return browser.Tabs().size();
        case 35:return browser.ActiveTabId();
        case 36:return browser.BackgroundSuspendedCount();
        case 37:return browser.PendingTabCount();
        case 38:return browser.ControllerCount();
        case 39:return QUIETSHARE_VERSION_NUMBER;
            case 40:return settingsCategory;
        case 41:return preferences.opacityPercent;
        case 42:return preferences.textWeight;
        case 43:return capturingShortcut+1;
        case 44:return !preferenceError.empty();
            case 64:return documentBar.Count();
        case 66:return presentationSets.items.size();
        case 67:return mirror&&mirror->PreviewHasFrame();
        case 68:return page==Page::Presentation;
        case 69:return page==Page::Quick||page==Page::Sets;
        case 70:return previewEnabled;
        case 71:return mirror?mirror->PreviewSurfaceBytes():0;
        case 72:return pdfViewer.ThumbnailCachedBytes();
        case 73:return readingTools.pagesVisible;
        case 74:return readingTools.cuesVisible;
        case 75:return selectedCue;
        case 76:return meetingNotebook.segments.size();
        case 77:return notebookSelection;
        case 78:return speechReady;
        case 79:return page==Page::Meeting;
        case 80:return page==Page::Settings&&settingsWide;
        case 81:{unsigned count=0;for(const auto& p:workspaceProfiles.slots)if(p.saved)++count;return count;}
        case 82:return selectedProfile;
        case 83:return page==Page::Diagnostics;
        case 84:return settingsAdvanced;
        case 85:return browserUiLayouts;
        case 86:return browser.DormantCount();
        case 87:return pdfViewer.VisiblePageCount();
        case 88:return pdfViewer.GetState().panY;
        case 89:return static_cast<LRESULT>(pdfViewer.CachedBytes());
        case 90:return browserTitleRefreshes;
        case 65:{DWORD affinity=0;return GetWindowDisplayAffinity(window,&affinity)&&affinity==0x11;}
            case 60:return preferences.iconSize;
            case 61:return preferences.browserMuted;
            case 62:return preferences.browserAllowCamera;
            case 63:return preferences.browserAllowMicrophone;
        default:if(wp>=45&&wp<45+PreferenceCommandCount){const auto key=preferences.shortcuts[wp-45];return key.key|(key.modifiers<<8);}
        }
        return 0;
    case WM_APP+16:
        if(!Blocked()){if(IsPdf()){SyncCueToPage();if(readingTools.pagesVisible||readingTools.cuesVisible)RefreshReadingTools();}UpdateButtons();InvalidateRect(h,nullptr,FALSE);}
        return 0;
    case WM_APP+30:
        return MatchShortcut(preferences.Key(PreferenceCommand::Mask),(UINT)wp,ShortcutModifiers())&&!globalHotkeys.Registered(PreferenceCommand::Mask);
    case WM_APP+31:Layout();return 0;
    case DocumentActivateMessage:ActivateDocument((DocumentId)wp);return 0;
    case DocumentCloseMessage:CloseDocument((DocumentId)wp);return 0;
    case BrowserTabActivateMessage:
        if(page==Page::Browser&&!Blocked()){browser.ActivateTab((unsigned)wp);Layout();}
        return 0;
    case BrowserTabCloseMessage:
        if(page==Page::Browser&&!Blocked()){browser.CloseTab((unsigned)wp);Layout();}
        return 0;
    case WM_NOTIFY: {
        auto notification = (NMHDR *)lp;
        if(notification->hwndFrom==projectTree.Handle() && notification->code==NM_CUSTOMDRAW) {
            auto draw=reinterpret_cast<NMTVCUSTOMDRAW*>(lp);
            if(draw->nmcd.dwDrawStage==CDDS_PREPAINT)return CDRF_NOTIFYITEMDRAW;
            if(draw->nmcd.dwDrawStage==CDDS_ITEMPREPAINT) {
                draw->clrText=TEXT;draw->clrTextBk=(draw->nmcd.uItemState&CDIS_SELECTED)?ACCENT_DARK:CARD;
                return CDRF_NEWFONT;
            }
        }
        if(notification->hwndFrom==codeViewer.Window() && notification->code==2018 && !Blocked())UpdateButtons();
        std::wstring projectFile;
        if(!Blocked() && projectTree.HandleNotify(notification,projectFile,importError)) {
            if(!projectFile.empty())OpenContentPath(projectFile);return 0;
        }
        break;
    }
    case WM_CTLCOLORBTN:
        SetBkColor((HDC)wp,BG);SetTextColor((HDC)wp,TEXT);return (LRESULT)bgBrush;
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORSTATIC:
        if(GetDlgCtrlID((HWND)lp)==SHARE_HINT||GetDlgCtrlID((HWND)lp)==PROJECTION_STATUS||GetDlgCtrlID((HWND)lp)==WORKSPACE_STATUS||GetDlgCtrlID((HWND)lp)==QUICK_LABEL||GetDlgCtrlID((HWND)lp)==SET_LABEL||GetDlgCtrlID((HWND)lp)==MEETING_STATUS||GetDlgCtrlID((HWND)lp)==SPEAKER_LABEL||GetDlgCtrlID((HWND)lp)==TIME_LABEL){SetBkColor((HDC)wp,BG);SetTextColor((HDC)wp,MUTED);return (LRESULT)bgBrush;}
        if((HWND)lp==homeVersion||GetDlgCtrlID((HWND)lp)==SOFTWARE_UPDATE_STATUS){SetBkColor((HDC)wp,page==Page::Home?HOME_BG:BG);SetTextColor((HDC)wp,MUTED);return (LRESULT)bgBrush;}
        if((HWND)lp==sizeInput||(HWND)lp==opacityInput||(HWND)lp==iconSizeInput){
            SetBkColor((HDC)wp,ELEVATED);SetTextColor((HDC)wp,TEXT);return (LRESULT)numberBrush;
        }
        SetBkColor((HDC)wp, CARD);
        SetTextColor((HDC)wp, TEXT);
        return (LRESULT)cardBrush;
    case WM_DROPFILES: {
        HDROP drop=(HDROP)wp;UINT count=DragQueryFileW(drop,0xFFFFFFFF,nullptr,0);
        if(!Blocked())for(UINT i=0;i<std::min<UINT>(count,31);i++) {
            UINT length=DragQueryFileW(drop,i,nullptr,0);std::vector<wchar_t> path(length+1);
            DragQueryFileW(drop,i,path.data(),length+1);OpenContentPath(path.data());
        }
        if(count>31)importError=T(L"Tối đa 31 file mỗi lần.",L"Up to 31 files per drop.");
        DragFinish(drop);Layout();return 0;
    }
    case WM_COMMAND:
        if(LOWORD(wp)==SHARE_LIST&&HIWORD(wp)==LBN_SELCHANGE&&page==Page::ShareSources){if(!confirmingSource){shareHint.clear();UpdateSharePicker();}return 0;}
        if(LOWORD(wp)==DEST_MONITOR&&HIWORD(wp)==CBN_SELCHANGE&&page==Page::ShareSources){
            if(!confirmingSource&&sourceCategory==SHARE_DISPLAY)FillShareSources();
            return 0;
        }
        if(LOWORD(wp)==MEETING_LIST&&HIWORD(wp)==LBN_DBLCLK&&!Blocked()){meetingView=1;Layout();SetFocus(meetingEditor);return 0;}
        if(LOWORD(wp)==MEETING_SEARCH&&HIWORD(wp)==EN_CHANGE){FillMeetingList();return 0;}
        if(LOWORD(wp)==MEETING_LIST&&HIWORD(wp)==LBN_SELCHANGE){if(!Blocked()){const auto row=SendMessageW(meetingList,LB_GETCURSEL,0,0);if(row>=0&&static_cast<size_t>(row)<meetingRows.size())SelectMeeting(static_cast<int>(meetingRows[row]));}return 0;}
        if((LOWORD(wp)==MEETING_EDITOR||LOWORD(wp)==MEETING_SPEAKER||LOWORD(wp)==MEETING_BEGIN||LOWORD(wp)==MEETING_END)&&HIWORD(wp)==EN_CHANGE&&!updatingNotebook&&notebookSelection>=0&&!notebookUnavailable&&!Blocked()){notebookDirty=true;SetTimer(h,8,1000,nullptr);return 0;}
        if(LOWORD(wp)==PDF_PAGES&&HIWORD(wp)==LBN_SELCHANGE){if(!Blocked()&&IsPdf()){pdfViewer.GoToPage(PageFromRow(static_cast<int>(SendMessageW(pdfPages,LB_GETCURSEL,0,0))));SyncCueToPage();RefreshReadingTools();}return 0;}
        if(LOWORD(wp)==CUE_LIST&&HIWORD(wp)==LBN_SELCHANGE&&!updatingCues){if(!Blocked()&&IsPdf()){
            const int n=static_cast<int>(SendMessageW(cueList,LB_GETCURSEL,0,0));if(n>=0&&n<static_cast<int>(scriptSections.size())){selectedCue=n;
                if(readingTools.sync){const int linked=readingTools.LinkedPage(documents.Active().canonicalPath,scriptSections[n]);if(linked>=0){lastCuePage=linked;lastCuePath=documents.Active().canonicalPath;pdfViewer.GoToPage(linked);}}RefreshReadingTools();}}return 0;}
        if(LOWORD(wp)==QUICK_INPUT&&HIWORD(wp)==EN_CHANGE){RefreshQuick();return 0;}
        if(LOWORD(wp)==QUICK_LIST&&HIWORD(wp)==LBN_SELCHANGE){UpdateQuickActions();return 0;}
        if(LOWORD(wp)==QUICK_LIST&&HIWORD(wp)==LBN_DBLCLK){OpenQuickSelection();return 0;}
        if(LOWORD(wp)==WEB_ADDRESS&&HIWORD(wp)==EN_CHANGE){if(!updatingWebAddress)webAddressEdited=true;return 0;}
        if(LOWORD(wp)==SIZE_INPUT&&HIWORD(wp)==EN_CHANGE&&!updatingSize){sizeError.clear();InvalidateRect(h,nullptr,FALSE);return 0;}
        if(LOWORD(wp)==SIZE_INPUT&&HIWORD(wp)==EN_KILLFOCUS){CommitSizeInput();return 0;}
        if(LOWORD(wp)==OPACITY_INPUT&&HIWORD(wp)==EN_KILLFOCUS){CommitOpacity();return 0;}
        if(LOWORD(wp)==OPACITY_INPUT&&HIWORD(wp)==EN_CHANGE){if(!updatingOpacity){preferenceError.clear();InvalidateRect(h,nullptr,FALSE);}return 0;}
        if(LOWORD(wp)==ICON_SIZE_INPUT&&HIWORD(wp)==EN_KILLFOCUS){CommitIconSize();return 0;}
        if(LOWORD(wp)==ICON_SIZE_INPUT&&HIWORD(wp)==EN_CHANGE){if(!updatingIconSize){preferenceError.clear();InvalidateRect(h,nullptr,FALSE);}return 0;}
        if((LOWORD(wp)==SOURCE_MONITOR || LOWORD(wp)==DEST_MONITOR) && HIWORD(wp)==CBN_SELCHANGE) {
            documentHost.Hide();if(mirror)mirror->Invalidate();Layout();return 0;
        }
        if(LOWORD(wp)==FIND_INPUT && HIWORD(wp)==EN_CHANGE){findMessage.clear();return 0;}
        if(LOWORD(wp)==EDITOR&&HIWORD(wp)==EN_CHANGE&&!loading&&viewingFile&&!Blocked()&&preferences.allowFileEditing){
            documents.Active().dirty=true;return 0;
        }
        if (LOWORD(wp) == EDITOR && HIWORD(wp) == EN_CHANGE && !loading && !viewingFile)
        {
            dirty = true;cuesDirty=true;scriptDraft=TextOf(editor);documents.Get(0)->content.text=scriptDraft;
            SetTimer(h, SAVE_TIMER, 900, nullptr);
            InvalidateRect(h, nullptr, FALSE);
        }
        if (HIWORD(wp) != BN_CLICKED)
            return 0;
        if(LOWORD(wp)>=1000&&LOWORD(wp)<=1000+CustomThemeId) {
            auto candidate=preferences;candidate.themeId=LOWORD(wp)-1000;StorePreferences(candidate);Layout();return 0;
        }
        if(SettingsCategoryIndex(LOWORD(wp))>=0) {
            capturingShortcut=-1;preferenceError.clear();settingsCategory=SettingsCategoryIndex(LOWORD(wp));
            Pause();focusMode=false;page=Page::Settings;
            settingsOffset=0;settingsWheelRemainder=0;Layout();return 0;
        }
        if(LOWORD(wp)>=SHORTCUT_FIRST&&LOWORD(wp)<SHORTCUT_FIRST+PreferenceCommandCount) {
            capturingShortcut=LOWORD(wp)-SHORTCUT_FIRST;preferenceError.clear();SetFocus(GetDlgItem(h,LOWORD(wp)));UpdateButtons();return 0;
        }
        if(LOWORD(wp)>=RECENT_FIRST&&LOWORD(wp)<RECENT_FIRST+18){
            if(Blocked())return 0;
            const size_t index=recentOffset+(LOWORD(wp)-RECENT_FIRST)/3;const int part=(LOWORD(wp)-RECENT_FIRST)%3;
            if(index>=recentWorkspace.entries.size())return 0;
            const auto entry=recentWorkspace.entries[index];
            if(part==1){recentWorkspace.entries[index].pinned=!entry.pinned;recentWorkspace.Sort();PersistRecent();}
            else if(part==2){recentWorkspace.entries.erase(recentWorkspace.entries.begin()+index);PersistRecent();}
            else if(entry.folder){std::wstring canonical;if(CanonicalLocalPath(entry.path,true,canonical,importError)&&projectTree.OpenFolder(canonical,importError)){
                recentWorkspace.Touch(canonical,true);PersistRecent();treeVisible=true;page=Page::Content;focusMode=false;
            }}else OpenContentPath(entry.path);
            Layout();return 0;
        }
        switch (LOWORD(wp))
        {
        case SOFTWARE_UPDATE:{
            const auto state=softwareUpdater.Snapshot();
            if(state.state==UpdateState::Available)softwareUpdater.Download(h,UpdateChangedMessage);
            else if(state.state==UpdateState::Ready){
                if(meetingRecorder.Running()||meetingTranscriber.Running()||speechInstaller.Running()){
                    MessageBoxW(h,T(L"Hãy dừng ghi âm và chờ xử lý xong trước khi cài bản cập nhật.",
                        L"Stop recording and wait for processing to finish before installing the update."),L"QuietShare",MB_OK|MB_ICONINFORMATION);break;
                }
                installUpdateOnClose=true;SendMessageW(h,WM_CLOSE,0,0);
            }else if(state.state!=UpdateState::Checking&&state.state!=UpdateState::Downloading)
                softwareUpdater.Check(h,UpdateChangedMessage);
            if(IsWindow(h)){RefreshSoftwareUpdate();Layout();}return 0;
        }
        case PROFILE_SELECT:{RECT anchor{};GetWindowRect(GetDlgItem(window,PROFILE_SELECT),&anchor);ToolMenu menu;std::vector<ToolMenuItem> entries;
            for(int i=0;i<3;++i)entries.push_back({i+1,ProfileName(i),true,0xeb51,selectedProfile==i});
            const int chosen=menu.Show(window,anchor,dpi,uiFont,std::move(entries));if(chosen){selectedProfile=chosen-1;preferenceError.clear();Layout();}break;}
        case PROFILE_SAVE:SaveWorkspaceProfile();break;
        case PROFILE_APPLY:ApplyWorkspaceProfile();break;
        case SETTINGS_CATEGORY:{RECT anchor{};GetWindowRect(GetDlgItem(window,SETTINGS_CATEGORY),&anchor);ToolMenu menu;std::vector<ToolMenuItem> entries;
            for(int i:SettingsCategoryOrder)entries.push_back({SettingsCategoryIds[i],T(SettingsCategoryVi[i],SettingsCategoryEn[i]),true,0xeb51,settingsCategory==i});
            const int selected=menu.Show(window,anchor,dpi,uiFont,std::move(entries));if(selected)SendMessageW(window,WM_COMMAND,selected,0);break;}
        case SETTINGS_ADVANCED:settingsAdvanced=!settingsAdvanced;Layout();EnsureSettingsVisible(GetDlgItem(window,SETTINGS_ADVANCED));break;
        case THEME_DARK:case THEME_LIGHT:{auto candidate=preferences;candidate.themeId=LOWORD(wp)==THEME_DARK?0:1;StorePreferences(candidate);Layout();break;}
        case DIAGNOSTICS_OPEN:case BROWSER_DIAGNOSTICS:OpenDiagnostics();break;
        case DIAGNOSTICS_COPY:CopyDiagnosticReport();break;
        case DIAGNOSTICS_EXPORT:ExportDiagnosticHistory();break;
        case DIAGNOSTICS_FOLDER:ChooseDiagnosticFolder();break;
        case BROWSER_SLEEP:SleepBrowserBackground();break;
        case DIAGNOSTICS_BACK:page=diagnosticReturn;Layout();break;
        case BROWSER_RETRY:if(!Blocked()){browser.Reload(true);Layout();}break;
        case QUICK_SWITCH:OpenQuick();break;
        case SET_LIBRARY:OpenQuick(true);break;
        case QUICK_OPEN:OpenQuickSelection();break;
        case QUICK_BACK:page=quickReturn;Layout();if(page==Page::Content)SetFocus(ContentWindow());break;
        case SET_SAVE:SavePresentationSet();break;
        case SET_DELETE:{
            if(Blocked())break;const auto n=SendMessageW(quickList,LB_GETCURSEL,0,0);
            if(n<0||static_cast<size_t>(n)>=quickEntries.size()||quickEntries[n].kind!=2)break;
            const auto index=static_cast<size_t>(quickEntries[n].id);RECT anchor{};GetWindowRect(GetDlgItem(window,SET_DELETE),&anchor);ToolMenu menu;
            if(menu.Show(window,anchor,dpi,uiFont,{{1,T(L"Xóa bộ đã chọn (giữ file gốc)",L"Delete selected set (keep original files)"),true,0xea76},
                {0,T(L"Hủy",L"Cancel"),true,0xea76}})!=1||Blocked())break;
            auto next=presentationSets;next.items.erase(next.items.begin()+index);
            if(next.Save(dataDir)){presentationSets=std::move(next);workspaceNotice=T(L"Đã xóa bộ, giữ nguyên file gốc.",L"Set deleted. Original files are unchanged.");RefreshQuick();}
            else workspaceNotice=T(L"QS-W005 - Không cập nhật được thư viện. Kiểm tra quyền ghi.",L"QS-W005 - Cannot update the library. Check write access.");Layout();break;
        }
        case REFRESH_DISPLAYS:if(mirror)mirror->HandleDisplayChange();topologyKnown=TryGetDisplayCloned(cloned);UpdateMonitors();Layout();break;
        case PREVIEW_TOGGLE:{
            if(recoveryVisible&&page==Page::Presentation){recoveryVisible=false;previewEnabled=true;}else previewEnabled=!previewEnabled;
            if(!PersistPreviewChoice())
                preferenceError=T(L"QS-W008 - Chưa lưu được lựa chọn xem trước. Chỉ áp dụng phiên này.",L"QS-W008 - Preview preference was not saved. Applied to this session.");
            else preferenceError.clear();
            Layout();break;}

        case PROJECTION_HELP:recoveryVisible=!recoveryVisible;Layout();break;
        case PDF_TOOLS:case PDF_PAGES:case PDF_PAGE:case PDF_GOTO:case PDF_BOOKMARK:case PDF_BOOKMARKS:
        case CUE_TOGGLE:case CUE_SYNC:case CUE_PREV:case CUE_NEXT:case CUE_LINK:case CUE_SMALLER:case CUE_LARGER:ReadingAction(LOWORD(wp));break;
        case MEETING_VIEW_LIST:case MEETING_VIEW_EDIT:case MEETING_VIEW_META:if(CommitMeeting()){meetingView=LOWORD(wp)-MEETING_VIEW_LIST;Layout();}break;
        case NAV_MEETING:case MEETING_SAVE:case MEETING_DECISION:case MEETING_ACTION:case MEETING_EXPORT:case MEETING_CHECK:case SPEECH_SETUP:case SPEECH_MODEL:
        case MEETING_ADD:case MEETING_DELETE:case MEETING_CANCEL:case MEETING_FILTER:MeetingAction(LOWORD(wp));break;
        case SAVE_FILE:if(page==Page::Meeting)SaveMeeting();else SaveFile();break;
        case THEME_TOGGLE:{auto candidate=preferences;candidate.themeId=theme.dark?1:0;StorePreferences(candidate);Layout();break;}
        case RECENT_CLEAR:if(!Blocked()){recentWorkspace.entries.clear();recentOffset=0;PersistRecent();Layout();}break;
        case RECENT_NEXT:if(!Blocked()){recentOffset+=recentRows;Layout();}break;
        case RECENT_PREV:if(!Blocked()){recentOffset=recentOffset>=static_cast<size_t>(recentRows)?recentOffset-recentRows:0;Layout();}break;
        case REMEMBER_SIZE:{auto candidate=preferences;candidate.rememberWindowSize=!candidate.rememberWindowSize;StorePreferences(candidate);Layout();break;}
        case ALLOW_EDIT:{if(!SaveActiveState())break;auto candidate=preferences;candidate.allowFileEditing=!candidate.allowFileEditing;
            StorePreferences(candidate);if(viewingFile)reading=!preferences.allowFileEditing;
            SendMessageW(editor,EM_SETREADONLY,viewingFile?!preferences.allowFileEditing:reading,0);
            codeViewer.SetEditable(preferences.allowFileEditing);Layout();break;}

        case TRANSCRIPTION_LANGUAGE:{
            std::vector<ToolMenuItem> entries{{TRANSCRIPTION_VI,T(L"Tiếng Việt",L"Vietnamese"),true,0xeb51,preferences.transcriptionLanguage==0},
                {TRANSCRIPTION_EN,T(L"Tiếng Anh",L"English"),true,0xeb51,preferences.transcriptionLanguage==1}};
            RECT anchor{};GetWindowRect(GetDlgItem(window,TRANSCRIPTION_LANGUAGE),&anchor);ToolMenu menu;
            const int chosen=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
            if(chosen==TRANSCRIPTION_VI||chosen==TRANSCRIPTION_EN){auto candidate=preferences;candidate.transcriptionLanguage=chosen==TRANSCRIPTION_EN?1:0;StorePreferences(candidate);Layout();}
            break;
        }
        case SCRIPT_TAB_LABELS:case BROWSER_TAB_LABELS:{auto candidate=preferences;
            if(LOWORD(wp)==SCRIPT_TAB_LABELS)candidate.numberedDocumentTabs=!candidate.numberedDocumentTabs;
            else candidate.numberedBrowserTabs=!candidate.numberedBrowserTabs;
            StorePreferences(candidate);Layout();break;}

        case MEETING_TRANSCRIBE:
            meetingSettings.transcriptionEnabled=!meetingSettings.transcriptionEnabled;
            if(!meetingSettings.transcriptionEnabled&&meetingTranscriber.Running())meetingTranscriber.Stop();
            if(!SaveMeetingSettings(dataDir,meetingSettings))
                importError=T(L"Không lưu được thiết lập chép lời.",L"The transcription setting could not be saved.");
            else importError.clear();
            Layout();break;
        case MEETING_PROVIDER:{
            std::vector<ToolMenuItem> entries{{PROVIDER_LOCAL,T(L"Âm thanh máy / nhận dạng cục bộ",L"System audio / local recognition"),true,0xeba7,meetingSettings.provider==MeetingProvider::Generic},
                {PROVIDER_TEAMS,L"Microsoft Teams",true,0xeb51,meetingSettings.provider==MeetingProvider::Teams},
                {PROVIDER_ZOOM,L"Zoom",true,0xeb51,meetingSettings.provider==MeetingProvider::Zoom},
                {PROVIDER_MEET,L"Google Meet",true,0xeb51,meetingSettings.provider==MeetingProvider::GoogleMeet}};
            RECT anchor{};GetWindowRect(GetDlgItem(window,MEETING_PROVIDER),&anchor);ToolMenu menu;
            const int chosen=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
            MeetingProvider provider=meetingSettings.provider;
            if(chosen==PROVIDER_LOCAL)provider=MeetingProvider::Generic;
            else if(chosen==PROVIDER_TEAMS)provider=MeetingProvider::Teams;
            else if(chosen==PROVIDER_ZOOM)provider=MeetingProvider::Zoom;
            else if(chosen==PROVIDER_MEET)provider=MeetingProvider::GoogleMeet;
            if(chosen>=PROVIDER_LOCAL&&chosen<=PROVIDER_MEET){meetingSettings.provider=provider;SaveMeetingSettings(dataDir,meetingSettings);Layout();}
            break;
        }
        case MEETING_OUTPUT:{
            std::vector<ToolMenuItem> entries{{OUTPUT_WAV,T(L"Giữ WAV và transcript",L"Keep WAV and transcript"),true,0xeba7,meetingSettings.exportMode==MeetingExportMode::WavAndTranscript},
                {OUTPUT_TRANSCRIPT,T(L"Chỉ giữ nội dung cuộc họp",L"Keep transcript only"),true,0xeb51,meetingSettings.exportMode==MeetingExportMode::TranscriptOnly}};
            RECT anchor{};GetWindowRect(GetDlgItem(window,MEETING_OUTPUT),&anchor);ToolMenu menu;
            const int chosen=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
            if(chosen==OUTPUT_WAV||chosen==OUTPUT_TRANSCRIPT){meetingSettings.exportMode=chosen==OUTPUT_TRANSCRIPT?MeetingExportMode::TranscriptOnly:MeetingExportMode::WavAndTranscript;SaveMeetingSettings(dataDir,meetingSettings);Layout();}
            break;
        }
        case MEETING_DIRECTORY:ChooseMeetingDirectory();break;
        case MEETING_IMPORT:ImportMeetingFile();break;
        case CUSTOM_BACKGROUND:case CUSTOM_PANEL:case CUSTOM_TEXT:case CUSTOM_ACCENT:ChooseCustomColor(LOWORD(wp));break;
        case CUSTOM_RESET:
            customThemeColors=CustomThemeColors{};SaveCustomTheme(dataDir,customThemeColors);
            {auto candidate=preferences;candidate.themeId=CustomThemeId;StorePreferences(candidate);}Layout();break;

        case THEME_SELECT:{
            std::vector<ToolMenuItem> entries;
            for(int i=0;i<static_cast<int>(Themes.size());++i)
                entries.push_back({1000+i,ThemeName(i,english),true,0,preferences.themeId==i});
            entries.push_back({1000+CustomThemeId,ThemeName(CustomThemeId,english),true,0,preferences.themeId==CustomThemeId});
            RECT anchor{};GetWindowRect(GetDlgItem(window,THEME_SELECT),&anchor);
            ToolMenu menu;int chosen=menu.Show(window,anchor,dpi,uiFont,std::move(entries));
            if(chosen>=1000&&chosen<=1000+CustomThemeId) {
                SendMessageW(window,WM_COMMAND,chosen,0);
            }
            break;
        }
        case TEXT_WEIGHT:{auto candidate=preferences;candidate.textWeight=candidate.textWeight==400?600:candidate.textWeight==600?700:400;StorePreferences(candidate);Layout();break;}
        case RESET_PREFERENCES:{auto candidate=preferences;if(settingsCategory==4)candidate.shortcuts=DefaultPreferences().shortcuts;else{candidate.opacityPercent=100;candidate.textWeight=400;candidate.iconSize=16;candidate.themeId=0;}StorePreferences(candidate);Layout();break;}
        case OPACITY_LESS:case OPACITY_MORE:{auto candidate=preferences;candidate.opacityPercent=std::clamp(candidate.opacityPercent+(LOWORD(wp)==OPACITY_MORE?1:-1),40,100);StorePreferences(candidate);Layout();break;}
        case ICON_SMALLER:case ICON_LARGER:{auto candidate=preferences;candidate.iconSize=std::clamp(candidate.iconSize+(LOWORD(wp)==ICON_LARGER?1:-1),12,24);StorePreferences(candidate);Layout();break;}
        case WEB_AUDIO:case BROWSER_MUTED:case BROWSER_CAMERA:case BROWSER_MICROPHONE:{auto candidate=preferences;
            if(LOWORD(wp)==WEB_AUDIO||LOWORD(wp)==BROWSER_MUTED)candidate.browserMuted=!candidate.browserMuted;
            else if(LOWORD(wp)==BROWSER_CAMERA)candidate.browserAllowCamera=!candidate.browserAllowCamera;
            else candidate.browserAllowMicrophone=!candidate.browserAllowMicrophone;
            StorePreferences(candidate);Layout();break;}
        case MEETING_RECORD:
            if(meetingTranscriber.Running())break;
            if(meetingRecorder.Running()) {
                meetingRecorder.Stop();
                KillTimer(h,MEETING_TIMER);
                transcriptionHandled=false;transcriptionNotice.clear();
                meetingRecordingPath=meetingRecorder.OutputPath();
                if(meetingRecorder.BytesWritten()>0&&meetingSettings.transcriptionEnabled&&meetingTranscriber.Start(meetingRecordingPath,
                        preferences.transcriptionLanguage==1?TranscriptionLanguage::English:TranscriptionLanguage::Vietnamese,dataDir,meetingSettings.speechModel))
                    SetTimer(h,MEETING_TIMER,500,nullptr);
                else if(meetingRecorder.BytesWritten()>0&&meetingSettings.transcriptionEnabled)
                    transcriptionNotice=meetingTranscriber.Status(english);
                else if(meetingRecorder.BytesWritten()>0)
                    transcriptionNotice=T(L"Đã lưu WAV cuộc họp · chép lời đang tắt",L"Meeting WAV saved · transcription is off");
                else if(meetingRecorder.ErrorCode()!=0)
                    transcriptionNotice=meetingRecorder.Status(english);
            } else {
                MeetingPreflight();
                if(meetingSettings.transcriptionEnabled&&(!speechReady&&!windowsSpeechReady)){transcriptionNotice=T(L"QS-R004 - Chọn Cài Whisper, hoặc tắt chép lời để chỉ ghi WAV.",L"QS-R004 - Install Whisper, or disable transcription to record WAV only.");OpenMeeting();break;}
                if(meetingSettings.transcriptionEnabled&&notebookUnavailable){OpenMeeting();break;}
                if(!SaveMeeting())break;
                if(meetingRecorder.Start(dataDir,meetingSettings.outputDirectory)) {
                transcriptionHandled=false;transcriptionNotice.clear();
                SetTimer(h,MEETING_TIMER,500,nullptr);
                }
            }
            UpdateMeetingReadout();Layout();break;
        case NAV_BROWSER:Pause();focusMode=false;page=Page::Browser;Layout();break;
        case BROWSER_TOGGLE:
            if(browser.Enabled())browser.Disable();
            else if(!Blocked()&&!qa){focusMode=false;browser.Enable(h,dataDir+L"\\WebProfile",TextOf(webAddress));}
            Layout();break;
        case WEB_GO:if(!Blocked()){const auto target=TextOf(webAddress);webAddressEdited=false;browser.Navigate(target);browser.Focus();}break;
        case WEB_MENU: {
            std::vector<ToolMenuItem> entries{{WEB_NEW_TAB,T(L"Tab mới   Ctrl+T",L"New tab   Ctrl+T"),browser.CanNewTab(),0xea60},
                {SHARE_CURRENT_TAB,T(L"Chia sẻ tab này…",L"Share this tab…"),browser.Ready(),0xea7a},
                {BROWSER_RETRY,T(L"Khôi phục tab (ô nhập có thể mất)",L"Recover tab (unsent input may be lost)"),(browser.Ready()||browser.CanRetry())&&!browser.PendingTabCount(),0xeade},
                {BROWSER_SLEEP,T(L"Giải phóng RAM tab nền",L"Release background tab RAM"),browser.Tabs().size()>1&&!browser.PendingTabCount(),0xeb2c},
                {BROWSER_MUTED,T(preferences.browserMuted?L"Bật âm thanh":L"Tắt âm thanh",
                    preferences.browserMuted?L"Unmute audio":L"Mute audio"),true,
                    static_cast<wchar_t>(preferences.browserMuted?0xeb75:0xeb24),preferences.browserMuted},
                {BROWSER_DIAGNOSTICS,T(L"Chẩn đoán trình duyệt",L"Browser diagnostics"),true,0xea6d},
                {SETTINGS_BROWSER,T(L"Thiết lập trình duyệt",L"Browser settings"),true,0xeb51},
                {BROWSER_TOGGLE,T(L"Tắt trình duyệt",L"Disable browser"),true,0xea76}};
            RECT anchor{};GetWindowRect(GetDlgItem(h,WEB_MENU),&anchor);ToolMenu menu;
            const int action=menu.Show(h,anchor,dpi,uiFont,std::move(entries));if(action)PostMessageW(h,WM_COMMAND,action,0);break;
        }
        case WEB_BACK:if(!Blocked()){webAddressEdited=false;browser.Back();}break;
        case WEB_FORWARD:if(!Blocked()){webAddressEdited=false;browser.Forward();}break;
        case WEB_RELOAD:if(!Blocked()){webAddressEdited=false;browser.Reload();}break;
        case WEB_ZOOM_OUT:if(!Blocked()&&browser.Ready()){browser.AdjustZoomPercent(-10);UpdateBrowserZoomControls();}break;
        case WEB_ZOOM_IN:if(!Blocked()&&browser.Ready()){browser.AdjustZoomPercent(10);UpdateBrowserZoomControls();}break;
        case WEB_ZOOM_RESET:if(!Blocked()&&browser.Ready()){browser.ResetZoom();UpdateBrowserZoomControls();}break;
        case WEB_NEW_TAB:if(page==Page::Browser&&!Blocked()){browser.NewTab();Layout();}break;
        case RESOURCE_MODE:
            resourceMode=(resourceMode+1)%3;if(mirror)mirror->SetResourceMode(resourceMode);
            SaveLayoutPreferences();UpdateMirrorTimer();UpdateButtons();break;
        case CLOSE_APPLICATION:PostMessageW(h,WM_CLOSE,0,0);break;
        case NAV_HOME:
            Pause(); focusMode = false; page = Page::Home; Layout(); break;
        case HOME_PREVIEW:case NAV_PRESENTATION:
            Pause();focusMode=false;page=Page::Presentation;Layout();break;
        case HOME_SETTINGS:
            settingsCategory=3;
            [[fallthrough]];
        case NAV_SETTINGS:
            Pause(); focusMode = false; page = Page::Settings; Layout(); break;
        case OPEN_DISPLAY_SETTINGS:
            Pause();focusMode=false;page=Page::Settings;settingsCategory=3;settingsOffset=0;Layout();break;
        case NAV_SCRIPT:
            if(!Blocked()){Pause();focusMode=false;page=Page::Content;Layout();SetFocus(ContentWindow());}
            break;
        case HOME_SCRIPT:
            ShowScript();
            break;
        case NAV_READ:
            SetReading(true);
            break;
        case MODE:
            SetReading(!reading);
            break;
        case VERIFY_PRIVACY:VerifyPrivacy();break;
        case MIRROR_ACTION:
            SendMessageW(h,WM_COMMAND,mirror&&mirror->Running()?MIRROR_STOP:MIRROR_START,0);break;
        case MIRROR_START:OpenSharePicker(0);break;
        case SHARE_CURRENT_TAB:if(!Blocked())OpenSharePicker(SHARE_TAB);break;
        case SHARE_DISPLAY:case SHARE_WINDOW:case SHARE_TAB:
            if(page==Page::ShareSources&&!confirmingSource){sourceCategory=LOWORD(wp);shareHint.clear();FillShareSources();Layout();}break;
        case SHARE_REFRESH:
            if(page==Page::ShareSources&&!confirmingSource){shareHint.clear();UpdateMonitors();FillShareSources();Layout();}break;
        case SHARE_CONFIRM:ConfirmShareSource();break;
        case SHARE_CANCEL:if(page==Page::ShareSources)CloseSharePicker(false);break;
        case MIRROR_STOP:
            if(page==Page::ShareSources)CloseSharePicker(false);
            ClearProjectionStoppedNotice();shareStopReason.clear();documentHost.Hide();if(mirror)mirror->Stop();ResetTabProjection();Layout();break;
        case POINTER:mirrorPointer=!mirrorPointer;UpdateButtons();break;
        case KEEP_CURSOR_ON_SOURCE: {
            auto candidate=preferences;
            candidate.keepCursorOnSource=!candidate.keepCursorOnSource;
            if(!StorePreferences(candidate)) {
                // Even when the profile is read-only, the user must be able
                // to release the mouse without interrupting the presentation.
                preferences.keepCursorOnSource=candidate.keepCursorOnSource;
                preferenceError=T(L"Đã đổi cách giữ chuột cho lần mở này. Không lưu được thiết lập.",
                                  L"The mouse setting changed for this session only. Could not save it.");
            }
            if(mirror)mirror->SetKeepCursorOnSource(preferences.keepCursorOnSource);
            Layout();break;
        }
        case OPEN_FOLDER:ChooseFolder();break;
        case OVERFLOW:OverflowMenu();break;
        case FIND:if(page==Page::Meeting){if(!Blocked()){meetingView=0;Layout();SetFocus(meetingSearch);}}else if(!Blocked()&&!IsImage()&&!reloadPending){findVisible=true;Layout();SetFocus(findInput);}break;
        case FIND_NEXT:RunFind(true);break;
        case FIND_PREV:RunFind(false);break;
        case FIND_CLOSE:findVisible=false;Layout();SetFocus(ContentWindow());break;
        case PDF_PREV:if(!Blocked()&&IsPdf()){pdfViewer.GoToPage(pdfViewer.GetState().page-1);SetFocus(pdfViewer.Window());}UpdateButtons();break;
        case PDF_NEXT:if(!Blocked()&&IsPdf()){pdfViewer.GoToPage(pdfViewer.GetState().page+1);SetFocus(pdfViewer.Window());}UpdateButtons();break;
        case FIT_WIDTH:if(!Blocked()&&IsPdf())pdfViewer.FitWidth();UpdateButtons();break;
        case WRAP:if(!Blocked()&&!IsImage()&&!IsPdf()){Pause();if(IsCode())codeViewer.SetWrap(!codeViewer.GetState().wrap);else{documents.Active().state.wrap=!documents.Active().state.wrap;ApplyTextWrap();}UpdateButtons();}break;
        case CLOSE_TAB:CloseDocument(documents.Active().id);break;
        case CLOSE_OTHERS:if(!Blocked()&&ConfirmFiles(documents.Active().id)){SaveActiveState();documentHost.CloseExternal();documents.CloseOthers(documents.Active().id);RenderDocument();}break;
        case CLOSE_FILES:if(!Blocked()&&ConfirmFiles()){SaveActiveState();documentHost.CloseExternal();documents.CloseAllFiles();viewingFile=false;reading=false;RenderDocument();}break;
        case LAYOUT_MENU:LayoutMenu();break;
        case SHOW_TREE:treeVisible=!treeVisible;SaveLayoutPreferences();Layout();break;
        case SHOW_ACTIVITY:activityVisible=!activityVisible;SaveLayoutPreferences();Layout();break;
        case SHOW_TABS:tabsVisible=!tabsVisible;SaveLayoutPreferences();Layout();break;
        case SHOW_TOOLBAR:toolbarVisible=!toolbarVisible;SaveLayoutPreferences();Layout();break;
        case SHOW_STATUS:statusVisible=!statusVisible;SaveLayoutPreferences();Layout();break;
        case RESET_LAYOUT:
            activityVisible=tabsVisible=toolbarVisible=statusVisible=treeVisible=true;explorerWidth=208;
            SaveLayoutPreferences();Layout();break;
        case INCLUDE_IGNORED:if(!Blocked())projectTree.SetIncludeIgnored(!projectTree.IncludeIgnored(),importError);UpdateButtons();break;
        case RELOAD_FILE:
            if(!Blocked()&&reloadPending){SaveActiveState();if(!ConfirmFile(reloadPending))break;documentHost.CloseExternal();documents.Reload(reloadPending,importError);reloadPending=0;RenderDocument();}break;
        case KEEP_FILE:reloadPending=0;Layout();break;
        case OPEN_FILE:
        case OPEN_DROP:
            ChooseFile(); break;
        case VIEW_FILE:
            ShowOpenedFile(); break;
        case FOCUS:
            ToggleFocus(); break;
        case PLAY:
            ToggleRun();
            break;
        case SMALLER:
            AdjustFont(page==Page::Settings?-2:-4);
            break;
        case LARGER:
            AdjustFont(page==Page::Settings?2:4);
            break;
        case SPEED:
            speed = (speed + 1) % 3;
            UpdateButtons();
            break;
        case MASK:
            ToggleMask();
            break;
        case TOPMOST:
        case PIN_WINDOW:
            SetTopmost(!topmost);
            UpdateButtons();
            break;
        case LANGUAGE:
            english = !english;
            UpdateProjectionNoticeCaption();
            labeledWindowMonitor=nullptr;UpdateMonitorLabels();
            if(page==Page::ShareSources&&sourceCategory==SHARE_DISPLAY&&!confirmingSource) {
                const int selected=ShareSelection();
                const auto id=selected>=0?shareSources[selected].monitorId:std::wstring{};
                FillShareSources();
                if(!id.empty())for(size_t i=0;i<shareSources.size();++i)if(shareSources[i].monitorId==id) {
                    SendMessageW(shareList,LB_SETCURSEL,i,0);break;
                }
            }
            if(mirror&&mirror->Running()&&activeSourceCategory==SHARE_DISPLAY) {
                const auto source=SelectedMonitor(sourceMonitor);
                for(const auto &monitor:monitors)if(monitor.stableId==source)activeSourceLabel=ShareDisplayName(monitor);
            }
            Layout();
            break;
        case RESET_ZOOM:
            ResetFont();
            break;
        }
        return 0;
    case WM_HOTKEY:
        if(capturingShortcut>=0){CaptureShortcut(HIWORD(lp),LOWORD(lp));return 0;}
        {PreferenceCommand command;
        if(globalHotkeys.CommandForId((int)wp,command,lp))RunPreferenceCommand(command);
        else if(wp==2&&!lp)ToggleMask();else if(wp==3&&!lp)RecallWindow();}
        return 0;
    case WM_POWERBROADCAST:
        if(wp==PBT_APMSUSPEND||wp==PBT_APMRESUMEAUTOMATIC||wp==PBT_APMRESUMESUSPEND)RefreshPrivacy();
        else if(wp==PBT_POWERSETTINGCHANGE&&lp) {
            const auto *setting=(const POWERBROADCAST_SETTING*)lp;
            constexpr GUID consoleState{0x6fe69556,0x704a,0x47a0,{0x8f,0x24,0xc2,0x8d,0x93,0x6f,0xda,0x47}};
            constexpr GUID sessionState{0x2b84c20e,0xad23,0x4ddf,{0x93,0xdb,0x05,0xff,0xbd,0x7e,0xfc,0xa5}};
            constexpr GUID monitorState{0x02731015,0x4510,0x4526,{0x99,0xe6,0xe5,0xa1,0x7e,0xbd,0x1a,0xea}};
            DWORD state=1;
            if(setting->DataLength==sizeof(state))memcpy(&state,setting->Data,sizeof(state));
            if(state==0&&(IsEqualGUID(setting->PowerSetting,consoleState)||IsEqualGUID(setting->PowerSetting,sessionState)||IsEqualGUID(setting->PowerSetting,monitorState)))RefreshPrivacy();
        }
        return TRUE;
    case WM_DEVICECHANGE: {
        const auto current=EnumerateMonitors();bool changed=current.size()!=monitors.size();
        for(const auto &a:current) {
            const auto found=std::find_if(monitors.begin(),monitors.end(),[&](const MonitorInfo &b){return a.stableId==b.stableId;});
            if(found==monitors.end()||!EqualRect(&a.bounds,&found->bounds)||a.adapter.LowPart!=found->adapter.LowPart||a.adapter.HighPart!=found->adapter.HighPart)changed=true;
        }
        if(changed){RefreshPrivacy();UpdateMonitors();}
        else if(mirror)mirror->Tick();
        return TRUE;
    }
    case WM_DISPLAYCHANGE:
    case WM_DWMCOMPOSITIONCHANGED:
        if(mirror)mirror->HandleDisplayChange();
        topologyKnown=TryGetDisplayCloned(cloned);UpdateMonitors();
        if(Blocked()){browser.Lock();documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);}
        Layout();
        return 0;
    case WM_TIMER:
        if(wp==UPDATE_TIMER){
            SetTimer(h,UPDATE_TIMER,UPDATE_INTERVAL,nullptr);
            const auto state=softwareUpdater.Snapshot().state;
            if(!qa&&!shuttingDown&&state!=UpdateState::Available&&state!=UpdateState::Ready&&
                state!=UpdateState::Downloading&&state!=UpdateState::Checking)
                softwareUpdater.Check(h,UpdateChangedMessage);
        }
        else if(wp==BROWSER_UI_TIMER){
            KillTimer(h,BROWSER_UI_TIMER);browserUiPending=false;
            const bool layout=std::exchange(browserUiNeedsLayout,false);
            if(browserUiGeneration==browser.Generation()&&CanRefreshBrowserUi(layout)){
                if(layout){++browserUiLayouts;Layout();}
                else{++browserTitleRefreshes;UpdateBrowserTabBar();}
            }
        }
        else if(wp==5 && mirror) {
            mirror->Tick();
            PumpTabProjection();
            UpdateMirrorTimer();
            if(renderedSafe!=IsPrivateContentSafe()) {
                if(Blocked()) {
                    browser.Lock();documentHost.Hide();SendMessageW(tooltips,TTM_POP,0,0);
                    if(filePicker){ShowWindow(filePicker,SW_HIDE);PostMessageW(filePicker,WM_COMMAND,IDCANCEL,0);}
                }
                Layout();
            }
            static ULONGLONG lastStatusPaint=0;
            if((page==Page::Presentation||(page==Page::Settings&&settingsCategory==3)) && GetTickCount64()-lastStatusPaint>=250) {
                lastStatusPaint=GetTickCount64();UpdateProjectionReadout();InvalidateRect(h,nullptr,FALSE);
            }
        }
        else if(wp==7)SaveReadingTools();
        else if(wp==8)SaveMeeting();
        else if (wp == SCROLL_TIMER)
            ScrollTick();
        else if (wp == SAVE_TIMER)
        {
            KillTimer(h, SAVE_TIMER);
            bool saved = SaveNotes();
            if (qaStorage)
                qaAutosave = saved;
        }
        else if (wp == PRIVACY_TIMER)
        {
            bool previousCloned = cloned, previousKnown = topologyKnown;
            DWORD actual = 0;
            bool affinityOk = GetWindowDisplayAffinity(h, &actual) && actual == 0x11;
            topologyKnown = TryGetDisplayCloned(cloned);
            if (!affinityOk || cloned != previousCloned || topologyKnown != previousKnown)
                RefreshPrivacy();
            browser.CheckMemoryPressure();
        }
        else if (wp == MEETING_TIMER)
        {
            if (!meetingRecorder.Running()&&!meetingTranscriber.Running()&&!transcriptionHandled) {
                HandleTranscriptionResult();
                transcriptionHandled=true;
            }
            if(!speechInstaller.Running()&&!speechInstallSeen){speechInstallSeen=true;MeetingPreflight();transcriptionNotice=speechInstaller.Error()?T(L"QS-R008 - Chưa cài được Whisper. Kiểm tra mạng và dung lượng, rồi thử lại.",L"QS-R008 - Whisper setup failed. Check connection and free space, then retry."):T(L"Đã cài Whisper, xử lý cục bộ khi bật chép lời.",L"Whisper installed. Processing stays local when transcription is enabled.");}
            if (!meetingRecorder.Running()&&!meetingTranscriber.Running()&&!speechInstaller.Running())
                KillTimer(h, MEETING_TIMER);
            if(page==Page::Meeting&&IsWindowVisible(GetDlgItem(h,MEETING_CANCEL))!=(meetingTranscriber.Running()||speechInstaller.Running()))Layout();
            UpdateButtons();
            InvalidateRect(h, nullptr, FALSE);
        }
        else if (wp == QA_TIMER && qa)
            QaTick();
        return 0;
    case WM_CLOSE: {
        const bool installUpdate=std::exchange(installUpdateOnClose,false);
        if(!qa&&!SaveMeeting()){OpenMeeting();return 0;}
        SaveReadingTools();
        if(!qa&&!ConfirmFiles())return 0;
        if(!qa&&preferences.rememberWindowSize){
            WINDOWPLACEMENT placement{};placement.length=sizeof(placement);
            if(GetWindowPlacement(h,&placement)){
                RECT r=placement.rcNormalPosition;DWORD values[]={1,static_cast<DWORD>(MulDiv(r.right-r.left,96,dpi)),static_cast<DWORD>(MulDiv(r.bottom-r.top,96,dpi))};
                WriteBytes(dataDir+L"\\window-size.dat",values,sizeof(values));
            }
        }
        if (!qa && dirty && !SaveNotes())
        {
            MessageBoxW(h,
                        T(L"Chưa lưu được nội dung. Hãy sao chép lời nhắc trước khi đóng cửa sổ.",
                          L"The script could not be saved. Copy it before closing."),
                        L"QuietShare", MB_OK | MB_ICONWARNING);
            return 0;
        }
        if(installUpdate){
            std::wstring updateError;
            if(!softwareUpdater.LaunchInstaller(english,updateError)){
                MessageBoxW(h,(T(L"Chưa mở được trình cập nhật: ",L"Could not start the updater: ")+updateError).c_str(),L"QuietShare",MB_OK|MB_ICONWARNING);return 0;
            }
        }
        shuttingDown=true;if(mirror)mirror->Stop();DestroyWindow(h);
        return 0;
    }
    case WM_ENDSESSION:
        if(wp&&mirror)mirror->Stop();
        break;
    case WM_DESTROY:
        shuttingDown=true;
        KillTimer(h,UPDATE_TIMER);softwareUpdater.Shutdown();
        ResetTabProjection();
        browser.Disable();
        KillTimer(h, MEETING_TIMER);
        meetingRecorder.Stop();
        meetingTranscriber.Stop();speechInstaller.Stop();
        KillTimer(h,7);KillTimer(h,8);KillTimer(h,BROWSER_UI_TIMER);browserUiPending=false;
        for (UINT_PTR timer : {PRIVACY_TIMER, SCROLL_TIMER, SAVE_TIMER, QA_TIMER,(UINT_PTR)5})
            KillTimer(h, timer);
        if(mirror)mirror->Stop();
        documentHost.CloseExternal();
        globalHotkeys.Release();
        if (underlay)
            DestroyWindow(underlay);
        window=nullptr;editor=nullptr;
        PostQuitMessage(qa && !qaPass ? 30 : 0);
        return 0;
    }
    return DefWindowProcW(h, message, wp, lp);
}
} // namespace
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int show)
{
    instance = inst;
    int count = 0;
    LPWSTR *args = CommandLineToArgvW(GetCommandLineW(), &count);
#ifndef QUIETSHARE_QA
    if(count>1){LocalFree(args);return 2;}
#endif
    for (int i = 1; i < count; ++i)
    {
        std::wstring flag = args[i];
        if (flag == L"--qa-visible" || flag == L"--qa-excluded" || flag == L"--qa-storage" || flag == L"--qa-scrollbar")
        {
            qa = true;
            qaVisual = flag == L"--qa-visible" || flag == L"--qa-scrollbar";
            qaInteractive = flag == L"--qa-scrollbar";
            qaStorage = flag == L"--qa-storage";
            if (i + 1 < count && args[i + 1][0] != L'-')
                qaDir = args[++i];
        }
        else
        {
            LocalFree(args);
            return 2;
        }
    }
    LocalFree(args);
    // The QA matrix deliberately resizes hundreds of synthetic layouts inside
    // one timer callback. Keep Windows from capturing a stale ghost surrogate
    // instead of the tested HWND. Normal launches never change this OS policy.
    if(qa)DisableProcessWindowsGhosting();
    if (qa)
    {
        if (qaDir.empty())
            return 2;
        CreateDirectoryW(qaDir.c_str(), nullptr);
        dataDir = qaDir + L"\\Data";
    }
    else
    {
        dataDir = GetLocalDataDirectory();
        page = Page::Home;
    }
    if (dataDir.empty())
        return 4;
    CreateDirectoryW(dataDir.c_str(), nullptr);
    LoadLayoutPreferences();
    if(!qa){
        if(GetFileAttributesW((dataDir+L"\\workspace-profiles.dpapi").c_str())!=INVALID_FILE_ATTRIBUTES)profilesUnavailable=!workspaceProfiles.Load(dataDir);
        PWSTR downloads=nullptr;if(SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads,KF_FLAG_DEFAULT,nullptr,&downloads))&&downloads)diagnosticFolder=std::wstring(downloads)+L"\\QuietShare-Diagnostics";CoTaskMemFree(downloads);
        ProfileWords diagnosticConfig;if(ReadPrivateProfile(dataDir+L"\\diagnostic-folder.dpapi",diagnosticConfig)&&diagnosticConfig.Get()==1){auto folder=diagnosticConfig.Text(32767);if(diagnosticConfig.Done()&&!folder.empty())diagnosticFolder=folder;}

        LoadPreferences(dataDir,preferences);
        meetingSettings.outputDirectory=DefaultMeetingDirectory(dataDir);
        LoadMeetingSettings(dataDir,meetingSettings);
        if(meetingSettings.outputDirectory.empty())meetingSettings.outputDirectory=DefaultMeetingDirectory(dataDir);
        LoadCustomTheme(dataDir,customThemeColors);
        recentWorkspace.Load(dataDir);
        if(GetFileAttributesW((dataDir+L"\\meeting-notes.dpapi").c_str())!=INVALID_FILE_ATTRIBUTES)notebookUnavailable=!meetingNotebook.Load(dataDir);
        if(GetFileAttributesW((dataDir+L"\\reading.dpapi").c_str())!=INVALID_FILE_ATTRIBUTES)readingUnavailable=!readingTools.Load(dataDir);
        {const auto bytes=ReadBytes(dataDir+L"\\preview.dat");DWORD values[3]{};
            if(bytes.size()==sizeof(values)){CopyMemory(values,bytes.data(),sizeof(values));if(values[0]==0x50515357&&values[1]==1&&values[2]<=1)previewEnabled=values[2]!=0;}}

        if(GetFileAttributesW((dataDir+L"\\presentations.dpapi").c_str())!=INVALID_FILE_ATTRIBUTES)setsUnavailable=!presentationSets.Load(dataDir);
    } else {
        meetingSettings.outputDirectory=DefaultMeetingDirectory(dataDir);
    }
    HANDLE singleInstance = nullptr;
    if (!qa)
    {
        singleInstance = CreateMutexW(nullptr, FALSE, L"Local\\QuietShare.Teleprompter");
        if (!singleInstance)
            return 7;
        if (GetLastError() == ERROR_ALREADY_EXISTS)
        {
            HWND existing = FindWindowW(L"QuietSharePrivate", nullptr);
            if (existing)
            {
                ShowWindow(existing, SW_RESTORE);
                SetForegroundWindow(existing);
            }
            CloseHandle(singleInstance);
            return 0;
        }
    }
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    dpi = GetDpiForSystem();
    HMODULE richEdit = LoadLibraryExW(L"Msftedit.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!richEdit)
        return 5;
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES | ICC_BAR_CLASSES};
    InitCommonControlsEx(&controls);
    theme=ThemePaletteFor(preferences.themeId);
    bgBrush = CreateSolidBrush(BG);
    cardBrush = CreateSolidBrush(CARD);
    numberBrush = CreateSolidBrush(ELEVATED);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = Proc;
    wc.hInstance = inst;
    wc.lpszClassName = L"QuietSharePrivate";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(101));
    wc.hIconSm = reinterpret_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(101), IMAGE_ICON,
                                                    GetSystemMetrics(SM_CXSMICON),
                                                    GetSystemMetrics(SM_CYSMICON), LR_SHARED));
    RegisterClassExW(&wc);
    WNDCLASSEXW imageClass = wc;
    imageClass.lpfnWndProc = ImageProc;
    imageClass.lpszClassName = L"QuietShareImage";
    imageClass.hCursor = LoadCursorW(nullptr, IDC_SIZEALL);
    RegisterClassExW(&imageClass);
    RECT start{S(72), S(66), S(72 + 720), S(66 + 560)};
    if (!qa)
    {
        RECT work{};
        if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0))
        {
            SIZE logical{800,680};
            if(preferences.rememberWindowSize){const auto bytes=ReadBytes(dataDir+L"\\window-size.dat");DWORD values[3]{};
                if(bytes.size()==sizeof(values)){CopyMemory(values,bytes.data(),sizeof(values));if(values[0]==1&&values[1]>=430&&values[1]<=16384&&values[2]>=320&&values[2]<=16384)logical={static_cast<LONG>(values[1]),static_cast<LONG>(values[2])};}}
            const auto fitted=FitRememberedSize(logical,dpi,work);
            int width=fitted.cx,height=fitted.cy;
            start.left = work.left + (work.right - work.left - width) / 2;
            start.top = work.top + (work.bottom - work.top - height) / 3;
            start.right = start.left + width;
            start.bottom = start.top + height;
        }
    }
    if (qa)
    {
        wc.lpfnWndProc = UnderlayProc;
        wc.lpszClassName = L"QuietShareQaUnderlay";
        RegisterClassExW(&wc);
        underlay = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"", WS_POPUP,
                                   start.left, start.top, start.right - start.left, start.bottom - start.top,
                                   nullptr, nullptr, inst, nullptr);
        ShowWindow(underlay, SW_SHOWNOACTIVATE);
        UpdateWindow(underlay);
    }
    window =
        CreateWindowExW(WS_EX_TOPMOST, L"QuietSharePrivate", L"QuietShare",
                        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, start.left, start.top,
                        start.right - start.left, start.bottom - start.top, nullptr, nullptr, inst, nullptr);
    if (!window)
        return 3;
    dpi = GetDpiForWindow(window);
    RefreshFonts();
    BOOL dark = theme.dark;
    DwmSetWindowAttribute(window, 20, &dark, sizeof(dark));
    BOOL privatePreview=TRUE;
    DwmSetWindowAttribute(window,DWMWA_FORCE_ICONIC_REPRESENTATION,&privatePreview,sizeof(privatePreview));
    DwmSetWindowAttribute(window,DWMWA_HAS_ICONIC_BITMAP,&privatePreview,sizeof(privatePreview));
    DwmSetWindowAttribute(window,DWMWA_DISALLOW_PEEK,&privatePreview,sizeof(privatePreview));
    DWORD rounded = 2;
    DwmSetWindowAttribute(window, 33, &rounded, sizeof(rounded));
    COLORREF border = DIVIDER;
    DwmSetWindowAttribute(window, 34, &border, sizeof(border));
    ShowWindow(window, qa ? SW_SHOWNOACTIVATE : show);
    if (qa)
    {
        // The test launcher starts hidden; this second call displays only our sample UI.
        ShowWindow(underlay, SW_SHOWNOACTIVATE);
        ShowWindow(window, SW_SHOWNOACTIVATE);
        SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    Layout();
    UpdateWindow(window);
    if(!qa)PostMessageW(window,VerifyPrivacyMessage,0,0);
    if (!qa && !Blocked())
        SetFocus(GetDlgItem(window, OPEN_DROP));
    MSG message{};
    int result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0)
    {
        if((message.message==WM_KEYDOWN||message.message==WM_SYSKEYDOWN)&&!(message.lParam&(1L<<30))) {
            if(DispatchPreferenceShortcut((UINT)message.wParam,ShortcutModifiers()))continue;
        }
        if(message.message==WM_KEYDOWN) {
            bool control=(GetKeyState(VK_CONTROL)&0x8000)!=0,shift=(GetKeyState(VK_SHIFT)&0x8000)!=0;
            if(page==Page::ShareSources&&message.wParam==VK_ESCAPE){CloseSharePicker(false);continue;}
            if(page==Page::ShareSources&&message.hwnd==shareList&&message.wParam==VK_RETURN){ConfirmShareSource();continue;}
            if(control&&message.wParam==L'S'&&page==Page::Meeting){if(!Blocked())SaveMeeting();continue;}
            if(message.hwnd==pdfGoto&&message.wParam==VK_RETURN){ReadingAction(PDF_GOTO);continue;}
            if(control&&message.wParam==L'K'){OpenQuick();continue;}
            if(page==Page::Quick||page==Page::Sets){
                if(message.wParam==VK_ESCAPE){SendMessageW(window,WM_COMMAND,QUICK_BACK,0);continue;}
                if(message.wParam==VK_RETURN){SendMessageW(window,WM_COMMAND,message.hwnd==setName?SET_SAVE:QUICK_OPEN,0);continue;}
                if(message.hwnd==quickInput&&(message.wParam==VK_DOWN||message.wParam==VK_UP)){
                    const int count=static_cast<int>(SendMessageW(quickList,LB_GETCOUNT,0,0));int pos=static_cast<int>(SendMessageW(quickList,LB_GETCURSEL,0,0));
                    if(count>0)SendMessageW(quickList,LB_SETCURSEL,std::clamp(pos+(message.wParam==VK_DOWN?1:-1),0,count-1),0);UpdateQuickActions();continue;}
            }
            if(!control && message.hwnd==projectTree.Handle() && message.wParam==VK_RETURN && !Blocked()) {
                const auto file=projectTree.SelectedFile();
                if(!file.empty())OpenContentPath(file);
                else TreeView_Expand(projectTree.Handle(),TreeView_GetSelection(projectTree.Handle()),TVE_TOGGLE);
                continue;
            }
            if(control && message.wParam==L'F'){SendMessageW(window,WM_COMMAND,FIND,0);continue;}
            if(control&&page==Page::Browser&&(message.wParam==L'T'||message.wParam==L'W'||message.wParam==VK_TAB)) {
                if(!Blocked()){browser.ProcessTabAction(message.wParam==L'T'?1:message.wParam==L'W'?2:shift?4:3);Layout();}
                continue;
            }
            if(control && page==Page::Content && message.wParam==L'W'){CloseDocument(documents.Active().id);continue;}
            if(control && page==Page::Content && message.wParam==VK_TAB && !Blocked()) {
                if(!SaveActiveState())continue;documentHost.CloseExternal();documents.Cycle(shift?-1:1,importError);
                if(documents.Active().id==0&&documents.Count()>1)documents.Cycle(shift?-1:1,importError);
                viewingFile=documents.Active().id!=0;RenderDocument();continue;
            }
            if(control && message.wParam==L'C' && page==Page::Content && IsPdf()) {if(!Blocked())pdfViewer.CopySelection();continue;}
            if(control&&page==Page::Browser&&(message.wParam==L'0'||message.wParam==VK_ADD||message.wParam==VK_OEM_PLUS||message.wParam==VK_SUBTRACT||message.wParam==VK_OEM_MINUS)) {
                const int delta=message.wParam==L'0'?0:message.wParam==VK_SUBTRACT||message.wParam==VK_OEM_MINUS?-10:10;
                if(!Blocked()&&browser.Ready()) {
                    if(delta)browser.AdjustZoomPercent(delta);else browser.ResetZoom();UpdateBrowserZoomControls();
                }
                continue;
            }
            if(control && page==Page::Content && message.wParam==L'0'){ResetFont();continue;}
            if(control && page==Page::Content && (message.wParam==VK_ADD || message.wParam==VK_OEM_PLUS)){AdjustFont(2);continue;}
            if(control && page==Page::Content && (message.wParam==VK_SUBTRACT || message.wParam==VK_OEM_MINUS)){AdjustFont(-2);continue;}
            if(message.hwnd==findInput && message.wParam==VK_RETURN){RunFind(!shift);continue;}
            if(message.hwnd==webAddress && message.wParam==VK_RETURN){SendMessageW(window,WM_COMMAND,WEB_GO,0);continue;}
            if(control&&message.wParam==L'L'&&page==Page::Browser&&IsWindowVisible(webAddress)){SetFocus(webAddress);SendMessageW(webAddress,EM_SETSEL,0,-1);continue;}
            if(message.wParam==VK_ESCAPE && findVisible){findVisible=false;Layout();SetFocus(ContentWindow());continue;}
        }
        if (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE && focusMode)
        { ToggleFocus(); continue; }
        if (message.message == WM_KEYDOWN && message.wParam == VK_TAB)
            SendMessageW(window, WM_CHANGEUISTATE, MAKEWPARAM(UIS_CLEAR, UISF_HIDEFOCUS), 0);
        if (!IsDialogMessageW(window, &message))
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    DeleteObject(uiFont);
    DeleteObject(titleFont);
    DeleteObject(brandFont);
    DeleteObject(metaFont);
    DeleteObject(bgBrush);
    DeleteObject(cardBrush);
    DeleteObject(numberBrush);
    FreeLibrary(richEdit);
    if (singleInstance)
        CloseHandle(singleInstance);
    return result < 0 ? 6 : (int)message.wParam;
}
