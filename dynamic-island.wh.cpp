// ==WindhawkMod==
// @id              dynamic-island
// @name            Windows Dynamic Island
// @description     Minimal, sleek Dynamic Island overlay with Clock (Home), Music Player, Todo List, Daily Musts, Focus Timer, and Reminders.
// @version         1.0.0
// @author          Windows Dynamic Island
// @include         explorer.exe
// @compilerOptions -ld2d1 -ldwrite -lole32 -loleaut32 -lshell32 -lshlwapi -lwinmm -lmfplay -lmfplat -lmfuuid -luuid -luser32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows Dynamic Island

A minimal, sleek, interactive Dynamic Island overlay for Windows built as a
single-file Windhawk mod using Direct2D, DirectWrite, and Windows Media Foundation.

## Modules

1. **Time (Home)** — Default view with a crisp clock and date. Contextually
   surfaces active music controls, a running focus timer, and upcoming
   reminders right on the Home screen.
2. **Music Player** — Pick any local folder and play `.mp3`, `.wav`, `.flac`,
   `.m4a`, `.aac`, `.ogg`, and `.wma` files with seek bar, volume, shuffle,
   repeat, Favorites, and custom playlists (create, rename, delete, reorder).
3. **Todo List** — Add, inline-edit (double-click or pencil icon), prioritize,
   complete, filter, and delete tasks.
4. **Daily Musts** — Track daily habits with a progress bar, streaks, inline
   editing, and automatic daily reset.
5. **Focus Timer** — Adjustable Pomodoro-style Focus / Short Break / Long Break
   timer with circular progress ring, presets, +/- steppers, start/pause/reset/skip,
   and gentle chime completion alerts.
6. **Reminders** — Schedule one-time reminders (with quick `+5m`/`+15m`/`+30m`/
   `+1h` chips) and repeating reminders (day-of-week selector) with island
   alert banners, synthesized tones, Windows notifications, Snooze, and Dismiss.

## Usage
- **Left-click** the compact pill to expand into the dashboard (Time Home is
  default). Moving the mouse away smoothly shrinks it back to the pill (showing
  time, active music, and active timer).
- **Middle-click** the pill or dashboard to shrink it into a tiny flush
  smartphone-style **U-notch dot** at the edge of the screen without disturbing
  music, timers, or reminders.
- **Middle-click** the U-notch dot to bring the pill back (left-click and hover
  intentionally leave it tucked away).
- The island stays on top of all windows by default.
- Right-click the pill for quick navigation, Play/Pause, Pin, U-Notch, and Reset Position.
- Use the **Pin** button in the dashboard header to keep it open while working.
- Double-click any Todo or Daily Must item (or click its pencil icon) to edit inline.
- Scroll with the mouse wheel over lists or over the Focus Timer ring / reminder time
  steppers to adjust values quickly.
- All data is saved automatically in Windhawk's dedicated mod storage folder.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: top-center
  $name: Island Position
  $description: Screen anchor position for the Dynamic Island.
  $options:
  - top-center: Top Center
  - top-left: Top Left
  - top-right: Top Right
  - bottom-center: Bottom Center
- monitor: primary
  $name: Monitor
  $description: Which monitor hosts the Dynamic Island.
  $options:
  - primary: Primary Monitor
  - cursor: Monitor Under Cursor (on startup/settings reload)
- offsetX: 0
  $name: Horizontal Offset (px)
  $description: Fine horizontal offset from the anchor position.
- offsetY: 10
  $name: Vertical Offset (px)
  $description: Distance from the screen edge.
- scale: 100
  $name: UI Scale (%)
  $description: Scale percentage between 75 and 150.
- theme: obsidian
  $name: Theme
  $description: Visual style for the island surface.
  $options:
  - obsidian: Obsidian Dark
  - slate: Frosted Slate
  - light: Light Minimal
- accentColor: "#5E9EFF"
  $name: Accent Color (Hex)
  $description: Custom accent hex color (e.g. #5E9EFF, #34D399, #FF8A5B, #A78BFA).
- opacity: 94
  $name: Surface Opacity (%)
  $description: Background opacity between 60 and 100.
- springDamping: 58
  $name: Animation Spring Damping (%)
  $description: Spring bounce control (15 = very bouncy, 58 = crisp sleek bounce, 100 = no overshoot).
- use24HourClock: false
  $name: 24-Hour Clock
  $description: Display time in 24-hour format instead of 12-hour AM/PM.
- showSeconds: false
  $name: Show Seconds
  $description: Include seconds in the clock display.
- hideInFullscreen: false
  $name: Hide in Fullscreen
  $description: Automatically hide the island only while an exclusive fullscreen app/game is active. (Off by default so the island stays on top of all windows.)
- autoCollapseOnClickOutside: true
  $name: Auto-Collapse on Click Outside
  $description: Collapse the dashboard when clicking elsewhere (unless pinned or an alert is ringing).
- defaultMusicFolder: ""
  $name: Default Music Folder
  $description: Optional initial folder path to scan for audio files.
- defaultFocusMinutes: 25
  $name: Default Focus Duration (min)
  $description: Default Focus timer duration (1 to 180 minutes).
- defaultShortBreakMinutes: 5
  $name: Default Short Break (min)
  $description: Default Short Break duration (1 to 60 minutes).
- defaultLongBreakMinutes: 15
  $name: Default Long Break (min)
  $description: Default Long Break duration (1 to 60 minutes).
- dailyResetHour: 0
  $name: Daily Musts Reset Hour
  $description: Local hour (0-23) when Daily Musts roll over to a new day.
- enableSound: true
  $name: Enable Sounds
  $description: Play gentle synthesized tones for timers and reminders.
- enableSystemNotifications: true
  $name: Enable Windows Notifications
  $description: Also show a Windows balloon notification when a timer or reminder fires.
*/
// ==/WindhawkModSettings==

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <d2d1.h>
#include <dwrite.h>
#include <mmsystem.h>
#include <mfapi.h>
#include <mfplay.h>
#include <objbase.h>
#include <propvarutil.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <vector>

// Defined explicitly to avoid missing IID_IMFPMediaPlayerCallback in MinGW's libmfuuid.a
static constexpr IID kIID_IMFPMediaPlayerCallback = {
    0x766c8ffb, 0x5fdb, 0x4fea, {0xa2, 0x8d, 0xb9, 0x12, 0x99, 0x6f, 0x51, 0xbd}};

// ============================================================================
// Constants & Window Messages
// ============================================================================

namespace {

constexpr wchar_t kWndClassName[] = L"WindhawkDynamicIslandWnd_v1";
constexpr wchar_t kMutexName[] = L"Local\\Windhawk_DynamicIsland_Mutex_v1";
constexpr UINT kTrayIconId = 0xD1A1;

constexpr UINT WM_APP_QUIT = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 2;
constexpr UINT WM_APP_MEDIA_CREATED = WM_APP + 3;
constexpr UINT WM_APP_MEDIA_SET = WM_APP + 4;
constexpr UINT WM_APP_MEDIA_ENDED = WM_APP + 5;
constexpr UINT WM_APP_MEDIA_ERROR = WM_APP + 6;
constexpr UINT WM_APP_TRAY = WM_APP + 7;

#ifndef WM_POINTERWHEEL
#define WM_POINTERWHEEL 0x024E
#endif

constexpr UINT_PTR kTimerTickId = 1;
constexpr UINT_PTR kTimerAnimId = 2;
constexpr UINT_PTR kTimerCaretId = 3;
constexpr UINT_PTR kTimerAlarmRepeatId = 4;
constexpr UINT_PTR kTimerHoverId = 5;

constexpr float kShadowPad = 24.0f;
constexpr float kDashW = 508.0f;
constexpr float kDashH = 362.0f;
constexpr float kDashRadius = 26.0f;
constexpr float kPillH = 38.0f;
constexpr float kPillRadius = 19.0f;
constexpr float kNotchW = 48.0f;
constexpr float kNotchH = 14.0f;
constexpr float kNotchRadius = 8.0f;
constexpr float kAlertW = 396.0f;
constexpr float kAlertH = 96.0f;
constexpr float kAlertRadius = 26.0f;

constexpr float kPi = 3.14159265358979323846f;
constexpr int kMaxTracks = 2000;
constexpr int kMaxScanDepth = 5;

constexpr UINT kCmdBase = 4000;
constexpr UINT kCmdTabTime = kCmdBase + 1;
constexpr UINT kCmdTabMusic = kCmdBase + 2;
constexpr UINT kCmdTabTodo = kCmdBase + 3;
constexpr UINT kCmdTabMusts = kCmdBase + 4;
constexpr UINT kCmdTabFocus = kCmdBase + 5;
constexpr UINT kCmdTabAlarms = kCmdBase + 6;
constexpr UINT kCmdTogglePlay = kCmdBase + 10;
constexpr UINT kCmdNextTrack = kCmdBase + 11;
constexpr UINT kCmdTogglePin = kCmdBase + 12;
constexpr UINT kCmdToggleExpand = kCmdBase + 13;
constexpr UINT kCmdPickFolder = kCmdBase + 14;
constexpr UINT kCmdPauseFocus = kCmdBase + 15;
constexpr UINT kCmdResetPos = kCmdBase + 16;
constexpr UINT kCmdToggleNotch = kCmdBase + 17;

// ============================================================================
// Tiny RAII Helpers
// ============================================================================

template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ComPtr(std::nullptr_t) {}
    explicit ComPtr(T* p) : ptr_(p) {}
    ComPtr(const ComPtr& other) : ptr_(other.ptr_) {
        if (ptr_) ptr_->AddRef();
    }
    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    ~ComPtr() { Reset(); }

    ComPtr& operator=(const ComPtr& other) {
        if (this != &other) {
            if (other.ptr_) other.ptr_->AddRef();
            if (ptr_) ptr_->Release();
            ptr_ = other.ptr_;
        }
        return *this;
    }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            if (ptr_) ptr_->Release();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    ComPtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    T* Get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    T** GetAddressOf() {
        Reset();
        return &ptr_;
    }
    void Attach(T* p) {
        Reset();
        ptr_ = p;
    }
    T* Detach() {
        T* p = ptr_;
        ptr_ = nullptr;
        return p;
    }
    void Reset() {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }
    explicit operator bool() const { return ptr_ != nullptr; }

private:
    T* ptr_ = nullptr;
};

// ============================================================================
// Data Models & Settings
// ============================================================================

enum class PositionAnchor {
    TopCenter,
    TopLeft,
    TopRight,
    BottomCenter,
};

enum class ThemeKind {
    Obsidian,
    Slate,
    Light,
};

enum class TabId {
    Time = 0,
    Music = 1,
    Todo = 2,
    Musts = 3,
    Focus = 4,
    Alarms = 5,
};

enum class RepeatMode {
    Off = 0,
    All = 1,
    One = 2,
};

enum class TodoFilter {
    All = 0,
    Active = 1,
    Done = 2,
};

enum class AlarmFilter {
    All = 0,
    Reminders = 1,
    Alarms = 2,
};

enum class FocusPhase {
    Focus = 0,
    ShortBreak = 1,
    LongBreak = 2,
};

enum class SoundTone {
    Chime = 0,
    Bell = 1,
    Pulse = 2,
    System = 3,
    Mute = 4,
};

enum class AlertKind {
    None = 0,
    Reminder = 1,
    Alarm = 2,
    FocusComplete = 3,
};

enum class InputId {
    None = 0,
    TodoAdd,
    TodoEdit,
    MustAdd,
    MustEdit,
    PlaylistNew,
    PlaylistRename,
    AlarmTitle,
};

enum class HitAction {
    None = 0,
    ExpandPill,
    SelectTab,
    TogglePin,
    Collapse,
    JumpMusic,
    JumpFocus,
    JumpTodo,
    JumpMusts,
    JumpAlarms,

    // Music
    PickFolder,
    TogglePlaylistDrawer,
    SelectPlaylist,
    CreatePlaylist,
    DeletePlaylist,
    StartRenamePlaylist,
    ConfirmRenamePlaylist,
    ClosePlaylistDrawer,
    CloseAddToPlaylist,
    AddTrackToPlaylist,
    ToggleFavoriteTrack,
    PlayTrack,
    RemoveTrackFromPlaylist,
    MoveTrackUp,
    MoveTrackDown,
    OpenAddToPlaylist,
    MusicTogglePlay,
    MusicPrev,
    MusicNext,
    MusicShuffle,
    MusicRepeat,
    MusicMute,
    MusicDismiss,
    MusicSeek,
    MusicVolume,
    ScrollbarDrag,
    InputPlaylistNew,
    InputPlaylistRename,

    // Todo
    InputTodoAdd,
    SubmitTodoAdd,
    SetTodoFilter,
    ClearDoneTodos,
    ToggleTodo,
    EditTodo,
    InputTodoEdit,
    CycleTodoPriority,
    DeleteTodo,

    // Daily Musts
    InputMustAdd,
    SubmitMustAdd,
    ToggleMust,
    EditMust,
    InputMustEdit,
    DeleteMust,
    ResetMustsToday,

    // Focus
    SetFocusPhase,
    FocusAdjust,
    FocusPreset,
    FocusToggle,
    FocusReset,
    FocusSkip,
    FocusToggleAuto,

    // Alarms & Reminders
    SetAlarmFilter,
    OpenNewAlarm,
    ToggleAlarmEnabled,
    EditAlarm,
    DeleteAlarm,
    CompleteReminderFromHome,
    AlarmFormSetType,
    InputAlarmTitle,
    AlarmFormHourStep,
    AlarmFormMinStep,
    AlarmFormToggleAmPm,
    AlarmFormDateQuick,
    AlarmFormDateStep,
    AlarmFormQuickPreset,
    AlarmFormToggleDay,
    AlarmFormDayShortcut,
    AlarmFormSetSound,
    AlarmFormPreviewSound,
    AlarmFormSave,
    AlarmFormCancel,

    // Alert Banner
    AlertSnooze,
    AlertDismiss,
};

struct Settings {
    PositionAnchor position = PositionAnchor::TopCenter;
    bool useCursorMonitor = false;
    int offsetX = 0;
    int offsetY = 10;
    int scalePct = 100;
    ThemeKind theme = ThemeKind::Obsidian;
    D2D1_COLOR_F accent = {0.369f, 0.620f, 1.0f, 1.0f};
    int opacityPct = 94;
    int springDampingPct = 58;
    bool use24HourClock = false;
    bool showSeconds = false;
    bool hideInFullscreen = false;
    bool autoCollapseOnClickOutside = true;
    std::wstring defaultMusicFolder;
    int defaultFocusMinutes = 25;
    int defaultShortBreakMinutes = 5;
    int defaultLongBreakMinutes = 15;
    int dailyResetHour = 0;
    bool enableSound = true;
    bool enableSystemNotifications = true;
};

struct ThemePalette {
    D2D1_COLOR_F bgTop;
    D2D1_COLOR_F bgBottom;
    D2D1_COLOR_F borderTop;
    D2D1_COLOR_F borderBottom;
    D2D1_COLOR_F surface;
    D2D1_COLOR_F surfaceHover;
    D2D1_COLOR_F surfaceActive;
    D2D1_COLOR_F borderCard;
    D2D1_COLOR_F borderBtn;
    D2D1_COLOR_F hairline;
    D2D1_COLOR_F textPrimary;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F textMuted;
    D2D1_COLOR_F shadow;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F accentSoft;
    D2D1_COLOR_F musicColor;
    D2D1_COLOR_F todoColor;
    D2D1_COLOR_F mustColor;
    D2D1_COLOR_F focusColor;
    D2D1_COLOR_F breakColor;
    D2D1_COLOR_F longBreakColor;
    D2D1_COLOR_F warnColor;
    D2D1_COLOR_F dangerColor;
    bool isLight = false;
};

// Sub-stepped damped harmonic oscillator for smooth springy bounce animations
struct SpringVal {
    float val = 0.0f;
    float vel = 0.0f;
    float target = 0.0f;

    void Snap(float v) {
        val = target = v;
        vel = 0.0f;
    }

    // dampingRatio: ~0.15 (very bouncy) .. 1.0 (critically damped, no overshoot)
    // omega: angular frequency in rad/s (higher = snappier)
    bool Step(float dt, float omega, float dampingRatio, float eps = 0.08f) {
        dt = std::clamp(dt, 0.0f, 0.04f);
        dampingRatio = std::clamp(dampingRatio, 0.12f, 1.4f);
        float c = 2.0f * dampingRatio * omega;
        float k = omega * omega;
        const float maxSub = 0.004f;
        int steps = std::max(1, (int)std::ceil(dt / maxSub));
        float h = dt / (float)steps;
        for (int i = 0; i < steps; ++i) {
            float acc = -k * (val - target) - c * vel;
            vel += acc * h;
            val += vel * h;
        }
        if (std::fabs(val - target) < eps && std::fabs(vel) < eps * 3.0f) {
            val = target;
            vel = 0.0f;
            return true;
        }
        return false;
    }
};

struct TodoItem {
    int id = 0;
    std::wstring text;
    bool done = false;
    int priority = 0;  // 0=none, 1=med, 2=high
};

struct MustItem {
    int id = 0;
    std::wstring text;
    bool doneToday = false;
    int currentStreak = 0;
    int bestStreak = 0;
};

struct AlarmItem {
    int id = 0;
    bool isAlarm = false;  // false=one-time reminder, true=recurring alarm
    std::wstring title;
    int hour = 9;
    int minute = 0;
    int year = 2026;
    int month = 1;
    int day = 1;
    uint8_t daysMask = 0x7F;  // bit 0 = Sun, bit 1 = Mon, ... bit 6 = Sat
    bool enabled = true;
    int soundTone = 0;  // SoundTone
    int64_t lastTriggeredKey = 0;
    int64_t snoozeUntilEpoch = 0;  // >0 when snoozed
};

struct PlaylistData {
    std::wstring name;
    std::vector<std::wstring> paths;
};

struct HitZone {
    D2D1_RECT_F rect;
    HitAction action = HitAction::None;
    int p1 = 0;
    int p2 = 0;
    std::wstring str;
};

struct TextInputState {
    std::wstring text;
    std::wstring placeholder;
    size_t caret = 0;
    size_t selStart = 0;
    size_t selEnd = 0;
    int maxLen = 160;
    D2D1_RECT_F lastRect = {};

    void Clear() {
        text.clear();
        caret = selStart = selEnd = 0;
    }
    void SetText(const std::wstring& s) {
        text = s;
        caret = selStart = selEnd = text.size();
    }
    bool HasSelection() const { return selStart != selEnd; }
    void ClearSelection() { selStart = selEnd = caret; }
    void DeleteSelection() {
        if (!HasSelection()) return;
        size_t a = std::min(selStart, selEnd);
        size_t b = std::max(selStart, selEnd);
        if (b <= text.size()) {
            text.erase(a, b - a);
            caret = a;
        }
        ClearSelection();
    }
    void Insert(const std::wstring& ins) {
        DeleteSelection();
        if ((int)text.size() >= maxLen) return;
        size_t allow = (size_t)maxLen - text.size();
        std::wstring clipped = ins.size() > allow ? ins.substr(0, allow) : ins;
        text.insert(caret, clipped);
        caret += clipped.size();
        ClearSelection();
    }
};

struct AlarmFormState {
    bool open = false;
    int editingId = 0;  // 0 = creating new
    bool isAlarm = false;
    int hour = 9;
    int minute = 0;
    int year = 2026;
    int month = 1;
    int day = 1;
    uint8_t daysMask = 0x7F;
    int soundTone = 0;
};

struct ActiveAlert {
    AlertKind kind = AlertKind::None;
    int alarmId = 0;
    std::wstring title;
    std::wstring subtitle;
    int soundTone = 0;
    ULONGLONG startedTick = 0;
    int repeatCount = 0;
    FocusPhase completedPhase = FocusPhase::Focus;
};

// ============================================================================
// Globals Protected for Windhawk Settings Reload
// ============================================================================

std::mutex g_settingsMutex;
Settings g_settings;
HANDLE g_stopEvent = nullptr;
HANDLE g_thread = nullptr;
HANDLE g_mutex = nullptr;
HINSTANCE g_moduleHandle = nullptr;
std::atomic<HWND> g_hwnd{nullptr};

// Forward decl
class DynamicIslandApp;

// ============================================================================
// String, Color, Path, & Date Helpers
// ============================================================================

std::wstring Trim(const std::wstring& s) {
    size_t a = 0;
    while (a < s.size() && iswspace(s[a])) ++a;
    size_t b = s.size();
    while (b > a && iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::wstring ToLower(std::wstring s) {
    for (wchar_t& ch : s) ch = (wchar_t)towlower(ch);
    return s;
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr,
                                0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out((size_t)n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), out.data(), n,
                        nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr,
                                0);
    if (n <= 0) return {};
    std::wstring out((size_t)n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), out.data(), n);
    return out;
}

std::string EscapeField(const std::wstring& w) {
    std::string u = WideToUtf8(w);
    std::string out;
    out.reserve(u.size() + 8);
    for (char c : u) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '\t': out += "\\t"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            default: out.push_back(c); break;
        }
    }
    return out;
}

std::wstring UnescapeField(const std::string& s) {
    std::string raw;
    raw.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[i + 1];
            if (n == '\\') raw.push_back('\\');
            else if (n == 't') raw.push_back('\t');
            else if (n == 'n') raw.push_back('\n');
            else if (n == 'r') raw.push_back('\r');
            else raw.push_back(n);
            ++i;
        } else {
            raw.push_back(s[i]);
        }
    }
    return Utf8ToWide(raw);
}

std::vector<std::string> SplitTab(const std::string& line) {
    std::vector<std::string> parts;
    size_t start = 0;
    while (true) {
        size_t pos = line.find('\t', start);
        if (pos == std::string::npos) {
            parts.push_back(line.substr(start));
            break;
        }
        parts.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

D2D1_COLOR_F ParseHexColor(PCWSTR hex, D2D1_COLOR_F fallback) {
    if (!hex) return fallback;
    std::wstring s = Trim(hex);
    if (!s.empty() && s[0] == L'#') s.erase(0, 1);
    if (s.size() != 6) return fallback;
    unsigned int val = 0;
    if (swscanf(s.c_str(), L"%6x", &val) != 1) return fallback;
    return D2D1::ColorF(((val >> 16) & 0xFF) / 255.0f,
                        ((val >> 8) & 0xFF) / 255.0f, (val & 0xFF) / 255.0f,
                        1.0f);
}

D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a) {
    c.a = std::clamp(a, 0.0f, 1.0f);
    return c;
}

D2D1_COLOR_F MixColor(D2D1_COLOR_F a, D2D1_COLOR_F b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t};
}

ThemePalette BuildPalette(const Settings& s) {
    ThemePalette p{};
    float op = std::clamp(s.opacityPct, 60, 100) / 100.0f;
    p.accent = s.accent;
    p.accentSoft = WithAlpha(s.accent, 0.22f);
    p.musicColor = D2D1::ColorF(0.204f, 0.855f, 0.620f, 1.0f);      // #34DA9E Emerald
    p.todoColor = D2D1::ColorF(0.655f, 0.545f, 0.980f, 1.0f);       // #A78BFA Violet
    p.mustColor = D2D1::ColorF(0.220f, 0.780f, 0.980f, 1.0f);       // #38C7FA Cyan
    p.focusColor = D2D1::ColorF(1.0f, 0.545f, 0.340f, 1.0f);        // #FF8B57 Coral
    p.breakColor = D2D1::ColorF(0.204f, 0.855f, 0.620f, 1.0f);      // #34DA9E Emerald
    p.longBreakColor = D2D1::ColorF(0.220f, 0.780f, 0.980f, 1.0f);  // #38C7FA Sky
    p.warnColor = D2D1::ColorF(0.988f, 0.753f, 0.176f, 1.0f);       // #FCC02D Amber
    p.dangerColor = D2D1::ColorF(0.988f, 0.443f, 0.545f, 1.0f);     // #FC718B Rose

    if (s.theme == ThemeKind::Light) {
        p.isLight = true;
        p.bgTop = D2D1::ColorF(0.985f, 0.990f, 1.0f, op);
        p.bgBottom = D2D1::ColorF(0.910f, 0.935f, 0.980f, op);
        p.borderTop = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f);
        p.borderBottom = D2D1::ColorF(0.14f, 0.22f, 0.38f, 0.22f);
        p.surface = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.72f);
        p.surfaceHover = D2D1::ColorF(0.92f, 0.95f, 1.0f, 0.90f);
        p.surfaceActive = D2D1::ColorF(0.86f, 0.91f, 0.99f, 0.96f);
        p.borderCard = D2D1::ColorF(0.14f, 0.22f, 0.38f, 0.16f);
        p.borderBtn = D2D1::ColorF(0.14f, 0.22f, 0.38f, 0.22f);
        p.hairline = D2D1::ColorF(0.14f, 0.22f, 0.38f, 0.14f);
        p.textPrimary = D2D1::ColorF(0.08f, 0.10f, 0.18f, 1.0f);
        p.textSecondary = D2D1::ColorF(0.28f, 0.33f, 0.46f, 1.0f);
        p.textMuted = D2D1::ColorF(0.46f, 0.51f, 0.62f, 1.0f);
        p.shadow = D2D1::ColorF(0.05f, 0.08f, 0.20f, 0.24f);
    } else if (s.theme == ThemeKind::Slate) {
        p.isLight = false;
        p.bgTop = D2D1::ColorF(0.157f, 0.188f, 0.275f, op);    // #283046
        p.bgBottom = D2D1::ColorF(0.094f, 0.118f, 0.180f, op); // #181E2E
        p.borderTop = D2D1::ColorF(0.80f, 0.88f, 1.0f, 0.32f);
        p.borderBottom = D2D1::ColorF(0.55f, 0.68f, 0.95f, 0.16f);
        p.surface = D2D1::ColorF(0.90f, 0.94f, 1.0f, 0.085f);
        p.surfaceHover = D2D1::ColorF(0.90f, 0.94f, 1.0f, 0.145f);
        p.surfaceActive = D2D1::ColorF(0.90f, 0.94f, 1.0f, 0.205f);
        p.borderCard = D2D1::ColorF(0.78f, 0.86f, 1.0f, 0.16f);
        p.borderBtn = D2D1::ColorF(0.82f, 0.89f, 1.0f, 0.24f);
        p.hairline = D2D1::ColorF(0.80f, 0.88f, 1.0f, 0.14f);
        p.textPrimary = D2D1::ColorF(0.97f, 0.98f, 1.0f, 1.0f);
        p.textSecondary = D2D1::ColorF(0.72f, 0.77f, 0.88f, 1.0f);
        p.textMuted = D2D1::ColorF(0.52f, 0.57f, 0.69f, 1.0f);
        p.shadow = D2D1::ColorF(0.01f, 0.02f, 0.06f, 0.50f);
    } else {
        // Rich Midnight Indigo-Charcoal (sleek & colorful, not flat dead black)
        p.isLight = false;
        p.bgTop = D2D1::ColorF(0.106f, 0.125f, 0.192f, op);    // #1B2031
        p.bgBottom = D2D1::ColorF(0.059f, 0.071f, 0.118f, op); // #0F121E
        p.borderTop = D2D1::ColorF(0.78f, 0.86f, 1.0f, 0.28f);
        p.borderBottom = D2D1::ColorF(0.52f, 0.64f, 0.96f, 0.13f);
        p.surface = D2D1::ColorF(0.85f, 0.90f, 1.0f, 0.072f);
        p.surfaceHover = D2D1::ColorF(0.88f, 0.92f, 1.0f, 0.130f);
        p.surfaceActive = D2D1::ColorF(0.90f, 0.94f, 1.0f, 0.185f);
        p.borderCard = D2D1::ColorF(0.74f, 0.82f, 1.0f, 0.15f);
        p.borderBtn = D2D1::ColorF(0.78f, 0.86f, 1.0f, 0.22f);
        p.hairline = D2D1::ColorF(0.76f, 0.84f, 1.0f, 0.125f);
        p.textPrimary = D2D1::ColorF(0.97f, 0.98f, 1.0f, 1.0f);
        p.textSecondary = D2D1::ColorF(0.69f, 0.74f, 0.84f, 1.0f);
        p.textMuted = D2D1::ColorF(0.49f, 0.54f, 0.66f, 1.0f);
        p.shadow = D2D1::ColorF(0.0f, 0.01f, 0.04f, 0.56f);
    }
    return p;
}

std::wstring GetFileNameNoExt(const std::wstring& path) {
    const wchar_t* name = PathFindFileNameW(path.c_str());
    std::wstring s = name ? name : path;
    size_t dot = s.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) s.resize(dot);
    return s;
}

std::wstring GetParentFolderName(const std::wstring& path) {
    std::wstring s = path;
    size_t slash = s.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return L"";
    s.resize(slash);
    const wchar_t* name = PathFindFileNameW(s.c_str());
    return name ? name : L"";
}

std::wstring StripQuotes(std::wstring s) {
    s = Trim(s);
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = Trim(s.substr(1, s.size() - 2));
    }
    return s;
}

bool IsSupportedAudioFile(const std::wstring& name) {
    size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    std::wstring ext = ToLower(name.substr(dot));
    return ext == L".mp3" || ext == L".wav" || ext == L".flac" ||
           ext == L".m4a" || ext == L".aac" || ext == L".ogg" ||
           ext == L".opus" || ext == L".wma" || ext == L".aiff" ||
           ext == L".aif" || ext == L".alac" || ext == L".mka" ||
           ext == L".m4b";
}

void ScanMusicFolderRecursiveImpl(const std::wstring& folder,
                                  int depth,
                                  std::set<std::wstring>& visited,
                                  std::vector<std::wstring>& out) {
    if (depth > kMaxScanDepth || (int)out.size() >= kMaxTracks) return;
    std::wstring norm = StripQuotes(folder);
    while (norm.size() > 3 && (norm.back() == L'\\' || norm.back() == L'/'))
        norm.pop_back();
    if (norm.empty()) return;

    std::wstring normKey = ToLower(norm);
    if (!visited.insert(normKey).second) return;

    std::wstring base = norm;
    if (!base.empty() && base.back() != L'\\' && base.back() != L'/')
        base.push_back(L'\\');
    std::wstring pattern = base + L"*";

    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW(pattern.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0)
            continue;
        std::wstring full = base + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            // Allow OneDrive/cloud reparse points; visited set stops symlink loops.
            ScanMusicFolderRecursiveImpl(full, depth + 1, visited, out);
        } else {
            if (IsSupportedAudioFile(fd.cFileName)) {
                out.push_back(full);
                if ((int)out.size() >= kMaxTracks) break;
            }
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

void ScanMusicFolderRecursive(const std::wstring& folder,
                              int depth,
                              std::vector<std::wstring>& out) {
    std::set<std::wstring> visited;
    ScanMusicFolderRecursiveImpl(folder, depth, visited, out);
}

int64_t SystemTimeToEpochSec(const SYSTEMTIME& st) {
    FILETIME ft{};
    if (!SystemTimeToFileTime(&st, &ft)) return 0;
    ULARGE_INTEGER uli{};
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    constexpr uint64_t kDiff = 116444736000000000ULL;
    if (uli.QuadPart < kDiff) return 0;
    return (int64_t)((uli.QuadPart - kDiff) / 10000000ULL);
}

int64_t LocalNowEpochSec() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    return SystemTimeToEpochSec(st);
}

SYSTEMTIME EpochSecToSystemTime(int64_t epoch) {
    ULARGE_INTEGER uli{};
    uli.QuadPart = (uint64_t)epoch * 10000000ULL + 116444736000000000ULL;
    FILETIME ft{};
    ft.dwLowDateTime = uli.LowPart;
    ft.dwHighDateTime = uli.HighPart;
    SYSTEMTIME st{};
    FileTimeToSystemTime(&ft, &st);
    return st;
}

int DateKey(int y, int m, int d) { return y * 10000 + m * 100 + d; }

int CurrentLogicalDayKey(int resetHour) {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    int64_t ep = SystemTimeToEpochSec(st);
    if (st.wHour < std::clamp(resetHour, 0, 23)) {
        ep -= 86400;
        st = EpochSecToSystemTime(ep);
    }
    return DateKey(st.wYear, st.wMonth, st.wDay);
}

int64_t DaysBetweenDateKeys(int earlier, int later) {
    SYSTEMTIME s1{}, s2{};
    s1.wYear = (WORD)(earlier / 10000);
    s1.wMonth = (WORD)((earlier / 100) % 100);
    s1.wDay = (WORD)(earlier % 100);
    s1.wHour = 12;
    s2.wYear = (WORD)(later / 10000);
    s2.wMonth = (WORD)((later / 100) % 100);
    s2.wDay = (WORD)(later % 100);
    s2.wHour = 12;
    return (SystemTimeToEpochSec(s2) - SystemTimeToEpochSec(s1)) / 86400;
}

int64_t MinuteKey(const SYSTEMTIME& st) {
    return (int64_t)st.wYear * 100000000LL + (int64_t)st.wMonth * 1000000LL +
           (int64_t)st.wDay * 10000LL + (int64_t)st.wHour * 100LL +
           (int64_t)st.wMinute;
}

// Safely extracts 100-nanosecond media time from MFPlay PROPVARIANT.
// MFPlay GetDuration returns VT_UI8 (21), while GetPosition returns VT_I8 (20)!
bool PropVarTo100ns(const PROPVARIANT& pv, LONGLONG* out) {
    if (!out) return false;
    if (pv.vt == VT_I8) {
        *out = pv.hVal.QuadPart;
        return true;
    }
    if (pv.vt == VT_UI8) {
        *out = (LONGLONG)pv.uhVal.QuadPart;
        return true;
    }
    return false;
}

std::wstring FormatDurationMMSS(double seconds) {
    if (seconds < 0) seconds = 0;
    int64_t total = (int64_t)std::floor(seconds + 0.0001);
    int64_t hrs = total / 3600;
    int64_t mins = (total % 3600) / 60;
    int64_t secs = total % 60;
    wchar_t buf[64];
    if (hrs > 0)
        swprintf(buf, 64, L"%lld:%02lld:%02lld", (long long)hrs,
                 (long long)mins, (long long)secs);
    else
        swprintf(buf, 64, L"%02lld:%02lld", (long long)mins, (long long)secs);
    return buf;
}

std::wstring FormatTimeHM(int hour, int minute, bool use24h) {
    wchar_t buf[32];
    if (use24h) {
        swprintf(buf, 32, L"%02d:%02d", hour, minute);
    } else {
        int h12 = hour % 12;
        if (h12 == 0) h12 = 12;
        swprintf(buf, 32, L"%d:%02d %ls", h12, minute,
                 hour >= 12 ? L"PM" : L"AM");
    }
    return buf;
}

std::wstring FormatRelativeCountdown(int64_t diffSec) {
    if (diffSec <= 0) return L"now";
    if (diffSec < 60) return L"<1m";
    int64_t mins = (diffSec + 59) / 60;
    if (mins < 60) return L"in " + std::to_wstring(mins) + L"m";
    int64_t hrs = mins / 60;
    int64_t remM = mins % 60;
    if (hrs < 24) {
        if (remM == 0) return L"in " + std::to_wstring(hrs) + L"h";
        return L"in " + std::to_wstring(hrs) + L"h " + std::to_wstring(remM) +
               L"m";
    }
    int64_t days = hrs / 24;
    return L"in " + std::to_wstring(days) + L"d";
}

std::wstring FormatDateShort(int y, int m, int d) {
    static const wchar_t* kMonths[] = {L"Jan", L"Feb", L"Mar", L"Apr",
                                       L"May", L"Jun", L"Jul", L"Aug",
                                       L"Sep", L"Oct", L"Nov", L"Dec"};
    if (m < 1 || m > 12) return L"";
    wchar_t buf[32];
    swprintf(buf, 32, L"%ls %d", kMonths[m - 1], d);
    return buf;
}

std::wstring FormatDaysMask(uint8_t mask) {
    if ((mask & 0x7F) == 0x7F) return L"Daily";
    if ((mask & 0x7F) == 0x3E) return L"Weekdays";
    if ((mask & 0x7F) == 0x41) return L"Weekends";
    static const wchar_t* kDayShort[] = {L"Sun", L"Mon", L"Tue", L"Wed",
                                         L"Thu", L"Fri", L"Sat"};
    std::wstring out;
    for (int i = 0; i < 7; ++i) {
        if (mask & (1 << i)) {
            if (!out.empty()) out += L", ";
            out += kDayShort[i];
        }
    }
    return out.empty() ? L"Once" : out;
}

int64_t NextOccurrenceEpoch(const AlarmItem& item, int64_t nowEpoch) {
    if (!item.enabled) return -1;
    if (item.snoozeUntilEpoch > nowEpoch) return item.snoozeUntilEpoch;
    if (!item.isAlarm) {
        SYSTEMTIME st{};
        st.wYear = (WORD)item.year;
        st.wMonth = (WORD)item.month;
        st.wDay = (WORD)item.day;
        st.wHour = (WORD)item.hour;
        st.wMinute = (WORD)item.minute;
        int64_t ep = SystemTimeToEpochSec(st);
        return ep >= nowEpoch - 59 ? ep : -1;
    }
    SYSTEMTIME nowSt = EpochSecToSystemTime(nowEpoch);
    uint8_t mask = item.daysMask & 0x7F;
    if (mask == 0) mask = 0x7F;
    for (int offset = 0; offset < 8; ++offset) {
        SYSTEMTIME cand = EpochSecToSystemTime(nowEpoch + offset * 86400);
        cand.wHour = (WORD)item.hour;
        cand.wMinute = (WORD)item.minute;
        cand.wSecond = 0;
        cand.wMilliseconds = 0;
        // Recompute weekday cleanly by round-tripping through FILETIME.
        int64_t ep = SystemTimeToEpochSec(cand);
        SYSTEMTIME norm = EpochSecToSystemTime(ep);
        if (!(mask & (1 << norm.wDayOfWeek))) continue;
        if (ep >= nowEpoch) return ep;
        if (offset == 0 && norm.wHour == nowSt.wHour &&
            norm.wMinute == nowSt.wMinute)
            return ep;
    }
    return -1;
}

std::wstring GetStorageFilePath() {
    wchar_t dir[MAX_PATH * 2]{};
    size_t len = Wh_GetModStoragePath(dir, MAX_PATH * 2);
    if (len == 0) {
        if (GetEnvironmentVariableW(L"APPDATA", dir, MAX_PATH * 2) > 0) {
            wcscat_s(dir, L"\\WindowsDynamicIsland");
        } else {
            return {};
        }
    }
    CreateDirectoryW(dir, nullptr);
    std::wstring p = dir;
    if (!p.empty() && p.back() != L'\\' && p.back() != L'/') p.push_back(L'\\');
    p += L"state.tsv";
    return p;
}

// ============================================================================
// Synthesized Gentle Audio Chimes (In-Memory PCM WAV)
// ============================================================================

struct SoundBank {
    std::vector<BYTE> chime;
    std::vector<BYTE> bell;
    std::vector<BYTE> pulse;

    static void AppendWavHeader(std::vector<BYTE>& buf,
                                uint32_t sampleRate,
                                uint32_t numSamples) {
        uint32_t dataSize = numSamples * 2;
        uint32_t chunkSize = 36 + dataSize;
        uint32_t byteRate = sampleRate * 2;
        uint16_t blockAlign = 2;
        uint16_t bitsPerSample = 16;
        uint16_t audioFmt = 1;
        uint16_t channels = 1;
        uint32_t sub1Size = 16;

        auto pushRaw = [&](const void* p, size_t n) {
            const BYTE* b = static_cast<const BYTE*>(p);
            buf.insert(buf.end(), b, b + n);
        };
        pushRaw("RIFF", 4);
        pushRaw(&chunkSize, 4);
        pushRaw("WAVEfmt ", 8);
        pushRaw(&sub1Size, 4);
        pushRaw(&audioFmt, 2);
        pushRaw(&channels, 2);
        pushRaw(&sampleRate, 4);
        pushRaw(&byteRate, 4);
        pushRaw(&blockAlign, 2);
        pushRaw(&bitsPerSample, 2);
        pushRaw("data", 4);
        pushRaw(&dataSize, 4);
    }

    static std::vector<BYTE> SynthNotes(
        const std::vector<std::tuple<double, double, double, double>>& notes,
        double totalSec) {
        // tuple: (startSec, freqHz, durationSec, gain)
        constexpr uint32_t kRate = 44100;
        uint32_t count = (uint32_t)(totalSec * kRate);
        std::vector<float> mix(count, 0.0f);
        for (const auto& [start, freq, dur, gain] : notes) {
            uint32_t s0 = (uint32_t)(start * kRate);
            uint32_t len = (uint32_t)(dur * kRate);
            for (uint32_t i = 0; i < len && (s0 + i) < count; ++i) {
                double t = (double)i / kRate;
                double attack = std::min(1.0, t / 0.012);
                double decay = std::exp(-t * (4.2 / dur));
                double env = attack * decay;
                double wave =
                    std::sin(2.0 * kPi * freq * t) +
                    0.30 * std::sin(2.0 * kPi * freq * 2.0 * t) *
                        std::exp(-t * 4.0) +
                    0.12 * std::sin(2.0 * kPi * freq * 3.0 * t) *
                        std::exp(-t * 7.0);
                mix[s0 + i] += (float)(wave * env * gain);
            }
        }
        std::vector<BYTE> wav;
        wav.reserve(44 + count * 2);
        AppendWavHeader(wav, kRate, count);
        for (float v : mix) {
            float c = std::clamp(v, -0.95f, 0.95f);
            int16_t s = (int16_t)(c * 32767.0f);
            wav.push_back((BYTE)(s & 0xFF));
            wav.push_back((BYTE)((s >> 8) & 0xFF));
        }
        return wav;
    }

    void Init() {
        // Warm C5-E5-G5 arpeggiated chime
        chime = SynthNotes(
            {
                {0.00, 523.25, 0.95, 0.28},
                {0.16, 659.25, 1.00, 0.26},
                {0.32, 783.99, 1.25, 0.24},
            },
            1.65);
        // Resonant glass bell (double strike)
        bell = SynthNotes(
            {
                {0.00, 880.00, 1.10, 0.26},
                {0.00, 1318.51, 0.70, 0.14},
                {0.55, 880.00, 1.20, 0.24},
                {0.55, 1318.51, 0.75, 0.12},
            },
            1.80);
        // Crisp upbeat alarm motif
        pulse = SynthNotes(
            {
                {0.00, 698.46, 0.22, 0.30},
                {0.20, 880.00, 0.22, 0.30},
                {0.40, 1046.50, 0.34, 0.32},
                {0.82, 698.46, 0.22, 0.28},
                {1.02, 880.00, 0.22, 0.28},
                {1.22, 1046.50, 0.42, 0.30},
            },
            1.70);
    }

    void Play(int tone, bool enabled) const {
        if (!enabled || tone == (int)SoundTone::Mute) return;
        const std::vector<BYTE>* buf = nullptr;
        switch ((SoundTone)tone) {
            case SoundTone::Chime: buf = &chime; break;
            case SoundTone::Bell: buf = &bell; break;
            case SoundTone::Pulse: buf = &pulse; break;
            case SoundTone::System:
                MessageBeep(MB_ICONASTERISK);
                return;
            default: return;
        }
        if (buf && !buf->empty()) {
            PlaySoundW(reinterpret_cast<LPCWSTR>(buf->data()), nullptr,
                       SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
        }
    }

    void Stop() const { PlaySoundW(nullptr, nullptr, 0); }
};

// ============================================================================
// MFPlay Callback
// ============================================================================

class MediaCallback final : public IMFPMediaPlayerCallback {
public:
    explicit MediaCallback(HWND hwnd) : hwnd_(hwnd) {}

    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&refCount_);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG c = InterlockedDecrement(&refCount_);
        if (c == 0) delete this;
        return c;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) ||
            IsEqualIID(riid, kIID_IMFPMediaPlayerCallback)) {
            *ppv = static_cast<IMFPMediaPlayerCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    void STDMETHODCALLTYPE OnMediaPlayerEvent(MFP_EVENT_HEADER* pHdr) override {
        if (!pHdr || !IsWindow(hwnd_)) return;
        switch (pHdr->eEventType) {
            case MFP_EVENT_TYPE_MEDIAITEM_CREATED: {
                auto* ev = reinterpret_cast<MFP_MEDIAITEM_CREATED_EVENT*>(pHdr);
                if (FAILED(pHdr->hrEvent) || !ev->pMediaItem) {
                    PostMessageW(hwnd_, WM_APP_MEDIA_ERROR, 0,
                                 (LPARAM)pHdr->hrEvent);
                    return;
                }
                DWORD_PTR gen = 0;
                ev->pMediaItem->GetUserData(&gen);
                ev->pMediaItem->AddRef();
                PostMessageW(hwnd_, WM_APP_MEDIA_CREATED, (WPARAM)gen,
                             reinterpret_cast<LPARAM>(ev->pMediaItem));
                break;
            }
            case MFP_EVENT_TYPE_MEDIAITEM_SET: {
                PostMessageW(hwnd_, WM_APP_MEDIA_SET, 0, (LPARAM)pHdr->hrEvent);
                break;
            }
            case MFP_EVENT_TYPE_PLAYBACK_ENDED: {
                PostMessageW(hwnd_, WM_APP_MEDIA_ENDED, 0, 0);
                break;
            }
            case MFP_EVENT_TYPE_ERROR: {
                PostMessageW(hwnd_, WM_APP_MEDIA_ERROR, 1,
                             (LPARAM)pHdr->hrEvent);
                break;
            }
            default: break;
        }
    }

private:
    long refCount_ = 1;
    HWND hwnd_ = nullptr;
};

// ============================================================================
// Settings Loading Helper
// ============================================================================

void LoadSettingsFromWindhawk() {
    Settings s{};
    PCWSTR pos = Wh_GetStringSetting(L"position");
    if (pos) {
        if (wcscmp(pos, L"top-left") == 0)
            s.position = PositionAnchor::TopLeft;
        else if (wcscmp(pos, L"top-right") == 0)
            s.position = PositionAnchor::TopRight;
        else if (wcscmp(pos, L"bottom-center") == 0)
            s.position = PositionAnchor::BottomCenter;
        else
            s.position = PositionAnchor::TopCenter;
        Wh_FreeStringSetting(pos);
    }

    PCWSTR mon = Wh_GetStringSetting(L"monitor");
    if (mon) {
        s.useCursorMonitor = (wcscmp(mon, L"cursor") == 0);
        Wh_FreeStringSetting(mon);
    }

    s.offsetX = std::clamp(Wh_GetIntSetting(L"offsetX"), -2000, 2000);
    s.offsetY = std::clamp(Wh_GetIntSetting(L"offsetY"), -2000, 2000);
    int rawScale = Wh_GetIntSetting(L"scale");
    s.scalePct = (rawScale == 0) ? 100 : std::clamp(rawScale, 75, 150);

    PCWSTR theme = Wh_GetStringSetting(L"theme");
    if (theme) {
        if (wcscmp(theme, L"slate") == 0)
            s.theme = ThemeKind::Slate;
        else if (wcscmp(theme, L"light") == 0)
            s.theme = ThemeKind::Light;
        else
            s.theme = ThemeKind::Obsidian;
        Wh_FreeStringSetting(theme);
    }

    PCWSTR acc = Wh_GetStringSetting(L"accentColor");
    s.accent = ParseHexColor(acc, D2D1::ColorF(0.369f, 0.620f, 1.0f, 1.0f));
    if (acc) Wh_FreeStringSetting(acc);

    s.opacityPct = Wh_GetIntSetting(L"opacity");
    if (s.opacityPct < 60 || s.opacityPct > 100) s.opacityPct = 94;

    int rawDamp = Wh_GetIntSetting(L"springDamping");
    s.springDampingPct = (rawDamp == 0) ? 58 : std::clamp(rawDamp, 15, 100);

    s.use24HourClock = Wh_GetIntSetting(L"use24HourClock") != 0;
    s.showSeconds = Wh_GetIntSetting(L"showSeconds") != 0;
    s.hideInFullscreen = Wh_GetIntSetting(L"hideInFullscreen") != 0;
    s.autoCollapseOnClickOutside =
        Wh_GetIntSetting(L"autoCollapseOnClickOutside") != 0;

    PCWSTR defMusic = Wh_GetStringSetting(L"defaultMusicFolder");
    if (defMusic) {
        s.defaultMusicFolder = StripQuotes(defMusic);
        Wh_FreeStringSetting(defMusic);
    }

    int rawFocus = Wh_GetIntSetting(L"defaultFocusMinutes");
    s.defaultFocusMinutes = (rawFocus == 0) ? 25 : std::clamp(rawFocus, 1, 180);
    int rawShort = Wh_GetIntSetting(L"defaultShortBreakMinutes");
    s.defaultShortBreakMinutes =
        (rawShort == 0) ? 5 : std::clamp(rawShort, 1, 60);
    int rawLong = Wh_GetIntSetting(L"defaultLongBreakMinutes");
    s.defaultLongBreakMinutes =
        (rawLong == 0) ? 15 : std::clamp(rawLong, 1, 60);
    s.dailyResetHour = std::clamp(Wh_GetIntSetting(L"dailyResetHour"), 0, 23);
    s.enableSound = Wh_GetIntSetting(L"enableSound") != 0;
    s.enableSystemNotifications =
        Wh_GetIntSetting(L"enableSystemNotifications") != 0;

    std::lock_guard<std::mutex> lk(g_settingsMutex);
    g_settings = s;
}

Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lk(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// DynamicIslandApp
// ============================================================================

class DynamicIslandApp {
public:
    DynamicIslandApp() = default;
    ~DynamicIslandApp() { Shutdown(); }

    bool Init(HINSTANCE hInst);
    void Shutdown();
    LRESULT HandleMessage(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    bool IsAnimating() const { return animating_; }
    double FrameIntervalSec() const { return frameIntervalSec_; }
    void StepAnimationFrame();

private:
    // Window & Surface
    HWND hwnd_ = nullptr;
    HINSTANCE hInst_ = nullptr;
    Settings settings_{};
    ThemePalette pal_{};
    float dpiScale_ = 1.0f;
    float uiScale_ = 1.0f;
    bool hiddenForFullscreen_ = false;
    bool trayIconAdded_ = false;
    bool modalDialogOpen_ = false;
    bool contextMenuOpen_ = false;
    ULONGLONG hoverLeaveTick_ = 0;
    ULONGLONG lastTypingTick_ = 0;
    bool shrinkingWaitLeave_ = false;

    // Anchor rect in physical screen coords
    RECT monitorRect_ = {0, 0, 1920, 1080};
    int wndX_ = 0, wndY_ = 0, wndW_ = 0, wndH_ = 0;

    // Animation state (logical DIPs)
    bool expanded_ = false;
    bool uNotch_ = false;
    bool pinned_ = false;
    bool hoveredPill_ = false;
    bool hoveredNotch_ = false;
    float curW_ = 150.0f, curH_ = kPillH, curR_ = kPillRadius;
    float targetW_ = 150.0f, targetH_ = kPillH, targetR_ = kPillRadius;
    float curTopFlat_ = 0.0f, targetTopFlat_ = 0.0f;
    float curEdgeOffset_ = 10.0f, targetEdgeOffset_ = 10.0f;
    float curShadowAmt_ = 1.0f, targetShadowAmt_ = 1.0f;
    SpringVal springW_{150.0f, 0.0f, 150.0f};
    SpringVal springH_{kPillH, 0.0f, kPillH};
    SpringVal springR_{kPillRadius, 0.0f, kPillRadius};
    SpringVal springTopFlat_{0.0f, 0.0f, 0.0f};
    SpringVal springEdgeOffset_{10.0f, 0.0f, 10.0f};
    SpringVal springShadow_{1.0f, 0.0f, 1.0f};
    SpringVal springHover_{0.0f, 0.0f, 0.0f};
    SpringVal springTabIdx_{0.0f, 0.0f, 0.0f};
    SpringVal springMusicGlow_{0.0f, 0.0f, 0.0f};
    SpringVal springTimerGlow_{0.0f, 0.0f, 0.0f};
    float animPhase_ = 0.0f;  // eq & pulse
    float contentAlpha_ = 0.0f;
    float pillAlpha_ = 1.0f;
    float notchAlpha_ = 0.0f;
    bool animating_ = false;
    int64_t qpcFreq_ = 0;
    int64_t lastAnimQpc_ = 0;
    double frameIntervalSec_ = 1.0 / 60.0;

    // Active tab & UI state
    TabId activeTab_ = TabId::Time;
    std::vector<HitZone> hitZones_;
    int hotZoneIdx_ = -1;
    int lastClickZoneIdx_ = -1;
    HitAction lastClickAction_ = HitAction::None;
    int lastClickP1_ = 0;
    ULONGLONG lastClickTick_ = 0;

    // Dragging state (seek / volume / scrollbar)
    bool draggingSeek_ = false;
    bool draggingVolume_ = false;
    bool draggingScrollbar_ = false;
    int dragScrollId_ = -1;
    float dragScrollGrabOffset_ = 0.0f;
    float lastSeekRatio_ = 0.0f;
    ULONGLONG seekGraceUntilTick_ = 0;
    D2D1_RECT_F activeSeekRect_ = {};
    D2D1_RECT_F activeVolRect_ = {};
    struct ScrollMeta {
        D2D1_RECT_F track = {};
        float thumbH = 28.0f;
        float maxScroll = 0.0f;
    };
    ScrollMeta scrollMeta_[5] = {};
    enum ScrollId {
        SCROLL_MUSIC = 0,
        SCROLL_PLAYLIST = 1,
        SCROLL_TODO = 2,
        SCROLL_MUSTS = 3,
        SCROLL_ALARMS = 4,
    };

    // Inputs
    InputId activeInput_ = InputId::None;
    bool caretVisible_ = true;
    int editingTodoId_ = 0;
    int editingMustId_ = 0;
    int renamingPlaylistIdx_ = -1;
    TextInputState inTodoAdd_{L"", L"Add a task...", 0, 0, 0, 140};
    TextInputState inTodoEdit_{L"", L"Edit task...", 0, 0, 0, 140};
    TextInputState inMustAdd_{L"", L"Add a daily habit or must...", 0, 0, 0,
                              120};
    TextInputState inMustEdit_{L"", L"Edit habit...", 0, 0, 0, 120};
    TextInputState inPlaylistNew_{L"", L"New playlist name...", 0, 0, 0, 48};
    TextInputState inPlaylistRename_{L"", L"Rename playlist...", 0, 0, 0, 48};
    TextInputState inAlarmTitle_{L"", L"Reminder title...", 0, 0, 0, 80};

    // Scrolling offsets + smooth targets for Precision Touchpad inertia
    float scrollMusic_ = 0.0f;
    float scrollPlaylist_ = 0.0f;
    float scrollTodo_ = 0.0f;
    float scrollMusts_ = 0.0f;
    float scrollAlarms_ = 0.0f;
    float scrollTarget_[5] = {};
    float maxScrollMusic_ = 0.0f;
    float maxScrollPlaylist_ = 0.0f;
    float maxScrollTodo_ = 0.0f;
    float maxScrollMusts_ = 0.0f;
    float maxScrollAlarms_ = 0.0f;

    // D2D / DWrite / DIB (reusable high-water-mark buffer — zero per-frame realloc!)
    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<IDWriteFactory> dwFactory_;
    ComPtr<ID2D1DCRenderTarget> rt_;
    ComPtr<ID2D1SolidColorBrush> brush_;
    ComPtr<ID2D1StrokeStyle> roundStroke_;
    ComPtr<IDWriteTypography> tabularTypo_;
    std::wstring fontFamily_ = L"Segoe UI";
    std::map<uint32_t, ComPtr<IDWriteTextFormat>> textFormats_;
    HDC memDC_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBmp_ = nullptr;
    void* dibBits_ = nullptr;
    int dibCapW_ = 0, dibCapH_ = 0;
    int tickSubCount_ = 0;
    D2D1_RECT_F alarmHourRect_ = {};
    D2D1_RECT_F alarmMinRect_ = {};

    // Audio Chimes
    SoundBank sounds_;
    void PlaceCaretAtPoint(TextInputState& st, float x);

    // Module 2: Music Player
    ComPtr<IMFPMediaPlayer> player_;
    MediaCallback* mediaCallback_ = nullptr;
    bool mfStarted_ = false;
    std::wstring musicFolder_;
    std::vector<std::wstring> folderTracks_;
    std::vector<PlaylistData> playlists_;  // [0] is always "Favorites"
    int activePlaylistIdx_ = -1;           // -1 = Folder, >=0 = playlists_[idx]
    bool playlistDrawerOpen_ = false;
    int addToPlaylistTrackIdx_ = -1;
    std::wstring currentTrackPath_;
    int currentTrackIndex_ = -1;  // inside active list (or -1)
    bool isPlaying_ = false;
    bool isPaused_ = false;
    bool pendingAutoPlay_ = false;
    uint64_t loadGen_ = 0;
    double trackPosSec_ = 0.0;
    double trackDurSec_ = 0.0;
    float volume_ = 0.72f;
    bool muted_ = false;
    bool shuffle_ = false;
    RepeatMode repeatMode_ = RepeatMode::All;
    std::wstring musicStatusMsg_;
    std::mt19937 rng_{std::random_device{}()};

    // Module 3: Todo List
    std::vector<TodoItem> todos_;
    int nextTodoId_ = 1;
    TodoFilter todoFilter_ = TodoFilter::All;

    // Module 4: Daily Musts
    std::vector<MustItem> musts_;
    int nextMustId_ = 1;
    int lastMustResetDay_ = 0;

    // Module 5: Focus Timer
    FocusPhase focusPhase_ = FocusPhase::Focus;
    int focusDurMin_ = 25;
    int shortBreakMin_ = 5;
    int longBreakMin_ = 15;
    int focusRemainingSec_ = 25 * 60;
    int focusTotalSec_ = 25 * 60;
    bool focusRunning_ = false;
    bool focusStarted_ = false;  // true if running or paused mid-session
    bool focusAutoStart_ = false;
    int focusCycleDone_ = 0;
    int todayFocusDay_ = 0;
    int todayFocusSessions_ = 0;
    int todayFocusMinutes_ = 0;
    int64_t focusEndEpoch_ = 0;

    // Module 6: Reminders & Alarms
    std::vector<AlarmItem> alarms_;
    int nextAlarmId_ = 1;
    AlarmFilter alarmFilter_ = AlarmFilter::All;
    AlarmFormState alarmForm_{};
    ActiveAlert activeAlert_{};

    // Lifecycle & graphics
    bool CreateGraphics();
    void EnsureDIB(int w, int h);
    IDWriteTextFormat* GetTextFormat(float size,
                                     DWRITE_FONT_WEIGHT weight,
                                     DWRITE_TEXT_ALIGNMENT align,
                                     bool tabular = false,
                                     bool ellipsis = true);
    void ApplySettings(bool firstTime);
    void UpdateMonitorRect();
    void UpdateRefreshRate();
    void ComputeTargetGeometry();
    void UpdateWindowPosition();
    void StartAnim();
    void SetExpanded(bool expand, bool switchHome = false);
    void ToggleUNotch();
    void SetUNotch(bool notch);
    void SetNoActivateStyle(bool noActivate);
    void FocusForInput(InputId id);
    TextInputState* GetInput(InputId id);
    void EnsureTrayIcon();
    void EnsureTopmost();
    bool IsCursorOverCard(int marginPx) const;
    void CheckHoverCollapse();
    void ShowSystemNotification(const std::wstring& title,
                                const std::wstring& body);
    void CheckFullscreen();
    void ShowContextMenu(POINT screenPt);

    // Persistence
    void LoadState();
    void SaveState();

    // Daily rollovers & clocks
    void CheckDailyRollover();
    void TickSecond();
    void CheckAlarms();
    void TriggerAlert(AlertKind kind,
                      int alarmId,
                      const std::wstring& title,
                      const std::wstring& subtitle,
                      int tone,
                      FocusPhase phase = FocusPhase::Focus);
    void DismissAlert();
    void SnoozeAlert();
    int FindSoonestUpcomingAlarm(int64_t* outDiffSec,
                                 bool onlyWithin15m = false) const;

    // Music helpers
    void InitMediaPlayer();
    void ShutdownMediaPlayer();
    void ScanFolder(const std::wstring& folder, bool preserveCurrent = true);
    void PromptPickFolder();
    const std::vector<std::wstring>& GetActiveTrackList() const;
    std::wstring GetActivePlaylistName() const;
    bool IsFavorite(const std::wstring& path) const;
    void ToggleFavorite(const std::wstring& path);
    void PlayTrackByPath(const std::wstring& path, bool autoPlay = true);
    void PlayTrackAtIndex(int idx);
    void TogglePlayPause();
    void PlayNext(bool fromAutoEnd);
    void PlayPrev();
    void SeekRatio(float ratio, bool commitToPlayer = true);
    void SetVolumeRatio(float ratio);
    void ToggleMute();
    void UpdatePlaybackPosition();
    void SetScrollDirect(int scrollId, float val);
    void AddScrollDelta(int scrollId, float deltaPx);
    float* ScrollPtr(int scrollId);
    float ScrollMax(int scrollId) const;
    int ActiveListScrollId() const;

    // Focus helpers
    int PhaseDurationSec(FocusPhase ph) const;
    void SetFocusPhase(FocusPhase ph, bool keepRunning = false);
    void AdjustFocusMinutes(int delta);
    void ToggleFocus();
    void ResetFocus();
    void SkipFocusPhase();
    void CompleteFocusPhase();

    // Alarm form helpers
    void OpenAlarmForm(int editId);
    void SaveAlarmForm();

    // Hit / input handling
    void OnLButtonDown(float x, float y);
    void OnLButtonUp(float x, float y);
    void OnMButtonDown();
    void OnMouseMove(float x, float y);
    void OnMouseWheel(float x, float y, int delta);
    void OnKeyDown(UINT vk);
    void OnChar(wchar_t ch);
    void ExecuteHitAction(const HitZone& hz, bool isDoubleClick);
    void CopyToClipboard(const std::wstring& s);
    std::wstring PasteFromClipboard();

    // Rendering
    void Render();
    void BuildIslandGeometry(D2D1_RECT_F card,
                             float radius,
                             float topFlat,
                             ComPtr<ID2D1Geometry>& outGeo);
    void DrawUNotchContent(D2D1_RECT_F card);
    void DrawPillContent(D2D1_RECT_F card);
    void DrawAlertContent(D2D1_RECT_F card);
    void DrawDashboardContent(D2D1_RECT_F card);
    void DrawTabBar(D2D1_RECT_F card);
    void DrawTimeTab(D2D1_RECT_F area);
    void DrawMusicTab(D2D1_RECT_F area);
    void DrawTodoTab(D2D1_RECT_F area);
    void DrawMustsTab(D2D1_RECT_F area);
    void DrawFocusTab(D2D1_RECT_F area);
    void DrawAlarmsTab(D2D1_RECT_F area);

    // Draw primitives
    D2D1_COLOR_F TabAccent(TabId tab) const;
    void AddHit(D2D1_RECT_F r,
                HitAction a,
                int p1 = 0,
                int p2 = 0,
                const std::wstring& s = L"");
    bool IsHot(HitAction a, int p1 = 0, int p2 = 0) const;
    void FillRound(D2D1_RECT_F r, float rad, D2D1_COLOR_F c);
    void StrokeRound(D2D1_RECT_F r,
                     float rad,
                     D2D1_COLOR_F c,
                     float stroke = 1.0f);
    void DrawTextStr(const std::wstring& text,
                     D2D1_RECT_F r,
                     float size,
                     DWRITE_FONT_WEIGHT weight,
                     D2D1_COLOR_F c,
                     DWRITE_TEXT_ALIGNMENT halign = DWRITE_TEXT_ALIGNMENT_LEADING,
                     DWRITE_PARAGRAPH_ALIGNMENT valign =
                         DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                     bool tabular = false,
                     bool ellipsis = true);
    void DrawInputBox(D2D1_RECT_F r, InputId id, TextInputState& st);
    void DrawEqualizer(float cx, float cy, float h, D2D1_COLOR_F c, bool anim);
    void DrawArcRing(float cx,
                     float cy,
                     float radius,
                     float stroke,
                     float progress,
                     D2D1_COLOR_F trackC,
                     D2D1_COLOR_F progC,
                     bool glow = false);
    void DrawScrollbar(D2D1_RECT_F area,
                       float scroll,
                       float maxScroll,
                       int scrollId);
    void DrawIcon(int iconId,
                  float cx,
                  float cy,
                  float sz,
                  D2D1_COLOR_F c,
                  float stroke = 1.55f);
    void DrawPillButton(D2D1_RECT_F r,
                        const std::wstring& label,
                        bool primary,
                        bool hot,
                        D2D1_COLOR_F accent,
                        float fontSize = 11.5f);
    void DrawToggleSwitch(D2D1_RECT_F r, bool on, bool hot);
};

// Icon IDs for crisp vector icons
enum IconId {
    ICON_CLOCK = 1,
    ICON_MUSIC,
    ICON_TODO,
    ICON_MUST,
    ICON_FOCUS,
    ICON_BELL,
    ICON_PIN,
    ICON_CHEVRON_UP,
    ICON_PLAY,
    ICON_PAUSE,
    ICON_PREV,
    ICON_NEXT,
    ICON_SHUFFLE,
    ICON_REPEAT,
    ICON_REPEAT_ONE,
    ICON_VOL_ON,
    ICON_VOL_OFF,
    ICON_FOLDER,
    ICON_PLUS,
    ICON_MINUS,
    ICON_CLOSE,
    ICON_CHECK,
    ICON_EDIT,
    ICON_TRASH,
    ICON_RESET,
    ICON_SKIP,
    ICON_HEART,
    ICON_HEART_FILL,
    ICON_FLAME,
    ICON_LIST,
    ICON_UP,
    ICON_DOWN,
    ICON_CHEVRON_LEFT,
    ICON_CHEVRON_RIGHT,
    ICON_ALARM_RING,
};

// ============================================================================
// Window Procedure Bridge
// ============================================================================

LRESULT CALLBACK IslandWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    auto* app = reinterpret_cast<DynamicIslandApp*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (app) return app->HandleMessage(hwnd, msg, wp, lp);
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ============================================================================
// Lifecycle & Graphics
// ============================================================================

bool DynamicIslandApp::Init(HINSTANCE hInst) {
    hInst_ = hInst;
    sounds_.Init();

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = IslandWndProc;
    wc.hInstance = hInst_;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.lpszClassName = kWndClassName;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;

    if (!CreateGraphics()) return false;

    LoadSettingsFromWindhawk();
    settings_ = GetSettingsSnapshot();
    pal_ = BuildPalette(settings_);

    // Ensure Favorites playlist always exists as index 0
    playlists_.clear();
    playlists_.push_back({L"Favorites", {}});

    LoadState();

    // If no folder saved yet, use default setting folder
    if (musicFolder_.empty() && !settings_.defaultMusicFolder.empty()) {
        musicFolder_ = settings_.defaultMusicFolder;
    }
    if (!musicFolder_.empty() && PathFileExistsW(musicFolder_.c_str())) {
        ScanFolder(musicFolder_, true);
    }

    CheckDailyRollover();

    UpdateMonitorRect();
    uiScale_ = dpiScale_ * (settings_.scalePct / 100.0f);

    DWORD exStyle = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                    WS_EX_NOACTIVATE;
    hwnd_ = CreateWindowExW(exStyle, kWndClassName, L"Windows Dynamic Island",
                            WS_POPUP, 0, 0, 200, 100, nullptr, nullptr, hInst_,
                            this);
    if (!hwnd_) return false;
    g_hwnd.store(hwnd_);

    InitMediaPlayer();

    LARGE_INTEGER fq{};
    QueryPerformanceFrequency(&fq);
    qpcFreq_ = fq.QuadPart > 0 ? fq.QuadPart : 10000000;
    UpdateRefreshRate();

    ComputeTargetGeometry();
    curW_ = targetW_;
    curH_ = targetH_;
    curR_ = targetR_;
    curTopFlat_ = targetTopFlat_;
    curEdgeOffset_ = targetEdgeOffset_;
    curShadowAmt_ = targetShadowAmt_;
    springW_.Snap(targetW_);
    springH_.Snap(targetH_);
    springR_.Snap(targetR_);
    springTopFlat_.Snap(targetTopFlat_);
    springEdgeOffset_.Snap(targetEdgeOffset_);
    springShadow_.Snap(targetShadowAmt_);
    springHover_.Snap(0.0f);
    springTabIdx_.Snap((float)activeTab_);
    springMusicGlow_.Snap(isPlaying_ ? 1.0f : 0.0f);
    springTimerGlow_.Snap(focusRunning_ ? 1.0f : 0.0f);
    contentAlpha_ = expanded_ ? 1.0f : 0.0f;
    pillAlpha_ = (!expanded_ && !uNotch_) ? 1.0f : 0.0f;
    notchAlpha_ = uNotch_ ? 1.0f : 0.0f;

    UpdateWindowPosition();
    Render();
    SetWindowPos(hwnd_, HWND_TOPMOST, wndX_, wndY_, wndW_, wndH_,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);

    SetTimer(hwnd_, kTimerTickId, 250, nullptr);
    SetTimer(hwnd_, kTimerCaretId, 520, nullptr);
    return true;
}

void DynamicIslandApp::Shutdown() {
    if (hwnd_) {
        KillTimer(hwnd_, kTimerTickId);
        KillTimer(hwnd_, kTimerAnimId);
        KillTimer(hwnd_, kTimerCaretId);
        KillTimer(hwnd_, kTimerAlarmRepeatId);
        KillTimer(hwnd_, kTimerHoverId);
    }
    sounds_.Stop();
    SaveState();
    ShutdownMediaPlayer();

    if (trayIconAdded_ && hwnd_) {
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd_;
        nid.uID = kTrayIconId;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        trayIconAdded_ = false;
    }

    if (hwnd_) {
        g_hwnd.store(nullptr);
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }

    textFormats_.clear();
    tabularTypo_.Reset();
    roundStroke_.Reset();
    brush_.Reset();
    rt_.Reset();
    dwFactory_.Reset();
    d2dFactory_.Reset();

    if (memDC_) {
        if (oldBmp_) {
            SelectObject(memDC_, oldBmp_);
            oldBmp_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
            dibBits_ = nullptr;
            dibCapW_ = dibCapH_ = 0;
        }
        DeleteDC(memDC_);
        memDC_ = nullptr;
    }

    if (hInst_) {
        UnregisterClassW(kWndClassName, hInst_);
        hInst_ = nullptr;
    }
}

bool DynamicIslandApp::CreateGraphics() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 d2dFactory_.GetAddressOf())))
        return false;

    if (FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(dwFactory_.GetAddressOf()))))
        return false;

    // Pick Segoe UI Variable Text if installed (Windows 11), else Segoe UI
    ComPtr<IDWriteFontCollection> col;
    if (SUCCEEDED(dwFactory_->GetSystemFontCollection(col.GetAddressOf(),
                                                      FALSE))) {
        UINT32 idx = 0;
        BOOL exists = FALSE;
        if (SUCCEEDED(col->FindFamilyName(L"Segoe UI Variable Text", &idx,
                                          &exists)) &&
            exists) {
            fontFamily_ = L"Segoe UI Variable Text";
        } else if (SUCCEEDED(
                       col->FindFamilyName(L"Segoe UI", &idx, &exists)) &&
                   exists) {
            fontFamily_ = L"Segoe UI";
        }
    }

    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f);
    if (FAILED(d2dFactory_->CreateDCRenderTarget(&props, rt_.GetAddressOf())))
        return false;

    rt_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt_->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    if (FAILED(rt_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                          brush_.GetAddressOf())))
        return false;

    D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(
        D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND);
    d2dFactory_->CreateStrokeStyle(&sp, nullptr, 0,
                                   roundStroke_.GetAddressOf());

    if (SUCCEEDED(dwFactory_->CreateTypography(tabularTypo_.GetAddressOf()))) {
        DWRITE_FONT_FEATURE feat{};
        feat.nameTag = DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES;
        feat.parameter = 1;
        tabularTypo_->AddFontFeature(feat);
    }

    HDC screen = GetDC(nullptr);
    memDC_ = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    return memDC_ != nullptr;
}

void DynamicIslandApp::EnsureDIB(int w, int h) {
    if (w < 16) w = 16;
    if (h < 16) h = 16;
    // High-water-mark allocation: NEVER realloc/shrink during animations!
    if (dib_ && w <= dibCapW_ && h <= dibCapH_) return;

    int newCapW = std::max(dibCapW_, ((w + 63) / 64) * 64);
    int newCapH = std::max(dibCapH_, ((h + 63) / 64) * 64);
    // Reserve full dashboard headroom up front so morphing never reallocs
    int dashCapW = (int)std::ceil((kDashW + kShadowPad * 2.0f + 96.0f) * uiScale_);
    int dashCapH = (int)std::ceil((kDashH + kShadowPad * 2.0f + 96.0f) * uiScale_);
    newCapW = std::max(newCapW, ((dashCapW + 63) / 64) * 64);
    newCapH = std::max(newCapH, ((dashCapH + 63) / 64) * 64);

    if (oldBmp_) {
        SelectObject(memDC_, oldBmp_);
        oldBmp_ = nullptr;
    }
    if (dib_) {
        DeleteObject(dib_);
        dib_ = nullptr;
        dibBits_ = nullptr;
    }
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = newCapW;
    bmi.bmiHeader.biHeight = -newCapH;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    dib_ = CreateDIBSection(memDC_, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib_ && bits) {
        oldBmp_ = (HBITMAP)SelectObject(memDC_, dib_);
        dibBits_ = bits;
        dibCapW_ = newCapW;
        dibCapH_ = newCapH;
    }
}

void DynamicIslandApp::UpdateRefreshRate() {
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    int hz = 60;
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency >= 50 && dm.dmDisplayFrequency <= 240) {
        hz = std::clamp((int)dm.dmDisplayFrequency, 60, 144);
    }
    frameIntervalSec_ = 1.0 / (double)hz;
}

IDWriteTextFormat* DynamicIslandApp::GetTextFormat(float size,
                                                   DWRITE_FONT_WEIGHT weight,
                                                   DWRITE_TEXT_ALIGNMENT align,
                                                   bool tabular,
                                                   bool ellipsis) {
    uint32_t key = ((uint32_t)(size * 2.0f) & 0xFF) |
                   (((uint32_t)weight / 100) << 8) | ((uint32_t)align << 14) |
                   ((tabular ? 1u : 0u) << 18) | ((ellipsis ? 1u : 0u) << 19);
    auto it = textFormats_.find(key);
    if (it != textFormats_.end()) return it->second.Get();

    ComPtr<IDWriteTextFormat> fmt;
    if (FAILED(dwFactory_->CreateTextFormat(
            fontFamily_.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"", fmt.GetAddressOf()))) {
        return nullptr;
    }
    fmt->SetTextAlignment(align);
    fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (ellipsis) {
        DWRITE_TRIMMING trim{};
        trim.granularity = DWRITE_TRIMMING_GRANULARITY_CHARACTER;
        ComPtr<IDWriteInlineObject> ellipObj;
        dwFactory_->CreateEllipsisTrimmingSign(fmt.Get(),
                                               ellipObj.GetAddressOf());
        fmt->SetTrimming(&trim, ellipObj.Get());
    }
    IDWriteTextFormat* raw = fmt.Get();
    textFormats_[key] = std::move(fmt);
    return raw;
}

void DynamicIslandApp::UpdateMonitorRect() {
    POINT pt{0, 0};
    if (settings_.useCursorMonitor) GetCursorPos(&pt);
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        monitorRect_ = mi.rcMonitor;
    }

    // DPI for monitor (Windows 10+ GetDpiForMonitor via shcore if present)
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    HMODULE shcore = GetModuleHandleW(L"shcore.dll");
    if (!shcore) shcore = LoadLibraryW(L"shcore.dll");
    if (shcore) {
        auto fn = reinterpret_cast<GetDpiForMonitor_t>(
            GetProcAddress(shcore, "GetDpiForMonitor"));
        if (fn && SUCCEEDED(fn(hMon, 0, &dpiX, &dpiY))) {
            dpiScale_ = std::max(1.0f, dpiX / 96.0f);
            return;
        }
    }
    HDC hdc = GetDC(nullptr);
    dpiScale_ = std::max(1.0f, GetDeviceCaps(hdc, LOGPIXELSX) / 96.0f);
    ReleaseDC(nullptr, hdc);
}

void DynamicIslandApp::ApplySettings(bool firstTime) {
    Settings prev = settings_;
    settings_ = GetSettingsSnapshot();
    pal_ = BuildPalette(settings_);

    UpdateMonitorRect();
    uiScale_ = dpiScale_ * (settings_.scalePct / 100.0f);

    if (!firstTime) {
        if (!focusStarted_) {
            if (prev.defaultFocusMinutes != settings_.defaultFocusMinutes &&
                focusPhase_ == FocusPhase::Focus) {
                focusDurMin_ = settings_.defaultFocusMinutes;
                focusTotalSec_ = focusRemainingSec_ = focusDurMin_ * 60;
            }
            if (prev.defaultShortBreakMinutes !=
                    settings_.defaultShortBreakMinutes &&
                focusPhase_ == FocusPhase::ShortBreak) {
                shortBreakMin_ = settings_.defaultShortBreakMinutes;
                focusTotalSec_ = focusRemainingSec_ = shortBreakMin_ * 60;
            }
            if (prev.defaultLongBreakMinutes !=
                    settings_.defaultLongBreakMinutes &&
                focusPhase_ == FocusPhase::LongBreak) {
                longBreakMin_ = settings_.defaultLongBreakMinutes;
                focusTotalSec_ = focusRemainingSec_ = longBreakMin_ * 60;
            }
        }
        if (!settings_.defaultMusicFolder.empty() &&
            (musicFolder_.empty() ||
             prev.defaultMusicFolder != settings_.defaultMusicFolder) &&
            PathFileExistsW(settings_.defaultMusicFolder.c_str())) {
            musicFolder_ = settings_.defaultMusicFolder;
            ScanFolder(musicFolder_, true);
        }
    }

    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::ComputeTargetGeometry() {
    if (uNotch_) {
        targetW_ = kNotchW;
        targetH_ = kNotchH;
        targetR_ = kNotchRadius;
        targetTopFlat_ = 1.0f;
        targetEdgeOffset_ = 0.0f;
        targetShadowAmt_ = 0.22f;
        return;
    }
    targetTopFlat_ = 0.0f;
    targetEdgeOffset_ = (float)settings_.offsetY;
    targetShadowAmt_ = 1.0f;

    if (activeAlert_.kind != AlertKind::None && !expanded_) {
        targetW_ = kAlertW;
        targetH_ = kAlertH;
        targetR_ = kAlertRadius;
        return;
    }
    if (expanded_) {
        targetW_ = kDashW;
        targetH_ = kDashH;
        targetR_ = kDashRadius;
        return;
    }

    // Dynamic width for collapsed pill based on live contextual content
    float w = settings_.use24HourClock ? 98.0f : 118.0f;
    if (settings_.showSeconds) w += 22.0f;
    if (isPlaying_ || (isPaused_ && !currentTrackPath_.empty())) {
        w += 118.0f;
    }
    if (focusStarted_) {
        w += 82.0f;
    }
    int64_t upDiff = 0;
    if (FindSoonestUpcomingAlarm(&upDiff, true) >= 0) {
        w += 52.0f;
    }
    targetW_ = std::clamp(w, 102.0f, 420.0f);
    targetH_ = kPillH;
    targetR_ = kPillRadius;
}

void DynamicIslandApp::UpdateWindowPosition() {
    if (!hwnd_) return;
    float totalLogW = curW_ + kShadowPad * 2.0f;
    float totalLogH = curH_ + kShadowPad * 2.0f;
    int pxW = std::max(32, (int)std::ceil(totalLogW * uiScale_));
    int pxH = std::max(32, (int)std::ceil(totalLogH * uiScale_));

    int monW = monitorRect_.right - monitorRect_.left;
    int padPx = (int)std::round(kShadowPad * uiScale_);
    int offX = (int)std::round(settings_.offsetX * uiScale_);
    int offY = (int)std::round(curEdgeOffset_ * uiScale_);

    int x = monitorRect_.left + (monW - pxW) / 2 + offX;
    int y = monitorRect_.top - padPx + offY;

    switch (settings_.position) {
        case PositionAnchor::TopLeft:
            x = monitorRect_.left - padPx + offX + (int)(14 * uiScale_);
            y = monitorRect_.top - padPx + offY;
            break;
        case PositionAnchor::TopRight:
            x = monitorRect_.right - pxW + padPx + offX - (int)(14 * uiScale_);
            y = monitorRect_.top - padPx + offY;
            break;
        case PositionAnchor::BottomCenter: {
            int taskGap = (int)std::round((1.0f - curTopFlat_) * 54.0f * uiScale_);
            x = monitorRect_.left + (monW - pxW) / 2 + offX;
            y = monitorRect_.bottom - pxH + padPx - offY - taskGap;
            break;
        }
        default: break;
    }

    // Keep anchored cleanly on monitor (allow flush bezel edge in U-notch)
    x = std::clamp(x, (int)monitorRect_.left - padPx,
                   (int)monitorRect_.right - pxW + padPx);
    y = std::clamp(y, (int)monitorRect_.top - padPx,
                   (int)monitorRect_.bottom - pxH + padPx);

    wndX_ = x;
    wndY_ = y;
    wndW_ = pxW;
    wndH_ = pxH;
}

void DynamicIslandApp::StartAnim() {
    if (!animating_) {
        animating_ = true;
        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        lastAnimQpc_ = now.QuadPart;
    }
}

void DynamicIslandApp::SetNoActivateStyle(bool noActivate) {
    if (!hwnd_) return;
    LONG_PTR ex = GetWindowLongPtrW(hwnd_, GWL_EXSTYLE);
    bool cur = (ex & WS_EX_NOACTIVATE) != 0;
    if (cur == noActivate) return;
    if (noActivate)
        ex |= WS_EX_NOACTIVATE;
    else
        ex &= ~WS_EX_NOACTIVATE;
    SetWindowLongPtrW(hwnd_, GWL_EXSTYLE, ex);
}

void DynamicIslandApp::SetExpanded(bool expand, bool switchHome) {
    if (expand && uNotch_) return;  // U-notch returns to pill ONLY on middle-click
    if (expand && switchHome) activeTab_ = TabId::Time;
    if (expanded_ == expand) {
        if (expand && switchHome) Render();
        return;
    }
    expanded_ = expand;
    hoverLeaveTick_ = 0;
    if (!expand) {
        activeInput_ = InputId::None;
        editingTodoId_ = 0;
        editingMustId_ = 0;
        renamingPlaylistIdx_ = -1;
        playlistDrawerOpen_ = false;
        addToPlaylistTrackIdx_ = -1;
        alarmForm_.open = false;
        hotZoneIdx_ = -1;
        shrinkingWaitLeave_ = true;
        if (hwnd_) KillTimer(hwnd_, kTimerHoverId);
        SetNoActivateStyle(true);
    } else {
        shrinkingWaitLeave_ = false;
        hoveredPill_ = false;
        // Expanding is click-only, so activate cleanly so Windows Precision
        // Touchpads always route WM_MOUSEWHEEL / WM_POINTERWHEEL to us.
        SetNoActivateStyle(false);
        EnsureTopmost();
        SetForegroundWindow(hwnd_);
        SetActiveWindow(hwnd_);
        SetFocus(hwnd_);
        if (hwnd_) SetTimer(hwnd_, kTimerHoverId, 75, nullptr);
    }
    if (!expand && !uNotch_) {
        springHover_.target = 0.0f;
    }
    if (expand) {
        springTabIdx_.target = (float)activeTab_;
    }
    EnsureTopmost();
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::SetUNotch(bool notch) {
    if (uNotch_ == notch) return;
    uNotch_ = notch;
    hoverLeaveTick_ = 0;
    hoveredPill_ = false;
    hoveredNotch_ = false;
    hotZoneIdx_ = -1;
    if (notch) {
        expanded_ = false;
        activeInput_ = InputId::None;
        editingTodoId_ = 0;
        editingMustId_ = 0;
        renamingPlaylistIdx_ = -1;
        playlistDrawerOpen_ = false;
        addToPlaylistTrackIdx_ = -1;
        alarmForm_.open = false;
        if (hwnd_) KillTimer(hwnd_, kTimerHoverId);
        SetNoActivateStyle(true);
    } else {
        // Restore cleanly to compact pill (never jumps straight to dashboard)
        expanded_ = false;
        SetNoActivateStyle(true);
    }
    springHover_.target = 0.0f;
    EnsureTopmost();
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::ToggleUNotch() {
    SetUNotch(!uNotch_);
}

void DynamicIslandApp::FocusForInput(InputId id) {
    activeInput_ = id;
    caretVisible_ = true;
    lastTypingTick_ = GetTickCount64();
    hoverLeaveTick_ = 0;
    SetNoActivateStyle(false);
    EnsureTopmost();
    SetForegroundWindow(hwnd_);
    SetActiveWindow(hwnd_);
    SetFocus(hwnd_);
    Render();
}

void DynamicIslandApp::EnsureTopmost() {
    if (!hwnd_ || modalDialogOpen_ || contextMenuOpen_ || hiddenForFullscreen_)
        return;
    SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

bool DynamicIslandApp::IsCursorOverCard(int marginPx) const {
    if (!hwnd_) return false;
    POINT pt{};
    if (!GetCursorPos(&pt)) return false;
    int pad = (int)std::round(kShadowPad * uiScale_);
    int cl = wndX_ + pad - marginPx;
    int ct = wndY_ + pad - marginPx;
    int cr = cl + (int)std::round(curW_ * uiScale_) + marginPx * 2;
    int cb = ct + (int)std::round(curH_ * uiScale_) + marginPx * 2;
    return pt.x >= cl && pt.x <= cr && pt.y >= ct && pt.y <= cb;
}

void DynamicIslandApp::CheckHoverCollapse() {
    if (!expanded_) {
        if (hwnd_) KillTimer(hwnd_, kTimerHoverId);
        return;
    }
    if (pinned_ || modalDialogOpen_ || contextMenuOpen_ || draggingSeek_ ||
        draggingVolume_ || activeAlert_.kind != AlertKind::None) {
        hoverLeaveTick_ = 0;
        return;
    }
    if (IsCursorOverCard(8)) {
        hoverLeaveTick_ = 0;
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (activeInput_ != InputId::None && (now - lastTypingTick_) < 1800) {
        return;
    }
    if (hoverLeaveTick_ == 0) {
        hoverLeaveTick_ = now;
        return;
    }
    if (now - hoverLeaveTick_ >= 260) {
        SetExpanded(false);
    }
}

TextInputState* DynamicIslandApp::GetInput(InputId id) {
    switch (id) {
        case InputId::TodoAdd: return &inTodoAdd_;
        case InputId::TodoEdit: return &inTodoEdit_;
        case InputId::MustAdd: return &inMustAdd_;
        case InputId::MustEdit: return &inMustEdit_;
        case InputId::PlaylistNew: return &inPlaylistNew_;
        case InputId::PlaylistRename: return &inPlaylistRename_;
        case InputId::AlarmTitle: return &inAlarmTitle_;
        default: return nullptr;
    }
}

void DynamicIslandApp::EnsureTrayIcon() {
    if (trayIconAdded_ || !hwnd_) return;
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd_;
    nid.uID = kTrayIconId;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_APP_TRAY;
    nid.hIcon = LoadIconW(nullptr, MAKEINTRESOURCEW(32516));
    wcscpy_s(nid.szTip, L"Windows Dynamic Island");
    if (Shell_NotifyIconW(NIM_ADD, &nid)) trayIconAdded_ = true;
}

void DynamicIslandApp::ShowSystemNotification(const std::wstring& title,
                                              const std::wstring& body) {
    if (!settings_.enableSystemNotifications || !hwnd_) return;
    EnsureTrayIcon();
    if (!trayIconAdded_) return;
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd_;
    nid.uID = kTrayIconId;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_INFO | NIIF_NOSOUND;
    wcsncpy_s(nid.szInfoTitle, title.c_str(), _TRUNCATE);
    wcsncpy_s(nid.szInfo, body.c_str(), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &nid);
}

void DynamicIslandApp::CheckFullscreen() {
    if (!settings_.hideInFullscreen || !hwnd_) {
        if (hiddenForFullscreen_) {
            hiddenForFullscreen_ = false;
            ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
            EnsureTopmost();
        }
        return;
    }
    if (expanded_ || activeAlert_.kind != AlertKind::None || modalDialogOpen_ ||
        contextMenuOpen_) {
        if (hiddenForFullscreen_) {
            hiddenForFullscreen_ = false;
            ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
            EnsureTopmost();
        }
        return;
    }
    // Only hide during true exclusive D3D fullscreen games/video apps
    QUERY_USER_NOTIFICATION_STATE quns = QUNS_ACCEPTS_NOTIFICATIONS;
    bool isFS = false;
    if (SUCCEEDED(SHQueryUserNotificationState(&quns)) &&
        quns == QUNS_RUNNING_D3D_FULL_SCREEN) {
        isFS = true;
    }
    if (isFS != hiddenForFullscreen_) {
        hiddenForFullscreen_ = isFS;
        ShowWindow(hwnd_, isFS ? SW_HIDE : SW_SHOWNOACTIVATE);
        if (!isFS) EnsureTopmost();
    }
}

void DynamicIslandApp::ShowContextMenu(POINT screenPt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, kCmdToggleNotch,
                uNotch_ ? L"Restore from U-Notch" : L"Minimize to U-Notch");
    if (!uNotch_) {
        AppendMenuW(menu, MF_STRING, kCmdToggleExpand,
                    expanded_ ? L"Collapse to Pill" : L"Expand Dashboard");
        AppendMenuW(menu, MF_STRING | (pinned_ ? MF_CHECKED : 0), kCmdTogglePin,
                    L"Pin Open");
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdTabTime, L"Time (Home)");
    AppendMenuW(menu, MF_STRING, kCmdTabMusic, L"Music Player");
    AppendMenuW(menu, MF_STRING, kCmdTabTodo, L"Todo List");
    AppendMenuW(menu, MF_STRING, kCmdTabMusts, L"Daily Musts");
    AppendMenuW(menu, MF_STRING, kCmdTabFocus, L"Focus Timer");
    AppendMenuW(menu, MF_STRING, kCmdTabAlarms, L"Reminders");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdTogglePlay,
                isPlaying_ ? L"Pause Music" : L"Play Music");
    AppendMenuW(menu, MF_STRING, kCmdNextTrack, L"Next Track");
    AppendMenuW(menu, MF_STRING, kCmdPickFolder, L"Pick Music Folder...");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdPauseFocus,
                focusRunning_ ? L"Pause Focus Timer" : L"Start Focus Timer");
    AppendMenuW(menu, MF_STRING, kCmdResetPos, L"Refresh Position");

    contextMenuOpen_ = true;
    SetForegroundWindow(hwnd_);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x,
                              screenPt.y, 0, hwnd_, nullptr);
    DestroyMenu(menu);
    contextMenuOpen_ = false;
    EnsureTopmost();

    switch (cmd) {
        case kCmdToggleNotch: ToggleUNotch(); break;
        case kCmdToggleExpand: SetExpanded(!expanded_, true); break;
        case kCmdTogglePin:
            pinned_ = !pinned_;
            SaveState();
            Render();
            break;
        case kCmdTabTime:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Time;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTabMusic:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Music;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTabTodo:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Todo;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTabMusts:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Musts;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTabFocus:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Focus;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTabAlarms:
            if (uNotch_) SetUNotch(false);
            activeTab_ = TabId::Alarms;
            SetExpanded(true, false);
            Render();
            break;
        case kCmdTogglePlay: TogglePlayPause(); break;
        case kCmdNextTrack: PlayNext(false); break;
        case kCmdPickFolder: PromptPickFolder(); break;
        case kCmdPauseFocus: ToggleFocus(); break;
        case kCmdResetPos:
            UpdateMonitorRect();
            UpdateWindowPosition();
            Render();
            break;
        default: break;
    }
}

// ============================================================================
// Persistence (Atomic UTF-8 TSV)
// ============================================================================

void DynamicIslandApp::LoadState() {
    std::wstring path = GetStorageFilePath();
    if (path.empty()) return;
    HANDLE hf = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) return;
    DWORD sz = GetFileSize(hf, nullptr);
    if (sz == INVALID_FILE_SIZE || sz > 4 * 1024 * 1024) {
        CloseHandle(hf);
        return;
    }
    std::string data(sz, '\0');
    DWORD read = 0;
    ReadFile(hf, data.data(), sz, &read, nullptr);
    CloseHandle(hf);
    data.resize(read);

    playlists_.clear();
    todos_.clear();
    musts_.clear();
    alarms_.clear();

    size_t pos = 0;
    while (pos < data.size()) {
        size_t nl = data.find('\n', pos);
        std::string line = (nl == std::string::npos) ? data.substr(pos)
                                                     : data.substr(pos, nl - pos);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        pos = (nl == std::string::npos) ? data.size() : nl + 1;
        if (line.empty()) continue;

        auto f = SplitTab(line);
        const std::string& tag = f[0];
        if (tag == "PIN" && f.size() >= 2) {
            pinned_ = atoi(f[1].c_str()) != 0;
        } else if (tag == "MUSIC" && f.size() >= 6) {
            musicFolder_ = UnescapeField(f[1]);
            volume_ = std::clamp((float)atof(f[2].c_str()), 0.0f, 1.0f);
            muted_ = atoi(f[3].c_str()) != 0;
            shuffle_ = atoi(f[4].c_str()) != 0;
            repeatMode_ = (RepeatMode)std::clamp(atoi(f[5].c_str()), 0, 2);
            if (f.size() >= 7) currentTrackPath_ = UnescapeField(f[6]);
        } else if (tag == "PL" && f.size() >= 2) {
            playlists_.push_back({UnescapeField(f[1]), {}});
        } else if (tag == "PLT" && f.size() >= 3) {
            int idx = atoi(f[1].c_str());
            if (idx >= 0 && idx < (int)playlists_.size()) {
                playlists_[idx].paths.push_back(UnescapeField(f[2]));
            }
        } else if (tag == "TODO" && f.size() >= 5) {
            TodoItem t{};
            t.id = atoi(f[1].c_str());
            t.done = atoi(f[2].c_str()) != 0;
            t.priority = std::clamp(atoi(f[3].c_str()), 0, 2);
            t.text = UnescapeField(f[4]);
            if (t.id >= nextTodoId_) nextTodoId_ = t.id + 1;
            todos_.push_back(std::move(t));
        } else if (tag == "MUST_DAY" && f.size() >= 2) {
            lastMustResetDay_ = atoi(f[1].c_str());
        } else if (tag == "MUST" && f.size() >= 6) {
            MustItem m{};
            m.id = atoi(f[1].c_str());
            m.doneToday = atoi(f[2].c_str()) != 0;
            m.currentStreak = atoi(f[3].c_str());
            m.bestStreak = atoi(f[4].c_str());
            m.text = UnescapeField(f[5]);
            if (m.id >= nextMustId_) nextMustId_ = m.id + 1;
            musts_.push_back(std::move(m));
        } else if (tag == "FOCUS" && f.size() >= 8) {
            focusDurMin_ = std::clamp(atoi(f[1].c_str()), 1, 180);
            shortBreakMin_ = std::clamp(atoi(f[2].c_str()), 1, 60);
            longBreakMin_ = std::clamp(atoi(f[3].c_str()), 1, 60);
            focusAutoStart_ = atoi(f[4].c_str()) != 0;
            todayFocusDay_ = atoi(f[5].c_str());
            todayFocusSessions_ = atoi(f[6].c_str());
            todayFocusMinutes_ = atoi(f[7].c_str());
        } else if (tag == "ALARM" && f.size() >= 13) {
            AlarmItem a{};
            a.id = atoi(f[1].c_str());
            a.isAlarm = atoi(f[2].c_str()) != 0;
            a.hour = std::clamp(atoi(f[3].c_str()), 0, 23);
            a.minute = std::clamp(atoi(f[4].c_str()), 0, 59);
            a.year = atoi(f[5].c_str());
            a.month = std::clamp(atoi(f[6].c_str()), 1, 12);
            a.day = std::clamp(atoi(f[7].c_str()), 1, 31);
            a.daysMask = (uint8_t)atoi(f[8].c_str());
            a.enabled = atoi(f[9].c_str()) != 0;
            a.soundTone = std::clamp(atoi(f[10].c_str()), 0, 4);
            a.lastTriggeredKey = _atoi64(f[11].c_str());
            a.title = UnescapeField(f[12]);
            if (a.id >= nextAlarmId_) nextAlarmId_ = a.id + 1;
            alarms_.push_back(std::move(a));
        }
    }

    if (playlists_.empty()) {
        playlists_.push_back({L"Favorites", {}});
    }

    // Apply focus durations from settings only if never configured (keep saved)
    focusTotalSec_ = focusRemainingSec_ = PhaseDurationSec(focusPhase_);
}

void DynamicIslandApp::SaveState() {
    std::wstring path = GetStorageFilePath();
    if (path.empty()) return;

    std::string out;
    out.reserve(4096);
    out += "V1\n";
    out += "PIN\t" + std::to_string(pinned_ ? 1 : 0) + "\n";

    char numBuf[128];
    sprintf_s(numBuf, "%.3f", volume_);
    out += "MUSIC\t" + EscapeField(musicFolder_) + "\t" + numBuf + "\t" +
           std::to_string(muted_ ? 1 : 0) + "\t" +
           std::to_string(shuffle_ ? 1 : 0) + "\t" +
           std::to_string((int)repeatMode_) + "\t" +
           EscapeField(currentTrackPath_) + "\n";

    for (size_t i = 0; i < playlists_.size(); ++i) {
        out += "PL\t" + EscapeField(playlists_[i].name) + "\n";
        for (const auto& p : playlists_[i].paths) {
            out += "PLT\t" + std::to_string(i) + "\t" + EscapeField(p) + "\n";
        }
    }

    for (const auto& t : todos_) {
        out += "TODO\t" + std::to_string(t.id) + "\t" +
               std::to_string(t.done ? 1 : 0) + "\t" +
               std::to_string(t.priority) + "\t" + EscapeField(t.text) + "\n";
    }

    out += "MUST_DAY\t" + std::to_string(lastMustResetDay_) + "\n";
    for (const auto& m : musts_) {
        out += "MUST\t" + std::to_string(m.id) + "\t" +
               std::to_string(m.doneToday ? 1 : 0) + "\t" +
               std::to_string(m.currentStreak) + "\t" +
               std::to_string(m.bestStreak) + "\t" + EscapeField(m.text) + "\n";
    }

    out += "FOCUS\t" + std::to_string(focusDurMin_) + "\t" +
           std::to_string(shortBreakMin_) + "\t" +
           std::to_string(longBreakMin_) + "\t" +
           std::to_string(focusAutoStart_ ? 1 : 0) + "\t" +
           std::to_string(todayFocusDay_) + "\t" +
           std::to_string(todayFocusSessions_) + "\t" +
           std::to_string(todayFocusMinutes_) + "\n";

    for (const auto& a : alarms_) {
        out += "ALARM\t" + std::to_string(a.id) + "\t" +
               std::to_string(a.isAlarm ? 1 : 0) + "\t" +
               std::to_string(a.hour) + "\t" + std::to_string(a.minute) + "\t" +
               std::to_string(a.year) + "\t" + std::to_string(a.month) + "\t" +
               std::to_string(a.day) + "\t" + std::to_string(a.daysMask) +
               "\t" + std::to_string(a.enabled ? 1 : 0) + "\t" +
               std::to_string(a.soundTone) + "\t" +
               std::to_string(a.lastTriggeredKey) + "\t" +
               EscapeField(a.title) + "\n";
    }

    std::wstring tmpPath = path + L".tmp";
    HANDLE hf = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(hf, out.data(), (DWORD)out.size(), &written, nullptr);
    CloseHandle(hf);
    MoveFileExW(tmpPath.c_str(), path.c_str(),
                MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}

// ============================================================================
// Daily Rollover, Focus, and Reminders
// ============================================================================

void DynamicIslandApp::CheckDailyRollover() {
    int today = CurrentLogicalDayKey(settings_.dailyResetHour);
    if (lastMustResetDay_ == 0) {
        lastMustResetDay_ = today;
    } else if (today != lastMustResetDay_) {
        int64_t gap = DaysBetweenDateKeys(lastMustResetDay_, today);
        for (auto& m : musts_) {
            if (gap > 1 || !m.doneToday) {
                m.currentStreak = 0;
            }
            m.doneToday = false;
        }
        lastMustResetDay_ = today;
        SaveState();
    }

    if (todayFocusDay_ != today) {
        todayFocusDay_ = today;
        todayFocusSessions_ = 0;
        todayFocusMinutes_ = 0;
    }
}

void DynamicIslandApp::TickSecond() {
    CheckDailyRollover();
    CheckFullscreen();
    if (!hiddenForFullscreen_ && !animating_) {
        if (!IsWindowVisible(hwnd_)) ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
        EnsureTopmost();
    }

    // Update audio playback position
    if (isPlaying_) UpdatePlaybackPosition();

    // Update Focus Timer
    if (focusRunning_) {
        int64_t now = LocalNowEpochSec();
        int64_t rem = focusEndEpoch_ - now;
        if (rem <= 0) {
            focusRemainingSec_ = 0;
            CompleteFocusPhase();
        } else {
            focusRemainingSec_ = (int)rem;
        }
    }

    CheckAlarms();
    ComputeTargetGeometry();
    if (std::fabs(curW_ - targetW_) > 0.5f ||
        std::fabs(curH_ - targetH_) > 0.5f) {
        StartAnim();
    }
}

void DynamicIslandApp::CheckAlarms() {
    if (activeAlert_.kind == AlertKind::Alarm ||
        activeAlert_.kind == AlertKind::Reminder) {
        return;  // wait until user responds
    }
    SYSTEMTIME st{};
    GetLocalTime(&st);
    int64_t nowEp = SystemTimeToEpochSec(st);
    int64_t mk = MinuteKey(st);

    for (auto& a : alarms_) {
        if (!a.enabled) continue;
        // Snooze check
        if (a.snoozeUntilEpoch > 0 && nowEp >= a.snoozeUntilEpoch) {
            a.snoozeUntilEpoch = 0;
            std::wstring sub =
                L"Snoozed Reminder • " +
                FormatTimeHM(st.wHour, st.wMinute, settings_.use24HourClock);
            TriggerAlert(a.isAlarm ? AlertKind::Alarm : AlertKind::Reminder,
                         a.id,
                         a.title.empty() ? L"Reminder" : a.title,
                         sub, a.soundTone);
            return;
        }
        if (a.lastTriggeredKey == mk) continue;

        bool match = false;
        if (!a.isAlarm) {
            if (a.year == st.wYear && a.month == st.wMonth && a.day == st.wDay &&
                a.hour == st.wHour && a.minute == st.wMinute) {
                match = true;
            }
        } else {
            uint8_t mask = (a.daysMask & 0x7F) ? (a.daysMask & 0x7F) : 0x7F;
            if ((mask & (1 << st.wDayOfWeek)) && a.hour == st.wHour &&
                a.minute == st.wMinute) {
                match = true;
            }
        }

        if (match) {
            a.lastTriggeredKey = mk;
            SaveState();
            std::wstring label = a.title.empty() ? L"Reminder" : a.title;
            std::wstring sub =
                L"Reminder • " +
                FormatTimeHM(a.hour, a.minute, settings_.use24HourClock);
            TriggerAlert(a.isAlarm ? AlertKind::Alarm : AlertKind::Reminder,
                         a.id, label, sub, a.soundTone);
            return;
        }
    }
}

void DynamicIslandApp::TriggerAlert(AlertKind kind,
                                    int alarmId,
                                    const std::wstring& title,
                                    const std::wstring& subtitle,
                                    int tone,
                                    FocusPhase phase) {
    activeAlert_.kind = kind;
    activeAlert_.alarmId = alarmId;
    activeAlert_.title = title;
    activeAlert_.subtitle = subtitle;
    activeAlert_.soundTone = tone;
    activeAlert_.startedTick = GetTickCount64();
    activeAlert_.repeatCount = 0;
    activeAlert_.completedPhase = phase;

    if (hiddenForFullscreen_) {
        hiddenForFullscreen_ = false;
        ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
    }

    sounds_.Play(tone, settings_.enableSound);
    ShowSystemNotification(title, subtitle);

    if (kind == AlertKind::Alarm || kind == AlertKind::Reminder) {
        SetTimer(hwnd_, kTimerAlarmRepeatId, 2600, nullptr);
    }
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::DismissAlert() {
    KillTimer(hwnd_, kTimerAlarmRepeatId);
    sounds_.Stop();
    if (activeAlert_.kind == AlertKind::Reminder && activeAlert_.alarmId > 0) {
        for (auto& a : alarms_) {
            if (a.id == activeAlert_.alarmId && !a.isAlarm) {
                a.enabled = false;
                a.snoozeUntilEpoch = 0;
                break;
            }
        }
        SaveState();
    }
    activeAlert_ = {};
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::SnoozeAlert() {
    KillTimer(hwnd_, kTimerAlarmRepeatId);
    sounds_.Stop();
    if (activeAlert_.kind == AlertKind::FocusComplete) {
        activeAlert_ = {};
        if (!focusRunning_) {
            focusRunning_ = true;
            focusStarted_ = true;
            focusEndEpoch_ = LocalNowEpochSec() + focusRemainingSec_;
        } else {
            activeTab_ = TabId::Focus;
            SetExpanded(true, false);
        }
        ComputeTargetGeometry();
        StartAnim();
        Render();
        return;
    }

    if (activeAlert_.alarmId > 0) {
        for (auto& a : alarms_) {
            if (a.id == activeAlert_.alarmId) {
                a.snoozeUntilEpoch = LocalNowEpochSec() + 5 * 60;
                a.enabled = true;
                break;
            }
        }
        SaveState();
    }
    activeAlert_ = {};
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

int DynamicIslandApp::FindSoonestUpcomingAlarm(int64_t* outDiffSec,
                                               bool onlyWithin15m) const {
    int64_t now = LocalNowEpochSec();
    int bestIdx = -1;
    int64_t bestEp = -1;
    for (int i = 0; i < (int)alarms_.size(); ++i) {
        int64_t ep = NextOccurrenceEpoch(alarms_[i], now);
        if (ep < 0) continue;
        int64_t diff = ep - now;
        if (onlyWithin15m && diff > 15 * 60) continue;
        if (bestIdx < 0 || ep < bestEp) {
            bestIdx = i;
            bestEp = ep;
        }
    }
    if (bestIdx >= 0 && outDiffSec) *outDiffSec = std::max<int64_t>(0, bestEp - now);
    return bestIdx;
}

// ============================================================================
// Music Player (Windows Media Foundation MFPlay)
// ============================================================================

void DynamicIslandApp::InitMediaPlayer() {
    if (SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET))) {
        mfStarted_ = true;
    }
    mediaCallback_ = new MediaCallback(hwnd_);
    HRESULT hr = MFPCreateMediaPlayer(nullptr, FALSE, 0, mediaCallback_,
                                      nullptr, player_.GetAddressOf());
    if (SUCCEEDED(hr) && player_) {
        player_->SetVolume(volume_);
        player_->SetMute(muted_ ? TRUE : FALSE);
    } else {
        musicStatusMsg_ = L"Audio engine unavailable";
    }
}

void DynamicIslandApp::ShutdownMediaPlayer() {
    if (player_) {
        player_->Stop();
        player_->Shutdown();
        player_.Reset();
    }
    if (mediaCallback_) {
        mediaCallback_->Release();
        mediaCallback_ = nullptr;
    }
    if (mfStarted_) {
        MFShutdown();
        mfStarted_ = false;
    }
}

void DynamicIslandApp::ScanFolder(const std::wstring& folder,
                                  bool preserveCurrent) {
    std::wstring clean = StripQuotes(folder);
    while (clean.size() > 3 &&
           (clean.back() == L'\\' || clean.back() == L'/'))
        clean.pop_back();
    folderTracks_.clear();
    if (clean.empty()) return;
    ScanMusicFolderRecursive(clean, 0, folderTracks_);
    std::sort(folderTracks_.begin(), folderTracks_.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return _wcsicmp(PathFindFileNameW(a.c_str()),
                                  PathFindFileNameW(b.c_str())) < 0;
              });
    musicFolder_ = clean;
    std::wstring folderName = GetParentFolderName(clean + L"\\x");
    musicStatusMsg_ = folderTracks_.empty()
                          ? (L"No audio files in \"" + folderName + L"\"")
                          : L"";
    Wh_Log(L"ScanFolder: '%ls' -> %zu track(s)", clean.c_str(),
           folderTracks_.size());
    SetScrollDirect(SCROLL_MUSIC, 0.0f);
    SetScrollDirect(SCROLL_PLAYLIST, 0.0f);

    if (!preserveCurrent) {
        currentTrackIndex_ = -1;
    } else if (!currentTrackPath_.empty()) {
        const auto& list = GetActiveTrackList();
        currentTrackIndex_ = -1;
        for (int i = 0; i < (int)list.size(); ++i) {
            if (_wcsicmp(list[i].c_str(), currentTrackPath_.c_str()) == 0) {
                currentTrackIndex_ = i;
                break;
            }
        }
    }
}

void DynamicIslandApp::PromptPickFolder() {
    if (modalDialogOpen_) return;
    modalDialogOpen_ = true;
    SetWindowPos(hwnd_, HWND_NOTOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

    ComPtr<IFileOpenDialog> dlg;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_IFileOpenDialog,
                                   reinterpret_cast<void**>(
                                       dlg.GetAddressOf())))) {
        DWORD opts = 0;
        dlg->GetOptions(&opts);
        dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM |
                        FOS_PATHMUSTEXIST);
        dlg->SetTitle(L"Select Music Folder");
        if (SUCCEEDED(dlg->Show(hwnd_))) {
            ComPtr<IShellItem> item;
            if (SUCCEEDED(dlg->GetResult(item.GetAddressOf()))) {
                PWSTR pPath = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH,
                                                   &pPath)) &&
                    pPath) {
                    activePlaylistIdx_ = -1;
                    ScanFolder(pPath, false);
                    CoTaskMemFree(pPath);
                    SaveState();
                }
            }
        }
    }
    modalDialogOpen_ = false;
    EnsureTopmost();
    if (expanded_) SetTimer(hwnd_, kTimerHoverId, 75, nullptr);
    Render();
}

const std::vector<std::wstring>& DynamicIslandApp::GetActiveTrackList() const {
    if (activePlaylistIdx_ >= 0 &&
        activePlaylistIdx_ < (int)playlists_.size()) {
        return playlists_[activePlaylistIdx_].paths;
    }
    return folderTracks_;
}

std::wstring DynamicIslandApp::GetActivePlaylistName() const {
    if (activePlaylistIdx_ >= 0 &&
        activePlaylistIdx_ < (int)playlists_.size()) {
        return playlists_[activePlaylistIdx_].name;
    }
    return L"Folder";
}

bool DynamicIslandApp::IsFavorite(const std::wstring& path) const {
    if (playlists_.empty()) return false;
    for (const auto& p : playlists_[0].paths) {
        if (_wcsicmp(p.c_str(), path.c_str()) == 0) return true;
    }
    return false;
}

void DynamicIslandApp::ToggleFavorite(const std::wstring& path) {
    if (playlists_.empty()) return;
    auto& fav = playlists_[0].paths;
    for (size_t i = 0; i < fav.size(); ++i) {
        if (_wcsicmp(fav[i].c_str(), path.c_str()) == 0) {
            fav.erase(fav.begin() + (ptrdiff_t)i);
            SaveState();
            return;
        }
    }
    fav.push_back(path);
    SaveState();
}

void DynamicIslandApp::PlayTrackByPath(const std::wstring& path,
                                       bool autoPlay) {
    if (!player_ || path.empty()) return;
    if (!PathFileExistsW(path.c_str())) {
        musicStatusMsg_ = L"File not found";
        isPlaying_ = false;
        isPaused_ = false;
        return;
    }
    musicStatusMsg_.clear();
    currentTrackPath_ = path;
    trackPosSec_ = 0.0;
    trackDurSec_ = 0.0;
    pendingAutoPlay_ = autoPlay;
    uint64_t gen = ++loadGen_;

    HRESULT hr = player_->CreateMediaItemFromURL(path.c_str(), FALSE,
                                                 (DWORD_PTR)gen, nullptr);
    if (FAILED(hr)) {
        musicStatusMsg_ = L"Unsupported format";
        isPlaying_ = false;
        isPaused_ = false;
    }
    SaveState();
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::PlayTrackAtIndex(int idx) {
    const auto& list = GetActiveTrackList();
    if (list.empty()) return;
    idx = std::clamp(idx, 0, (int)list.size() - 1);
    currentTrackIndex_ = idx;
    PlayTrackByPath(list[idx], true);
}

void DynamicIslandApp::TogglePlayPause() {
    if (!player_) return;
    if (isPlaying_) {
        player_->Pause();
        isPlaying_ = false;
        isPaused_ = true;
        ComputeTargetGeometry();
        StartAnim();
        Render();
        return;
    }
    if (isPaused_ && !currentTrackPath_.empty()) {
        player_->Play();
        isPlaying_ = true;
        isPaused_ = false;
        ComputeTargetGeometry();
        StartAnim();
        Render();
        return;
    }
    const auto& list = GetActiveTrackList();
    if (!currentTrackPath_.empty() && PathFileExistsW(currentTrackPath_.c_str())) {
        PlayTrackByPath(currentTrackPath_, true);
    } else if (!list.empty()) {
        PlayTrackAtIndex(0);
    }
}

void DynamicIslandApp::PlayNext(bool fromAutoEnd) {
    const auto& list = GetActiveTrackList();
    if (list.empty()) return;
    if (fromAutoEnd && repeatMode_ == RepeatMode::One &&
        !currentTrackPath_.empty()) {
        PlayTrackByPath(currentTrackPath_, true);
        return;
    }

    int cur = currentTrackIndex_;
    if (cur < 0 && !currentTrackPath_.empty()) {
        for (int i = 0; i < (int)list.size(); ++i) {
            if (_wcsicmp(list[i].c_str(), currentTrackPath_.c_str()) == 0) {
                cur = i;
                break;
            }
        }
    }

    int next = 0;
    if (shuffle_ && list.size() > 1) {
        std::uniform_int_distribution<int> dist(0, (int)list.size() - 1);
        do {
            next = dist(rng_);
        } while (next == cur);
    } else {
        next = cur + 1;
        if (next >= (int)list.size()) {
            if (fromAutoEnd && repeatMode_ == RepeatMode::Off) {
                isPlaying_ = false;
                isPaused_ = false;
                trackPosSec_ = 0.0;
                ComputeTargetGeometry();
                StartAnim();
                Render();
                return;
            }
            next = 0;
        }
    }
    PlayTrackAtIndex(next);
}

void DynamicIslandApp::PlayPrev() {
    if (trackPosSec_ > 3.5 && player_) {
        SeekRatio(0.0f);
        return;
    }
    const auto& list = GetActiveTrackList();
    if (list.empty()) return;
    int prev = currentTrackIndex_ - 1;
    if (prev < 0) prev = (int)list.size() - 1;
    PlayTrackAtIndex(prev);
}

void DynamicIslandApp::SeekRatio(float ratio, bool commitToPlayer) {
    if (!player_ || trackDurSec_ <= 0.1) return;
    ratio = std::clamp(ratio, 0.0f, 1.0f);
    lastSeekRatio_ = ratio;
    double sec = trackDurSec_ * ratio;
    trackPosSec_ = sec;
    if (commitToPlayer) {
        PROPVARIANT pv{};
        PropVariantInit(&pv);
        pv.vt = VT_I8;  // MFPlay SetPosition strictly requires VT_I8 (VT_UI8 returns E_INVALIDARG!)
        pv.hVal.QuadPart = (LONGLONG)(sec * 10000000.0);
        HRESULT hr = player_->SetPosition(GUID_NULL, &pv);
        if (SUCCEEDED(hr)) {
            seekGraceUntilTick_ = GetTickCount64() + 320;
        }
    }
    Render();
}

void DynamicIslandApp::SetVolumeRatio(float ratio) {
    volume_ = std::clamp(ratio, 0.0f, 1.0f);
    muted_ = (volume_ <= 0.001f);
    if (player_) {
        player_->SetVolume(volume_);
        player_->SetMute(muted_ ? TRUE : FALSE);
    }
    Render();
}

void DynamicIslandApp::ToggleMute() {
    muted_ = !muted_;
    if (player_) player_->SetMute(muted_ ? TRUE : FALSE);
    SaveState();
    Render();
}

void DynamicIslandApp::UpdatePlaybackPosition() {
    if (!player_) return;
    if (trackDurSec_ <= 0.1) {
        PROPVARIANT pd{};
        PropVariantInit(&pd);
        LONGLONG dur100 = 0;
        if (SUCCEEDED(player_->GetDuration(GUID_NULL, &pd)) &&
            PropVarTo100ns(pd, &dur100) && dur100 > 0) {
            trackDurSec_ = (double)dur100 / 10000000.0;
        }
        PropVariantClear(&pd);
    }
    if (draggingSeek_ || GetTickCount64() < seekGraceUntilTick_) return;
    PROPVARIANT pv{};
    PropVariantInit(&pv);
    LONGLONG pos100 = 0;
    if (SUCCEEDED(player_->GetPosition(GUID_NULL, &pv)) &&
        PropVarTo100ns(pv, &pos100) && pos100 >= 0) {
        trackPosSec_ = (double)pos100 / 10000000.0;
    }
    PropVariantClear(&pv);
}

float* DynamicIslandApp::ScrollPtr(int scrollId) {
    switch (scrollId) {
        case SCROLL_MUSIC: return &scrollMusic_;
        case SCROLL_PLAYLIST: return &scrollPlaylist_;
        case SCROLL_TODO: return &scrollTodo_;
        case SCROLL_MUSTS: return &scrollMusts_;
        case SCROLL_ALARMS: return &scrollAlarms_;
        default: return nullptr;
    }
}

float DynamicIslandApp::ScrollMax(int scrollId) const {
    switch (scrollId) {
        case SCROLL_MUSIC: return maxScrollMusic_;
        case SCROLL_PLAYLIST: return maxScrollPlaylist_;
        case SCROLL_TODO: return maxScrollTodo_;
        case SCROLL_MUSTS: return maxScrollMusts_;
        case SCROLL_ALARMS: return maxScrollAlarms_;
        default: return 0.0f;
    }
}

int DynamicIslandApp::ActiveListScrollId() const {
    if (!expanded_) return -1;
    if (activeTab_ == TabId::Music) {
        if (playlistDrawerOpen_) return SCROLL_PLAYLIST;
        if (addToPlaylistTrackIdx_ < 0) return SCROLL_MUSIC;
        return -1;
    }
    if (activeTab_ == TabId::Todo) return SCROLL_TODO;
    if (activeTab_ == TabId::Musts) return SCROLL_MUSTS;
    if (activeTab_ == TabId::Alarms && !alarmForm_.open) return SCROLL_ALARMS;
    return -1;
}

void DynamicIslandApp::SetScrollDirect(int scrollId, float val) {
    float* p = ScrollPtr(scrollId);
    if (!p || scrollId < 0 || scrollId >= 5) return;
    float clamped = std::clamp(val, 0.0f, ScrollMax(scrollId));
    *p = clamped;
    scrollTarget_[scrollId] = clamped;
}

void DynamicIslandApp::AddScrollDelta(int scrollId, float deltaPx) {
    float* p = ScrollPtr(scrollId);
    if (!p || scrollId < 0 || scrollId >= 5) return;
    float maxS = ScrollMax(scrollId);
    if (maxS <= 0.5f) return;
    scrollTarget_[scrollId] =
        std::clamp(scrollTarget_[scrollId] + deltaPx, 0.0f, maxS);
    StartAnim();
}

// ============================================================================
// Focus Timer Helpers
// ============================================================================

int DynamicIslandApp::PhaseDurationSec(FocusPhase ph) const {
    switch (ph) {
        case FocusPhase::ShortBreak: return std::max(1, shortBreakMin_) * 60;
        case FocusPhase::LongBreak: return std::max(1, longBreakMin_) * 60;
        default: return std::max(1, focusDurMin_) * 60;
    }
}

void DynamicIslandApp::SetFocusPhase(FocusPhase ph, bool keepRunning) {
    focusPhase_ = ph;
    focusTotalSec_ = PhaseDurationSec(ph);
    focusRemainingSec_ = focusTotalSec_;
    focusRunning_ = keepRunning;
    focusStarted_ = keepRunning;
    if (keepRunning) focusEndEpoch_ = LocalNowEpochSec() + focusRemainingSec_;
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::AdjustFocusMinutes(int delta) {
    if (focusRunning_) return;
    if (focusPhase_ == FocusPhase::Focus) {
        focusDurMin_ = std::clamp(focusDurMin_ + delta, 1, 180);
    } else if (focusPhase_ == FocusPhase::ShortBreak) {
        shortBreakMin_ = std::clamp(shortBreakMin_ + delta, 1, 60);
    } else {
        longBreakMin_ = std::clamp(longBreakMin_ + delta, 1, 60);
    }
    focusTotalSec_ = focusRemainingSec_ = PhaseDurationSec(focusPhase_);
    focusStarted_ = false;
    SaveState();
    Render();
}

void DynamicIslandApp::ToggleFocus() {
    if (focusRunning_) {
        focusRunning_ = false;
        focusRemainingSec_ =
            std::max(1, (int)(focusEndEpoch_ - LocalNowEpochSec()));
    } else {
        if (focusRemainingSec_ <= 0)
            focusRemainingSec_ = focusTotalSec_ = PhaseDurationSec(focusPhase_);
        focusRunning_ = true;
        focusStarted_ = true;
        focusEndEpoch_ = LocalNowEpochSec() + focusRemainingSec_;
    }
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::ResetFocus() {
    focusRunning_ = false;
    focusStarted_ = false;
    focusTotalSec_ = focusRemainingSec_ = PhaseDurationSec(focusPhase_);
    ComputeTargetGeometry();
    StartAnim();
    Render();
}

void DynamicIslandApp::SkipFocusPhase() {
    if (focusPhase_ == FocusPhase::Focus) {
        FocusPhase next = (focusCycleDone_ > 0 && focusCycleDone_ % 4 == 3)
                              ? FocusPhase::LongBreak
                              : FocusPhase::ShortBreak;
        SetFocusPhase(next, false);
    } else {
        SetFocusPhase(FocusPhase::Focus, false);
    }
}

void DynamicIslandApp::CompleteFocusPhase() {
    focusRunning_ = false;
    focusStarted_ = false;
    FocusPhase finished = focusPhase_;
    std::wstring title, sub;
    if (finished == FocusPhase::Focus) {
        focusCycleDone_++;
        todayFocusSessions_++;
        todayFocusMinutes_ += focusDurMin_;
        SaveState();
        FocusPhase next = (focusCycleDone_ % 4 == 0) ? FocusPhase::LongBreak
                                                     : FocusPhase::ShortBreak;
        title = L"Focus Session Complete";
        sub = std::to_wstring(focusDurMin_) + L"m done • Take a break";
        SetFocusPhase(next, focusAutoStart_);
    } else {
        title = L"Break Over";
        sub = L"Ready to focus again?";
        SetFocusPhase(FocusPhase::Focus, focusAutoStart_);
    }
    TriggerAlert(AlertKind::FocusComplete, 0, title, sub, (int)SoundTone::Chime,
                 finished);
}

// ============================================================================
// Reminder Form Helpers
// ============================================================================

void DynamicIslandApp::OpenAlarmForm(int editId) {
    alarmForm_ = {};
    alarmForm_.open = true;
    alarmForm_.editingId = editId;
    if (editId > 0) {
        for (const auto& a : alarms_) {
            if (a.id == editId) {
                alarmForm_.isAlarm = a.isAlarm;
                alarmForm_.hour = a.hour;
                alarmForm_.minute = a.minute;
                alarmForm_.year = a.year;
                alarmForm_.month = a.month;
                alarmForm_.day = a.day;
                alarmForm_.daysMask = a.daysMask ? a.daysMask : 0x7F;
                alarmForm_.soundTone = a.soundTone;
                inAlarmTitle_.SetText(a.title);
                FocusForInput(InputId::AlarmTitle);
                return;
            }
        }
    }
    // New default: 15 minutes from now
    SYSTEMTIME st = EpochSecToSystemTime(LocalNowEpochSec() + 15 * 60);
    alarmForm_.isAlarm = (alarmFilter_ == AlarmFilter::Alarms);
    alarmForm_.hour = st.wHour;
    alarmForm_.minute = st.wMinute;
    alarmForm_.year = st.wYear;
    alarmForm_.month = st.wMonth;
    alarmForm_.day = st.wDay;
    alarmForm_.daysMask = 0x7F;
    alarmForm_.soundTone = (int)SoundTone::Chime;
    inAlarmTitle_.Clear();
    FocusForInput(InputId::AlarmTitle);
}

void DynamicIslandApp::SaveAlarmForm() {
    std::wstring title = Trim(inAlarmTitle_.text);
    if (title.empty()) {
        title = L"Reminder";
    }
    if (alarmForm_.editingId > 0) {
        for (auto& a : alarms_) {
            if (a.id == alarmForm_.editingId) {
                a.isAlarm = alarmForm_.isAlarm;
                a.title = title;
                a.hour = alarmForm_.hour;
                a.minute = alarmForm_.minute;
                a.year = alarmForm_.year;
                a.month = alarmForm_.month;
                a.day = alarmForm_.day;
                a.daysMask = alarmForm_.daysMask ? alarmForm_.daysMask : 0x7F;
                a.soundTone = alarmForm_.soundTone;
                a.enabled = true;
                a.lastTriggeredKey = 0;
                a.snoozeUntilEpoch = 0;
                break;
            }
        }
    } else {
        AlarmItem a{};
        a.id = nextAlarmId_++;
        a.isAlarm = alarmForm_.isAlarm;
        a.title = title;
        a.hour = alarmForm_.hour;
        a.minute = alarmForm_.minute;
        a.year = alarmForm_.year;
        a.month = alarmForm_.month;
        a.day = alarmForm_.day;
        a.daysMask = alarmForm_.daysMask ? alarmForm_.daysMask : 0x7F;
        a.soundTone = alarmForm_.soundTone;
        a.enabled = true;
        alarms_.push_back(std::move(a));
    }
    alarmForm_.open = false;
    activeInput_ = InputId::None;
    SaveState();
    Render();
}

// ============================================================================
// Clipboard & Input Handling
// ============================================================================

void DynamicIslandApp::CopyToClipboard(const std::wstring& s) {
    if (!OpenClipboard(hwnd_)) return;
    EmptyClipboard();
    size_t bytes = (s.size() + 1) * sizeof(wchar_t);
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hg) {
        void* p = GlobalLock(hg);
        if (p) {
            memcpy(p, s.c_str(), bytes);
            GlobalUnlock(hg);
            SetClipboardData(CF_UNICODETEXT, hg);
        } else {
            GlobalFree(hg);
        }
    }
    CloseClipboard();
}

std::wstring DynamicIslandApp::PasteFromClipboard() {
    std::wstring res;
    if (!OpenClipboard(hwnd_)) return res;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h) {
        const wchar_t* p = static_cast<const wchar_t*>(GlobalLock(h));
        if (p) {
            res = p;
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    // Strip newlines for single-line fields
    res.erase(std::remove(res.begin(), res.end(), L'\r'), res.end());
    res.erase(std::remove(res.begin(), res.end(), L'\n'), res.end());
    return res;
}

void DynamicIslandApp::OnKeyDown(UINT vk) {
    if (vk == VK_ESCAPE) {
        if (activeInput_ != InputId::None) {
            if (activeInput_ == InputId::TodoEdit) editingTodoId_ = 0;
            if (activeInput_ == InputId::MustEdit) editingMustId_ = 0;
            if (activeInput_ == InputId::PlaylistRename)
                renamingPlaylistIdx_ = -1;
            activeInput_ = InputId::None;
            Render();
            return;
        }
        if (playlistDrawerOpen_) {
            playlistDrawerOpen_ = false;
            Render();
            return;
        }
        if (addToPlaylistTrackIdx_ >= 0) {
            addToPlaylistTrackIdx_ = -1;
            Render();
            return;
        }
        if (alarmForm_.open) {
            alarmForm_.open = false;
            Render();
            return;
        }
        if (expanded_) {
            SetExpanded(false);
            return;
        }
    }

    TextInputState* st = GetInput(activeInput_);
    if (!st) {
        // Keyboard scrolling for active list when no input box is focused
        int sid = ActiveListScrollId();
        if (sid >= 0) {
            if (vk == VK_DOWN) { AddScrollDelta(sid, 42.0f); return; }
            if (vk == VK_UP) { AddScrollDelta(sid, -42.0f); return; }
            if (vk == VK_NEXT) { AddScrollDelta(sid, 150.0f); return; }
            if (vk == VK_PRIOR) { AddScrollDelta(sid, -150.0f); return; }
            if (vk == VK_HOME) { SetScrollDirect(sid, 0.0f); Render(); return; }
            if (vk == VK_END) { SetScrollDirect(sid, ScrollMax(sid)); Render(); return; }
        }
        return;
    }

    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    lastTypingTick_ = GetTickCount64();
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    caretVisible_ = true;

    if (ctrl) {
        if (vk == 'A') {
            st->selStart = 0;
            st->selEnd = st->caret = st->text.size();
            Render();
            return;
        }
        if (vk == 'C' || vk == 'X') {
            if (st->HasSelection()) {
                size_t a = std::min(st->selStart, st->selEnd);
                size_t b = std::max(st->selStart, st->selEnd);
                CopyToClipboard(st->text.substr(a, b - a));
                if (vk == 'X') st->DeleteSelection();
                Render();
            }
            return;
        }
        if (vk == 'V') {
            st->Insert(PasteFromClipboard());
            Render();
            return;
        }
    }

    switch (vk) {
        case VK_LEFT:
            if (st->caret > 0) --st->caret;
            if (!shift) st->ClearSelection();
            else st->selEnd = st->caret;
            break;
        case VK_RIGHT:
            if (st->caret < st->text.size()) ++st->caret;
            if (!shift) st->ClearSelection();
            else st->selEnd = st->caret;
            break;
        case VK_HOME:
            st->caret = 0;
            if (!shift) st->ClearSelection();
            else st->selEnd = 0;
            break;
        case VK_END:
            st->caret = st->text.size();
            if (!shift) st->ClearSelection();
            else st->selEnd = st->caret;
            break;
        case VK_BACK:
            if (st->HasSelection()) {
                st->DeleteSelection();
            } else if (st->caret > 0) {
                st->text.erase(st->caret - 1, 1);
                --st->caret;
                st->ClearSelection();
            }
            break;
        case VK_DELETE:
            if (st->HasSelection()) {
                st->DeleteSelection();
            } else if (st->caret < st->text.size()) {
                st->text.erase(st->caret, 1);
                st->ClearSelection();
            }
            break;
        case VK_RETURN: {
            if (activeInput_ == InputId::TodoAdd) {
                std::wstring t = Trim(inTodoAdd_.text);
                if (!t.empty()) {
                    todos_.insert(todos_.begin(), {nextTodoId_++, t, false, 0});
                    if (todoFilter_ == TodoFilter::Done)
                        todoFilter_ = TodoFilter::All;
                    inTodoAdd_.Clear();
                    SaveState();
                }
            } else if (activeInput_ == InputId::TodoEdit) {
                std::wstring t = Trim(inTodoEdit_.text);
                if (!t.empty()) {
                    for (auto& item : todos_) {
                        if (item.id == editingTodoId_) {
                            item.text = t;
                            break;
                        }
                    }
                    SaveState();
                }
                editingTodoId_ = 0;
                activeInput_ = InputId::None;
            } else if (activeInput_ == InputId::MustAdd) {
                std::wstring t = Trim(inMustAdd_.text);
                if (!t.empty()) {
                    musts_.push_back({nextMustId_++, t, false, 0, 0});
                    inMustAdd_.Clear();
                    SaveState();
                }
            } else if (activeInput_ == InputId::MustEdit) {
                std::wstring t = Trim(inMustEdit_.text);
                if (!t.empty()) {
                    for (auto& item : musts_) {
                        if (item.id == editingMustId_) {
                            item.text = t;
                            break;
                        }
                    }
                    SaveState();
                }
                editingMustId_ = 0;
                activeInput_ = InputId::None;
            } else if (activeInput_ == InputId::PlaylistNew) {
                std::wstring n = Trim(inPlaylistNew_.text);
                if (!n.empty()) {
                    playlists_.push_back({n, {}});
                    inPlaylistNew_.Clear();
                    SaveState();
                }
            } else if (activeInput_ == InputId::PlaylistRename) {
                std::wstring n = Trim(inPlaylistRename_.text);
                if (!n.empty() && renamingPlaylistIdx_ >= 1 &&
                    renamingPlaylistIdx_ < (int)playlists_.size()) {
                    playlists_[renamingPlaylistIdx_].name = n;
                    SaveState();
                }
                renamingPlaylistIdx_ = -1;
                activeInput_ = InputId::None;
            } else if (activeInput_ == InputId::AlarmTitle) {
                SaveAlarmForm();
                return;
            }
            break;
        }
        default: return;
    }
    Render();
}

void DynamicIslandApp::OnChar(wchar_t ch) {
    if (activeInput_ == InputId::None) return;
    if (ch < 32 || ch == 127) return;
    TextInputState* st = GetInput(activeInput_);
    if (!st) return;
    lastTypingTick_ = GetTickCount64();
    std::wstring ins(1, ch);
    st->Insert(ins);
    caretVisible_ = true;
    Render();
}

void DynamicIslandApp::PlaceCaretAtPoint(TextInputState& st, float x) {
    if (st.text.empty() || !dwFactory_) {
        st.caret = st.selStart = st.selEnd = 0;
        return;
    }
    IDWriteTextFormat* fmt = GetTextFormat(12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                                           DWRITE_TEXT_ALIGNMENT_LEADING,
                                           false, false);
    if (!fmt) return;
    float left = st.lastRect.left + 10.0f;
    float visW = std::max(1.0f, st.lastRect.right - st.lastRect.left - 20.0f);
    float h = std::max(1.0f, st.lastRect.bottom - st.lastRect.top);
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(dwFactory_->CreateTextLayout(st.text.c_str(),
                                            (UINT32)st.text.size(), fmt,
                                            10000.0f, h, layout.GetAddressOf())))
        return;
    float caretX = 0.0f, caretY = 0.0f;
    DWRITE_HIT_TEST_METRICS hm{};
    layout->HitTestTextPosition((UINT32)std::min(st.caret, st.text.size()),
                                FALSE, &caretX, &caretY, &hm);
    float scrollX = (caretX > visW - 2.0f) ? (caretX - (visW - 2.0f)) : 0.0f;

    BOOL isTrailing = FALSE, isInside = FALSE;
    DWRITE_HIT_TEST_METRICS hit{};
    if (SUCCEEDED(layout->HitTestPoint(x - left + scrollX, h * 0.5f,
                                       &isTrailing, &isInside, &hit))) {
        size_t pos = hit.textPosition + (isTrailing ? 1 : 0);
        st.caret = std::min(pos, st.text.size());
        st.ClearSelection();
    }
}

void DynamicIslandApp::OnLButtonDown(float x, float y) {
    // In U-notch mode, ignore left clicks — only middle-click restores the pill.
    if (uNotch_) return;

    int hit = -1;
    for (int i = (int)hitZones_.size() - 1; i >= 0; --i) {
        const auto& r = hitZones_[i].rect;
        if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
            hit = i;
            break;
        }
    }

    if (hit < 0) {
        if (activeInput_ != InputId::None) {
            if (activeInput_ == InputId::TodoEdit) editingTodoId_ = 0;
            if (activeInput_ == InputId::MustEdit) editingMustId_ = 0;
            if (activeInput_ == InputId::PlaylistRename)
                renamingPlaylistIdx_ = -1;
            activeInput_ = InputId::None;
            Render();
        }
        return;
    }

    HitZone hz = hitZones_[hit];
    ULONGLONG now = GetTickCount64();
    bool isDouble = (hz.action == lastClickAction_ && hz.p1 == lastClickP1_ &&
                     (now - lastClickTick_) < GetDoubleClickTime());
    lastClickZoneIdx_ = hit;
    lastClickAction_ = hz.action;
    lastClickP1_ = hz.p1;
    lastClickTick_ = now;

    if (hz.action == HitAction::MusicSeek) {
        if (trackDurSec_ <= 0.1) UpdatePlaybackPosition();
        draggingSeek_ = true;
        activeSeekRect_ = hz.rect;
        SetCapture(hwnd_);
        float ratio = (x - hz.rect.left) /
                      std::max(1.0f, hz.rect.right - hz.rect.left);
        SeekRatio(ratio, false);
        return;
    }
    if (hz.action == HitAction::MusicVolume) {
        draggingVolume_ = true;
        activeVolRect_ = hz.rect;
        SetCapture(hwnd_);
        float ratio = (x - hz.rect.left) /
                      std::max(1.0f, hz.rect.right - hz.rect.left);
        SetVolumeRatio(ratio);
        return;
    }
    if (hz.action == HitAction::ScrollbarDrag) {
        int sid = hz.p1;
        if (sid >= 0 && sid < 5 && scrollMeta_[sid].maxScroll > 0.5f) {
            const auto& meta = scrollMeta_[sid];
            draggingScrollbar_ = true;
            dragScrollId_ = sid;
            SetCapture(hwnd_);
            float trackH = meta.track.bottom - meta.track.top;
            float avail = std::max(1.0f, trackH - meta.thumbH);
            float curVal = *ScrollPtr(sid);
            float thumbTop =
                meta.track.top + avail * (curVal / meta.maxScroll);
            if (y >= thumbTop && y <= thumbTop + meta.thumbH) {
                dragScrollGrabOffset_ = y - thumbTop;
            } else {
                dragScrollGrabOffset_ = meta.thumbH * 0.5f;
                float ratio = std::clamp(
                    (y - meta.track.top - dragScrollGrabOffset_) / avail,
                    0.0f, 1.0f);
                SetScrollDirect(sid, ratio * meta.maxScroll);
                Render();
            }
        }
        return;
    }

    ExecuteHitAction(hz, isDouble);
    if (auto* inp = GetInput(activeInput_)) {
        if (x >= inp->lastRect.left && x <= inp->lastRect.right &&
            y >= inp->lastRect.top && y <= inp->lastRect.bottom) {
            PlaceCaretAtPoint(*inp, x);
            Render();
        }
    }
}

void DynamicIslandApp::OnLButtonUp(float, float) {
    if (draggingSeek_ || draggingVolume_ || draggingScrollbar_) {
        if (draggingSeek_) {
            draggingSeek_ = false;
            SeekRatio(lastSeekRatio_, true);
        }
        if (draggingVolume_) {
            draggingVolume_ = false;
            SaveState();
        }
        if (draggingScrollbar_) {
            draggingScrollbar_ = false;
            dragScrollId_ = -1;
        }
        ReleaseCapture();
        Render();
    }
}

void DynamicIslandApp::OnMButtonDown() {
    ToggleUNotch();
}

void DynamicIslandApp::OnMouseMove(float x, float y) {
    if (draggingSeek_) {
        float ratio = (x - activeSeekRect_.left) /
                      std::max(1.0f, activeSeekRect_.right - activeSeekRect_.left);
        SeekRatio(ratio, false);
        return;
    }
    if (draggingVolume_) {
        float ratio = (x - activeVolRect_.left) /
                      std::max(1.0f, activeVolRect_.right - activeVolRect_.left);
        SetVolumeRatio(ratio);
        return;
    }
    if (draggingScrollbar_ && dragScrollId_ >= 0 && dragScrollId_ < 5) {
        const auto& meta = scrollMeta_[dragScrollId_];
        float trackH = meta.track.bottom - meta.track.top;
        float avail = std::max(1.0f, trackH - meta.thumbH);
        float ratio = std::clamp(
            (y - meta.track.top - dragScrollGrabOffset_) / avail, 0.0f, 1.0f);
        SetScrollDirect(dragScrollId_, ratio * meta.maxScroll);
        Render();
        return;
    }

    TRACKMOUSEEVENT tme{};
    tme.cbSize = sizeof(tme);
    tme.dwFlags = TME_LEAVE;
    tme.hwndTrack = hwnd_;
    TrackMouseEvent(&tme);

    // Only track subtle hover highlight; do NOT auto-expand on hover!
    if (uNotch_) {
        D2D1_RECT_F nr = {kShadowPad, kShadowPad, kShadowPad + curW_,
                          kShadowPad + curH_};
        bool overNotch = (x >= nr.left - 3.0f && x <= nr.right + 3.0f &&
                          y >= nr.top - 3.0f && y <= nr.bottom + 3.0f);
        if (overNotch != hoveredNotch_) {
            hoveredNotch_ = overNotch;
            springHover_.target = overNotch ? 1.0f : 0.0f;
            StartAnim();
            Render();
        }
        return;
    }

    if (expanded_) {
        hoverLeaveTick_ = 0;
    }

    int newHot = -1;
    for (int i = (int)hitZones_.size() - 1; i >= 0; --i) {
        const auto& r = hitZones_[i].rect;
        if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
            newHot = i;
            break;
        }
    }

    bool pillHot = (!expanded_ && activeAlert_.kind == AlertKind::None &&
                    newHot >= 0);
    if (newHot != hotZoneIdx_ || pillHot != hoveredPill_) {
        bool pillChanged = (pillHot != hoveredPill_);
        hotZoneIdx_ = newHot;
        hoveredPill_ = pillHot;
        if (pillChanged && !expanded_) {
            springHover_.target = pillHot ? 1.0f : 0.0f;
            StartAnim();
        }
        if (!animating_) Render();
    }
}

void DynamicIslandApp::OnMouseWheel(float x, float y, int delta) {
    if (!expanded_ || delta == 0) return;
    // Generous, smooth Precision Touchpad scaling (fractional deltas accumulate cleanly!)
    float step = -(delta / 120.0f) * 72.0f;
    int sid = ActiveListScrollId();
    if (sid >= 0) {
        AddScrollDelta(sid, step);
        if (!animating_) Render();
        return;
    }
    if (activeTab_ == TabId::Alarms && alarmForm_.open) {
        // Scroll over hour / minute stepper areas
        int d = delta > 0 ? 1 : -1;
        auto inRect = [](const D2D1_RECT_F& r, float px, float py) {
            return px >= r.left && px <= r.right && py >= r.top &&
                   py <= r.bottom;
        };
        if (inRect(alarmHourRect_, x, y)) {
            alarmForm_.hour = (alarmForm_.hour + d + 24) % 24;
            Render();
        } else if (inRect(alarmMinRect_, x, y)) {
            alarmForm_.minute = (alarmForm_.minute + d + 60) % 60;
            Render();
        }
    } else if (activeTab_ == TabId::Focus && !focusRunning_) {
        int d = delta > 0 ? 1 : -1;
        if (GetKeyState(VK_SHIFT) & 0x8000) d *= 5;
        AdjustFocusMinutes(d);
    }
}

void DynamicIslandApp::ExecuteHitAction(const HitZone& hz, bool isDoubleClick) {
    // Clear active input if clicking outside it
    bool clickingSameInput =
        (hz.action == HitAction::InputTodoAdd &&
         activeInput_ == InputId::TodoAdd) ||
        (hz.action == HitAction::InputTodoEdit &&
         activeInput_ == InputId::TodoEdit) ||
        (hz.action == HitAction::InputMustAdd &&
         activeInput_ == InputId::MustAdd) ||
        (hz.action == HitAction::InputMustEdit &&
         activeInput_ == InputId::MustEdit) ||
        (hz.action == HitAction::InputPlaylistNew &&
         activeInput_ == InputId::PlaylistNew) ||
        (hz.action == HitAction::InputPlaylistRename &&
         activeInput_ == InputId::PlaylistRename) ||
        (hz.action == HitAction::InputAlarmTitle &&
         activeInput_ == InputId::AlarmTitle);
    if (!clickingSameInput &&
        hz.action != HitAction::SubmitTodoAdd &&
        hz.action != HitAction::SubmitMustAdd &&
        hz.action != HitAction::CreatePlaylist &&
        hz.action != HitAction::ConfirmRenamePlaylist &&
        hz.action != HitAction::AlarmFormSave &&
        hz.action != HitAction::AlarmFormSetType &&
        hz.action != HitAction::AlarmFormHourStep &&
        hz.action != HitAction::AlarmFormMinStep &&
        hz.action != HitAction::AlarmFormToggleAmPm &&
        hz.action != HitAction::AlarmFormDateQuick &&
        hz.action != HitAction::AlarmFormDateStep &&
        hz.action != HitAction::AlarmFormQuickPreset &&
        hz.action != HitAction::AlarmFormToggleDay &&
        hz.action != HitAction::AlarmFormDayShortcut &&
        hz.action != HitAction::AlarmFormSetSound &&
        hz.action != HitAction::AlarmFormPreviewSound) {
        if (activeInput_ == InputId::TodoEdit) editingTodoId_ = 0;
        if (activeInput_ == InputId::MustEdit) editingMustId_ = 0;
        if (activeInput_ == InputId::PlaylistRename) renamingPlaylistIdx_ = -1;
        activeInput_ = InputId::None;
    }

    switch (hz.action) {
        case HitAction::ExpandPill:
            SetExpanded(true, true);
            return;
        case HitAction::Collapse:
            SetExpanded(false);
            return;
        case HitAction::TogglePin:
            pinned_ = !pinned_;
            SaveState();
            break;
        case HitAction::SelectTab:
            activeTab_ = (TabId)hz.p1;
            springTabIdx_.target = (float)hz.p1;
            playlistDrawerOpen_ = false;
            addToPlaylistTrackIdx_ = -1;
            alarmForm_.open = false;
            StartAnim();
            break;
        case HitAction::JumpMusic:
            activeTab_ = TabId::Music;
            springTabIdx_.target = (float)activeTab_;
            StartAnim();
            break;
        case HitAction::JumpFocus:
            activeTab_ = TabId::Focus;
            springTabIdx_.target = (float)activeTab_;
            StartAnim();
            break;
        case HitAction::JumpTodo:
            activeTab_ = TabId::Todo;
            springTabIdx_.target = (float)activeTab_;
            StartAnim();
            break;
        case HitAction::JumpMusts:
            activeTab_ = TabId::Musts;
            springTabIdx_.target = (float)activeTab_;
            StartAnim();
            break;
        case HitAction::JumpAlarms:
            activeTab_ = TabId::Alarms;
            springTabIdx_.target = (float)activeTab_;
            StartAnim();
            break;

        // Music
        case HitAction::PickFolder: PromptPickFolder(); return;
        case HitAction::TogglePlaylistDrawer:
            playlistDrawerOpen_ = !playlistDrawerOpen_;
            addToPlaylistTrackIdx_ = -1;
            break;
        case HitAction::ClosePlaylistDrawer: playlistDrawerOpen_ = false; break;
        case HitAction::SelectPlaylist:
            activePlaylistIdx_ = hz.p1;
            playlistDrawerOpen_ = false;
            SetScrollDirect(SCROLL_MUSIC, 0.0f);
            currentTrackIndex_ = -1;
            {
                const auto& list = GetActiveTrackList();
                for (int i = 0; i < (int)list.size(); ++i) {
                    if (_wcsicmp(list[i].c_str(), currentTrackPath_.c_str()) ==
                        0) {
                        currentTrackIndex_ = i;
                        break;
                    }
                }
            }
            break;
        case HitAction::InputPlaylistNew:
            FocusForInput(InputId::PlaylistNew);
            return;
        case HitAction::CreatePlaylist: {
            std::wstring n = Trim(inPlaylistNew_.text);
            if (!n.empty()) {
                playlists_.push_back({n, {}});
                inPlaylistNew_.Clear();
                SaveState();
            }
            break;
        }
        case HitAction::DeletePlaylist:
            if (hz.p1 >= 1 && hz.p1 < (int)playlists_.size()) {
                playlists_.erase(playlists_.begin() + hz.p1);
                if (activePlaylistIdx_ == hz.p1) activePlaylistIdx_ = -1;
                else if (activePlaylistIdx_ > hz.p1) --activePlaylistIdx_;
                SaveState();
            }
            break;
        case HitAction::StartRenamePlaylist:
            if (hz.p1 >= 1 && hz.p1 < (int)playlists_.size()) {
                renamingPlaylistIdx_ = hz.p1;
                inPlaylistRename_.SetText(playlists_[hz.p1].name);
                FocusForInput(InputId::PlaylistRename);
                return;
            }
            break;
        case HitAction::InputPlaylistRename:
            FocusForInput(InputId::PlaylistRename);
            return;
        case HitAction::ConfirmRenamePlaylist: {
            std::wstring n = Trim(inPlaylistRename_.text);
            if (!n.empty() && renamingPlaylistIdx_ >= 1 &&
                renamingPlaylistIdx_ < (int)playlists_.size()) {
                playlists_[renamingPlaylistIdx_].name = n;
                SaveState();
            }
            renamingPlaylistIdx_ = -1;
            activeInput_ = InputId::None;
            break;
        }
        case HitAction::OpenAddToPlaylist:
            addToPlaylistTrackIdx_ = (addToPlaylistTrackIdx_ == hz.p1) ? -1 : hz.p1;
            break;
        case HitAction::CloseAddToPlaylist: addToPlaylistTrackIdx_ = -1; break;
        case HitAction::AddTrackToPlaylist: {
            const auto& list = GetActiveTrackList();
            if (addToPlaylistTrackIdx_ >= 0 &&
                addToPlaylistTrackIdx_ < (int)list.size() && hz.p1 >= 0 &&
                hz.p1 < (int)playlists_.size()) {
                const std::wstring& path = list[addToPlaylistTrackIdx_];
                auto& dst = playlists_[hz.p1].paths;
                bool found = false;
                for (size_t i = 0; i < dst.size(); ++i) {
                    if (_wcsicmp(dst[i].c_str(), path.c_str()) == 0) {
                        dst.erase(dst.begin() + (ptrdiff_t)i);
                        found = true;
                        break;
                    }
                }
                if (!found) dst.push_back(path);
                SaveState();
            }
            break;
        }
        case HitAction::ToggleFavoriteTrack: {
            const auto& list = GetActiveTrackList();
            if (hz.p1 >= 0 && hz.p1 < (int)list.size()) {
                ToggleFavorite(list[hz.p1]);
                if (activePlaylistIdx_ == 0) {
                    currentTrackIndex_ = -1;
                }
            }
            break;
        }
        case HitAction::PlayTrack: PlayTrackAtIndex(hz.p1); return;
        case HitAction::RemoveTrackFromPlaylist:
            if (activePlaylistIdx_ >= 0 &&
                activePlaylistIdx_ < (int)playlists_.size()) {
                auto& vec = playlists_[activePlaylistIdx_].paths;
                if (hz.p1 >= 0 && hz.p1 < (int)vec.size()) {
                    vec.erase(vec.begin() + hz.p1);
                    if (currentTrackIndex_ == hz.p1) currentTrackIndex_ = -1;
                    else if (currentTrackIndex_ > hz.p1) --currentTrackIndex_;
                    SaveState();
                }
            }
            break;
        case HitAction::MoveTrackUp:
            if (activePlaylistIdx_ >= 0 &&
                activePlaylistIdx_ < (int)playlists_.size()) {
                auto& vec = playlists_[activePlaylistIdx_].paths;
                if (hz.p1 > 0 && hz.p1 < (int)vec.size()) {
                    std::swap(vec[hz.p1], vec[hz.p1 - 1]);
                    if (currentTrackIndex_ == hz.p1) --currentTrackIndex_;
                    else if (currentTrackIndex_ == hz.p1 - 1)
                        ++currentTrackIndex_;
                    SaveState();
                }
            }
            break;
        case HitAction::MoveTrackDown:
            if (activePlaylistIdx_ >= 0 &&
                activePlaylistIdx_ < (int)playlists_.size()) {
                auto& vec = playlists_[activePlaylistIdx_].paths;
                if (hz.p1 >= 0 && hz.p1 + 1 < (int)vec.size()) {
                    std::swap(vec[hz.p1], vec[hz.p1 + 1]);
                    if (currentTrackIndex_ == hz.p1) ++currentTrackIndex_;
                    else if (currentTrackIndex_ == hz.p1 + 1)
                        --currentTrackIndex_;
                    SaveState();
                }
            }
            break;
        case HitAction::MusicTogglePlay: TogglePlayPause(); return;
        case HitAction::MusicPrev: PlayPrev(); return;
        case HitAction::MusicNext: PlayNext(false); return;
        case HitAction::MusicShuffle:
            shuffle_ = !shuffle_;
            SaveState();
            break;
        case HitAction::MusicRepeat:
            repeatMode_ = (RepeatMode)(((int)repeatMode_ + 1) % 3);
            SaveState();
            break;
        case HitAction::MusicMute: ToggleMute(); return;
        case HitAction::MusicDismiss:
            if (player_) player_->Stop();
            loadGen_++;
            pendingAutoPlay_ = false;
            isPlaying_ = false;
            isPaused_ = false;
            currentTrackPath_.clear();
            currentTrackIndex_ = -1;
            trackPosSec_ = 0.0;
            trackDurSec_ = 0.0;
            musicStatusMsg_.clear();
            SaveState();
            ComputeTargetGeometry();
            StartAnim();
            Render();
            return;

        // Todo
        case HitAction::InputTodoAdd: FocusForInput(InputId::TodoAdd); return;
        case HitAction::SubmitTodoAdd: {
            std::wstring t = Trim(inTodoAdd_.text);
            if (!t.empty()) {
                todos_.insert(todos_.begin(), {nextTodoId_++, t, false, 0});
                if (todoFilter_ == TodoFilter::Done)
                    todoFilter_ = TodoFilter::All;
                inTodoAdd_.Clear();
                SaveState();
            }
            break;
        }
        case HitAction::SetTodoFilter:
            todoFilter_ = (TodoFilter)hz.p1;
            SetScrollDirect(SCROLL_TODO, 0.0f);
            break;
        case HitAction::ClearDoneTodos:
            todos_.erase(
                std::remove_if(todos_.begin(), todos_.end(),
                               [](const TodoItem& t) { return t.done; }),
                todos_.end());
            SaveState();
            break;
        case HitAction::ToggleTodo:
            for (auto& t : todos_) {
                if (t.id == hz.p1) {
                    t.done = !t.done;
                    SaveState();
                    break;
                }
            }
            break;
        case HitAction::EditTodo:
            if (hz.p2 == 1 || isDoubleClick) {
                for (const auto& t : todos_) {
                    if (t.id == hz.p1) {
                        editingTodoId_ = t.id;
                        inTodoEdit_.SetText(t.text);
                        FocusForInput(InputId::TodoEdit);
                        return;
                    }
                }
            }
            break;
        case HitAction::InputTodoEdit: FocusForInput(InputId::TodoEdit); return;
        case HitAction::CycleTodoPriority:
            for (auto& t : todos_) {
                if (t.id == hz.p1) {
                    t.priority = (t.priority + 1) % 3;
                    SaveState();
                    break;
                }
            }
            break;
        case HitAction::DeleteTodo:
            todos_.erase(
                std::remove_if(todos_.begin(), todos_.end(),
                               [&](const TodoItem& t) { return t.id == hz.p1; }),
                todos_.end());
            SaveState();
            break;

        // Daily Musts
        case HitAction::InputMustAdd: FocusForInput(InputId::MustAdd); return;
        case HitAction::SubmitMustAdd: {
            std::wstring t = Trim(inMustAdd_.text);
            if (!t.empty()) {
                musts_.push_back({nextMustId_++, t, false, 0, 0});
                inMustAdd_.Clear();
                SaveState();
            }
            break;
        }
        case HitAction::ToggleMust:
            for (auto& m : musts_) {
                if (m.id == hz.p1) {
                    m.doneToday = !m.doneToday;
                    if (m.doneToday) {
                        m.currentStreak++;
                        if (m.currentStreak > m.bestStreak)
                            m.bestStreak = m.currentStreak;
                    } else if (m.currentStreak > 0) {
                        m.currentStreak--;
                    }
                    SaveState();
                    break;
                }
            }
            break;
        case HitAction::EditMust:
            if (hz.p2 == 1 || isDoubleClick) {
                for (const auto& m : musts_) {
                    if (m.id == hz.p1) {
                        editingMustId_ = m.id;
                        inMustEdit_.SetText(m.text);
                        FocusForInput(InputId::MustEdit);
                        return;
                    }
                }
            }
            break;
        case HitAction::InputMustEdit: FocusForInput(InputId::MustEdit); return;
        case HitAction::DeleteMust:
            musts_.erase(
                std::remove_if(musts_.begin(), musts_.end(),
                               [&](const MustItem& m) { return m.id == hz.p1; }),
                musts_.end());
            SaveState();
            break;
        case HitAction::ResetMustsToday:
            for (auto& m : musts_) {
                if (m.doneToday) {
                    m.doneToday = false;
                    if (m.currentStreak > 0) m.currentStreak--;
                }
            }
            SaveState();
            break;

        // Focus
        case HitAction::SetFocusPhase:
            SetFocusPhase((FocusPhase)hz.p1, false);
            return;
        case HitAction::FocusAdjust: {
            int d = hz.p1;
            if (GetKeyState(VK_SHIFT) & 0x8000) d *= 5;
            AdjustFocusMinutes(d);
            return;
        }
        case HitAction::FocusPreset:
            if (!focusRunning_) {
                if (focusPhase_ == FocusPhase::Focus) focusDurMin_ = hz.p1;
                else if (focusPhase_ == FocusPhase::ShortBreak)
                    shortBreakMin_ = hz.p1;
                else
                    longBreakMin_ = hz.p1;
                focusTotalSec_ = focusRemainingSec_ =
                    PhaseDurationSec(focusPhase_);
                focusStarted_ = false;
                SaveState();
            }
            break;
        case HitAction::FocusToggle: ToggleFocus(); return;
        case HitAction::FocusReset: ResetFocus(); return;
        case HitAction::FocusSkip: SkipFocusPhase(); return;
        case HitAction::FocusToggleAuto:
            focusAutoStart_ = !focusAutoStart_;
            SaveState();
            break;

        // Alarms & Reminders
        case HitAction::SetAlarmFilter:
            alarmFilter_ = (AlarmFilter)hz.p1;
            SetScrollDirect(SCROLL_ALARMS, 0.0f);
            break;
        case HitAction::OpenNewAlarm: OpenAlarmForm(0); return;
        case HitAction::EditAlarm: OpenAlarmForm(hz.p1); return;
        case HitAction::ToggleAlarmEnabled:
            for (auto& a : alarms_) {
                if (a.id == hz.p1) {
                    a.enabled = !a.enabled;
                    a.snoozeUntilEpoch = 0;
                    // If enabling a past one-time reminder, roll to tomorrow
                    if (a.enabled && !a.isAlarm &&
                        NextOccurrenceEpoch(a, LocalNowEpochSec()) < 0) {
                        SYSTEMTIME tmr =
                            EpochSecToSystemTime(LocalNowEpochSec() + 86400);
                        a.year = tmr.wYear;
                        a.month = tmr.wMonth;
                        a.day = tmr.wDay;
                    }
                    SaveState();
                    break;
                }
            }
            break;
        case HitAction::DeleteAlarm:
            alarms_.erase(
                std::remove_if(alarms_.begin(), alarms_.end(),
                               [&](const AlarmItem& a) { return a.id == hz.p1; }),
                alarms_.end());
            SaveState();
            break;
        case HitAction::CompleteReminderFromHome:
            for (auto& a : alarms_) {
                if (a.id == hz.p1 && !a.isAlarm) {
                    a.enabled = false;
                    a.snoozeUntilEpoch = 0;
                    SaveState();
                    break;
                }
            }
            break;
        case HitAction::AlarmFormSetType:
            alarmForm_.isAlarm = (hz.p1 != 0);
            break;
        case HitAction::InputAlarmTitle:
            FocusForInput(InputId::AlarmTitle);
            return;
        case HitAction::AlarmFormHourStep:
            alarmForm_.hour = (alarmForm_.hour + hz.p1 + 24) % 24;
            break;
        case HitAction::AlarmFormMinStep:
            alarmForm_.minute = (alarmForm_.minute + hz.p1 + 60) % 60;
            break;
        case HitAction::AlarmFormToggleAmPm:
            alarmForm_.hour = (alarmForm_.hour + 12) % 24;
            break;
        case HitAction::AlarmFormDateQuick: {
            SYSTEMTIME st =
                EpochSecToSystemTime(LocalNowEpochSec() + hz.p1 * 86400);
            alarmForm_.year = st.wYear;
            alarmForm_.month = st.wMonth;
            alarmForm_.day = st.wDay;
            break;
        }
        case HitAction::AlarmFormDateStep: {
            SYSTEMTIME s{};
            s.wYear = (WORD)alarmForm_.year;
            s.wMonth = (WORD)alarmForm_.month;
            s.wDay = (WORD)alarmForm_.day;
            s.wHour = 12;
            int64_t ep = SystemTimeToEpochSec(s) + hz.p1 * 86400;
            SYSTEMTIME ns = EpochSecToSystemTime(ep);
            alarmForm_.year = ns.wYear;
            alarmForm_.month = ns.wMonth;
            alarmForm_.day = ns.wDay;
            break;
        }
        case HitAction::AlarmFormQuickPreset: {
            SYSTEMTIME st =
                EpochSecToSystemTime(LocalNowEpochSec() + hz.p1 * 60);
            alarmForm_.isAlarm = false;
            alarmForm_.year = st.wYear;
            alarmForm_.month = st.wMonth;
            alarmForm_.day = st.wDay;
            alarmForm_.hour = st.wHour;
            alarmForm_.minute = st.wMinute;
            break;
        }
        case HitAction::AlarmFormToggleDay: {
            uint8_t bit = (uint8_t)(1 << hz.p1);
            uint8_t nm = alarmForm_.daysMask ^ bit;
            if (nm != 0) alarmForm_.daysMask = nm;
            break;
        }
        case HitAction::AlarmFormDayShortcut:
            alarmForm_.daysMask = (uint8_t)hz.p1;
            break;
        case HitAction::AlarmFormSetSound: alarmForm_.soundTone = hz.p1; break;
        case HitAction::AlarmFormPreviewSound:
            sounds_.Play(alarmForm_.soundTone, true);
            break;
        case HitAction::AlarmFormSave: SaveAlarmForm(); return;
        case HitAction::AlarmFormCancel:
            alarmForm_.open = false;
            activeInput_ = InputId::None;
            break;

        // Alert Banner
        case HitAction::AlertSnooze: SnoozeAlert(); return;
        case HitAction::AlertDismiss: DismissAlert(); return;
        default: break;
    }
    Render();
}

// ============================================================================
// Message Dispatch
// ============================================================================

void DynamicIslandApp::StepAnimationFrame() {
    if (!animating_ || !hwnd_) return;

    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    float dt = (qpcFreq_ > 0)
                   ? (float)((double)(now.QuadPart - lastAnimQpc_) /
                             (double)qpcFreq_)
                   : 0.016f;
    lastAnimQpc_ = now.QuadPart;
    dt = std::clamp(dt, 0.001f, 0.04f);

    // User-configurable spring damping (15% = bouncy, 58% = crisp sleek, 100% = none)
    float zeta = std::clamp(settings_.springDampingPct / 100.0f, 0.15f, 1.0f);
    float hoverPadW = (!expanded_ && activeAlert_.kind == AlertKind::None)
                          ? (springHover_.val * (uNotch_ ? 6.0f : 8.0f))
                          : 0.0f;
    float hoverPadH = (!expanded_ && activeAlert_.kind == AlertKind::None)
                          ? (springHover_.val * (uNotch_ ? 2.5f : 2.0f))
                          : 0.0f;

    springW_.target = targetW_ + hoverPadW;
    springH_.target = targetH_ + hoverPadH;
    springR_.target = targetR_;
    springTopFlat_.target = targetTopFlat_;
    springEdgeOffset_.target = targetEdgeOffset_;
    springShadow_.target = targetShadowAmt_;
    springTabIdx_.target = (float)activeTab_;
    springMusicGlow_.target = isPlaying_ ? 1.0f : 0.0f;
    springTimerGlow_.target = focusRunning_ ? 1.0f : 0.0f;

    bool sW = springW_.Step(dt, 16.5f, zeta, 0.20f);
    bool sH = springH_.Step(dt, 15.8f, zeta, 0.20f);
    bool sR = springR_.Step(dt, 17.0f, std::max(zeta, 0.55f), 0.12f);
    bool sF = springTopFlat_.Step(dt, 16.0f, std::max(zeta, 0.72f), 0.006f);
    bool sE = springEdgeOffset_.Step(dt, 16.0f, zeta, 0.10f);
    bool sS = springShadow_.Step(dt, 16.0f, std::max(zeta, 0.75f), 0.01f);
    bool sHv = springHover_.Step(dt, 22.0f, std::max(zeta * 0.9f, 0.45f), 0.008f);
    bool sTab = springTabIdx_.Step(dt, 19.5f, zeta, 0.006f);
    bool sMG = springMusicGlow_.Step(dt, 11.0f, 0.85f, 0.01f);
    bool sTG = springTimerGlow_.Step(dt, 11.0f, 0.85f, 0.01f);

    // Clamp rendered geometry strictly safe against low-damping overshoot
    curW_ = std::max(30.0f, springW_.val);
    curH_ = std::max(10.0f, springH_.val);
    curR_ = std::clamp(springR_.val, 0.0f, std::min(curW_, curH_) * 0.5f);
    curTopFlat_ = std::clamp(springTopFlat_.val, 0.0f, 1.0f);
    curEdgeOffset_ = std::max(0.0f, springEdgeOffset_.val);
    curShadowAmt_ = std::clamp(springShadow_.val, 0.0f, 1.35f);

    float targetDashA = (expanded_ && !uNotch_) ? 1.0f : 0.0f;
    float targetPillA = (!expanded_ && !uNotch_) ? 1.0f : 0.0f;
    float targetNotchA = uNotch_ ? 1.0f : 0.0f;

    contentAlpha_ +=
        (targetDashA - contentAlpha_) *
        (1.0f - std::exp((targetDashA > contentAlpha_ ? -18.0f : -28.0f) * dt));
    pillAlpha_ +=
        (targetPillA - pillAlpha_) *
        (1.0f - std::exp((targetPillA > pillAlpha_ ? -16.0f : -26.0f) * dt));
    notchAlpha_ +=
        (targetNotchA - notchAlpha_) *
        (1.0f - std::exp((targetNotchA > notchAlpha_ ? -16.0f : -28.0f) * dt));
    animPhase_ += dt;

    bool alphaDone =
        (std::fabs(contentAlpha_ - targetDashA) < 0.02f &&
         std::fabs(pillAlpha_ - targetPillA) < 0.02f &&
         std::fabs(notchAlpha_ - targetNotchA) < 0.02f);

    // Smooth trackpad scroll interpolation at 60-144 FPS
    bool scrollDone = true;
    float sK = 1.0f - std::exp(-22.0f * dt);
    for (int i = 0; i < 5; ++i) {
        float* sp = ScrollPtr(i);
        if (!sp) continue;
        float maxS = ScrollMax(i);
        scrollTarget_[i] = std::clamp(scrollTarget_[i], 0.0f, maxS);
        float diff = scrollTarget_[i] - *sp;
        if (std::fabs(diff) > 0.35f) {
            *sp += diff * sK;
            scrollDone = false;
        } else {
            *sp = scrollTarget_[i];
        }
    }

    bool sizeDone = sW && sH && sR && sF && sE && sS && sHv && sTab && sMG &&
                    sTG && alphaDone && scrollDone;
    if (sizeDone) {
        curW_ = targetW_ + hoverPadW;
        curH_ = targetH_ + hoverPadH;
        curR_ = targetR_;
        curTopFlat_ = targetTopFlat_;
        curEdgeOffset_ = targetEdgeOffset_;
        curShadowAmt_ = targetShadowAmt_;
        contentAlpha_ = targetDashA;
        pillAlpha_ = targetPillA;
        notchAlpha_ = targetNotchA;
        if (!expanded_) shrinkingWaitLeave_ = false;
    }

    UpdateWindowPosition();
    Render();

    bool keepPulse = isPlaying_ || (uNotch_ && focusRunning_) ||
                     activeAlert_.kind != AlertKind::None;
    if (sizeDone && !keepPulse) {
        animating_ = false;
    }
}

LRESULT DynamicIslandApp::HandleMessage(HWND hwnd,
                                        UINT msg,
                                        WPARAM wp,
                                        LPARAM lp) {
    switch (msg) {
        case WM_APP_QUIT:
            PostQuitMessage(0);
            return 0;

        case WM_APP_SETTINGS_CHANGED:
            ApplySettings(false);
            return 0;

        case WM_APP_MEDIA_CREATED: {
            auto* item = reinterpret_cast<IMFPMediaItem*>(lp);
            uint64_t gen = (uint64_t)wp;
            if (item) {
                if (gen == loadGen_ && player_) {
                    PROPVARIANT pd{};
                    PropVariantInit(&pd);
                    LONGLONG dur100 = 0;
                    if (SUCCEEDED(item->GetDuration(GUID_NULL, &pd)) &&
                        PropVarTo100ns(pd, &dur100) && dur100 > 0) {
                        trackDurSec_ = (double)dur100 / 10000000.0;
                    }
                    PropVariantClear(&pd);
                    player_->SetMediaItem(item);
                }
                item->Release();
            }
            return 0;
        }

        case WM_APP_MEDIA_SET: {
            HRESULT hr = (HRESULT)lp;
            if (SUCCEEDED(hr) && player_) {
                player_->SetVolume(volume_);
                player_->SetMute(muted_ ? TRUE : FALSE);
                PROPVARIANT pd{};
                PropVariantInit(&pd);
                LONGLONG dur100 = 0;
                if (SUCCEEDED(player_->GetDuration(GUID_NULL, &pd)) &&
                    PropVarTo100ns(pd, &dur100) && dur100 > 0) {
                    trackDurSec_ = (double)dur100 / 10000000.0;
                }
                PropVariantClear(&pd);
                if (pendingAutoPlay_) {
                    player_->Play();
                    isPlaying_ = true;
                    isPaused_ = false;
                } else {
                    isPlaying_ = false;
                    isPaused_ = true;
                }
                ComputeTargetGeometry();
                StartAnim();
            } else {
                musicStatusMsg_ = L"Could not play track";
                isPlaying_ = false;
                isPaused_ = false;
            }
            Render();
            return 0;
        }

        case WM_APP_MEDIA_ENDED:
            PlayNext(true);
            return 0;

        case WM_APP_MEDIA_ERROR:
            musicStatusMsg_ = L"Playback error";
            isPlaying_ = false;
            isPaused_ = false;
            ComputeTargetGeometry();
            StartAnim();
            Render();
            return 0;

        case WM_APP_TRAY:
            if (lp == WM_LBUTTONUP || lp == NIN_BALLOONUSERCLICK) {
                if (!uNotch_) {
                    if (activeAlert_.kind != AlertKind::None) {
                        SetForegroundWindow(hwnd_);
                    } else {
                        SetExpanded(true, true);
                    }
                }
            } else if (lp == WM_RBUTTONUP) {
                POINT pt{};
                GetCursorPos(&pt);
                ShowContextMenu(pt);
            }
            return 0;

        case WM_TIMER:
            if (wp == kTimerTickId) {
                if (++tickSubCount_ % 4 == 0) {
                    TickSecond();
                } else if (isPlaying_) {
                    UpdatePlaybackPosition();
                }
                // Avoid double-rendering while QPC animation loop owns frame pacing
                if (!hiddenForFullscreen_ && !animating_) Render();
            } else if (wp == kTimerHoverId) {
                CheckHoverCollapse();
            } else if (wp == kTimerCaretId) {
                if (activeInput_ != InputId::None) {
                    caretVisible_ = !caretVisible_;
                    Render();
                }
            } else if (wp == kTimerAlarmRepeatId) {
                if (activeAlert_.kind == AlertKind::Alarm ||
                    activeAlert_.kind == AlertKind::Reminder) {
                    activeAlert_.repeatCount++;
                    int maxRep =
                        (activeAlert_.kind == AlertKind::Alarm) ? 45 : 2;
                    if (activeAlert_.repeatCount < maxRep) {
                        sounds_.Play(activeAlert_.soundTone,
                                     settings_.enableSound);
                    } else {
                        KillTimer(hwnd_, kTimerAlarmRepeatId);
                    }
                } else {
                    KillTimer(hwnd_, kTimerAlarmRepeatId);
                }
            }
            return 0;

        case WM_MOUSEMOVE: {
            float lx = GET_X_LPARAM(lp) / uiScale_;
            float ly = GET_Y_LPARAM(lp) / uiScale_;
            OnMouseMove(lx, ly);
            return 0;
        }

        case WM_MOUSELEAVE:
            if (hotZoneIdx_ != -1 || hoveredPill_ || hoveredNotch_) {
                hotZoneIdx_ = -1;
                hoveredPill_ = false;
                hoveredNotch_ = false;
                springHover_.target = 0.0f;
                StartAnim();
                Render();
            }
            if (expanded_) CheckHoverCollapse();
            return 0;

        case WM_LBUTTONDOWN: {
            float lx = GET_X_LPARAM(lp) / uiScale_;
            float ly = GET_Y_LPARAM(lp) / uiScale_;
            OnLButtonDown(lx, ly);
            return 0;
        }

        case WM_LBUTTONUP: {
            float lx = GET_X_LPARAM(lp) / uiScale_;
            float ly = GET_Y_LPARAM(lp) / uiScale_;
            OnLButtonUp(lx, ly);
            return 0;
        }

        case WM_MBUTTONDOWN:
            OnMButtonDown();
            return 0;

        case WM_RBUTTONUP: {
            POINT pt{};
            GetCursorPos(&pt);
            ShowContextMenu(pt);
            return 0;
        }

        case WM_MOUSEWHEEL:
        case WM_POINTERWHEEL: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd_, &pt);
            float lx = pt.x / uiScale_;
            float ly = pt.y / uiScale_;
            OnMouseWheel(lx, ly, (short)HIWORD(wp));
            return 0;
        }

        case WM_KEYDOWN:
            OnKeyDown((UINT)wp);
            return 0;

        case WM_CHAR:
            OnChar((wchar_t)wp);
            return 0;

        case WM_MOUSEACTIVATE:
            return expanded_ ? MA_ACTIVATE : MA_NOACTIVATE;

        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                if (activeInput_ != InputId::None) {
                    if (activeInput_ == InputId::TodoEdit) editingTodoId_ = 0;
                    if (activeInput_ == InputId::MustEdit) editingMustId_ = 0;
                    if (activeInput_ == InputId::PlaylistRename)
                        renamingPlaylistIdx_ = -1;
                    activeInput_ = InputId::None;
                    SetNoActivateStyle(true);
                    Render();
                }
                if (expanded_ && !pinned_ && !modalDialogOpen_ &&
                    !contextMenuOpen_ &&
                    settings_.autoCollapseOnClickOutside &&
                    activeAlert_.kind != AlertKind::Alarm &&
                    activeAlert_.kind != AlertKind::Reminder &&
                    !IsCursorOverCard(8)) {
                    SetExpanded(false);
                }
            }
            return 0;

        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            UpdateMonitorRect();
            UpdateRefreshRate();
            uiScale_ = dpiScale_ * (settings_.scalePct / 100.0f);
            UpdateWindowPosition();
            Render();
            return 0;

        case WM_DESTROY:
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ============================================================================
// Drawing Primitives
// ============================================================================

D2D1_COLOR_F DynamicIslandApp::TabAccent(TabId tab) const {
    switch (tab) {
        case TabId::Music: return pal_.musicColor;
        case TabId::Todo: return pal_.todoColor;
        case TabId::Musts: return pal_.mustColor;
        case TabId::Focus:
            return (focusPhase_ == FocusPhase::ShortBreak)
                       ? pal_.breakColor
                       : (focusPhase_ == FocusPhase::LongBreak
                              ? pal_.longBreakColor
                              : pal_.focusColor);
        case TabId::Alarms: return pal_.warnColor;
        default: return pal_.accent;
    }
}

void DynamicIslandApp::AddHit(D2D1_RECT_F r,
                              HitAction a,
                              int p1,
                              int p2,
                              const std::wstring& s) {
    hitZones_.push_back({r, a, p1, p2, s});
}

bool DynamicIslandApp::IsHot(HitAction a, int p1, int p2) const {
    if (hotZoneIdx_ < 0 || hotZoneIdx_ >= (int)hitZones_.size()) return false;
    const auto& hz = hitZones_[hotZoneIdx_];
    return hz.action == a && hz.p1 == p1 && hz.p2 == p2;
}

void DynamicIslandApp::FillRound(D2D1_RECT_F r, float rad, D2D1_COLOR_F c) {
    brush_->SetColor(c);
    rt_->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), brush_.Get());
}

void DynamicIslandApp::StrokeRound(D2D1_RECT_F r,
                                   float rad,
                                   D2D1_COLOR_F c,
                                   float stroke) {
    brush_->SetColor(c);
    rt_->DrawRoundedRectangle(D2D1::RoundedRect(r, rad, rad), brush_.Get(),
                              stroke);
}

void DynamicIslandApp::DrawTextStr(const std::wstring& text,
                                   D2D1_RECT_F r,
                                   float size,
                                   DWRITE_FONT_WEIGHT weight,
                                   D2D1_COLOR_F c,
                                   DWRITE_TEXT_ALIGNMENT halign,
                                   DWRITE_PARAGRAPH_ALIGNMENT valign,
                                   bool tabular,
                                   bool ellipsis) {
    IDWriteTextFormat* fmt =
        GetTextFormat(size, weight, halign, tabular, ellipsis);
    if (!fmt) return;
    fmt->SetParagraphAlignment(valign);
    brush_->SetColor(c);

    ComPtr<IDWriteTextLayout> layout;
    float w = std::max(1.0f, r.right - r.left);
    float h = std::max(1.0f, r.bottom - r.top);
    if (SUCCEEDED(dwFactory_->CreateTextLayout(
            text.c_str(), (UINT32)text.size(), fmt, w, h,
            layout.GetAddressOf()))) {
        if (tabular && tabularTypo_) {
            layout->SetTypography(tabularTypo_.Get(), {0, (UINT32)text.size()});
        }
        rt_->DrawTextLayout({r.left, r.top}, layout.Get(), brush_.Get(),
                            D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
}

void DynamicIslandApp::DrawInputBox(D2D1_RECT_F r,
                                    InputId id,
                                    TextInputState& st) {
    st.lastRect = r;
    bool focused = (activeInput_ == id);
    D2D1_COLOR_F ac = TabAccent(activeTab_);
    FillRound(r, 9.0f, focused ? pal_.surfaceActive : pal_.surface);
    StrokeRound(r, 9.0f,
                focused ? WithAlpha(ac, 0.90f)
                        : MixColor(pal_.borderBtn, ac, 0.25f),
                focused ? 1.5f : 1.0f);

    D2D1_RECT_F tr = {r.left + 10.0f, r.top, r.right - 10.0f, r.bottom};
    IDWriteTextFormat* fmt = GetTextFormat(12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                                           DWRITE_TEXT_ALIGNMENT_LEADING,
                                           false, false);
    if (!fmt) return;
    fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

    if (st.text.empty() && !focused) {
        ComPtr<IDWriteTextLayout> phLay;
        float pw = std::max(1.0f, tr.right - tr.left);
        float ph = std::max(1.0f, tr.bottom - tr.top);
        if (SUCCEEDED(dwFactory_->CreateTextLayout(
                st.placeholder.c_str(), (UINT32)st.placeholder.size(), fmt, pw,
                ph, phLay.GetAddressOf()))) {
            brush_->SetColor(pal_.textMuted);
            rt_->DrawTextLayout({tr.left, tr.top}, phLay.Get(), brush_.Get(),
                                D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        return;
    }

    std::wstring display = st.text.empty() ? st.placeholder : st.text;
    ComPtr<IDWriteTextLayout> layout;
    float w = std::max(1.0f, tr.right - tr.left);
    float h = std::max(1.0f, tr.bottom - tr.top);
    if (FAILED(dwFactory_->CreateTextLayout(display.c_str(),
                                            (UINT32)display.size(), fmt, 10000.0f,
                                            h, layout.GetAddressOf())))
        return;

    float scrollX = 0.0f;
    float caretX = 0.0f, caretY = 0.0f;
    DWRITE_HIT_TEST_METRICS hm{};
    if (!st.text.empty()) {
        layout->HitTestTextPosition((UINT32)std::min(st.caret, st.text.size()),
                                    FALSE, &caretX, &caretY, &hm);
        if (caretX > w - 2.0f) scrollX = caretX - (w - 2.0f);
    }

    rt_->PushAxisAlignedClip(tr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    if (focused && !st.text.empty() && st.HasSelection()) {
        size_t a = std::min(st.selStart, st.selEnd);
        size_t b = std::max(st.selStart, st.selEnd);
        float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        DWRITE_HIT_TEST_METRICS m1{}, m2{};
        layout->HitTestTextPosition((UINT32)a, FALSE, &x1, &y1, &m1);
        layout->HitTestTextPosition((UINT32)b, FALSE, &x2, &y2, &m2);
        brush_->SetColor(WithAlpha(pal_.accent, 0.35f));
        rt_->FillRectangle({tr.left + x1 - scrollX, r.top + 6.0f,
                            tr.left + x2 - scrollX, r.bottom - 6.0f},
                           brush_.Get());
    }

    brush_->SetColor(st.text.empty() ? pal_.textMuted : pal_.textPrimary);
    rt_->DrawTextLayout({tr.left - scrollX, tr.top}, layout.Get(), brush_.Get(),
                        D2D1_DRAW_TEXT_OPTIONS_NONE);

    if (focused && caretVisible_) {
        float cx = tr.left + (st.text.empty() ? 0.0f : caretX) - scrollX;
        brush_->SetColor(pal_.accent);
        rt_->DrawLine({cx, r.top + 7.0f}, {cx, r.bottom - 7.0f}, brush_.Get(),
                      1.5f);
    }
    rt_->PopAxisAlignedClip();
}

void DynamicIslandApp::DrawEqualizer(float cx,
                                     float cy,
                                     float h,
                                     D2D1_COLOR_F c,
                                     bool anim) {
    brush_->SetColor(c);
    float bw = 2.6f, gap = 2.4f;
    float x0 = cx - (bw * 3.0f + gap * 2.0f) * 0.5f;
    for (int i = 0; i < 3; ++i) {
        float f = anim ? (0.35f + 0.65f * (0.5f + 0.5f * std::sin(animPhase_ * (6.2f + i * 1.9f) + i * 1.4f)))
                       : (i == 1 ? 0.55f : 0.32f);
        float bh = std::max(3.0f, h * f);
        D2D1_RECT_F br = {x0 + i * (bw + gap), cy - bh * 0.5f,
                          x0 + i * (bw + gap) + bw, cy + bh * 0.5f};
        rt_->FillRoundedRectangle(D2D1::RoundedRect(br, bw * 0.5f, bw * 0.5f),
                                  brush_.Get());
    }
}

void DynamicIslandApp::DrawArcRing(float cx,
                                   float cy,
                                   float radius,
                                   float stroke,
                                   float progress,
                                   D2D1_COLOR_F trackC,
                                   D2D1_COLOR_F progC,
                                   bool glow) {
    brush_->SetColor(trackC);
    rt_->DrawEllipse(D2D1::Ellipse({cx, cy}, radius, radius), brush_.Get(),
                     stroke);

    progress = std::clamp(progress, 0.0f, 1.0f);
    if (progress <= 0.002f) return;

    if (progress >= 0.998f) {
        if (glow) {
            brush_->SetColor(WithAlpha(progC, 0.22f));
            rt_->DrawEllipse(D2D1::Ellipse({cx, cy}, radius, radius),
                             brush_.Get(), stroke + 6.0f);
        }
        brush_->SetColor(progC);
        rt_->DrawEllipse(D2D1::Ellipse({cx, cy}, radius, radius), brush_.Get(),
                         stroke);
        return;
    }

    float startAng = -kPi * 0.5f;
    float endAng = startAng + progress * 2.0f * kPi;
    D2D1_POINT_2F p0 = {cx + std::cos(startAng) * radius,
                        cy + std::sin(startAng) * radius};
    D2D1_POINT_2F p1 = {cx + std::cos(endAng) * radius,
                        cy + std::sin(endAng) * radius};

    ComPtr<ID2D1PathGeometry> geo;
    if (FAILED(d2dFactory_->CreatePathGeometry(geo.GetAddressOf()))) return;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(geo->Open(sink.GetAddressOf()))) return;
    sink->BeginFigure(p0, D2D1_FIGURE_BEGIN_HOLLOW);
    D2D1_ARC_SEGMENT arc{};
    arc.point = p1;
    arc.size = {radius, radius};
    arc.rotationAngle = 0.0f;
    arc.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE;
    arc.arcSize = (progress > 0.5f) ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL;
    sink->AddArc(&arc);
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();

    if (glow) {
        brush_->SetColor(WithAlpha(progC, 0.22f));
        rt_->DrawGeometry(geo.Get(), brush_.Get(), stroke + 6.0f,
                          roundStroke_.Get());
    }
    brush_->SetColor(progC);
    rt_->DrawGeometry(geo.Get(), brush_.Get(), stroke, roundStroke_.Get());
}

void DynamicIslandApp::DrawScrollbar(D2D1_RECT_F area,
                                     float scroll,
                                     float maxScroll,
                                     int scrollId) {
    if (maxScroll <= 1.0f) {
        if (scrollId >= 0 && scrollId < 5) scrollMeta_[scrollId] = {};
        return;
    }
    D2D1_RECT_F track = {area.right - 11.0f, area.top + 2.0f,
                         area.right - 1.0f, area.bottom - 2.0f};
    float vh = std::max(1.0f, track.bottom - track.top);
    float thumbH = std::max(28.0f, vh * (vh / (vh + maxScroll)));
    float ratio = std::clamp(scroll / maxScroll, 0.0f, 1.0f);
    float ty = track.top + (vh - thumbH) * ratio;

    if (scrollId >= 0 && scrollId < 5) {
        scrollMeta_[scrollId] = {track, thumbH, maxScroll};
    }

    bool active = (draggingScrollbar_ && dragScrollId_ == scrollId);
    bool hot = IsHot(HitAction::ScrollbarDrag, scrollId) || active;
    D2D1_COLOR_F ac = TabAccent(activeTab_);

    // Recessed capsule track with crisp border
    FillRound(track, 5.0f,
              pal_.isLight ? D2D1::ColorF(0.10f, 0.16f, 0.30f, 0.08f)
                           : D2D1::ColorF(0.0f, 0.02f, 0.06f, 0.34f));
    StrokeRound(track, 5.0f,
                hot ? WithAlpha(ac, 0.45f) : pal_.borderCard, 0.9f);

    // Sleek draggable thumb (brightens & widens subtly on hover/drag)
    float inset = hot ? 1.0f : 1.5f;
    D2D1_RECT_F tr = {track.left + inset, ty + 1.0f, track.right - inset,
                      ty + thumbH - 1.0f};
    FillRound(tr, (tr.right - tr.left) * 0.5f,
              active ? ac
                     : (hot ? WithAlpha(ac, 0.85f)
                            : WithAlpha(MixColor(pal_.textSecondary, ac, 0.35f),
                                        0.72f)));

    // Generous 18px interactive hit zone so grabbing the bar is effortless!
    AddHit({area.right - 16.0f, area.top, area.right + 2.0f, area.bottom},
           HitAction::ScrollbarDrag, scrollId);
}

void DynamicIslandApp::DrawPillButton(D2D1_RECT_F r,
                                      const std::wstring& label,
                                      bool primary,
                                      bool hot,
                                      D2D1_COLOR_F accent,
                                      float fontSize) {
    float rad = (r.bottom - r.top) * 0.5f;
    if (primary) {
        D2D1_COLOR_F topC = MixColor(accent, D2D1::ColorF(1, 1, 1, 1),
                                     hot ? 0.26f : 0.14f);
        D2D1_COLOR_F botC = MixColor(accent, D2D1::ColorF(0, 0, 0, 1),
                                     hot ? 0.04f : 0.12f);
        D2D1_GRADIENT_STOP st[2] = {{0.0f, topC}, {1.0f, botC}};
        ComPtr<ID2D1GradientStopCollection> sc;
        ComPtr<ID2D1LinearGradientBrush> gb;
        if (SUCCEEDED(rt_->CreateGradientStopCollection(st, 2,
                                                        sc.GetAddressOf())) &&
            SUCCEEDED(rt_->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties({0, r.top}, {0, r.bottom}),
                sc.Get(), gb.GetAddressOf()))) {
            rt_->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), gb.Get());
        } else {
            FillRound(r, rad, topC);
        }
        StrokeRound(r, rad,
                    WithAlpha(MixColor(accent, D2D1::ColorF(1, 1, 1, 1), 0.45f),
                              hot ? 0.85f : 0.55f),
                    1.0f);
        DrawTextStr(label, r, fontSize, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    D2D1::ColorF(1, 1, 1, 1), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        FillRound(r, rad,
                  hot ? MixColor(pal_.surfaceHover, accent, 0.16f)
                      : pal_.surface);
        StrokeRound(r, rad,
                    hot ? WithAlpha(accent, 0.65f) : pal_.borderBtn, 1.0f);
        DrawTextStr(label, r, fontSize, DWRITE_FONT_WEIGHT_MEDIUM,
                    pal_.textPrimary, DWRITE_TEXT_ALIGNMENT_CENTER);
    }
}

void DynamicIslandApp::DrawToggleSwitch(D2D1_RECT_F r, bool on, bool hot) {
    float h = r.bottom - r.top;
    float rad = h * 0.5f;
    D2D1_COLOR_F onCol = pal_.warnColor;
    D2D1_COLOR_F bg = on ? onCol
                         : (hot ? pal_.surfaceActive : pal_.surfaceHover);
    FillRound(r, rad, bg);
    StrokeRound(r, rad, on ? WithAlpha(onCol, 0.90f) : pal_.borderBtn, 1.0f);
    float pad = 2.5f;
    float d = h - pad * 2.0f;
    float kx = on ? (r.right - pad - d) : (r.left + pad);
    D2D1_RECT_F kr = {kx, r.top + pad, kx + d, r.bottom - pad};
    FillRound(kr, d * 0.5f, D2D1::ColorF(1, 1, 1, 1));
    if (pal_.isLight && !on)
        StrokeRound(kr, d * 0.5f, D2D1::ColorF(0, 0, 0, 0.18f), 0.8f);
}

void DynamicIslandApp::DrawIcon(int iconId,
                                float cx,
                                float cy,
                                float sz,
                                D2D1_COLOR_F c,
                                float stroke) {
    brush_->SetColor(c);
    float r = sz * 0.5f;
    ID2D1StrokeStyle* ss = roundStroke_.Get();

    auto poly = [&](std::initializer_list<D2D1_POINT_2F> pts, bool fill,
                    bool closed) {
        ComPtr<ID2D1PathGeometry> g;
        if (FAILED(d2dFactory_->CreatePathGeometry(g.GetAddressOf()))) return;
        ComPtr<ID2D1GeometrySink> s;
        if (FAILED(g->Open(s.GetAddressOf()))) return;
        auto it = pts.begin();
        s->BeginFigure(*it, fill ? D2D1_FIGURE_BEGIN_FILLED
                                 : D2D1_FIGURE_BEGIN_HOLLOW);
        ++it;
        for (; it != pts.end(); ++it) s->AddLine(*it);
        s->EndFigure(closed ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
        s->Close();
        if (fill) rt_->FillGeometry(g.Get(), brush_.Get());
        else rt_->DrawGeometry(g.Get(), brush_.Get(), stroke, ss);
    };

    switch (iconId) {
        case ICON_CLOCK:
            rt_->DrawEllipse(D2D1::Ellipse({cx, cy}, r * 0.88f, r * 0.88f),
                             brush_.Get(), stroke);
            rt_->DrawLine({cx, cy}, {cx, cy - r * 0.45f}, brush_.Get(), stroke,
                          ss);
            rt_->DrawLine({cx, cy}, {cx + r * 0.34f, cy + r * 0.22f},
                          brush_.Get(), stroke, ss);
            break;
        case ICON_MUSIC:
            rt_->FillEllipse(D2D1::Ellipse({cx - r * 0.28f, cy + r * 0.42f},
                                           r * 0.28f, r * 0.21f),
                             brush_.Get());
            rt_->FillEllipse(D2D1::Ellipse({cx + r * 0.42f, cy + r * 0.26f},
                                           r * 0.28f, r * 0.21f),
                             brush_.Get());
            rt_->DrawLine({cx - r * 0.04f, cy + r * 0.40f},
                          {cx - r * 0.04f, cy - r * 0.56f}, brush_.Get(),
                          stroke, ss);
            rt_->DrawLine({cx + r * 0.66f, cy + r * 0.24f},
                          {cx + r * 0.66f, cy - r * 0.72f}, brush_.Get(),
                          stroke, ss);
            rt_->DrawLine({cx - r * 0.04f, cy - r * 0.56f},
                          {cx + r * 0.66f, cy - r * 0.72f}, brush_.Get(),
                          stroke * 1.15f, ss);
            break;
        case ICON_TODO:
            StrokeRound({cx - r * 0.78f, cy - r * 0.78f, cx + r * 0.78f,
                         cy + r * 0.78f},
                        r * 0.26f, c, stroke);
            poly({{cx - r * 0.36f, cy + r * 0.04f},
                  {cx - r * 0.08f, cy + r * 0.32f},
                  {cx + r * 0.40f, cy - r * 0.26f}},
                 false, false);
            break;
        case ICON_MUST:
        case ICON_FLAME:
            poly({{cx, cy - r * 0.85f},
                  {cx + r * 0.58f, cy - r * 0.05f},
                  {cx + r * 0.42f, cy + r * 0.62f},
                  {cx, cy + r * 0.85f},
                  {cx - r * 0.42f, cy + r * 0.62f},
                  {cx - r * 0.58f, cy - r * 0.05f}},
                 iconId == ICON_FLAME, true);
            if (iconId == ICON_MUST) {
                rt_->FillEllipse(D2D1::Ellipse({cx, cy + r * 0.22f}, r * 0.20f,
                                               r * 0.20f),
                                 brush_.Get());
            }
            break;
        case ICON_FOCUS:
            rt_->DrawEllipse(D2D1::Ellipse({cx, cy + r * 0.08f}, r * 0.74f,
                                           r * 0.74f),
                             brush_.Get(), stroke);
            rt_->DrawLine({cx - r * 0.28f, cy - r * 0.84f},
                          {cx + r * 0.28f, cy - r * 0.84f}, brush_.Get(),
                          stroke, ss);
            rt_->DrawLine({cx, cy + r * 0.08f}, {cx, cy - r * 0.34f},
                          brush_.Get(), stroke, ss);
            rt_->DrawLine({cx, cy + r * 0.08f},
                          {cx + r * 0.28f, cy + r * 0.08f}, brush_.Get(),
                          stroke, ss);
            break;
        case ICON_BELL:
        case ICON_ALARM_RING:
            poly({{cx - r * 0.68f, cy + r * 0.42f},
                  {cx - r * 0.48f, cy - r * 0.16f},
                  {cx - r * 0.28f, cy - r * 0.62f},
                  {cx, cy - r * 0.74f},
                  {cx + r * 0.28f, cy - r * 0.62f},
                  {cx + r * 0.48f, cy - r * 0.16f},
                  {cx + r * 0.68f, cy + r * 0.42f}},
                 false, true);
            rt_->DrawEllipse(D2D1::Ellipse({cx, cy + r * 0.66f}, r * 0.16f,
                                           r * 0.14f),
                             brush_.Get(), stroke);
            break;
        case ICON_PIN:
            rt_->DrawEllipse(D2D1::Ellipse({cx, cy - r * 0.32f}, r * 0.34f,
                                           r * 0.34f),
                             brush_.Get(), stroke);
            rt_->DrawLine({cx, cy + r * 0.04f}, {cx, cy + r * 0.82f},
                          brush_.Get(), stroke, ss);
            break;
        case ICON_CHEVRON_UP:
            poly({{cx - r * 0.56f, cy + r * 0.26f},
                  {cx, cy - r * 0.30f},
                  {cx + r * 0.56f, cy + r * 0.26f}},
                 false, false);
            break;
        case ICON_CHEVRON_LEFT:
            poly({{cx + r * 0.26f, cy - r * 0.52f},
                  {cx - r * 0.28f, cy},
                  {cx + r * 0.26f, cy + r * 0.52f}},
                 false, false);
            break;
        case ICON_CHEVRON_RIGHT:
            poly({{cx - r * 0.26f, cy - r * 0.52f},
                  {cx + r * 0.28f, cy},
                  {cx - r * 0.26f, cy + r * 0.52f}},
                 false, false);
            break;
        case ICON_PLAY:
            poly({{cx - r * 0.38f, cy - r * 0.62f},
                  {cx + r * 0.64f, cy},
                  {cx - r * 0.38f, cy + r * 0.62f}},
                 true, true);
            break;
        case ICON_PAUSE:
            FillRound({cx - r * 0.48f, cy - r * 0.58f, cx - r * 0.12f,
                       cy + r * 0.58f},
                      1.5f, c);
            FillRound({cx + r * 0.12f, cy - r * 0.58f, cx + r * 0.48f,
                       cy + r * 0.58f},
                      1.5f, c);
            break;
        case ICON_PREV:
            rt_->DrawLine({cx - r * 0.58f, cy - r * 0.52f},
                          {cx - r * 0.58f, cy + r * 0.52f}, brush_.Get(),
                          stroke * 1.15f, ss);
            poly({{cx + r * 0.56f, cy - r * 0.54f},
                  {cx - r * 0.38f, cy},
                  {cx + r * 0.56f, cy + r * 0.54f}},
                 true, true);
            break;
        case ICON_NEXT:
        case ICON_SKIP:
            rt_->DrawLine({cx + r * 0.58f, cy - r * 0.52f},
                          {cx + r * 0.58f, cy + r * 0.52f}, brush_.Get(),
                          stroke * 1.15f, ss);
            poly({{cx - r * 0.56f, cy - r * 0.54f},
                  {cx + r * 0.38f, cy},
                  {cx - r * 0.56f, cy + r * 0.54f}},
                 true, true);
            break;
        case ICON_SHUFFLE:
            poly({{cx - r * 0.72f, cy - r * 0.36f},
                  {cx - r * 0.14f, cy - r * 0.36f},
                  {cx + r * 0.24f, cy + r * 0.36f},
                  {cx + r * 0.72f, cy + r * 0.36f}},
                 false, false);
            poly({{cx - r * 0.72f, cy + r * 0.36f},
                  {cx - r * 0.14f, cy + r * 0.36f},
                  {cx + r * 0.24f, cy - r * 0.36f},
                  {cx + r * 0.72f, cy - r * 0.36f}},
                 false, false);
            break;
        case ICON_REPEAT:
        case ICON_REPEAT_ONE:
            StrokeRound({cx - r * 0.72f, cy - r * 0.44f, cx + r * 0.72f,
                         cy + r * 0.44f},
                        r * 0.32f, c, stroke);
            if (iconId == ICON_REPEAT_ONE) {
                rt_->DrawLine({cx, cy - r * 0.26f}, {cx, cy + r * 0.28f},
                              brush_.Get(), stroke, ss);
            }
            break;
        case ICON_VOL_ON:
        case ICON_VOL_OFF:
            poly({{cx - r * 0.68f, cy - r * 0.24f},
                  {cx - r * 0.32f, cy - r * 0.24f},
                  {cx + r * 0.08f, cy - r * 0.58f},
                  {cx + r * 0.08f, cy + r * 0.58f},
                  {cx - r * 0.32f, cy + r * 0.24f},
                  {cx - r * 0.68f, cy + r * 0.24f}},
                 true, true);
            if (iconId == ICON_VOL_ON) {
                rt_->DrawLine({cx + r * 0.36f, cy - r * 0.26f},
                              {cx + r * 0.52f, cy}, brush_.Get(), stroke, ss);
                rt_->DrawLine({cx + r * 0.52f, cy},
                              {cx + r * 0.36f, cy + r * 0.26f}, brush_.Get(),
                              stroke, ss);
            } else {
                rt_->DrawLine({cx + r * 0.30f, cy - r * 0.28f},
                              {cx + r * 0.76f, cy + r * 0.28f}, brush_.Get(),
                              stroke, ss);
                rt_->DrawLine({cx + r * 0.76f, cy - r * 0.28f},
                              {cx + r * 0.30f, cy + r * 0.28f}, brush_.Get(),
                              stroke, ss);
            }
            break;
        case ICON_FOLDER:
            poly({{cx - r * 0.78f, cy - r * 0.52f},
                  {cx - r * 0.16f, cy - r * 0.52f},
                  {cx + r * 0.04f, cy - r * 0.26f},
                  {cx + r * 0.78f, cy - r * 0.26f},
                  {cx + r * 0.78f, cy + r * 0.58f},
                  {cx - r * 0.78f, cy + r * 0.58f}},
                 false, true);
            break;
        case ICON_PLUS:
            rt_->DrawLine({cx - r * 0.58f, cy}, {cx + r * 0.58f, cy},
                          brush_.Get(), stroke * 1.1f, ss);
            rt_->DrawLine({cx, cy - r * 0.58f}, {cx, cy + r * 0.58f},
                          brush_.Get(), stroke * 1.1f, ss);
            break;
        case ICON_MINUS:
            rt_->DrawLine({cx - r * 0.58f, cy}, {cx + r * 0.58f, cy},
                          brush_.Get(), stroke * 1.1f, ss);
            break;
        case ICON_CLOSE:
            rt_->DrawLine({cx - r * 0.46f, cy - r * 0.46f},
                          {cx + r * 0.46f, cy + r * 0.46f}, brush_.Get(),
                          stroke, ss);
            rt_->DrawLine({cx + r * 0.46f, cy - r * 0.46f},
                          {cx - r * 0.46f, cy + r * 0.46f}, brush_.Get(),
                          stroke, ss);
            break;
        case ICON_CHECK:
            poly({{cx - r * 0.52f, cy + r * 0.04f},
                  {cx - r * 0.14f, cy + r * 0.44f},
                  {cx + r * 0.56f, cy - r * 0.40f}},
                 false, false);
            break;
        case ICON_EDIT:
            poly({{cx - r * 0.56f, cy + r * 0.58f},
                  {cx - r * 0.44f, cy + r * 0.14f},
                  {cx + r * 0.30f, cy - r * 0.60f},
                  {cx + r * 0.62f, cy - r * 0.28f},
                  {cx - r * 0.12f, cy + r * 0.46f}},
                 false, true);
            break;
        case ICON_TRASH:
            rt_->DrawLine({cx - r * 0.62f, cy - r * 0.42f},
                          {cx + r * 0.62f, cy - r * 0.42f}, brush_.Get(),
                          stroke, ss);
            StrokeRound({cx - r * 0.46f, cy - r * 0.42f, cx + r * 0.46f,
                         cy + r * 0.66f},
                        2.0f, c, stroke);
            rt_->DrawLine({cx - r * 0.20f, cy - r * 0.66f},
                          {cx + r * 0.20f, cy - r * 0.66f}, brush_.Get(),
                          stroke, ss);
            break;
        case ICON_RESET:
            DrawArcRing(cx, cy, r * 0.66f, stroke, 0.78f,
                        D2D1::ColorF(0, 0, 0, 0), c, false);
            poly({{cx + r * 0.26f, cy - r * 0.80f},
                  {cx + r * 0.68f, cy - r * 0.50f},
                  {cx + r * 0.24f, cy - r * 0.36f}},
                 true, true);
            break;
        case ICON_HEART:
        case ICON_HEART_FILL:
            poly({{cx, cy + r * 0.66f},
                  {cx - r * 0.68f, cy - r * 0.04f},
                  {cx - r * 0.56f, cy - r * 0.54f},
                  {cx - r * 0.20f, cy - r * 0.64f},
                  {cx, cy - r * 0.34f},
                  {cx + r * 0.20f, cy - r * 0.64f},
                  {cx + r * 0.56f, cy - r * 0.54f},
                  {cx + r * 0.68f, cy - r * 0.04f}},
                 iconId == ICON_HEART_FILL, true);
            break;
        case ICON_LIST:
            for (int i = -1; i <= 1; ++i) {
                float yy = cy + i * r * 0.44f;
                rt_->DrawLine({cx - r * 0.62f, yy}, {cx + r * 0.62f, yy},
                              brush_.Get(), stroke, ss);
            }
            break;
        case ICON_UP:
            poly({{cx - r * 0.48f, cy + r * 0.22f},
                  {cx, cy - r * 0.28f},
                  {cx + r * 0.48f, cy + r * 0.22f}},
                 false, false);
            break;
        case ICON_DOWN:
            poly({{cx - r * 0.48f, cy - r * 0.22f},
                  {cx, cy + r * 0.28f},
                  {cx + r * 0.48f, cy - r * 0.22f}},
                 false, false);
            break;
        default: break;
    }
}

// ============================================================================
// Master Render Pipeline (Per-Pixel Alpha Layered Window)
// ============================================================================

void DynamicIslandApp::BuildIslandGeometry(D2D1_RECT_F card,
                                           float radius,
                                           float topFlat,
                                           ComPtr<ID2D1Geometry>& outGeo) {
    float maxR = std::min((card.right - card.left) * 0.5f,
                          (card.bottom - card.top) * 0.5f);
    float br = std::clamp(radius, 0.0f, maxR);
    float f = std::clamp(topFlat, 0.0f, 1.0f);

    if (f <= 0.02f) {
        ComPtr<ID2D1RoundedRectangleGeometry> rr;
        if (SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect(card, br, br), rr.GetAddressOf()))) {
            outGeo.Attach(rr.Detach());
        }
        return;
    }

    bool bottomAnchor = (settings_.position == PositionAnchor::BottomCenter);
    float edgeR = br * (1.0f - f);
    float topR = bottomAnchor ? br : edgeR;
    float botR = bottomAnchor ? edgeR : br;

    ComPtr<ID2D1PathGeometry> path;
    if (FAILED(d2dFactory_->CreatePathGeometry(path.GetAddressOf()))) return;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(path->Open(sink.GetAddressOf()))) return;

    D2D1_POINT_2F startPt = {card.left + topR, card.top};
    sink->BeginFigure(startPt, D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine({card.right - topR, card.top});
    if (topR > 0.25f) {
        sink->AddArc(D2D1::ArcSegment(
            {card.right, card.top + topR}, {topR, topR}, 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    }
    sink->AddLine({card.right, card.bottom - botR});
    if (botR > 0.25f) {
        sink->AddArc(D2D1::ArcSegment(
            {card.right - botR, card.bottom}, {botR, botR}, 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    }
    sink->AddLine({card.left + botR, card.bottom});
    if (botR > 0.25f) {
        sink->AddArc(D2D1::ArcSegment(
            {card.left, card.bottom - botR}, {botR, botR}, 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    }
    sink->AddLine({card.left, card.top + topR});
    if (topR > 0.25f) {
        sink->AddArc(D2D1::ArcSegment(
            {card.left + topR, card.top}, {topR, topR}, 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    outGeo.Attach(path.Detach());
}

void DynamicIslandApp::DrawUNotchContent(D2D1_RECT_F card) {
    float cx = (card.left + card.right) * 0.5f;
    float cy = (card.top + card.bottom) * 0.5f +
               (settings_.position == PositionAnchor::BottomCenter ? -0.5f
                                                                   : 0.5f);

    float pulse = 0.5f + 0.5f * std::sin(animPhase_ * 4.8f);
    D2D1_COLOR_F dotCol = WithAlpha(pal_.textSecondary,
                                    hoveredNotch_ ? 0.92f : 0.46f);
    float dotR = hoveredNotch_ ? 3.0f : 2.5f;
    bool pulsing = false;

    if (activeAlert_.kind != AlertKind::None) {
        dotCol = (activeAlert_.kind == AlertKind::FocusComplete)
                     ? pal_.breakColor
                     : pal_.dangerColor;
        dotR = 2.6f + pulse * 0.9f;
        pulsing = true;
    } else if (focusRunning_) {
        dotCol = (focusPhase_ == FocusPhase::Focus)
                     ? pal_.focusColor
                     : (focusPhase_ == FocusPhase::ShortBreak
                            ? pal_.breakColor
                            : pal_.longBreakColor);
        dotR = 2.4f + pulse * 0.7f;
        pulsing = true;
    } else if (isPlaying_) {
        dotCol = pal_.musicColor;
        dotR = 2.4f + pulse * 0.7f;
        pulsing = true;
    }

    if (pulsing) {
        brush_->SetColor(WithAlpha(dotCol, 0.24f * notchAlpha_));
        rt_->FillEllipse(D2D1::Ellipse({cx, cy}, dotR + 2.6f, dotR + 2.6f),
                         brush_.Get());
    }
    brush_->SetColor(WithAlpha(dotCol, dotCol.a * notchAlpha_));
    rt_->FillEllipse(D2D1::Ellipse({cx, cy}, dotR, dotR), brush_.Get());
}

void DynamicIslandApp::Render() {
    if (!hwnd_ || !rt_ || !memDC_) return;
    if (wndW_ <= 0 || wndH_ <= 0) UpdateWindowPosition();
    EnsureDIB(wndW_, wndH_);
    if (!dib_) return;

    hitZones_.clear();

    // Fast-clear only the active [0..wndW_, 0..wndH_] sub-rect in the reusable DIB
    if (dibBits_ && dibCapW_ >= wndW_ && dibCapH_ >= wndH_) {
        size_t rowBytes = (size_t)wndW_ * 4;
        BYTE* base = static_cast<BYTE*>(dibBits_);
        size_t stride = (size_t)dibCapW_ * 4;
        for (int row = 0; row < wndH_; ++row) {
            memset(base + (size_t)row * stride, 0, rowBytes);
        }
    }

    RECT rcBind = {0, 0, wndW_, wndH_};
    if (FAILED(rt_->BindDC(memDC_, &rcBind))) return;

    rt_->BeginDraw();
    rt_->SetTransform(D2D1::Matrix3x2F::Scale(uiScale_, uiScale_));

    D2D1_RECT_F card = {kShadowPad, kShadowPad, kShadowPad + curW_,
                        kShadowPad + curH_};

    // Fast soft drop shadow (4 tuned layers; skips PathGeometry when rounded!)
    if (curShadowAmt_ > 0.05f) {
        const int kLayers = 4;
        for (int i = kLayers; i >= 1; --i) {
            float spread = i * 3.4f * (0.45f + 0.55f * curShadowAmt_);
            float dy = (settings_.position == PositionAnchor::BottomCenter
                            ? -i * 1.5f
                            : i * 1.8f) *
                       curShadowAmt_;
            D2D1_RECT_F sr = {card.left - spread,
                              card.top - spread * 0.45f * (1.0f - curTopFlat_) +
                                  dy,
                              card.right + spread, card.bottom + spread + dy};
            float a = pal_.shadow.a * curShadowAmt_ * (0.24f / (float)i);
            if (curTopFlat_ <= 0.02f) {
                FillRound(sr, curR_ + spread, WithAlpha(pal_.shadow, a));
            } else {
                ComPtr<ID2D1Geometry> sGeo;
                BuildIslandGeometry(sr, curR_ + spread, curTopFlat_, sGeo);
                if (sGeo) {
                    brush_->SetColor(WithAlpha(pal_.shadow, a));
                    rt_->FillGeometry(sGeo.Get(), brush_.Get());
                }
            }
        }
    }

    // Build exact island/U-notch silhouette geometry
    ComPtr<ID2D1Geometry> bodyGeo;
    BuildIslandGeometry(card, curR_, curTopFlat_, bodyGeo);

    // Rich midnight/slate/light vertical gradient + subtle ambient tab glow
    D2D1_COLOR_F tabCol = TabAccent(activeTab_);
    D2D1_COLOR_F topCol = pal_.bgTop;
    D2D1_COLOR_F botCol = pal_.bgBottom;
    if (expanded_ && !uNotch_) {
        topCol = MixColor(topCol, WithAlpha(tabCol, topCol.a),
                          pal_.isLight ? 0.08f : 0.15f);
        botCol = MixColor(botCol, WithAlpha(tabCol, botCol.a),
                          pal_.isLight ? 0.03f : 0.06f);
    }
    if (curTopFlat_ > 0.05f) {
        float minA = 0.96f;
        topCol.a = std::max(topCol.a, topCol.a + (minA - topCol.a) * curTopFlat_);
        botCol.a = std::max(botCol.a, botCol.a + (minA - botCol.a) * curTopFlat_);
    }
    D2D1_GRADIENT_STOP stops[2] = {{0.0f, topCol}, {1.0f, botCol}};
    ComPtr<ID2D1GradientStopCollection> stopCol;
    ComPtr<ID2D1LinearGradientBrush> bgBrush;
    if (bodyGeo &&
        SUCCEEDED(rt_->CreateGradientStopCollection(stops, 2,
                                                    stopCol.GetAddressOf())) &&
        SUCCEEDED(rt_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties({0, card.top},
                                                {0, card.bottom}),
            stopCol.Get(), bgBrush.GetAddressOf()))) {
        rt_->FillGeometry(bodyGeo.Get(), bgBrush.Get());
    } else {
        FillRound(card, curR_, botCol);
    }

    // Subtle colored ambient radial glow at top of expanded dashboard
    if (bodyGeo && expanded_ && !uNotch_ && contentAlpha_ > 0.05f) {
        D2D1_GRADIENT_STOP gstops[2] = {
            {0.0f, WithAlpha(tabCol, (pal_.isLight ? 0.16f : 0.22f) * contentAlpha_)},
            {1.0f, WithAlpha(tabCol, 0.0f)},
        };
        ComPtr<ID2D1GradientStopCollection> gsc;
        ComPtr<ID2D1RadialGradientBrush> rBrush;
        float cxGlow = (card.left + card.right) * 0.5f;
        if (SUCCEEDED(rt_->CreateGradientStopCollection(gstops, 2,
                                                        gsc.GetAddressOf())) &&
            SUCCEEDED(rt_->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties({cxGlow, card.top + 8.0f},
                                                    {0, 0}, curW_ * 0.55f,
                                                    curH_ * 0.52f),
                gsc.Get(), rBrush.GetAddressOf()))) {
            rt_->FillGeometry(bodyGeo.Get(), rBrush.Get());
        }
    }

    // Collapsed pill directional glows: GREEN from LEFT when music playing,
    // TIMER color from RIGHT when focus/break timer running!
    float mGlow = std::clamp(springMusicGlow_.val, 0.0f, 1.0f);
    float tGlow = std::clamp(springTimerGlow_.val, 0.0f, 1.0f);
    D2D1_COLOR_F timerGlowCol =
        (focusPhase_ == FocusPhase::ShortBreak)
            ? pal_.breakColor
            : (focusPhase_ == FocusPhase::LongBreak ? pal_.longBreakColor
                                                    : pal_.focusColor);
    if (bodyGeo && !expanded_ && !uNotch_ &&
        activeAlert_.kind == AlertKind::None && pillAlpha_ > 0.05f &&
        (mGlow > 0.02f || tGlow > 0.02f)) {
        float midY = (card.top + card.bottom) * 0.5f;
        float breathe = 0.88f + 0.12f * std::sin(animPhase_ * 3.2f);
        if (mGlow > 0.02f) {
            D2D1_GRADIENT_STOP mStops[2] = {
                {0.0f, WithAlpha(pal_.musicColor, 0.44f * mGlow * pillAlpha_ * breathe)},
                {1.0f, WithAlpha(pal_.musicColor, 0.0f)},
            };
            ComPtr<ID2D1GradientStopCollection> msc;
            ComPtr<ID2D1RadialGradientBrush> mBrush;
            if (SUCCEEDED(rt_->CreateGradientStopCollection(
                    mStops, 2, msc.GetAddressOf())) &&
                SUCCEEDED(rt_->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(
                        {card.left + 8.0f, midY}, {0, 0},
                        std::max(56.0f, curW_ * 0.54f),
                        std::max(26.0f, curH_ * 1.15f)),
                    msc.Get(), mBrush.GetAddressOf()))) {
                rt_->FillGeometry(bodyGeo.Get(), mBrush.Get());
            }
        }
        if (tGlow > 0.02f) {
            D2D1_GRADIENT_STOP tStops[2] = {
                {0.0f, WithAlpha(timerGlowCol, 0.44f * tGlow * pillAlpha_ * breathe)},
                {1.0f, WithAlpha(timerGlowCol, 0.0f)},
            };
            ComPtr<ID2D1GradientStopCollection> tsc;
            ComPtr<ID2D1RadialGradientBrush> tBrush;
            if (SUCCEEDED(rt_->CreateGradientStopCollection(
                    tStops, 2, tsc.GetAddressOf())) &&
                SUCCEEDED(rt_->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(
                        {card.right - 8.0f, midY}, {0, 0},
                        std::max(56.0f, curW_ * 0.54f),
                        std::max(26.0f, curH_ * 1.15f)),
                    tsc.Get(), tBrush.GetAddressOf()))) {
                rt_->FillGeometry(bodyGeo.Get(), tBrush.Get());
            }
        }
    }

    // Crisp rim border (horizontal green/timer tint on pill, active tab tint when expanded, pulse on alert)
    D2D1_COLOR_F rimA = pal_.borderTop;
    D2D1_COLOR_F rimB = pal_.borderBottom;
    bool horizRim = false;
    if (activeAlert_.kind != AlertKind::None) {
        float pulse = 0.5f + 0.5f * std::sin(animPhase_ * 6.0f);
        D2D1_COLOR_F alertCol = (activeAlert_.kind == AlertKind::FocusComplete)
                                    ? pal_.breakColor
                                    : pal_.dangerColor;
        rimA = WithAlpha(alertCol, 0.55f + 0.42f * pulse);
        rimB = WithAlpha(alertCol, 0.30f + 0.35f * pulse);
    } else if (expanded_ && !uNotch_) {
        rimA = WithAlpha(MixColor(tabCol, D2D1::ColorF(1, 1, 1, 1), 0.25f),
                         pal_.isLight ? 0.55f : 0.62f);
        rimB = WithAlpha(tabCol, pal_.isLight ? 0.24f : 0.28f);
    } else if (!expanded_ && !uNotch_ && (mGlow > 0.04f || tGlow > 0.04f)) {
        horizRim = true;
        rimA = MixColor(pal_.borderTop, WithAlpha(pal_.musicColor, 0.90f),
                        mGlow);
        rimB = MixColor(pal_.borderTop, WithAlpha(timerGlowCol, 0.90f),
                        tGlow);
    } else if ((hoveredPill_ && !expanded_ && !uNotch_) ||
               (hoveredNotch_ && uNotch_)) {
        rimA = WithAlpha(pal_.accent, 0.78f);
        rimB = WithAlpha(pal_.musicColor, 0.45f);
    }
    D2D1_GRADIENT_STOP bstops[2] = {{0.0f, rimA}, {1.0f, rimB}};
    ComPtr<ID2D1GradientStopCollection> bcol;
    ComPtr<ID2D1LinearGradientBrush> bBrush;
    D2D1_RECT_F br = {card.left + 0.6f, card.top + 0.6f, card.right - 0.6f,
                      card.bottom - 0.6f};
    ComPtr<ID2D1Geometry> rimGeo;
    BuildIslandGeometry(br, std::max(0.0f, curR_ - 0.6f), curTopFlat_, rimGeo);
    D2D1_POINT_2F gp0 = horizRim ? D2D1::Point2F(card.left, card.top)
                                 : D2D1::Point2F(0, card.top);
    D2D1_POINT_2F gp1 = horizRim ? D2D1::Point2F(card.right, card.top)
                                 : D2D1::Point2F(0, card.bottom);
    if (rimGeo &&
        SUCCEEDED(rt_->CreateGradientStopCollection(bstops, 2,
                                                    bcol.GetAddressOf())) &&
        SUCCEEDED(rt_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(gp0, gp1), bcol.Get(),
            bBrush.GetAddressOf()))) {
        rt_->DrawGeometry(rimGeo.Get(), bBrush.Get(),
                          activeAlert_.kind != AlertKind::None
                              ? 1.8f
                              : (expanded_ ? 1.35f : (horizRim ? 1.35f : 1.15f)));
    }

    // Clip contents cleanly using ONE single PushLayer (avoids nested offscreen bitmaps!)
    if (bodyGeo) {
        if (uNotch_ && notchAlpha_ > 0.04f) {
            rt_->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(),
                                                 bodyGeo.Get(),
                                                 D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                 D2D1::IdentityMatrix(),
                                                 notchAlpha_),
                           nullptr);
            DrawUNotchContent(card);
            rt_->PopLayer();
        } else if (!uNotch_) {
            if (activeAlert_.kind != AlertKind::None && !expanded_) {
                if (pillAlpha_ > 0.05f && curW_ > 160.0f && curH_ > 40.0f) {
                    rt_->PushLayer(D2D1::LayerParameters(
                                       D2D1::InfiniteRect(), bodyGeo.Get(),
                                       D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                       D2D1::IdentityMatrix(), pillAlpha_),
                                   nullptr);
                    DrawAlertContent(card);
                    rt_->PopLayer();
                }
            } else if (expanded_ && contentAlpha_ > 0.08f && curW_ > 320.0f &&
                       curH_ > 180.0f) {
                rt_->PushLayer(D2D1::LayerParameters(
                                   D2D1::InfiniteRect(), bodyGeo.Get(),
                                   D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                   D2D1::IdentityMatrix(), contentAlpha_),
                               nullptr);
                DrawDashboardContent(card);
                rt_->PopLayer();
            } else if (!expanded_ && pillAlpha_ > 0.05f && curW_ > 74.0f &&
                       curH_ > 24.0f) {
                rt_->PushLayer(D2D1::LayerParameters(
                                   D2D1::InfiniteRect(), bodyGeo.Get(),
                                   D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                   D2D1::IdentityMatrix(), pillAlpha_),
                               nullptr);
                DrawPillContent(card);
                rt_->PopLayer();
            } else if (notchAlpha_ > 0.08f) {
                rt_->PushLayer(D2D1::LayerParameters(
                                   D2D1::InfiniteRect(), bodyGeo.Get(),
                                   D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                   D2D1::IdentityMatrix(), notchAlpha_),
                               nullptr);
                DrawUNotchContent(card);
                rt_->PopLayer();
            }
        }
    }

    HRESULT hr = rt_->EndDraw();
    if (SUCCEEDED(hr)) {
        POINT ptDst = {wndX_, wndY_};
        SIZE szWnd = {wndW_, wndH_};
        POINT ptSrc = {0, 0};
        BLENDFUNCTION bf{};
        bf.BlendOp = AC_SRC_OVER;
        bf.SourceConstantAlpha = 255;
        bf.AlphaFormat = AC_SRC_ALPHA;
        UpdateLayeredWindow(hwnd_, nullptr, &ptDst, &szWnd, memDC_, &ptSrc, 0,
                            &bf, ULW_ALPHA);
    }
}

void DynamicIslandApp::DrawPillContent(D2D1_RECT_F card) {
    AddHit(card, HitAction::ExpandPill);

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t timeBuf[32];
    if (settings_.use24HourClock) {
        if (settings_.showSeconds)
            swprintf(timeBuf, 32, L"%02d:%02d:%02d", st.wHour, st.wMinute,
                     st.wSecond);
        else
            swprintf(timeBuf, 32, L"%02d:%02d", st.wHour, st.wMinute);
    } else {
        int h12 = st.wHour % 12;
        if (h12 == 0) h12 = 12;
        if (settings_.showSeconds)
            swprintf(timeBuf, 32, L"%d:%02d:%02d %ls", h12, st.wMinute,
                     st.wSecond, st.wHour >= 12 ? L"PM" : L"AM");
        else
            swprintf(timeBuf, 32, L"%d:%02d %ls", h12, st.wMinute,
                     st.wHour >= 12 ? L"PM" : L"AM");
    }

    bool showMusic = isPlaying_ || (isPaused_ && !currentTrackPath_.empty());
    bool showFocus = focusStarted_;
    int64_t upDiff = 0;
    int upIdx = FindSoonestUpcomingAlarm(&upDiff, true);
    bool showUp = (upIdx >= 0);

    float cy = (card.top + card.bottom) * 0.5f;
    float xLeft = card.left + 14.0f;
    float xRight = card.right - 14.0f;

    if (!showMusic && !showFocus && !showUp) {
        DrawTextStr(timeBuf, {card.left + 10.0f, card.top, card.right - 10.0f,
                              card.bottom},
                    13.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        return;
    }

    if (showMusic) {
        DrawEqualizer(xLeft + 8.0f, cy, 14.0f, pal_.musicColor, isPlaying_);
        std::wstring title = GetFileNameNoExt(currentTrackPath_);
        DrawTextStr(title, {xLeft + 21.0f, card.top, xLeft + 104.0f,
                            card.bottom},
                    11.5f, DWRITE_FONT_WEIGHT_MEDIUM, pal_.textSecondary);
        xLeft += 110.0f;
    }

    if (showUp) {
        float bx = xRight - 42.0f;
        DrawIcon(ICON_BELL, bx + 6.0f, cy, 12.0f, pal_.warnColor, 1.5f);
        std::wstring cd = FormatRelativeCountdown(upDiff);
        if (cd.rfind(L"in ", 0) == 0) cd = cd.substr(3);
        DrawTextStr(cd, {bx + 14.0f, card.top, xRight + 2.0f, card.bottom},
                    11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.warnColor,
                    DWRITE_TEXT_ALIGNMENT_LEADING,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        xRight -= 50.0f;
    }

    if (showFocus) {
        float fx = xRight - 72.0f;
        float prog = (focusTotalSec_ > 0)
                         ? 1.0f - (float)focusRemainingSec_ / focusTotalSec_
                         : 0.0f;
        D2D1_COLOR_F fc = (focusPhase_ == FocusPhase::Focus)
                              ? pal_.focusColor
                              : (focusPhase_ == FocusPhase::ShortBreak
                                     ? pal_.breakColor
                                     : pal_.longBreakColor);
        DrawArcRing(fx + 9.0f, cy, 7.5f, 2.0f, prog,
                    WithAlpha(pal_.textMuted, 0.35f), fc, false);
        DrawTextStr(FormatDurationMMSS(focusRemainingSec_),
                    {fx + 21.0f, card.top, xRight + 2.0f, card.bottom}, 11.8f,
                    DWRITE_FONT_WEIGHT_SEMI_BOLD, fc,
                    DWRITE_TEXT_ALIGNMENT_LEADING,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        xRight -= 78.0f;
    }

    DrawTextStr(timeBuf, {xLeft, card.top, xRight, card.bottom}, 13.0f,
                DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
}

void DynamicIslandApp::DrawAlertContent(D2D1_RECT_F card) {
    float cy = (card.top + card.bottom) * 0.5f;
    D2D1_COLOR_F badgeCol = (activeAlert_.kind == AlertKind::FocusComplete)
                                ? pal_.breakColor
                                : pal_.dangerColor;

    // Pulsing icon badge
    float pulse = 0.5f + 0.5f * std::sin(animPhase_ * 6.0f);
    float bcx = card.left + 38.0f;
    rt_->FillEllipse(D2D1::Ellipse({bcx, cy}, 20.0f + pulse * 3.0f,
                                   20.0f + pulse * 3.0f),
                     [&]() {
                         brush_->SetColor(WithAlpha(badgeCol, 0.16f));
                         return brush_.Get();
                     }());
    rt_->FillEllipse(D2D1::Ellipse({bcx, cy}, 18.0f, 18.0f), [&]() {
        brush_->SetColor(WithAlpha(badgeCol, 0.28f));
        return brush_.Get();
    }());
    DrawIcon(activeAlert_.kind == AlertKind::FocusComplete ? ICON_FOCUS
                                                           : ICON_BELL,
             bcx, cy, 18.0f, badgeCol, 1.8f);

    float tx = card.left + 68.0f;
    float tr = card.right - 148.0f;
    std::wstring tag =
        (activeAlert_.kind == AlertKind::FocusComplete) ? L"FOCUS COMPLETE"
                                                        : L"REMINDER";
    DrawTextStr(tag, {tx, card.top + 16.0f, tr, card.top + 32.0f}, 9.5f,
                DWRITE_FONT_WEIGHT_BOLD, badgeCol);
    DrawTextStr(activeAlert_.title, {tx, card.top + 30.0f, tr, card.top + 56.0f},
                15.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
    DrawTextStr(activeAlert_.subtitle,
                {tx, card.top + 54.0f, tr, card.top + 74.0f}, 11.5f,
                DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary);

    // Snooze / Dismiss buttons
    D2D1_RECT_F b1 = {card.right - 138.0f, cy - 28.0f, card.right - 16.0f,
                      cy - 2.0f};
    std::wstring l1 = (activeAlert_.kind == AlertKind::FocusComplete)
                          ? (focusRunning_ ? L"Open Focus" : L"Start Next")
                          : L"Snooze 5m";
    DrawPillButton(b1, l1, true, IsHot(HitAction::AlertSnooze), badgeCol, 11.0f);
    AddHit(b1, HitAction::AlertSnooze);

    D2D1_RECT_F b2 = {card.right - 138.0f, cy + 4.0f, card.right - 16.0f,
                      cy + 30.0f};
    DrawPillButton(b2, L"Dismiss", false, IsHot(HitAction::AlertDismiss),
                   badgeCol, 11.0f);
    AddHit(b2, HitAction::AlertDismiss);
}

void DynamicIslandApp::DrawDashboardContent(D2D1_RECT_F card) {
    DrawTabBar(card);

    // Hairline below nav bar
    brush_->SetColor(pal_.hairline);
    rt_->DrawLine({card.left + 16.0f, card.top + 52.0f},
                  {card.right - 16.0f, card.top + 52.0f}, brush_.Get(), 1.0f);

    D2D1_RECT_F area = {card.left + 16.0f, card.top + 60.0f,
                        card.right - 16.0f, card.bottom - 14.0f};

    switch (activeTab_) {
        case TabId::Time: DrawTimeTab(area); break;
        case TabId::Music: DrawMusicTab(area); break;
        case TabId::Todo: DrawTodoTab(area); break;
        case TabId::Musts: DrawMustsTab(area); break;
        case TabId::Focus: DrawFocusTab(area); break;
        case TabId::Alarms: DrawAlarmsTab(area); break;
    }
}

void DynamicIslandApp::DrawTabBar(D2D1_RECT_F card) {
    struct TabDef {
        TabId id;
        int icon;
        const wchar_t* label;
    };
    static const TabDef kTabs[6] = {
        {TabId::Time, ICON_CLOCK, L"Time"},
        {TabId::Music, ICON_MUSIC, L"Music"},
        {TabId::Todo, ICON_TODO, L"Todo"},
        {TabId::Musts, ICON_MUST, L"Musts"},
        {TabId::Focus, ICON_FOCUS, L"Focus"},
        {TabId::Alarms, ICON_BELL, L"Remind"},
    };

    float x0 = card.left + 12.0f;
    float y = card.top + 11.0f;
    float h = 34.0f;
    float tabW = 68.0f;
    float gap = 3.0f;

    // Sleek bordered tray framing the 6 module tabs
    D2D1_RECT_F tray = {x0 - 3.0f, y - 2.0f,
                        x0 + 6 * tabW + 5 * gap + 3.0f, y + h + 2.0f};
    FillRound(tray, 12.0f,
              pal_.isLight ? D2D1::ColorF(0.10f, 0.16f, 0.30f, 0.055f)
                           : D2D1::ColorF(0.0f, 0.02f, 0.06f, 0.28f));
    StrokeRound(tray, 12.0f, pal_.borderCard, 1.0f);

    // Spring-animated sliding glowing indicator pill behind active tab!
    float slideX = x0 + std::clamp(springTabIdx_.val, -0.15f, 5.15f) *
                            (tabW + gap);
    D2D1_COLOR_F activeCol = TabAccent(activeTab_);
    D2D1_RECT_F indR = {slideX, y + 1.0f, slideX + tabW, y + h - 1.0f};
    FillRound(indR, 9.5f, WithAlpha(activeCol, pal_.isLight ? 0.22f : 0.28f));
    StrokeRound(indR, 9.5f, WithAlpha(activeCol, 0.72f), 1.2f);

    float x = x0;
    for (const auto& t : kTabs) {
        D2D1_RECT_F tr = {x, y + 1.0f, x + tabW, y + h - 1.0f};
        bool active = (activeTab_ == t.id);
        bool hot = IsHot(HitAction::SelectTab, (int)t.id);
        D2D1_COLOR_F tCol = TabAccent(t.id);
        if (!active && hot) {
            FillRound(tr, 9.5f, WithAlpha(tCol, 0.14f));
            StrokeRound(tr, 9.5f, WithAlpha(tCol, 0.42f), 1.0f);
        }
        D2D1_COLOR_F fg = active ? pal_.textPrimary
                                 : (hot ? pal_.textPrimary : pal_.textSecondary);
        DrawIcon(t.icon, tr.left + 14.0f, (tr.top + tr.bottom) * 0.5f, 12.5f,
                 active ? tCol : WithAlpha(tCol, hot ? 0.95f : 0.72f), 1.55f);
        DrawTextStr(t.label, {tr.left + 25.0f, tr.top, tr.right - 4.0f,
                              tr.bottom},
                    10.8f,
                    active ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                           : DWRITE_FONT_WEIGHT_MEDIUM,
                    fg);
        AddHit(tr, HitAction::SelectTab, (int)t.id);
        x += tabW + gap;
    }

    // Bordered Pin & Collapse buttons on right
    D2D1_RECT_F pinR = {card.right - 64.0f, y + 3.0f, card.right - 38.0f,
                        y + h - 3.0f};
    bool pinHot = IsHot(HitAction::TogglePin);
    FillRound(pinR, 13.0f,
              pinned_ ? WithAlpha(activeCol, 0.28f)
                      : (pinHot ? pal_.surfaceHover : pal_.surface));
    StrokeRound(pinR, 13.0f,
                pinned_ ? WithAlpha(activeCol, 0.78f)
                        : (pinHot ? pal_.borderBtn : pal_.borderCard),
                1.0f);
    DrawIcon(ICON_PIN, (pinR.left + pinR.right) * 0.5f,
             (pinR.top + pinR.bottom) * 0.5f, 12.5f,
             pinned_ ? activeCol : pal_.textSecondary, 1.45f);
    AddHit(pinR, HitAction::TogglePin);

    D2D1_RECT_F colR = {card.right - 34.0f, y + 3.0f, card.right - 8.0f,
                        y + h - 3.0f};
    bool colHot = IsHot(HitAction::Collapse);
    FillRound(colR, 13.0f, colHot ? pal_.surfaceHover : pal_.surface);
    StrokeRound(colR, 13.0f, colHot ? pal_.borderBtn : pal_.borderCard, 1.0f);
    DrawIcon(ICON_CHEVRON_UP, (colR.left + colR.right) * 0.5f,
             (colR.top + colR.bottom) * 0.5f, 12.5f, pal_.textSecondary, 1.6f);
    AddHit(colR, HitAction::Collapse);
}

// ============================================================================
// Tab 1: Time (Home) — Contextual Dashboard
// ============================================================================

void DynamicIslandApp::DrawTimeTab(D2D1_RECT_F area) {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    wchar_t mainTime[32], ampm[8]{}, dateBuf[64];
    if (settings_.use24HourClock) {
        if (settings_.showSeconds)
            swprintf(mainTime, 32, L"%02d:%02d:%02d", st.wHour, st.wMinute,
                     st.wSecond);
        else
            swprintf(mainTime, 32, L"%02d:%02d", st.wHour, st.wMinute);
    } else {
        int h12 = st.wHour % 12;
        if (h12 == 0) h12 = 12;
        if (settings_.showSeconds)
            swprintf(mainTime, 32, L"%d:%02d:%02d", h12, st.wMinute, st.wSecond);
        else
            swprintf(mainTime, 32, L"%d:%02d", h12, st.wMinute);
        wcscpy_s(ampm, st.wHour >= 12 ? L"PM" : L"AM");
    }

    static const wchar_t* kDays[] = {L"Sunday",    L"Monday",   L"Tuesday",
                                     L"Wednesday", L"Thursday", L"Friday",
                                     L"Saturday"};
    static const wchar_t* kMonths[] = {
        L"January", L"February", L"March",     L"April",   L"May",      L"June",
        L"July",    L"August",   L"September", L"October", L"November", L"December"};
    swprintf(dateBuf, 64, L"%ls, %ls %d", kDays[st.wDayOfWeek % 7],
             kMonths[(st.wMonth - 1) % 12], st.wDay);

    bool showMusic = isPlaying_ || (isPaused_ && !currentTrackPath_.empty());
    bool showFocus = focusStarted_;
    int64_t upDiff = 0;
    int upIdx = FindSoonestUpcomingAlarm(&upDiff, false);
    bool showUp = (upIdx >= 0);

    int activeCards = (showMusic ? 1 : 0) + (showFocus ? 1 : 0) +
                      (showUp ? 1 : 0);

    // Quick counts for compact summary pills
    int todoOpen = 0;
    for (const auto& t : todos_)
        if (!t.done) ++todoOpen;
    int mustDone = 0;
    for (const auto& m : musts_)
        if (m.doneToday) ++mustDone;

    auto drawClockLine = [&](float top, float h, float sz) {
        float timeW = 140.0f;
        IDWriteTextFormat* fmt = GetTextFormat(sz, DWRITE_FONT_WEIGHT_LIGHT,
                                               DWRITE_TEXT_ALIGNMENT_CENTER,
                                               true, false);
        if (fmt) {
            ComPtr<IDWriteTextLayout> lay;
            if (SUCCEEDED(dwFactory_->CreateTextLayout(
                    mainTime, (UINT32)wcslen(mainTime), fmt,
                    area.right - area.left, h, lay.GetAddressOf()))) {
                DWRITE_TEXT_METRICS tm{};
                if (SUCCEEDED(lay->GetMetrics(&tm))) timeW = tm.width;
            }
        }
        DrawTextStr(mainTime, {area.left, top, area.right, top + h}, sz,
                    DWRITE_FONT_WEIGHT_LIGHT, pal_.textPrimary,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);
        if (ampm[0]) {
            float midX = (area.left + area.right) * 0.5f;
            float ax = midX + timeW * 0.5f + 7.0f;
            DrawTextStr(ampm, {ax, top + h * 0.44f, area.right, top + h - 4.0f},
                        sz > 54.0f ? 15.5f : 12.5f, DWRITE_FONT_WEIGHT_MEDIUM,
                        pal_.textMuted);
        }
    };

    if (activeCards == 0) {
        // Spacious calm hero clock + glance cards
        drawClockLine(area.top + 28.0f, 78.0f, 64.0f);
        DrawTextStr(dateBuf, {area.left, area.top + 108.0f, area.right,
                              area.top + 132.0f},
                    14.0f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);

        // Quick glance / launch tiles
        float ty = area.bottom - 94.0f;
        float th = 78.0f;
        float gap = 10.0f;
        float tw = (area.right - area.left - gap * 2.0f) / 3.0f;

        auto drawTile = [&](int idx, int icon, D2D1_COLOR_F col,
                            const std::wstring& k, const std::wstring& v,
                            HitAction act) {
            D2D1_RECT_F tr = {area.left + idx * (tw + gap), ty,
                              area.left + idx * (tw + gap) + tw, ty + th};
            bool hot = IsHot(act);
            FillRound(tr, 14.0f,
                      hot ? MixColor(pal_.surfaceHover, col, 0.22f)
                          : MixColor(pal_.surface, col,
                                     pal_.isLight ? 0.10f : 0.13f));
            StrokeRound(tr, 14.0f,
                        WithAlpha(col, hot ? 0.78f : 0.36f),
                        hot ? 1.3f : 1.0f);
            FillRound({tr.left + 12.0f, tr.top + 11.0f, tr.left + 36.0f,
                       tr.top + 35.0f},
                      8.0f, WithAlpha(col, 0.22f));
            DrawIcon(icon, tr.left + 24.0f, tr.top + 23.0f, 14.0f, col, 1.65f);
            DrawTextStr(k, {tr.left + 13.0f, tr.top + 38.0f, tr.right - 10.0f,
                            tr.top + 54.0f},
                        10.2f, DWRITE_FONT_WEIGHT_BOLD, WithAlpha(col, 0.90f));
            DrawTextStr(v, {tr.left + 13.0f, tr.top + 52.0f, tr.right - 10.0f,
                            tr.bottom - 8.0f},
                        13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
            AddHit(tr, act);
        };

        std::wstring musicVal = folderTracks_.empty()
                                    ? L"Pick folder"
                                    : (std::to_wstring(folderTracks_.size()) +
                                       L" tracks");
        drawTile(0, ICON_MUSIC, pal_.musicColor, L"MUSIC", musicVal,
                 HitAction::JumpMusic);
        drawTile(1, ICON_FOCUS, pal_.focusColor, L"FOCUS",
                 std::to_wstring(focusDurMin_) + L"m ready",
                 HitAction::JumpFocus);
        std::wstring planVal = std::to_wstring(todoOpen) + L" todo • " +
                               std::to_wstring(mustDone) + L"/" +
                               std::to_wstring(musts_.size());
        drawTile(2, ICON_MUST, pal_.accent, L"TODAY", planVal,
                 HitAction::JumpMusts);
        return;
    }

    // Compact Clock Header + Contextual Active Cards
    float clockTop = area.top + (activeCards == 1 ? 18.0f : (activeCards == 2 ? 8.0f : 2.0f));
    float clockSize = activeCards == 3 ? 40.0f : 48.0f;
    float clockH = activeCards == 3 ? 48.0f : 58.0f;

    drawClockLine(clockTop, clockH, clockSize);

    float dateY = clockTop + clockH - 2.0f;
    DrawTextStr(dateBuf, {area.left, dateY, area.right, dateY + 20.0f}, 12.0f,
                DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary,
                DWRITE_TEXT_ALIGNMENT_CENTER);

    float cy = dateY + (activeCards == 3 ? 28.0f : 34.0f);
    float cardH = 56.0f;
    float gap = 8.0f;

    // 1. Contextual Music Card
    if (showMusic) {
        D2D1_RECT_F cr = {area.left, cy, area.right, cy + cardH};
        FillRound(cr, 14.0f,
                  MixColor(pal_.surface, pal_.musicColor,
                           pal_.isLight ? 0.08f : 0.11f));
        StrokeRound(cr, 14.0f, WithAlpha(pal_.musicColor, 0.36f), 1.05f);

        float midY = (cr.top + cr.bottom) * 0.5f;
        FillRound({cr.left + 12.0f, midY - 16.0f, cr.left + 44.0f, midY + 16.0f},
                  10.0f, WithAlpha(pal_.musicColor, 0.16f));
        DrawEqualizer(cr.left + 28.0f, midY, 16.0f, pal_.musicColor, isPlaying_);

        D2D1_RECT_F infoR = {cr.left + 54.0f, cr.top + 6.0f, cr.right - 122.0f,
                             cr.top + 40.0f};
        AddHit(infoR, HitAction::JumpMusic);
        std::wstring title = GetFileNameNoExt(currentTrackPath_);
        DrawTextStr(title, {infoR.left, cr.top + 9.0f, infoR.right,
                            cr.top + 27.0f},
                    12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
        std::wstring sub =
            FormatDurationMMSS(trackPosSec_) + L" / " +
            FormatDurationMMSS(trackDurSec_) + L"  •  " +
            GetActivePlaylistName();
        DrawTextStr(sub, {infoR.left, cr.top + 26.0f, infoR.right,
                          cr.top + 41.0f},
                    10.2f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_LEADING,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);

        // Mini seek bar (wider track + visible knob)
        D2D1_RECT_F sb = {infoR.left, cr.bottom - 11.0f, infoR.right,
                          cr.bottom - 6.0f};
        bool sbHot = IsHot(HitAction::MusicSeek) || draggingSeek_;
        FillRound(sb, 2.5f, WithAlpha(pal_.textMuted, 0.30f));
        float prog = (trackDurSec_ > 0.1)
                         ? std::clamp((float)(trackPosSec_ / trackDurSec_),
                                      0.0f, 1.0f)
                         : 0.0f;
        float knobX = sb.left + (sb.right - sb.left) * prog;
        if (prog > 0.0f)
            FillRound({sb.left, sb.top, knobX, sb.bottom}, 2.5f,
                      pal_.musicColor);
        if (!currentTrackPath_.empty()) {
            float kr = sbHot ? 5.0f : 3.8f;
            brush_->SetColor(D2D1::ColorF(1, 1, 1, 1));
            rt_->FillEllipse(D2D1::Ellipse({knobX, (sb.top + sb.bottom) * 0.5f},
                                           kr, kr),
                             brush_.Get());
        }
        AddHit({sb.left - 3.0f, sb.top - 5.0f, sb.right + 3.0f, sb.bottom + 5.0f},
               HitAction::MusicSeek);

        // Prev / Play / Next buttons
        auto iconBtn = [&](float bx, int icon, HitAction act, bool primary) {
            D2D1_RECT_F br = {bx - 15.0f, midY - 15.0f, bx + 15.0f, midY + 15.0f};
            bool hot = IsHot(act);
            FillRound(br, 15.0f,
                      primary ? (hot ? MixColor(pal_.musicColor,
                                                D2D1::ColorF(1, 1, 1, 1), 0.15f)
                                     : pal_.musicColor)
                              : (hot ? pal_.surfaceHover
                                     : D2D1::ColorF(0, 0, 0, 0)));
            DrawIcon(icon, bx, midY, primary ? 12.0f : 11.5f,
                     primary ? D2D1::ColorF(1, 1, 1, 1) : pal_.textPrimary,
                     1.5f);
            AddHit(br, act);
        };
        iconBtn(cr.right - 92.0f, ICON_PREV, HitAction::MusicPrev, false);
        iconBtn(cr.right - 58.0f, isPlaying_ ? ICON_PAUSE : ICON_PLAY,
                HitAction::MusicTogglePlay, true);
        iconBtn(cr.right - 24.0f, ICON_NEXT, HitAction::MusicNext, false);

        cy += cardH + gap;
    }

    // 2. Contextual Focus Timer Card
    if (showFocus) {
        D2D1_RECT_F cr = {area.left, cy, area.right, cy + cardH};
        D2D1_COLOR_F fCardCol = (focusPhase_ == FocusPhase::Focus)
                                    ? pal_.focusColor
                                    : (focusPhase_ == FocusPhase::ShortBreak
                                           ? pal_.breakColor
                                           : pal_.longBreakColor);
        FillRound(cr, 14.0f,
                  MixColor(pal_.surface, fCardCol,
                           pal_.isLight ? 0.08f : 0.11f));
        StrokeRound(cr, 14.0f, WithAlpha(fCardCol, 0.36f), 1.05f);

        float midY = (cr.top + cr.bottom) * 0.5f;
        D2D1_COLOR_F fc = (focusPhase_ == FocusPhase::Focus)
                              ? pal_.focusColor
                              : (focusPhase_ == FocusPhase::ShortBreak
                                     ? pal_.breakColor
                                     : pal_.longBreakColor);
        float prog = (focusTotalSec_ > 0)
                         ? 1.0f - (float)focusRemainingSec_ / focusTotalSec_
                         : 0.0f;
        DrawArcRing(cr.left + 28.0f, midY, 15.0f, 3.0f, prog,
                    WithAlpha(pal_.textMuted, 0.25f), fc, true);

        D2D1_RECT_F infoR = {cr.left + 54.0f, cr.top + 6.0f, cr.right - 92.0f,
                             cr.bottom - 6.0f};
        AddHit(infoR, HitAction::JumpFocus);
        std::wstring phLabel =
            (focusPhase_ == FocusPhase::Focus)
                ? L"Focus Session"
                : (focusPhase_ == FocusPhase::ShortBreak ? L"Short Break"
                                                         : L"Long Break");
        DrawTextStr(FormatDurationMMSS(focusRemainingSec_),
                    {infoR.left, cr.top + 9.0f, infoR.left + 84.0f,
                     cr.top + 33.0f},
                    18.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                    DWRITE_TEXT_ALIGNMENT_LEADING,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        DrawTextStr(phLabel + (focusRunning_ ? L" • Running" : L" • Paused"),
                    {infoR.left, cr.top + 32.0f, infoR.right, cr.bottom - 6.0f},
                    10.8f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary);

        D2D1_RECT_F rBtn = {cr.right - 74.0f, midY - 15.0f, cr.right - 44.0f,
                            midY + 15.0f};
        FillRound(rBtn, 15.0f,
                  IsHot(HitAction::FocusReset) ? pal_.surfaceHover
                                               : D2D1::ColorF(0, 0, 0, 0));
        DrawIcon(ICON_RESET, (rBtn.left + rBtn.right) * 0.5f, midY, 13.0f,
                 pal_.textSecondary, 1.5f);
        AddHit(rBtn, HitAction::FocusReset);

        D2D1_RECT_F pBtn = {cr.right - 40.0f, midY - 15.0f, cr.right - 10.0f,
                            midY + 15.0f};
        FillRound(pBtn, 15.0f,
                  IsHot(HitAction::FocusToggle)
                      ? MixColor(fc, D2D1::ColorF(1, 1, 1, 1), 0.14f)
                      : fc);
        DrawIcon(focusRunning_ ? ICON_PAUSE : ICON_PLAY,
                 (pBtn.left + pBtn.right) * 0.5f, midY, 12.0f,
                 D2D1::ColorF(1, 1, 1, 1), 1.5f);
        AddHit(pBtn, HitAction::FocusToggle);

        cy += cardH + gap;
    }

    // 3. Contextual Upcoming Reminder / Alarm Card
    if (showUp) {
        const AlarmItem& a = alarms_[upIdx];
        D2D1_RECT_F cr = {area.left, cy, area.right, cy + cardH};
        D2D1_COLOR_F rCardCol = a.isAlarm ? pal_.dangerColor : pal_.warnColor;
        FillRound(cr, 14.0f,
                  MixColor(pal_.surface, rCardCol,
                           pal_.isLight ? 0.08f : 0.11f));
        StrokeRound(cr, 14.0f, WithAlpha(rCardCol, 0.36f), 1.05f);

        float midY = (cr.top + cr.bottom) * 0.5f;
        D2D1_COLOR_F bc = a.isAlarm ? pal_.dangerColor : pal_.warnColor;
        FillRound({cr.left + 12.0f, midY - 16.0f, cr.left + 44.0f, midY + 16.0f},
                  10.0f, WithAlpha(bc, 0.16f));
        DrawIcon(ICON_BELL, cr.left + 28.0f, midY, 15.0f, bc, 1.6f);

        D2D1_RECT_F infoR = {cr.left + 54.0f, cr.top + 6.0f, cr.right - 56.0f,
                             cr.bottom - 6.0f};
        AddHit(infoR, HitAction::JumpAlarms);
        DrawTextStr(a.title, {infoR.left, cr.top + 10.0f, infoR.right,
                              cr.top + 29.0f},
                    12.8f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
        std::wstring meta =
            L"Reminder • " +
            FormatTimeHM(a.hour, a.minute, settings_.use24HourClock) +
            L"  •  " + FormatRelativeCountdown(upDiff);
        DrawTextStr(meta, {infoR.left, cr.top + 29.0f, infoR.right,
                           cr.bottom - 8.0f},
                    10.8f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary);

        if (!a.isAlarm) {
            D2D1_RECT_F chk = {cr.right - 40.0f, midY - 14.0f, cr.right - 12.0f,
                               midY + 14.0f};
            FillRound(chk, 14.0f,
                      IsHot(HitAction::CompleteReminderFromHome, a.id)
                          ? WithAlpha(pal_.breakColor, 0.25f)
                          : pal_.surfaceHover);
            DrawIcon(ICON_CHECK, (chk.left + chk.right) * 0.5f, midY, 12.0f,
                     pal_.breakColor, 1.7f);
            AddHit(chk, HitAction::CompleteReminderFromHome, a.id);
        } else {
            DrawIcon(ICON_CHEVRON_RIGHT, cr.right - 24.0f, midY, 12.0f,
                     pal_.textMuted, 1.5f);
        }
        cy += cardH + gap;
    }

    // Subtle footer glance chips if there is spare room (<3 active cards)
    if (activeCards < 3) {
        float fy = area.bottom - 26.0f;
        D2D1_RECT_F c1 = {area.left, fy, area.left + 112.0f, fy + 24.0f};
        bool h1 = IsHot(HitAction::JumpTodo);
        FillRound(c1, 12.0f,
                  h1 ? WithAlpha(pal_.todoColor, 0.24f)
                     : WithAlpha(pal_.todoColor, 0.12f));
        StrokeRound(c1, 12.0f,
                    WithAlpha(pal_.todoColor, h1 ? 0.72f : 0.36f), 1.0f);
        DrawTextStr(std::to_wstring(todoOpen) + L" open tasks", c1, 10.8f,
                    DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.todoColor,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(c1, HitAction::JumpTodo);

        D2D1_RECT_F c2 = {area.left + 120.0f, fy, area.left + 242.0f,
                          fy + 24.0f};
        bool h2 = IsHot(HitAction::JumpMusts);
        FillRound(c2, 12.0f,
                  h2 ? WithAlpha(pal_.mustColor, 0.24f)
                     : WithAlpha(pal_.mustColor, 0.12f));
        StrokeRound(c2, 12.0f,
                    WithAlpha(pal_.mustColor, h2 ? 0.72f : 0.36f), 1.0f);
        DrawTextStr(L"Musts: " + std::to_wstring(mustDone) + L"/" +
                        std::to_wstring(musts_.size()),
                    c2, 10.8f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.mustColor,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(c2, HitAction::JumpMusts);
    }
}

// ============================================================================
// Tab 2: Music Player (Folder Picker, Playlists, Playback Controls)
// ============================================================================

void DynamicIslandApp::DrawMusicTab(D2D1_RECT_F area) {
    // Header row: Playlist dropdown pill | Pick Folder | Playlists button
    float hy = area.top;
    D2D1_RECT_F plPill = {area.left, hy, area.left + 188.0f, hy + 28.0f};
    bool plHot = IsHot(HitAction::TogglePlaylistDrawer);
    FillRound(plPill, 9.0f,
              playlistDrawerOpen_ ? WithAlpha(pal_.musicColor, 0.20f)
                                  : (plHot ? pal_.surfaceHover : pal_.surface));
    StrokeRound(plPill, 9.0f,
                playlistDrawerOpen_ ? WithAlpha(pal_.musicColor, 0.78f)
                                    : (plHot ? WithAlpha(pal_.musicColor, 0.55f)
                                             : pal_.borderBtn),
                1.0f);
    DrawIcon(ICON_LIST, plPill.left + 14.0f, hy + 14.0f, 12.0f,
             pal_.musicColor, 1.5f);
    std::wstring plLabel =
        GetActivePlaylistName() + L" (" +
        std::to_wstring(GetActiveTrackList().size()) + L")";
    DrawTextStr(plLabel, {plPill.left + 28.0f, hy, plPill.right - 22.0f,
                          hy + 28.0f},
                11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
    DrawIcon(ICON_DOWN, plPill.right - 12.0f, hy + 14.0f, 9.0f,
             pal_.textSecondary, 1.5f);
    AddHit(plPill, HitAction::TogglePlaylistDrawer);

    D2D1_RECT_F folderBtn = {area.right - 116.0f, hy, area.right, hy + 28.0f};
    bool fHot = IsHot(HitAction::PickFolder);
    FillRound(folderBtn, 9.0f,
              fHot ? WithAlpha(pal_.musicColor, 0.24f)
                   : WithAlpha(pal_.musicColor, 0.13f));
    StrokeRound(folderBtn, 9.0f,
                WithAlpha(pal_.musicColor, fHot ? 0.78f : 0.42f), 1.0f);
    DrawIcon(ICON_FOLDER, folderBtn.left + 16.0f, hy + 14.0f, 12.5f,
             pal_.musicColor, 1.5f);
    DrawTextStr(L"Pick Folder",
                {folderBtn.left + 28.0f, hy, folderBtn.right - 8.0f, hy + 28.0f},
                11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                DWRITE_TEXT_ALIGNMENT_CENTER);
    AddHit(folderBtn, HitAction::PickFolder);

    D2D1_RECT_F mgmtBtn = {area.right - 208.0f, hy, area.right - 122.0f,
                           hy + 28.0f};
    bool mHot = IsHot(HitAction::TogglePlaylistDrawer);
    FillRound(mgmtBtn, 9.0f, mHot ? pal_.surfaceHover : pal_.surface);
    StrokeRound(mgmtBtn, 9.0f, mHot ? WithAlpha(pal_.musicColor, 0.55f) : pal_.borderBtn, 1.0f);
    DrawTextStr(L"+ Playlist", mgmtBtn, 11.0f, DWRITE_FONT_WEIGHT_MEDIUM,
                pal_.textPrimary, DWRITE_TEXT_ALIGNMENT_CENTER);
    AddHit(mgmtBtn, HitAction::TogglePlaylistDrawer);

    // Now Playing Card
    D2D1_RECT_F np = {area.left, hy + 36.0f, area.right, hy + 114.0f};
    FillRound(np, 14.0f,
              MixColor(pal_.surface, pal_.musicColor,
                       pal_.isLight ? 0.08f : 0.11f));
    StrokeRound(np, 14.0f, WithAlpha(pal_.musicColor, 0.36f), 1.1f);

    std::wstring npTitle = currentTrackPath_.empty()
                               ? (musicStatusMsg_.empty() ? L"Nothing playing"
                                                          : musicStatusMsg_)
                               : GetFileNameNoExt(currentTrackPath_);
    std::wstring npSub = currentTrackPath_.empty()
                             ? (musicFolder_.empty()
                                    ? L"Choose a folder with music files"
                                    : GetParentFolderName(musicFolder_ + L"\\x"))
                             : GetParentFolderName(currentTrackPath_);
    if (!musicStatusMsg_.empty() && !currentTrackPath_.empty())
        npSub = musicStatusMsg_;

    bool hasTrack = !currentTrackPath_.empty() || isPlaying_ || isPaused_;
    float timeRight = hasTrack ? (np.right - 38.0f) : (np.right - 14.0f);
    DrawTextStr(npTitle, {np.left + 14.0f, np.top + 8.0f,
                          hasTrack ? np.right - 134.0f : np.right - 108.0f,
                          np.top + 27.0f},
                13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);
    DrawTextStr(npSub, {np.left + 14.0f, np.top + 26.0f,
                        hasTrack ? np.right - 134.0f : np.right - 108.0f,
                        np.top + 41.0f},
                10.5f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted);

    std::wstring timeStr = FormatDurationMMSS(trackPosSec_) + L" / " +
                           FormatDurationMMSS(trackDurSec_);
    DrawTextStr(timeStr, {timeRight - 92.0f, np.top + 10.0f, timeRight,
                          np.top + 30.0f},
                10.8f, DWRITE_FONT_WEIGHT_MEDIUM, pal_.textSecondary,
                DWRITE_TEXT_ALIGNMENT_TRAILING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);

    if (hasTrack) {
        D2D1_RECT_F dmR = {np.right - 32.0f, np.top + 9.0f, np.right - 10.0f,
                           np.top + 31.0f};
        bool dmHot = IsHot(HitAction::MusicDismiss);
        FillRound(dmR, 11.0f,
                  dmHot ? WithAlpha(pal_.dangerColor, 0.24f) : pal_.surface);
        StrokeRound(dmR, 11.0f,
                    dmHot ? WithAlpha(pal_.dangerColor, 0.72f)
                          : pal_.borderBtn,
                    1.0f);
        DrawIcon(ICON_CLOSE, (dmR.left + dmR.right) * 0.5f,
                 (dmR.top + dmR.bottom) * 0.5f, 9.5f,
                 dmHot ? pal_.dangerColor : pal_.textSecondary, 1.5f);
        AddHit(dmR, HitAction::MusicDismiss);
    }

    // Seek Bar (cleanly separated from transport buttons below!)
    D2D1_RECT_F sb = {np.left + 14.0f, np.top + 41.0f, np.right - 14.0f,
                      np.top + 47.0f};
    bool sbHot = IsHot(HitAction::MusicSeek) || draggingSeek_;
    FillRound(sb, 3.0f, WithAlpha(pal_.textMuted, 0.30f));
    float sProg = (trackDurSec_ > 0.1)
                      ? std::clamp((float)(trackPosSec_ / trackDurSec_), 0.0f,
                                   1.0f)
                      : 0.0f;
    float knobX = sb.left + (sb.right - sb.left) * sProg;
    if (sProg > 0.0f)
        FillRound({sb.left, sb.top, knobX, sb.bottom}, 3.0f, pal_.musicColor);
    if (!currentTrackPath_.empty() && trackDurSec_ > 0.1) {
        float kr = sbHot ? 6.0f : 5.0f;
        brush_->SetColor(WithAlpha(pal_.musicColor, 0.32f));
        rt_->FillEllipse(D2D1::Ellipse({knobX, (sb.top + sb.bottom) * 0.5f},
                                       kr + 2.5f, kr + 2.5f),
                         brush_.Get());
        brush_->SetColor(D2D1::ColorF(1, 1, 1, 1));
        rt_->FillEllipse(D2D1::Ellipse({knobX, (sb.top + sb.bottom) * 0.5f},
                                       kr, kr),
                         brush_.Get());
    }
    AddHit({sb.left - 3.0f, sb.top - 5.0f, sb.right + 3.0f, sb.bottom + 4.0f},
           HitAction::MusicSeek);

    // Transport Controls Row (pushed down 2px for zero overlap with seek bar)
    float cy = np.top + 65.0f;
    float midX = (np.left + np.right) * 0.5f - 30.0f;
    auto ctrlBtn = [&](float x, int icon, HitAction act, bool active,
                       bool primary) {
        float rad = primary ? 13.0f : 11.5f;
        D2D1_RECT_F br = {x - rad, cy - rad, x + rad, cy + rad};
        bool hot = IsHot(act);
        if (primary) {
            FillRound(br, rad,
                      hot ? MixColor(pal_.musicColor, D2D1::ColorF(1, 1, 1, 1),
                                     0.16f)
                          : pal_.musicColor);
        } else {
            FillRound(br, rad,
                      active ? WithAlpha(pal_.musicColor, 0.24f)
                             : (hot ? pal_.surfaceHover : pal_.surface));
            StrokeRound(br, rad,
                        active ? WithAlpha(pal_.musicColor, 0.65f)
                               : (hot ? pal_.borderBtn : pal_.borderCard),
                        1.0f);
        }
        DrawIcon(icon, x, cy, primary ? 11.0f : 11.5f,
                 primary ? D2D1::ColorF(1, 1, 1, 1)
                         : (active ? pal_.musicColor : pal_.textSecondary),
                 1.45f);
        AddHit(br, act);
    };

    ctrlBtn(midX - 66.0f, ICON_SHUFFLE, HitAction::MusicShuffle, shuffle_,
            false);
    ctrlBtn(midX - 34.0f, ICON_PREV, HitAction::MusicPrev, false, false);
    ctrlBtn(midX, isPlaying_ ? ICON_PAUSE : ICON_PLAY,
            HitAction::MusicTogglePlay, false, true);
    ctrlBtn(midX + 34.0f, ICON_NEXT, HitAction::MusicNext, false, false);
    ctrlBtn(midX + 66.0f,
            repeatMode_ == RepeatMode::One ? ICON_REPEAT_ONE : ICON_REPEAT,
            HitAction::MusicRepeat, repeatMode_ != RepeatMode::Off, false);

    // Volume Mute + Slider on right
    D2D1_RECT_F muteR = {np.right - 108.0f, cy - 11.0f, np.right - 86.0f,
                         cy + 11.0f};
    DrawIcon(muted_ || volume_ <= 0.001f ? ICON_VOL_OFF : ICON_VOL_ON,
             np.right - 97.0f, cy, 12.0f,
             muted_ ? pal_.dangerColor : pal_.textSecondary, 1.4f);
    AddHit(muteR, HitAction::MusicMute);

    D2D1_RECT_F vb = {np.right - 82.0f, cy - 2.0f, np.right - 14.0f, cy + 2.0f};
    FillRound(vb, 2.0f, WithAlpha(pal_.textMuted, 0.28f));
    float vDraw = muted_ ? 0.0f : volume_;
    float vx = vb.left + (vb.right - vb.left) * vDraw;
    if (vDraw > 0.0f)
        FillRound({vb.left, vb.top, vx, vb.bottom}, 2.0f, pal_.textPrimary);
    rt_->FillEllipse(D2D1::Ellipse({vx, cy}, 4.0f, 4.0f), [&]() {
        brush_->SetColor(pal_.textPrimary);
        return brush_.Get();
    }());
    AddHit({vb.left, vb.top - 7.0f, vb.right, vb.bottom + 7.0f},
           HitAction::MusicVolume);

    // List Area (or Playlist Manager Drawer)
    D2D1_RECT_F listArea = {area.left, hy + 122.0f, area.right, area.bottom};

    if (playlistDrawerOpen_) {
        FillRound(listArea, 12.0f, pal_.surface);
        StrokeRound(listArea, 12.0f, WithAlpha(pal_.musicColor, 0.42f), 1.1f);

        // New playlist input row
        D2D1_RECT_F inR = {listArea.left + 10.0f, listArea.top + 10.0f,
                           listArea.right - 84.0f, listArea.top + 40.0f};
        DrawInputBox(inR, InputId::PlaylistNew, inPlaylistNew_);
        AddHit(inR, HitAction::InputPlaylistNew);

        D2D1_RECT_F crBtn = {listArea.right - 76.0f, listArea.top + 10.0f,
                             listArea.right - 10.0f, listArea.top + 40.0f};
        DrawPillButton(crBtn, L"Create", true,
                       IsHot(HitAction::CreatePlaylist), pal_.musicColor,
                       11.0f);
        AddHit(crBtn, HitAction::CreatePlaylist);

        D2D1_RECT_F plListArea = {listArea.left, listArea.top + 46.0f,
                                  listArea.right, listArea.bottom - 4.0f};
        float rowH = 30.0f;
        int totalPlRows = 1 + (int)playlists_.size();
        float viewH = plListArea.bottom - plListArea.top;
        maxScrollPlaylist_ = std::max(0.0f, totalPlRows * rowH - viewH);
        scrollPlaylist_ =
            std::clamp(scrollPlaylist_, 0.0f, maxScrollPlaylist_);

        float py = plListArea.top - scrollPlaylist_;
        rt_->PushAxisAlignedClip(plListArea, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        auto drawPlRow = [&](int plIdx, const std::wstring& name, size_t count,
                             bool editable) {
            if (py + rowH < plListArea.top - 2.0f ||
                py > plListArea.bottom + 2.0f) {
                py += rowH;
                return;
            }
            D2D1_RECT_F rr = {plListArea.left + 8.0f, py,
                              plListArea.right - 16.0f, py + rowH - 2.0f};
            bool sel = (activePlaylistIdx_ == plIdx);
            bool hot = IsHot(HitAction::SelectPlaylist, plIdx);
            if (sel) {
                FillRound(rr, 8.0f, WithAlpha(pal_.musicColor, 0.22f));
                StrokeRound(rr, 8.0f, WithAlpha(pal_.musicColor, 0.62f), 1.0f);
            } else {
                FillRound(rr, 8.0f, hot ? pal_.surfaceHover : pal_.surface);
                StrokeRound(rr, 8.0f, hot ? pal_.borderBtn : pal_.borderCard, 1.0f);
            }

            if (editable && renamingPlaylistIdx_ == plIdx) {
                D2D1_RECT_F er = {rr.left + 6.0f, rr.top + 2.0f,
                                  rr.right - 56.0f, rr.bottom - 2.0f};
                DrawInputBox(er, InputId::PlaylistRename, inPlaylistRename_);
                AddHit(er, HitAction::InputPlaylistRename);
                D2D1_RECT_F ok = {rr.right - 48.0f, rr.top + 2.0f,
                                  rr.right - 4.0f, rr.bottom - 2.0f};
                DrawPillButton(ok, L"OK", true,
                               IsHot(HitAction::ConfirmRenamePlaylist),
                               pal_.musicColor, 10.5f);
                AddHit(ok, HitAction::ConfirmRenamePlaylist);
            } else {
                D2D1_RECT_F clickR = {rr.left, rr.top,
                                      editable ? rr.right - 56.0f : rr.right,
                                      rr.bottom};
                DrawIcon(plIdx == 0 ? ICON_HEART_FILL : ICON_LIST,
                         rr.left + 14.0f, (rr.top + rr.bottom) * 0.5f, 11.5f,
                         plIdx == 0 ? pal_.dangerColor
                                    : (sel ? pal_.musicColor
                                           : pal_.textSecondary),
                         1.4f);
                DrawTextStr(name + L"  (" + std::to_wstring(count) + L")",
                            {rr.left + 28.0f, rr.top, clickR.right - 6.0f,
                             rr.bottom},
                            11.5f,
                            sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                : DWRITE_FONT_WEIGHT_NORMAL,
                            pal_.textPrimary);
                AddHit(clickR, HitAction::SelectPlaylist, plIdx);

                if (editable) {
                    D2D1_RECT_F ren = {rr.right - 50.0f, rr.top + 2.0f,
                                       rr.right - 28.0f, rr.bottom - 2.0f};
                    DrawIcon(ICON_EDIT, (ren.left + ren.right) * 0.5f,
                             (ren.top + ren.bottom) * 0.5f, 11.0f,
                             IsHot(HitAction::StartRenamePlaylist, plIdx)
                                 ? pal_.textPrimary
                                 : pal_.textMuted,
                             1.4f);
                    AddHit(ren, HitAction::StartRenamePlaylist, plIdx);

                    D2D1_RECT_F del = {rr.right - 24.0f, rr.top + 2.0f,
                                       rr.right - 2.0f, rr.bottom - 2.0f};
                    DrawIcon(ICON_TRASH, (del.left + del.right) * 0.5f,
                             (del.top + del.bottom) * 0.5f, 11.0f,
                             IsHot(HitAction::DeletePlaylist, plIdx)
                                 ? pal_.dangerColor
                                 : pal_.textMuted,
                             1.4f);
                    AddHit(del, HitAction::DeletePlaylist, plIdx);
                }
            }
            py += rowH;
        };

        drawPlRow(-1, L"Folder", folderTracks_.size(), false);
        for (int i = 0; i < (int)playlists_.size(); ++i) {
            drawPlRow(i, playlists_[i].name, playlists_[i].paths.size(),
                      i >= 1);
        }
        rt_->PopAxisAlignedClip();
        DrawScrollbar(plListArea, scrollPlaylist_, maxScrollPlaylist_,
                      SCROLL_PLAYLIST);
        return;
    }

    // Tracklist
    const auto& tracks = GetActiveTrackList();
    if (tracks.empty()) {
        FillRound(listArea, 12.0f, pal_.surface);
        std::wstring emptyMsg;
        if (activePlaylistIdx_ < 0) {
            if (!musicFolder_.empty() && !musicStatusMsg_.empty())
                emptyMsg = musicStatusMsg_;
            else
                emptyMsg = L"Select a music folder to start listening";
        } else {
            emptyMsg =
                L"This playlist is empty — add tracks from Folder view";
        }
        DrawTextStr(emptyMsg,
                    {listArea.left + 16.0f, listArea.top + 32.0f,
                     listArea.right - 16.0f, listArea.top + 66.0f},
                    12.0f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        if (activePlaylistIdx_ < 0) {
            D2D1_RECT_F pickR = {(listArea.left + listArea.right) * 0.5f - 78.0f,
                                 listArea.top + 82.0f,
                                 (listArea.left + listArea.right) * 0.5f + 78.0f,
                                 listArea.top + 114.0f};
            DrawPillButton(pickR, L"Choose Music Folder", true,
                           IsHot(HitAction::PickFolder), pal_.musicColor,
                           11.5f);
            AddHit(pickR, HitAction::PickFolder);
        }
        return;
    }

    float rowH = 32.0f;
    float totalH = tracks.size() * rowH;
    float viewH = listArea.bottom - listArea.top;
    maxScrollMusic_ = std::max(0.0f, totalH - viewH);
    scrollMusic_ = std::clamp(scrollMusic_, 0.0f, maxScrollMusic_);

    rt_->PushAxisAlignedClip(listArea, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int i = 0; i < (int)tracks.size(); ++i) {
        float ry = listArea.top + i * rowH - scrollMusic_;
        if (ry + rowH < listArea.top - 2.0f) continue;
        if (ry > listArea.bottom + 2.0f) break;

        D2D1_RECT_F rr = {listArea.left, ry, listArea.right - 15.0f,
                          ry + rowH - 2.0f};
        bool isCur =
            !currentTrackPath_.empty() &&
            _wcsicmp(tracks[i].c_str(), currentTrackPath_.c_str()) == 0;
        bool hot = IsHot(HitAction::PlayTrack, i) ||
                   IsHot(HitAction::ToggleFavoriteTrack, i) ||
                   IsHot(HitAction::OpenAddToPlaylist, i) ||
                   IsHot(HitAction::RemoveTrackFromPlaylist, i) ||
                   IsHot(HitAction::MoveTrackUp, i) ||
                   IsHot(HitAction::MoveTrackDown, i);

        if (isCur) {
            FillRound(rr, 8.0f, WithAlpha(pal_.musicColor, 0.18f));
            StrokeRound(rr, 8.0f, WithAlpha(pal_.musicColor, 0.56f), 1.0f);
        } else {
            FillRound(rr, 8.0f, hot ? pal_.surfaceHover : pal_.surface);
            StrokeRound(rr, 8.0f,
                        hot ? WithAlpha(pal_.musicColor, 0.42f)
                            : pal_.borderCard,
                        1.0f);
        }

        // Index or live equalizer
        float midY = (rr.top + rr.bottom) * 0.5f;
        if (isCur) {
            DrawEqualizer(rr.left + 16.0f, midY, 13.0f, pal_.musicColor,
                          isPlaying_);
        } else {
            DrawTextStr(std::to_wstring(i + 1),
                        {rr.left + 4.0f, rr.top, rr.left + 28.0f, rr.bottom},
                        10.5f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                        DWRITE_TEXT_ALIGNMENT_CENTER,
                        DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        }

        float actW = (activePlaylistIdx_ >= 0) ? 94.0f : 52.0f;
        D2D1_RECT_F playHit = {rr.left, rr.top, rr.right - actW, rr.bottom};
        DrawTextStr(GetFileNameNoExt(tracks[i]),
                    {rr.left + 32.0f, rr.top, playHit.right - 6.0f, rr.bottom},
                    11.8f,
                    isCur ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                          : DWRITE_FONT_WEIGHT_NORMAL,
                    isCur ? pal_.musicColor : pal_.textPrimary);
        AddHit(playHit, HitAction::PlayTrack, i);

        // Right actions
        float rx = rr.right - 4.0f;
        if (activePlaylistIdx_ >= 0) {
            D2D1_RECT_F rm = {rx - 22.0f, rr.top + 3.0f, rx, rr.bottom - 3.0f};
            DrawIcon(ICON_CLOSE, (rm.left + rm.right) * 0.5f, midY, 9.5f,
                     IsHot(HitAction::RemoveTrackFromPlaylist, i)
                         ? pal_.dangerColor
                         : pal_.textMuted,
                     1.4f);
            AddHit(rm, HitAction::RemoveTrackFromPlaylist, i);
            rx -= 24.0f;

            D2D1_RECT_F dn = {rx - 20.0f, rr.top + 3.0f, rx, rr.bottom - 3.0f};
            DrawIcon(ICON_DOWN, (dn.left + dn.right) * 0.5f, midY, 9.5f,
                     IsHot(HitAction::MoveTrackDown, i) ? pal_.textPrimary
                                                        : pal_.textMuted,
                     1.4f);
            AddHit(dn, HitAction::MoveTrackDown, i);
            rx -= 22.0f;

            D2D1_RECT_F up = {rx - 20.0f, rr.top + 3.0f, rx, rr.bottom - 3.0f};
            DrawIcon(ICON_UP, (up.left + up.right) * 0.5f, midY, 9.5f,
                     IsHot(HitAction::MoveTrackUp, i) ? pal_.textPrimary
                                                      : pal_.textMuted,
                     1.4f);
            AddHit(up, HitAction::MoveTrackUp, i);
            rx -= 22.0f;
        }

        if (activePlaylistIdx_ < 0) {
            D2D1_RECT_F addP = {rx - 22.0f, rr.top + 3.0f, rx,
                                rr.bottom - 3.0f};
            DrawIcon(ICON_PLUS, (addP.left + addP.right) * 0.5f, midY, 10.5f,
                     IsHot(HitAction::OpenAddToPlaylist, i) ? pal_.musicColor
                                                            : pal_.textMuted,
                     1.5f);
            AddHit(addP, HitAction::OpenAddToPlaylist, i);
            rx -= 24.0f;
        }

        bool fav = IsFavorite(tracks[i]);
        D2D1_RECT_F favR = {rx - 22.0f, rr.top + 3.0f, rx, rr.bottom - 3.0f};
        DrawIcon(fav ? ICON_HEART_FILL : ICON_HEART,
                 (favR.left + favR.right) * 0.5f, midY, 10.5f,
                 fav ? pal_.dangerColor
                     : (IsHot(HitAction::ToggleFavoriteTrack, i)
                            ? pal_.textPrimary
                            : pal_.textMuted),
                 1.35f);
        AddHit(favR, HitAction::ToggleFavoriteTrack, i);
    }
    rt_->PopAxisAlignedClip();
    DrawScrollbar(listArea, scrollMusic_, maxScrollMusic_, SCROLL_MUSIC);

    // Add-to-playlist compact popover
    if (addToPlaylistTrackIdx_ >= 0 &&
        addToPlaylistTrackIdx_ < (int)tracks.size()) {
        float popH = std::min(148.0f, 36.0f + playlists_.size() * 26.0f);
        D2D1_RECT_F pop = {listArea.right - 196.0f, listArea.top + 6.0f,
                           listArea.right - 10.0f, listArea.top + 6.0f + popH};
        AddHit(pop, HitAction::None);  // block clicks passing through to tracks
        FillRound(pop, 12.0f,
                  pal_.isLight ? D2D1::ColorF(0.98f, 0.98f, 0.99f, 0.98f)
                               : D2D1::ColorF(0.11f, 0.12f, 0.15f, 0.98f));
        StrokeRound(pop, 12.0f, WithAlpha(pal_.musicColor, 0.45f), 1.2f);
        DrawTextStr(L"Add to playlist",
                    {pop.left + 12.0f, pop.top + 6.0f, pop.right - 28.0f,
                     pop.top + 26.0f},
                    10.8f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textSecondary);
        D2D1_RECT_F cl = {pop.right - 24.0f, pop.top + 6.0f, pop.right - 6.0f,
                          pop.top + 24.0f};
        DrawIcon(ICON_CLOSE, (cl.left + cl.right) * 0.5f,
                 (cl.top + cl.bottom) * 0.5f, 9.5f, pal_.textMuted, 1.5f);
        AddHit(cl, HitAction::CloseAddToPlaylist);

        const std::wstring& path = tracks[addToPlaylistTrackIdx_];
        float y = pop.top + 28.0f;
        for (int p = 0; p < (int)playlists_.size(); ++p) {
            if (y + 24.0f > pop.bottom - 4.0f) break;
            bool has = false;
            for (const auto& ep : playlists_[p].paths) {
                if (_wcsicmp(ep.c_str(), path.c_str()) == 0) {
                    has = true;
                    break;
                }
            }
            D2D1_RECT_F pr = {pop.left + 6.0f, y, pop.right - 6.0f, y + 24.0f};
            if (IsHot(HitAction::AddTrackToPlaylist, p))
                FillRound(pr, 6.0f, pal_.surfaceHover);
            DrawIcon(has ? ICON_CHECK : ICON_PLUS, pr.left + 12.0f, y + 12.0f,
                     10.0f, has ? pal_.musicColor : pal_.textMuted, 1.6f);
            DrawTextStr(playlists_[p].name,
                        {pr.left + 26.0f, y, pr.right - 8.0f, y + 24.0f}, 11.2f,
                        DWRITE_FONT_WEIGHT_NORMAL, pal_.textPrimary);
            AddHit(pr, HitAction::AddTrackToPlaylist, p);
            y += 26.0f;
        }
    }
}

// ============================================================================
// Tab 3: Todo List
// ============================================================================

void DynamicIslandApp::DrawTodoTab(D2D1_RECT_F area) {
    // Input Bar
    D2D1_RECT_F inR = {area.left, area.top, area.right - 44.0f,
                       area.top + 36.0f};
    DrawInputBox(inR, InputId::TodoAdd, inTodoAdd_);
    AddHit(inR, HitAction::InputTodoAdd);

    D2D1_RECT_F addBtn = {area.right - 36.0f, area.top, area.right,
                          area.top + 36.0f};
    FillRound(addBtn, 10.0f,
              IsHot(HitAction::SubmitTodoAdd)
                  ? MixColor(pal_.todoColor, D2D1::ColorF(1, 1, 1, 1), 0.18f)
                  : pal_.todoColor);
    StrokeRound(addBtn, 10.0f, WithAlpha(D2D1::ColorF(1, 1, 1, 1), 0.35f),
                1.0f);
    DrawIcon(ICON_PLUS, (addBtn.left + addBtn.right) * 0.5f,
             (addBtn.top + addBtn.bottom) * 0.5f, 14.0f,
             D2D1::ColorF(1, 1, 1, 1), 1.8f);
    AddHit(addBtn, HitAction::SubmitTodoAdd);

    // Filter row
    float fy = area.top + 44.0f;
    static const wchar_t* kFilters[3] = {L"All", L"Active", L"Done"};
    float fx = area.left;
    int activeCnt = 0, doneCnt = 0;
    for (const auto& t : todos_) {
        if (t.done) ++doneCnt;
        else ++activeCnt;
    }

    for (int i = 0; i < 3; ++i) {
        D2D1_RECT_F fr = {fx, fy, fx + 54.0f, fy + 24.0f};
        bool sel = ((int)todoFilter_ == i);
        bool fHot = IsHot(HitAction::SetTodoFilter, i);
        FillRound(fr, 12.0f,
                  sel ? WithAlpha(pal_.todoColor, 0.24f)
                      : (fHot ? pal_.surfaceHover : pal_.surface));
        StrokeRound(fr, 12.0f,
                    sel ? WithAlpha(pal_.todoColor, 0.72f)
                        : (fHot ? pal_.borderBtn : pal_.borderCard),
                    1.0f);
        DrawTextStr(kFilters[i], fr, 10.8f,
                    sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                        : DWRITE_FONT_WEIGHT_MEDIUM,
                    sel ? pal_.todoColor : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(fr, HitAction::SetTodoFilter, i);
        fx += 58.0f;
    }

    std::wstring summary = std::to_wstring(activeCnt) + L" left";
    DrawTextStr(summary,
                {area.right - 150.0f, fy,
                 doneCnt > 0 ? area.right - 76.0f : area.right, fy + 24.0f},
                10.8f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                DWRITE_TEXT_ALIGNMENT_TRAILING);

    if (doneCnt > 0) {
        D2D1_RECT_F clr = {area.right - 70.0f, fy, area.right, fy + 24.0f};
        bool ch = IsHot(HitAction::ClearDoneTodos);
        FillRound(clr, 12.0f,
                  ch ? WithAlpha(pal_.dangerColor, 0.24f)
                     : WithAlpha(pal_.dangerColor, 0.11f));
        StrokeRound(clr, 12.0f,
                    WithAlpha(pal_.dangerColor, ch ? 0.75f : 0.38f), 1.0f);
        DrawTextStr(L"Clear done", clr, 10.2f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    pal_.dangerColor, DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(clr, HitAction::ClearDoneTodos);
    }

    // Filtered list
    std::vector<int> visIdx;
    for (int i = 0; i < (int)todos_.size(); ++i) {
        if (todoFilter_ == TodoFilter::Active && todos_[i].done) continue;
        if (todoFilter_ == TodoFilter::Done && !todos_[i].done) continue;
        visIdx.push_back(i);
    }

    D2D1_RECT_F listArea = {area.left, fy + 32.0f, area.right, area.bottom};
    if (visIdx.empty()) {
        DrawTextStr(todos_.empty() ? L"No tasks yet — add one above"
                                   : L"No tasks in this filter",
                    listArea, 12.0f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    float rowH = 36.0f;
    float viewH = listArea.bottom - listArea.top;
    maxScrollTodo_ = std::max(0.0f, visIdx.size() * rowH - viewH);
    scrollTodo_ = std::clamp(scrollTodo_, 0.0f, maxScrollTodo_);

    rt_->PushAxisAlignedClip(listArea, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int k = 0; k < (int)visIdx.size(); ++k) {
        const TodoItem& t = todos_[visIdx[k]];
        float ry = listArea.top + k * rowH - scrollTodo_;
        if (ry + rowH < listArea.top - 2.0f) continue;
        if (ry > listArea.bottom + 2.0f) break;

        D2D1_RECT_F rr = {listArea.left, ry, listArea.right - 15.0f,
                          ry + rowH - 4.0f};
        bool rowHot = IsHot(HitAction::EditTodo, t.id) ||
                      IsHot(HitAction::EditTodo, t.id, 1) ||
                      IsHot(HitAction::ToggleTodo, t.id) ||
                      IsHot(HitAction::DeleteTodo, t.id) ||
                      IsHot(HitAction::CycleTodoPriority, t.id);
        FillRound(rr, 9.0f,
                  rowHot ? MixColor(pal_.surfaceHover, pal_.todoColor, 0.14f)
                         : pal_.surface);
        StrokeRound(rr, 9.0f,
                    rowHot ? WithAlpha(pal_.todoColor, 0.55f)
                           : (t.done ? pal_.hairline : pal_.borderCard),
                    1.0f);

        float midY = (rr.top + rr.bottom) * 0.5f;
        // Checkbox
        D2D1_RECT_F chk = {rr.left + 6.0f, midY - 12.0f, rr.left + 30.0f,
                           midY + 12.0f};
        D2D1_RECT_F circle = {rr.left + 10.0f, midY - 8.0f, rr.left + 26.0f,
                              midY + 8.0f};
        if (t.done) {
            FillRound(circle, 8.0f, pal_.accent);
            DrawIcon(ICON_CHECK, rr.left + 18.0f, midY, 9.5f,
                     D2D1::ColorF(1, 1, 1, 1), 1.7f);
        } else {
            StrokeRound(circle, 8.0f,
                        IsHot(HitAction::ToggleTodo, t.id) ? pal_.accent
                                                           : pal_.textMuted,
                        1.4f);
        }
        AddHit(chk, HitAction::ToggleTodo, t.id);

        if (editingTodoId_ == t.id && activeInput_ == InputId::TodoEdit) {
            D2D1_RECT_F er = {rr.left + 34.0f, rr.top + 3.0f, rr.right - 6.0f,
                              rr.bottom - 3.0f};
            DrawInputBox(er, InputId::TodoEdit, inTodoEdit_);
            AddHit(er, HitAction::InputTodoEdit, t.id);
            continue;
        }

        // Priority dot
        D2D1_RECT_F prioHit = {rr.right - 72.0f, rr.top + 2.0f,
                               rr.right - 50.0f, rr.bottom - 2.0f};
        D2D1_COLOR_F pc = (t.priority == 2)
                              ? pal_.dangerColor
                              : (t.priority == 1 ? pal_.warnColor
                                                 : WithAlpha(pal_.textMuted,
                                                             0.32f));
        rt_->FillEllipse(D2D1::Ellipse({(prioHit.left + prioHit.right) * 0.5f,
                                        midY},
                                       4.2f, 4.2f),
                         [&]() {
                             brush_->SetColor(pc);
                             return brush_.Get();
                         }());
        AddHit(prioHit, HitAction::CycleTodoPriority, t.id);

        // Text (double-click to edit)
        D2D1_RECT_F txtR = {rr.left + 35.0f, rr.top, rr.right - 76.0f,
                            rr.bottom};
        DrawTextStr(t.text, txtR, 12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                    t.done ? pal_.textMuted : pal_.textPrimary);
        if (t.done) {
            // Subtle strikethrough line
            ComPtr<IDWriteTextLayout> lay;
            IDWriteTextFormat* fmt = GetTextFormat(
                12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
            if (fmt &&
                SUCCEEDED(dwFactory_->CreateTextLayout(
                    t.text.c_str(), (UINT32)t.text.size(), fmt,
                    std::max(1.0f, txtR.right - txtR.left), 28.0f,
                    lay.GetAddressOf()))) {
                DWRITE_TEXT_METRICS tm{};
                if (SUCCEEDED(lay->GetMetrics(&tm))) {
                    brush_->SetColor(WithAlpha(pal_.textMuted, 0.7f));
                    rt_->DrawLine({txtR.left, midY},
                                  {std::min(txtR.right, txtR.left + tm.width),
                                   midY},
                                  brush_.Get(), 1.1f);
                }
            }
        }
        AddHit(txtR, HitAction::EditTodo, t.id, 0);

        // Edit & Delete
        D2D1_RECT_F edR = {rr.right - 48.0f, rr.top + 3.0f, rr.right - 26.0f,
                           rr.bottom - 3.0f};
        DrawIcon(ICON_EDIT, (edR.left + edR.right) * 0.5f, midY, 10.5f,
                 IsHot(HitAction::EditTodo, t.id, 1) ? pal_.textPrimary
                                                     : pal_.textMuted,
                 1.35f);
        AddHit(edR, HitAction::EditTodo, t.id, 1);

        D2D1_RECT_F delR = {rr.right - 24.0f, rr.top + 3.0f, rr.right - 2.0f,
                            rr.bottom - 3.0f};
        DrawIcon(ICON_CLOSE, (delR.left + delR.right) * 0.5f, midY, 10.0f,
                 IsHot(HitAction::DeleteTodo, t.id) ? pal_.dangerColor
                                                    : pal_.textMuted,
                 1.5f);
        AddHit(delR, HitAction::DeleteTodo, t.id);
    }
    rt_->PopAxisAlignedClip();
    DrawScrollbar(listArea, scrollTodo_, maxScrollTodo_, SCROLL_TODO);
}

// ============================================================================
// Tab 4: Daily Musts (Habits + Streaks + Daily Reset)
// ============================================================================

void DynamicIslandApp::DrawMustsTab(D2D1_RECT_F area) {
    int doneCnt = 0;
    for (const auto& m : musts_)
        if (m.doneToday) ++doneCnt;
    int totalCnt = (int)musts_.size();
    float pct = totalCnt > 0 ? (float)doneCnt / totalCnt : 0.0f;

    // Progress Header Card
    D2D1_RECT_F hdr = {area.left, area.top, area.right, area.top + 52.0f};
    FillRound(hdr, 12.0f,
              MixColor(pal_.surface, pal_.mustColor,
                       pal_.isLight ? 0.10f : 0.12f));
    StrokeRound(hdr, 12.0f, WithAlpha(pal_.mustColor, 0.40f), 1.05f);

    DrawTextStr(L"Today's Musts",
                {hdr.left + 14.0f, hdr.top + 6.0f, hdr.left + 170.0f,
                 hdr.top + 28.0f},
                13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary);

    wchar_t frac[48];
    swprintf(frac, 48, L"%d / %d  (%d%%)", doneCnt, totalCnt,
             (int)std::round(pct * 100.0f));
    DrawTextStr(frac, {hdr.right - 150.0f, hdr.top + 6.0f, hdr.right - 40.0f,
                       hdr.top + 28.0f},
                12.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                doneCnt == totalCnt && totalCnt > 0 ? pal_.breakColor
                                                    : pal_.accent,
                DWRITE_TEXT_ALIGNMENT_TRAILING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);

    D2D1_RECT_F rst = {hdr.right - 34.0f, hdr.top + 7.0f, hdr.right - 10.0f,
                       hdr.top + 29.0f};
    DrawIcon(ICON_RESET, (rst.left + rst.right) * 0.5f,
             (rst.top + rst.bottom) * 0.5f, 11.5f,
             IsHot(HitAction::ResetMustsToday) ? pal_.textPrimary
                                               : pal_.textMuted,
             1.45f);
    AddHit(rst, HitAction::ResetMustsToday);

    // Progress bar
    D2D1_RECT_F pb = {hdr.left + 14.0f, hdr.bottom - 14.0f, hdr.right - 14.0f,
                      hdr.bottom - 7.0f};
    FillRound(pb, 3.5f, WithAlpha(pal_.textMuted, 0.22f));
    if (pct > 0.0f) {
        FillRound({pb.left, pb.top,
                   pb.left + std::max(7.0f, (pb.right - pb.left) * pct),
                   pb.bottom},
                  3.5f,
                  pct >= 1.0f ? pal_.breakColor : pal_.accent);
    }

    // Add input row
    float iy = area.top + 60.0f;
    D2D1_RECT_F inR = {area.left, iy, area.right - 44.0f, iy + 34.0f};
    DrawInputBox(inR, InputId::MustAdd, inMustAdd_);
    AddHit(inR, HitAction::InputMustAdd);

    D2D1_RECT_F addBtn = {area.right - 36.0f, iy, area.right, iy + 34.0f};
    FillRound(addBtn, 10.0f,
              IsHot(HitAction::SubmitMustAdd)
                  ? MixColor(pal_.mustColor, D2D1::ColorF(1, 1, 1, 1), 0.18f)
                  : pal_.mustColor);
    StrokeRound(addBtn, 10.0f, WithAlpha(D2D1::ColorF(1, 1, 1, 1), 0.35f),
                1.0f);
    DrawIcon(ICON_PLUS, (addBtn.left + addBtn.right) * 0.5f, iy + 17.0f, 13.5f,
             D2D1::ColorF(1, 1, 1, 1), 1.8f);
    AddHit(addBtn, HitAction::SubmitMustAdd);

    // Habits list
    D2D1_RECT_F listArea = {area.left, iy + 42.0f, area.right, area.bottom};
    if (musts_.empty()) {
        DrawTextStr(L"Add your daily non-negotiables (e.g. Water, Read, Move)",
                    listArea, 12.0f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    float rowH = 38.0f;
    float viewH = listArea.bottom - listArea.top;
    maxScrollMusts_ = std::max(0.0f, musts_.size() * rowH - viewH);
    scrollMusts_ = std::clamp(scrollMusts_, 0.0f, maxScrollMusts_);

    rt_->PushAxisAlignedClip(listArea, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int i = 0; i < (int)musts_.size(); ++i) {
        const MustItem& m = musts_[i];
        float ry = listArea.top + i * rowH - scrollMusts_;
        if (ry + rowH < listArea.top - 2.0f) continue;
        if (ry > listArea.bottom + 2.0f) break;

        D2D1_RECT_F rr = {listArea.left, ry, listArea.right - 15.0f,
                          ry + rowH - 4.0f};
        FillRound(rr, 10.0f,
                  m.doneToday
                      ? WithAlpha(pal_.breakColor, 0.15f)
                      : (IsHot(HitAction::ToggleMust, m.id) ? pal_.surfaceHover
                                                            : pal_.surface));
        StrokeRound(rr, 10.0f,
                    m.doneToday
                        ? WithAlpha(pal_.breakColor, 0.48f)
                        : (IsHot(HitAction::ToggleMust, m.id)
                               ? WithAlpha(pal_.mustColor, 0.50f)
                               : pal_.borderCard),
                    1.0f);

        float midY = (rr.top + rr.bottom) * 0.5f;
        D2D1_RECT_F chk = {rr.left + 6.0f, midY - 13.0f, rr.left + 32.0f,
                           midY + 13.0f};
        D2D1_RECT_F circ = {rr.left + 10.0f, midY - 9.0f, rr.left + 28.0f,
                            midY + 9.0f};
        if (m.doneToday) {
            FillRound(circ, 9.0f, pal_.breakColor);
            DrawIcon(ICON_CHECK, rr.left + 19.0f, midY, 10.0f,
                     D2D1::ColorF(1, 1, 1, 1), 1.8f);
        } else {
            StrokeRound(circ, 9.0f,
                        IsHot(HitAction::ToggleMust, m.id) ? pal_.breakColor
                                                           : pal_.textMuted,
                        1.5f);
        }
        AddHit(chk, HitAction::ToggleMust, m.id);

        if (editingMustId_ == m.id && activeInput_ == InputId::MustEdit) {
            D2D1_RECT_F er = {rr.left + 36.0f, rr.top + 3.0f, rr.right - 8.0f,
                              rr.bottom - 3.0f};
            DrawInputBox(er, InputId::MustEdit, inMustEdit_);
            AddHit(er, HitAction::InputMustEdit, m.id);
            continue;
        }

        // Streak chip
        D2D1_RECT_F stk = {rr.right - 98.0f, midY - 10.0f, rr.right - 52.0f,
                           midY + 10.0f};
        D2D1_COLOR_F sc = m.currentStreak > 0 ? pal_.warnColor : pal_.textMuted;
        FillRound(stk, 10.0f, WithAlpha(sc, m.currentStreak > 0 ? 0.20f : 0.09f));
        StrokeRound(stk, 10.0f, WithAlpha(sc, m.currentStreak > 0 ? 0.50f : 0.22f),
                    1.0f);
        DrawIcon(ICON_FLAME, stk.left + 11.0f, midY, 9.5f, sc, 1.3f);
        DrawTextStr(std::to_wstring(m.currentStreak) + L"d",
                    {stk.left + 18.0f, stk.top, stk.right - 4.0f, stk.bottom},
                    10.2f, DWRITE_FONT_WEIGHT_SEMI_BOLD, sc,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);

        D2D1_RECT_F txtR = {rr.left + 36.0f, rr.top, rr.right - 104.0f,
                            rr.bottom};
        DrawTextStr(m.text, txtR, 12.2f,
                    m.doneToday ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                : DWRITE_FONT_WEIGHT_NORMAL,
                    pal_.textPrimary);
        AddHit(txtR, HitAction::EditMust, m.id, 0);

        D2D1_RECT_F edR = {rr.right - 48.0f, rr.top + 3.0f, rr.right - 26.0f,
                           rr.bottom - 3.0f};
        DrawIcon(ICON_EDIT, (edR.left + edR.right) * 0.5f, midY, 10.5f,
                 IsHot(HitAction::EditMust, m.id, 1) ? pal_.textPrimary
                                                     : pal_.textMuted,
                 1.35f);
        AddHit(edR, HitAction::EditMust, m.id, 1);

        D2D1_RECT_F delR = {rr.right - 24.0f, rr.top + 3.0f, rr.right - 2.0f,
                            rr.bottom - 3.0f};
        DrawIcon(ICON_CLOSE, (delR.left + delR.right) * 0.5f, midY, 10.0f,
                 IsHot(HitAction::DeleteMust, m.id) ? pal_.dangerColor
                                                    : pal_.textMuted,
                 1.5f);
        AddHit(delR, HitAction::DeleteMust, m.id);
    }
    rt_->PopAxisAlignedClip();
    DrawScrollbar(listArea, scrollMusts_, maxScrollMusts_, SCROLL_MUSTS);
}

// ============================================================================
// Tab 5: Focus Timer (Pomodoro Ring + Adjustable Duration + Controls)
// ============================================================================

void DynamicIslandApp::DrawFocusTab(D2D1_RECT_F area) {
    float midX = (area.left + area.right) * 0.5f;

    // Mode switcher segmented pill
    D2D1_RECT_F seg = {midX - 144.0f, area.top, midX + 144.0f, area.top + 28.0f};
    FillRound(seg, 14.0f, pal_.surface);
    StrokeRound(seg, 14.0f, pal_.borderCard, 1.0f);
    static const wchar_t* kModes[3] = {L"Focus", L"Short Break", L"Long Break"};
    D2D1_COLOR_F modeCols[3] = {pal_.focusColor, pal_.breakColor,
                                pal_.longBreakColor};
    float mw = (seg.right - seg.left - 6.0f) / 3.0f;
    for (int i = 0; i < 3; ++i) {
        D2D1_RECT_F mr = {seg.left + 3.0f + i * mw, seg.top + 3.0f,
                          seg.left + 3.0f + (i + 1) * mw, seg.bottom - 3.0f};
        bool sel = ((int)focusPhase_ == i);
        if (sel) {
            FillRound(mr, 11.0f, WithAlpha(modeCols[i], 0.28f));
            StrokeRound(mr, 11.0f, WithAlpha(modeCols[i], 0.70f), 1.0f);
        } else if (IsHot(HitAction::SetFocusPhase, i)) {
            FillRound(mr, 11.0f, pal_.surfaceHover);
        }
        DrawTextStr(kModes[i], mr, 10.8f,
                    sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                        : DWRITE_FONT_WEIGHT_MEDIUM,
                    sel ? modeCols[i] : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(mr, HitAction::SetFocusPhase, i);
    }

    D2D1_COLOR_F curCol = modeCols[(int)focusPhase_];
    float rcy = area.top + 118.0f;
    float radius = 70.0f;
    float prog = (focusTotalSec_ > 0)
                     ? 1.0f - (float)focusRemainingSec_ / focusTotalSec_
                     : 0.0f;
    DrawArcRing(midX, rcy, radius, 6.5f, focusStarted_ ? prog : 1.0f,
                WithAlpha(pal_.textMuted, 0.20f),
                focusStarted_ ? curCol : WithAlpha(curCol, 0.42f),
                focusRunning_);

    DrawTextStr(FormatDurationMMSS(focusRemainingSec_),
                {midX - 66.0f, rcy - 28.0f, midX + 66.0f, rcy + 14.0f}, 34.0f,
                DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
    DrawTextStr(focusRunning_ ? L"RUNNING"
                              : (focusStarted_ ? L"PAUSED" : L"READY"),
                {midX - 50.0f, rcy + 14.0f, midX + 50.0f, rcy + 30.0f}, 9.5f,
                DWRITE_FONT_WEIGHT_BOLD,
                focusRunning_ ? curCol : pal_.textMuted,
                DWRITE_TEXT_ALIGNMENT_CENTER);

    // 4 Pomodoro cycle dots inside ring
    for (int i = 0; i < 4; ++i) {
        bool filled = (i < (focusCycleDone_ % 4));
        float dx = midX - 15.0f + i * 10.0f;
        rt_->FillEllipse(D2D1::Ellipse({dx, rcy + 39.0f}, 2.8f, 2.8f), [&]() {
            brush_->SetColor(filled ? curCol : WithAlpha(pal_.textMuted, 0.35f));
            return brush_.Get();
        }());
    }

    // - / + Steppers flanking ring
    if (!focusRunning_) {
        D2D1_RECT_F minusR = {midX - 134.0f, rcy - 18.0f, midX - 98.0f,
                              rcy + 18.0f};
        FillRound(minusR, 18.0f,
                  IsHot(HitAction::FocusAdjust, -1) ? pal_.surfaceHover
                                                    : pal_.surface);
        StrokeRound(minusR, 18.0f, pal_.hairline, 1.0f);
        DrawIcon(ICON_MINUS, (minusR.left + minusR.right) * 0.5f, rcy, 13.0f,
                 pal_.textPrimary, 1.8f);
        AddHit(minusR, HitAction::FocusAdjust, -1);

        D2D1_RECT_F plusR = {midX + 98.0f, rcy - 18.0f, midX + 134.0f,
                             rcy + 18.0f};
        FillRound(plusR, 18.0f,
                  IsHot(HitAction::FocusAdjust, 1) ? pal_.surfaceHover
                                                   : pal_.surface);
        StrokeRound(plusR, 18.0f, pal_.hairline, 1.0f);
        DrawIcon(ICON_PLUS, (plusR.left + plusR.right) * 0.5f, rcy, 13.0f,
                 pal_.textPrimary, 1.8f);
        AddHit(plusR, HitAction::FocusAdjust, 1);
    }

    // Presets Row
    float py = area.top + 202.0f;
    std::vector<int> presets = (focusPhase_ == FocusPhase::Focus)
                                   ? std::vector<int>{15, 25, 45, 60}
                                   : ((focusPhase_ == FocusPhase::ShortBreak)
                                          ? std::vector<int>{5, 10, 15}
                                          : std::vector<int>{15, 20, 30});
    int curMin = (focusPhase_ == FocusPhase::Focus)
                     ? focusDurMin_
                     : (focusPhase_ == FocusPhase::ShortBreak ? shortBreakMin_
                                                              : longBreakMin_);
    float pw = 50.0f, pgap = 8.0f;
    float px = midX - (presets.size() * pw + (presets.size() - 1) * pgap) * 0.5f;
    for (int m : presets) {
        D2D1_RECT_F pr = {px, py, px + pw, py + 24.0f};
        bool sel = (curMin == m);
        FillRound(pr, 12.0f,
                  sel ? WithAlpha(curCol, 0.26f)
                      : (IsHot(HitAction::FocusPreset, m) ? pal_.surfaceHover
                                                          : pal_.surface));
        StrokeRound(pr, 12.0f,
                    sel ? WithAlpha(curCol, 0.72f) : pal_.borderBtn, 1.0f);
        DrawTextStr(std::to_wstring(m) + L"m", pr, 11.0f,
                    sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                        : DWRITE_FONT_WEIGHT_NORMAL,
                    sel ? curCol : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        AddHit(pr, HitAction::FocusPreset, m);
        px += pw + pgap;
    }

    // Bottom Controls Row
    float by = area.bottom - 42.0f;
    D2D1_RECT_F rstR = {midX - 114.0f, by + 3.0f, midX - 78.0f, by + 39.0f};
    FillRound(rstR, 18.0f,
              IsHot(HitAction::FocusReset) ? pal_.surfaceHover : pal_.surface);
    StrokeRound(rstR, 18.0f, pal_.hairline, 1.0f);
    DrawIcon(ICON_RESET, (rstR.left + rstR.right) * 0.5f, by + 21.0f, 14.0f,
             pal_.textSecondary, 1.6f);
    AddHit(rstR, HitAction::FocusReset);

    D2D1_RECT_F goR = {midX - 66.0f, by, midX + 66.0f, by + 42.0f};
    DrawPillButton(goR,
                   focusRunning_ ? L"Pause"
                                 : (focusStarted_ ? L"Resume" : L"Start"),
                   true, IsHot(HitAction::FocusToggle), curCol, 13.5f);
    AddHit(goR, HitAction::FocusToggle);

    D2D1_RECT_F skpR = {midX + 78.0f, by + 3.0f, midX + 114.0f, by + 39.0f};
    FillRound(skpR, 18.0f,
              IsHot(HitAction::FocusSkip) ? pal_.surfaceHover : pal_.surface);
    StrokeRound(skpR, 18.0f, pal_.hairline, 1.0f);
    DrawIcon(ICON_SKIP, (skpR.left + skpR.right) * 0.5f, by + 21.0f, 13.0f,
             pal_.textSecondary, 1.6f);
    AddHit(skpR, HitAction::FocusSkip);

    // Stats & Auto-next toggle on flanks
    std::wstring stat = L"Today: " + std::to_wstring(todayFocusSessions_) +
                        L" • " + std::to_wstring(todayFocusMinutes_) + L"m";
    DrawTextStr(stat, {area.left, by + 8.0f, area.left + 116.0f, by + 34.0f},
                10.5f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);

    D2D1_RECT_F autoR = {area.right - 92.0f, by + 9.0f, area.right, by + 33.0f};
    FillRound(autoR, 12.0f,
              focusAutoStart_
                  ? WithAlpha(curCol, 0.24f)
                  : (IsHot(HitAction::FocusToggleAuto) ? pal_.surfaceHover
                                                       : pal_.surface));
    StrokeRound(autoR, 12.0f,
                focusAutoStart_ ? WithAlpha(curCol, 0.68f) : pal_.borderBtn,
                1.0f);
    DrawTextStr(focusAutoStart_ ? L"Auto-next: On" : L"Auto-next: Off", autoR,
                10.2f, DWRITE_FONT_WEIGHT_MEDIUM,
                focusAutoStart_ ? curCol : pal_.textMuted,
                DWRITE_TEXT_ALIGNMENT_CENTER);
    AddHit(autoR, HitAction::FocusToggleAuto);

    if (focusStarted_) {
        D2D1_RECT_F dmR = {area.right - 26.0f, area.top + 1.0f, area.right,
                           area.top + 27.0f};
        bool dmHot = IsHot(HitAction::FocusReset);
        FillRound(dmR, 13.0f,
                  dmHot ? WithAlpha(pal_.dangerColor, 0.24f) : pal_.surface);
        StrokeRound(dmR, 13.0f,
                    dmHot ? WithAlpha(pal_.dangerColor, 0.72f)
                          : pal_.borderBtn,
                    1.0f);
        DrawIcon(ICON_CLOSE, (dmR.left + dmR.right) * 0.5f,
                 (dmR.top + dmR.bottom) * 0.5f, 10.0f,
                 dmHot ? pal_.dangerColor : pal_.textSecondary, 1.5f);
        AddHit(dmR, HitAction::FocusReset);
    }
}

// ============================================================================
// Tab 6: Reminders
// ============================================================================

void DynamicIslandApp::DrawAlarmsTab(D2D1_RECT_F area) {
    if (alarmForm_.open) {
        // Inline Add / Edit Form Card
        D2D1_RECT_F card = area;
        FillRound(card, 14.0f, pal_.surface);
        StrokeRound(card, 14.0f, pal_.hairline, 1.0f);

        float x = card.left + 14.0f;
        float xr = card.right - 14.0f;
        float y = card.top + 12.0f;

        // Type toggle
        D2D1_RECT_F tRem = {x, y, x + 98.0f, y + 26.0f};
        D2D1_RECT_F tAlm = {x + 104.0f, y, x + 206.0f, y + 26.0f};
        FillRound(tRem, 9.0f,
                  !alarmForm_.isAlarm ? WithAlpha(pal_.warnColor, 0.26f)
                                      : pal_.surfaceHover);
        StrokeRound(tRem, 9.0f,
                    !alarmForm_.isAlarm ? WithAlpha(pal_.warnColor, 0.72f)
                                        : pal_.borderBtn,
                    1.0f);
        DrawTextStr(L"One-time", tRem, 11.2f,
                    !alarmForm_.isAlarm ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                        : DWRITE_FONT_WEIGHT_NORMAL,
                    !alarmForm_.isAlarm ? pal_.warnColor : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(tRem, HitAction::AlarmFormSetType, 0);

        FillRound(tAlm, 9.0f,
                  alarmForm_.isAlarm ? WithAlpha(pal_.dangerColor, 0.26f)
                                     : pal_.surfaceHover);
        StrokeRound(tAlm, 9.0f,
                    alarmForm_.isAlarm ? WithAlpha(pal_.dangerColor, 0.72f)
                                       : pal_.borderBtn,
                    1.0f);
        DrawTextStr(L"Repeating", tAlm, 11.2f,
                    alarmForm_.isAlarm ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                       : DWRITE_FONT_WEIGHT_NORMAL,
                    alarmForm_.isAlarm ? pal_.dangerColor : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(tAlm, HitAction::AlarmFormSetType, 1);

        DrawTextStr(alarmForm_.editingId > 0 ? L"Edit Reminder" : L"New Reminder",
                    {xr - 120.0f, y, xr, y + 26.0f}, 11.0f,
                    DWRITE_FONT_WEIGHT_MEDIUM, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_TRAILING);

        // Title input
        y += 34.0f;
        D2D1_RECT_F titleR = {x, y, xr, y + 34.0f};
        DrawInputBox(titleR, InputId::AlarmTitle, inAlarmTitle_);
        AddHit(titleR, HitAction::InputAlarmTitle);

        // Time steppers row
        y += 44.0f;
        int dispH = alarmForm_.hour;
        std::wstring ampmStr;
        if (!settings_.use24HourClock) {
            ampmStr = dispH >= 12 ? L"PM" : L"AM";
            dispH = dispH % 12;
            if (dispH == 0) dispH = 12;
        }
        wchar_t hBuf[8], mBuf[8];
        swprintf(hBuf, 8, L"%02d", dispH);
        swprintf(mBuf, 8, L"%02d", alarmForm_.minute);

        auto drawStepBtn = [&](float bx, float by, int icon, HitAction act,
                               int p1) {
            D2D1_RECT_F br = {bx, by, bx + 28.0f, by + 32.0f};
            FillRound(br, 8.0f,
                      IsHot(act, p1) ? pal_.surfaceActive : pal_.surfaceHover);
            StrokeRound(br, 8.0f,
                        IsHot(act, p1) ? WithAlpha(pal_.warnColor, 0.72f)
                                       : pal_.borderBtn,
                        1.0f);
            DrawIcon(icon, bx + 14.0f, by + 16.0f, 11.0f, pal_.textPrimary,
                     1.6f);
            AddHit(br, act, p1);
        };

        drawStepBtn(x, y, ICON_MINUS, HitAction::AlarmFormHourStep, -1);
        alarmHourRect_ = {x, y - 4.0f, x + 106.0f, y + 36.0f};
        DrawTextStr(hBuf, {x + 30.0f, y, x + 76.0f, y + 32.0f}, 20.0f,
                    DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        drawStepBtn(x + 78.0f, y, ICON_PLUS, HitAction::AlarmFormHourStep, 1);

        DrawTextStr(L":", {x + 108.0f, y, x + 124.0f, y + 32.0f}, 20.0f,
                    DWRITE_FONT_WEIGHT_BOLD, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_CENTER);

        drawStepBtn(x + 126.0f, y, ICON_MINUS, HitAction::AlarmFormMinStep, -1);
        alarmMinRect_ = {x + 126.0f, y - 4.0f, x + 232.0f, y + 36.0f};
        DrawTextStr(mBuf, {x + 156.0f, y, x + 202.0f, y + 32.0f}, 20.0f,
                    DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                    DWRITE_TEXT_ALIGNMENT_CENTER,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        drawStepBtn(x + 204.0f, y, ICON_PLUS, HitAction::AlarmFormMinStep, 1);

        if (!settings_.use24HourClock) {
            D2D1_RECT_F apR = {x + 240.0f, y, x + 288.0f, y + 32.0f};
            FillRound(apR, 8.0f,
                      IsHot(HitAction::AlarmFormToggleAmPm)
                          ? WithAlpha(pal_.warnColor, 0.30f)
                          : WithAlpha(pal_.warnColor, 0.18f));
            StrokeRound(apR, 8.0f, WithAlpha(pal_.warnColor, 0.58f), 1.0f);
            DrawTextStr(ampmStr, apR, 12.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                        pal_.warnColor, DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(apR, HitAction::AlarmFormToggleAmPm);
        }

        // Quick +5m/+15m/+30m/+1h presets for Reminder
        if (!alarmForm_.isAlarm) {
            static const int kMins[4] = {5, 15, 30, 60};
            static const wchar_t* kLabs[4] = {L"+5m", L"+15m", L"+30m", L"+1h"};
            float qx = xr - 156.0f;
            if (!settings_.use24HourClock) qx = xr - 148.0f;
            for (int i = 0; i < 4; ++i) {
                D2D1_RECT_F qr = {qx + (i % 2) * 74.0f, y - 2.0f + (i / 2) * 19.0f,
                                  qx + (i % 2) * 74.0f + 68.0f,
                                  y + 15.0f + (i / 2) * 19.0f};
                bool qh = IsHot(HitAction::AlarmFormQuickPreset, kMins[i]);
                FillRound(qr, 7.0f,
                          qh ? WithAlpha(pal_.warnColor, 0.24f)
                             : pal_.surfaceHover);
                StrokeRound(qr, 7.0f,
                            qh ? WithAlpha(pal_.warnColor, 0.65f)
                               : pal_.borderBtn,
                            1.0f);
                DrawTextStr(kLabs[i], qr, 10.0f, DWRITE_FONT_WEIGHT_MEDIUM,
                            qh ? pal_.warnColor : pal_.textSecondary,
                            DWRITE_TEXT_ALIGNMENT_CENTER);
                AddHit(qr, HitAction::AlarmFormQuickPreset, kMins[i]);
            }
        }

        // Schedule row (Date or Days of week)
        y += 46.0f;
        if (!alarmForm_.isAlarm) {
            D2D1_RECT_F todR = {x, y, x + 64.0f, y + 26.0f};
            D2D1_RECT_F tmrR = {x + 70.0f, y, x + 152.0f, y + 26.0f};
            FillRound(todR, 8.0f,
                      IsHot(HitAction::AlarmFormDateQuick, 0)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(todR, 8.0f, pal_.borderBtn, 1.0f);
            DrawTextStr(L"Today", todR, 10.8f, DWRITE_FONT_WEIGHT_MEDIUM,
                        pal_.textPrimary, DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(todR, HitAction::AlarmFormDateQuick, 0);

            FillRound(tmrR, 8.0f,
                      IsHot(HitAction::AlarmFormDateQuick, 1)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(tmrR, 8.0f, pal_.borderBtn, 1.0f);
            DrawTextStr(L"Tomorrow", tmrR, 10.8f, DWRITE_FONT_WEIGHT_MEDIUM,
                        pal_.textPrimary, DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(tmrR, HitAction::AlarmFormDateQuick, 1);

            D2D1_RECT_F dPrev = {x + 170.0f, y, x + 196.0f, y + 26.0f};
            FillRound(dPrev, 8.0f,
                      IsHot(HitAction::AlarmFormDateStep, -1)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(dPrev, 8.0f, pal_.borderBtn, 1.0f);
            DrawIcon(ICON_CHEVRON_LEFT, x + 183.0f, y + 13.0f, 10.0f,
                     pal_.textPrimary, 1.5f);
            AddHit(dPrev, HitAction::AlarmFormDateStep, -1);

            DrawTextStr(FormatDateShort(alarmForm_.year, alarmForm_.month,
                                        alarmForm_.day) +
                            L", " + std::to_wstring(alarmForm_.year),
                        {x + 200.0f, y, x + 310.0f, y + 26.0f}, 11.5f,
                        DWRITE_FONT_WEIGHT_SEMI_BOLD, pal_.textPrimary,
                        DWRITE_TEXT_ALIGNMENT_CENTER);

            D2D1_RECT_F dNext = {x + 314.0f, y, x + 340.0f, y + 26.0f};
            FillRound(dNext, 8.0f,
                      IsHot(HitAction::AlarmFormDateStep, 1)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(dNext, 8.0f, pal_.borderBtn, 1.0f);
            DrawIcon(ICON_CHEVRON_RIGHT, x + 327.0f, y + 13.0f, 10.0f,
                     pal_.textPrimary, 1.5f);
            AddHit(dNext, HitAction::AlarmFormDateStep, 1);
        } else {
            static const wchar_t* kDL[7] = {L"S", L"M", L"T", L"W",
                                            L"T", L"F", L"S"};
            for (int d = 0; d < 7; ++d) {
                D2D1_RECT_F dr = {x + d * 36.0f, y, x + d * 36.0f + 30.0f,
                                  y + 26.0f};
                bool on = (alarmForm_.daysMask & (1 << d)) != 0;
                FillRound(dr, 13.0f,
                          on ? WithAlpha(pal_.dangerColor, 0.28f)
                             : pal_.surfaceHover);
                StrokeRound(dr, 13.0f,
                            on ? WithAlpha(pal_.dangerColor, 0.72f)
                               : pal_.borderBtn,
                            1.0f);
                DrawTextStr(kDL[d], dr, 11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                            on ? pal_.dangerColor : pal_.textMuted,
                            DWRITE_TEXT_ALIGNMENT_CENTER);
                AddHit(dr, HitAction::AlarmFormToggleDay, d);
            }
            D2D1_RECT_F dyR = {xr - 134.0f, y, xr - 72.0f, y + 26.0f};
            FillRound(dyR, 8.0f,
                      IsHot(HitAction::AlarmFormDayShortcut, 0x7F)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(dyR, 8.0f, pal_.borderBtn, 1.0f);
            DrawTextStr(L"Daily", dyR, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM,
                        pal_.textSecondary, DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(dyR, HitAction::AlarmFormDayShortcut, 0x7F);

            D2D1_RECT_F wdR = {xr - 66.0f, y, xr, y + 26.0f};
            FillRound(wdR, 8.0f,
                      IsHot(HitAction::AlarmFormDayShortcut, 0x3E)
                          ? pal_.surfaceActive
                          : pal_.surfaceHover);
            StrokeRound(wdR, 8.0f, pal_.borderBtn, 1.0f);
            DrawTextStr(L"Mon–Fri", wdR, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM,
                        pal_.textSecondary, DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(wdR, HitAction::AlarmFormDayShortcut, 0x3E);
        }

        // Sound tone selector
        y += 38.0f;
        DrawTextStr(L"Sound", {x, y, x + 46.0f, y + 26.0f}, 11.0f,
                    DWRITE_FONT_WEIGHT_MEDIUM, pal_.textSecondary);
        static const wchar_t* kTones[5] = {L"Chime", L"Bell", L"Pulse",
                                           L"System", L"Mute"};
        float tx = x + 48.0f;
        for (int t = 0; t < 5; ++t) {
            D2D1_RECT_F tr = {tx, y, tx + 56.0f, y + 26.0f};
            bool sel = (alarmForm_.soundTone == t);
            FillRound(tr, 8.0f,
                      sel ? WithAlpha(pal_.warnColor, 0.24f)
                          : pal_.surfaceHover);
            StrokeRound(tr, 8.0f,
                        sel ? WithAlpha(pal_.warnColor, 0.68f) : pal_.borderBtn,
                        1.0f);
            DrawTextStr(kTones[t], tr, 10.4f,
                        sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                            : DWRITE_FONT_WEIGHT_NORMAL,
                        sel ? pal_.warnColor : pal_.textSecondary,
                        DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(tr, HitAction::AlarmFormSetSound, t);
            tx += 60.0f;
        }
        D2D1_RECT_F prevR = {tx + 4.0f, y, tx + 32.0f, y + 26.0f};
        FillRound(prevR, 8.0f,
                  IsHot(HitAction::AlarmFormPreviewSound) ? pal_.surfaceActive
                                                          : pal_.surfaceHover);
        StrokeRound(prevR, 8.0f, pal_.borderBtn, 1.0f);
        DrawIcon(ICON_VOL_ON, tx + 18.0f, y + 13.0f, 11.5f, pal_.textPrimary,
                 1.4f);
        AddHit(prevR, HitAction::AlarmFormPreviewSound);

        // Cancel / Save bottom row
        D2D1_RECT_F canR = {xr - 168.0f, card.bottom - 44.0f, xr - 90.0f,
                            card.bottom - 12.0f};
        DrawPillButton(canR, L"Cancel", false,
                       IsHot(HitAction::AlarmFormCancel), pal_.accent, 11.5f);
        AddHit(canR, HitAction::AlarmFormCancel);

        D2D1_RECT_F savR = {xr - 82.0f, card.bottom - 44.0f, xr,
                            card.bottom - 12.0f};
        DrawPillButton(savR, L"Save", true, IsHot(HitAction::AlarmFormSave),
                       alarmForm_.isAlarm ? pal_.dangerColor : pal_.warnColor,
                       11.5f);
        AddHit(savR, HitAction::AlarmFormSave);
        return;
    }

    // Header Row: Filters + New Button
    float hy = area.top;
    static const wchar_t* kFilters[3] = {L"All", L"One-time", L"Repeating"};
    float fx = area.left;
    float fws[3] = {46.0f, 76.0f, 78.0f};
    for (int i = 0; i < 3; ++i) {
        D2D1_RECT_F fr = {fx, hy, fx + fws[i], hy + 28.0f};
        bool sel = ((int)alarmFilter_ == i);
        D2D1_COLOR_F fCol = (i == 2) ? pal_.dangerColor : pal_.warnColor;
        FillRound(fr, 14.0f,
                  sel ? WithAlpha(fCol, 0.24f)
                      : (IsHot(HitAction::SetAlarmFilter, i) ? pal_.surfaceHover
                                                             : pal_.surface));
        StrokeRound(fr, 14.0f,
                    sel ? WithAlpha(fCol, 0.72f) : pal_.borderBtn, 1.0f);
        DrawTextStr(kFilters[i], fr, 11.0f,
                    sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                        : DWRITE_FONT_WEIGHT_MEDIUM,
                    sel ? fCol : pal_.textSecondary,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(fr, HitAction::SetAlarmFilter, i);
        fx += fws[i] + 6.0f;
    }

    D2D1_RECT_F newBtn = {area.right - 84.0f, hy, area.right, hy + 28.0f};
    DrawPillButton(newBtn, L"+ New", true, IsHot(HitAction::OpenNewAlarm),
                   pal_.warnColor, 11.5f);
    AddHit(newBtn, HitAction::OpenNewAlarm);

    // Filtered list
    std::vector<int> vis;
    for (int i = 0; i < (int)alarms_.size(); ++i) {
        if (alarmFilter_ == AlarmFilter::Reminders && alarms_[i].isAlarm)
            continue;
        if (alarmFilter_ == AlarmFilter::Alarms && !alarms_[i].isAlarm)
            continue;
        vis.push_back(i);
    }

    D2D1_RECT_F listArea = {area.left, hy + 38.0f, area.right, area.bottom};
    if (vis.empty()) {
        DrawTextStr(L"No reminders yet — click \"+ New\" to schedule",
                    listArea, 12.0f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    int64_t nowEp = LocalNowEpochSec();
    float rowH = 52.0f;
    float viewH = listArea.bottom - listArea.top;
    maxScrollAlarms_ = std::max(0.0f, vis.size() * rowH - viewH);
    scrollAlarms_ = std::clamp(scrollAlarms_, 0.0f, maxScrollAlarms_);

    rt_->PushAxisAlignedClip(listArea, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int k = 0; k < (int)vis.size(); ++k) {
        const AlarmItem& a = alarms_[vis[k]];
        float ry = listArea.top + k * rowH - scrollAlarms_;
        if (ry + rowH < listArea.top - 2.0f) continue;
        if (ry > listArea.bottom + 2.0f) break;

        D2D1_RECT_F rr = {listArea.left, ry, listArea.right - 15.0f,
                          ry + rowH - 6.0f};
        float midY = (rr.top + rr.bottom) * 0.5f;
        D2D1_COLOR_F bc = a.isAlarm ? pal_.dangerColor : pal_.warnColor;
        FillRound(rr, 12.0f,
                  MixColor(pal_.surface, a.enabled ? bc : pal_.textMuted,
                           a.enabled ? (pal_.isLight ? 0.08f : 0.11f) : 0.0f));
        StrokeRound(rr, 12.0f,
                    a.enabled ? WithAlpha(bc, 0.38f) : pal_.borderCard, 1.0f);
        FillRound({rr.left + 10.0f, midY - 14.0f, rr.left + 38.0f, midY + 14.0f},
                  9.0f, WithAlpha(a.enabled ? bc : pal_.textMuted, 0.16f));
        DrawIcon(a.isAlarm ? ICON_CLOCK : ICON_BELL, rr.left + 24.0f, midY,
                 13.5f, a.enabled ? bc : pal_.textMuted, 1.5f);

        std::wstring timeStr =
            FormatTimeHM(a.hour, a.minute, settings_.use24HourClock);
        DrawTextStr(timeStr, {rr.left + 48.0f, rr.top + 6.0f, rr.left + 132.0f,
                              rr.top + 26.0f},
                    14.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    a.enabled ? pal_.textPrimary : pal_.textMuted,
                    DWRITE_TEXT_ALIGNMENT_LEADING,
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        DrawTextStr(a.title, {rr.left + 134.0f, rr.top + 7.0f, rr.right - 98.0f,
                              rr.top + 25.0f},
                    12.0f, DWRITE_FONT_WEIGHT_MEDIUM,
                    a.enabled ? pal_.textPrimary : pal_.textMuted);

        std::wstring meta = a.isAlarm
                                ? FormatDaysMask(a.daysMask)
                                : FormatDateShort(a.year, a.month, a.day);
        int64_t nextEp = NextOccurrenceEpoch(a, nowEp);
        if (nextEp >= 0) {
            meta += L"  •  " + FormatRelativeCountdown(nextEp - nowEp);
        } else if (!a.enabled) {
            meta += L"  •  Off";
        }
        DrawTextStr(meta, {rr.left + 48.0f, rr.top + 26.0f, rr.right - 98.0f,
                           rr.bottom - 5.0f},
                    10.5f, DWRITE_FONT_WEIGHT_NORMAL, pal_.textMuted);

        // Edit & Delete
        D2D1_RECT_F edR = {rr.right - 94.0f, midY - 12.0f, rr.right - 72.0f,
                           midY + 12.0f};
        DrawIcon(ICON_EDIT, (edR.left + edR.right) * 0.5f, midY, 11.0f,
                 IsHot(HitAction::EditAlarm, a.id) ? pal_.textPrimary
                                                   : pal_.textMuted,
                 1.4f);
        AddHit(edR, HitAction::EditAlarm, a.id);

        D2D1_RECT_F delR = {rr.right - 68.0f, midY - 12.0f, rr.right - 46.0f,
                            midY + 12.0f};
        DrawIcon(ICON_TRASH, (delR.left + delR.right) * 0.5f, midY, 11.0f,
                 IsHot(HitAction::DeleteAlarm, a.id) ? pal_.dangerColor
                                                     : pal_.textMuted,
                 1.4f);
        AddHit(delR, HitAction::DeleteAlarm, a.id);

        // Toggle switch
        D2D1_RECT_F swR = {rr.right - 42.0f, midY - 9.0f, rr.right - 8.0f,
                           midY + 9.0f};
        DrawToggleSwitch(swR, a.enabled,
                         IsHot(HitAction::ToggleAlarmEnabled, a.id));
        AddHit({swR.left - 3.0f, swR.top - 4.0f, swR.right + 3.0f,
                swR.bottom + 4.0f},
               HitAction::ToggleAlarmEnabled, a.id);
    }
    rt_->PopAxisAlignedClip();
    DrawScrollbar(listArea, scrollAlarms_, maxScrollAlarms_, SCROLL_ALARMS);
}

// ============================================================================
// UI Thread Entry Point
// ============================================================================

DWORD WINAPI IslandThreadProc(LPVOID) {
    // Wait until the shell tray exists and belongs to this explorer.exe process
    // so secondary folder explorer.exe instances do not spawn duplicate islands.
    DWORD myPid = GetCurrentProcessId();
    for (int i = 0; i < 60; ++i) {
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return 0;
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (tray) {
            DWORD trayPid = 0;
            GetWindowThreadProcessId(tray, &trayPid);
            if (trayPid == myPid) break;
            // Belongs to another explorer.exe process — exit silently.
            return 0;
        }
        if (WaitForSingleObject(g_stopEvent, 250) == WAIT_OBJECT_0) return 0;
    }

    g_mutex = CreateMutexW(nullptr, FALSE, kMutexName);
    if (!g_mutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_mutex) {
            CloseHandle(g_mutex);
            g_mutex = nullptr;
        }
        return 0;
    }

    if (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        {
            auto app = std::make_unique<DynamicIslandApp>();
            if (app->Init(g_moduleHandle)) {
                LARGE_INTEGER freq{}, nextFrame{};
                QueryPerformanceFrequency(&freq);
                bool timerBoosted = false;
                bool quit = false;
                MSG msg{};

                while (!quit &&
                       WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
                    // Drain all queued Win32 messages first (zero input lag)
                    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                        if (msg.message == WM_QUIT) {
                            quit = true;
                            break;
                        }
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                    if (quit) break;

                    if (app->IsAnimating()) {
                        if (!timerBoosted) {
                            timeBeginPeriod(1);
                            timerBoosted = true;
                            QueryPerformanceCounter(&nextFrame);
                        }
                        LARGE_INTEGER now{};
                        QueryPerformanceCounter(&now);
                        if (now.QuadPart >= nextFrame.QuadPart) {
                            app->StepAnimationFrame();
                            int64_t step = (int64_t)(app->FrameIntervalSec() *
                                                     (double)freq.QuadPart);
                            nextFrame.QuadPart += step;
                            if (nextFrame.QuadPart < now.QuadPart)
                                nextFrame.QuadPart = now.QuadPart + step;
                        }
                        DWORD waitMs = 1;
                        if (nextFrame.QuadPart > now.QuadPart) {
                            double remMs =
                                ((double)(nextFrame.QuadPart - now.QuadPart) *
                                 1000.0) /
                                (double)freq.QuadPart;
                            waitMs = (remMs > 1.5) ? (DWORD)std::floor(remMs - 0.5)
                                                   : 1;
                        }
                        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE,
                                                  waitMs, QS_ALLINPUT);
                    } else {
                        if (timerBoosted) {
                            timeEndPeriod(1);
                            timerBoosted = false;
                        }
                        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE,
                                                  INFINITE, QS_ALLINPUT);
                    }
                }
                if (timerBoosted) timeEndPeriod(1);
            }
            app->Shutdown();
        }
        if (SUCCEEDED(hrCo)) CoUninitialize();
    }

    if (g_mutex) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
    return 0;
}

}  // namespace

// ============================================================================
// Windhawk Mod Lifecycle Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Windows Dynamic Island: Init");

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&Wh_ModInit), &g_moduleHandle);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;

    g_thread = CreateThread(nullptr, 0, IslandThreadProc, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Windows Dynamic Island: Uninit");

    if (g_stopEvent) SetEvent(g_stopEvent);
    HWND hw = g_hwnd.load();
    if (hw && IsWindow(hw)) {
        PostMessageW(hw, WM_APP_QUIT, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Windows Dynamic Island: SettingsChanged");

    LoadSettingsFromWindhawk();
    HWND hw = g_hwnd.load();
    if (hw && IsWindow(hw)) {
        PostMessageW(hw, WM_APP_SETTINGS_CHANGED, 0, 0);
    }
}
