// Window and input on SDL3: the user32 calls the game makes, and SDL events turned into the
// messages its own window procedure (0x41FAC0) handles. Imports bind here by name
// (Scripts/native_bind.py).
//
// - There is one SDL window. Its client area always measures the game's resolution; the renderer
//   scales it. Screen coordinates are client coordinates.
// - Handles are small numbers, because the game keeps many in an int. Parameters that hold one
//   are `int` here: callers pass int or void*, and only the low half is sure to be set.
// - WM_PAINT and WM_TIMER are made when the queue is empty, as on Windows.
#include <stdio.h>
#include <string.h>
#include <deque>
#include <vector>
#include "platform/window.h"

struct Msg { void* hwnd; unsigned message; int wp, lp; unsigned time; int x, y; };   // MSG in app/basegame.cpp
struct WindowClass { unsigned style; int (*proc)(void*, unsigned, int, int); };
extern WindowClass g_window_class;   // host/matched_win32.cpp

enum {
    WM_DESTROY = 2, WM_SIZE = 5, WM_ACTIVATE = 6, WM_SETFOCUS = 7, WM_KILLFOCUS = 8, WM_PAINT = 0xf, WM_CLOSE = 0x10,
    WM_QUIT = 0x12, WM_ACTIVATEAPP = 0x1c, WM_KEYDOWN = 0x100, WM_KEYUP = 0x101, WM_CHAR = 0x102, WM_SYSKEYDOWN = 0x104,
    WM_SYSKEYUP = 0x105, WM_TIMER = 0x113, WM_MOUSEMOVE = 0x200, WM_LBUTTONDOWN = 0x201, WM_RBUTTONDOWN = 0x204,
    WM_MBUTTONDOWN = 0x207, WM_MOUSEWHEEL = 0x20a
};

typedef long (*Proc)(void*, unsigned, long, long);
struct Win { bool alive, main, dirty; int parent; int x, y, w, h; bool visible; long user; Proc proc; };
struct Timer { int hwnd, id; Uint64 every, due; };
static std::vector<Win> g_win;          // handle - 1
static std::vector<Timer> g_timers;
static std::deque<Msg> g_queue;
static SDL_Window* g_sdl;
static SDL_Renderer* g_renderer;
static int g_main, g_focus, g_capture, g_w = 800, g_h = 600, g_mx, g_my;
static bool g_active, g_quit;
static int g_quit_code;
static short g_keys[256];               // GetKeyState: 0x8000 down, 1 toggled

SDL_Window* PlatformWindow() { return g_sdl; }
SDL_Renderer* PlatformRenderer() { return g_renderer; }
void PlatformSize(int* w, int* h) { *w = g_w; *h = g_h; }

static Win* Find(int h) { return h > 0 && h <= (int)g_win.size() && g_win[h - 1].alive ? &g_win[h - 1] : 0; }
static int Pack(int lo, int hi) { return (int)((unsigned)(lo & 0xffff) | (unsigned)(hi & 0xffff) << 16); }

static long Send(int h, unsigned m, long wp, long lp)
{
    Win* w = Find(h);
    if (w && !w->main)
        return w->proc ? w->proc((void*)(long)h, m, wp, lp) : EditProc(h, m, wp, lp);
    return w && w->main && g_window_class.proc ? g_window_class.proc((void*)(long)h, m, (int)wp, (int)lp) : 0;
}

static void Post(int h, unsigned m, int wp, int lp)
{
    Msg q = { (void*)(long)h, m, wp, lp, (unsigned)SDL_GetTicks(), g_mx, g_my };
    // unread moves collapse into the last one
    if (m == WM_MOUSEMOVE && !g_queue.empty() && g_queue.back().message == m && g_queue.back().hwnd == q.hwnd)
        g_queue.back() = q;
    else
        g_queue.push_back(q);
}

void PlatformSetMode(int w, int h)
{
    bool changed = w != g_w || h != g_h;
    g_w = w;
    g_h = h;
    if (!g_sdl)
        return;
    if (changed)
        SDL_SetWindowSize(g_sdl, w, h);
    SDL_SetRenderLogicalPresentation(g_renderer, w, h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    if (Win* m = Find(g_main)) {
        m->w = w;
        m->h = h;
        m->dirty = true;
    }
}

// ---- windows
extern "C" void* CreateWindowExA(unsigned long, const char* cls, const char* title, unsigned long style, int x, int y, int w,
                                 int h, int parent, int menu, int, void*)
{
    Win n = { true, false, false, parent, x, y, w, h, (style & 0x10000000) != 0, 0, 0 };
    if (!g_sdl && !parent) {
        if (!SDL_Init(SDL_INIT_VIDEO) ||
            !SDL_CreateWindowAndRenderer(title, g_w, g_h, SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE, &g_sdl, &g_renderer)) {
            SDL_Log("no window: %s", SDL_GetError());
            return 0;
        }
        n.main = true;
        n.x = n.y = 0;
        n.w = g_w;
        n.h = g_h;
        g_main = (int)g_win.size() + 1;
        PlatformSetMode(g_w, g_h);
        SDL_StartTextInput(g_sdl);
    }
    g_win.push_back(n);
    if (parent && cls && !SDL_strcasecmp(cls, "edit")) {
        EditCreate((int)g_win.size(), parent, menu, style);
        EditSetText((int)g_win.size(), title);
    }
    return (void*)g_win.size();
}

// `now`: from ShowWindow, which sends. SDL reports focus while the game may be inside a handler: post.
static void Activate(bool on, bool now)
{
    if (on == g_active)
        return;
    g_active = on;
    g_focus = on ? g_main : 0;
    const unsigned m[3] = { WM_ACTIVATEAPP, WM_ACTIVATE, on ? WM_SETFOCUS : WM_KILLFOCUS };
    for (int i = 0; i < 3; i++) {
        int wp = i < 2 ? on : 0;
        if (now)
            Send(g_main, m[i], wp, 0);
        else
            Post(g_main, m[i], wp, 0);
    }
    if (!on)
        memset(g_keys, 0, sizeof g_keys);   // their releases go to another program
}

// a child window that goes gives the focus to its parent, which has to draw the place it covered
static void ChildGone(Win* w, int h)
{
    if (g_focus == h)
        g_focus = w->parent;
    if (Win* p = Find(w->parent))
        if (w->visible)
            p->dirty = true;
}
extern "C" int ShowWindow(int h, int how)
{
    Win* w = Find(h);
    if (!w)
        return 0;
    if (w->main && how) {
        SDL_ShowWindow(g_sdl);
        SDL_RaiseWindow(g_sdl);
        Activate(true, true);
        Send(h, WM_SIZE, 0, Pack(g_w, g_h));
        if ((w = Find(h)))
            w->dirty = true;
    } else if (w->main)
        SDL_HideWindow(g_sdl);
    else {
        if (!how)
            ChildGone(w, h);
        w->visible = how != 0;
        w->dirty = w->visible;
        PlatformRepaint();
    }
    return 1;
}

extern "C" int DestroyWindow(int h)
{
    Win* w = Find(h);
    if (!w)
        return 0;
    Send(h, WM_DESTROY, 0, 0);
    w = Find(h);
    if (!w)
        return 1;
    if (!w->main)
        ChildGone(w, h);
    w->alive = false;
    if (EditIs(h)) {
        EditDestroy(h);
        PlatformRepaint();
    }
    if (g_focus == h)
        g_focus = 0;
    if (g_capture == h)
        g_capture = 0;
    for (size_t i = g_timers.size(); i--;)
        if (g_timers[i].hwnd == h)
            g_timers.erase(g_timers.begin() + i);
    if (w->main) {
        PlatformVideoClosed();
        SDL_DestroyRenderer(g_renderer);
        SDL_DestroyWindow(g_sdl);
        g_renderer = 0;
        g_sdl = 0;
        g_main = 0;
    }
    return 1;
}

extern "C" int DefWindowProcA(int h, unsigned m, int, int)
{
    if (m == WM_CLOSE)
        DestroyWindow(h);
    else if (Win* w = m == WM_PAINT ? Find(h) : 0)
        w->dirty = false;
    return 0;
}

extern "C" long SendMessageA(int h, unsigned m, long wp, long lp) { return Send(h, m, wp, lp); }
extern "C" int PostMessageA(int h, unsigned m, int wp, int lp) { Post(h, m, wp, lp); return 1; }
extern "C" void PostQuitMessage(int code) { g_quit = true; g_quit_code = code; }

extern "C" int UpdateWindow(int h)
{
    Win* w = Find(h);
    if (w && w->dirty)
        Send(h, WM_PAINT, 0, 0);
    return 1;
}
extern "C" int InvalidateRect(int h, const int*, int)
{
    if (Win* w = Find(h))
        w->dirty = true;
    return 1;
}
extern "C" int ValidateRect(int h, const int* r)
{
    // only the whole window is tracked: a part that is valid leaves the rest to be drawn
    if (Win* w = Find(h))
        if (!r || (r[0] <= 0 && r[1] <= 0 && r[2] >= w->w - 1 && r[3] >= w->h - 1))
            w->dirty = false;
    return 1;
}
static int Rect(int h, int* r, bool client)
{
    Win* w = Find(h);
    if (!w)
        return 0;
    r[0] = client ? 0 : w->x;
    r[1] = client ? 0 : w->y;
    r[2] = r[0] + w->w;
    r[3] = r[1] + w->h;
    return 1;
}
extern "C" int GetUpdateRect(int h, int* r, int)
{
    Win* w = Find(h);
    if (!w || !w->dirty)
        return 0;
    return r ? Rect(h, r, true) : 1;
}
extern "C" int GetClientRect(int h, int* r) { return Rect(h, r, true); }
extern "C" int GetWindowRect(int h, int* r) { return Rect(h, r, false); }
extern "C" int SetWindowPos(int h, int, int x, int y, int cx, int cy, unsigned);
extern "C" int MoveWindow(int h, int x, int y, int w, int cy, int)
{
    InvalidateRect(h, 0, 0);
    return SetWindowPos(h, 0, x, y, w, cy, 0);
}
bool PlatformWindowRect(int h, int* r)
{
    Win* w = Find(h);
    return w && w->visible && !w->main && Rect(h, r, false);
}
int PlatformFocus() { return g_focus; }
extern "C" int SetWindowPos(int h, int, int x, int y, int cx, int cy, unsigned)
{
    Win* w = Find(h);
    if (w && !w->main) {   // the main window's size is the display mode
        w->x = x;
        w->y = y;
        w->w = cx;
        w->h = cy;
    }
    return w != 0;
}
extern "C" int ClientToScreen(int h, int* p)
{
    Win* w = Find(h);
    if (w) {
        p[0] += w->x;
        p[1] += w->y;
    }
    return w != 0;
}
extern "C" int ScreenToClient(int h, int* p)
{
    Win* w = Find(h);
    if (w) {
        p[0] -= w->x;
        p[1] -= w->y;
    }
    return w != 0;
}
extern "C" int IsWindow(int h) { return Find(h) != 0; }
extern "C" int IsIconic(int h) { return h == g_main && g_sdl && (SDL_GetWindowFlags(g_sdl) & SDL_WINDOW_MINIMIZED) != 0; }
extern "C" void* GetParent(int h) { Win* w = Find(h); return (void*)(long)(w ? w->parent : 0); }
extern "C" void* GetFocus() { return (void*)(long)g_focus; }
extern "C" void* SetFocus(int h)
{
    int old = g_focus;
    if (Find(h) || !h)
        g_focus = h;
    if (old != g_focus && (EditIs(old) || EditIs(g_focus)))
        PlatformRepaint();   // the caret and the selection show in the box with the focus
    return (void*)(long)old;
}
extern "C" int SetWindowTextA(int h, const char* s)
{
    if (h == g_main && g_sdl)
        SDL_SetWindowTitle(g_sdl, s);
    EditSetText(h, s);
    return 1;
}
extern "C" int GetWindowTextA(int h, char* out, int n)
{
    if (n <= 0)
        return 0;
    SDL_strlcpy(out, EditText(h), n);
    return (int)strlen(out);
}
extern "C" int MessageBeep(unsigned) { return 1; }

// GWL_WNDPROC (-4) and GWL_USERDATA (-21). The game keeps the old procedure in an int and hands
// it to CallWindowProc: 1 stands for the control's own.
extern "C" long GetWindowLongA(int h, int i)
{
    Win* w = Find(h);
    return !w ? 0 : i == -21 ? w->user : i == -4 ? w->proc ? (long)w->proc : 1 : 0;
}
extern "C" long SetWindowLongA(int h, int i, long v)
{
    long old = GetWindowLongA(h, i);
    if (Win* w = Find(h)) {
        if (i == -21)
            w->user = v;
        else if (i == -4)
            w->proc = v == 1 ? 0 : (Proc)v;
    }
    return old;
}
extern "C" long CallWindowProcA(int, int h, unsigned m, long wp, long lp) { return EditProc(h, m, wp, lp); }
extern "C" int GetWindowThreadProcessId(int h, int* pid)
{
    if (pid)
        *pid = 1;
    return Find(h) ? 1 : 0;
}
extern "C" int BringWindowToTop(int) { return 1; }
extern "C" int SetForegroundWindow(int) { return 1; }
// the game window while the program has the keyboard
extern "C" void* GetForegroundWindow() { return (void*)(long)(SDL_GetKeyboardFocus() ? g_main : 0); }
extern "C" int GetLastActivePopup(int h) { return h; }
extern "C" unsigned long SetClassLongA(int, int, long) { return 0; }

// SM_CXSCREEN, SM_CYSCREEN, SM_CXHSCROLL; the "screen" is the game's display mode
extern "C" int GetSystemMetrics(int i) { return i == 0 ? g_w : i == 1 ? g_h : i == 21 ? 16 : 0; }

// ---- timers
// the standard Windows colours, 0x00BBGGRR: COLOR_WINDOW is white and COLOR_WINDOWTEXT black
extern "C" unsigned GetSysColor(int i) { return i == 5 ? 0xffffff : i == 15 ? 0xc0c0c0 : 0; }

extern "C" int KillTimer(int h, int id)
{
    for (size_t i = 0; i < g_timers.size(); i++)
        if (g_timers[i].hwnd == h && g_timers[i].id == id) {
            g_timers.erase(g_timers.begin() + i);
            return 1;
        }
    return 0;
}
extern "C" int SetTimer(int h, int id, unsigned ms, void*)
{
    KillTimer(h, id);
    if (ms < 10)
        ms = 10;
    Timer t = { h, id, ms, SDL_GetTicks() + ms };
    g_timers.push_back(t);
    return id ? id : 1;
}

// ---- mouse
extern "C" int GetCursorPos(int* p)
{
    p[0] = g_mx;
    p[1] = g_my;
    return 1;
}
extern "C" int SetCursorPos(int x, int y)
{
    float wx, wy;
    g_mx = x;
    g_my = y;
    if (g_sdl && SDL_RenderCoordinatesToWindow(g_renderer, (float)x, (float)y, &wx, &wy))
        SDL_WarpMouseInWindow(g_sdl, wx, wy);
    return 1;
}
extern "C" void* SetCursor(int cursor)
{
    static int now = 1;
    int old = now;
    now = cursor;
    if (cursor)
        SDL_ShowCursor();
    else
        SDL_HideCursor();
    return (void*)(long)old;
}
extern "C" void* SetCapture(int h)
{
    int old = g_capture;
    g_capture = h;
    SDL_CaptureMouse(true);
    return (void*)(long)old;
}
extern "C" int ReleaseCapture() { g_capture = 0; SDL_CaptureMouse(false); return 1; }
extern "C" void* GetCapture() { return (void*)(long)g_capture; }

static int MouseKeys()
{
    return (g_keys[1] < 0 ? 1 : 0) | (g_keys[2] < 0 ? 2 : 0) | (g_keys[0x10] < 0 ? 4 : 0) | (g_keys[0x11] < 0 ? 8 : 0) |
           (g_keys[4] < 0 ? 0x10 : 0);
}

static void MouseAt(float x, float y)
{
    // in the bars beside the picture, or captured outside the window: the nearest edge
    g_mx = x < 0 ? 0 : x >= g_w ? g_w - 1 : (int)x;
    g_my = y < 0 ? 0 : y >= g_h ? g_h - 1 : (int)y;
}

// Mouse messages go to the window that captured the mouse, or else to the text box under it.
static void PostMouse(unsigned m, int wp)
{
    int h = Find(g_capture) ? g_capture : g_main;
    if (h != g_capture)
        for (size_t i = 0; i < g_win.size(); i++) {
            const Win& w = g_win[i];
            if (w.alive && !w.main && w.visible && g_mx >= w.x && g_mx < w.x + w.w && g_my >= w.y && g_my < w.y + w.h)
                h = (int)i + 1;
        }
    Win* w = Find(h);
    Post(h, m, wp, Pack(g_mx - (w ? w->x : 0), g_my - (w ? w->y : 0)));
}
static int KeyWindow() { return Find(g_focus) ? g_focus : g_main; }

// ---- keyboard
static int VirtualKey(const SDL_KeyboardEvent& e)
{
    static const struct { SDL_Scancode sc; int vk; } fixed[] = {
        { SDL_SCANCODE_RETURN, 13 }, { SDL_SCANCODE_ESCAPE, 27 }, { SDL_SCANCODE_BACKSPACE, 8 }, { SDL_SCANCODE_TAB, 9 },
        { SDL_SCANCODE_SPACE, 32 }, { SDL_SCANCODE_CAPSLOCK, 0x14 }, { SDL_SCANCODE_PRINTSCREEN, 0x2c },
        { SDL_SCANCODE_SCROLLLOCK, 0x91 }, { SDL_SCANCODE_PAUSE, 0x13 }, { SDL_SCANCODE_INSERT, 0x2d },
        { SDL_SCANCODE_HOME, 0x24 }, { SDL_SCANCODE_PAGEUP, 0x21 }, { SDL_SCANCODE_DELETE, 0x2e },
        { SDL_SCANCODE_END, 0x23 }, { SDL_SCANCODE_PAGEDOWN, 0x22 }, { SDL_SCANCODE_RIGHT, 0x27 },
        { SDL_SCANCODE_LEFT, 0x25 }, { SDL_SCANCODE_DOWN, 0x28 }, { SDL_SCANCODE_UP, 0x26 },
        { SDL_SCANCODE_NUMLOCKCLEAR, 0x90 }, { SDL_SCANCODE_KP_DIVIDE, 0x6f }, { SDL_SCANCODE_KP_MULTIPLY, 0x6a },
        { SDL_SCANCODE_KP_MINUS, 0x6d }, { SDL_SCANCODE_KP_PLUS, 0x6b }, { SDL_SCANCODE_KP_ENTER, 13 },
        { SDL_SCANCODE_KP_PERIOD, 0x6e }, { SDL_SCANCODE_KP_0, 0x60 }, { SDL_SCANCODE_LSHIFT, 0x10 },
        { SDL_SCANCODE_RSHIFT, 0x10 }, { SDL_SCANCODE_LCTRL, 0x11 }, { SDL_SCANCODE_RCTRL, 0x11 },
        { SDL_SCANCODE_LALT, 0x12 }, { SDL_SCANCODE_RALT, 0x12 }, { SDL_SCANCODE_LGUI, 0x5b }, { SDL_SCANCODE_RGUI, 0x5c } };
    for (size_t i = 0; i < sizeof fixed / sizeof *fixed; i++)
        if (fixed[i].sc == e.scancode)
            return fixed[i].vk;
    if (e.scancode >= SDL_SCANCODE_F1 && e.scancode <= SDL_SCANCODE_F12)
        return 0x70 + (e.scancode - SDL_SCANCODE_F1);
    if (e.scancode >= SDL_SCANCODE_KP_1 && e.scancode <= SDL_SCANCODE_KP_9)
        return 0x61 + (e.scancode - SDL_SCANCODE_KP_1);
    if (e.key >= 'a' && e.key <= 'z')
        return (int)e.key - 32;
    if (e.scancode >= SDL_SCANCODE_1 && e.scancode <= SDL_SCANCODE_9)   // digits by place: AZERTY shifts them
        return '1' + (e.scancode - SDL_SCANCODE_1);
    if (e.scancode == SDL_SCANCODE_0)
        return '0';
    switch (e.scancode) {   // the OEM keys, by place on a US keyboard
    case SDL_SCANCODE_SEMICOLON: return 0xba;
    case SDL_SCANCODE_EQUALS: return 0xbb;
    case SDL_SCANCODE_COMMA: return 0xbc;
    case SDL_SCANCODE_MINUS: return 0xbd;
    case SDL_SCANCODE_PERIOD: return 0xbe;
    case SDL_SCANCODE_SLASH: return 0xbf;
    case SDL_SCANCODE_GRAVE: return 0xc0;
    case SDL_SCANCODE_LEFTBRACKET: return 0xdb;
    case SDL_SCANCODE_BACKSLASH: return 0xdc;
    case SDL_SCANCODE_RIGHTBRACKET: return 0xdd;
    case SDL_SCANCODE_APOSTROPHE: return 0xde;
    default: return 0;
    }
}

static void Key(const SDL_KeyboardEvent& e)
{
    int vk = VirtualKey(e);
    if (!vk)
        return;
    bool was = g_keys[vk] < 0, alt = g_keys[0x12] < 0 || vk == 0x12 || vk == 0x79;   // F10 is a system key on Windows even without Alt
    // repeat count 1; the "scan code" is the virtual key; bit 29 Alt, 30 was down, 31 released
    int lp = 1 | vk << 16 | (alt ? 1 << 29 : 0) | (was ? 1 << 30 : 0) | (e.down ? 0 : (int)0x80000000);
    // what the game reads with GetKeyState while it handles this message
    g_keys[vk] = (short)((e.down ? 0x8000 : 0) | ((g_keys[vk] ^ (e.down && !was)) & 1));
    if (e.down)
        Post(KeyWindow(), alt ? WM_SYSKEYDOWN : WM_KEYDOWN, vk, lp);
    else
        Post(KeyWindow(), alt ? WM_SYSKEYUP : WM_KEYUP, vk, lp);
    if (!e.down || alt)
        return;
    // printable characters arrive as SDL text; these do not
    bool ctrl = g_keys[0x11] < 0;
    if (vk == 13 || vk == 27 || vk == 8 || vk == 9)
        Post(KeyWindow(), WM_CHAR, vk, lp);
    else if (ctrl && vk >= 'A' && vk <= 'Z')
        Post(KeyWindow(), WM_CHAR, vk - 64, lp);
}

// UTF-8 to Windows-1252, a WM_CHAR each
static void Text(const char* s)
{
    static const char* const extra = "\xe2\x82\xac";   // the euro sign is the only one outside Latin-1 people type
    while (Uint32 c = SDL_StepUTF8(&s, 0)) {
        const char* e = extra;
        if (c == SDL_StepUTF8(&e, 0))
            c = 0x80;
        if (c < 0x100)
            Post(KeyWindow(), WM_CHAR, (int)c, 1);
    }
}

// key names: with none from the system the game uses its own from language.dll. The scan code is only passed back.
extern "C" unsigned MapVirtualKeyA(unsigned code, unsigned) { return code; }
extern "C" int GetKeyNameTextA(long, char*, int) { return 0; }
extern "C" short GetKeyState(int vk) { return g_keys[vk & 0xff]; }
extern "C" int GetKeyboardState(unsigned char* keys)
{
    for (int i = 0; i < 256; i++)
        keys[i] = (unsigned char)((g_keys[i] & 0x8000) >> 8 | (g_keys[i] & 1));
    return 1;
}

// ---- the queue
static void Take(SDL_Event& e)
{
    if (!g_sdl)
        return;
    if (g_renderer)
        SDL_ConvertEventToRenderCoordinates(g_renderer, &e);
    switch (e.type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        if (g_queue.empty() || g_queue.back().message != WM_CLOSE)   // closing the last window sends both
            Post(g_main, WM_CLOSE, 0, 0);
        break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED: Activate(true, false); break;
    case SDL_EVENT_WINDOW_FOCUS_LOST: Activate(false, false); break;
    case SDL_EVENT_WINDOW_EXPOSED:
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        PlatformRepaint();
        InvalidateRect(g_main, 0, 0);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        MouseAt(e.motion.x, e.motion.y);
        PostMouse(WM_MOUSEMOVE, MouseKeys());
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        int b = e.button.button, vk = b == SDL_BUTTON_LEFT ? 1 : b == SDL_BUTTON_RIGHT ? 2 : b == SDL_BUTTON_MIDDLE ? 4 : 0;
        if (!vk)
            break;
        MouseAt(e.button.x, e.button.y);
        g_keys[vk] = e.button.down ? (short)0x8000 : 0;
        unsigned m = vk == 1 ? WM_LBUTTONDOWN : vk == 2 ? WM_RBUTTONDOWN : WM_MBUTTONDOWN;
        // down, up, double click follow each other; every second press of a series is a double click
        m += !e.button.down ? 1 : e.button.clicks % 2 == 0 && (g_window_class.style & 8) ? 2 : 0;
        PostMouse(m, MouseKeys());
        break;
    }
    case SDL_EVENT_MOUSE_WHEEL: {
        static float part;   // trackpads scroll by fractions; Windows counts 120 a notch
        part += e.wheel.y * 120;
        int d = (int)(part / 120) * 120;
        if (d) {
            part -= d;
            Post(g_main, WM_MOUSEWHEEL, Pack(MouseKeys(), d), Pack(g_mx, g_my));
        }
        break;
    }
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: Key(e.key); break;
    case SDL_EVENT_TEXT_INPUT:
        if (g_keys[0x11] >= 0 && g_keys[0x12] >= 0)
            Text(e.text.text);
        break;
    }
}

void (*g_on_idle)();                 // called whenever the game asks for messages (world_test.cpp)

// For automated runs: AOE_INPUT="3 click 370,110; 5 right 400,300; 6 move 10,10; 7 key 27; 7 text Anna; 8 shot FILE.bmp"
// does each step that many seconds after the start, in order.
static void Script()
{
    static const char* at = SDL_getenv("AOE_INPUT");
    if (!at || !g_main)
        return;
    char verb[16], arg[512];
    double when;
    int x = 0, y = 0;
    while (sscanf(at, " %lf %15s %511[^;]", &when, verb, arg) == 3 && SDL_GetTicks() >= when * 1000) {
        sscanf(arg, "%d,%d", &x, &y);
        if (!strcmp(verb, "shot")) {
            PlatformShot(arg);
        } else if (!strcmp(verb, "key")) {
            Post(KeyWindow(), x == 0x79 ? WM_SYSKEYDOWN : WM_KEYDOWN, x, 1 | x << 16);
            if (x == 8 || x == 9 || x == 13 || x == 27 || x == 32 || (x >= '0' && x <= 'Z'))
                Post(KeyWindow(), WM_CHAR, x, 1 | x << 16);
            Post(KeyWindow(), WM_KEYUP, x, 1 | x << 16 | (int)0xc0000000);
        } else if (!strcmp(verb, "text")) {
            for (const char* c = arg; *c; c++)
                Post(KeyWindow(), WM_CHAR, (unsigned char)*c, 1);
        } else {
            MouseAt((float)x, (float)y);
            PostMouse(WM_MOUSEMOVE, 0);
            if (strcmp(verb, "move")) {
                bool right = !strcmp(verb, "right");
                PostMouse(right ? WM_RBUTTONDOWN : WM_LBUTTONDOWN, right ? 2 : 1);
                PostMouse((right ? WM_RBUTTONDOWN : WM_LBUTTONDOWN) + 1, 0);
            }
        }
        at = strchr(at, ';');
        if (!at)
            return;
        at++;
    }
}

static void Pump()
{
    Script();
    if (g_on_idle)
        g_on_idle();
    // for automated runs: AOE_QUIT_AFTER=SECONDS closes the window as its close button would. During a
    // game that only asks whether to quit: a second later the window goes without an answer.
    static const char* quit = SDL_getenv("AOE_QUIT_AFTER");
    static double quit_at = quit ? SDL_strtod(quit, 0) * 1000 : 0;
    static int quit_step = quit ? 1 : 0;
    if (quit_step && g_main && SDL_GetTicks() >= quit_at) {
        if (quit_step == 1) {
            Post(g_main, WM_CLOSE, 0, 0);
            quit_at = (double)SDL_GetTicks() + 1000;
            quit_step = 2;
        } else {
            quit_step = 0;
            DestroyWindow(g_main);
        }
    }
    SDL_Event e;
    while (SDL_PollEvent(&e))
        Take(e);
    PlatformPresent();
}

extern "C" short GetAsyncKeyState(int vk)
{
    Pump();
    return g_keys[vk & 0xff];
}

// next message, or false
static bool Next(Msg* out, bool remove)
{
    Pump();
    if (!g_queue.empty()) {
        *out = g_queue.front();
        if (remove)
            g_queue.pop_front();
        return true;
    }
    Msg m = { 0, 0, 0, 0, (unsigned)SDL_GetTicks(), g_mx, g_my };
    if (g_quit) {
        m.message = WM_QUIT;
        m.wp = g_quit_code;
        if (remove)
            g_quit = false;
        *out = m;
        return true;
    }
    for (size_t i = 0; i < g_win.size(); i++)
        if (g_win[i].alive && g_win[i].dirty && (g_win[i].main || g_win[i].visible)) {
            m.hwnd = (void*)(i + 1);
            m.message = WM_PAINT;
            *out = m;
            return true;
        }
    Uint64 now = SDL_GetTicks();
    for (size_t i = 0; i < g_timers.size(); i++)
        if (g_timers[i].due <= now) {
            if (remove)
                g_timers[i].due = now + g_timers[i].every;
            m.hwnd = (void*)(long)g_timers[i].hwnd;
            m.message = WM_TIMER;
            m.wp = g_timers[i].id;
            *out = m;
            return true;
        }
    return false;
}

extern "C" int PeekMessageA(Msg* m, int, unsigned, unsigned, unsigned remove) { return Next(m, (remove & 1) != 0); }

extern "C" int GetMessageA(Msg* m, int, unsigned, unsigned)
{
    while (!Next(m, true)) {
        Sint32 wait = 100;
        Uint64 now = SDL_GetTicks();
        for (size_t i = 0; i < g_timers.size(); i++) {
            Sint32 left = g_timers[i].due > now ? (Sint32)(g_timers[i].due - now) : 0;
            wait = left < wait ? left : wait;
        }
        SDL_WaitEventTimeout(0, wait);
    }
    return m->message != WM_QUIT;
}

extern "C" int TranslateMessage(const Msg*) { return 0; }   // WM_CHAR is posted with the key (Key, Text)
extern "C" int DispatchMessageA(const Msg* m) { return Send((int)(long)m->hwnd, m->message, m->wp, m->lp); }
