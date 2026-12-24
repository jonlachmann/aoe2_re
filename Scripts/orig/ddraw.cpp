// A ddraw.dll for running the original 1999 exe under Wine: the calls the game makes (the ones Source/platform/video.cpp
// answers natively), on 8-bit memory surfaces that are drawn into the window with GDI. It lists the display modes the game
// wants, which a Mac's display does not, and is where test runs feed input and look at the game (Scripts/orig/README.md).
//   ORIG_INPUT="3 click 380,120; 5 move 10,10; 6 key 13; 7 rclick 5,5; 9 shot FILE.bmp; 12 quit"   seconds since the first window
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SurfDesc {   // DDSURFACEDESC
    int size, flags, h, w, pitch, back, refresh, alpha, reserved;
    unsigned char* bits;
    int keys[8];
    int pf_size, pf_flags, pf_fourcc, pf_bits, pf_r, pf_g, pf_b, pf_a;
    int caps;
};
struct BltFx { int size, pad[19], fill, rest[4]; };
struct Caps { int size, caps, caps2, ckey; };
enum { PRIMARY = 0x200, SYSMEM = 0x800, FILL = 0x400, KEYSRC = 0x8000 };
struct Surface { void** vtbl; int refs; HBITMAP bmp; HGDIOBJ old; HDC dc; unsigned char* bits; int w, h, pitch, caps, key; void* clipper; };
struct Object { void** vtbl; };

static Surface* g_primary;
static PALETTEENTRY g_palette[256];
static HWND g_window;
static int g_w = 800, g_h = 600;
static DWORD g_shown;
static volatile LONG g_dirty;

void Log(const char* f, ...)
{
    va_list a;
    va_start(a, f);
    vfprintf(stderr, f, a);
    va_end(a);
    fputc('\n', stderr);
    fflush(stderr);
}

struct Dib { BITMAPINFOHEADER h; RGBQUAD c[256]; };
static void Header(Dib* b, int w, int h)
{
    memset(b, 0, sizeof *b);
    b->h.biSize = sizeof b->h;
    b->h.biWidth = w;
    b->h.biHeight = -h;
    b->h.biPlanes = 1;
    b->h.biBitCount = 8;
    b->h.biClrUsed = 256;
    for (int i = 0; i < 256; i++) {
        b->c[i].rgbRed = g_palette[i].peRed;
        b->c[i].rgbGreen = g_palette[i].peGreen;
        b->c[i].rgbBlue = g_palette[i].peBlue;
    }
}
static void Show()
{
    g_dirty = 0;
    g_shown = GetTickCount();
    if (!g_primary || !g_window)
        return;
    Dib b;
    Header(&b, g_primary->pitch, g_primary->h);
    HDC dc = GetDC(g_window);
    SetDIBitsToDevice(dc, 0, 0, g_primary->w, g_primary->h, 0, 0, 0, g_primary->h, g_primary->bits, (BITMAPINFO*)&b, DIB_RGB_COLORS);
    ReleaseDC(g_window, dc);
}
static void Changed()
{
    g_dirty = 1;
    if (GetTickCount() - g_shown >= 30)
        Show();
}
void Shot(const char* file)
{
    if (!g_primary)
        return;
    Dib b;
    Header(&b, g_primary->pitch, g_primary->h);
    BITMAPFILEHEADER f;
    memset(&f, 0, sizeof f);
    f.bfType = 0x4d42;
    f.bfOffBits = sizeof f + sizeof b;
    b.h.biHeight = g_primary->h;
    f.bfSize = f.bfOffBits + g_primary->pitch * g_primary->h;
    if (FILE* o = fopen(file, "wb")) {
        fwrite(&f, sizeof f, 1, o);
        fwrite(&b, sizeof b, 1, o);
        for (int y = g_primary->h - 1; y >= 0; y--)
            fwrite(g_primary->bits + y * g_primary->pitch, g_primary->pitch, 1, o);
        fclose(o);
    }
}

// ---- surfaces
static long __stdcall Missing() { Log("ddraw: a method that is not here was called"); ExitProcess(3); return 0; }
static long __stdcall Ok1(void*) { return 0; }
static long __stdcall SurfaceRelease(Surface* s)
{
    if (s == g_primary)
        g_primary = 0;
    SelectObject(s->dc, s->old);
    DeleteDC(s->dc);
    DeleteObject(s->bmp);
    free(s);
    return 0;
}
static long Copy(Surface* d, int dx, int dy, Surface* s, const RECT& r, int key)
{
    int sx = r.left, sy = r.top, w = r.right - r.left, h = r.bottom - r.top;
    if (sx < 0) { dx -= sx; w += sx; sx = 0; }
    if (sy < 0) { dy -= sy; h += sy; sy = 0; }
    if (dx < 0) { sx -= dx; w += dx; dx = 0; }
    if (dy < 0) { sy -= dy; h += dy; dy = 0; }
    if (w > s->w - sx) w = s->w - sx;
    if (h > s->h - sy) h = s->h - sy;
    if (w > d->w - dx) w = d->w - dx;
    if (h > d->h - dy) h = d->h - dy;
    if (w <= 0 || h <= 0)
        return 0;
    int up = d == s && dy > sy;
    for (int i = 0; i < h; i++) {
        int y = up ? h - 1 - i : i;
        const unsigned char* from = s->bits + (sy + y) * s->pitch + sx;
        unsigned char* to = d->bits + (dy + y) * d->pitch + dx;
        if (!key)
            memmove(to, from, w);
        else
            for (int x = 0; x < w; x++)
                if (from[x] != s->key)
                    to[x] = from[x];
    }
    if (d == g_primary)
        Changed();
    return 0;
}
static long __stdcall Blt(Surface* d, const RECT* dr, Surface* s, const RECT* sr, int flags, const BltFx* fx)
{
    RECT to = { 0, 0, d->w, d->h };
    if (dr)
        to = *dr;
    if (flags & FILL) {
        if (to.left < 0) to.left = 0;
        if (to.top < 0) to.top = 0;
        if (to.right > d->w) to.right = d->w;
        if (to.bottom > d->h) to.bottom = d->h;
        for (int y = to.top; y < to.bottom && to.left < to.right; y++)
            memset(d->bits + y * d->pitch + to.left, fx->fill, to.right - to.left);
        if (d == g_primary)
            Changed();
        return 0;
    }
    if (!s)
        return 0;
    RECT from = { 0, 0, s->w, s->h };
    if (sr)
        from = *sr;
    if (from.right - from.left > to.right - to.left) from.right = from.left + to.right - to.left;
    if (from.bottom - from.top > to.bottom - to.top) from.bottom = from.top + to.bottom - to.top;
    return Copy(d, to.left, to.top, s, from, flags & KEYSRC);
}
static long __stdcall BltFast(Surface* d, int x, int y, Surface* s, const RECT* sr, int flags)
{
    RECT from = { 0, 0, s->w, s->h };
    return Copy(d, x, y, s, sr ? *sr : from, flags & 1);
}
static void Describe(SurfDesc* o, int w, int h, int pitch, unsigned char* bits, int caps)
{
    o->h = h;
    o->w = w;
    o->pitch = pitch;
    o->bits = bits;
    o->pf_size = 32;
    o->pf_flags = 0x60;
    o->pf_bits = 8;
    o->caps = caps;
}
static long __stdcall GetSurfaceDesc(Surface* s, SurfDesc* o) { Describe(o, s->w, s->h, s->pitch, s->bits, s->caps); return 0; }
static long __stdcall Lock(Surface* s, const RECT*, SurfDesc* o, int, int) { return GetSurfaceDesc(s, o); }
static long __stdcall Unlock(Surface* s, void*)
{
    if (s == g_primary)
        Changed();
    return 0;
}
static long __stdcall SetColorKey(Surface* s, int, const int* range) { s->key = range[0] & 0xff; return 0; }
static long __stdcall GetClipper(Surface* s, void** out) { *out = s->clipper; return s->clipper ? 0 : 0x88760238; }
static long __stdcall SetClipper(Surface* s, void* c) { s->clipper = c; return 0; }
static long __stdcall SetPalette(Surface*, void*) { return 0; }
static long __stdcall SurfaceGetDC(Surface* s, HDC* dc)
{
    Dib b;
    Header(&b, s->w, s->h);
    SetDIBColorTable(s->dc, 0, 256, b.c);
    *dc = s->dc;
    return 0;
}
static long __stdcall SurfaceReleaseDC(Surface* s, HDC)
{
    GdiFlush();
    if (s == g_primary)
        Changed();
    return 0;
}
static long __stdcall GetBltStatus(void*, int) { return 0; }
static void* g_surface_vt[40];

// ---- palette, clipper
static long __stdcall SetEntries(void*, int, int start, int n, const PALETTEENTRY* c)
{
    for (int i = 0; i < n && start + i < 256; i++)
        g_palette[start + i] = c[i];
    Changed();
    return 0;
}
static long __stdcall SetHWnd(void*, int, HWND w) { g_window = w; return 0; }
static void* g_palette_vt[40];
static void* g_clipper_vt[40];
static Object g_palette_object = { g_palette_vt }, g_clipper_object = { g_clipper_vt };

// ---- the world test (Source/host/world_test.cpp) inside the exe: its clock, and its turn between two messages
void (*g_on_idle)();
unsigned (*g_test_clock)();
void SetupWorldTest();
static DWORD(WINAPI* g_real_time)();
static DWORD WINAPI Clock() { return g_test_clock ? g_test_clock() : g_real_time(); }
static void Redirect(HMODULE m, void* from, void* to)   // in the import table of m
{
    char* base = (char*)m;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    IMAGE_IMPORT_DESCRIPTOR* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
    for (; d->Name; d++)
        for (void** f = (void**)(base + (DWORD)d->FirstThunk); *f; f++)
            if (*f == from) {
                DWORD old;
                VirtualProtect(f, 4, PAGE_EXECUTE_READWRITE, &old);
                *f = to;
            }
}
static BOOL(WINAPI* g_real_peek)(MSG*, HWND, UINT, UINT, UINT);
static BOOL WINAPI Peek(MSG* m, HWND w, UINT lo, UINT hi, UINT how)   // as Source/platform/window.cpp: no message, our turn
{
    static int busy;
    BOOL got = g_real_peek(m, w, lo, hi, how);
    if (!got && g_on_idle && !busy) {
        busy = 1;
        g_on_idle();
        busy = 0;
    }
    return got;
}

// The random numbers go through here for AOE_TEST_RAND.
extern void (*g_rand_trace)(void* caller, int value);
static int __cdecl Rand(int first)
{
    int s = *(int*)0x661c14 * 214013 + 2531011;
    *(int*)0x661c14 = s;
    if (g_rand_trace)
        g_rand_trace(((void**)&first)[-1], (s >> 16) & 0x7fff);
    return (s >> 16) & 0x7fff;
}
static void __cdecl Srand(int seed)
{
    if (g_rand_trace)
        g_rand_trace(((void**)&seed)[-1], -1);
    *(int*)0x661c14 = seed;
}
static void Replace(DWORD at, void* with)   // a function of the exe by ours
{
    DWORD old;
    VirtualProtect((void*)at, 5, PAGE_EXECUTE_READWRITE, &old);
    *(char*)at = (char)0xe9;
    *(DWORD*)(at + 1) = (DWORD)with - at - 5;
}

// While another program has the focus the game waits for messages; a test goes on.
static BOOL WINAPI GetMessage_(MSG* m, HWND w, UINT lo, UINT hi)
{
    while (!Peek(m, w, lo, hi, PM_REMOVE))
        Sleep(5);
    return m->message != WM_QUIT;
}
static BOOL WINAPI ShowWindow_(HWND, int) { return TRUE; }   // a test shows no window and takes no focus
static HWND WINAPI SetFocus_(HWND) { return g_window; }
static BOOL WINAPI SetForegroundWindow_(HWND) { return TRUE; }

// ORIG_WHERE=N: every N seconds the place of the main thread, and what looks like return addresses on its stack
static HANDLE g_main;
static DWORD WINAPI Where(void* every)
{
    for (;;) {
        Sleep((DWORD)every * 1000);
        CONTEXT c;
        c.ContextFlags = CONTEXT_CONTROL;
        SuspendThread(g_main);
        char line[600];
        int n = 0;
        if (GetThreadContext(g_main, &c)) {
            n = sprintf(line, "where: %06x <", c.Eip);
            DWORD* sp = (DWORD*)c.Esp;
            for (int i = 0; i < 1500 && n < 560 && !IsBadReadPtr(sp + i, 4); i++)
                if (sp[i] > 0x401000 && sp[i] < 0x61c000 && ((unsigned char*)sp[i])[-5] == 0xe8 ||
                    sp[i] > 0x20001000 && sp[i] < 0x20008000 && ((unsigned char*)sp[i])[-5] == 0xe8)
                    n += sprintf(line + n, " %06x", sp[i]);
        }
        ResumeThread(g_main);
        if (n)
            Log("%s", line);
    }
}

// ---- input
static char g_script[4096];
static DWORD WINAPI Input(void*)
{
    DWORD start = GetTickCount();
    for (char* p = g_script; *p;) {
        double at = 0;
        char what[16] = "", arg[260] = "";
        int n = 0;
        sscanf(p, " %lf %15[a-z] %259[^;]%n", &at, what, arg, &n);
        while (GetTickCount() - start < (DWORD)(at * 1000)) {
            Sleep(10);
            if (g_dirty && GetTickCount() - g_shown > 60)
                Show();
        }
        int x = 0, y = 0;
        sscanf(arg, "%d,%d", &x, &y);
        LPARAM at_xy = MAKELONG(x, y);
        Log("input: %.1f %s %s", at, what, arg);
        if (!strcmp(what, "click") || !strcmp(what, "rclick") || !strcmp(what, "move")) {
            int right = what[0] == 'r';
            SetCursorPos(x, y);
            PostMessage(g_window, WM_MOUSEMOVE, 0, at_xy);
            if (what[0] != 'm') {
                Sleep(60);
                PostMessage(g_window, right ? WM_RBUTTONDOWN : WM_LBUTTONDOWN, right ? MK_RBUTTON : MK_LBUTTON, at_xy);
                Sleep(90);
                PostMessage(g_window, right ? WM_RBUTTONUP : WM_LBUTTONUP, 0, at_xy);
            }
        } else if (!strcmp(what, "key")) {
            PostMessage(g_window, WM_KEYDOWN, x, 1);
            PostMessage(g_window, WM_KEYUP, x, 0xc0000001);
        } else if (!strcmp(what, "shot"))
            Shot(arg);
        else if (!strcmp(what, "quit"))
            ExitProcess(0);
        while (*p && *p != ';')
            p++;
        if (*p)
            p++;
    }
    for (;;) {
        Sleep(30);
        if (g_dirty && GetTickCount() - g_shown > 60)
            Show();
    }
}

// ---- IDirectDraw
static long __stdcall CreateClipper(void*, int, Object** out, void*) { *out = &g_clipper_object; return 0; }
static long __stdcall CreatePalette_(void*, int, const PALETTEENTRY* c, Object** out, void*)
{
    *out = &g_palette_object;
    return SetEntries(0, 0, 0, 256, c);
}
static long __stdcall CreateSurface(void*, const SurfDesc* sd, Surface** out, void*)
{
    int w = sd->w, h = sd->h;
    if (sd->caps & PRIMARY)
        w = g_w, h = g_h;
    if (w <= 0 || h <= 0)
        return 1;
    Surface* s = (Surface*)calloc(1, sizeof *s);
    Dib b;
    s->vtbl = g_surface_vt;
    s->w = w;
    s->h = h;
    s->pitch = (w + 7) & ~7;
    s->key = -1;
    s->caps = sd->caps | SYSMEM;
    Header(&b, s->pitch, h + 1);   // the row fillers may pass the last row's end
    s->dc = CreateCompatibleDC(0);
    s->bmp = CreateDIBSection(s->dc, (BITMAPINFO*)&b, DIB_RGB_COLORS, (void**)&s->bits, 0, 0);
    if (!s->bmp)
        return 1;
    s->old = SelectObject(s->dc, s->bmp);
    if (sd->caps & PRIMARY)
        g_primary = s;
    *out = s;
    return 0;
}
static long __stdcall EnumDisplayModes(void*, int, int, void* ctx, int(__stdcall* each)(SurfDesc*, void*))
{
    static const int modes[][2] = { { 640, 480 }, { 800, 600 }, { 1024, 768 }, { 1280, 1024 }, { 1600, 1200 } };
    for (int i = 0; i < 5; i++) {
        SurfDesc d;
        memset(&d, 0, sizeof d);
        d.size = sizeof d;
        Describe(&d, modes[i][0], modes[i][1], modes[i][0], 0, 0);
        if (!each(&d, ctx))
            break;
    }
    return 0;
}
static long __stdcall GetCaps(void*, Caps* c, Caps*) { c->caps = c->caps2 = c->ckey = 0; return 0; }
static long __stdcall GetDisplayMode(void*, SurfDesc* o) { Describe(o, g_w, g_h, g_w, 0, 0); return 0; }
static long __stdcall SetCooperativeLevel(void*, HWND w, int)
{
    static int started;
    if (w)
        g_window = w;
    if (w && !started) {
        DWORD id;
        started = 1;
        CreateThread(0, 0, Input, 0, 0, &id);
        SetupWorldTest();
        if (getenv("ORIG_WHERE")) {
            DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main, 0, FALSE, DUPLICATE_SAME_ACCESS);
            CreateThread(0, 0, Where, (void*)atoi(getenv("ORIG_WHERE")), 0, &id);
        }
        Log("orig: window %p, world test %s", w, g_on_idle ? "on" : "off");
    }
    return 0;
}
static long __stdcall SetDisplayMode(void*, int w, int h, int bpp)
{
    if (bpp != 8)
        return 1;
    g_w = w;
    g_h = h;
    SetWindowPos(g_window, 0, 0, 0, w, h, SWP_NOZORDER);
    return 0;
}
static void* g_ddraw_vt[40];
static Object g_ddraw = { g_ddraw_vt };

extern "C" long __stdcall DirectDrawCreate(void*, Object** out, void*)
{
    for (int i = 0; i < 40; i++)
        g_surface_vt[i] = g_palette_vt[i] = g_clipper_vt[i] = g_ddraw_vt[i] = (void*)Missing;
    void** s = g_surface_vt;
    s[2] = (void*)SurfaceRelease;
    s[5] = (void*)Blt;
    s[7] = (void*)BltFast;
    s[13] = (void*)GetBltStatus;
    s[15] = (void*)GetClipper;
    s[17] = (void*)SurfaceGetDC;
    s[22] = (void*)GetSurfaceDesc;
    s[24] = (void*)Ok1;   // IsLost: never
    s[25] = (void*)Lock;
    s[26] = (void*)SurfaceReleaseDC;
    s[27] = (void*)Ok1;   // Restore
    s[28] = (void*)SetClipper;
    s[29] = (void*)SetColorKey;
    s[31] = (void*)SetPalette;
    s[32] = (void*)Unlock;
    g_palette_vt[2] = (void*)Ok1;
    g_palette_vt[6] = (void*)SetEntries;
    g_clipper_vt[2] = (void*)Ok1;
    g_clipper_vt[8] = (void*)SetHWnd;
    void** d = g_ddraw_vt;
    d[2] = (void*)Ok1;
    d[4] = (void*)CreateClipper;
    d[5] = (void*)CreatePalette_;
    d[6] = (void*)CreateSurface;
    d[8] = (void*)EnumDisplayModes;
    d[11] = (void*)GetCaps;
    d[12] = (void*)GetDisplayMode;
    d[19] = (void*)Ok1;   // RestoreDisplayMode
    d[20] = (void*)SetCooperativeLevel;
    d[21] = (void*)SetDisplayMode;
    *out = &g_ddraw;
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD why, void*)
{
    if (why == DLL_PROCESS_ATTACH) {
        setvbuf(stdout, 0, _IONBF, 0);
        Log("orig: our ddraw.dll is loaded");
        GetEnvironmentVariableA("ORIG_INPUT", g_script, sizeof g_script - 1);
        g_real_time = (DWORD(WINAPI*)())GetProcAddress(GetModuleHandleA("winmm.dll"), "timeGetTime");
        void* ticks = (void*)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetTickCount");
        Redirect(GetModuleHandleA(0), (void*)g_real_time, (void*)Clock);
        Redirect(GetModuleHandleA(0), ticks, (void*)Clock);
        g_real_peek = (BOOL(WINAPI*)(MSG*, HWND, UINT, UINT, UINT))GetProcAddress(GetModuleHandleA("user32.dll"), "PeekMessageA");
        Redirect(GetModuleHandleA(0), (void*)g_real_peek, (void*)Peek);
        if (getenv("AOE_TEST_RAND")) {
            Replace(0x5fca45, (void*)Rand);
            Replace(0x5fca3b, (void*)Srand);
        }
        if (getenv("AOE_TEST_WORLD")) {
            static const struct { const char* name; void* ours; } calls[] = {
                { "GetMessageA", (void*)GetMessage_ }, { "ShowWindow", (void*)ShowWindow_ }, { "SetFocus", (void*)SetFocus_ },
                { "SetForegroundWindow", (void*)SetForegroundWindow_ },
            };
            for (int i = 0; i < 4; i++)
                Redirect(GetModuleHandleA(0), (void*)GetProcAddress(GetModuleHandleA("user32.dll"), calls[i].name), calls[i].ours);
        }
        Redirect(self, (void*)g_real_time, (void*)Clock);
    }
    return TRUE;
}
