// Video on SDL3: the DirectDraw objects the draw system (gfx/C_cluster_45DF20.cpp) and the draw
// areas (gfx/tdrawarea.cpp) use. All drawing stays the game's own 8-bit code; here surfaces are
// plain memory, and what reaches the primary surface goes through the palette into one texture.
//
// The interfaces are C tables of function pointers: slot = original byte offset / 4. Slots the
// game does not call stay null. The GDI palettes the game loads its colours into are here too.
#include <stdlib.h>
#include <string.h>
#include <vector>
#include "platform/window.h"

struct Colour { unsigned char r, g, b, flags; };   // PALETTEENTRY
struct Rect { int l, t, r, b; };
struct SurfDesc {   // DDSURFACEDESC, as T45DFSurfDesc lays it out with 64-bit pointers
    int size, flags, h, w, pitch, back, refresh, alpha, reserved;
    unsigned char* bits;
    int keys[8];
    int pf_size, pf_flags, pf_fourcc, pf_bits, pf_r, pf_g, pf_b, pf_a;
    int caps;
};
struct BltFx { int size, pad[19], fill, rest[4]; };
struct Caps { int size, caps, caps2, ckey; };

enum { SURF_CAPS_PRIMARY = 0x200, SURF_CAPS_SYSMEM = 0x800, BLT_FILL = 0x400, BLT_KEYSRC = 0x8000, BLTFAST_KEYSRC = 1 };
static const long NOCLIPPER = 0x88760238;   // the value the callers compare with

struct Surface { void** vtbl; unsigned char* bits; int w, h, pitch, caps, key; void* clipper; };
struct Object { void** vtbl; };

static Surface* g_primary;
static Colour g_palette[256];
static SDL_Texture* g_texture;
static int g_tex_w, g_tex_h;
static bool g_dirty;
static Uint64 g_shown;

static const char* g_shot;   // PlatformShot: the file to save to
// ---- to the screen
static void Show()
{
    g_dirty = false;
    g_shown = SDL_GetTicks();
    SDL_Renderer* r = PlatformRenderer();
    if (!g_primary || !r)
        return;
    if (!g_texture || g_tex_w != g_primary->w || g_tex_h != g_primary->h) {
        if (g_texture)
            SDL_DestroyTexture(g_texture);
        g_tex_w = g_primary->w;
        g_tex_h = g_primary->h;
        g_texture = SDL_CreateTexture(r, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, g_tex_w, g_tex_h);
        if (!g_texture)
            return;
        SDL_SetTextureScaleMode(g_texture, SDL_SCALEMODE_LINEAR);
    }
    Uint32 lut[256];
    for (int i = 0; i < 256; i++)
        lut[i] = 0xff000000u | g_palette[i].r << 16 | g_palette[i].g << 8 | g_palette[i].b;
    void* px;
    int pitch;
    if (!SDL_LockTexture(g_texture, 0, &px, &pitch))
        return;
    PlatformBits frame = { g_primary->bits, g_primary->w, g_primary->h, g_primary->pitch };
    static std::vector<unsigned char> copy;
    if (PlatformEditsShown()) {   // text boxes lie over the game's own picture
        copy.assign(frame.bits, frame.bits + frame.pitch * frame.h);
        frame.bits = &copy[0];
        PlatformDrawEdits(frame);
    }
    for (int y = 0; y < g_tex_h; y++) {
        const unsigned char* s = frame.bits + y * frame.pitch;
        Uint32* d = (Uint32*)((char*)px + y * pitch);
        for (int x = 0; x < g_tex_w; x++)
            d[x] = lut[s[x]];
    }
    SDL_UnlockTexture(g_texture);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    SDL_RenderTexture(r, g_texture, 0, 0);
    // for automated runs: AOE_SHOT=FILE.bmp keeps the latest frame, once a second
    static Uint64 last;
    const char* shot = g_shot ? g_shot : getenv("AOE_SHOT");
    if (shot && (g_shot || g_shown >= last + 1000)) {
        if (!g_shot)
            last = g_shown;
        if (SDL_Surface* s = SDL_RenderReadPixels(r, 0)) {
            SDL_SaveBMP(s, shot);
            SDL_DestroySurface(s);
        }
    }
    SDL_RenderPresent(r);
}

// Drawing marks the picture dirty; the message pump shows it. Loading screens draw without
// pumping, so a change also shows itself when the last one is a frame old.
void PlatformPresent() { if (g_dirty || PlatformEditsBlinked()) Show(); }
void PlatformRepaint() { g_dirty = true; }
void PlatformShot(const char* file)
{
    g_shot = file;
    Show();
    g_shot = 0;
}
static void Changed()
{
    g_dirty = true;
    if (SDL_GetTicks() >= g_shown + 16)
        Show();
}
void PlatformVideoClosed() { g_texture = 0; }   // the renderer takes its textures with it

// ---- surfaces
static long Ok1(void*) { return 0; }
static long SurfaceRelease(Surface* s)
{
    if (s == g_primary)
        g_primary = 0;
    free(s->bits);
    free(s);
    return 0;
}

static long Copy(Surface* d, int dx, int dy, Surface* s, const Rect& r, bool key)
{
    int sx = r.l, sy = r.t, w = r.r - r.l, h = r.b - r.t;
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
    bool up = d == s && dy > sy;   // overlapping: last row first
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

static long Blt(Surface* d, const Rect* dr, Surface* s, const Rect* sr, int flags, const BltFx* fx)
{
    Rect all = { 0, 0, d->w, d->h }, to = dr ? *dr : all;
    if (flags & BLT_FILL) {
        if (to.l < 0) to.l = 0;
        if (to.t < 0) to.t = 0;
        if (to.r > d->w) to.r = d->w;
        if (to.b > d->h) to.b = d->h;
        for (int y = to.t; y < to.b && to.l < to.r; y++)
            memset(d->bits + y * d->pitch + to.l, fx->fill, to.r - to.l);
        if (d == g_primary)
            Changed();
        return 0;
    }
    if (!s)
        return 0;
    Rect whole = { 0, 0, s->w, s->h }, from = sr ? *sr : whole;
    // the game never stretches; a rectangle that differs is cut to the smaller size
    if (from.r - from.l > to.r - to.l) from.r = from.l + to.r - to.l;
    if (from.b - from.t > to.b - to.t) from.b = from.t + to.b - to.t;
    return Copy(d, to.l, to.t, s, from, (flags & BLT_KEYSRC) != 0);
}
static long BltFast(Surface* d, int x, int y, Surface* s, const Rect* sr, int flags)
{
    Rect whole = { 0, 0, s->w, s->h };
    return Copy(d, x, y, s, sr ? *sr : whole, (flags & BLTFAST_KEYSRC) != 0);
}

static void Describe(SurfDesc* o, int w, int h, int pitch, unsigned char* bits, int caps)
{
    o->h = h;
    o->w = w;
    o->pitch = pitch;
    o->bits = bits;
    o->pf_size = 32;
    o->pf_flags = 0x60;   // RGB, 8-bit palette
    o->pf_bits = 8;
    o->caps = caps;
}
static long GetSurfaceDesc(Surface* s, SurfDesc* o) { Describe(o, s->w, s->h, s->pitch, s->bits, s->caps); return 0; }
static long Lock(Surface* s, const Rect*, SurfDesc* o, int, int) { return GetSurfaceDesc(s, o); }
static long Unlock(Surface* s, void*)
{
    if (s == g_primary)
        Changed();
    return 0;
}
static long SetColorKey(Surface* s, int, const int* range) { s->key = range[0] & 0xff; return 0; }
static long GetClipper(Surface* s, void** out)
{
    *out = s->clipper;
    return s->clipper ? 0 : NOCLIPPER;
}
static long SetClipper(Surface* s, void* c) { s->clipper = c; return 0; }
static long SetPalette(Surface*, void*) { return 0; }   // there is one palette
static long SurfaceGetDC(Surface* s, int* dc)
{
    PlatformBits b = { s->bits, s->w, s->h, s->pitch };
    *dc = PlatformOpenDC(b);
    return 0;
}
static long SurfaceReleaseDC(Surface* s, int dc)
{
    PlatformCloseDC(dc);
    if (s == g_primary)
        Changed();
    return 0;
}
const unsigned char* PlatformPalette() { return &g_palette[0].r; }

static void* g_surface_vt[33];

// ---- palette, clipper
static long SetEntries(void*, int, int start, int n, const Colour* c)
{
    for (int i = 0; i < n && start + i < 256; i++)
        if (start + i >= 0)
            g_palette[start + i] = c[i];
    Changed();
    return 0;
}
static long SetHWnd(void*, int, void*) { return 0; }
static void* g_palette_vt[7];
static void* g_clipper_vt[9];
static Object g_palette_object = { g_palette_vt }, g_clipper_object = { g_clipper_vt };

// ---- IDirectDraw
static long CreateClipper(void*, int, Object** out, void*) { *out = &g_clipper_object; return 0; }
static long CreateDDPalette(void*, int, const Colour* c, Object** out, void*)
{
    *out = &g_palette_object;
    return SetEntries(0, 0, 0, 256, c);
}
static long CreateSurface(void*, const SurfDesc* sd, Surface** out, void*)
{
    int w = sd->w, h = sd->h, caps = sd->caps;
    if (caps & SURF_CAPS_PRIMARY)
        PlatformSize(&w, &h);
    if (w <= 0 || h <= 0)
        return 1;
    Surface* s = (Surface*)calloc(1, sizeof *s);
    s->vtbl = g_surface_vt;
    s->w = w;
    s->h = h;
    s->pitch = (w + 7) & ~7;
    s->key = -1;
    s->caps = caps | SURF_CAPS_SYSMEM;
    // the row fillers write whole dwords, and may pass the last row's end
    s->bits = (unsigned char*)calloc(1, (size_t)s->pitch * h + 64);
    if (caps & SURF_CAPS_PRIMARY)
        g_primary = s;
    *out = s;
    return 0;
}
static long EnumDisplayModes(void*, int, int, void* ctx, int (*each)(SurfDesc*, void*))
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
static long GetCaps(void*, Caps* c, Caps*)
{
    c->caps = c->caps2 = c->ckey = 0;
    return 0;
}
static long GetDisplayMode(void*, SurfDesc* o)
{
    int w, h;
    PlatformSize(&w, &h);
    Describe(o, w, h, w, 0, 0);
    return 0;
}
static long SetCooperativeLevel(void*, void*, int) { return 0; }
static long SetDisplayMode(void*, int w, int h, int bpp)
{
    if (bpp != 8)
        return 1;
    PlatformSetMode(w, h);
    return 0;
}
static void* g_ddraw_vt[22];
static Object g_ddraw = { g_ddraw_vt };

// DirectDrawCreate (the import thunk 0x5ECE5C)
int Hook_5ECE5C(int, long out, int)
{
    void** s = g_surface_vt;
    s[0x08 / 4] = (void*)SurfaceRelease;
    s[0x14 / 4] = (void*)Blt;
    s[0x1c / 4] = (void*)BltFast;
    s[0x34 / 4] = (void*)Ok1;   // GetBltStatus: done
    s[0x3c / 4] = (void*)GetClipper;
    s[0x44 / 4] = (void*)SurfaceGetDC;
    s[0x58 / 4] = (void*)GetSurfaceDesc;
    s[0x60 / 4] = (void*)Ok1;   // IsLost: never
    s[0x64 / 4] = (void*)Lock;
    s[0x68 / 4] = (void*)SurfaceReleaseDC;
    s[0x6c / 4] = (void*)Ok1;   // Restore
    s[0x70 / 4] = (void*)SetClipper;
    s[0x74 / 4] = (void*)SetColorKey;
    s[0x7c / 4] = (void*)SetPalette;
    s[0x80 / 4] = (void*)Unlock;
    g_palette_vt[0x08 / 4] = (void*)Ok1;
    g_palette_vt[0x18 / 4] = (void*)SetEntries;
    g_clipper_vt[0x08 / 4] = (void*)Ok1;
    g_clipper_vt[0x20 / 4] = (void*)SetHWnd;
    void** d = g_ddraw_vt;
    d[0x08 / 4] = (void*)Ok1;
    d[0x10 / 4] = (void*)CreateClipper;
    d[0x14 / 4] = (void*)CreateDDPalette;
    d[0x18 / 4] = (void*)CreateSurface;
    d[0x20 / 4] = (void*)EnumDisplayModes;
    d[0x2c / 4] = (void*)GetCaps;
    d[0x30 / 4] = (void*)GetDisplayMode;
    d[0x28 / 4] = (void*)Ok1;   // FlipToGDISurface
    d[0x4c / 4] = (void*)Ok1;   // RestoreDisplayMode
    d[0x50 / 4] = (void*)SetCooperativeLevel;
    d[0x54 / 4] = (void*)SetDisplayMode;
    *(Object**)out = &g_ddraw;
    return 0;
}

// ---- GDI palettes
static std::vector<Colour*> g_gdi_palettes;   // handle - 0x5000
static Colour* Palette(int h)
{
    unsigned i = (unsigned)h - 0x5000;
    return i < g_gdi_palettes.size() ? g_gdi_palettes[i] : 0;
}
extern "C" void* CreatePalette(const void* log)
{
    const unsigned short* head = (const unsigned short*)log;   // version, count, entries
    Colour* c = (Colour*)calloc(256, sizeof *c);
    memcpy(c, head + 2, (head[1] < 256 ? head[1] : 256) * sizeof *c);
    g_gdi_palettes.push_back(c);
    return (void*)(0x5000 + g_gdi_palettes.size() - 1);
}
extern "C" unsigned GetPaletteEntries(int h, unsigned start, unsigned n, Colour* out)
{
    Colour* c = Palette(h);
    if (!c || start >= 256)
        return 0;
    if (n > 256 - start)
        n = 256 - start;
    memcpy(out, c + start, n * sizeof *c);
    return n;
}
extern "C" unsigned SetPaletteEntries(int h, unsigned start, unsigned n, const Colour* in)
{
    Colour* c = Palette(h);
    if (!c || start >= 256)
        return 0;
    if (n > 256 - start)
        n = 256 - start;
    memcpy(c + start, in, n * sizeof *c);
    return n;
}
extern "C" int DeleteObject(int h)
{
    if (Colour* c = Palette(h)) {
        free(c);
        g_gdi_palettes[h - 0x5000] = 0;
        return 1;
    }
    return PlatformDeleteObject(h);
}
extern "C" void* SelectPalette(int, int, int) { return 0; }
extern "C" unsigned RealizePalette(int) { return 0; }

// ---- the screen's DC: only asked what the display can do
extern "C" void* GetDC(int) { return (void*)1; }
extern "C" int ReleaseDC(int, int) { return 1; }
extern "C" void* CreateICA(const char*, const char*, const char*, const void*) { return (void*)1; }
extern "C" int DeleteDC(int) { return 1; }
extern "C" int GetDeviceCaps(int, int what)
{
    int w, h;
    PlatformSize(&w, &h);
    return what == 8 ? 1600 : what == 10 ? 1200 : what == 12 ? 8 : 0;   // HORZRES, VERTRES, BITSPIXEL
}
