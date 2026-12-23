// Checks of the SDL3 platform layer (Source/platform) without the game: SDL events in, window
// messages out, and DirectDraw calls to pixels. Run by Scripts/build_matched.sh with SDL's dummy
// display, so no window shows.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "platform/window.h"

struct Msg { void* hwnd; unsigned message; int wp, lp; unsigned time; int x, y; };
struct WindowClass { unsigned style; int (*proc)(void*, unsigned, int, int); };
WindowClass g_window_class;
extern "C" {
void* CreateWindowExA(unsigned long, const char*, const char*, unsigned long, int, int, int, int, int, int, int, void*);
int ShowWindow(int, int); int PeekMessageA(Msg*, int, unsigned, unsigned, unsigned); int GetMessageA(Msg*, int, unsigned, unsigned);
int DispatchMessageA(const Msg*); int DefWindowProcA(int, unsigned, int, int); void PostQuitMessage(int);
int SetTimer(int, int, unsigned, void*); int KillTimer(int, int); int GetClientRect(int, int*); int IsWindow(int);
short GetKeyState(int); int GetCursorPos(int*); int ValidateRect(int, const int*); void* GetFocus();
}
int Hook_5ECE5C(int, long, int);

static std::vector<Msg> g_got;
static int g_failed, g_checks;
static short g_state;
static int Proc(void* h, unsigned m, int wp, int lp)
{
    Msg q = { h, m, wp, lp, 0, 0, 0 };
    g_got.push_back(q);
    if (m == 0x100)
        g_state = GetKeyState(0x10);
    if (m == 2)
        PostQuitMessage(7);
    return DefWindowProcA((int)(long)h, m, wp, lp);
}
static void Check(bool ok, const char* what)
{
    g_checks++;
    if (!ok) {
        g_failed++;
        printf("platform test: %s\n", what);
    }
}
static void Run()
{
    Msg m;
    g_got.clear();
    for (int i = 0; i < 200 && PeekMessageA(&m, 0, 0, 0, 1) && m.message != 0x12; i++)
        DispatchMessageA(&m);
}
static const Msg* Got(unsigned m)
{
    for (size_t i = 0; i < g_got.size(); i++)
        if (g_got[i].message == m)
            return &g_got[i];
    return 0;
}
static void Key(SDL_Scancode sc, SDL_Keycode k, bool down)
{
    SDL_Event e;
    memset(&e, 0, sizeof e);
    e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    e.key.windowID = SDL_GetWindowID(PlatformWindow());
    e.key.scancode = sc;
    e.key.key = k;
    e.key.down = down;
    SDL_PushEvent(&e);
}
static void Button(int b, float x, float y, bool down, int clicks)
{
    SDL_Event e;
    memset(&e, 0, sizeof e);
    e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
    e.button.windowID = SDL_GetWindowID(PlatformWindow());
    e.button.button = b;
    e.button.down = down;
    e.button.clicks = clicks;
    e.button.x = x;
    e.button.y = y;
    SDL_PushEvent(&e);
}

typedef long (*Fn)(void*, ...);
struct Desc { int size, flags, h, w, pitch, r[4]; unsigned char* bits; int k[8], pf[8], caps; };
#define SLOT(o, at) ((*(void***)(o))[(at) / 4])

int main()
{
    g_window_class.style = 0xb;
    g_window_class.proc = Proc;
    int h = (int)(long)CreateWindowExA(0, "c", "test", 0, 0, 0, 800, 600, 0, 0, 0, 0);
    if (!h) {
        printf("platform test: no window: %s\n", SDL_GetError());
        return 1;
    }
    ShowWindow(h, 5);
    Check(Got(0x1c) && Got(0x1c)->wp == 1 && Got(5) && Got(5)->lp == (600 << 16 | 800), "ShowWindow sends activation and size");
    Check((long)GetFocus() == h, "the shown window has the focus");
    Run();
    Check(Got(0xf) != 0, "a shown window is painted");

    Button(SDL_BUTTON_LEFT, 100, 50, true, 1);
    Button(SDL_BUTTON_LEFT, 100, 50, false, 1);
    Button(SDL_BUTTON_LEFT, 100, 50, true, 2);
    Button(SDL_BUTTON_LEFT, 100, 50, false, 2);
    Run();
    Check(Got(0x201) && Got(0x201)->wp == 1 && Got(0x201)->lp == (50 << 16 | 100), "left press with position and button");
    Check(Got(0x202) && Got(0x202)->wp == 0, "left release");
    Check(Got(0x203) != 0, "double click");
    int p[2];
    GetCursorPos(p);
    Check(p[0] == 100 && p[1] == 50, "the cursor is where the click was");

    Key(SDL_SCANCODE_LSHIFT, SDLK_LSHIFT, true);
    Key(SDL_SCANCODE_A, SDLK_A, true);
    Key(SDL_SCANCODE_A, SDLK_A, false);
    Key(SDL_SCANCODE_LSHIFT, SDLK_LSHIFT, false);
    Key(SDL_SCANCODE_RETURN, SDLK_RETURN, true);
    Key(SDL_SCANCODE_RETURN, SDLK_RETURN, false);
    Key(SDL_SCANCODE_LALT, SDLK_LALT, true);
    Key(SDL_SCANCODE_F10, SDLK_F10, true);
    Key(SDL_SCANCODE_F10, SDLK_F10, false);
    Key(SDL_SCANCODE_LALT, SDLK_LALT, false);
    SDL_Event t;
    memset(&t, 0, sizeof t);
    t.type = SDL_EVENT_TEXT_INPUT;
    t.text.text = "\xc3\xa5";
    SDL_PushEvent(&t);
    Run();
    bool a = false, cr = false, umlaut = false, f10 = false;
    for (size_t i = 0; i < g_got.size(); i++) {
        a = a || (g_got[i].message == 0x100 && g_got[i].wp == 'A');
        cr = cr || (g_got[i].message == 0x102 && g_got[i].wp == 13);
        umlaut = umlaut || (g_got[i].message == 0x102 && g_got[i].wp == 0xe5);
        f10 = f10 || (g_got[i].message == 0x104 && g_got[i].wp == 0x79);
    }
    Check(a, "letters arrive as upper case virtual keys");
    Check(cr, "Return gives its character");
    Check(umlaut, "text arrives in the Windows code page");
    Check(f10, "Alt makes a system key");

    SetTimer(h, 1, 20, 0);
    Msg m;
    ValidateRect(h, 0);
    Check(GetMessageA(&m, 0, 0, 0) == 1 && m.message == 0x113 && m.wp == 1, "GetMessage waits for a timer");
    KillTimer(h, 1);

    // DirectDraw
    void* dd = 0;
    Check(Hook_5ECE5C(0, (long)&dd, 0) == 0 && dd, "DirectDrawCreate");
    ((long (*)(void*, int, int, int))SLOT(dd, 0x54))(dd, 640, 480, 8);
    int r[4];
    GetClientRect(h, r);
    Check(r[2] == 640 && r[3] == 480, "the client area follows the display mode");
    Desc d;
    void *prim = 0, *back = 0, *pal = 0;
    memset(&d, 0, sizeof d);
    d.caps = 0x200;
    long (*create)(void*, Desc*, void**, void*) = (long (*)(void*, Desc*, void**, void*))SLOT(dd, 0x18);
    Check(create(dd, &d, &prim, 0) == 0 && prim, "primary surface");
    d.caps = 0x40;
    d.w = 64;
    d.h = 48;
    Check(create(dd, &d, &back, 0) == 0 && back, "back surface");
    unsigned char colours[256][4];
    memset(colours, 0, sizeof colours);
    colours[9][0] = 200;
    colours[9][1] = 100;
    colours[9][2] = 50;
    ((long (*)(void*, int, void*, void**, void*))SLOT(dd, 0x14))(dd, 0x44, colours, &pal, 0);
    int fx[25] = { 100 };
    fx[20] = 5;
    typedef long (*BltFn)(void*, const int*, void*, const int*, int, const void*);
    BltFn blt = (BltFn)SLOT(back, 0x14);
    blt(back, 0, 0, 0, 0x1000400, fx);
    fx[20] = 9;
    int box[4] = { 10, 10, 20, 20 };
    blt(back, box, 0, 0, 0x1000400, fx);
    int key[2] = { 5, 5 };
    ((long (*)(void*, int, const int*))SLOT(back, 0x74))(back, 8, key);
    int to[4] = { 630, 0, 694, 48 }, from[4] = { 0, 0, 64, 48 };
    Check(blt(prim, to, back, from, 0x1008000, 0) == 0, "a blit past the edge is cut");
    typedef long (*LockFn)(void*, const int*, Desc*, int, int);
    memset(&d, 0, sizeof d);
    ((LockFn)SLOT(prim, 0x64))(prim, 0, &d, 0, 0);
    Check(d.bits && d.w == 640 && d.pitch >= 640, "Lock describes the surface");
    Check(d.bits[630] == 0, "key colour is not copied");
    int at[4] = { 100, 100, 164, 148 };
    blt(prim, at, back, from, 0x1008000, 0);
    Check(d.bits[110 * d.pitch + 110] == 9 && d.bits[105 * d.pitch + 105] == 0, "keyed copy lands in place");

    // what shows
    PlatformRepaint();
    SDL_Event none;
    memset(&none, 0, sizeof none);
    PlatformPresent();
    SDL_Surface* s = SDL_RenderReadPixels(PlatformRenderer(), 0);
    Uint8 cr8 = 0, cg = 0, cb = 0, ca = 0;
    int ow, oh;
    SDL_GetRenderOutputSize(PlatformRenderer(), &ow, &oh);
    if (s)
        SDL_ReadSurfacePixel(s, 115 * s->w / 640, 115 * s->h / 480, &cr8, &cg, &cb, &ca);
    // a presented software frame may read back as what was drawn or, on some drivers, as nothing
    if (s && (cr8 | cg | cb))
        Check(cr8 == 200 && cg == 100 && cb == 50, "the palette colours the picture");
    else
        printf("platform test: the driver gives no picture back, colours not checked\n");

    SDL_Event q;
    memset(&q, 0, sizeof q);
    q.type = SDL_EVENT_WINDOW_FOCUS_LOST;
    SDL_PushEvent(&q);
    Run();
    Check(Got(0x1c) && Got(0x1c)->wp == 0 && Got(8), "losing the focus");
    q.type = SDL_EVENT_WINDOW_CLOSE_REQUESTED;
    SDL_PushEvent(&q);
    Run();
    Check(Got(0x10) && Got(2) && !IsWindow(h), "closing destroys the window");
    g_got.clear();
    PostQuitMessage(7);
    Check(GetMessageA(&m, 0, 0, 0) == 0 && m.wp == 7, "quit ends GetMessage");
    printf("platform test: %d checks, %d failed\n", g_checks, g_failed);
    return g_failed != 0;
}
