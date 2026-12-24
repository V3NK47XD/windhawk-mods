// ==WindhawkMod==
// @id              total-motion-blur
// @name            Total Motion Blur
// @description     Real-time GPU motion blur for everything on screen (windows, scrolling, videos, animations, and cursor) using DXGI Desktop Duplication and DirectComposition.
// @version         2.0.0
// @author          V3NK47XD
// @include         windhawk.exe
// @compilerOptions -ld3d11 -ldxgi -ld3dcompiler_47 -ldcomp -ldwmapi -lgdi32 -lshell32 -lshcore -lwinmm -lole32 -luuid
// @license         Unlicense
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Total Motion Blur

Applies smooth, real-time, **full-screen GPU motion blur** to everything on
Windows — scrolling, dragging windows, animations, videos, transitions,
borderless apps, and optionally the mouse cursor too.

## How It Works
- Captures the desktop on the GPU via **DXGI Desktop Duplication**
  (`IDXGIOutputDuplication`).
- Accumulates frames in a **16-bit floating-point linear-light buffer**
  (`R16G16B16A16_FLOAT`) with frame-rate-independent exponential decay
  (`exp(-dt / tau)`), so it behaves smoothly at 60 Hz, 120 Hz, 144 Hz, 240 Hz,
  or higher without dark halos or 8-bit ghosting residue.
- Composites only actively changing pixels through a click-through
  **DirectComposition** overlay (`DXGI_ALPHA_MODE_PREMULTIPLIED`). Static
  regions stay 100% transparent and untouched, and the overlay hides itself
  completely when the screen settles back to still.
- Excludes its own overlay from desktop capture with
  **`SetWindowDisplayAffinity(WDA_EXCLUDEFROMCAPTURE)`** to prevent any
  feedback loop.
- Optionally composites fading afterimages of your real cursor on top of the
  screen blur inside the same GPU swapchain.

## Requirements
- Windows 10 version 2004 (build 19041) or later, or Windows 11 (required for
  `WDA_EXCLUDEFROMCAPTURE`).
- A Direct3D 11 compatible GPU.

## Notes & Troubleshooting
- **HDR / exclusive fullscreen games**: By default the mod pauses during
  exclusive fullscreen apps/games and presentations so gaming latency is
  unaffected.
- **Cursor stays invisible**: Disable and re-enable the mod, or open
  Settings > Bluetooth & devices > Mouse > Additional mouse settings > Pointers
  and click OK.
- **Protected content (DRM)**: Windows prevents Desktop Duplication from
  capturing DRM-protected video surfaces, so those regions remain unaffected.
- **Multiple tools using Desktop Duplication**: Windows limits active Desktop
  Duplication sessions per output; if unavailable, the mod backs off and retries
  automatically.
- **UAC / Lock screen / Resolution changes**: Desktop Duplication is released
  and recreated automatically with zero stuck frames.
- Based on the original [CursorMotionBlur](https://github.com/sidlikesgrapess/CursorMotionBlur)
  cursor afterimage engine by sidlikesgrapess, extended into a full-screen
  GPU motion blur mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableScreenBlur: true
  $name: Enable screen motion blur
  $description: Applies real-time GPU motion blur to everything on screen (windows, scrolling, videos, animations).
- blurStrength: 65
  $name: Screen blur strength (%)
  $description: 1-100. How strongly the motion-blurred trail blends over the screen.
- screenTrailMs: 35
  $name: Screen blur duration (ms)
  $description: 8-200. How long the motion blur lingers (higher = longer, stronger blur).
- blurMode: accumulation
  $name: Screen blur mode
  $description: Visual style of the full-screen motion blur.
  $options:
  - accumulation: Natural shutter accumulation (smooth, real-time)
  - trail: Crisp trailing blur (keeps subtle changes sharp)
- staticThreshold: 12
  $name: Static pixel cutoff
  $description: >-
    1-40. Prevents faint ghosting on still UI elements. Lower = more sensitive
    to subtle motion, higher = sharper static areas.
- monitorMode: all
  $name: Monitors
  $description: Which monitors receive full-screen motion blur.
  $options:
  - all: All monitors
  - primary: Primary monitor only
- blurCursor: true
  $name: Enable cursor motion blur
  $description: Draws fading afterimages of your real mouse pointer on top of the screen blur.
- trailOpacity: 50
  $name: Cursor trail opacity (%)
  $description: 1-100. How solid the cursor blur is right behind the pointer.
- drawSpeed: 29
  $name: Minimum cursor blur speed (cm/s)
  $description: 0-50. Slower cursor movements draw no cursor blur. 0 draws at any speed.
- trailMs: 25
  $name: Cursor trail length (ms)
  $description: 10-150. How far back in time the cursor blur reaches.
- hideWhenFast: true
  $name: Hide the real cursor when moving very fast
  $description: >-
    Swaps the system cursors for an invisible one while you move fast, and
    restores your cursor scheme afterwards.
- hideSpeed: 30
  $name: Hide cursor above speed (cm/s)
  $description: 20-300. Measured on the main monitor; the same hand speed on every monitor.
- pauseInFullscreen: true
  $name: Pause in fullscreen apps and games
  $description: Pauses motion blur during exclusive fullscreen games or presentations.
*/
// ==/WindhawkModSettings==

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dxgi1_2.h>
#include <mmsystem.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

#ifndef PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION
#define PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION 0x4
#endif

// ============================================================================
// Constants & Helpers
// ============================================================================

namespace {

constexpr wchar_t kControlWndClass[] = L"TotalMotionBlurControlWnd";
constexpr wchar_t kOverlayWndClass[] = L"TotalMotionBlurOverlayWnd";

constexpr int kHoldMs = 10;
constexpr int kShowWindowMs = 12;
constexpr double kCoverPx = 10.0;
constexpr int kMaxSamples = 512;
constexpr int kMaxCopies = 100;
constexpr int kCopyBuf = kMaxSamples + kMaxCopies;
constexpr int kMaxSprites = 16;

constexpr UINT WM_APP_PAUSED = WM_APP + 1;

constexpr UINT32 kMonitorModeAll = 0;
constexpr UINT32 kMonitorModePrimary = 1;

constexpr UINT32 kBlurModeAccumulation = 0;
constexpr UINT32 kBlurModeTrail = 1;

struct Sample {
    int x, y;
    LONGLONG t;
};

struct Sprite {
    int w, h, hx, hy, id;
    UINT32* px;
};

struct Copy {
    float x, y;
    float a;
};

struct CursorVertex {
    float x, y;
    float u, v;
    float a;
};

struct UpdateCB {
    float decay;
    float firstFrame;
    float isLinearInput;
    float pad;
};

struct CompositeCB {
    float strength;
    float thresholdLo;
    float thresholdHi;
    float mode;
    float rotation;
    float isLinearInput;
    float pad0;
    float pad1;
};

template <typename T>
class ComPtr {
public:
    ComPtr() : ptr_(nullptr) {}
    explicit ComPtr(T* p) : ptr_(p) {}
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& o) noexcept : ptr_(o.ptr_) { o.ptr_ = nullptr; }
    ComPtr& operator=(ComPtr&& o) noexcept {
        if (this != &o) {
            Reset();
            ptr_ = o.ptr_;
            o.ptr_ = nullptr;
        }
        return *this;
    }
    ~ComPtr() { Reset(); }

    T* Get() const { return ptr_; }
    T** GetAddressOf() {
        Reset();
        return &ptr_;
    }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    void Reset(T* p = nullptr) {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
        ptr_ = p;
    }

    T* Detach() {
        T* p = ptr_;
        ptr_ = nullptr;
        return p;
    }

private:
    T* ptr_;
};

// ============================================================================
// Inline HLSL Shaders (SM 4.0 for universal D3D11 compatibility)
// ============================================================================

static const char* kFullscreenVS = R"(
struct VSOut {
    float4 pos : SV_POSITION;
    float2 uv  : TEXCOORD0;
};

VSOut main(uint id : SV_VertexID) {
    VSOut o;
    o.uv = float2((id << 1) & 2, id & 2);
    o.pos = float4(o.uv * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    return o;
}
)";

static const char* kUpdateHistPS = R"(
Texture2D curTex  : register(t0);
Texture2D histTex : register(t1);
SamplerState samp : register(s0);

cbuffer Params : register(b0) {
    float decay;
    float firstFrame;
    float isLinearInput;
    float pad;
};

float3 SrgbToLinear(float3 c) {
    c = clamp(c, 0.0, 1.0);
    float3 lo = c / 12.92;
    float3 hi = pow((c + 0.055) / 1.055, 2.4);
    return lerp(hi, lo, step(c, 0.04045));
}

float4 main(float4 pos : SV_POSITION, float2 uv : TEXCOORD0) : SV_TARGET {
    float3 curRaw = curTex.Sample(samp, uv).rgb;
    float3 curLin = (isLinearInput > 0.5) ? clamp(curRaw, 0.0, 1.0) : SrgbToLinear(curRaw);
    if (firstFrame > 0.5) {
        return float4(curLin, 1.0);
    }
    float3 prevLin = clamp(histTex.Sample(samp, uv).rgb, 0.0, 1.0);
    float3 nextLin = lerp(curLin, prevLin, clamp(decay, 0.0, 0.999));
    return float4(nextLin, 1.0);
}
)";

static const char* kCompositePS = R"(
Texture2D curTex  : register(t0);
Texture2D histTex : register(t1);
SamplerState samp : register(s0);

cbuffer Params : register(b0) {
    float strength;
    float thresholdLo;
    float thresholdHi;
    float mode;
    float rotation;
    float isLinearInput;
    float pad0;
    float pad1;
};

float3 SrgbToLinear(float3 c) {
    c = clamp(c, 0.0, 1.0);
    float3 lo = c / 12.92;
    float3 hi = pow((c + 0.055) / 1.055, 2.4);
    return lerp(hi, lo, step(c, 0.04045));
}

float3 LinearToSrgb(float3 c) {
    c = clamp(c, 0.0, 1.0);
    float3 lo = c * 12.92;
    float3 hi = 1.055 * pow(c, 1.0 / 2.4) - 0.055;
    return lerp(hi, lo, step(c, 0.0031308));
}

float2 RotateUV(float2 uv, float rot) {
    if (rot < 0.5) return uv;                          // IDENTITY
    if (rot < 1.5) return float2(uv.y, 1.0 - uv.x);    // ROTATE90 (CW)
    if (rot < 2.5) return float2(1.0 - uv.x, 1.0 - uv.y); // ROTATE180
    return float2(1.0 - uv.y, uv.x);                   // ROTATE270 (CW)
}

float4 main(float4 pos : SV_POSITION, float2 uv : TEXCOORD0) : SV_TARGET {
    float2 suv = RotateUV(uv, rotation);
    float3 curRaw = curTex.Sample(samp, suv).rgb;
    float3 curLin = (isLinearInput > 0.5) ? clamp(curRaw, 0.0, 1.0) : SrgbToLinear(curRaw);
    float3 histLin = clamp(histTex.Sample(samp, suv).rgb, 0.0, 1.0);

    float3 diff = abs(histLin - curLin);
    float maxDiff = max(diff.r, max(diff.g, diff.b));

    float mask = smoothstep(thresholdLo, thresholdHi, maxDiff);
    if (mask <= 0.0001) {
        return float4(0.0, 0.0, 0.0, 0.0);
    }

    float localStrength = strength;
    if (mode > 0.5) {
        // Crisp trailing mode: stronger blur on high-contrast motion, gentler on tiny flicker.
        localStrength *= smoothstep(thresholdLo, max(thresholdHi, 0.25), maxDiff);
    }

    float3 blendedLin = lerp(curLin, histLin, saturate(localStrength));
    float3 outSrgb = LinearToSrgb(blendedLin);

    // Output premultiplied sRGB alpha over the desktop.
    return float4(outSrgb * mask, mask);
}
)";

static const char* kCursorVS = R"(
struct VSIn {
    float2 pos   : POSITION;
    float2 uv    : TEXCOORD0;
    float  alpha : COLOR0;
};

struct VSOut {
    float4 pos   : SV_POSITION;
    float2 uv    : TEXCOORD0;
    float  alpha : COLOR0;
};

VSOut main(VSIn i) {
    VSOut o;
    o.pos = float4(i.pos, 0.0, 1.0);
    o.uv = i.uv;
    o.alpha = i.alpha;
    return o;
}
)";

static const char* kCursorPS = R"(
Texture2D spriteTex : register(t0);
SamplerState samp   : register(s0);

struct PSIn {
    float4 pos   : SV_POSITION;
    float2 uv    : TEXCOORD0;
    float  alpha : COLOR0;
};

float4 main(PSIn i) : SV_TARGET {
    // Sprite texture is already premultiplied BGRA.
    float4 s = spriteTex.Sample(samp, i.uv);
    return s * saturate(i.alpha);
}
)";

// ============================================================================
// Settings & Shared State
// ============================================================================

static std::atomic<int> g_enableScreenBlur{1};
static std::atomic<int> g_blurStrength{65};
static std::atomic<int> g_screenTrailMs{35};
static std::atomic<int> g_blurMode{kBlurModeAccumulation};
static std::atomic<int> g_staticThreshold{12};
static std::atomic<int> g_monitorMode{kMonitorModeAll};

static std::atomic<int> g_blurCursor{1};
static std::atomic<int> g_opacity{50};
static std::atomic<int> g_trailMs{25};
static std::atomic<int> g_drawSpeedCm{29};
static std::atomic<int> g_hideWhenFast{1};
static std::atomic<int> g_hideSpeedCm{30};
static std::atomic<int> g_pauseInFullscreen{1};

static CRITICAL_SECTION g_gate;
static Sample g_hist[kMaxSamples];
static int g_histN = 0;
static HCURSOR g_curHandle = nullptr;
static bool g_curVisible = false;
static bool g_hideWanted = false;
static int g_monCursor = 32;

static std::atomic<int> g_monGap{7};
static std::atomic<bool> g_blankActive{false};
static std::atomic<bool> g_drawFailed{false};
static std::atomic<bool> g_monStale{false};
static std::atomic<bool> g_spritesStale{false};
static std::atomic<bool> g_displayStale{false};
static std::atomic<bool> g_recheck{false};
static std::atomic<bool> g_paused{false};
static std::atomic<bool> g_drawingCursor{false};
static std::atomic<bool> g_zOrderDirty{false};
static std::atomic<HCURSOR> g_pictureOf{nullptr};
static std::atomic<bool> g_stop{false};
static std::atomic<HWND> g_controlWnd{nullptr};

static HANDLE g_moved = nullptr;
static HANDLE g_mouseWake = nullptr;
static HANDLE g_hideChanged = nullptr;
static HANDLE g_ready = nullptr;
static HANDLE g_threads[3] = {};
static LARGE_INTEGER g_freq = {};
static LARGE_INTEGER g_start = {};
static int g_ownIntegrity = 0;
static WCHAR g_hiddenKey[256] = L"cursorsHidden";
static UINT g_shellHookMsg = 0;
static bool g_captureExcludeSupported = true;
static bool g_loggedAffinityError = false;

static LONGLONG NowMs() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - g_start.QuadPart) * 1000 / g_freq.QuadPart;
}

static double NowSec() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (double)(t.QuadPart - g_start.QuadPart) / (double)g_freq.QuadPart;
}

static double Dist(Sample a, Sample b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

static int ClampInt(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static double ClampDouble(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static void LoadSettings() {
    g_enableScreenBlur = Wh_GetIntSetting(L"enableScreenBlur") != 0;
    g_blurStrength = ClampInt(Wh_GetIntSetting(L"blurStrength"), 1, 100);
    g_screenTrailMs = ClampInt(Wh_GetIntSetting(L"screenTrailMs"), 8, 200);
    g_staticThreshold = ClampInt(Wh_GetIntSetting(L"staticThreshold"), 1, 40);

    PCWSTR blurMode = Wh_GetStringSetting(L"blurMode");
    g_blurMode = (blurMode && wcscmp(blurMode, L"trail") == 0)
                     ? kBlurModeTrail
                     : kBlurModeAccumulation;
    if (blurMode) Wh_FreeStringSetting(blurMode);

    int prevMonMode = g_monitorMode.load();
    PCWSTR monMode = Wh_GetStringSetting(L"monitorMode");
    int newMonMode = (monMode && wcscmp(monMode, L"primary") == 0)
                         ? kMonitorModePrimary
                         : kMonitorModeAll;
    if (monMode) Wh_FreeStringSetting(monMode);
    g_monitorMode = newMonMode;
    if (newMonMode != prevMonMode) g_displayStale = true;

    g_blurCursor = Wh_GetIntSetting(L"blurCursor") != 0;
    g_opacity = ClampInt(Wh_GetIntSetting(L"trailOpacity"), 1, 100);
    g_trailMs = ClampInt(Wh_GetIntSetting(L"trailMs"), 10, 150);
    g_drawSpeedCm = ClampInt(Wh_GetIntSetting(L"drawSpeed"), 0, 50);
    g_hideWhenFast = Wh_GetIntSetting(L"hideWhenFast") != 0;
    g_hideSpeedCm = ClampInt(Wh_GetIntSetting(L"hideSpeed"), 20, 300);
    g_pauseInFullscreen = Wh_GetIntSetting(L"pauseInFullscreen") != 0;
}

static void EnablePerMonitorDpiAwareness() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using SetCtx_t = BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT);
        auto fn = (SetCtx_t)GetProcAddress(user32, "SetProcessDpiAwarenessContext");
        if (fn && fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) return;
    }
    SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);
}

static int RefreshRate(HMONITOR mon) {
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(mon, &mi) &&
        EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1) {
        return dm.dmDisplayFrequency;
    }
    return 60;
}

static double PixelsPerCm(HMONITOR mon, UINT dpi) {
    double fallback = dpi / 2.54 < 20.0 ? 20.0 : dpi / 2.54;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return fallback;
    HDC dc = CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr);
    if (!dc) return fallback;
    int mm = GetDeviceCaps(dc, HORZSIZE);
    int px = GetDeviceCaps(dc, HORZRES);
    DeleteDC(dc);
    return (mm >= 150 && mm <= 2500 && px >= 320) ? px / (mm / 10.0) : fallback;
}

static bool FullscreenAppRunning() {
    QUERY_USER_NOTIFICATION_STATE s;
    return SHQueryUserNotificationState(&s) == S_OK &&
           (s == QUNS_RUNNING_D3D_FULL_SCREEN || s == QUNS_PRESENTATION_MODE);
}

static int PointerSize() {
    DWORD size = 0;
    DWORD len = sizeof(size);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors",
                     L"CursorBaseSize", RRF_RT_REG_DWORD, nullptr, &size,
                     &len) == ERROR_SUCCESS &&
        size >= 32 && size <= 256) {
        return (int)size;
    }
    return 32;
}

static void ReloadCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
}

static void BuildHiddenKey() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return;
    alignas(TOKEN_USER) BYTE buf[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_USER)];
    DWORD len = 0;
    LPWSTR sid = nullptr;
    if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len) &&
        ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        swprintf_s(g_hiddenKey, L"cursorsHidden_%s", sid);
        LocalFree(sid);
    }
    CloseHandle(token);
}

static void SetBlank(bool on) {
    g_blankActive = on;
    Wh_SetIntValue(g_hiddenKey, on ? 1 : 0);
}

static int Integrity(HANDLE process) {
    int level = -1;
    HANDLE token = nullptr;
    if (OpenProcessToken(process, TOKEN_QUERY, &token)) {
        alignas(TOKEN_MANDATORY_LABEL) BYTE buf[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_MANDATORY_LABEL)];
        DWORD len = 0;
        if (GetTokenInformation(token, TokenIntegrityLevel, buf, sizeof(buf), &len)) {
            PSID sid = ((TOKEN_MANDATORY_LABEL*)buf)->Label.Sid;
            level = (int)*GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
        }
        CloseHandle(token);
    }
    return level;
}

static bool HigherRights(HWND w) {
    DWORD pid = 0;
    if (!w || !GetWindowThreadProcessId(w, &pid)) return false;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return true;
    int level = Integrity(p);
    CloseHandle(p);
    return level < 0 || level > g_ownIntegrity;
}

// ============================================================================
// Cursor Sampler & Hider Threads
// ============================================================================

static DWORD WINAPI SampleThread(void*) {
    RECT monRect = {};
    HWND lastFront = nullptr;
    int pointerSize = 0;
    POINT lastPt = {LONG_MIN, LONG_MIN};
    UINT mainDpi = 96;
    double mainPxPerCm = 0.0;
    double hidePxPerCm = 38.0;
    LONGLONG lastMove = 0;
    LONGLONG lastFast = 0;
    LONGLONG lastDrawn = 0;
    LONGLONG lastLook = -1000;
    LONGLONG crossedAt = 0;
    bool paused = false;
    bool timerHigh = false;
    bool adminFront = false;
    bool fastEnough = false;

    while (!g_stop) {
        bool forced = g_recheck.exchange(false);
        LONGLONG t = NowMs();
        if (forced || t - lastLook >= 500) {
            lastLook = t;
            HWND front = GetForegroundWindow();
            bool frontChanged = (front != lastFront);
            if (frontChanged) {
                lastFront = front;
                bool admin = HigherRights(front);
                if (admin != adminFront) {
                    Wh_Log(L"Administrator window in front: %d", admin);
                }
                adminFront = admin;
                g_zOrderDirty = true;
            }
            if (forced || frontChanged || paused || t - lastMove < 1000) {
                bool was = paused;
                paused = g_pauseInFullscreen && FullscreenAppRunning();
                g_paused = paused;
                if (paused != was) {
                    Wh_Log(L"Paused for fullscreen app: %d", paused);
                    if (HWND cw = g_controlWnd.load()) {
                        PostMessageW(cw, WM_APP_PAUSED, paused ? 1 : 0, 0);
                    }
                    SetEvent(g_moved);
                }
            }
        }

        if (paused) {
            EnterCriticalSection(&g_gate);
            g_curVisible = false;
            g_histN = 0;
            if (g_hideWanted) {
                g_hideWanted = false;
                SetEvent(g_hideChanged);
            }
            LeaveCriticalSection(&g_gate);
            g_drawingCursor = false;
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            WaitForSingleObject(g_mouseWake, 300);
            continue;
        }

        if (!g_blurCursor) {
            EnterCriticalSection(&g_gate);
            g_histN = 0;
            if (g_hideWanted) {
                g_hideWanted = false;
                SetEvent(g_hideChanged);
            }
            LeaveCriticalSection(&g_gate);
            g_drawingCursor = false;
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            WaitForSingleObject(g_mouseWake, 250);
            continue;
        }

        CURSORINFO ci = {};
        ci.cbSize = sizeof(ci);
        bool showing = GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING);
        bool stale = showing && g_monStale.exchange(false);
        bool resized = false;
        if (showing && (ci.ptScreenPos.x != lastPt.x || ci.ptScreenPos.y != lastPt.y)) {
            if (pointerSize && NowMs() - lastMove >= 1000) {
                int size = PointerSize();
                resized = (size != pointerSize);
                pointerSize = size;
            }
            lastPt = ci.ptScreenPos;
        }

        bool newMon = showing && (stale || resized || !PtInRect(&monRect, ci.ptScreenPos));
        int monCursor = 32;
        if (newMon) {
            HMONITOR mon = MonitorFromPoint(ci.ptScreenPos, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(mon, &mi)) monRect = mi.rcMonitor;
            UINT dpi = 96;
            UINT dy = 96;
            GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy);
            if (stale || !pointerSize) pointerSize = PointerSize();
            monCursor = MulDiv(pointerSize, GetSystemMetricsForDpi(SM_CXCURSOR, dpi), 32);
            int hz = RefreshRate(mon);
            if (stale || mainPxPerCm <= 0.0) {
                POINT origin = {0, 0};
                HMONITOR mainMon = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
                GetDpiForMonitor(mainMon, MDT_EFFECTIVE_DPI, &mainDpi, &dy);
                mainPxPerCm = PixelsPerCm(mainMon, mainDpi);
            }
            hidePxPerCm = mainPxPerCm * dpi / mainDpi;
            g_monGap = 500 / hz > 3 ? 500 / hz : 3;
        }

        EnterCriticalSection(&g_gate);
        if (!showing) {
            g_curVisible = false;
            g_histN = 0;
            if (g_hideWanted) {
                g_hideWanted = false;
                SetEvent(g_hideChanged);
            }
        } else {
            g_curVisible = true;
            if (!g_blankActive) g_curHandle = ci.hCursor;
            bool changed = (g_histN == 0) ||
                           (g_hist[g_histN - 1].x != ci.ptScreenPos.x) ||
                           (g_hist[g_histN - 1].y != ci.ptScreenPos.y);

            bool jumped = false;
            if (changed && g_histN) {
                int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
                int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
                int dx = abs(ci.ptScreenPos.x - g_hist[g_histN - 1].x);
                int dy = abs(ci.ptScreenPos.y - g_hist[g_histN - 1].y);
                jumped = (dx * 5 > vw * 2) || (dy * 5 > vh * 2);
            }

            if (newMon) {
                g_histN = 0;
                g_monCursor = monCursor;
            } else if (jumped) {
                g_histN = 0;
            }

            LONGLONG now = NowMs();
            if (changed && g_histN && g_hist[g_histN - 1].t == now) {
                g_hist[g_histN - 1].x = ci.ptScreenPos.x;
                g_hist[g_histN - 1].y = ci.ptScreenPos.y;
            } else if (changed || g_histN == 0 || now - g_hist[g_histN - 1].t >= 4) {
                if (g_histN == kMaxSamples) {
                    memmove(g_hist, g_hist + 1, (kMaxSamples - 1) * sizeof(Sample));
                    g_histN--;
                }
                g_hist[g_histN++] = {ci.ptScreenPos.x, ci.ptScreenPos.y, now};
            }
            if (changed) {
                if (now - lastMove >= 1000) lastLook = -1000;
                lastMove = now;
            }

            int drop = 0;
            while (g_histN - drop > 1 && now - g_hist[drop].t > g_trailMs) drop++;
            if (drop) {
                memmove(g_hist, g_hist + drop, (g_histN - drop) * sizeof(Sample));
                g_histN -= drop;
            }

            LONGLONG dt = g_hist[g_histN - 1].t - g_hist[0].t;
            int j = g_histN - 1;
            while (j > 0 && now - g_hist[j - 1].t <= kShowWindowMs) j--;
            double path = 0.0;
            double recentPath = 0.0;
            for (int i = 1; i < g_histN; i++) {
                double d = Dist(g_hist[i - 1], g_hist[i]);
                path += d;
                if (i > j) recentPath += d;
            }

            double speed = dt >= 4 ? path * 1000.0 / dt : 0.0;
            double drawAt = g_drawSpeedCm * hidePxPerCm * (fastEnough ? 0.5 : 1.0);
            bool want = g_histN > 1 && (g_drawSpeedCm == 0 || (dt >= 4 && speed >= drawAt));
            if (want == fastEnough || g_histN < 2 || g_drawSpeedCm == 0) {
                crossedAt = 0;
                fastEnough = want;
            } else if (!crossedAt) {
                crossedAt = now;
            } else if (now - crossedAt >= 16) {
                crossedAt = 0;
                fastEnough = want;
            }

            bool wasHidden = g_hideWanted;
            if (!g_hideWhenFast || g_drawFailed || !g_blurCursor) {
                g_hideWanted = false;
            } else if (dt >= 8) {
                double hide = g_hideSpeedCm * hidePxPerCm;
                LONGLONG recentDt = now - g_hist[j].t;
                double recent = recentDt >= 4 ? recentPath * 1000.0 / recentDt : speed;
                if (speed > hide) {
                    g_hideWanted = true;
                    lastFast = now;
                } else if (g_hideWanted && recent < hide * 0.5 && now - lastFast > kHoldMs) {
                    g_hideWanted = false;
                }
            }
            if (g_hideWanted && now - lastMove > kHoldMs + kShowWindowMs) {
                g_hideWanted = false;
            }
            if (g_hideWanted != wasHidden) SetEvent(g_hideChanged);

            g_drawingCursor = fastEnough || g_hideWanted;
            if ((changed || g_hideWanted != wasHidden) && g_drawingCursor) {
                lastDrawn = now;
                SetEvent(g_moved);
            }
        }
        bool hidden = g_hideWanted;
        LeaveCriticalSection(&g_gate);

        if (NowMs() - lastDrawn < g_trailMs + 40 || hidden) {
            if (!timerHigh) {
                timeBeginPeriod(1);
                timerHigh = true;
            }
            WaitForSingleObject(g_mouseWake, hidden ? 2 : 10);
        } else {
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            if (fastEnough) {
                fastEnough = false;
                g_drawingCursor = false;
                crossedAt = 0;
            }
            DWORD poll = INFINITE;
            if (adminFront) poll = (NowMs() - lastMove < 1000) ? 10 : 100;
            WaitForSingleObject(g_mouseWake, poll);
        }
    }

    if (timerHigh) timeEndPeriod(1);
    return 0;
}

static DWORD WINAPI HideThread(void*) {
    static const UINT kIds[] = {32512, 32513, 32515, 32516, 32642, 32643, 32644,
                                32645, 32646, 32648, 32649, 32651, 32671, 32672};
    BYTE andMask[128];
    BYTE xorMask[128];
    memset(andMask, 0xFF, sizeof(andMask));
    memset(xorMask, 0, sizeof(xorMask));

    while (!g_stop) {
        EnterCriticalSection(&g_gate);
        bool want = g_hideWanted;
        HCURSOR cur = g_curHandle;
        LeaveCriticalSection(&g_gate);

        if (want && !g_blankActive && g_pictureOf == cur) {
            SetBlank(true);
            for (UINT id : kIds) {
                HCURSOR c = CreateCursor(nullptr, 0, 0, 32, 32, andMask, xorMask);
                if (c && !SetSystemCursor(c, id)) DestroyCursor(c);
            }
        } else if (!want && g_blankActive) {
            ReloadCursors();
            SetBlank(false);
        }
        WaitForSingleObject(g_hideChanged, INFINITE);
    }

    if (g_blankActive) {
        ReloadCursors();
        SetBlank(false);
    }
    return 0;
}

// ============================================================================
// Cursor Sprite Extraction (Engine thread only)
// ============================================================================

static struct {
    HCURSOR h;
    int size;
    Sprite* sp;
} g_sprites[kMaxSprites];
static int g_nSprites = 0;
static int g_nextId = 0;

static struct {
    HCURSOR h;
    LONGLONG t;
} g_empties[kMaxSprites];
static int g_nEmpties = 0;
static Sprite* g_lastSprite = nullptr;

static const struct {
    WORD id;
    PCWSTR name;
} kStandardCursors[] = {
    {32512, L"Arrow"},       {32513, L"IBeam"},     {32514, L"Wait"},
    {32515, L"Crosshair"},   {32516, L"UpArrow"},   {32631, L"NWPen"},
    {32642, L"SizeNWSE"},    {32643, L"SizeNESW"},  {32644, L"SizeWE"},
    {32645, L"SizeNS"},      {32646, L"SizeAll"},   {32648, L"No"},
    {32649, L"Hand"},        {32650, L"AppStarting"}, {32651, L"Help"},
    {32671, L"Pin"},         {32672, L"Person"},
};

static HCURSOR AtSize(HCURSOR h, int size) {
    for (const auto& c : kStandardCursors) {
        if (LoadCursorW(nullptr, MAKEINTRESOURCEW(c.id)) != h) continue;
        WCHAR path[MAX_PATH];
        DWORD len = sizeof(path);
        HANDLE loaded = nullptr;
        if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", c.name,
                         RRF_RT_REG_SZ, nullptr, path, &len) == ERROR_SUCCESS &&
            path[0]) {
            loaded = LoadImageW(nullptr, path, IMAGE_CURSOR, size, size, LR_LOADFROMFILE);
        }
        if (!loaded) {
            loaded = LoadImageW(nullptr, MAKEINTRESOURCEW(c.id), IMAGE_CURSOR, size, size, 0);
        }
        if (loaded) return (HCURSOR)loaded;
        break;
    }
    return (HCURSOR)CopyImage(h, IMAGE_CURSOR, size, size, 0);
}

static bool CursorInfo(HCURSOR h, int* w, int* ht, POINT* hot) {
    ICONINFO ii;
    if (!GetIconInfo(h, &ii)) return false;
    BITMAP bm = {};
    GetObjectW(ii.hbmColor ? ii.hbmColor : ii.hbmMask, sizeof(bm), &bm);
    *w = bm.bmWidth;
    *ht = ii.hbmColor ? bm.bmHeight : bm.bmHeight / 2;
    *hot = {(LONG)ii.xHotspot, (LONG)ii.yHotspot};
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return true;
}

static Sprite* GrabSprite(HCURSOR h, int size, bool* empty) {
    *empty = false;
    if (size > 256) size = 256;
    int w = 0, ht = 0;
    POINT hot = {};
    if (!CursorInfo(h, &w, &ht, &hot)) return nullptr;

    HCURSOR sized = (w != size) ? AtSize(h, size) : nullptr;
    if (sized && CursorInfo(sized, &w, &ht, &hot)) h = sized;
    if (w <= 0 || ht <= 0 || w > 256 || ht > 256) {
        if (sized) DestroyCursor(sized);
        return nullptr;
    }

    int n = w * ht;
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -ht, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    Sprite* sp = dib ? (Sprite*)malloc(sizeof(Sprite) + (size_t)n * 4) : nullptr;
    if (sp) {
        HGDIOBJ old = SelectObject(dc, dib);
        UINT32* px = (UINT32*)(sp + 1);
        UINT32* onWhite = (UINT32*)bits;
        memset(bits, 0, (size_t)n * 4);
        DrawIconEx(dc, 0, 0, h, w, ht, 0, nullptr, DI_NORMAL);
        GdiFlush();
        memcpy(px, bits, (size_t)n * 4);
        memset(bits, 0xFF, (size_t)n * 4);
        DrawIconEx(dc, 0, 0, h, w, ht, 0, nullptr, DI_NORMAL);
        GdiFlush();
        bool any = false;
        for (int i = 0; i < n; i++) {
            UINT32 b = px[i];
            int a = 255 - ((int)((onWhite[i] >> 8) & 255) - (int)((b >> 8) & 255));
            a = ClampInt(a, 0, 255);
            UINT32 r = (b >> 16) & 255;
            UINT32 g = (b >> 8) & 255;
            UINT32 bl = b & 255;
            UINT32 ua = (UINT32)a;
            px[i] = (ua << 24) | ((r < ua ? r : ua) << 16) |
                    ((g < ua ? g : ua) << 8) | (bl < ua ? bl : ua);
            any |= (a != 0);
        }
        SelectObject(dc, old);
        *sp = {w, ht, (int)hot.x, (int)hot.y, ++g_nextId, px};
        if (!any) {
            free(sp);
            sp = nullptr;
            *empty = true;
        }
    }
    if (dib) DeleteObject(dib);
    if (dc) DeleteDC(dc);
    if (sized) DestroyCursor(sized);
    return sp;
}

static void FreeSprites() {
    for (int i = 0; i < g_nSprites; i++) free(g_sprites[i].sp);
    g_nSprites = 0;
    g_nEmpties = 0;
    g_lastSprite = nullptr;
}

static bool IsEmptyCursor(HCURSOR h) {
    for (int i = 0; i < g_nEmpties; i++) {
        if (g_empties[i].h == h) {
            if (NowMs() - g_empties[i].t < 2000) return true;
            g_empties[i] = g_empties[--g_nEmpties];
            return false;
        }
    }
    return false;
}

static Sprite* GetSprite(HCURSOR h, int size) {
    for (int i = 0; i < g_nSprites; i++) {
        if (g_sprites[i].h == h && g_sprites[i].size == size) return g_sprites[i].sp;
    }
    if (IsEmptyCursor(h)) return nullptr;
    bool hiddenBefore = g_blankActive;
    bool empty = false;
    Sprite* sp = GrabSprite(h, size, &empty);
    if (sp && g_blankActive) {
        free(sp);
        sp = nullptr;
    }
    if (sp) {
        if (g_nSprites == kMaxSprites) FreeSprites();
        g_sprites[g_nSprites++] = {h, size, sp};
    }
    if (empty && !hiddenBefore && !g_blankActive) {
        if (g_nEmpties == kMaxSprites) g_nEmpties = 0;
        g_empties[g_nEmpties++] = {h, NowMs()};
    }
    return sp;
}

struct CursorFrame {
    bool active = false;
    const Sprite* sp = nullptr;
    int sw = 0;
    int sh = 0;
    RECT bounds = {};
    Copy copies[kCopyBuf] = {};
    int count = 0;
};

static CursorFrame BuildCursorFrame() {
    CursorFrame out;
    if (!g_blurCursor) return out;

    static Sample pts[kMaxSamples];
    int np = 0;
    int size = 32;
    HCURSOR handle = nullptr;
    bool visible = false;

    EnterCriticalSection(&g_gate);
    visible = g_curVisible;
    handle = g_curHandle;
    size = g_monCursor;
    np = g_histN;
    if (np > 0) memcpy(pts, g_hist, (size_t)np * sizeof(Sample));
    LeaveCriticalSection(&g_gate);

    if (!visible || np < 2 || !g_drawingCursor) return out;

    if (g_spritesStale && !g_blankActive) {
        g_spritesStale = false;
        FreeSprites();
    }

    Sprite* sp = nullptr;
    if (g_blankActive) {
        sp = g_lastSprite;
    } else {
        if (IsEmptyCursor(handle)) return out;
        sp = GetSprite(handle, size);
        if (sp) {
            g_lastSprite = sp;
            if (g_pictureOf != handle) {
                g_pictureOf = handle;
                SetEvent(g_hideChanged);
            }
        } else {
            sp = g_lastSprite;
        }
    }
    if (!sp) return out;

    Sample last = pts[np - 1];
    bool anyMove = false;
    for (int i = 0; i < np && !anyMove; i++) {
        anyMove = (pts[i].x != last.x || pts[i].y != last.y);
    }
    if (!anyMove) return out;

    double f = (double)size / (double)sp->w;
    int sw = size;
    int sh = (int)lround(sp->h * f);
    int hx = (int)lround(sp->hx * f);
    int hy = (int)lround(sp->hy * f);

    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    double total = 0.0;
    for (int i = 0; i < np; i++) {
        if (pts[i].x - hx < minX) minX = pts[i].x - hx;
        if (pts[i].y - hy < minY) minY = pts[i].y - hy;
        if (pts[i].x - hx + sw > maxX) maxX = pts[i].x - hx + sw;
        if (pts[i].y - hy + sh > maxY) maxY = pts[i].y - hy + sh;
        if (i > 0) total += Dist(pts[i - 1], pts[i]);
    }

    double step = total / kMaxCopies > 1.0 ? total / kMaxCopies : 1.0;
    double cover = kCoverPx * size / 32.0;
    double peak = g_opacity / 100.0;
    double trail = (double)g_trailMs.load();
    LONGLONG now = NowMs();

    int n = 0;
    for (int i = 1; i < np && n < kCopyBuf; i++) {
        Sample a = pts[i - 1];
        Sample b = pts[i];
        double dx = b.x - a.x;
        double dy = b.y - a.y;
        double d = sqrt(dx * dx + dy * dy);
        if (d < 0.5) continue;
        int k = (int)(d / step);
        if (k < 1) k = 1;
        for (int c = 0; c < k && n < kCopyBuf; c++) {
            double t = (double)c / (double)k;
            double age = (now - (a.t + (b.t - a.t) * t)) / trail;
            if (age >= 1.0) continue;
            double life = 1.0 - age * age;
            double target = peak * life;
            double overlap = cover / step;
            double alpha = (overlap > 1.0) ? (1.0 - pow(1.0 - target, 1.0 / overlap)) : target;
            if (alpha * 255.0 < 0.5) continue;
            out.copies[n++] = {
                (float)(a.x + dx * t - hx),
                (float)(a.y + dy * t - hy),
                alpha > 1.0 ? 1.0f : (float)alpha,
            };
        }
    }

    if (n == 0) return out;
    out.active = true;
    out.sp = sp;
    out.sw = sw;
    out.sh = sh;
    out.bounds = {minX, minY, maxX, maxY};
    out.count = n;
    return out;
}

// ============================================================================
// GPU Full-Screen Motion Blur Engine (D3D11 + DXGI Duplication + DComp)
// ============================================================================

struct AdapterContext {
    LUID luid = {};
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDCompositionDevice> dcomp;

    ComPtr<ID3D11VertexShader> fullscreenVS;
    ComPtr<ID3D11PixelShader> updateHistPS;
    ComPtr<ID3D11PixelShader> compositePS;
    ComPtr<ID3D11VertexShader> cursorVS;
    ComPtr<ID3D11PixelShader> cursorPS;
    ComPtr<ID3D11InputLayout> cursorLayout;

    ComPtr<ID3D11Buffer> updateCB;
    ComPtr<ID3D11Buffer> compositeCB;
    ComPtr<ID3D11Buffer> cursorVB;
    ComPtr<ID3D11SamplerState> linearSampler;
    ComPtr<ID3D11BlendState> opaqueBlend;
    ComPtr<ID3D11BlendState> premulBlend;

    int uploadedSpriteId = 0;
    ComPtr<ID3D11Texture2D> cursorTex;
    ComPtr<ID3D11ShaderResourceView> cursorSrv;
};

struct MonitorEngine {
    size_t adapterIdx = 0;
    ComPtr<IDXGIOutput1> output1;
    ComPtr<IDXGIOutputDuplication> dup;

    HWND hwnd = nullptr;
    RECT monRect = {};
    int monW = 0;
    int monH = 0;
    int refreshHz = 60;
    DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;

    ComPtr<IDXGISwapChain1> swapChain;
    ComPtr<ID3D11RenderTargetView> backRtv;
    ComPtr<IDCompositionTarget> dcompTarget;
    ComPtr<IDCompositionVisual> dcompVisual;

    int texW = 0;
    int texH = 0;
    DXGI_FORMAT texFormat = DXGI_FORMAT_UNKNOWN;
    ComPtr<ID3D11Texture2D> currTex;
    ComPtr<ID3D11ShaderResourceView> currSrv;
    ComPtr<ID3D11Texture2D> histTex[2];
    ComPtr<ID3D11ShaderResourceView> histSrv[2];
    ComPtr<ID3D11RenderTargetView> histRtv[2];
    int histIdx = 0;

    bool hasFrame = false;
    bool hasHistory = false;
    bool screenActive = false;
    bool shown = false;
    bool wasIdle = true;
    double lastDesktopUpdateSec = 0.0;
    double lastRenderSec = 0.0;
};

static std::vector<AdapterContext> g_adapters;
static std::vector<MonitorEngine> g_monitors;
static double g_nextRebuildAttemptSec = 0.0;

static bool CompileShader(const char* src, const char* entry, const char* profile,
                          ComPtr<ID3DBlob>& blob) {
    ComPtr<ID3DBlob> err;
    HRESULT hr = D3DCompile(src, strlen(src), nullptr, nullptr, nullptr, entry,
                            profile, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0,
                            blob.GetAddressOf(), err.GetAddressOf());
    if (FAILED(hr)) {
        if (err && err->GetBufferPointer()) {
            Wh_Log(L"Shader compile failed (%S %S): %S", entry, profile,
                   (const char*)err->GetBufferPointer());
        } else {
            Wh_Log(L"Shader compile failed (%S %S): 0x%08lX", entry, profile, hr);
        }
        return false;
    }
    return true;
}

static bool InitAdapterResources(AdapterContext& a) {
    ComPtr<ID3DBlob> vsFull, psUpdate, psComp, vsCur, psCur;
    if (!CompileShader(kFullscreenVS, "main", "vs_4_0", vsFull) ||
        !CompileShader(kUpdateHistPS, "main", "ps_4_0", psUpdate) ||
        !CompileShader(kCompositePS, "main", "ps_4_0", psComp) ||
        !CompileShader(kCursorVS, "main", "vs_4_0", vsCur) ||
        !CompileShader(kCursorPS, "main", "ps_4_0", psCur)) {
        return false;
    }

    if (FAILED(a.device->CreateVertexShader(vsFull->GetBufferPointer(),
                                            vsFull->GetBufferSize(), nullptr,
                                            a.fullscreenVS.GetAddressOf())) ||
        FAILED(a.device->CreatePixelShader(psUpdate->GetBufferPointer(),
                                           psUpdate->GetBufferSize(), nullptr,
                                           a.updateHistPS.GetAddressOf())) ||
        FAILED(a.device->CreatePixelShader(psComp->GetBufferPointer(),
                                           psComp->GetBufferSize(), nullptr,
                                           a.compositePS.GetAddressOf())) ||
        FAILED(a.device->CreateVertexShader(vsCur->GetBufferPointer(),
                                            vsCur->GetBufferSize(), nullptr,
                                            a.cursorVS.GetAddressOf())) ||
        FAILED(a.device->CreatePixelShader(psCur->GetBufferPointer(),
                                           psCur->GetBufferSize(), nullptr,
                                           a.cursorPS.GetAddressOf()))) {
        return false;
    }

    D3D11_INPUT_ELEMENT_DESC layoutDesc[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
    };
    if (FAILED(a.device->CreateInputLayout(layoutDesc, ARRAYSIZE(layoutDesc),
                                           vsCur->GetBufferPointer(),
                                           vsCur->GetBufferSize(),
                                           a.cursorLayout.GetAddressOf()))) {
        return false;
    }

    auto makeCB = [&](UINT bytes, ComPtr<ID3D11Buffer>& buf) {
        D3D11_BUFFER_DESC bd = {};
        bd.ByteWidth = (bytes + 15u) & ~15u;
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        return SUCCEEDED(a.device->CreateBuffer(&bd, nullptr, buf.GetAddressOf()));
    };
    if (!makeCB(sizeof(UpdateCB), a.updateCB) ||
        !makeCB(sizeof(CompositeCB), a.compositeCB)) {
        return false;
    }

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.ByteWidth = (UINT)(kCopyBuf * 6 * sizeof(CursorVertex));
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(a.device->CreateBuffer(&vbDesc, nullptr, a.cursorVB.GetAddressOf()))) {
        return false;
    }

    D3D11_SAMPLER_DESC sd = {};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(a.device->CreateSamplerState(&sd, a.linearSampler.GetAddressOf()))) {
        return false;
    }

    D3D11_BLEND_DESC opaque = {};
    opaque.RenderTarget[0].BlendEnable = FALSE;
    opaque.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(a.device->CreateBlendState(&opaque, a.opaqueBlend.GetAddressOf()))) {
        return false;
    }

    D3D11_BLEND_DESC premul = {};
    premul.RenderTarget[0].BlendEnable = TRUE;
    premul.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    premul.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    premul.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    premul.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    premul.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    premul.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    premul.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(a.device->CreateBlendState(&premul, a.premulBlend.GetAddressOf()))) {
        return false;
    }

    return true;
}

static size_t GetOrCreateAdapter(IDXGIAdapter1* dxgiAdapter, const LUID& luid, bool* ok) {
    *ok = false;
    for (size_t i = 0; i < g_adapters.size(); i++) {
        if (g_adapters[i].luid.LowPart == luid.LowPart &&
            g_adapters[i].luid.HighPart == luid.HighPart) {
            *ok = true;
            return i;
        }
    }

    AdapterContext a;
    a.luid = luid;

    static const D3D_FEATURE_LEVEL kLevels[] = {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
    };
    D3D_FEATURE_LEVEL gotLevel = D3D_FEATURE_LEVEL_11_0;
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

    HRESULT hr = D3D11CreateDevice(dxgiAdapter, D3D_DRIVER_TYPE_UNKNOWN, nullptr,
                                   flags, kLevels, ARRAYSIZE(kLevels),
                                   D3D11_SDK_VERSION, a.device.GetAddressOf(),
                                   &gotLevel, a.ctx.GetAddressOf());
    if (FAILED(hr)) {
        Wh_Log(L"D3D11CreateDevice failed: 0x%08lX", hr);
        return 0;
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    if (FAILED(a.device->QueryInterface(__uuidof(IDXGIDevice), (void**)dxgiDevice.GetAddressOf()))) {
        Wh_Log(L"QueryInterface(IDXGIDevice) failed");
        return 0;
    }

    // Keep latency low for responsive screen blur.
    ComPtr<IDXGIDevice1> dxgiDevice1;
    if (SUCCEEDED(dxgiDevice->QueryInterface(__uuidof(IDXGIDevice1), (void**)dxgiDevice1.GetAddressOf()))) {
        dxgiDevice1->SetMaximumFrameLatency(1);
    }

    hr = DCompositionCreateDevice(dxgiDevice.Get(), __uuidof(IDCompositionDevice),
                                  (void**)a.dcomp.GetAddressOf());
    if (FAILED(hr)) {
        Wh_Log(L"DCompositionCreateDevice failed: 0x%08lX", hr);
        return 0;
    }

    if (!InitAdapterResources(a)) {
        Wh_Log(L"InitAdapterResources failed");
        return 0;
    }

    g_adapters.push_back(std::move(a));
    *ok = true;
    return g_adapters.size() - 1;
}

static void HideMonitor(MonitorEngine& m) {
    if (m.hwnd && m.shown) {
        ShowWindow(m.hwnd, SW_HIDE);
        m.shown = false;
    }
}

static void ReleaseMonitorTextures(MonitorEngine& m) {
    m.currSrv.Reset();
    m.currTex.Reset();
    for (int i = 0; i < 2; i++) {
        m.histRtv[i].Reset();
        m.histSrv[i].Reset();
        m.histTex[i].Reset();
    }
    m.texW = 0;
    m.texH = 0;
    m.texFormat = DXGI_FORMAT_UNKNOWN;
    m.hasFrame = false;
    m.hasHistory = false;
    m.screenActive = false;
    m.wasIdle = true;
}

static void ReleaseMonitor(MonitorEngine& m) {
    HideMonitor(m);
    m.dup.Reset();
    ReleaseMonitorTextures(m);
    m.dcompVisual.Reset();
    m.dcompTarget.Reset();
    m.backRtv.Reset();
    m.swapChain.Reset();
    if (m.hwnd) {
        DestroyWindow(m.hwnd);
        m.hwnd = nullptr;
    }
    m.output1.Reset();
}

static void ShutdownGpu() {
    for (auto& m : g_monitors) ReleaseMonitor(m);
    g_monitors.clear();
    g_adapters.clear();
}

static bool EnsureMonitorTextures(MonitorEngine& m, int w, int h, DXGI_FORMAT fmt) {
    if (m.currTex && m.texW == w && m.texH == h && m.texFormat == fmt) {
        return true;
    }
    ReleaseMonitorTextures(m);
    AdapterContext& a = g_adapters[m.adapterIdx];

    D3D11_TEXTURE2D_DESC curDesc = {};
    curDesc.Width = (UINT)w;
    curDesc.Height = (UINT)h;
    curDesc.MipLevels = 1;
    curDesc.ArraySize = 1;
    curDesc.Format = fmt;
    curDesc.SampleDesc = {1, 0};
    curDesc.Usage = D3D11_USAGE_DEFAULT;
    curDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    if (FAILED(a.device->CreateTexture2D(&curDesc, nullptr, m.currTex.GetAddressOf())) ||
        FAILED(a.device->CreateShaderResourceView(m.currTex.Get(), nullptr, m.currSrv.GetAddressOf()))) {
        Wh_Log(L"Failed to create currTex (%dx%d fmt=%d)", w, h, (int)fmt);
        ReleaseMonitorTextures(m);
        return false;
    }

    D3D11_TEXTURE2D_DESC histDesc = {};
    histDesc.Width = (UINT)w;
    histDesc.Height = (UINT)h;
    histDesc.MipLevels = 1;
    histDesc.ArraySize = 1;
    histDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    histDesc.SampleDesc = {1, 0};
    histDesc.Usage = D3D11_USAGE_DEFAULT;
    histDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;

    for (int i = 0; i < 2; i++) {
        if (FAILED(a.device->CreateTexture2D(&histDesc, nullptr, m.histTex[i].GetAddressOf())) ||
            FAILED(a.device->CreateShaderResourceView(m.histTex[i].Get(), nullptr, m.histSrv[i].GetAddressOf())) ||
            FAILED(a.device->CreateRenderTargetView(m.histTex[i].Get(), nullptr, m.histRtv[i].GetAddressOf()))) {
            Wh_Log(L"Failed to create histTex[%d] (%dx%d)", i, w, h);
            ReleaseMonitorTextures(m);
            return false;
        }
    }

    m.texW = w;
    m.texH = h;
    m.texFormat = fmt;
    m.histIdx = 0;
    return true;
}

static bool InitMonitorDuplication(MonitorEngine& m) {
    m.dup.Reset();
    ReleaseMonitorTextures(m);
    if (!g_enableScreenBlur || !g_captureExcludeSupported || !m.output1) return false;
    AdapterContext& a = g_adapters[m.adapterIdx];

    HRESULT hr = m.output1->DuplicateOutput(a.device.Get(), m.dup.GetAddressOf());
    if (FAILED(hr)) {
        if (hr != DXGI_ERROR_NOT_CURRENTLY_AVAILABLE && hr != E_ACCESSDENIED) {
            Wh_Log(L"DuplicateOutput failed on monitor (%ld,%ld): 0x%08lX",
                   m.monRect.left, m.monRect.top, hr);
        }
        m.dup.Reset();
        return false;
    }
    return true;
}

static bool CreateMonitorWindowAndSwapChain(MonitorEngine& m, HINSTANCE inst) {
    AdapterContext& a = g_adapters[m.adapterIdx];

    DWORD exStyle = WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                    WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
    m.hwnd = CreateWindowExW(exStyle, kOverlayWndClass, L"", WS_POPUP,
                             m.monRect.left, m.monRect.top, m.monW, m.monH,
                             nullptr, nullptr, inst, nullptr);
    if (!m.hwnd) {
        Wh_Log(L"CreateWindowExW overlay failed: %lu", GetLastError());
        return false;
    }

    // Critical: exclude our overlay from DXGI Desktop Duplication to avoid feedback loops.
    if (!SetWindowDisplayAffinity(m.hwnd, WDA_EXCLUDEFROMCAPTURE)) {
        DWORD err = GetLastError();
        if (!g_loggedAffinityError) {
            Wh_Log(L"SetWindowDisplayAffinity(WDA_EXCLUDEFROMCAPTURE) failed (%lu). "
                   L"Screen blur requires Windows 10 2004+ / Windows 11.", err);
            g_loggedAffinityError = true;
        }
        g_captureExcludeSupported = false;
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> dxgiAdapter;
    ComPtr<IDXGIFactory2> dxgiFactory;
    if (FAILED(a.device->QueryInterface(__uuidof(IDXGIDevice), (void**)dxgiDevice.GetAddressOf())) ||
        FAILED(dxgiDevice->GetAdapter(dxgiAdapter.GetAddressOf())) ||
        FAILED(dxgiAdapter->GetParent(__uuidof(IDXGIFactory2), (void**)dxgiFactory.GetAddressOf()))) {
        Wh_Log(L"Failed to get IDXGIFactory2 for swapchain");
        return false;
    }

    DXGI_SWAP_CHAIN_DESC1 scDesc = {};
    scDesc.Width = (UINT)m.monW;
    scDesc.Height = (UINT)m.monH;
    scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scDesc.SampleDesc = {1, 0};
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scDesc.BufferCount = 2;
    scDesc.Scaling = DXGI_SCALING_STRETCH;
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    scDesc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;

    HRESULT hr = dxgiFactory->CreateSwapChainForComposition(
        a.device.Get(), &scDesc, nullptr, m.swapChain.GetAddressOf());
    if (FAILED(hr)) {
        Wh_Log(L"CreateSwapChainForComposition failed: 0x%08lX", hr);
        return false;
    }

    ComPtr<ID3D11Texture2D> backBuf;
    if (FAILED(m.swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)backBuf.GetAddressOf())) ||
        FAILED(a.device->CreateRenderTargetView(backBuf.Get(), nullptr, m.backRtv.GetAddressOf()))) {
        Wh_Log(L"Failed to create swapchain backbuffer RTV");
        return false;
    }

    if (FAILED(a.dcomp->CreateTargetForHwnd(m.hwnd, TRUE, m.dcompTarget.GetAddressOf())) ||
        FAILED(a.dcomp->CreateVisual(m.dcompVisual.GetAddressOf())) ||
        FAILED(m.dcompVisual->SetContent(m.swapChain.Get())) ||
        FAILED(m.dcompTarget->SetRoot(m.dcompVisual.Get())) ||
        FAILED(a.dcomp->Commit())) {
        Wh_Log(L"DirectComposition setup failed");
        return false;
    }

    return true;
}

static bool RebuildMonitors(HINSTANCE inst) {
    ShutdownGpu();

    ComPtr<IDXGIFactory1> factory;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)factory.GetAddressOf()))) {
        Wh_Log(L"CreateDXGIFactory1 failed");
        g_nextRebuildAttemptSec = NowSec() + 1.0;
        return false;
    }

    bool primaryOnly = (g_monitorMode == kMonitorModePrimary);

    for (UINT ai = 0;; ai++) {
        ComPtr<IDXGIAdapter1> dxgiAdapter;
        if (factory->EnumAdapters1(ai, dxgiAdapter.GetAddressOf()) == DXGI_ERROR_NOT_FOUND) break;

        DXGI_ADAPTER_DESC1 aDesc = {};
        if (FAILED(dxgiAdapter->GetDesc1(&aDesc))) continue;
        if (aDesc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;

        for (UINT oi = 0;; oi++) {
            ComPtr<IDXGIOutput> output;
            if (dxgiAdapter->EnumOutputs(oi, output.GetAddressOf()) == DXGI_ERROR_NOT_FOUND) break;

            DXGI_OUTPUT_DESC oDesc = {};
            if (FAILED(output->GetDesc(&oDesc)) || !oDesc.AttachedToDesktop) continue;

            RECT r = oDesc.DesktopCoordinates;
            if (primaryOnly && !(r.left == 0 && r.top == 0)) continue;

            int mw = r.right - r.left;
            int mh = r.bottom - r.top;
            if (mw <= 0 || mh <= 0) continue;

            bool ok = false;
            size_t adapterIdx = GetOrCreateAdapter(dxgiAdapter.Get(), aDesc.AdapterLuid, &ok);
            if (!ok) continue;

            MonitorEngine m;
            m.adapterIdx = adapterIdx;
            m.monRect = r;
            m.monW = mw;
            m.monH = mh;
            m.rotation = oDesc.Rotation;
            m.refreshHz = RefreshRate(oDesc.Monitor);

            if (FAILED(output->QueryInterface(__uuidof(IDXGIOutput1), (void**)m.output1.GetAddressOf()))) {
                continue;
            }
            if (!CreateMonitorWindowAndSwapChain(m, inst)) {
                ReleaseMonitor(m);
                continue;
            }
            if (g_enableScreenBlur && g_captureExcludeSupported) {
                InitMonitorDuplication(m);
            }

            Wh_Log(L"Monitor ready: (%ld,%ld)-(%ld,%ld) %dx%d @ %dHz rot=%d dup=%d",
                   r.left, r.top, r.right, r.bottom, mw, mh, m.refreshHz,
                   (int)m.rotation, m.dup ? 1 : 0);
            g_monitors.push_back(std::move(m));
        }
    }

    if (g_monitors.empty()) {
        g_nextRebuildAttemptSec = NowSec() + 1.0;
        return false;
    }

    g_displayStale = false;
    g_nextRebuildAttemptSec = NowSec() + 0.5;
    return true;
}

static bool UploadCursorSprite(AdapterContext& a, const Sprite* sp) {
    if (!sp) return false;
    if (a.cursorTex && a.uploadedSpriteId == sp->id) return true;

    a.cursorSrv.Reset();
    a.cursorTex.Reset();

    D3D11_TEXTURE2D_DESC td = {};
    td.Width = (UINT)sp->w;
    td.Height = (UINT)sp->h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc = {1, 0};
    td.Usage = D3D11_USAGE_IMMUTABLE;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA init = {};
    init.pSysMem = sp->px;
    init.SysMemPitch = (UINT)(sp->w * 4);

    if (FAILED(a.device->CreateTexture2D(&td, &init, a.cursorTex.GetAddressOf())) ||
        FAILED(a.device->CreateShaderResourceView(a.cursorTex.Get(), nullptr, a.cursorSrv.GetAddressOf()))) {
        a.uploadedSpriteId = 0;
        return false;
    }

    a.uploadedSpriteId = sp->id;
    return true;
}

static void DrawCursorTrailOnMonitor(MonitorEngine& m, const CursorFrame& cf) {
    if (!cf.active || !cf.sp || cf.count <= 0) return;

    RECT inter = {};
    if (!IntersectRect(&inter, &m.monRect, &cf.bounds)) return;

    AdapterContext& a = g_adapters[m.adapterIdx];
    if (!UploadCursorSprite(a, cf.sp)) return;

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(a.ctx->Map(a.cursorVB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        return;
    }
    CursorVertex* v = (CursorVertex*)mapped.pData;
    float invW = 2.0f / (float)m.monW;
    float invH = 2.0f / (float)m.monH;
    float cw = (float)cf.sw;
    float ch = (float)cf.sh;
    int vc = 0;

    for (int i = 0; i < cf.count; i++) {
        float lx = cf.copies[i].x - (float)m.monRect.left;
        float ly = cf.copies[i].y - (float)m.monRect.top;
        float x0 = lx * invW - 1.0f;
        float x1 = (lx + cw) * invW - 1.0f;
        float y0 = 1.0f - ly * invH;
        float y1 = 1.0f - (ly + ch) * invH;
        float al = cf.copies[i].a;

        v[vc++] = {x0, y0, 0.0f, 0.0f, al};
        v[vc++] = {x1, y0, 1.0f, 0.0f, al};
        v[vc++] = {x0, y1, 0.0f, 1.0f, al};

        v[vc++] = {x1, y0, 1.0f, 0.0f, al};
        v[vc++] = {x1, y1, 1.0f, 1.0f, al};
        v[vc++] = {x0, y1, 0.0f, 1.0f, al};
    }
    a.ctx->Unmap(a.cursorVB.Get(), 0);

    if (vc == 0) return;

    ID3D11RenderTargetView* rtv = m.backRtv.Get();
    a.ctx->OMSetRenderTargets(1, &rtv, nullptr);

    D3D11_VIEWPORT vp = {0.0f, 0.0f, (FLOAT)m.monW, (FLOAT)m.monH, 0.0f, 1.0f};
    a.ctx->RSSetViewports(1, &vp);

    float blendFactor[4] = {};
    a.ctx->OMSetBlendState(a.premulBlend.Get(), blendFactor, 0xFFFFFFFF);

    UINT stride = sizeof(CursorVertex);
    UINT offset = 0;
    ID3D11Buffer* vb = a.cursorVB.Get();
    a.ctx->IASetInputLayout(a.cursorLayout.Get());
    a.ctx->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
    a.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    ID3D11ShaderResourceView* srv = a.cursorSrv.Get();
    ID3D11SamplerState* samp = a.linearSampler.Get();
    a.ctx->VSSetShader(a.cursorVS.Get(), nullptr, 0);
    a.ctx->PSSetShader(a.cursorPS.Get(), nullptr, 0);
    a.ctx->PSSetShaderResources(0, 1, &srv);
    a.ctx->PSSetSamplers(0, 1, &samp);

    a.ctx->Draw((UINT)vc, 0);

    ID3D11ShaderResourceView* nullSrv = nullptr;
    a.ctx->PSSetShaderResources(0, 1, &nullSrv);
}

static bool UpdateMonitorHistory(MonitorEngine& m, double dtSec, bool firstFrame) {
    AdapterContext& a = g_adapters[m.adapterIdx];
    int readIdx = m.histIdx;
    int writeIdx = 1 - readIdx;

    double trailSec = (double)g_screenTrailMs.load() / 1000.0;
    // Choose tau so that after screenTrailMs, residual trail falls to ~10% (e^-2.3).
    double tau = trailSec / 2.3;
    if (tau < 0.002) tau = 0.002;
    double decay = firstFrame ? 0.0 : exp(-ClampDouble(dtSec, 0.0005, 0.25) / tau);

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(a.ctx->Map(a.updateCB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        return false;
    }
    UpdateCB* cb = (UpdateCB*)mapped.pData;
    cb->decay = (float)decay;
    cb->firstFrame = firstFrame ? 1.0f : 0.0f;
    cb->isLinearInput = (m.texFormat == DXGI_FORMAT_R16G16B16A16_FLOAT) ? 1.0f : 0.0f;
    cb->pad = 0.0f;
    a.ctx->Unmap(a.updateCB.Get(), 0);

    ID3D11ShaderResourceView* nullSrvs[2] = {};
    a.ctx->PSSetShaderResources(0, 2, nullSrvs);

    ID3D11RenderTargetView* rtv = m.histRtv[writeIdx].Get();
    a.ctx->OMSetRenderTargets(1, &rtv, nullptr);

    D3D11_VIEWPORT vp = {0.0f, 0.0f, (FLOAT)m.texW, (FLOAT)m.texH, 0.0f, 1.0f};
    a.ctx->RSSetViewports(1, &vp);

    float blendFactor[4] = {};
    a.ctx->OMSetBlendState(a.opaqueBlend.Get(), blendFactor, 0xFFFFFFFF);
    a.ctx->IASetInputLayout(nullptr);
    a.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    ID3D11Buffer* cbuf = a.updateCB.Get();
    ID3D11SamplerState* samp = a.linearSampler.Get();
    ID3D11ShaderResourceView* srvs[2] = {m.currSrv.Get(), m.histSrv[readIdx].Get()};
    a.ctx->VSSetShader(a.fullscreenVS.Get(), nullptr, 0);
    a.ctx->PSSetShader(a.updateHistPS.Get(), nullptr, 0);
    a.ctx->PSSetConstantBuffers(0, 1, &cbuf);
    a.ctx->PSSetShaderResources(0, 2, srvs);
    a.ctx->PSSetSamplers(0, 1, &samp);

    a.ctx->Draw(3, 0);

    a.ctx->PSSetShaderResources(0, 2, nullSrvs);
    ID3D11RenderTargetView* nullRtv = nullptr;
    a.ctx->OMSetRenderTargets(1, &nullRtv, nullptr);

    m.histIdx = writeIdx;
    m.hasHistory = true;
    return true;
}

static float ComputeRotationParam(const MonitorEngine& m) {
    // Only rotate UVs if the driver delivered an unrotated panel-sized buffer.
    if (m.texW == m.monW && m.texH == m.monH) return 0.0f;
    switch (m.rotation) {
        case DXGI_MODE_ROTATION_ROTATE90:  return 1.0f;
        case DXGI_MODE_ROTATION_ROTATE180: return 2.0f;
        case DXGI_MODE_ROTATION_ROTATE270: return 3.0f;
        default:                           return 0.0f;
    }
}

static bool CompositeScreenBlur(MonitorEngine& m) {
    AdapterContext& a = g_adapters[m.adapterIdx];

    // staticThreshold: 1..40 -> linear cutoff band.
    float tLo = (float)g_staticThreshold.load() * 0.0005f;
    float tHi = tLo + 0.012f;

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(a.ctx->Map(a.compositeCB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        return false;
    }
    CompositeCB* cb = (CompositeCB*)mapped.pData;
    cb->strength = (float)g_blurStrength.load() / 100.0f;
    cb->thresholdLo = tLo;
    cb->thresholdHi = tHi;
    cb->mode = (float)g_blurMode.load();
    cb->rotation = ComputeRotationParam(m);
    cb->isLinearInput = (m.texFormat == DXGI_FORMAT_R16G16B16A16_FLOAT) ? 1.0f : 0.0f;
    cb->pad0 = 0.0f;
    cb->pad1 = 0.0f;
    a.ctx->Unmap(a.compositeCB.Get(), 0);

    ID3D11RenderTargetView* rtv = m.backRtv.Get();
    a.ctx->OMSetRenderTargets(1, &rtv, nullptr);

    D3D11_VIEWPORT vp = {0.0f, 0.0f, (FLOAT)m.monW, (FLOAT)m.monH, 0.0f, 1.0f};
    a.ctx->RSSetViewports(1, &vp);

    float blendFactor[4] = {};
    a.ctx->OMSetBlendState(a.opaqueBlend.Get(), blendFactor, 0xFFFFFFFF);
    a.ctx->IASetInputLayout(nullptr);
    a.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    ID3D11Buffer* cbuf = a.compositeCB.Get();
    ID3D11SamplerState* samp = a.linearSampler.Get();
    ID3D11ShaderResourceView* srvs[2] = {m.currSrv.Get(), m.histSrv[m.histIdx].Get()};
    a.ctx->VSSetShader(a.fullscreenVS.Get(), nullptr, 0);
    a.ctx->PSSetShader(a.compositePS.Get(), nullptr, 0);
    a.ctx->PSSetConstantBuffers(0, 1, &cbuf);
    a.ctx->PSSetShaderResources(0, 2, srvs);
    a.ctx->PSSetSamplers(0, 1, &samp);

    a.ctx->Draw(3, 0);

    ID3D11ShaderResourceView* nullSrvs[2] = {};
    a.ctx->PSSetShaderResources(0, 2, nullSrvs);
    return true;
}

static void ClearBackbufferTransparent(MonitorEngine& m) {
    AdapterContext& a = g_adapters[m.adapterIdx];
    const float clear[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    a.ctx->ClearRenderTargetView(m.backRtv.Get(), clear);
}

static bool CaptureNextDesktopFrame(MonitorEngine& m, UINT timeoutMs, double nowSec,
                                    bool* gotDesktopImage, bool* lostDeviceOrDup) {
    *gotDesktopImage = false;
    *lostDeviceOrDup = false;
    if (!m.dup) return false;

    DXGI_OUTDUPL_FRAME_INFO fi = {};
    ComPtr<IDXGIResource> res;
    HRESULT hr = m.dup->AcquireNextFrame(timeoutMs, &fi, res.GetAddressOf());
    if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
        return true;
    }
    if (FAILED(hr)) {
        if (hr == DXGI_ERROR_ACCESS_LOST || hr == DXGI_ERROR_SESSION_DISCONNECTED ||
            hr == DXGI_ERROR_INVALID_CALL || hr == DXGI_ERROR_DEVICE_REMOVED ||
            hr == DXGI_ERROR_DEVICE_RESET) {
            *lostDeviceOrDup = true;
            if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
                g_displayStale = true;
            }
        }
        return false;
    }

    bool releaseOk = true;
    if (fi.LastPresentTime.QuadPart != 0) {
        ComPtr<ID3D11Texture2D> desktopTex;
        if (SUCCEEDED(res->QueryInterface(__uuidof(ID3D11Texture2D),
                                          (void**)desktopTex.GetAddressOf()))) {
            D3D11_TEXTURE2D_DESC d = {};
            desktopTex->GetDesc(&d);
            if ((d.Format == DXGI_FORMAT_B8G8R8A8_UNORM ||
                 d.Format == DXGI_FORMAT_R16G16B16A16_FLOAT) &&
                d.Width > 0 && d.Height > 0) {
                if (EnsureMonitorTextures(m, (int)d.Width, (int)d.Height, d.Format)) {
                    AdapterContext& a = g_adapters[m.adapterIdx];
                    a.ctx->CopyResource(m.currTex.Get(), desktopTex.Get());
                    m.hasFrame = true;
                    m.lastDesktopUpdateSec = nowSec;
                    *gotDesktopImage = true;
                }
            }
        }
    }

    HRESULT rhr = m.dup->ReleaseFrame();
    if (FAILED(rhr)) {
        *lostDeviceOrDup = true;
        releaseOk = false;
    }
    return releaseOk;
}

static void EnsureOverlayTopmost(MonitorEngine& m, bool show) {
    if (!m.hwnd) return;
    UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    if (show && !m.shown) {
        flags |= SWP_SHOWWINDOW;
    }
    SetWindowPos(m.hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    if (show) m.shown = true;
}

// ============================================================================
// Control Window & Raw Input
// ============================================================================

static bool ListenToMouse(bool on) {
    HWND cw = g_controlWnd.load();
    RAWINPUTDEVICE mouse = {1, 2, on ? (DWORD)RIDEV_INPUTSINK : (DWORD)RIDEV_REMOVE,
                            on ? cw : nullptr};
    if (RegisterRawInputDevices(&mouse, 1, sizeof(mouse))) return true;
    Wh_Log(L"RegisterRawInputDevices(%d) failed: %lu", on, GetLastError());
    return false;
}

static LRESULT CALLBACK ControlWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_shellHookMsg && msg && (wp & 0x7FFF) == HSHELL_WINDOWACTIVATED) {
        g_recheck = true;
        g_zOrderDirty = true;
        SetEvent(g_mouseWake);
        return 0;
    }
    switch (msg) {
        case WM_INPUT: {
            RAWINPUT ri = {};
            UINT size = sizeof(ri);
            if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, &ri, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
                ri.header.dwType == RIM_TYPEMOUSE &&
                (ri.data.mouse.lLastX || ri.data.mouse.lLastY ||
                 (ri.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE))) {
                SetEvent(g_mouseWake);
            }
            break;
        }
        case WM_APP_PAUSED:
            ListenToMouse(!g_paused);
            return 0;
        case WM_SETTINGCHANGE:
            g_monStale = true;
            g_spritesStale = true;
            break;
        case WM_DISPLAYCHANGE:
            g_monStale = true;
            g_spritesStale = true;
            g_displayStale = true;
            SetEvent(g_moved);
            break;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static LRESULT CALLBACK OverlayWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, msg, wp, lp);
}

// ============================================================================
// Main Engine Thread (GPU Screen Blur + GPU Cursor Trail)
// ============================================================================

static DWORD WINAPI EngineThread(void*) {
    EnablePerMonitorDpiAwareness();

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW ctrlWc = {};
    ctrlWc.lpfnWndProc = ControlWndProc;
    ctrlWc.hInstance = inst;
    ctrlWc.lpszClassName = kControlWndClass;
    RegisterClassW(&ctrlWc);

    WNDCLASSW ovlWc = {};
    ovlWc.lpfnWndProc = OverlayWndProc;
    ovlWc.hInstance = inst;
    ovlWc.lpszClassName = kOverlayWndClass;
    RegisterClassW(&ovlWc);

    HWND cw = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kControlWndClass,
                              L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    g_controlWnd = cw;
    if (!cw || !ListenToMouse(true)) {
        Wh_Log(L"Could not set up control window");
        if (cw) DestroyWindow(cw);
        g_controlWnd = nullptr;
        SetEvent(g_ready);
        return 0;
    }

    g_shellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");
    RegisterShellHookWindow(cw);

    RebuildMonitors(inst);
    SetEvent(g_ready);

    bool timerHigh = false;
    bool wasPausedOrDisabled = false;
    double nextDupRetrySec = 0.0;

    while (!g_stop) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_stop) break;

        bool screenOn = (g_enableScreenBlur != 0) && g_captureExcludeSupported;
        bool cursorOn = (g_blurCursor != 0);
        bool paused = (g_paused != 0);

        if (paused || (!screenOn && !cursorOn)) {
            if (!wasPausedOrDisabled) {
                for (auto& m : g_monitors) {
                    HideMonitor(m);
                    m.dup.Reset();
                    m.screenActive = false;
                    m.wasIdle = true;
                }
                wasPausedOrDisabled = true;
            }
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            MsgWaitForMultipleObjects(1, &g_moved, FALSE, 200, QS_ALLINPUT);
            continue;
        }

        if (wasPausedOrDisabled) {
            wasPausedOrDisabled = false;
            g_displayStale = true;
        }

        double nowSec = NowSec();
        if (g_displayStale && nowSec >= g_nextRebuildAttemptSec) {
            RebuildMonitors(inst);
        } else if (g_monitors.empty() && nowSec >= g_nextRebuildAttemptSec) {
            RebuildMonitors(inst);
        }

        // Re-create lost Desktop Duplication sessions gently.
        if (screenOn && nowSec >= nextDupRetrySec) {
            bool anyMissing = false;
            for (auto& m : g_monitors) {
                if (!m.dup) {
                    anyMissing = true;
                    InitMonitorDuplication(m);
                }
            }
            if (anyMissing) nextDupRetrySec = nowSec + 0.5;
        } else if (!screenOn) {
            for (auto& m : g_monitors) {
                if (m.dup) {
                    m.dup.Reset();
                    ReleaseMonitorTextures(m);
                }
            }
        }

        CursorFrame cf = cursorOn ? BuildCursorFrame() : CursorFrame{};
        bool zDirty = g_zOrderDirty.exchange(false);
        double settleSec = std::max((double)g_screenTrailMs.load() * 2.8 / 1000.0, 0.12);

        bool anyActive = cf.active;
        size_t monCount = g_monitors.size();
        DWORD waitMs = 8;

        for (size_t i = 0; i < monCount; i++) {
            MonitorEngine& m = g_monitors[i];
            nowSec = NowSec();

            bool gotImg = false;
            bool lost = false;
            if (screenOn && m.dup) {
                UINT acqTimeout = (monCount == 1 && !m.screenActive && !cf.active) ? 6 : 0;
                CaptureNextDesktopFrame(m, acqTimeout, nowSec, &gotImg, &lost);
                if (lost) {
                    HideMonitor(m);
                    m.dup.Reset();
                    ReleaseMonitorTextures(m);
                    nextDupRetrySec = nowSec + 0.35;
                }
            }

            double sinceChange = nowSec - m.lastDesktopUpdateSec;
            bool wantScreen = screenOn && m.hasFrame && (gotImg || sinceChange < settleSec);
            RECT inter = {};
            bool wantCursor = cf.active && IntersectRect(&inter, &m.monRect, &cf.bounds);

            if (!wantScreen && !wantCursor) {
                m.screenActive = false;
                m.wasIdle = true;
                HideMonitor(m);
                continue;
            }

            anyActive = true;
            double minFrameSec = 1.0 / (double)std::max(m.refreshHz, 30);
            if (!gotImg && m.shown && (nowSec - m.lastRenderSec) < minFrameSec * 0.85) {
                double remMs = (minFrameSec - (nowSec - m.lastRenderSec)) * 1000.0;
                if (remMs > 0.0 && remMs < (double)waitMs) waitMs = (DWORD)remMs;
                continue;
            }

            double dtSec = nowSec - m.lastRenderSec;
            if (m.wasIdle || dtSec <= 0.0 || dtSec > 0.25) {
                // On wake from idle, use one frame interval so the very first frame
                // blurs smoothly against the last static desktop frame.
                dtSec = minFrameSec;
            }

            bool rendered = false;
            if (wantScreen) {
                if (!m.hasHistory) {
                    UpdateMonitorHistory(m, dtSec, true);
                } else {
                    UpdateMonitorHistory(m, dtSec, false);
                }
                if (CompositeScreenBlur(m)) {
                    rendered = true;
                    m.screenActive = true;
                    m.wasIdle = false;
                }
            } else {
                ClearBackbufferTransparent(m);
                m.screenActive = false;
                m.wasIdle = true;
                rendered = true;
            }

            if (wantCursor && rendered) {
                DrawCursorTrailOnMonitor(m, cf);
            }

            if (rendered) {
                HRESULT phr = m.swapChain->Present(0, 0);
                if (phr == DXGI_ERROR_DEVICE_REMOVED || phr == DXGI_ERROR_DEVICE_RESET) {
                    g_displayStale = true;
                    HideMonitor(m);
                } else {
                    if (!m.shown || zDirty) {
                        EnsureOverlayTopmost(m, true);
                    }
                    m.lastRenderSec = nowSec;
                }
            }

            DWORD halfMs = (DWORD)(minFrameSec * 500.0);
            if (halfMs < 2) halfMs = 2;
            if (halfMs < waitMs) waitMs = halfMs;
        }

        if (anyActive) {
            if (!timerHigh) {
                timeBeginPeriod(1);
                timerHigh = true;
            }
            MsgWaitForMultipleObjects(1, &g_moved, FALSE, waitMs, QS_ALLINPUT);
        } else {
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            MsgWaitForMultipleObjects(1, &g_moved, FALSE, screenOn ? 8 : INFINITE, QS_ALLINPUT);
        }
    }

    if (timerHigh) timeEndPeriod(1);
    ShutdownGpu();
    FreeSprites();

    if (cw) {
        DeregisterShellHookWindow(cw);
        ListenToMouse(false);
        DestroyWindow(cw);
        g_controlWnd = nullptr;
    }
    UnregisterClassW(kOverlayWndClass, inst);
    UnregisterClassW(kControlWndClass, inst);
    return 0;
}

// ============================================================================
// Lifecycle & Crash Safety
// ============================================================================

static LPTOP_LEVEL_EXCEPTION_FILTER g_prevFilter = nullptr;

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* e) {
    if (g_blankActive) ReloadCursors();
    return g_prevFilter ? g_prevFilter(e) : EXCEPTION_CONTINUE_SEARCH;
}

static void StopThreads() {
    g_stop = true;
    if (g_mouseWake) SetEvent(g_mouseWake);
    if (g_moved) SetEvent(g_moved);
    if (g_hideChanged) SetEvent(g_hideChanged);

    for (HANDLE& t : g_threads) {
        if (t) {
            WaitForSingleObject(t, 5000);
            CloseHandle(t);
            t = nullptr;
        }
    }
    if (g_blankActive) {
        ReloadCursors();
        SetBlank(false);
    }
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L"Total Motion Blur Init");
    EnablePerMonitorDpiAwareness();
    LoadSettings();
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_start);
    InitializeCriticalSection(&g_gate);
    g_ownIntegrity = Integrity(GetCurrentProcess());
    BuildHiddenKey();

    if (Wh_GetIntValue(g_hiddenKey, 0)) {
        Wh_Log(L"Restoring cursors after previous unexpected exit");
        ReloadCursors();
        Wh_SetIntValue(g_hiddenKey, 0);
    }
    g_prevFilter = SetUnhandledExceptionFilter(CrashFilter);

    PROCESS_POWER_THROTTLING_STATE pt = {
        PROCESS_POWER_THROTTLING_CURRENT_VERSION,
        PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION,
        0,
    };
    SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &pt, sizeof(pt));

    g_moved = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mouseWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_hideChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_moved || !g_mouseWake || !g_hideChanged || !g_ready) return FALSE;

    LPTHREAD_START_ROUTINE procs[3] = {EngineThread, SampleThread, HideThread};
    for (int i = 0; i < 3; i++) {
        g_threads[i] = CreateThread(nullptr, 0, procs[i], nullptr, 0, nullptr);
        if (!g_threads[i]) {
            Wh_Log(L"CreateThread failed");
            StopThreads();
            return FALSE;
        }
        if (i < 2) SetThreadPriority(g_threads[i], THREAD_PRIORITY_ABOVE_NORMAL);
        if (i == 0 && (WaitForSingleObject(g_ready, 10000) != WAIT_OBJECT_0 || !g_controlWnd)) {
            StopThreads();
            return FALSE;
        }
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Total Motion Blur SettingsChanged");
    LoadSettings();
    g_recheck = true;
    SetEvent(g_mouseWake);
    SetEvent(g_moved);
}

void WhTool_ModUninit() {
    Wh_Log(L"Total Motion Blur Uninit");
    StopThreads();
    SetUnhandledExceptionFilter(g_prevFilter);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
////////////////////////////////////////////////////////////////////////////////

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandleW(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileNameW(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandleW(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    auto pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi = {};
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
