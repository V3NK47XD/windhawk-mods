// ==WindhawkMod==
// @id              tinyasr-voice
// @name            TinyASR Voice to Text
// @description     On-device real-time voice-to-text dictation powered by Telegram's tinyasr (~32 MiB quantized models), customizable hotkey (default Win+Alt), and animated Direct2D overlay.
// @version         1.0.0
// @author          TinyASR Voice
// @include         explorer.exe
// @compilerOptions -ld2d1 -ldwrite -lole32 -luser32 -lgdi32 -lshcore -lshlwapi -lwinmm -ldwmapi -lshell32
// @license         GPL-3.0-or-later
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# TinyASR Voice to Text

Fast, private, **100% on-device** real-time voice-to-text dictation for Windows,
powered by [dkaraush/tinyasr](https://github.com/dkaraush/tinyasr) (quantized INT4
Zipformer2 + Silero VAD + end-of-turn detection).

## Features
- **Zero-setup fresh-install bootstrap:** Automatically downloads both
  `tinyasr-engine.exe` (~1.3 MB) from GitHub Releases and the selected local
  model (~32–39 MiB, default: `en-ru-uk` + Silero VAD = **33.7 MiB** total)
  from HuggingFace (with GitHub fallback) on first launch.
- **Customizable global shortcut** (default: **`Win + Alt`** / `super+alt`).
  Supports modifier-only chords (`super+alt`, `ctrl+shift`, ...) as well as
  standard hotkeys (`ctrl+shift+space`, `win+alt+v`, `f9`, ...).
- **2-part pitch-black flat UI** (Direct2D + DirectWrite, 120 FPS fluid
  off-screen slide + rotation animations, big NCS-style rotating FFT circular
  visualizer ball with 4-way reactive interior waves, collapsible horizontal
  words-only strip, top-left mic switcher, top-right close button, draggable
  with auto-reset on reopen, never steals focus).
- **Default + per-session microphone switcher** (set a default input device in
  settings by name or index, or click the small mic button right on the
  overlay to hot-switch input devices for the current transcription alone).
- **Real-time typing** into any active app via `SendInput` with Unicode support
  and smart common-prefix diff updates.
- **Crash-isolated companion engine** (`tinyasr-engine.exe`): runs outside
  `explorer.exe`, exits cleanly whenever the mod unloads or Explorer restarts.

## Usage
1. Wait for the compact overlay to finish downloading/loading the local model on
   first launch.
2. Click into any text field (browser, VS Code, Notepad, Discord, Terminal, ...).
3. Press **`Win + Alt`** (`super+alt`) to start listening and speak naturally.
4. Words type live as you speak. Press **`Win + Alt`** again to finish (or
   **`Esc`** to cancel).
   - Tip: Switch **Activation Mode** to `hold` in settings for push-to-talk!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shortcut: "super+alt"
  $name: Activation Shortcut
  $description: Global hotkey (e.g. super+alt, win+alt, ctrl+shift+space, alt+space, f9). "super" and "win" are aliases.
- activationMode: toggle
  $name: Activation Mode
  $description: Toggle starts/stops on each press. Hold listens while keys are held and types cleanly on release.
  $options:
  - toggle: Toggle (Press to Start / Stop)
  - hold: Hold to Talk (Push to Talk)
- escapeToCancel: true
  $name: Escape to Cancel
  $description: Press Esc while listening to cancel dictation immediately.
- model: en-ru-uk
  $name: Model
  $description: Quantized local tinyasr model (~30-39 MiB download, auto-fetched if missing).
  $options:
  - en-ru-uk: English / Russian / Ukrainian (33.7 MiB) - Best English
  - en-es-it-pt: English / Spanish / Italian / Portuguese (32.6 MiB)
  - hi-mr-ur: Hindi / Marathi / Urdu (32.2 MiB)
  - ta-te-kn-ml: Tamil / Telugu / Kannada / Malayalam (38.8 MiB)
  - fr-de: French / German (32.6 MiB)
  - nl-sv-no-da-is-af: Dutch / Swedish / Norwegian / Danish / Icelandic / Afrikaans (38.4 MiB)
  - pl-cs-sk: Polish / Czech / Slovak (32.2 MiB)
  - zh: Chinese (37.4 MiB)
  - ja: Japanese (38.8 MiB)
  - ko: Korean (37.9 MiB)
  - ar: Arabic (31.7 MiB)
- language: "en"
  $name: Language Code
  $description: Single language code inside the selected model (e.g. en, ru, uk, es, hi, ta, fr, de, zh, ja, ko, ar).
- typingMode: realtime-stable
  $name: Typing Mode
  $description: Realtime Stable (default) only types full-context words for fewer corrections. Realtime Live types instant words + refines in place. Commit Only types finalized sentences (zero backspaces).
  $options:
  - realtime-stable: Realtime Stable (Fewer Corrections)
  - realtime-live: Realtime Live (Lowest Latency)
  - commit-only: Commit Only (No Backspaces)
- beamWidth: 4
  $name: Beam Width (Accuracy)
  $description: Second-pass decoding beam width (1 = fastest greedy, 4 = best accuracy default).
- threads: 4
  $name: CPU Threads
  $description: Number of inference threads (1-8; 4 is ideal on modern CPUs).
- lowCpu: true
  $name: Low CPU Mode
  $description: Reduces mid-sentence re-decode frequency and uses greedy live refreshes to save CPU/battery while keeping full final accuracy.
- showPreviewText: true
  $name: Show Live Transcript in Overlay
  $description: Display the rolling recognized words inside the floating pill while speaking.
- showReadyToast: true
  $name: Show Ready Notification Pill
  $description: Briefly show a subtle confirmation pill once the local model finishes loading.
- playSoundEffects: true
  $name: Subtle Audio Chimes
  $description: Play a soft click/chime when dictation starts and stops.
- suppressStartMenu: true
  $name: Suppress Start / Alt Menu on Win+Alt
  $description: Prevent the Start menu or focused window menu bar from popping up when using modifier-only chords like Win+Alt.
- position: bottom-center
  $name: Overlay Position
  $description: Anchor position for the animated listening pill.
  $options:
  - bottom-center: Bottom Center
  - top-center: Top Center
  - bottom-right: Bottom Right
  - top-right: Top Right
- monitor: active
  $name: Overlay Monitor
  $description: Which monitor shows the overlay pill.
  $options:
  - active: Active Window / Cursor Monitor
  - primary: Primary Monitor
- offsetY: 54
  $name: Vertical Edge Offset (px)
  $description: Distance from the screen edge (or taskbar edge).
- scale: 100
  $name: Overlay Scale (%)
  $description: UI scale percentage between 75 and 150.
- theme: obsidian
  $name: Theme
  $description: Visual appearance of the floating pill.
  $options:
  - obsidian: Obsidian Dark
  - slate: Frosted Slate
  - light: Light Minimal
- themeColor: "#FF2F4D"
  $name: Accent Color (Hex)
  $description: Theme accent color in hex format (default #FF2F4D).
- defaultInputDevice: ""
  $name: Default Input Device
  $description: Optional microphone name or partial match (e.g. Realtek, Airdopes, USB). Leave empty to use Device Index or system default.
- micDeviceIndex: -1
  $name: Microphone Device Index
  $description: Fallback device index when Default Input Device is empty (-1 = system default). You can also switch mics per transcription from the small mic button in the overlay.
- customModelId: ""
  $name: Custom Model ID (Optional)
  $description: Override the model dropdown with any tinyasr model name (e.g. tr-az, vi, he, id-ms).
- enginePath: ""
  $name: Custom Engine Path (Optional)
  $description: Full path to tinyasr-engine.exe. Leave empty to auto-download/detect in %LOCALAPPDATA%\TinyASR\.
- engineDownloadUrl: ""
  $name: Custom Engine Download URL (Optional)
  $description: Override the GitHub Releases URL used to auto-download tinyasr-engine.exe on fresh installs.
- modelsDir: ""
  $name: Custom Models Directory (Optional)
  $description: Folder for downloaded .tzf and silero_vad.onnx models. Leave empty for %LOCALAPPDATA%\TinyASR\models.
*/
// ==/WindhawkModSettings==

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <mmsystem.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif

namespace {

// Unique tag stamped onto our synthetic SendInput events so our WH_KEYBOARD_LL ignores them.
constexpr ULONG_PTR kInjectMagic = 0x54415352ULL; // 'TASR'
constexpr UINT_PTR kAnimTimerId = 1001;
constexpr UINT_PTR kHoldTimerId = 1002;
constexpr UINT_PTR kToastTimerId = 1003;
constexpr UINT_PTR kRestartTimerId = 1004;

// Custom window messages sent to our UI/message thread.
constexpr UINT WM_APP_ENGINE_LINE = WM_APP + 10;
constexpr UINT WM_APP_ENGINE_EXIT = WM_APP + 11;
constexpr UINT WM_APP_TOGGLE_DICTATION = WM_APP + 12;
constexpr UINT WM_APP_START_DICTATION = WM_APP + 13;
constexpr UINT WM_APP_STOP_DICTATION = WM_APP + 14;
constexpr UINT WM_APP_CANCEL_DICTATION = WM_APP + 15;
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 16;
constexpr UINT WM_APP_FLUSH_PENDING = WM_APP + 17;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 18;
constexpr UINT WM_APP_MASK_KEYS = WM_APP + 19;
constexpr UINT WM_APP_BOOTSTRAP_PROGRESS = WM_APP + 20;
constexpr UINT WM_APP_BOOTSTRAP_DONE = WM_APP + 21;

constexpr wchar_t kDefaultEngineUrlPrimary[] =
    L"https://github.com/V3NK47XD/windhawk-mods/releases/latest/download/tinyasr-engine.exe";
constexpr wchar_t kDefaultEngineUrlFallback[] =
    L"https://github.com/V3NK47XD/windhawk-mods/releases/download/engine-v1.0.0/tinyasr-engine.exe";
constexpr ULONGLONG kMinEngineExeBytes = 500ULL * 1024ULL;
constexpr ULONGLONG kFallbackEngineBytes = 1329152ULL;

constexpr wchar_t kOverlayClassName[] = L"TinyASRVoiceOverlayWnd";
// Keep WS_EX_NOACTIVATE so clicking the tiny mic picker NEVER steals focus from the active app.
// WM_NCHITTEST returns HTTRANSPARENT everywhere outside the pill/dropdown.
constexpr DWORD kOverlayExStyle =
    WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;

// Fixed generous logical canvas so square card + words strip + mic menu + rotation NEVER reallocate DIB.
constexpr float kCanvasLogW = 540.0f;
constexpr float kCanvasLogH = 320.0f;
constexpr float kEdgePadLog = 42.0f;

enum class ActivationMode { Toggle, Hold };
enum class TypingMode { RealtimeLive, RealtimeStable, CommitOnly };
enum class OverlayPos { BottomCenter, TopCenter, BottomRight, TopRight };
enum class OverlayMonitor { Active, Primary };
enum class OverlayTheme { Obsidian, Slate, Light };

enum class EnginePhase {
    Starting,
    Downloading,
    Loading,
    Ready,
    Listening,
    Stopping,
    Error,
};

struct ShortcutSpec {
    bool reqWin = false;
    bool reqAlt = false;
    bool reqCtrl = false;
    bool reqShift = false;
    UINT vk = 0; // 0 = modifier-only chord (e.g. super+alt)
    bool valid = false;
    std::wstring display;
};

struct Settings {
    std::wstring shortcutStr = L"super+alt";
    ShortcutSpec shortcut;
    ActivationMode activationMode = ActivationMode::Toggle;
    bool escapeToCancel = true;
    std::wstring modelId = L"en-ru-uk";
    std::wstring language = L"en";
    TypingMode typingMode = TypingMode::RealtimeStable;
    int beamWidth = 4;
    int threads = 4;
    bool lowCpu = true;
    bool showPreviewText = true;
    bool showReadyToast = true;
    bool playSoundEffects = true;
    bool suppressStartMenu = true;
    OverlayPos position = OverlayPos::BottomCenter;
    OverlayMonitor monitor = OverlayMonitor::Active;
    int offsetY = 54;
    int scale = 100;
    OverlayTheme theme = OverlayTheme::Obsidian;
    COLORREF accentRgb = RGB(0xFF, 0x2F, 0x4D);
    std::wstring defaultInputDevice;
    int micDeviceIndex = -1;
    std::wstring customEnginePath;
    std::wstring customEngineDownloadUrl;
    std::wstring customModelsDir;
};

struct JsonWord {
    std::wstring text;
    bool join = false;
};

// ---------------------------------------------------------------------------
// Global state (guarded cleanly: UI/engine state lives primarily on UI thread)
// ---------------------------------------------------------------------------
HINSTANCE g_hInst = nullptr;
std::atomic<bool> g_shuttingDown{false};
std::thread g_uiThread;
std::atomic<DWORD> g_uiThreadId{0};
std::atomic<HWND> g_hwnd{nullptr};
HANDLE g_uiReadyEvent = nullptr;

// Hook thread runs separately or directly on the UI thread (UI thread has message loop!).
HHOOK g_kbHook = nullptr;
std::mutex g_settingsMutex;
Settings g_settings;
ShortcutSpec g_activeShortcut;
std::atomic<int> g_activationModeInt{0}; // 0=toggle, 1=hold
std::atomic<bool> g_escapeToCancel{true};
std::atomic<bool> g_suppressStartMenu{true};
std::atomic<bool> g_isListeningAtomic{false};
std::atomic<bool> g_anyModDown{false};

// Physical modifier state tracked inside WH_KEYBOARD_LL (accessed only on hook thread).
bool g_physLWin = false;
bool g_physRWin = false;
bool g_physLAlt = false;
bool g_physRAlt = false;
bool g_physLCtrl = false;
bool g_physRCtrl = false;
bool g_physLShift = false;
bool g_physRShift = false;
bool g_chordArmed = false;
bool g_chordTriggered = false;
bool g_chordPolluted = false;
bool g_holdTimerActive = false;

// Engine subprocess state (managed on UI thread, reader thread posts lines).
HANDLE g_engineProc = nullptr;
HANDLE g_engineStdinWrite = nullptr;
HANDLE g_engineStdoutRead = nullptr;
std::thread g_engineReaderThread;
std::thread g_bootstrapThread;
std::atomic<bool> g_bootstrapping{false};
std::mutex g_bootstrapProcMutex;
HANDLE g_bootstrapCurlProc = nullptr;
std::mutex g_stdinMutex;
std::atomic<uint64_t> g_engineGen{0};
std::atomic<bool> g_engineWantRunning{true};
std::wstring g_loadedModel;
int g_downloadPct = 0;
std::wstring g_downloadLabel;
std::wstring g_statusText;
std::wstring g_errorText;
EnginePhase g_phase = EnginePhase::Starting;
bool g_modelReady = false;
bool g_startAfterLoad = false;
DWORD g_sessionStartTick = 0;
bool g_overlayPersistent = false;
bool g_overlayToastActive = false;
DWORD g_restartBackoffMs = 1500;
int g_restartCount = 0;

// Real-time typing state (UI thread only).
std::wstring g_typedPartial;
bool g_hasCommitted = false;
bool g_committedEndsNewline = false;
bool g_pendingFlushDeferred = false;
std::wstring g_pendingCommitDelta;
bool g_pendingHasPartial = false;
std::wstring g_pendingPartial;
bool g_pendingClearAfterFlush = false;
std::wstring g_previewText;
bool g_sawAudioThisSession = false;

// Input device selection state (UI thread only).
std::vector<std::wstring> g_inputDevices;
bool g_hasSessionMicOverride = false;
int g_sessionMicIndex = -1;
int g_activeMicIndex = -1; // effective index for current transcription (-1 = system default)
bool g_micDropdownOpen = false;
std::atomic<bool> g_micDropdownOpenAtomic{false};
float g_micDropdownProgress = 0.0f; // 0..1 smooth open/close
bool g_micChipHovered = false;
int g_dropdownHoveredItem = -1; // 0 = System Default, 1..N = device index (i-1)
bool g_wordsPanelOpen = false;
float g_wordsPanelProgress = 0.0f; // 0..1 smooth expand/collapse
bool g_wordsBtnHovered = false;
bool g_closeBtnHovered = false;
float g_wordsStripWidth = 260.0f;
bool g_mouseTracking = false;

// Cached logical hit-rects inside fixed canvas (updated on every RenderOverlay).
D2D1_RECT_F g_pillRectLog = {};
D2D1_RECT_F g_micChipRectLog = {};
D2D1_RECT_F g_closeBtnRectLog = {};
D2D1_RECT_F g_wordsBtnRectLog = {};
D2D1_RECT_F g_dropdownRectLog = {};
std::vector<D2D1_RECT_F> g_dropdownItemRectsLog;
bool g_micChipVisible = false;
bool g_closeBtnVisible = false;
bool g_wordsBtnVisible = false;

// Drag-to-move state (resets cleanly to default anchor every time the overlay re-opens).
int g_dragOffX = 0;
int g_dragOffY = 0;
bool g_isDragging = false;
POINT g_dragStartCursor = {};
int g_dragStartOffX = 0;
int g_dragStartOffY = 0;

// Audio visualization & fluid animation state (UI thread only).
float g_targetVisible = 0.0f;
float g_visProgress = 0.0f;      // 0..1 monotonic eased timeline
EnginePhase g_renderPhase = EnginePhase::Starting; // frozen while fading out so text never flashes
float g_currentWidth = 178.0f;
float g_currentHeight = 44.0f;
// Real-time 12-band FFT spectrum + NCS circular ball visualizer state (UI thread only).
constexpr int kNumFftBands = 12;
constexpr int kNcsBars = 24; // 12 bands mirrored symmetrically around 360 deg
constexpr int kNcsParticles = 10;

struct NcsParticle {
    float angle = 0.0f;
    float radius = 14.0f;
    float life = 0.0f;  // 0 = inactive, 0..1 active fade
    float speed = 18.0f;
    float size = 1.4f;
};

float g_rawBands[kNumFftBands] = {};
bool g_hasLiveBands = false;
float g_lastBandsTimeMs = 0.0f;
float g_ncsBars[kNcsBars] = {};   // fast-reacting radial bars
float g_ncsRing[kNcsBars] = {};   // slower-trailing outer NCS liquid ring
float g_ncsAngleRad = 0.0f;       // continuous smooth rotation
float g_ncsBassPulse = 0.0f;      // low-band thump driving core disc scale
NcsParticle g_ncsParticles[kNcsParticles] = {};
int g_nextParticleIdx = 0;
float g_particleCooldown = 0.0f;

float g_rawRms = 0.0f;
float g_rawPeak = 0.0f;
float g_smoothRms = 0.0f;
float g_smoothPeak = 0.0f;
float g_voiceActivity = 0.0f;    // 0 = idle listening (ambient sweep), 1 = talking (NCS burst)
float g_rippleProgress = 1.0f;   // 0..1 expanding flat ring on speech peaks
float g_orbitPhase = 0.0f;       // continuous 0..1 perimeter sweep phase
float g_pulsePhase = 0.0f;
float g_spinnerPhase = 0.0f;
LARGE_INTEGER g_qpcFreq = {};
LARGE_INTEGER g_lastQpc = {};
bool g_animTimerRunning = false;
bool g_timerPeriodActive = false;

// Direct2D / DirectWrite + layered window backing buffer.
ID2D1Factory* g_d2dFactory = nullptr;
IDWriteFactory* g_dwriteFactory = nullptr;
ID2D1DCRenderTarget* g_dcTarget = nullptr;
IDWriteTextFormat* g_fontMain = nullptr;
IDWriteTextFormat* g_fontSmall = nullptr;
IDWriteTextFormat* g_fontBadge = nullptr;
HDC g_memDC = nullptr;
HBITMAP g_dib = nullptr;
HGDIOBJ g_oldBmp = nullptr;
int g_dibW = 0;
int g_dibH = 0;
float g_dpiScale = 1.0f;
int g_winX = 0;
int g_winY = 0;

// ---------------------------------------------------------------------------
// String / UTF helpers
// ---------------------------------------------------------------------------
std::wstring ToLowerW(std::wstring s) {
    for (auto& ch : s) ch = static_cast<wchar_t>(std::towlower(ch));
    return s;
}

std::wstring TrimW(const std::wstring& s) {
    size_t a = 0;
    while (a < s.size() && std::iswspace(s[a])) ++a;
    size_t b = s.size();
    while (b > a && std::iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (n <= 0) return {};
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), w.data(), n);
    return w;
}

std::wstring ReadWhStringSetting(const wchar_t* name, const wchar_t* fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = (raw && raw[0]) ? raw : fallback;
    if (raw) Wh_FreeStringSetting(raw);
    return TrimW(out);
}

COLORREF ParseHexColor(const std::wstring& hex, COLORREF fallback) {
    std::wstring s = TrimW(hex);
    if (!s.empty() && s[0] == L'#') s = s.substr(1);
    if (s.size() != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long val = std::wcstoul(s.c_str(), &end, 16);
    if (end != s.c_str() + 6) return fallback;
    return RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
}

std::wstring ExpandEnvPath(const std::wstring& p) {
    if (p.empty()) return {};
    wchar_t buf[MAX_PATH * 2] = {};
    DWORD n = ExpandEnvironmentStringsW(p.c_str(), buf, static_cast<DWORD>(std::size(buf)));
    if (n > 0 && n < std::size(buf)) return buf;
    return p;
}

// ---------------------------------------------------------------------------
// Shortcut parser (supports super+alt, win+alt, ctrl+shift+space, f9, etc.)
// ---------------------------------------------------------------------------
UINT ParseKeyName(const std::wstring& raw) {
    std::wstring k = ToLowerW(TrimW(raw));
    if (k.size() == 1) {
        wchar_t c = k[0];
        if (c >= L'a' && c <= L'z') return static_cast<UINT>(L'A' + (c - L'a'));
        if (c >= L'0' && c <= L'9') return static_cast<UINT>(c);
    }
    if (k.size() >= 2 && k[0] == L'f') {
        int fn = _wtoi(k.c_str() + 1);
        if (fn >= 1 && fn <= 24) return VK_F1 + (fn - 1);
    }
    if (k == L"space" || k == L"spacebar") return VK_SPACE;
    if (k == L"tab") return VK_TAB;
    if (k == L"enter" || k == L"return") return VK_RETURN;
    if (k == L"backspace" || k == L"bksp") return VK_BACK;
    if (k == L"capslock" || k == L"caps") return VK_CAPITAL;
    if (k == L"scrolllock") return VK_SCROLL;
    if (k == L"pause" || k == L"break") return VK_PAUSE;
    if (k == L"insert" || k == L"ins") return VK_INSERT;
    if (k == L"delete" || k == L"del") return VK_DELETE;
    if (k == L"home") return VK_HOME;
    if (k == L"end") return VK_END;
    if (k == L"pageup" || k == L"pgup") return VK_PRIOR;
    if (k == L"pagedown" || k == L"pgdn") return VK_NEXT;
    if (k == L"grave" || k == L"backtick" || k == L"tilde" || k == L"`" || k == L"~") return VK_OEM_3;
    if (k == L"minus" || k == L"-") return VK_OEM_MINUS;
    if (k == L"equal" || k == L"equals" || k == L"=") return VK_OEM_PLUS;
    if (k == L"semicolon" || k == L";") return VK_OEM_1;
    if (k == L"slash" || k == L"/") return VK_OEM_2;
    if (k == L"backslash" || k == L"\\") return VK_OEM_5;
    if (k == L"comma" || k == L",") return VK_OEM_COMMA;
    if (k == L"period" || k == L"dot" || k == L".") return VK_OEM_PERIOD;
    if (k == L"quote" || k == L"'") return VK_OEM_7;
    if (k == L"left") return VK_LEFT;
    if (k == L"right") return VK_RIGHT;
    if (k == L"up") return VK_UP;
    if (k == L"down") return VK_DOWN;
    return 0;
}

std::wstring FormatShortcutDisplay(const ShortcutSpec& sp) {
    std::wstring out;
    auto add = [&](const wchar_t* part) {
        if (!out.empty()) out += L"+";
        out += part;
    };
    if (sp.reqWin) add(L"Win");
    if (sp.reqCtrl) add(L"Ctrl");
    if (sp.reqAlt) add(L"Alt");
    if (sp.reqShift) add(L"Shift");
    if (sp.vk != 0) {
        if (sp.vk >= L'A' && sp.vk <= L'Z') {
            wchar_t b[2] = {static_cast<wchar_t>(sp.vk), 0};
            add(b);
        } else if (sp.vk >= L'0' && sp.vk <= L'9') {
            wchar_t b[2] = {static_cast<wchar_t>(sp.vk), 0};
            add(b);
        } else if (sp.vk >= VK_F1 && sp.vk <= VK_F24) {
            wchar_t b[8] = {};
            swprintf_s(b, L"F%u", sp.vk - VK_F1 + 1);
            add(b);
        } else if (sp.vk == VK_SPACE) {
            add(L"Space");
        } else if (sp.vk == VK_OEM_3) {
            add(L"`");
        } else {
            wchar_t b[32] = {};
            UINT sc = MapVirtualKeyW(sp.vk, MAPVK_VK_TO_VSC);
            if (GetKeyNameTextW(static_cast<LONG>(sc << 16), b, 32) > 0) add(b);
            else add(L"Key");
        }
    }
    return out;
}

ShortcutSpec ParseShortcut(const std::wstring& raw) {
    ShortcutSpec sp;
    std::wstring s = ToLowerW(TrimW(raw));
    if (s.empty()) s = L"super+alt";

    size_t pos = 0;
    while (pos <= s.size()) {
        size_t plus = s.find(L'+', pos);
        std::wstring tok = TrimW(s.substr(pos, plus == std::wstring::npos ? std::wstring::npos : plus - pos));
        if (!tok.empty()) {
            if (tok == L"super" || tok == L"win" || tok == L"windows" || tok == L"meta" || tok == L"lwin" || tok == L"rwin" || tok == L"cmd") {
                sp.reqWin = true;
            } else if (tok == L"alt" || tok == L"option" || tok == L"menu" || tok == L"lalt" || tok == L"ralt") {
                sp.reqAlt = true;
            } else if (tok == L"ctrl" || tok == L"control" || tok == L"lctrl" || tok == L"rctrl") {
                sp.reqCtrl = true;
            } else if (tok == L"shift" || tok == L"lshift" || tok == L"rshift") {
                sp.reqShift = true;
            } else {
                UINT vk = ParseKeyName(tok);
                if (vk != 0) sp.vk = vk;
            }
        }
        if (plus == std::wstring::npos) break;
        pos = plus + 1;
    }

    int mods = (sp.reqWin ? 1 : 0) + (sp.reqAlt ? 1 : 0) + (sp.reqCtrl ? 1 : 0) + (sp.reqShift ? 1 : 0);
    // Require either a trigger key, OR at least 2 modifiers for modifier-only chords.
    sp.valid = (sp.vk != 0) || (mods >= 2);
    if (!sp.valid) {
        sp.reqWin = true;
        sp.reqAlt = true;
        sp.reqCtrl = false;
        sp.reqShift = false;
        sp.vk = 0;
        sp.valid = true;
    }
    sp.display = FormatShortcutDisplay(sp);
    return sp;
}

// ---------------------------------------------------------------------------
// Minimal, strict JSON parser (handles nested objects/arrays & UTF-16 escapes)
// ---------------------------------------------------------------------------
struct JsonCursor {
    const char* p = nullptr;
    const char* end = nullptr;

    void skipWs() {
        while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) ++p;
    }
    bool consume(char c) {
        skipWs();
        if (p < end && *p == c) { ++p; return true; }
        return false;
    }
    static int hexVal(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        return -1;
    }
    bool parseStringUtf8(std::string& out) {
        skipWs();
        if (p >= end || *p != '"') return false;
        ++p;
        out.clear();
        while (p < end) {
            char c = *p++;
            if (c == '"') return true;
            if (c == '\\') {
                if (p >= end) return false;
                char e = *p++;
                switch (e) {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u': {
                        if (end - p < 4) return false;
                        uint32_t cp = 0;
                        for (int i = 0; i < 4; ++i) {
                            int h = hexVal(p[i]);
                            if (h < 0) return false;
                            cp = (cp << 4) | static_cast<uint32_t>(h);
                        }
                        p += 4;
                        if (cp >= 0xD800 && cp <= 0xDBFF && end - p >= 6 && p[0] == '\\' && p[1] == 'u') {
                            uint32_t lo = 0;
                            bool ok = true;
                            for (int i = 0; i < 4; ++i) {
                                int h = hexVal(p[2 + i]);
                                if (h < 0) { ok = false; break; }
                                lo = (lo << 4) | static_cast<uint32_t>(h);
                            }
                            if (ok && lo >= 0xDC00 && lo <= 0xDFFF) {
                                p += 6;
                                cp = 0x10000 + (((cp - 0xD800) << 10) | (lo - 0xDC00));
                            }
                        }
                        if (cp <= 0x7F) {
                            out.push_back(static_cast<char>(cp));
                        } else if (cp <= 0x7FF) {
                            out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        } else if (cp <= 0xFFFF) {
                            out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        } else {
                            out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        }
                        break;
                    }
                    default: out.push_back(e); break;
                }
            } else {
                out.push_back(c);
            }
        }
        return false;
    }
    bool parseNumber(double& out) {
        skipWs();
        char* stop = nullptr;
        out = std::strtod(p, &stop);
        if (stop == p) return false;
        p = stop;
        return true;
    }
    bool parseBool(bool& out) {
        skipWs();
        if (end - p >= 4 && std::memcmp(p, "true", 4) == 0) { p += 4; out = true; return true; }
        if (end - p >= 5 && std::memcmp(p, "false", 5) == 0) { p += 5; out = false; return true; }
        return false;
    }
    bool skipValue() {
        skipWs();
        if (p >= end) return false;
        char c = *p;
        if (c == '"') {
            std::string tmp;
            return parseStringUtf8(tmp);
        }
        if (c == '{') {
            ++p;
            skipWs();
            if (p < end && *p == '}') { ++p; return true; }
            while (p < end) {
                std::string k;
                if (!parseStringUtf8(k)) return false;
                if (!consume(':')) return false;
                if (!skipValue()) return false;
                skipWs();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == '}') { ++p; return true; }
                return false;
            }
            return false;
        }
        if (c == '[') {
            ++p;
            skipWs();
            if (p < end && *p == ']') { ++p; return true; }
            while (p < end) {
                if (!skipValue()) return false;
                skipWs();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == ']') { ++p; return true; }
                return false;
            }
            return false;
        }
        if (c == 't' || c == 'f') {
            bool b = false;
            return parseBool(b);
        }
        if (c == 'n' && end - p >= 4 && std::memcmp(p, "null", 4) == 0) {
            p += 4;
            return true;
        }
        double d = 0.0;
        return parseNumber(d);
    }
    bool parseWordArray(std::vector<JsonWord>& out) {
        out.clear();
        if (!consume('[')) return false;
        skipWs();
        if (p < end && *p == ']') { ++p; return true; }
        while (p < end) {
            if (!consume('{')) return false;
            JsonWord w;
            skipWs();
            if (!(p < end && *p == '}')) {
                while (p < end) {
                    std::string k;
                    if (!parseStringUtf8(k) || !consume(':')) return false;
                    if (k == "text") {
                        std::string v;
                        if (!parseStringUtf8(v)) return false;
                        w.text = Utf8ToWide(v);
                    } else if (k == "join") {
                        bool b = false;
                        if (!parseBool(b)) return false;
                        w.join = b;
                    } else {
                        if (!skipValue()) return false;
                    }
                    skipWs();
                    if (p < end && *p == ',') { ++p; continue; }
                    if (p < end && *p == '}') break;
                    return false;
                }
            }
            if (!consume('}')) return false;
            out.push_back(std::move(w));
            skipWs();
            if (p < end && *p == ',') { ++p; continue; }
            if (p < end && *p == ']') { ++p; return true; }
            return false;
        }
        return false;
    }
};

// ---------------------------------------------------------------------------
// Settings loading
// ---------------------------------------------------------------------------
Settings LoadSettingsFromWindhawk() {
    Settings s;
    s.shortcutStr = ReadWhStringSetting(L"shortcut", L"super+alt");
    s.shortcut = ParseShortcut(s.shortcutStr);

    std::wstring act = ToLowerW(ReadWhStringSetting(L"activationMode", L"toggle"));
    s.activationMode = (act == L"hold") ? ActivationMode::Hold : ActivationMode::Toggle;

    s.escapeToCancel = Wh_GetIntSetting(L"escapeToCancel") != 0;

    std::wstring customModel = ReadWhStringSetting(L"customModelId", L"");
    s.modelId = customModel.empty() ? ReadWhStringSetting(L"model", L"en-ru-uk") : customModel;
    s.language = ReadWhStringSetting(L"language", L"en");
    if (s.language.empty()) s.language = L"en";

    std::wstring tm = ToLowerW(ReadWhStringSetting(L"typingMode", L"realtime-stable"));
    if (tm == L"realtime-live") s.typingMode = TypingMode::RealtimeLive;
    else if (tm == L"commit-only") s.typingMode = TypingMode::CommitOnly;
    else s.typingMode = TypingMode::RealtimeStable;

    s.beamWidth = std::clamp(Wh_GetIntSetting(L"beamWidth"), 1, 8);
    s.threads = std::clamp(Wh_GetIntSetting(L"threads"), 1, 16);
    s.lowCpu = Wh_GetIntSetting(L"lowCpu") != 0;
    s.showPreviewText = Wh_GetIntSetting(L"showPreviewText") != 0;
    s.showReadyToast = Wh_GetIntSetting(L"showReadyToast") != 0;
    s.playSoundEffects = Wh_GetIntSetting(L"playSoundEffects") != 0;
    s.suppressStartMenu = Wh_GetIntSetting(L"suppressStartMenu") != 0;

    std::wstring pos = ToLowerW(ReadWhStringSetting(L"position", L"bottom-center"));
    if (pos == L"top-center") s.position = OverlayPos::TopCenter;
    else if (pos == L"bottom-right") s.position = OverlayPos::BottomRight;
    else if (pos == L"top-right") s.position = OverlayPos::TopRight;
    else s.position = OverlayPos::BottomCenter;

    std::wstring mon = ToLowerW(ReadWhStringSetting(L"monitor", L"active"));
    s.monitor = (mon == L"primary") ? OverlayMonitor::Primary : OverlayMonitor::Active;

    s.offsetY = std::clamp(Wh_GetIntSetting(L"offsetY"), 0, 400);
    s.scale = std::clamp(Wh_GetIntSetting(L"scale"), 75, 150);

    std::wstring th = ToLowerW(ReadWhStringSetting(L"theme", L"obsidian"));
    if (th == L"slate") s.theme = OverlayTheme::Slate;
    else if (th == L"light") s.theme = OverlayTheme::Light;
    else s.theme = OverlayTheme::Obsidian;

    s.accentRgb = ParseHexColor(ReadWhStringSetting(L"themeColor", L"#FF2F4D"), RGB(0xFF, 0x2F, 0x4D));
    s.defaultInputDevice = ReadWhStringSetting(L"defaultInputDevice", L"");
    s.micDeviceIndex = Wh_GetIntSetting(L"micDeviceIndex");
    s.customEnginePath = ExpandEnvPath(ReadWhStringSetting(L"enginePath", L""));
    s.customEngineDownloadUrl = ReadWhStringSetting(L"engineDownloadUrl", L"");
    s.customModelsDir = ExpandEnvPath(ReadWhStringSetting(L"modelsDir", L""));
    return s;
}

Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Paths
// ---------------------------------------------------------------------------
std::wstring GetDirectoryPart(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    return (slash == std::wstring::npos) ? L"" : path.substr(0, slash);
}

bool EnsureDirExists(const std::wstring& dir) {
    if (dir.empty()) return false;
    int rc = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    return (rc == ERROR_SUCCESS || rc == ERROR_ALREADY_EXISTS || rc == ERROR_FILE_EXISTS);
}

bool IsValidEngineFile(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz = {};
    bool ok = false;
    if (GetFileSizeEx(h, &sz) && static_cast<ULONGLONG>(sz.QuadPart) >= kMinEngineExeBytes) {
        BYTE mz[2] = {};
        DWORD read = 0;
        if (ReadFile(h, mz, 2, &read, nullptr) && read == 2 && mz[0] == 'M' && mz[1] == 'Z') {
            ok = true;
        }
    }
    CloseHandle(h);
    return ok;
}

std::wstring FormatDownloadDisplayLabel(const std::wstring& rawLabel, const std::wstring& modelId) {
    if (rawLabel.find(L"engine") != std::wstring::npos) return L"Downloading engine";
    if (rawLabel.find(L"Extracting VAD") != std::wstring::npos) return L"Extracting VAD";
    if (rawLabel.find(L"Extracting") != std::wstring::npos) return L"Extracting model";
    if (rawLabel.find(L"silero_vad") != std::wstring::npos) return L"Downloading VAD";
    if (rawLabel.find(L".tzf") != std::wstring::npos) return L"Downloading " + modelId;
    if (!rawLabel.empty()) return rawLabel;
    return L"Downloading " + modelId;
}

std::wstring ResolveEnginePath(const Settings& s) {
    if (!s.customEnginePath.empty() && IsValidEngineFile(s.customEnginePath)) {
        return s.customEnginePath;
    }
    wchar_t storage[MAX_PATH] = {};
    if (Wh_GetModStoragePath(storage, MAX_PATH)) {
        std::wstring p = std::wstring(storage) + L"\\tinyasr-engine.exe";
        if (IsValidEngineFile(p)) return p;
    }
    std::wstring localApp = ExpandEnvPath(L"%LOCALAPPDATA%\\TinyASR\\tinyasr-engine.exe");
    if (IsValidEngineFile(localApp)) return localApp;
    return s.customEnginePath.empty() ? localApp : s.customEnginePath;
}

std::wstring ResolveModelsDir(const Settings& s) {
    if (!s.customModelsDir.empty()) return s.customModelsDir;
    return ExpandEnvPath(L"%LOCALAPPDATA%\\TinyASR\\models");
}

// ---------------------------------------------------------------------------
// Subtle non-blocking sound cues
// ---------------------------------------------------------------------------
void PlayCueSound(bool start) {
    Settings s = GetSettingsSnapshot();
    if (!s.playSoundEffects) return;
    std::thread([start]() {
        if (start) {
            Beep(680, 38);
            Beep(920, 46);
        } else {
            Beep(760, 36);
            Beep(520, 48);
        }
    }).detach();
}

// ---------------------------------------------------------------------------
// Synthetic input helpers (magic-tagged so WH_KEYBOARD_LL ignores them)
// ---------------------------------------------------------------------------
void SendMenuMaskKey() {
    if (!g_suppressStartMenu.load()) return;
    // 0xE8 is unassigned in Windows Virtual-Key codes; sending it prevents Start menu
    // activation on Win release and menu-bar focus on Alt release (PowerToys / AHK idiom).
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;
    in[0].ki.dwExtraInfo = kInjectMagic;
    in[1].type = INPUT_KEYBOARD;
    in[1].ki.wVk = 0xE8;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    in[1].ki.dwExtraInfo = kInjectMagic;
    SendInput(2, in, sizeof(INPUT));
}

bool AreAnyModifiersPhysicallyDown() {
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    return down(VK_LWIN) || down(VK_RWIN) || down(VK_MENU) || down(VK_CONTROL);
}

void SendBackspaces(size_t count) {
    if (count == 0) return;
    constexpr size_t kMaxBatch = 64;
    std::vector<INPUT> inputs;
    while (count > 0) {
        size_t n = std::min(count, kMaxBatch);
        inputs.assign(n * 2, INPUT{});
        for (size_t i = 0; i < n; ++i) {
            inputs[i * 2].type = INPUT_KEYBOARD;
            inputs[i * 2].ki.wVk = VK_BACK;
            inputs[i * 2].ki.dwExtraInfo = kInjectMagic;

            inputs[i * 2 + 1].type = INPUT_KEYBOARD;
            inputs[i * 2 + 1].ki.wVk = VK_BACK;
            inputs[i * 2 + 1].ki.dwFlags = KEYEVENTF_KEYUP;
            inputs[i * 2 + 1].ki.dwExtraInfo = kInjectMagic;
        }
        SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
        count -= n;
    }
}

void SendUnicodeText(const std::wstring& text) {
    if (text.empty()) return;
    std::vector<INPUT> inputs;
    inputs.reserve(text.size() * 2);
    auto flush = [&]() {
        if (!inputs.empty()) {
            SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
            inputs.clear();
        }
    };
    for (wchar_t ch : text) {
        INPUT dn = {}, up = {};
        dn.type = INPUT_KEYBOARD;
        dn.ki.dwExtraInfo = kInjectMagic;
        up.type = INPUT_KEYBOARD;
        up.ki.dwExtraInfo = kInjectMagic;

        if (ch == L'\n') {
            dn.ki.wVk = VK_RETURN;
            up.ki.wVk = VK_RETURN;
            up.ki.dwFlags = KEYEVENTF_KEYUP;
        } else if (ch == L'\t') {
            dn.ki.wVk = VK_TAB;
            up.ki.wVk = VK_TAB;
            up.ki.dwFlags = KEYEVENTF_KEYUP;
        } else if (ch == L'\r') {
            continue;
        } else {
            dn.ki.wScan = static_cast<WORD>(ch);
            dn.ki.dwFlags = KEYEVENTF_UNICODE;
            up.ki.wScan = static_cast<WORD>(ch);
            up.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        }
        inputs.push_back(dn);
        inputs.push_back(up);
        if (inputs.size() >= 120) flush();
    }
    flush();
}

size_t SafeCommonPrefixLen(const std::wstring& a, const std::wstring& b) {
    size_t n = std::min(a.size(), b.size());
    size_t i = 0;
    while (i < n && a[i] == b[i]) ++i;
    // Never split a UTF-16 surrogate pair.
    if (i > 0 && i < n) {
        wchar_t prev = a[i - 1];
        if (prev >= 0xD800 && prev <= 0xDBFF) --i;
    }
    return i;
}

std::wstring FormatWords(const std::vector<JsonWord>& words, bool leadingSpaceIfNeeded, bool prevEndsNewline) {
    std::wstring out;
    bool needLeading = leadingSpaceIfNeeded && !prevEndsNewline;
    for (size_t i = 0; i < words.size(); ++i) {
        const auto& w = words[i];
        if (w.text.empty()) continue;
        bool isNl = (w.text == L"\n" || w.text == L"\n\n");
        if (i == 0) {
            if (needLeading && !w.join && !isNl) out.push_back(L' ');
        } else {
            if (!w.join && !isNl && !out.empty() && out.back() != L'\n') {
                out.push_back(L' ');
            }
        }
        out += w.text;
    }
    return out;
}

void ApplyTypingCore(const std::wstring& commitDelta, bool hasPartial, const std::wstring& newPartial) {
    std::wstring desiredPartial = hasPartial ? newPartial : g_typedPartial;
    if (!hasPartial && !commitDelta.empty()) {
        // When a commit arrives without a following partial, don't leave stale partial text.
        desiredPartial.clear();
    }

    std::wstring desired = commitDelta + desiredPartial;
    size_t common = SafeCommonPrefixLen(g_typedPartial, desired);
    size_t backspaces = g_typedPartial.size() - common;
    std::wstring toType = desired.substr(common);

    if (backspaces > 0) SendBackspaces(backspaces);
    if (!toType.empty()) SendUnicodeText(toType);

    if (!commitDelta.empty()) {
        g_hasCommitted = true;
        g_committedEndsNewline = (commitDelta.back() == L'\n');
    }
    g_typedPartial = desiredPartial;

    if (!desiredPartial.empty()) {
        g_previewText = desiredPartial;
    } else if (!commitDelta.empty()) {
        g_previewText = commitDelta;
    }
}

void FlushDeferredTypingIfSafe() {
    if (!g_pendingFlushDeferred) return;
    if (AreAnyModifiersPhysicallyDown()) return;
    // In Hold mode, wait until release (isListening is false) so we type cleanly once.
    Settings s = GetSettingsSnapshot();
    if (s.activationMode == ActivationMode::Hold && g_isListeningAtomic.load()) return;

    std::wstring c = std::move(g_pendingCommitDelta);
    bool hp = g_pendingHasPartial;
    std::wstring p = std::move(g_pendingPartial);
    bool clearAfter = g_pendingClearAfterFlush;
    g_pendingCommitDelta.clear();
    g_pendingPartial.clear();
    g_pendingHasPartial = false;
    g_pendingClearAfterFlush = false;
    g_pendingFlushDeferred = false;

    ApplyTypingCore(c, hp, p);
    if (clearAfter) {
        g_typedPartial.clear();
    }
}

void ApplyLiveTypingUpdate(const std::wstring& commitDelta, bool hasPartial, const std::wstring& newPartial, bool isHoldWait) {
    if (isHoldWait || AreAnyModifiersPhysicallyDown()) {
        // Defer typing until modifiers (e.g. Win+Alt) are released so apps never see Alt+letter.
        if (!commitDelta.empty()) {
            g_pendingCommitDelta += commitDelta;
            g_hasCommitted = true;
            g_committedEndsNewline = (commitDelta.back() == L'\n');
            g_pendingFlushDeferred = true;
        }
        if (hasPartial) {
            g_pendingHasPartial = true;
            g_pendingPartial = newPartial;
            g_pendingFlushDeferred = true;
            g_previewText = newPartial;
        } else if (!commitDelta.empty()) {
            g_pendingHasPartial = false;
            g_pendingPartial.clear();
            g_previewText = g_pendingCommitDelta;
        }
        return;
    }

    // Flush any previously deferred batch first so order & backspaces stay exact.
    if (g_pendingFlushDeferred) {
        std::wstring combinedCommit = g_pendingCommitDelta + commitDelta;
        bool hp = hasPartial ? true : g_pendingHasPartial;
        std::wstring p = hasPartial ? newPartial : g_pendingPartial;
        g_pendingCommitDelta.clear();
        g_pendingPartial.clear();
        g_pendingHasPartial = false;
        g_pendingFlushDeferred = false;
        ApplyTypingCore(combinedCommit, hp, p);
        return;
    }

    ApplyTypingCore(commitDelta, hasPartial, newPartial);
}

// ---------------------------------------------------------------------------
// Low-level keyboard hook (supports modifier-only super+alt AND regular keys)
// ---------------------------------------------------------------------------
bool IsShortcutModsExact(const ShortcutSpec& sp) {
    bool win = g_physLWin || g_physRWin;
    bool alt = g_physLAlt || g_physRAlt;
    bool ctrl = g_physLCtrl || g_physRCtrl;
    bool shift = g_physLShift || g_physRShift;
    return (win == sp.reqWin) && (alt == sp.reqAlt) && (ctrl == sp.reqCtrl) && (shift == sp.reqShift);
}

void UpdateAnyModAtomic() {
    g_anyModDown.store(g_physLWin || g_physRWin || g_physLAlt || g_physRAlt || g_physLCtrl || g_physRCtrl);
}

bool IsModifierVk(DWORD vk) {
    return vk == VK_LWIN || vk == VK_RWIN ||
           vk == VK_LMENU || vk == VK_RMENU || vk == VK_MENU ||
           vk == VK_LCONTROL || vk == VK_RCONTROL || vk == VK_CONTROL ||
           vk == VK_LSHIFT || vk == VK_RSHIFT || vk == VK_SHIFT;
}

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam != 0) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        // Ignore our own synthetic keystrokes.
        if (kb->dwExtraInfo == kInjectMagic) {
            return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
        }

        const bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        const bool isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
        const DWORD vk = kb->vkCode;

        // Clear any stale modifier flags (e.g. after Win+L lock screen or UAC prompt).
        auto clearIfAsyncUp = [](bool& flag, int keyVk) {
            if (flag && (GetAsyncKeyState(keyVk) & 0x8000) == 0) flag = false;
        };
        if (vk != VK_LWIN) clearIfAsyncUp(g_physLWin, VK_LWIN);
        if (vk != VK_RWIN) clearIfAsyncUp(g_physRWin, VK_RWIN);
        if (vk != VK_LMENU) clearIfAsyncUp(g_physLAlt, VK_LMENU);
        if (vk != VK_RMENU) clearIfAsyncUp(g_physRAlt, VK_RMENU);
        if (vk != VK_LCONTROL) clearIfAsyncUp(g_physLCtrl, VK_LCONTROL);
        if (vk != VK_RCONTROL) clearIfAsyncUp(g_physRCtrl, VK_RCONTROL);
        if (vk != VK_LSHIFT) clearIfAsyncUp(g_physLShift, VK_LSHIFT);
        if (vk != VK_RSHIFT) clearIfAsyncUp(g_physRShift, VK_RSHIFT);

        // Track physical modifier state for the current event.
        switch (vk) {
            case VK_LWIN: g_physLWin = isDown; break;
            case VK_RWIN: g_physRWin = isDown; break;
            case VK_LMENU: g_physLAlt = isDown; break;
            case VK_RMENU: g_physRAlt = isDown; break;
            case VK_LCONTROL: g_physLCtrl = isDown; break;
            case VK_RCONTROL: g_physRCtrl = isDown; break;
            case VK_LSHIFT: g_physLShift = isDown; break;
            case VK_RSHIFT: g_physRShift = isDown; break;
            default: break;
        }
        UpdateAnyModAtomic();

        DWORD uiTid = g_uiThreadId.load();
        HWND hwnd = g_hwnd.load();

        // Escape closes open mic dropdown first; otherwise cancels active dictation.
        if (isDown && vk == VK_ESCAPE && g_isListeningAtomic.load()) {
            if (g_micDropdownOpenAtomic.load()) {
                if (uiTid) PostThreadMessageW(uiTid, WM_APP_CANCEL_DICTATION, 1, 0);
                return 1;
            }
            if (g_escapeToCancel.load()) {
                if (uiTid) PostThreadMessageW(uiTid, WM_APP_CANCEL_DICTATION, 0, 0);
                return 1;
            }
        }

        // Flush any deferred text as soon as modifiers release.
        if (isUp && !g_anyModDown.load() && uiTid) {
            PostThreadMessageW(uiTid, WM_APP_FLUSH_PENDING, 0, 0);
        }

        ShortcutSpec sp;
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            sp = g_activeShortcut;
        }

        const bool isHold = (g_activationModeInt.load() == 1);

        if (sp.vk != 0) {
            // Standard shortcut with a non-modifier trigger key (e.g. Ctrl+Shift+Space or F9).
            if (vk == sp.vk) {
                if (isDown && IsShortcutModsExact(sp)) {
                    if (!g_chordTriggered) {
                        g_chordTriggered = true;
                        if (uiTid) {
                            PostThreadMessageW(uiTid, isHold ? WM_APP_START_DICTATION : WM_APP_TOGGLE_DICTATION, 0, 0);
                        }
                    }
                    return 1;
                }
                if (isUp && g_chordTriggered) {
                    g_chordTriggered = false;
                    if (isHold && uiTid) {
                        PostThreadMessageW(uiTid, WM_APP_STOP_DICTATION, 0, 0);
                    }
                    return 1;
                }
            }
        } else {
            // Modifier-only chord (default: super+alt / win+alt).
            const bool isMod = IsModifierVk(vk);
            const bool anyMod = g_physLWin || g_physRWin || g_physLAlt || g_physRAlt ||
                                g_physLCtrl || g_physRCtrl || g_physLShift || g_physRShift;

            if (!isMod && isDown) {
                // Another key pressed (e.g. Win+Alt+G, Win+Alt+R) -> do not trigger dictation!
                if (g_chordArmed || g_holdTimerActive) {
                    g_chordArmed = false;
                    g_chordPolluted = true;
                    if (g_holdTimerActive && hwnd) {
                        g_holdTimerActive = false;
                        KillTimer(hwnd, kHoldTimerId);
                    }
                }
                return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
            }

            if (isMod && isDown) {
                if (!g_chordPolluted && IsShortcutModsExact(sp)) {
                    if (!g_chordArmed) {
                        g_chordArmed = true;
                        if (isHold && hwnd) {
                            g_holdTimerActive = true;
                            SetTimer(hwnd, kHoldTimerId, 110, nullptr);
                        }
                    }
                } else if (g_chordArmed) {
                    // An extra modifier was pressed -> cancel chord.
                    g_chordArmed = false;
                    g_chordPolluted = true;
                    if (g_holdTimerActive && hwnd) {
                        g_holdTimerActive = false;
                        KillTimer(hwnd, kHoldTimerId);
                    }
                }
            } else if (isMod && isUp) {
                if (g_holdTimerActive && hwnd) {
                    g_holdTimerActive = false;
                    KillTimer(hwnd, kHoldTimerId);
                }
                if (isHold) {
                    if (g_chordTriggered && !IsShortcutModsExact(sp)) {
                        g_chordTriggered = false;
                        g_chordArmed = false;
                        if (uiTid) {
                            PostThreadMessageW(uiTid, WM_APP_MASK_KEYS, 0, 0);
                            PostThreadMessageW(uiTid, WM_APP_STOP_DICTATION, 0, 0);
                        }
                    } else if (!IsShortcutModsExact(sp)) {
                        g_chordArmed = false;
                    }
                } else {
                    // Toggle mode: fire when releasing the first key of the exact armed chord.
                    if (g_chordArmed && !g_chordPolluted) {
                        g_chordArmed = false;
                        g_chordPolluted = true; // Wait until all modifiers release before re-arming.
                        // Inject mask key synchronously right before Win/Alt key-up reaches shell.
                        SendMenuMaskKey();
                        if (uiTid) {
                            PostThreadMessageW(uiTid, WM_APP_TOGGLE_DICTATION, 0, 0);
                        }
                    }
                }
                if (!anyMod) {
                    g_chordArmed = false;
                    g_chordPolluted = false;
                }
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Direct2D animated overlay rendering
// ---------------------------------------------------------------------------
void ReleaseD2DResources() {
    if (g_dcTarget) { g_dcTarget->Release(); g_dcTarget = nullptr; }
    if (g_fontMain) { g_fontMain->Release(); g_fontMain = nullptr; }
    if (g_fontSmall) { g_fontSmall->Release(); g_fontSmall = nullptr; }
    if (g_fontBadge) { g_fontBadge->Release(); g_fontBadge = nullptr; }
    if (g_dwriteFactory) { g_dwriteFactory->Release(); g_dwriteFactory = nullptr; }
    if (g_d2dFactory) { g_d2dFactory->Release(); g_d2dFactory = nullptr; }
    if (g_memDC) {
        if (g_oldBmp) { SelectObject(g_memDC, g_oldBmp); g_oldBmp = nullptr; }
        if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    g_dibW = g_dibH = 0;
}

bool InitD2DResources() {
    if (!g_d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2dFactory))) return false;
    }
    if (!g_dwriteFactory) {
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(&g_dwriteFactory)))) {
            return false;
        }
    }
    if (!g_dcTarget) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f);
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&props, &g_dcTarget))) return false;
        g_dcTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        g_dcTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    }
    if (!g_fontMain) {
        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"en-us", &g_fontMain);
        if (!g_fontMain) {
            g_dwriteFactory->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"en-us", &g_fontMain);
        }
        if (g_fontMain) {
            g_fontMain->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_fontMain->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            g_fontMain->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    }
    if (!g_fontSmall) {
        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f, L"en-us", &g_fontSmall);
        if (!g_fontSmall) {
            g_dwriteFactory->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f, L"en-us", &g_fontSmall);
        }
        if (g_fontSmall) {
            g_fontSmall->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_fontSmall->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            g_fontSmall->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    }
    if (!g_fontBadge) {
        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr, DWRITE_FONT_WEIGHT_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 10.0f, L"en-us", &g_fontBadge);
        if (!g_fontBadge) {
            g_dwriteFactory->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 10.0f, L"en-us", &g_fontBadge);
        }
        if (g_fontBadge) {
            g_fontBadge->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_fontBadge->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            g_fontBadge->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }
    return true;
}

bool EnsureDibSize(int w, int h) {
    if (w <= 0 || h <= 0) return false;
    if (g_memDC && g_dib && w == g_dibW && h == g_dibH) return true;
    if (!g_memDC) {
        HDC screen = GetDC(nullptr);
        g_memDC = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!g_memDC) return false;
    }
    if (g_oldBmp) { SelectObject(g_memDC, g_oldBmp); g_oldBmp = nullptr; }
    if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    g_dib = CreateDIBSection(g_memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_dib) return false;
    g_oldBmp = SelectObject(g_memDC, g_dib);
    g_dibW = w;
    g_dibH = h;
    return true;
}

D2D1_COLOR_F ColorFromRef(COLORREF c, float a = 1.0f) {
    return D2D1::ColorF(GetRValue(c) / 255.0f, GetGValue(c) / 255.0f, GetBValue(c) / 255.0f, a);
}

void GetTargetMonitorRect(const Settings& s, RECT& outWork, RECT& outMon, float& outDpi) {
    HMONITOR hMon = nullptr;
    if (s.monitor == OverlayMonitor::Active) {
        HWND fg = GetForegroundWindow();
        if (fg) hMon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
        if (!hMon) {
            POINT pt = {};
            GetCursorPos(&pt);
            hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        }
    }
    if (!hMon) {
        POINT origin = {0, 0};
        hMon = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
    }
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hMon, &mi);
    outWork = mi.rcWork;
    outMon = mi.rcMonitor;
    UINT dx = 96, dy = 96;
    if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dx, &dy)) && dx > 0) {
        outDpi = static_cast<float>(dx) / 96.0f;
    } else {
        outDpi = 1.0f;
    }
}

std::wstring TailClipText(const std::wstring& s, size_t maxChars) {
    if (s.size() <= maxChars) return s;
    std::wstring trimmed = s.substr(s.size() - maxChars);
    // Try to start cleanly on a space boundary if near the front.
    size_t sp = trimmed.find(L' ');
    if (sp != std::wstring::npos && sp < 10) trimmed = trimmed.substr(sp + 1);
    return L"…" + trimmed;
}

void ComputeDesiredPillSize(const Settings& /*s*/, EnginePhase phase, float& outW, float& outH) {
    switch (phase) {
        case EnginePhase::Downloading:
            outW = 280.0f;
            outH = 46.0f;
            break;
        case EnginePhase::Loading:
        case EnginePhase::Starting:
            outW = 196.0f;
            outH = 40.0f;
            break;
        case EnginePhase::Error:
            outW = std::clamp(124.0f + static_cast<float>(g_errorText.size()) * 6.5f, 196.0f, 380.0f);
            outH = 40.0f;
            break;
        case EnginePhase::Stopping:
            outW = 160.0f;
            outH = 42.0f;
            break;
        case EnginePhase::Listening: {
            // Main UI is a crisp compact rounded square showcasing the BIG reactive NCS circular ball.
            outW = 124.0f;
            outH = 124.0f;
            break;
        }
        case EnginePhase::Ready:
        default:
            outW = 196.0f;
            outH = 38.0f;
            break;
    }
}

void StartAnimTimer() {
    HWND hwnd = g_hwnd.load();
    if (!hwnd || g_animTimerRunning) return;
    if (g_qpcFreq.QuadPart == 0) QueryPerformanceFrequency(&g_qpcFreq);
    QueryPerformanceCounter(&g_lastQpc);
    if (!g_timerPeriodActive) {
        timeBeginPeriod(1);
        g_timerPeriodActive = true;
    }
    SetTimer(hwnd, kAnimTimerId, 8, nullptr);
    g_animTimerRunning = true;
}

void StopAnimTimer() {
    HWND hwnd = g_hwnd.load();
    if (hwnd && g_animTimerRunning) {
        KillTimer(hwnd, kAnimTimerId);
    }
    g_animTimerRunning = false;
    if (g_timerPeriodActive) {
        timeEndPeriod(1);
        g_timerPeriodActive = false;
    }
}

// Smooth easing curves for ultra-fluid appear/disappear animations.
float EaseOutCubic(float t) { float u = 1.0f - t; return 1.0f - u * u * u; }
float EaseInCubic(float t) { return t * t * t; }
float EaseOutExpo(float t) { return (t >= 1.0f) ? 1.0f : (1.0f - std::pow(2.0f, -10.0f * t)); }
float EaseInOutCubic(float t) {
    return (t < 0.5f) ? (4.0f * t * t * t) : (1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) * 0.5f);
}
float EaseOutBack(float t, float s = 1.35f) {
    float u = t - 1.0f;
    return 1.0f + (s + 1.0f) * u * u * u + s * u * u;
}
float EaseInBack(float t, float s = 1.15f) {
    return (s + 1.0f) * t * t * t - s * t * t;
}
float SmoothStep(float e0, float e1, float x) {
    float t = std::clamp((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Convert WinMM's 31-char truncated names into clean short labels for the compact dropdown.
std::wstring CleanMicName(const std::wstring& raw) {
    std::wstring s = TrimW(raw);
    if (s.empty()) return L"Microphone";
    // Strip "(R)" / "(TM)" noise before splitting parentheses so nested parens never confuse parsing.
    auto replaceAll = [](std::wstring& str, const std::wstring& from, const std::wstring& to) {
        size_t pos = 0;
        while ((pos = str.find(from, pos)) != std::wstring::npos) {
            str.replace(pos, from.length(), to);
            pos += to.length();
        }
    };
    replaceAll(s, L"(R)", L"");
    replaceAll(s, L"(TM)", L"");
    size_t lp = s.find(L'(');
    size_t rp = s.rfind(L')');
    if (lp != std::wstring::npos && rp != std::wstring::npos && rp > lp + 1) {
        std::wstring inside = TrimW(s.substr(lp + 1, rp - lp - 1));
        if (!inside.empty() && inside.size() <= 22) return inside;
    } else if (lp != std::wstring::npos) {
        std::wstring head = TrimW(s.substr(0, lp));
        std::wstring tail = TrimW(s.substr(lp + 1));
        if (tail.find(L"Realtek") != std::wstring::npos) {
            return head.empty() ? L"Realtek Audio" : (head + L" · Realtek");
        }
        if (!head.empty()) return head;
    }
    if (s.size() > 22) return s.substr(0, 21) + L"…";
    return s;
}

int ResolveDefaultMicIndex(const Settings& s) {
    if (!s.defaultInputDevice.empty()) {
        std::wstring needle = ToLowerW(s.defaultInputDevice);
        for (size_t i = 0; i < g_inputDevices.size(); ++i) {
            if (ToLowerW(g_inputDevices[i]).find(needle) != std::wstring::npos) {
                return static_cast<int>(i);
            }
        }
    }
    return s.micDeviceIndex;
}

bool PointInRectF(float x, float y, const D2D1_RECT_F& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

// Exact clockwise 8-segment perimeter sampling for ANY rounded rectangle (stadium pills AND rounded squares!).
D2D1_POINT_2F SamplePillPerimeter(float left, float top, float right, float bottom, float r, float s) {
    constexpr float kPi = 3.1415926535f;
    r = std::clamp(r, 0.0f, std::min(right - left, bottom - top) * 0.5f);
    float sw = std::max(0.0f, (right - left) - 2.0f * r); // horizontal straight edge length
    float sh = std::max(0.0f, (bottom - top) - 2.0f * r); // vertical straight edge length
    float qArc = 0.5f * kPi * r;                          // quarter-circle corner arc length
    float total = 2.0f * sw + 2.0f * sh + 4.0f * qArc;
    if (total <= 0.001f) return D2D1::Point2F(left, top);
    s = std::fmod(s, total);
    if (s < 0.0f) s += total;

    // 1. Top straight edge (left+r -> right-r)
    if (s < sw) return D2D1::Point2F(left + r + s, top);
    s -= sw;
    // 2. Top-right corner (-pi/2 -> 0)
    if (s < qArc) {
        float ang = -kPi * 0.5f + (s / qArc) * (kPi * 0.5f);
        return D2D1::Point2F((right - r) + std::cos(ang) * r, (top + r) + std::sin(ang) * r);
    }
    s -= qArc;
    // 3. Right straight edge (top+r -> bottom-r)
    if (s < sh) return D2D1::Point2F(right, top + r + s);
    s -= sh;
    // 4. Bottom-right corner (0 -> +pi/2)
    if (s < qArc) {
        float ang = (s / qArc) * (kPi * 0.5f);
        return D2D1::Point2F((right - r) + std::cos(ang) * r, (bottom - r) + std::sin(ang) * r);
    }
    s -= qArc;
    // 5. Bottom straight edge (right-r -> left+r)
    if (s < sw) return D2D1::Point2F(right - r - s, bottom);
    s -= sw;
    // 6. Bottom-left corner (+pi/2 -> +pi)
    if (s < qArc) {
        float ang = kPi * 0.5f + (s / qArc) * (kPi * 0.5f);
        return D2D1::Point2F((left + r) + std::cos(ang) * r, (bottom - r) + std::sin(ang) * r);
    }
    s -= qArc;
    // 7. Left straight edge (bottom-r -> top+r)
    if (s < sh) return D2D1::Point2F(left, bottom - r - s);
    s -= sh;
    // 8. Top-left corner (+pi -> +3*pi/2)
    float ang = kPi + (qArc > 0.0001f ? (s / qArc) : 0.0f) * (kPi * 0.5f);
    return D2D1::Point2F((left + r) + std::cos(ang) * r, (top + r) + std::sin(ang) * r);
}

void DrawPerimeterSweep(
    ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush,
    float left, float top, float right, float bottom, float r,
    float headFrac, float sweepFrac, const D2D1_COLOR_F& baseCol, float maxAlpha, float strokeW) {
    if (maxAlpha <= 0.005f) return;
    constexpr float kPi = 3.1415926535f;
    r = std::clamp(r, 0.0f, std::min(right - left, bottom - top) * 0.5f);
    float sw = std::max(0.0f, (right - left) - 2.0f * r);
    float sh = std::max(0.0f, (bottom - top) - 2.0f * r);
    float total = 2.0f * sw + 2.0f * sh + 2.0f * kPi * r;
    if (total <= 1.0f) return;

    constexpr int kSegs = 28;
    float headS = headFrac * total;
    float tailLen = sweepFrac * total;
    D2D1_POINT_2F prev = SamplePillPerimeter(left, top, right, bottom, r, headS - tailLen);
    for (int i = 1; i <= kSegs; ++i) {
        float u = static_cast<float>(i) / static_cast<float>(kSegs); // 0 = tail, 1 = head
        float segS = headS - tailLen * (1.0f - u);
        D2D1_POINT_2F cur = SamplePillPerimeter(left, top, right, bottom, r, segS);
        float a = maxAlpha * (u * u); // crisp bright leading edge, silky tail fade
        brush->SetColor(D2D1::ColorF(baseCol.r, baseCol.g, baseCol.b, a));
        rt->DrawLine(prev, cur, brush, strokeW, nullptr);
        prev = cur;
    }
}

void DrawFlatMicIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float s) {
    // Crisp flat vector microphone icon (capsule + cradle arc + stand).
    D2D1_ROUNDED_RECT cap = D2D1::RoundedRect(
        D2D1::RectF(cx - 2.3f * s, cy - 5.2f * s, cx + 2.3f * s, cy + 0.8f * s),
        2.3f * s, 2.3f * s);
    rt->FillRoundedRectangle(cap, brush);
    // Cradle lines (U shape approximated cleanly with 3 short crisp strokes)
    float w = 4.4f * s;
    float topY = cy - 1.4f * s;
    float botY = cy + 2.8f * s;
    rt->DrawLine(D2D1::Point2F(cx - w, topY), D2D1::Point2F(cx - w, cy + 0.9f * s), brush, 1.3f * s);
    rt->DrawLine(D2D1::Point2F(cx + w, topY), D2D1::Point2F(cx + w, cy + 0.9f * s), brush, 1.3f * s);
    rt->DrawLine(D2D1::Point2F(cx - w, cy + 0.9f * s), D2D1::Point2F(cx - w * 0.55f, botY), brush, 1.3f * s);
    rt->DrawLine(D2D1::Point2F(cx + w, cy + 0.9f * s), D2D1::Point2F(cx + w * 0.55f, botY), brush, 1.3f * s);
    rt->DrawLine(D2D1::Point2F(cx - w * 0.55f, botY), D2D1::Point2F(cx + w * 0.55f, botY), brush, 1.3f * s);
    // Stem + foot
    rt->DrawLine(D2D1::Point2F(cx, botY), D2D1::Point2F(cx, cy + 5.1f * s), brush, 1.3f * s);
    rt->DrawLine(D2D1::Point2F(cx - 2.6f * s, cy + 5.1f * s), D2D1::Point2F(cx + 2.6f * s, cy + 5.1f * s), brush, 1.3f * s);
}

void DrawNcsVisualizerBall(
    ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush,
    float cx, float cy, const D2D1_COLOR_F& accent, const D2D1_COLOR_F& coreBg, float alpha) {
    constexpr float kTwoPi = 6.283185307f;
    const float talk = g_voiceActivity;
    const float baseCoreR = 13.6f + g_ncsBassPulse * 2.8f + 0.55f * std::sin(g_pulsePhase * 2.6f) * (1.0f - talk);
    const float barStartR = baseCoreR + 2.0f;
    const float maxSpike = 13.8f;
    const float maxRingR = 33.5f;

    // 1. Subtle flat radial micro-particles drifting outward from the ring on speech peaks.
    for (int i = 0; i < kNcsParticles; ++i) {
        const auto& pt = g_ncsParticles[i];
        if (pt.life <= 0.01f) continue;
        float px = cx + std::cos(pt.angle) * pt.radius;
        float py = cy + std::sin(pt.angle) * pt.radius;
        float pa = pt.life * (0.50f + 0.50f * talk) * alpha;
        brush->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, pa));
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), pt.size * pt.life, pt.size * pt.life), brush);
    }

    // 2. Thin expanding hollow shockwave ring on strong voice transients.
    if (g_rippleProgress < 1.0f) {
        float rr = barStartR + 3.0f + EaseOutCubic(g_rippleProgress) * 16.5f;
        float ra = (1.0f - g_rippleProgress) * 0.62f * alpha;
        brush->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, ra));
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rr, rr), brush, 1.3f);
    }

    // 3. Iconic NCS trailing outer liquid polygon ring (slower release envelope than the radial bars!).
    if (g_d2dFactory) {
        ID2D1PathGeometry* geom = nullptr;
        if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&geom)) && geom) {
            ID2D1GeometrySink* sink = nullptr;
            if (SUCCEEDED(geom->Open(&sink)) && sink) {
                for (int i = 0; i < kNcsBars; ++i) {
                    float ang = g_ncsAngleRad + (static_cast<float>(i) / kNcsBars) * kTwoPi;
                    float rad = std::min(maxRingR, barStartR + 2.0f + g_ncsRing[i] * (maxSpike + 1.6f));
                    D2D1_POINT_2F p = D2D1::Point2F(cx + std::cos(ang) * rad, cy + std::sin(ang) * rad);
                    if (i == 0) sink->BeginFigure(p, D2D1_FIGURE_BEGIN_HOLLOW);
                    else sink->AddLine(p);
                }
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                sink->Release();

                float ringA = (0.38f + 0.46f * talk) * alpha;
                brush->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, ringA));
                rt->DrawGeometry(geom, brush, 1.25f);
            }
            geom->Release();
        }
    }

    // 4. 24 mirrored radial NCS spectrum bars rotating smoothly around the core ball.
    for (int i = 0; i < kNcsBars; ++i) {
        float val = g_ncsBars[i];
        float ang = g_ncsAngleRad + (static_cast<float>(i) / kNcsBars) * kTwoPi;
        float ca = std::cos(ang);
        float sa = std::sin(ang);
        float spike = std::max(2.6f, val * maxSpike);
        float r0 = barStartR;
        float r1 = std::min(maxRingR - 0.8f, barStartR + spike);
        D2D1_POINT_2F p0 = D2D1::Point2F(cx + ca * r0, cy + sa * r0);
        D2D1_POINT_2F p1 = D2D1::Point2F(cx + ca * r1, cy + sa * r1);

        float barA = (0.64f + 0.36f * std::clamp(talk * 0.6f + val * 0.7f, 0.0f, 1.0f)) * alpha;
        float barW = 2.05f + val * 0.72f;
        float hot = std::clamp((val - 0.52f) * 1.15f, 0.0f, 0.48f) * talk;
        brush->SetColor(D2D1::ColorF(
            accent.r + (1.0f - accent.r) * hot,
            accent.g + (0.90f - accent.g) * hot,
            accent.b + (0.92f - accent.b) * hot,
            barA));
        rt->DrawLine(p0, p1, brush, barW, nullptr);
    }

    // 5. Core circular NCS ball (pitch-black center disc + crisp pulsing #FF2F4D ring + center dot).
    D2D1_ELLIPSE coreEll = D2D1::Ellipse(D2D1::Point2F(cx, cy), baseCoreR, baseCoreR);
    brush->SetColor(D2D1::ColorF(coreBg.r, coreBg.g, coreBg.b, 1.0f * alpha));
    rt->FillEllipse(coreEll, brush);
    brush->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, (0.84f + 0.16f * talk) * alpha));
    rt->DrawEllipse(coreEll, brush, 1.65f + 0.85f * g_ncsBassPulse);

    // Subtle inner pulsing dot representing the active mic center.
    float dotR = 3.8f + g_ncsBassPulse * 2.1f + 0.45f * std::sin(g_pulsePhase * 3.0f) * (1.0f - talk);
    brush->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, (0.88f + 0.12f * talk) * alpha));
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), dotR, dotR), brush);
}

void DrawTextLinesIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float left, float cy) {
    rt->DrawLine(D2D1::Point2F(left, cy - 3.0f), D2D1::Point2F(left + 8.5f, cy - 3.0f), brush, 1.2f);
    rt->DrawLine(D2D1::Point2F(left, cy), D2D1::Point2F(left + 7.0f, cy), brush, 1.2f);
    rt->DrawLine(D2D1::Point2F(left, cy + 3.0f), D2D1::Point2F(left + 5.0f, cy + 3.0f), brush, 1.2f);
}

void DrawChevron(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, bool up) {
    float dy = up ? -1.8f : 1.8f;
    rt->DrawLine(D2D1::Point2F(cx - 2.6f, cy - dy * 0.5f), D2D1::Point2F(cx, cy + dy), brush, 1.25f);
    rt->DrawLine(D2D1::Point2F(cx, cy + dy), D2D1::Point2F(cx + 2.6f, cy - dy * 0.5f), brush, 1.25f);
}

void RenderOverlay() {
    HWND hwnd = g_hwnd.load();
    if (!hwnd || !InitD2DResources()) return;

    Settings s = GetSettingsSnapshot();
    RECT work = {}, mon = {};
    float dpi = 1.0f;
    GetTargetMonitorRect(s, work, mon, dpi);
    float totalScale = dpi * (static_cast<float>(s.scale) / 100.0f);
    g_dpiScale = totalScale;

    // Fixed canvas allocation (reallocated only when DPI or user scale changes -> zero stutter!).
    int pxW = std::max(8, static_cast<int>(std::ceil(kCanvasLogW * totalScale)));
    int pxH = std::max(8, static_cast<int>(std::ceil(kCanvasLogH * totalScale)));
    if (!EnsureDibSize(pxW, pxH)) return;

    const bool isBottom = (s.position == OverlayPos::BottomCenter || s.position == OverlayPos::BottomRight);
    const bool isRight = (s.position == OverlayPos::BottomRight || s.position == OverlayPos::TopRight);
    int edgeOff = static_cast<int>(s.offsetY * dpi);
    int baseWinY = 0;
    switch (s.position) {
        case OverlayPos::BottomCenter:
            g_winX = (work.left + work.right - pxW) / 2;
            baseWinY = work.bottom - pxH - edgeOff + static_cast<int>(kEdgePadLog * totalScale);
            break;
        case OverlayPos::TopCenter:
            g_winX = (work.left + work.right - pxW) / 2;
            baseWinY = work.top + edgeOff - static_cast<int>(kEdgePadLog * totalScale);
            break;
        case OverlayPos::BottomRight:
            g_winX = work.right - pxW - static_cast<int>(16 * dpi) + static_cast<int>(kEdgePadLog * totalScale);
            baseWinY = work.bottom - pxH - edgeOff + static_cast<int>(kEdgePadLog * totalScale);
            break;
        case OverlayPos::TopRight:
            g_winX = work.right - pxW - static_cast<int>(16 * dpi) + static_cast<int>(kEdgePadLog * totalScale);
            baseWinY = work.top + edgeOff - static_cast<int>(kEdgePadLog * totalScale);
            break;
    }

    // Fluid off-screen rise/drop + stylish rotation twist + circle-to-pill bloom!
    float t = std::clamp(g_visProgress, 0.0f, 1.0f);
    bool appearing = (g_targetVisible >= 0.5f);

    float outerAlpha = 1.0f;
    float widthEase = 1.0f;
    float contentAlpha = 1.0f;
    float rotDeg = 0.0f;
    float scalePop = 1.0f;
    float travelFrac = 0.0f; // 0 = resting on screen, 1 = fully off-screen past monitor edge

    if (appearing) {
        outerAlpha = SmoothStep(0.0f, 0.22f, t);
        widthEase = EaseOutExpo(t);
        contentAlpha = SmoothStep(0.28f, 0.76f, t);
        travelFrac = 1.0f - EaseOutBack(t, 1.35f);
        scalePop = 0.78f + 0.22f * EaseOutBack(t, 1.05f);
        // Stylish damped twist: starts at -11.5 deg, swings subtly past 0, locks crisp level.
        rotDeg = -11.5f * std::exp(-5.0f * t) * std::cos(6.2f * t);
    } else {
        float p = 1.0f - t; // 0 = on screen -> 1 = off screen
        outerAlpha = 1.0f - SmoothStep(0.74f, 1.0f, p);
        widthEase = 1.0f - EaseInOutCubic(std::clamp(p * 1.15f, 0.0f, 1.0f)) * 0.45f;
        contentAlpha = 1.0f - SmoothStep(0.0f, 0.48f, p);
        travelFrac = EaseInBack(p, 1.15f);
        scalePop = 1.0f - 0.16f * EaseInCubic(p);
        // Gracefully tilts outward as it drops off the edge of the screen.
        rotDeg = 10.5f * EaseInCubic(p);
    }

    // Center resting position inside our fixed canvas.
    float baseCy = isBottom ? (kCanvasLogH - kEdgePadLog - g_currentHeight * 0.5f)
                            : (kEdgePadLog + g_currentHeight * 0.5f);
    float basePillTopScreenPx = static_cast<float>(baseWinY) + (baseCy - g_currentHeight * 0.5f) * totalScale;
    float basePillBotScreenPx = static_cast<float>(baseWinY) + (baseCy + g_currentHeight * 0.5f) * totalScale;
    float offScreenDistPx = isBottom
        ? std::max(120.0f * totalScale, static_cast<float>(mon.bottom) - basePillTopScreenPx + 36.0f * totalScale)
        : std::max(120.0f * totalScale, basePillBotScreenPx - static_cast<float>(mon.top) + 36.0f * totalScale);

    // Move the actual OS window vertically so Windows clips cleanly at the monitor edge (zero canvas clipping!).
    // Add temporary drag offset (reset every time the overlay re-opens).
    int winOffsetY = static_cast<int>(std::round(travelFrac * offScreenDistPx));
    g_winX += g_dragOffX;
    g_winY = (isBottom ? (baseWinY + winOffsetY) : (baseWinY - winOffsetY)) + g_dragOffY;

    EnginePhase drawPhase = g_renderPhase;
    // Rounded-square corner radius (24px) for Listening card, stadium pill for status toasts!
    float pillH = g_currentHeight * scalePop;
    float pillW = (drawPhase == EnginePhase::Listening)
        ? (g_currentWidth * scalePop)
        : ((g_currentHeight + (g_currentWidth - g_currentHeight) * widthEase) * scalePop);
    float radius = (drawPhase == EnginePhase::Listening) ? (24.0f * scalePop) : (pillH * 0.5f);

    float cy = baseCy;
    float cx = isRight ? (kCanvasLogW - kEdgePadLog - pillW * 0.5f) : (kCanvasLogW * 0.5f);
    float left = cx - pillW * 0.5f;
    float right = cx + pillW * 0.5f;
    float top = cy - pillH * 0.5f;
    float bottom = cy + pillH * 0.5f;

    g_pillRectLog = D2D1::RectF(left, top, right, bottom);
    g_micChipVisible = false;
    g_closeBtnVisible = false;
    g_wordsBtnVisible = false;
    g_micChipRectLog = D2D1::RectF(0, 0, 0, 0);
    g_closeBtnRectLog = D2D1::RectF(0, 0, 0, 0);
    g_wordsBtnRectLog = D2D1::RectF(0, 0, 0, 0);
    g_dropdownRectLog = D2D1::RectF(0, 0, 0, 0);
    g_dropdownItemRectsLog.clear();

    RECT bindRc = {0, 0, pxW, pxH};
    g_dcTarget->BindDC(g_memDC, &bindRc);
    g_dcTarget->BeginDraw();
    g_dcTarget->Clear(D2D1::ColorF(0, 0, 0, 0));
    D2D1::Matrix3x2F xform =
        D2D1::Matrix3x2F::Rotation(rotDeg, D2D1::Point2F(cx, cy)) *
        D2D1::Matrix3x2F::Scale(totalScale, totalScale);
    g_dcTarget->SetTransform(xform);

    D2D1_COLOR_F accent = ColorFromRef(s.accentRgb, outerAlpha);
    D2D1_COLOR_F liveAccent = accent;
    if (drawPhase == EnginePhase::Error) {
        // Keep errors clearly distinct (amber-orange) from the crimson #FF2F4D listening theme.
        liveAccent = D2D1::ColorF(1.0f, 0.62f, 0.18f, outerAlpha);
    } else if (drawPhase == EnginePhase::Downloading || drawPhase == EnginePhase::Loading || drawPhase == EnginePhase::Starting) {
        liveAccent = accent;
    }

    // Flat accent-infused theme palette so #FF2F4D reads unmistakably while staying ultra-clean & flat.
    D2D1_COLOR_F bgCol, borderCol, textCol, subTextCol, hoverCol, surfaceAltCol;
    if (s.theme == OverlayTheme::Light) {
        bgCol = D2D1::ColorF(
            0.97f + (liveAccent.r - 0.97f) * 0.05f,
            0.97f + (liveAccent.g - 0.97f) * 0.04f,
            0.98f + (liveAccent.b - 0.98f) * 0.04f,
            0.98f * outerAlpha);
        borderCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.30f * outerAlpha);
        textCol = D2D1::ColorF(0.10f, 0.08f, 0.10f, 0.96f * outerAlpha * contentAlpha);
        subTextCol = D2D1::ColorF(0.38f, 0.30f, 0.34f, 0.90f * outerAlpha * contentAlpha);
        hoverCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.16f * outerAlpha);
        surfaceAltCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.10f * outerAlpha * contentAlpha);
    } else if (s.theme == OverlayTheme::Slate) {
        bgCol = D2D1::ColorF(
            0.10f + liveAccent.r * 0.075f,
            0.105f + liveAccent.g * 0.035f,
            0.125f + liveAccent.b * 0.045f,
            0.97f * outerAlpha);
        borderCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.34f * outerAlpha);
        textCol = D2D1::ColorF(0.98f, 0.96f, 0.97f, 0.98f * outerAlpha * contentAlpha);
        subTextCol = D2D1::ColorF(0.82f, 0.72f, 0.76f, 0.92f * outerAlpha * contentAlpha);
        hoverCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.22f * outerAlpha);
        surfaceAltCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.13f * outerAlpha * contentAlpha);
    } else {
        // Pure pitch-black background as requested, with vivid #FF2F4D borders & accents.
        bgCol = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.99f * outerAlpha);
        borderCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.42f * outerAlpha);
        textCol = D2D1::ColorF(1.0f, 0.98f, 0.98f, 0.99f * outerAlpha * contentAlpha);
        subTextCol = D2D1::ColorF(0.76f, 0.66f, 0.70f, 0.90f * outerAlpha * contentAlpha);
        hoverCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.24f * outerAlpha);
        surfaceAltCol = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.14f * outerAlpha * contentAlpha);
    }

    ID2D1SolidColorBrush* brush = nullptr;
    g_dcTarget->CreateSolidColorBrush(bgCol, &brush);
    if (brush) {
        // 1. Flat pitch-black rounded card background (NO drop shadow, NO blurry halo).
        D2D1_ROUNDED_RECT pill = D2D1::RoundedRect(D2D1::RectF(left, top, right, bottom), radius, radius);
        brush->SetColor(bgCol);
        g_dcTarget->FillRoundedRectangle(pill, brush);

        // 1b. NCS-style 4-way directional FFT-reactive waves + 360° undulating ripple rings (clipped inside card!).
        if (drawPhase == EnginePhase::Listening && g_d2dFactory && outerAlpha > 0.05f) {
            ID2D1RoundedRectangleGeometry* clipGeo = nullptr;
            if (SUCCEEDED(g_d2dFactory->CreateRoundedRectangleGeometry(pill, &clipGeo)) && clipGeo) {
                g_dcTarget->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clipGeo), nullptr);

                constexpr float kPi = 3.1415926535f;
                constexpr float kTwoPi = 6.283185307f;
                const float talk = g_voiceActivity;
                const float waveCy = cy - 1.0f;
                const float halfW = (right - left) * 0.5f;
                const float halfH = (bottom - top) * 0.5f;
                const float maxRippleR = std::max(halfW, halfH) * 1.18f;

                // Helper: smooth interpolated FFT band lookup for distance fraction u in [0, 1].
                auto sampleBand = [](float u) -> float {
                    float pos = std::clamp(u, 0.0f, 1.0f) * static_cast<float>(kNumFftBands - 1);
                    int i0 = static_cast<int>(pos);
                    int i1 = std::min(kNumFftBands - 1, i0 + 1);
                    float f = pos - static_cast<float>(i0);
                    return g_ncsBars[i0] * (1.0f - f) + g_ncsBars[i1] * f;
                };

                // (i) 3 expanding 360° soundwave ripple rings (undulating organically when sound hits!).
                constexpr int kRingSegs = 36;
                float rippleRate = 0.28f + talk * 0.34f;
                for (int ri = 0; ri < 3; ++ri) {
                    float u = std::fmod(g_pulsePhase * rippleRate + ri * 0.3333f, 1.0f);
                    float baseR = 14.0f + u * maxRippleR;
                    float bell = std::sin(u * kPi);
                    float ra = bell * (0.06f + 0.16f * talk) * outerAlpha;
                    if (ra <= 0.004f) continue;

                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, ra));
                    float wobbleAmp = (0.4f + 3.2f * talk * (0.5f + 0.5f * g_ncsBassPulse)) * bell;
                    D2D1_POINT_2F firstPt = {}, prevPt = {};
                    for (int si = 0; si < kRingSegs; ++si) {
                        float ang = (static_cast<float>(si) / static_cast<float>(kRingSegs)) * kTwoPi;
                        float bandMod = sampleBand(std::fabs(std::sin(ang * 2.0f)));
                        float r = baseR + std::sin(ang * 6.0f + g_pulsePhase * 4.2f - ri * 1.4f) * wobbleAmp * (0.45f + 0.85f * bandMod);
                        D2D1_POINT_2F pt = D2D1::Point2F(cx + std::cos(ang) * r, waveCy + std::sin(ang) * r);
                        if (si == 0) firstPt = pt;
                        else g_dcTarget->DrawLine(prevPt, pt, brush, 0.95f + 0.4f * talk);
                        prevPt = pt;
                    }
                    g_dcTarget->DrawLine(prevPt, firstPt, brush, 0.95f + 0.4f * talk);
                }

                // (ii) Horizontal mirrored audio waves shooting outward Left <- Center -> Right!
                constexpr int kDirSteps = 22;
                for (int layer = 0; layer < 2; ++layer) {
                    float layerScale = (layer == 0) ? 1.0f : -0.68f;
                    float la = (layer == 0 ? (0.045f + 0.30f * talk) : (0.03f + 0.19f * talk)) * outerAlpha;
                    float sw = (layer == 0 ? (0.95f + 0.45f * talk) : 0.85f);
                    float speed = (layer == 0) ? 7.8f : 5.6f;
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, la));
                    for (int side = -1; side <= 1; side += 2) {
                        D2D1_POINT_2F prev = {};
                        for (int si = 0; si <= kDirSteps; ++si) {
                            float u = static_cast<float>(si) / static_cast<float>(kDirSteps); // 0 = center -> 1 = edge
                            float dist = u * halfW;
                            float x = cx + static_cast<float>(side) * dist;
                            // Fade smoothly near center core and card edge so wave emerges organically.
                            float env = std::sin(u * kPi);
                            float band = sampleBand(u);
                            float amp = (1.6f + talk * (6.5f + 13.5f * band)) * env * layerScale;
                            float travel = std::sin(u * 13.5f - g_pulsePhase * speed + layer * 1.1f);
                            float y = waveCy + travel * amp;
                            D2D1_POINT_2F pt = D2D1::Point2F(x, y);
                            if (si > 0) g_dcTarget->DrawLine(prev, pt, brush, sw);
                            prev = pt;
                        }
                    }
                }

                // (iii) Vertical mirrored audio waves shooting outward Top ^ Center v Bottom!
                for (int layer = 0; layer < 2; ++layer) {
                    float layerScale = (layer == 0) ? 1.0f : -0.68f;
                    float la = (layer == 0 ? (0.038f + 0.24f * talk) : (0.025f + 0.15f * talk)) * outerAlpha;
                    float sw = (layer == 0 ? (0.90f + 0.40f * talk) : 0.80f);
                    float speed = (layer == 0) ? 7.2f : 5.2f;
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, la));
                    for (int side = -1; side <= 1; side += 2) {
                        D2D1_POINT_2F prev = {};
                        for (int si = 0; si <= kDirSteps; ++si) {
                            float u = static_cast<float>(si) / static_cast<float>(kDirSteps); // 0 = center -> 1 = edge
                            float dist = u * halfH;
                            float y = waveCy + static_cast<float>(side) * dist;
                            float env = std::sin(u * kPi);
                            float band = sampleBand(u);
                            float amp = (1.3f + talk * (5.5f + 11.5f * band)) * env * layerScale;
                            float travel = std::sin(u * 13.5f - g_pulsePhase * speed + 0.8f + layer * 1.1f);
                            float x = cx + travel * amp;
                            D2D1_POINT_2F pt = D2D1::Point2F(x, y);
                            if (si > 0) g_dcTarget->DrawLine(prev, pt, brush, sw);
                            prev = pt;
                        }
                    }
                }

                g_dcTarget->PopLayer();
                clipGeo->Release();
            }
        }

        // 2. Vivid accent border (crisp tinted hairline when idle -> bold vivid accent when talking).
        if (drawPhase == EnginePhase::Listening) {
            float talkMix = g_voiceActivity;
            D2D1_COLOR_F bCol = D2D1::ColorF(
                liveAccent.r, liveAccent.g, liveAccent.b,
                (0.36f + 0.56f * talkMix) * outerAlpha);
            brush->SetColor(bCol);
            g_dcTarget->DrawRoundedRectangle(pill, brush, 1.15f + 0.45f * talkMix);

            // When silent/idle, glide a bright crisp #FF2F4D comet smoothly AROUND the pill perimeter!
            float idleWeight = 1.0f - talkMix * 0.80f;
            if (idleWeight > 0.02f) {
                DrawPerimeterSweep(
                    g_dcTarget, brush, left, top, right, bottom, radius,
                    g_orbitPhase, 0.28f, liveAccent, 0.98f * idleWeight * outerAlpha, 2.0f);
                DrawPerimeterSweep(
                    g_dcTarget, brush, left, top, right, bottom, radius,
                    g_orbitPhase + 0.5f, 0.16f, liveAccent, 0.46f * idleWeight * outerAlpha, 1.45f);
            }
        } else if (drawPhase == EnginePhase::Loading || drawPhase == EnginePhase::Starting || drawPhase == EnginePhase::Stopping) {
            brush->SetColor(borderCol);
            g_dcTarget->DrawRoundedRectangle(pill, brush, 1.1f);
            DrawPerimeterSweep(
                g_dcTarget, brush, left, top, right, bottom, radius,
                g_orbitPhase * 1.45f, 0.22f, liveAccent, 0.90f * outerAlpha, 1.7f);
        } else if (drawPhase == EnginePhase::Error) {
            brush->SetColor(D2D1::ColorF(1.0f, 0.62f, 0.18f, 0.78f * outerAlpha));
            g_dcTarget->DrawRoundedRectangle(pill, brush, 1.25f);
        } else {
            brush->SetColor(borderCol);
            g_dcTarget->DrawRoundedRectangle(pill, brush, 1.15f);
        }

        // 3. Inner content.
        if (contentAlpha > 0.01f) {
            D2D1_COLOR_F accentC = D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, outerAlpha * contentAlpha);
            float iAlpha = outerAlpha * contentAlpha;

            if (drawPhase == EnginePhase::Listening) {
                // --- PART 1: Compact pitch-black square with BIG centered NCS circular ball ---
                D2D1_COLOR_F coreBg = (s.theme == OverlayTheme::Light)
                    ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)
                    : D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f);

                // Top-left: small flat mic switcher button (switches mic for THIS session only).
                float chipW = 29.0f;
                float chipH = 19.0f;
                float chipLeft = left + 9.0f;
                float chipRight = chipLeft + chipW;
                float chipTop = top + 8.0f;
                D2D1_RECT_F chipRc = D2D1::RectF(chipLeft, chipTop, chipRight, chipTop + chipH);
                g_micChipRectLog = chipRc;
                g_micChipVisible = (contentAlpha > 0.45f && t > 0.5f);

                D2D1_ROUNDED_RECT chipRr = D2D1::RoundedRect(chipRc, 9.5f, 9.5f);
                if (g_micDropdownOpen) {
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.30f * iAlpha));
                    g_dcTarget->FillRoundedRectangle(chipRr, brush);
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.68f * iAlpha));
                    g_dcTarget->DrawRoundedRectangle(chipRr, brush, 1.0f);
                } else if (g_micChipHovered) {
                    brush->SetColor(hoverCol);
                    g_dcTarget->FillRoundedRectangle(chipRr, brush);
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.44f * iAlpha));
                    g_dcTarget->DrawRoundedRectangle(chipRr, brush, 0.9f);
                } else {
                    brush->SetColor(surfaceAltCol);
                    g_dcTarget->FillRoundedRectangle(chipRr, brush);
                }
                brush->SetColor(g_micDropdownOpen ? accentC : (g_micChipHovered ? textCol : D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.92f * iAlpha)));
                DrawFlatMicIcon(g_dcTarget, brush, chipLeft + 10.5f, chipTop + chipH * 0.5f, 0.72f);
                DrawChevron(g_dcTarget, brush, chipLeft + 21.0f, chipTop + chipH * 0.5f, g_micDropdownOpen);

                // Top-right: crisp flat close (X) button — closes/stops just like pressing the shortcut.
                float cbSize = 19.0f;
                float cbRight = right - 9.0f;
                float cbLeft = cbRight - cbSize;
                float cbTop = top + 8.0f;
                D2D1_RECT_F cbRc = D2D1::RectF(cbLeft, cbTop, cbRight, cbTop + cbSize);
                g_closeBtnRectLog = cbRc;
                g_closeBtnVisible = (contentAlpha > 0.45f && t > 0.5f);

                D2D1_ROUNDED_RECT cbRr = D2D1::RoundedRect(cbRc, cbSize * 0.5f, cbSize * 0.5f);
                if (g_closeBtnHovered) {
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.34f * iAlpha));
                    g_dcTarget->FillRoundedRectangle(cbRr, brush);
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.76f * iAlpha));
                    g_dcTarget->DrawRoundedRectangle(cbRr, brush, 0.95f);
                } else {
                    brush->SetColor(surfaceAltCol);
                    g_dcTarget->FillRoundedRectangle(cbRr, brush);
                }
                float xCx = cbLeft + cbSize * 0.5f;
                float xCy = cbTop + cbSize * 0.5f;
                float xr = 3.2f;
                brush->SetColor(g_closeBtnHovered ? textCol : D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.92f * iAlpha));
                g_dcTarget->DrawLine(D2D1::Point2F(xCx - xr, xCy - xr), D2D1::Point2F(xCx + xr, xCy + xr), brush, 1.35f);
                g_dcTarget->DrawLine(D2D1::Point2F(xCx + xr, xCy - xr), D2D1::Point2F(xCx - xr, xCy + xr), brush, 1.35f);

                // Center HERO: BIG reactive NCS circular ball (centered evenly between top & bottom chips)!
                DrawNcsVisualizerBall(g_dcTarget, brush, cx, cy - 1.0f, liveAccent, coreBg, iAlpha);

                // Bottom-center: compact toggle chip to show/hide PART 2 (horizontal words-only strip!).
                float wbW = 54.0f;
                float wbH = 17.0f;
                float wbLeft = cx - wbW * 0.5f;
                float wbTop = bottom - wbH - 6.0f;
                D2D1_RECT_F wbRc = D2D1::RectF(wbLeft, wbTop, wbLeft + wbW, wbTop + wbH);
                g_wordsBtnRectLog = wbRc;
                g_wordsBtnVisible = (contentAlpha > 0.45f && t > 0.5f);

                D2D1_ROUNDED_RECT wbRr = D2D1::RoundedRect(wbRc, 8.5f, 8.5f);
                if (g_wordsPanelOpen) {
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.28f * iAlpha));
                    g_dcTarget->FillRoundedRectangle(wbRr, brush);
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.65f * iAlpha));
                    g_dcTarget->DrawRoundedRectangle(wbRr, brush, 0.9f);
                } else if (g_wordsBtnHovered) {
                    brush->SetColor(hoverCol);
                    g_dcTarget->FillRoundedRectangle(wbRr, brush);
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.44f * iAlpha));
                    g_dcTarget->DrawRoundedRectangle(wbRr, brush, 0.9f);
                } else {
                    brush->SetColor(surfaceAltCol);
                    g_dcTarget->FillRoundedRectangle(wbRr, brush);
                }
                brush->SetColor(g_wordsPanelOpen ? accentC : (g_wordsBtnHovered ? textCol : D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.88f * iAlpha)));
                DrawTextLinesIcon(g_dcTarget, brush, wbLeft + 11.0f, wbTop + wbH * 0.5f);
                bool chevUp = isBottom ? !g_wordsPanelOpen : g_wordsPanelOpen;
                DrawChevron(g_dcTarget, brush, wbLeft + 38.0f, wbTop + wbH * 0.5f, chevUp);
            } else if (drawPhase == EnginePhase::Downloading) {
                float innerL = left + 18.0f;
                float innerR = right - 18.0f;
                std::wstring baseLbl = FormatDownloadDisplayLabel(g_downloadLabel, s.modelId);
                wchar_t txt[128] = {};
                if (baseLbl.find(L"Extracting") != std::wstring::npos) {
                    swprintf_s(txt, L"%s…", baseLbl.c_str());
                } else {
                    swprintf_s(txt, L"%s…  %d%%", baseLbl.c_str(), g_downloadPct);
                }
                brush->SetColor(textCol);
                if (g_fontSmall) {
                    g_dcTarget->DrawText(txt, static_cast<UINT32>(wcslen(txt)), g_fontSmall,
                                         D2D1::RectF(innerL, top + 6.0f, innerR, cy + 2.0f), brush,
                                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                float barY = bottom - 12.0f;
                float barH = 3.5f;
                D2D1_ROUNDED_RECT track = D2D1::RoundedRect(D2D1::RectF(innerL, barY, innerR, barY + barH), 2.0f, 2.0f);
                brush->SetColor(surfaceAltCol);
                g_dcTarget->FillRoundedRectangle(track, brush);

                float frac = std::clamp(g_downloadPct / 100.0f, 0.04f, 1.0f);
                D2D1_ROUNDED_RECT fill = D2D1::RoundedRect(
                    D2D1::RectF(innerL, barY, innerL + (innerR - innerL) * frac, barY + barH), 2.0f, 2.0f);
                brush->SetColor(accentC);
                g_dcTarget->FillRoundedRectangle(fill, brush);
            } else if (drawPhase == EnginePhase::Loading || drawPhase == EnginePhase::Starting || drawPhase == EnginePhase::Stopping) {
                float spCx = left + 23.0f;
                float spR = 6.2f;
                for (int i = 0; i < 6; ++i) {
                    float ang = g_spinnerPhase + i * (6.2831853f / 6.0f);
                    float a = (0.18f + 0.82f * (static_cast<float>(i) / 5.0f)) * iAlpha;
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, a));
                    g_dcTarget->FillEllipse(
                        D2D1::Ellipse(D2D1::Point2F(spCx + std::cos(ang) * spR, cy + std::sin(ang) * spR), 1.65f, 1.65f),
                        brush);
                }
                std::wstring label = (drawPhase == EnginePhase::Stopping) ? L"Finishing…" :
                                     (drawPhase == EnginePhase::Starting) ? L"Starting…" :
                                     L"Loading model…";
                brush->SetColor(textCol);
                if (g_fontMain) {
                    g_dcTarget->DrawText(label.c_str(), static_cast<UINT32>(label.size()), g_fontMain,
                                         D2D1::RectF(left + 39.0f, top, right - 14.0f, bottom), brush,
                                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            } else if (drawPhase == EnginePhase::Error) {
                float dotCx = left + 20.0f;
                brush->SetColor(accentC);
                g_dcTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotCx, cy), 4.0f, 4.0f), brush);
                brush->SetColor(textCol);
                if (g_fontSmall) {
                    g_dcTarget->DrawText(g_errorText.c_str(), static_cast<UINT32>(g_errorText.size()), g_fontSmall,
                                         D2D1::RectF(left + 34.0f, top, right - 14.0f, bottom), brush,
                                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            } else {
                float dotCx = left + 20.0f;
                brush->SetColor(accentC);
                g_dcTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotCx, cy), 4.0f, 4.0f), brush);
                std::wstring label = L"Ready · " + s.shortcut.display;
                brush->SetColor(textCol);
                if (g_fontMain) {
                    g_dcTarget->DrawText(label.c_str(), static_cast<UINT32>(label.size()), g_fontMain,
                                         D2D1::RectF(left + 34.0f, top, right - 14.0f, bottom), brush,
                                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            }
        }

        // 4. --- PART 2: Horizontal WORDS-ONLY strip (toggled via dropdown chip on main square) ---
        if (g_wordsPanelProgress > 0.01f && drawPhase == EnginePhase::Listening) {
            g_dcTarget->SetTransform(D2D1::Matrix3x2F::Scale(totalScale, totalScale));
            float wp = EaseOutCubic(std::clamp(g_wordsPanelProgress, 0.0f, 1.0f));
            float wpAlpha = outerAlpha * wp;
            float wH = 38.0f;
            float wW = g_wordsStripWidth;
            float wGap = 10.0f;
            float wSlide = (1.0f - wp) * 8.0f;
            float wCx = isRight ? (right - wW * 0.5f) : cx;
            float wLeft = std::max(8.0f, std::min(kCanvasLogW - 8.0f - wW, wCx - wW * 0.5f));
            float wTop = isBottom ? (top - wGap - wH + wSlide) : (bottom + wGap - wSlide);
            D2D1_ROUNDED_RECT wRr = D2D1::RoundedRect(D2D1::RectF(wLeft, wTop, wLeft + wW, wTop + wH), wH * 0.5f, wH * 0.5f);

            D2D1_COLOR_F wBg = bgCol;
            wBg.a = (s.theme == OverlayTheme::Light ? 0.98f : 0.99f) * wpAlpha;
            brush->SetColor(wBg);
            g_dcTarget->FillRoundedRectangle(wRr, brush);

            D2D1_COLOR_F wBd = liveAccent;
            wBd.a = (0.42f + 0.44f * g_voiceActivity) * wpAlpha;
            brush->SetColor(wBd);
            g_dcTarget->DrawRoundedRectangle(wRr, brush, 1.15f);

            if (g_fontMain) {
                std::wstring wordsText = g_previewText.empty() ? L"Listening…" : TailClipText(g_previewText, 50);
                D2D1_COLOR_F wTc = g_previewText.empty()
                    ? D2D1::ColorF(subTextCol.r, subTextCol.g, subTextCol.b, 0.85f * wpAlpha)
                    : D2D1::ColorF(textCol.r, textCol.g, textCol.b, wpAlpha);
                brush->SetColor(wTc);
                g_dcTarget->DrawText(wordsText.c_str(), static_cast<UINT32>(wordsText.size()), g_fontMain,
                                     D2D1::RectF(wLeft + 18.0f, wTop, wLeft + wW - 18.0f, wTop + wH),
                                     brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }

        // 5. Compact flat per-session input device popup menu (sits cleanly beside the square — zero overlap!).
        if (g_micDropdownProgress > 0.01f && drawPhase == EnginePhase::Listening) {
            g_dcTarget->SetTransform(D2D1::Matrix3x2F::Scale(totalScale, totalScale));
            float dm = EaseOutCubic(std::clamp(g_micDropdownProgress, 0.0f, 1.0f));
            float dmAlpha = outerAlpha * dm;
            size_t totalRows = 1 + std::min<size_t>(g_inputDevices.size(), 6);
            float rowH = 24.0f;
            float padV = 5.0f;
            float menuW = 190.0f;
            float menuH = static_cast<float>(totalRows) * rowH + padV * 2.0f;
            float menuGap = 10.0f;
            float menuSlide = (1.0f - dm) * 6.0f;

            // Open beside the top-left mic button (left side of square; right fallback if near edge).
            float mLeft = left - menuGap - menuW + menuSlide;
            if (mLeft < 6.0f) mLeft = right + menuGap - menuSlide;
            if (mLeft + menuW > kCanvasLogW - 6.0f) mLeft = kCanvasLogW - 6.0f - menuW;
            float mRight = mLeft + menuW;
            float mTop = std::clamp(top + (pillH - menuH) * 0.5f, 8.0f, kCanvasLogH - 8.0f - menuH);
            float mBottom = mTop + menuH;

            D2D1_RECT_F mRc = D2D1::RectF(mLeft, mTop, mRight, mBottom);
            g_dropdownRectLog = mRc;
            D2D1_ROUNDED_RECT mRr = D2D1::RoundedRect(mRc, 12.0f, 12.0f);

            D2D1_COLOR_F mBg = bgCol;
            mBg.a = (s.theme == OverlayTheme::Light ? 0.98f : 0.99f) * dmAlpha;
            brush->SetColor(mBg);
            g_dcTarget->FillRoundedRectangle(mRr, brush);

            D2D1_COLOR_F mBd = liveAccent;
            mBd.a = (s.theme == OverlayTheme::Light ? 0.36f : 0.44f) * dmAlpha;
            brush->SetColor(mBd);
            g_dcTarget->DrawRoundedRectangle(mRr, brush, 1.1f);

            int curIdx = g_activeMicIndex;
            g_dropdownItemRectsLog.resize(totalRows);
            for (size_t i = 0; i < totalRows; ++i) {
                float rTop = mTop + padV + static_cast<float>(i) * rowH;
                D2D1_RECT_F rRc = D2D1::RectF(mLeft + 5.0f, rTop, mRight - 5.0f, rTop + rowH);
                g_dropdownItemRectsLog[i] = rRc;

                int devIdx = (i == 0) ? -1 : static_cast<int>(i - 1);
                bool isSelected = (curIdx == devIdx);
                bool isHovered = (g_dropdownHoveredItem == static_cast<int>(i));

                if (isHovered || isSelected) {
                    D2D1_ROUNDED_RECT hRr = D2D1::RoundedRect(rRc, 7.0f, 7.0f);
                    if (isSelected && isHovered) {
                        brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.28f * dmAlpha));
                        g_dcTarget->FillRoundedRectangle(hRr, brush);
                    } else if (isHovered) {
                        D2D1_COLOR_F hc = hoverCol;
                        hc.a *= dmAlpha;
                        brush->SetColor(hc);
                        g_dcTarget->FillRoundedRectangle(hRr, brush);
                    } else {
                        brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, 0.18f * dmAlpha));
                        g_dcTarget->FillRoundedRectangle(hRr, brush);
                    }
                }

                // Active indicator dot.
                if (isSelected) {
                    brush->SetColor(D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, dmAlpha));
                    g_dcTarget->FillEllipse(
                        D2D1::Ellipse(D2D1::Point2F(rRc.left + 11.0f, (rRc.top + rRc.bottom) * 0.5f), 2.8f, 2.8f),
                        brush);
                }

                std::wstring itemLabel = (i == 0) ? L"System Default" : CleanMicName(g_inputDevices[i - 1]);
                D2D1_COLOR_F tc = isSelected ? D2D1::ColorF(liveAccent.r, liveAccent.g, liveAccent.b, dmAlpha)
                                             : D2D1::ColorF(textCol.r, textCol.g, textCol.b, 0.94f * dmAlpha);
                brush->SetColor(tc);
                if (g_fontSmall) {
                    g_dcTarget->DrawText(itemLabel.c_str(), static_cast<UINT32>(itemLabel.size()), g_fontSmall,
                                         D2D1::RectF(rRc.left + 21.0f, rRc.top, rRc.right - 8.0f, rRc.bottom),
                                         brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            }
        }

        brush->Release();
    }

    HRESULT hr = g_dcTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        ReleaseD2DResources();
        return;
    }

    POINT ptDst = {g_winX, g_winY};
    SIZE szWnd = {pxW, pxH};
    POINT ptSrc = {0, 0};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, nullptr, &ptDst, &szWnd, g_memDC, &ptSrc, 0, &bf, ULW_ALPHA);
}

void ShowOverlay(bool visible) {
    HWND hwnd = g_hwnd.load();
    if (!hwnd) return;
    if (visible) {
        g_renderPhase = g_phase;
    }
    g_targetVisible = visible ? 1.0f : 0.0f;
    if (!visible) {
        g_micDropdownOpen = false;
        g_micDropdownOpenAtomic.store(false);
        g_micChipHovered = false;
        g_closeBtnHovered = false;
        g_wordsBtnHovered = false;
        g_dropdownHoveredItem = -1;
    }
    if (visible && !IsWindowVisible(hwnd)) {
        // Always reset dragged position back to the default anchor every time the UI opens again.
        g_dragOffX = 0;
        g_dragOffY = 0;
        g_isDragging = false;
        // Snap initial geometry to the target phase so the first frame starts cleanly off-screen.
        Settings s = GetSettingsSnapshot();
        ComputeDesiredPillSize(s, g_renderPhase, g_currentWidth, g_currentHeight);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
    StartAnimTimer();
}

void ShowToast(DWORD durationMs) {
    HWND hwnd = g_hwnd.load();
    if (!hwnd) return;
    g_overlayToastActive = true;
    ShowOverlay(true);
    KillTimer(hwnd, kToastTimerId);
    SetTimer(hwnd, kToastTimerId, durationMs, nullptr);
}

void StepAnimation() {
    LARGE_INTEGER now = {};
    QueryPerformanceCounter(&now);
    float dt = 0.008f;
    if (g_qpcFreq.QuadPart > 0 && g_lastQpc.QuadPart > 0) {
        dt = static_cast<float>(now.QuadPart - g_lastQpc.QuadPart) / static_cast<float>(g_qpcFreq.QuadPart);
    }
    g_lastQpc = now;
    dt = std::clamp(dt, 0.001f, 0.033f);

    // Fluid off-screen rise + twist appear (460ms) and tilt + drop off-screen disappear (390ms).
    if (g_targetVisible > 0.5f) {
        g_renderPhase = g_phase;
        g_visProgress = std::min(1.0f, g_visProgress + dt / 0.46f);
    } else {
        g_visProgress = std::max(0.0f, g_visProgress - dt / 0.39f);
    }

    // Smooth dropdown open (180ms) and close (140ms).
    if (g_micDropdownOpen) {
        g_micDropdownProgress = std::min(1.0f, g_micDropdownProgress + dt / 0.18f);
    } else {
        g_micDropdownProgress = std::max(0.0f, g_micDropdownProgress - dt / 0.14f);
    }

    // Smooth Part 2 words strip expand (220ms) and collapse (160ms).
    if (g_wordsPanelOpen && g_targetVisible > 0.5f) {
        g_wordsPanelProgress = std::min(1.0f, g_wordsPanelProgress + dt / 0.22f);
    } else {
        g_wordsPanelProgress = std::max(0.0f, g_wordsPanelProgress - dt / 0.16f);
    }
    float targetWordsW = g_previewText.empty()
        ? 168.0f
        : std::clamp(80.0f + static_cast<float>(std::min<size_t>(g_previewText.size(), 50)) * 6.9f, 200.0f, 448.0f);
    g_wordsStripWidth += (targetWordsW - g_wordsStripWidth) * (1.0f - std::exp(-16.0f * dt));

    Settings s = GetSettingsSnapshot();
    float wantW = 196.0f, wantH = 44.0f;
    ComputeDesiredPillSize(s, g_renderPhase, wantW, wantH);
    float wLerp = 1.0f - std::exp(-18.0f * dt);
    g_currentWidth += (wantW - g_currentWidth) * wLerp;
    g_currentHeight += (wantH - g_currentHeight) * wLerp;

    // Smooth audio envelope (fast attack, silky release).
    float rmsLerp = (g_rawRms > g_smoothRms) ? (1.0f - std::exp(-28.0f * dt)) : (1.0f - std::exp(-11.0f * dt));
    float peakLerp = (g_rawPeak > g_smoothPeak) ? (1.0f - std::exp(-34.0f * dt)) : (1.0f - std::exp(-10.0f * dt));
    g_smoothRms += (g_rawRms - g_smoothRms) * rmsLerp;
    g_smoothPeak += (g_rawPeak - g_smoothPeak) * peakLerp;
    g_rawRms *= std::exp(-4.5f * dt);
    g_rawPeak *= std::exp(-5.0f * dt);

    // Smooth voice activity blend: 0 = silent idle (perimeter orbit), 1 = actively talking (waveform).
    float targetVoice = std::clamp((g_smoothRms - 0.012f) * 14.0f + (g_smoothPeak - 0.035f) * 5.0f, 0.0f, 1.0f);
    float vLerp = (targetVoice > g_voiceActivity) ? (1.0f - std::exp(-18.0f * dt)) : (1.0f - std::exp(-5.5f * dt));
    g_voiceActivity += (targetVoice - g_voiceActivity) * vLerp;

    // Trigger subtle expanding flat hollow ring on speech onset peaks.
    if (g_smoothPeak > 0.09f && g_rippleProgress >= 0.85f) {
        g_rippleProgress = 0.0f;
    }
    if (g_rippleProgress < 1.0f) {
        g_rippleProgress = std::min(1.0f, g_rippleProgress + dt * 1.9f);
    }

    // Subtle entrance spin boost that settles seamlessly into calm idle orbit.
    float orbitBoost = (g_targetVisible > 0.5f && g_visProgress < 1.0f) ? (1.0f - g_visProgress) * 1.15f : 0.0f;
    g_pulsePhase += dt;
    g_orbitPhase = std::fmod(g_orbitPhase + dt * (0.30f + orbitBoost), 1.0f);
    g_spinnerPhase += dt * 5.4f;

    // Continuous smooth rotation for the NCS circular spectrum ring (slower when quiet, faster when talking).
    float ncsRotSpeed = 0.40f + g_voiceActivity * 0.85f;
    g_ncsAngleRad = std::fmod(g_ncsAngleRad + dt * ncsRotSpeed, 6.283185307f);

    // Update 12-band FFT -> mirrored 24 radial NCS bars + trailing liquid ring + bass core pulse!
    float nowMs = static_cast<float>(GetTickCount64());
    bool useLive = g_hasLiveBands && (nowMs - g_lastBandsTimeMs < 260.0f);
    float energyFallback = std::clamp(std::pow(g_smoothRms * 5.8f, 0.72f) + g_smoothPeak * 0.25f, 0.0f, 1.0f);
    float bassSum = 0.0f;
    for (int i = 0; i < kNcsBars; ++i) {
        // Classic NCS butterfly mirror symmetry: 0..11 then 11..0.
        int b = (i < kNumFftBands) ? i : (kNcsBars - 1 - i);
        float liveVal = 0.0f;
        if (useLive) {
            liveVal = std::clamp(g_rawBands[b], 0.0f, 1.0f);
            g_rawBands[b] *= std::exp(-2.8f * dt); // gentle decay between 40 ms audio frames
        } else {
            float wave = 0.45f + 0.55f * (0.5f + 0.5f * std::sin(g_pulsePhase * (4.5f + b * 0.7f) + b * 0.9f));
            liveVal = energyFallback * wave * (1.0f - (static_cast<float>(b) / kNumFftBands) * 0.35f);
        }
        // Subtle serene breathing crown when silent so the rotating NCS circle always feels alive.
        float idleCrown = 0.09f + 0.07f * (0.5f + 0.5f * std::sin(g_pulsePhase * 2.2f + b * 0.75f));
        float target = std::clamp(std::max(idleCrown, liveVal), 0.06f, 1.0f);
        float bLerp = (target > g_ncsBars[i]) ? (1.0f - std::exp(-30.0f * dt)) : (1.0f - std::exp(-13.0f * dt));
        float rLerp = (target > g_ncsRing[i]) ? (1.0f - std::exp(-16.0f * dt)) : (1.0f - std::exp(-5.8f * dt));
        g_ncsBars[i] += (target - g_ncsBars[i]) * bLerp;
        g_ncsRing[i] += (target - g_ncsRing[i]) * rLerp;
        if (b < 3) bassSum += g_ncsBars[i];
    }

    // Bass pulse thumps the center circular ball rhythmically with low speech frequencies.
    float targetBass = std::clamp(((bassSum / 6.0f) - 0.14f) * 1.45f + g_smoothPeak * 0.45f, 0.0f, 1.0f);
    float bassLerp = (targetBass > g_ncsBassPulse) ? (1.0f - std::exp(-28.0f * dt)) : (1.0f - std::exp(-10.0f * dt));
    g_ncsBassPulse += (targetBass - g_ncsBassPulse) * bassLerp;

    // Spawn tiny flat micro-particles bursting outward from the NCS ring on voice transients.
    g_particleCooldown = std::max(0.0f, g_particleCooldown - dt);
    if (g_voiceActivity > 0.30f && g_smoothPeak > 0.07f && g_particleCooldown <= 0.0f) {
        auto& pt = g_ncsParticles[g_nextParticleIdx];
        g_nextParticleIdx = (g_nextParticleIdx + 1) % kNcsParticles;
        pt.angle = g_ncsAngleRad + static_cast<float>(g_nextParticleIdx * 2.39996f); // golden-angle spread
        pt.radius = 23.0f + g_ncsBassPulse * 3.5f;
        pt.life = 1.0f;
        pt.speed = 24.0f + g_smoothPeak * 28.0f;
        pt.size = 1.6f + std::clamp(g_smoothPeak * 1.4f, 0.0f, 0.8f);
        g_particleCooldown = 0.065f;
    }
    for (int i = 0; i < kNcsParticles; ++i) {
        auto& pt = g_ncsParticles[i];
        if (pt.life > 0.0f) {
            pt.radius += pt.speed * dt;
            pt.angle += dt * 0.35f;
            pt.life = std::max(0.0f, pt.life - dt * 1.55f);
        }
    }

    if (g_targetVisible <= 0.0f && g_visProgress <= 0.001f) {
        g_visProgress = 0.0f;
        HWND hwnd = g_hwnd.load();
        if (hwnd) ShowWindow(hwnd, SW_HIDE);
        StopAnimTimer();
        return;
    }

    RenderOverlay();
}

// ---------------------------------------------------------------------------
// Companion engine process management
// ---------------------------------------------------------------------------
bool SendEngineCmd(const std::string& line) {
    std::lock_guard<std::mutex> lock(g_stdinMutex);
    if (!g_engineStdinWrite) return false;
    std::string msg = line + "\n";
    DWORD written = 0;
    return WriteFile(g_engineStdinWrite, msg.data(), static_cast<DWORD>(msg.size()), &written, nullptr) != FALSE;
}

void StopEngineProcess() {
    g_engineGen.fetch_add(1);
    HANDLE proc = g_engineProc;
    HANDLE stdinW = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_stdinMutex);
        stdinW = g_engineStdinWrite;
        g_engineStdinWrite = nullptr;
    }
    if (stdinW) {
        const char* q = "QUIT\n";
        DWORD wr = 0;
        WriteFile(stdinW, q, 5, &wr, nullptr);
        CloseHandle(stdinW);
    }
    if (proc) {
        if (WaitForSingleObject(proc, 450) == WAIT_TIMEOUT) {
            TerminateProcess(proc, 0);
            WaitForSingleObject(proc, 300);
        }
        CloseHandle(proc);
        g_engineProc = nullptr;
    }
    if (g_engineStdoutRead) {
        CloseHandle(g_engineStdoutRead);
        g_engineStdoutRead = nullptr;
    }
    if (g_engineReaderThread.joinable()) {
        g_engineReaderThread.join();
    }
    g_modelReady = false;
    g_loadedModel.clear();
    g_isListeningAtomic.store(false);
}

void SendLoadCommand(const Settings& s) {
    std::string cmd = "LOAD " + WideToUtf8(s.modelId) + " " + std::to_string(s.threads) + " 1";
    SendEngineCmd(cmd);
}

void CancelBootstrapDownload() {
    std::lock_guard<std::mutex> lock(g_bootstrapProcMutex);
    if (g_bootstrapCurlProc) {
        TerminateProcess(g_bootstrapCurlProc, 1);
    }
}

void JoinBootstrapThread() {
    CancelBootstrapDownload();
    if (g_bootstrapThread.joinable()) {
        g_bootstrapThread.join();
    }
    g_bootstrapping.store(false);
}

bool DownloadFileViaCurl(const std::wstring& url, const std::wstring& destPath, DWORD uiTid) {
    std::wstring curlExe = ExpandEnvPath(L"%SystemRoot%\\System32\\curl.exe");
    if (!PathFileExistsW(curlExe.c_str())) curlExe = L"curl.exe";

    DeleteFileW(destPath.c_str());
    std::wstring cmdLine =
        L"\"" + curlExe + L"\" -sSLf --retry 2 --retry-delay 1 --connect-timeout 15 -o \"" +
        destPath + L"\" \"" + url + L"\"";
    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        return false;
    }
    CloseHandle(pi.hThread);
    {
        std::lock_guard<std::mutex> lock(g_bootstrapProcMutex);
        g_bootstrapCurlProc = pi.hProcess;
    }

    int lastPct = -1;
    while (!g_shuttingDown.load()) {
        DWORD wr = WaitForSingleObject(pi.hProcess, 120);
        WIN32_FILE_ATTRIBUTE_DATA fad = {};
        if (GetFileAttributesExW(destPath.c_str(), GetFileExInfoStandard, &fad)) {
            ULONGLONG bytes = (static_cast<ULONGLONG>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
            int pct = std::clamp(static_cast<int>((bytes * 96ULL) / kFallbackEngineBytes), 1, 96);
            if (pct != lastPct && uiTid) {
                lastPct = pct;
                PostThreadMessageW(uiTid, WM_APP_BOOTSTRAP_PROGRESS, static_cast<WPARAM>(pct), 0);
            }
        }
        if (wr == WAIT_OBJECT_0) break;
    }

    DWORD exitCode = 1;
    if (g_shuttingDown.load()) {
        TerminateProcess(pi.hProcess, 1);
        WaitForSingleObject(pi.hProcess, 500);
    } else {
        GetExitCodeProcess(pi.hProcess, &exitCode);
    }
    {
        std::lock_guard<std::mutex> lock(g_bootstrapProcMutex);
        g_bootstrapCurlProc = nullptr;
    }
    CloseHandle(pi.hProcess);
    return (exitCode == 0) && IsValidEngineFile(destPath);
}

bool DownloadFileViaWindhawk(const std::wstring& url, const std::wstring& destPath) {
    if (g_shuttingDown.load()) return false;
    DeleteFileW(destPath.c_str());
    WH_GET_URL_CONTENT_OPTIONS opts = {};
    opts.optionsSize = sizeof(opts);
    opts.targetFilePath = destPath.c_str();
    const WH_URL_CONTENT* res = Wh_GetUrlContent(url.c_str(), &opts);
    bool ok = (res != nullptr && res->statusCode >= 200 && res->statusCode < 300 && IsValidEngineFile(destPath));
    if (res) Wh_FreeUrlContent(res);
    return ok;
}

void StartEngineBootstrap(const Settings& s, const std::wstring& targetExe) {
    if (g_bootstrapping.exchange(true)) return;
    if (g_bootstrapThread.joinable()) g_bootstrapThread.join();

    g_phase = EnginePhase::Downloading;
    g_downloadPct = 0;
    g_downloadLabel = L"Downloading engine";
    g_overlayPersistent = true;
    ShowOverlay(true);

    DWORD uiTid = g_uiThreadId.load();
    std::vector<std::wstring> urls;
    if (!s.customEngineDownloadUrl.empty()) {
        urls.push_back(s.customEngineDownloadUrl);
    } else {
        urls.push_back(kDefaultEngineUrlPrimary);
        urls.push_back(kDefaultEngineUrlFallback);
    }

    g_bootstrapThread = std::thread([targetExe, urls, uiTid]() {
        std::wstring parentDir = GetDirectoryPart(targetExe);
        EnsureDirExists(parentDir);
        std::wstring partPath = targetExe + L".part";
        bool ok = false;
        std::wstring failReason = L"Engine download failed — press Win+Alt to retry";

        for (const auto& url : urls) {
            if (g_shuttingDown.load()) break;
            if (DownloadFileViaCurl(url, partPath, uiTid) ||
                DownloadFileViaWindhawk(url, partPath)) {
                ok = true;
                break;
            }
            DeleteFileW(partPath.c_str());
        }

        if (ok && !g_shuttingDown.load()) {
            MoveFileExW(partPath.c_str(), targetExe.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
            ok = IsValidEngineFile(targetExe);
            if (!ok) failReason = L"Downloaded engine file is invalid";
        } else {
            DeleteFileW(partPath.c_str());
        }

        g_bootstrapping.store(false);
        if (!g_shuttingDown.load() && uiTid) {
            auto* errMsg = ok ? nullptr : new std::wstring(failReason);
            if (!PostThreadMessageW(uiTid, WM_APP_BOOTSTRAP_DONE, ok ? 1 : 0,
                                    reinterpret_cast<LPARAM>(errMsg))) {
                delete errMsg;
            }
        }
    });
}

bool StartEngineProcess() {
    StopEngineProcess();
    if (!g_engineWantRunning.load() || g_shuttingDown.load()) return false;

    Settings s = GetSettingsSnapshot();
    std::wstring exe = ResolveEnginePath(s);
    std::wstring modelsDir = ResolveModelsDir(s);
    EnsureDirExists(modelsDir);

    if (!IsValidEngineFile(exe)) {
        StartEngineBootstrap(s, exe);
        return false;
    }

    SECURITY_ATTRIBUTES sa = {sizeof(sa), nullptr, TRUE};
    HANDLE stdinR = nullptr, stdinW = nullptr;
    HANDLE stdoutR = nullptr, stdoutW = nullptr;
    if (!CreatePipe(&stdinR, &stdinW, &sa, 0)) return false;
    if (!CreatePipe(&stdoutR, &stdoutW, &sa, 0)) {
        CloseHandle(stdinR);
        CloseHandle(stdinW);
        return false;
    }
    SetHandleInformation(stdinW, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(stdoutR, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdInput = stdinR;
    si.hStdOutput = stdoutW;
    si.hStdError = nullptr;

    PROCESS_INFORMATION pi = {};
    std::wstring cmdLine = L"\"" + exe + L"\" --serve --models-dir \"" + modelsDir + L"\"";
    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    BOOL ok = CreateProcessW(
        nullptr, cmdBuf.data(), nullptr, nullptr, TRUE,
        CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS,
        nullptr, nullptr, &si, &pi);

    CloseHandle(stdinR);
    CloseHandle(stdoutW);

    if (!ok) {
        CloseHandle(stdinW);
        CloseHandle(stdoutR);
        g_phase = EnginePhase::Error;
        g_errorText = L"Failed to launch tinyasr-engine.exe";
        ShowToast(4500);
        return false;
    }
    // Restore normal priority on the engine if we want snappiest real-time typing.
    SetPriorityClass(pi.hProcess, NORMAL_PRIORITY_CLASS);
    CloseHandle(pi.hThread);

    {
        std::lock_guard<std::mutex> lock(g_stdinMutex);
        g_engineStdinWrite = stdinW;
    }
    g_engineProc = pi.hProcess;
    g_engineStdoutRead = stdoutR;
    g_phase = EnginePhase::Starting;
    g_modelReady = false;
    g_loadedModel.clear();

    uint64_t gen = g_engineGen.load();
    DWORD uiTid = g_uiThreadId.load();
    g_engineReaderThread = std::thread([stdoutR, gen, uiTid]() {
        std::string carry;
        char buf[4096];
        DWORD bytesRead = 0;
        while (ReadFile(stdoutR, buf, sizeof(buf), &bytesRead, nullptr) && bytesRead > 0) {
            if (g_engineGen.load() != gen) break;
            carry.append(buf, bytesRead);
            size_t nl = 0;
            while ((nl = carry.find('\n')) != std::string::npos) {
                std::string line = carry.substr(0, nl);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                carry.erase(0, nl + 1);
                if (!line.empty()) {
                    auto* payload = new std::string(std::move(line));
                    if (!PostThreadMessageW(uiTid, WM_APP_ENGINE_LINE, static_cast<WPARAM>(gen),
                                            reinterpret_cast<LPARAM>(payload))) {
                        delete payload;
                    }
                }
            }
        }
        if (g_engineGen.load() == gen) {
            PostThreadMessageW(uiTid, WM_APP_ENGINE_EXIT, static_cast<WPARAM>(gen), 0);
        }
    });

    return true;
}

// ---------------------------------------------------------------------------
// Dictation control
// ---------------------------------------------------------------------------
void ResetTypingSession() {
    g_typedPartial.clear();
    g_hasCommitted = false;
    g_committedEndsNewline = false;
    g_pendingCommitDelta.clear();
    g_pendingPartial.clear();
    g_pendingHasPartial = false;
    g_pendingClearAfterFlush = false;
    g_pendingFlushDeferred = false;
    g_previewText.clear();
    g_sawAudioThisSession = false;
}

void StartDictation() {
    if (g_isListeningAtomic.load() || g_phase == EnginePhase::Listening || g_phase == EnginePhase::Stopping) {
        return;
    }
    Settings s = GetSettingsSnapshot();
    if (!g_engineProc) {
        g_startAfterLoad = true;
        if (g_bootstrapping.load()) {
            g_overlayPersistent = true;
            ShowOverlay(true);
        } else {
            StartEngineProcess();
        }
        return;
    }
    if (!g_modelReady) {
        g_startAfterLoad = true;
        g_overlayPersistent = true;
        if (g_phase == EnginePhase::Error) {
            SendLoadCommand(s);
        }
        ShowOverlay(true);
        return;
    }

    g_isDragging = false;
    g_dragOffX = 0;
    g_dragOffY = 0;
    ResetTypingSession();
    g_hasSessionMicOverride = false;
    g_sessionMicIndex = -1;
    g_activeMicIndex = ResolveDefaultMicIndex(s);
    g_micDropdownOpen = false;
    g_micDropdownOpenAtomic.store(false);
    g_micDropdownProgress = 0.0f;
    g_rawRms = g_rawPeak = g_smoothRms = g_smoothPeak = g_voiceActivity = 0.0f;
    g_hasLiveBands = false;
    g_ncsBassPulse = 0.0f;
    for (int i = 0; i < kNumFftBands; ++i) g_rawBands[i] = 0.0f;
    for (int i = 0; i < kNcsBars; ++i) { g_ncsBars[i] = 0.08f; g_ncsRing[i] = 0.08f; }
    for (int i = 0; i < kNcsParticles; ++i) g_ncsParticles[i].life = 0.0f;
    g_rippleProgress = 1.0f;
    g_sessionStartTick = GetTickCount();
    g_isListeningAtomic.store(true);
    g_phase = EnginePhase::Listening;
    g_overlayPersistent = true;
    g_overlayToastActive = false;
    HWND hwnd = g_hwnd.load();
    if (hwnd) KillTimer(hwnd, kToastTimerId);
    ShowOverlay(true);
    PlayCueSound(true);
    SendEngineCmd("DEVICES");

    std::string cmd = "START " + WideToUtf8(s.language) + " " +
                      std::to_string(s.beamWidth) + " " +
                      (s.lowCpu ? "1 " : "0 ") +
                      std::to_string(g_activeMicIndex);
    SendEngineCmd(cmd);
}

void StopDictation() {
    if (!g_isListeningAtomic.load() && g_phase != EnginePhase::Listening) return;
    g_isListeningAtomic.store(false);
    g_micDropdownOpen = false;
    g_micDropdownOpenAtomic.store(false);
    g_phase = EnginePhase::Stopping;
    g_renderPhase = EnginePhase::Stopping;
    PlayCueSound(false);
    SendEngineCmd("STOP");
    StartAnimTimer();
}

void CancelDictation() {
    if (!g_isListeningAtomic.load() && g_phase != EnginePhase::Listening && g_phase != EnginePhase::Stopping) return;
    g_isListeningAtomic.store(false);
    g_hasSessionMicOverride = false;
    g_micDropdownOpen = false;
    g_micDropdownOpenAtomic.store(false);
    SendEngineCmd("CANCEL");
    // Remove any live partial text that wasn't committed yet.
    if (!g_typedPartial.empty() && !AreAnyModifiersPhysicallyDown()) {
        SendBackspaces(g_typedPartial.size());
    }
    g_isDragging = false;
    g_dragOffX = 0;
    g_dragOffY = 0;
    ResetTypingSession();
    g_phase = g_modelReady ? EnginePhase::Ready : EnginePhase::Loading;
    g_overlayPersistent = false;
    ShowOverlay(false);
}

void ToggleDictation() {
    if (g_isListeningAtomic.load() || g_phase == EnginePhase::Listening) {
        StopDictation();
    } else {
        StartDictation();
    }
}

// ---------------------------------------------------------------------------
// Handle JSON messages from tinyasr-engine.exe
// ---------------------------------------------------------------------------
void HandleEngineEventsArray(JsonCursor& cur, const Settings& s) {
    if (!cur.consume('[')) return;
    cur.skipWs();
    if (cur.p < cur.end && *cur.p == ']') { ++cur.p; return; }

    std::wstring commitDelta;
    bool hasCommit = false;
    bool hasPartial = false;
    std::wstring latestPartial;

    while (cur.p < cur.end) {
        if (!cur.consume('{')) return;
        std::string evType;
        std::vector<JsonWord> words, openWords, tailWords;

        cur.skipWs();
        if (!(cur.p < cur.end && *cur.p == '}')) {
            while (cur.p < cur.end) {
                std::string k;
                if (!cur.parseStringUtf8(k) || !cur.consume(':')) return;
                if (k == "type") {
                    if (!cur.parseStringUtf8(evType)) return;
                } else if (k == "words") {
                    if (!cur.parseWordArray(words)) return;
                } else if (k == "open") {
                    if (!cur.parseWordArray(openWords)) return;
                } else if (k == "tail") {
                    if (!cur.parseWordArray(tailWords)) return;
                } else {
                    if (!cur.skipValue()) return;
                }
                cur.skipWs();
                if (cur.p < cur.end && *cur.p == ',') { ++cur.p; continue; }
                if (cur.p < cur.end && *cur.p == '}') break;
                return;
            }
        }
        if (!cur.consume('}')) return;

        if (evType == "commit") {
            bool needSpace = g_hasCommitted || !commitDelta.empty();
            bool endsNl = !commitDelta.empty() ? (commitDelta.back() == L'\n') : g_committedEndsNewline;
            commitDelta += FormatWords(words, needSpace, endsNl);
            hasCommit = true;
        } else if (evType == "partial") {
            std::vector<JsonWord> combined;
            if (s.typingMode == TypingMode::RealtimeLive) {
                combined = openWords;
                combined.insert(combined.end(), tailWords.begin(), tailWords.end());
            } else if (s.typingMode == TypingMode::RealtimeStable) {
                combined = openWords;
            }
            bool needSpace = g_hasCommitted || !commitDelta.empty();
            bool endsNl = !commitDelta.empty() ? (commitDelta.back() == L'\n') : g_committedEndsNewline;
            if (s.typingMode != TypingMode::CommitOnly) {
                latestPartial = FormatWords(combined, needSpace, endsNl);
                hasPartial = true;
            } else {
                // In commit-only mode still show live words inside the overlay pill!
                std::vector<JsonWord> previewAll = openWords;
                previewAll.insert(previewAll.end(), tailWords.begin(), tailWords.end());
                g_previewText = FormatWords(previewAll, false, false);
            }
        }

        cur.skipWs();
        if (cur.p < cur.end && *cur.p == ',') { ++cur.p; continue; }
        if (cur.p < cur.end && *cur.p == ']') { ++cur.p; break; }
        return;
    }

    if (hasCommit || hasPartial) {
        bool holdWait = (s.activationMode == ActivationMode::Hold && g_isListeningAtomic.load());
        ApplyLiveTypingUpdate(commitDelta, hasPartial, latestPartial, holdWait);
        StartAnimTimer();
    }
}

void HandleEngineLine(const std::string& line) {
    Settings s = GetSettingsSnapshot();
    JsonCursor cur{line.data(), line.data() + line.size()};
    if (!cur.consume('{')) return;

    std::string type, state, detail, msg, model, label;
    int percent = -1;
    int switchedDeviceId = -999;
    double rms = -1.0;
    double peak = -1.0;
    std::vector<std::wstring> devicesList;
    bool hasDevices = false;

    cur.skipWs();
    while (cur.p < cur.end && *cur.p != '}') {
        std::string k;
        if (!cur.parseStringUtf8(k) || !cur.consume(':')) return;
        if (k == "type") { cur.parseStringUtf8(type); }
        else if (k == "state") { cur.parseStringUtf8(state); }
        else if (k == "detail") { cur.parseStringUtf8(detail); }
        else if (k == "message") { cur.parseStringUtf8(msg); }
        else if (k == "model") { cur.parseStringUtf8(model); }
        else if (k == "label") { cur.parseStringUtf8(label); }
        else if (k == "percent") { double d = 0; if (cur.parseNumber(d)) percent = static_cast<int>(d); }
        else if (k == "device_id") { double d = -1; if (cur.parseNumber(d)) switchedDeviceId = static_cast<int>(d); }
        else if (k == "rms") { cur.parseNumber(rms); }
        else if (k == "peak") { cur.parseNumber(peak); }
        else if (k == "bands") {
            if (cur.consume('[')) {
                int bi = 0;
                cur.skipWs();
                while (cur.p < cur.end && *cur.p != ']') {
                    double d = 0.0;
                    if (!cur.parseNumber(d)) break;
                    if (bi < kNumFftBands) g_rawBands[bi] = std::clamp(static_cast<float>(d), 0.0f, 1.0f);
                    ++bi;
                    cur.skipWs();
                    if (cur.p < cur.end && *cur.p == ',') ++cur.p;
                }
                cur.consume(']');
                if (bi > 0) {
                    g_hasLiveBands = true;
                    g_lastBandsTimeMs = static_cast<float>(GetTickCount64());
                }
            }
        }
        else if (k == "devices") {
            hasDevices = true;
            devicesList.clear();
            if (cur.consume('[')) {
                cur.skipWs();
                while (cur.p < cur.end && *cur.p != ']') {
                    std::string dev;
                    if (!cur.parseStringUtf8(dev)) break;
                    devicesList.push_back(Utf8ToWide(dev));
                    cur.skipWs();
                    if (cur.p < cur.end && *cur.p == ',') ++cur.p;
                }
                cur.consume(']');
            }
        } else if (k == "events") {
            HandleEngineEventsArray(cur, s);
        } else {
            if (!cur.skipValue()) return;
        }
        cur.skipWs();
        if (cur.p < cur.end && *cur.p == ',') { ++cur.p; continue; }
        if (cur.p < cur.end && *cur.p == '}') break;
        return;
    }

    if (type == "ready") {
        g_restartCount = 0;
        g_restartBackoffMs = 1500;
        SendEngineCmd("DEVICES");
        SendLoadCommand(s);
    } else if (type == "devices" && hasDevices) {
        g_inputDevices = std::move(devicesList);
        if (!g_hasSessionMicOverride && !g_isListeningAtomic.load()) {
            g_activeMicIndex = ResolveDefaultMicIndex(s);
        }
        if (g_targetVisible > 0.0f) StartAnimTimer();
    } else if (type == "device_switched" && switchedDeviceId != -999) {
        g_activeMicIndex = switchedDeviceId;
        if (g_targetVisible > 0.0f) StartAnimTimer();
    } else if (type == "download_progress") {
        g_phase = EnginePhase::Downloading;
        if (percent >= 0) g_downloadPct = std::clamp(percent, 0, 100);
        g_downloadLabel = Utf8ToWide(label);
        g_overlayPersistent = true;
        ShowOverlay(true);
    } else if (type == "status") {
        if (state == "downloading") {
            g_phase = EnginePhase::Downloading;
            g_overlayPersistent = true;
            ShowOverlay(true);
        } else if (state == "loading") {
            g_phase = EnginePhase::Loading;
            g_overlayPersistent = true;
            ShowOverlay(true);
        }
    } else if (type == "loaded") {
        g_modelReady = true;
        g_loadedModel = Utf8ToWide(model);
        g_phase = EnginePhase::Ready;
        g_overlayPersistent = false;
        SendEngineCmd("DEVICES");
        if (g_startAfterLoad) {
            g_startAfterLoad = false;
            StartDictation();
        } else if (s.showReadyToast) {
            ShowToast(2200);
        } else {
            ShowOverlay(false);
        }
    } else if (type == "level") {
        if (rms >= 0.0) {
            g_rawRms = std::clamp(static_cast<float>(rms), 0.0f, 1.0f);
            if (g_rawRms > 0.02f) g_sawAudioThisSession = true;
        }
        if (peak >= 0.0) {
            g_rawPeak = std::clamp(static_cast<float>(peak), 0.0f, 1.0f);
        }
    } else if (type == "started") {
        g_phase = EnginePhase::Listening;
        g_isListeningAtomic.store(true);
        ShowOverlay(true);
    } else if (type == "stopped") {
        g_isListeningAtomic.store(false);
        g_hasSessionMicOverride = false;
        g_micDropdownOpen = false;
        g_micDropdownOpenAtomic.store(false);
        if (g_pendingFlushDeferred) {
            g_pendingClearAfterFlush = true;
            FlushDeferredTypingIfSafe();
        } else {
            g_typedPartial.clear();
        }
        g_phase = g_modelReady ? EnginePhase::Ready : EnginePhase::Loading;
        g_overlayPersistent = false;
        ShowOverlay(false);
    } else if (type == "cancelled") {
        g_isListeningAtomic.store(false);
        g_hasSessionMicOverride = false;
        g_micDropdownOpen = false;
        g_micDropdownOpenAtomic.store(false);
        g_isDragging = false;
    g_dragOffX = 0;
    g_dragOffY = 0;
    ResetTypingSession();
        g_phase = g_modelReady ? EnginePhase::Ready : EnginePhase::Loading;
        g_overlayPersistent = false;
        ShowOverlay(false);
    } else if (type == "error") {
        g_errorText = Utf8ToWide(msg.empty() ? "Engine error" : msg);
        g_phase = EnginePhase::Error;
        g_isListeningAtomic.store(false);
        g_micDropdownOpen = false;
        g_micDropdownOpenAtomic.store(false);
        g_startAfterLoad = false;
        g_overlayPersistent = false;
        ShowToast(4500);
    }
}

void ApplyReloadedSettings() {
    Settings oldS = GetSettingsSnapshot();
    Settings newS = LoadSettingsFromWindhawk();
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = newS;
        g_activeShortcut = newS.shortcut;
    }
    g_activationModeInt.store(newS.activationMode == ActivationMode::Hold ? 1 : 0);
    g_escapeToCancel.store(newS.escapeToCancel);
    g_suppressStartMenu.store(newS.suppressStartMenu);

    if (newS.customEnginePath != oldS.customEnginePath ||
        newS.customModelsDir != oldS.customModelsDir) {
        StartEngineProcess();
    } else if (newS.modelId != oldS.modelId || newS.threads != oldS.threads) {
        if (g_engineProc) {
            g_modelReady = false;
            SendLoadCommand(newS);
        } else {
            StartEngineProcess();
        }
    }
    if (g_targetVisible > 0.0f) {
        RenderOverlay();
    }
}

// ---------------------------------------------------------------------------
// Overlay window procedure and UI thread
// ---------------------------------------------------------------------------
void SelectSessionMic(int devIdx) {
    g_hasSessionMicOverride = true;
    g_sessionMicIndex = devIdx;
    g_activeMicIndex = devIdx;
    g_micDropdownOpen = false;
    g_micDropdownOpenAtomic.store(false);
    g_dropdownHoveredItem = -1;
    if (g_isListeningAtomic.load()) {
        SendEngineCmd("SWITCH_DEVICE " + std::to_string(devIdx));
    }
    StartAnimTimer();
}

void HandleOverlayHover(float lx, float ly) {
    bool chipHov = g_micChipVisible && PointInRectF(lx, ly, g_micChipRectLog);
    bool closeHov = g_closeBtnVisible && PointInRectF(lx, ly, g_closeBtnRectLog);
    bool wordsHov = g_wordsBtnVisible && PointInRectF(lx, ly, g_wordsBtnRectLog);
    int itemHov = -1;
    if (g_micDropdownOpen && g_micDropdownProgress > 0.3f) {
        for (size_t i = 0; i < g_dropdownItemRectsLog.size(); ++i) {
            if (PointInRectF(lx, ly, g_dropdownItemRectsLog[i])) {
                itemHov = static_cast<int>(i);
                break;
            }
        }
    }
    if (chipHov != g_micChipHovered || closeHov != g_closeBtnHovered ||
        wordsHov != g_wordsBtnHovered || itemHov != g_dropdownHoveredItem) {
        g_micChipHovered = chipHov;
        g_closeBtnHovered = closeHov;
        g_wordsBtnHovered = wordsHov;
        g_dropdownHoveredItem = itemHov;
        RenderOverlay();
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            if (wParam == kAnimTimerId) {
                StepAnimation();
                return 0;
            }
            if (wParam == kHoldTimerId) {
                KillTimer(hwnd, kHoldTimerId);
                g_holdTimerActive = false;
                if (g_chordArmed && !g_chordPolluted && !g_chordTriggered) {
                    g_chordTriggered = true;
                    SendMenuMaskKey();
                    StartDictation();
                }
                return 0;
            }
            if (wParam == kToastTimerId) {
                KillTimer(hwnd, kToastTimerId);
                g_overlayToastActive = false;
                if (!g_overlayPersistent && !g_isListeningAtomic.load()) {
                    if (g_phase == EnginePhase::Error && g_modelReady) {
                        g_phase = EnginePhase::Ready;
                    }
                    ShowOverlay(false);
                }
                return 0;
            }
            if (wParam == kRestartTimerId) {
                KillTimer(hwnd, kRestartTimerId);
                if (g_engineWantRunning.load() && !g_shuttingDown.load()) {
                    StartEngineProcess();
                }
                return 0;
            }
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST: {
            if (g_visProgress < 0.25f) return HTTRANSPARENT;
            POINT pt = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            ScreenToClient(hwnd, &pt);
            float scale = (g_dpiScale > 0.01f) ? g_dpiScale : 1.0f;
            float lx = static_cast<float>(pt.x) / scale;
            float ly = static_cast<float>(pt.y) / scale;
            if (g_micChipVisible && PointInRectF(lx, ly, g_micChipRectLog)) return HTCLIENT;
            if (g_closeBtnVisible && PointInRectF(lx, ly, g_closeBtnRectLog)) return HTCLIENT;
            if (g_wordsBtnVisible && PointInRectF(lx, ly, g_wordsBtnRectLog)) return HTCLIENT;
            if (g_micDropdownOpen && g_micDropdownProgress > 0.2f && PointInRectF(lx, ly, g_dropdownRectLog)) return HTCLIENT;
            if (g_phase == EnginePhase::Listening && PointInRectF(lx, ly, g_pillRectLog)) return HTCLIENT;
            return HTTRANSPARENT;
        }
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                if (g_isDragging) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
                } else {
                    POINT pt = {};
                    GetCursorPos(&pt);
                    ScreenToClient(hwnd, &pt);
                    float scale = (g_dpiScale > 0.01f) ? g_dpiScale : 1.0f;
                    float lx = static_cast<float>(pt.x) / scale;
                    float ly = static_cast<float>(pt.y) / scale;
                    bool onControl =
                        (g_micChipVisible && PointInRectF(lx, ly, g_micChipRectLog)) ||
                        (g_closeBtnVisible && PointInRectF(lx, ly, g_closeBtnRectLog)) ||
                        (g_wordsBtnVisible && PointInRectF(lx, ly, g_wordsBtnRectLog)) ||
                        (g_micDropdownOpen && g_micDropdownProgress > 0.2f && PointInRectF(lx, ly, g_dropdownRectLog));
                    SetCursor(LoadCursorW(nullptr, onControl ? IDC_HAND : IDC_SIZEALL));
                }
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE: {
            if (g_isDragging) {
                POINT cur = {};
                GetCursorPos(&cur);
                int dx = cur.x - g_dragStartCursor.x;
                int dy = cur.y - g_dragStartCursor.y;
                g_dragOffX = g_dragStartOffX + dx;
                g_dragOffY = g_dragStartOffY + dy;
                RenderOverlay();
                return 0;
            }
            if (!g_mouseTracking) {
                TRACKMOUSEEVENT tme = {};
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                TrackMouseEvent(&tme);
                g_mouseTracking = true;
            }
            float scale = (g_dpiScale > 0.01f) ? g_dpiScale : 1.0f;
            float lx = static_cast<float>(static_cast<short>(LOWORD(lParam))) / scale;
            float ly = static_cast<float>(static_cast<short>(HIWORD(lParam))) / scale;
            HandleOverlayHover(lx, ly);
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_isDragging) {
                g_isDragging = false;
                ReleaseCapture();
            }
            return 0;
        case WM_CAPTURECHANGED:
            g_isDragging = false;
            return 0;
        case WM_MOUSELEAVE:
            g_mouseTracking = false;
            if (g_micChipHovered || g_closeBtnHovered || g_wordsBtnHovered || g_dropdownHoveredItem != -1) {
                g_micChipHovered = false;
                g_closeBtnHovered = false;
                g_wordsBtnHovered = false;
                g_dropdownHoveredItem = -1;
                RenderOverlay();
            }
            return 0;
        case WM_LBUTTONDOWN: {
            float scale = (g_dpiScale > 0.01f) ? g_dpiScale : 1.0f;
            float lx = static_cast<float>(static_cast<short>(LOWORD(lParam))) / scale;
            float ly = static_cast<float>(static_cast<short>(HIWORD(lParam))) / scale;
            if (g_closeBtnVisible && PointInRectF(lx, ly, g_closeBtnRectLog)) {
                // Close button behaves identically to pressing the toggle shortcut.
                ToggleDictation();
                return 0;
            }
            if (g_wordsBtnVisible && PointInRectF(lx, ly, g_wordsBtnRectLog)) {
                g_wordsPanelOpen = !g_wordsPanelOpen;
                StartAnimTimer();
                return 0;
            }
            if (g_micChipVisible && PointInRectF(lx, ly, g_micChipRectLog)) {
                g_micDropdownOpen = !g_micDropdownOpen;
                g_micDropdownOpenAtomic.store(g_micDropdownOpen);
                if (g_micDropdownOpen) {
                    SendEngineCmd("DEVICES");
                }
                g_dropdownHoveredItem = -1;
                StartAnimTimer();
                return 0;
            }
            if (g_micDropdownOpen && g_micDropdownProgress > 0.2f) {
                for (size_t i = 0; i < g_dropdownItemRectsLog.size(); ++i) {
                    if (PointInRectF(lx, ly, g_dropdownItemRectsLog[i])) {
                        int devIdx = (i == 0) ? -1 : static_cast<int>(i - 1);
                        SelectSessionMic(devIdx);
                        return 0;
                    }
                }
                g_micDropdownOpen = false;
                g_micDropdownOpenAtomic.store(false);
                StartAnimTimer();
                return 0;
            }
            // Start smooth drag when grabbing anywhere on the square card background (no focus stolen!).
            if (g_phase == EnginePhase::Listening && PointInRectF(lx, ly, g_pillRectLog)) {
                g_isDragging = true;
                GetCursorPos(&g_dragStartCursor);
                g_dragStartOffX = g_dragOffX;
                g_dragStartOffY = g_dragOffY;
                SetCapture(hwnd);
                return 0;
            }
            return 0;
        }
        case WM_DESTROY:
            StopAnimTimer();
            ReleaseD2DResources();
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void UiThreadMain() {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_uiThreadId.store(GetCurrentThreadId());

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kOverlayClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        kOverlayExStyle, kOverlayClassName, L"TinyASR Voice",
        WS_POPUP, 0, 0, 220, 80,
        nullptr, nullptr, g_hInst, nullptr);
    g_hwnd.store(hwnd);

    // Install low-level keyboard hook on this message-pump thread.
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_hInst, 0);

    // Ensure message queue is initialized before signaling ready.
    MSG tmp;
    PeekMessageW(&tmp, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_uiReadyEvent) SetEvent(g_uiReadyEvent);

    // Start the companion ASR engine immediately so the model downloads/loads right away.
    StartEngineProcess();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr) {
            switch (msg.message) {
                case WM_APP_ENGINE_LINE: {
                    auto* payload = reinterpret_cast<std::string*>(msg.lParam);
                    if (payload) {
                        if (static_cast<uint64_t>(msg.wParam) == g_engineGen.load()) {
                            HandleEngineLine(*payload);
                        }
                        delete payload;
                    }
                    continue;
                }
                case WM_APP_ENGINE_EXIT: {
                    if (static_cast<uint64_t>(msg.wParam) == g_engineGen.load()) {
                        g_modelReady = false;
                        g_isListeningAtomic.store(false);
                        if (g_engineWantRunning.load() && !g_shuttingDown.load() && g_restartCount < 5) {
                            ++g_restartCount;
                            g_phase = EnginePhase::Error;
                            g_errorText = L"Engine restarted unexpectedly";
                            ShowToast(3000);
                            if (hwnd) SetTimer(hwnd, kRestartTimerId, g_restartBackoffMs, nullptr);
                            g_restartBackoffMs = std::min<DWORD>(g_restartBackoffMs * 2, 15000);
                        }
                    }
                    continue;
                }
                case WM_APP_TOGGLE_DICTATION:
                    ToggleDictation();
                    continue;
                case WM_APP_START_DICTATION:
                    StartDictation();
                    continue;
                case WM_APP_STOP_DICTATION:
                    StopDictation();
                    continue;
                case WM_APP_CANCEL_DICTATION:
                    if (msg.wParam == 1) {
                        // Close open mic dropdown first without canceling dictation.
                        g_micDropdownOpen = false;
                        g_micDropdownOpenAtomic.store(false);
                        g_dropdownHoveredItem = -1;
                        StartAnimTimer();
                    } else {
                        CancelDictation();
                    }
                    continue;
                case WM_APP_FLUSH_PENDING:
                    FlushDeferredTypingIfSafe();
                    continue;
                case WM_APP_MASK_KEYS:
                    SendMenuMaskKey();
                    continue;
                case WM_APP_BOOTSTRAP_PROGRESS:
                    g_phase = EnginePhase::Downloading;
                    g_downloadLabel = L"Downloading engine";
                    g_downloadPct = std::clamp(static_cast<int>(msg.wParam), 0, 99);
                    g_overlayPersistent = true;
                    ShowOverlay(true);
                    continue;
                case WM_APP_BOOTSTRAP_DONE: {
                    auto* errMsg = reinterpret_cast<std::wstring*>(msg.lParam);
                    if (msg.wParam == 1) {
                        g_downloadPct = 100;
                        g_downloadLabel = L"Starting engine";
                        StartEngineProcess();
                    } else {
                        g_phase = EnginePhase::Error;
                        g_errorText = (errMsg && !errMsg->empty())
                            ? *errMsg
                            : L"Engine download failed — press Win+Alt to retry";
                        g_startAfterLoad = false;
                        g_overlayPersistent = false;
                        ShowToast(5000);
                    }
                    delete errMsg;
                    continue;
                }
                case WM_APP_SETTINGS_CHANGED:
                    ApplyReloadedSettings();
                    continue;
                case WM_APP_SHUTDOWN:
                    DestroyWindow(hwnd);
                    g_hwnd.store(nullptr);
                    PostQuitMessage(0);
                    continue;
                default:
                    break;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    JoinBootstrapThread();
    StopEngineProcess();
    ReleaseD2DResources();
    UnregisterClassW(kOverlayClassName, g_hInst);
    CoUninitialize();
}

} // namespace

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_Log(L"TinyASR Voice mod initializing");
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&OverlayWndProc), &hMod);
    g_hInst = hMod ? hMod : GetModuleHandleW(nullptr);
    g_shuttingDown.store(false);
    g_engineWantRunning.store(true);

    Settings s = LoadSettingsFromWindhawk();
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = s;
        g_activeShortcut = s.shortcut;
    }
    g_activationModeInt.store(s.activationMode == ActivationMode::Hold ? 1 : 0);
    g_escapeToCancel.store(s.escapeToCancel);
    g_suppressStartMenu.store(s.suppressStartMenu);

    g_uiReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = std::thread(UiThreadMain);
    if (g_uiReadyEvent) {
        WaitForSingleObject(g_uiReadyEvent, 3000);
        CloseHandle(g_uiReadyEvent);
        g_uiReadyEvent = nullptr;
    }
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"TinyASR Voice mod shutting down");
    g_shuttingDown.store(true);
    g_engineWantRunning.store(false);

    DWORD tid = g_uiThreadId.load();
    if (tid) {
        PostThreadMessageW(tid, WM_APP_SHUTDOWN, 0, 0);
    }
    if (g_uiThread.joinable()) {
        g_uiThread.join();
    }
    g_uiThreadId.store(0);
}

void Wh_ModSettingsChanged() {
    DWORD tid = g_uiThreadId.load();
    if (tid) {
        PostThreadMessageW(tid, WM_APP_SETTINGS_CHANGED, 0, 0);
    }
}
