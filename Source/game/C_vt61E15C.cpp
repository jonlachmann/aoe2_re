// RGE_Color_Table — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt61E15C.hpp"
#include "matched_mem.h"
#include "game/PalEntry422FF0.hpp"
#include "gfx/TDrawArea.hpp"
extern void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                                 int percent, int a5, int a6);

// 0x422E20/0x422FF0 — palette blend and timed fade helpers (0x4233E0 below
// blends through 0x422E20).
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x422E20 — blend each palette entry toward the `target` colour (passed as a
// packed r,g,b,f dword) by `percent`: sort r/g/b descending, lightness =
// (mid+min)*(255-max)/512 + max, new channel = from + (target*light/255 -
// from) * percent / 100. Entries a5/a6 are copied unchanged.
MATCH_FUNC(0x422E20)
void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                          int percent, int a5, int a6)
{
    int c[3];
    int i, j, k, t, lum;
    for (i = 0; i < 256; i++)
    {
        if (i == a5 || i == a6)
        {
            out[i].peRed = from[i].peRed;
            out[i].peGreen = from[i].peGreen;
            out[i].peBlue = from[i].peBlue;
            out[i].peFlags = from[i].peFlags;
        }
        else
        {
            c[0] = from[i].peRed;
            c[1] = from[i].peGreen;
            c[2] = from[i].peBlue;
            for (k = 0; k < 2; k++)
                for (j = 0; j < 2; j++)
                    if (c[j] < c[j + 1])
                    {
                        t = c[j];
                        c[j] = c[j + 1];
                        c[j + 1] = t;
                    }
            lum = (c[1] + c[2]) * (255 - c[0]) / 512 + c[0];
            out[i].peRed = from[i].peRed + ((((unsigned char*)&target)[0] * lum / 255 - from[i].peRed) * percent / 100);
            out[i].peGreen = from[i].peGreen + ((((unsigned char*)&target)[1] * lum / 255 - from[i].peGreen) * percent / 100);
            out[i].peBlue = from[i].peBlue + ((((unsigned char*)&target)[2] * lum / 255 - from[i].peBlue) * percent / 100);
            out[i].peFlags = from[i].peFlags;
        }
    }
}

MATCH_FUNC(0x422FF0)
void __cdecl FadePalette_422FF0(TDrawArea* area, int target, float duration, char fade_in,
                                PaletteEntry* src, int a5, int a6)
{
    char done = 0;
    PaletteEntry from[256];
    PaletteEntry out[256];
    int i;

    for (i = 0; i < 256; i++)
    {
        from[i].peRed = 0;
        out[i].peRed = 0;
        from[i].peBlue = 0;
        out[i].peBlue = 0;
        from[i].peGreen = 0;
        out[i].peGreen = 0;
        from[i].peFlags = 0;
        out[i].peFlags = 0;
    }
    if (src == 0)
    {
        area->CopyPalette_461C70((int*)from);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            from[i].peRed = src[i].peRed;
            from[i].peBlue = src[i].peBlue;
            from[i].peGreen = src[i].peGreen;
            from[i].peFlags = src[i].peFlags;
        }
    }

    int start = timeGetTime();
    float dur2 = duration * duration;
    int percent;
    float t;
    if (fade_in == 1)
    {
        do
        {
            t = (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) >= 100)
            {
                percent = 100;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->SetPalette_461CA0((char*)out);
        } while (!done);
    }
    else
    {
        do
        {
            t = duration - (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) <= 0)
            {
                percent = 0;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->SetPalette_461CA0((char*)out);
        } while (!done);
    }
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x4233E0 — ctor of the vtable-0x61E15C colour-remap object (dtor 0x423360):
// take the palette from `src` (or the draw area via 0x461C70), blend it toward
// `tint` by `percent` through 0x422E20, then for every blended entry store the
// index of the nearest original colour (squared RGB distance) in the 256-byte
// table at +0x08.
extern void* __cdecl sub_5F8F60(int a1);
void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                          int percent, int a5, int a6);
// 0x423260 — ctor from a world file (TWorldColor, read by 0x5E3FD0): read
// the nine dwords +0x04, +0x0C..+0x28; type 10 loads the 256-entry +0x08 map
// from data\\shadow.col ("%d" per entry). Clears +0x2C..+0x37.
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5FCE01(const char* name, const char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                                // fclose
extern int __cdecl sub_5FE1FC(void* f, const char* fmt, ...);          // fscanf
typedef int (__cdecl *Fscanf3Fn_423260)(void* f, const char* fmt, int* v);
// 0x423380 — ctor from a text line: type into +0x04, then the eight dwords
// +0x0C..+0x28 via fscanf("%d %d %d %d %d %d %d %d"). Clears +0x08, +0x2C..+0x37.
typedef int (__cdecl *Fscanf8Fn_423380)(void* f, const char* fmt, int* a, int* b, int* c,
                                        int* d, int* e, int* g, int* h, int* k);

// 0x4235F0 — write the nine dwords +0x04, +0x0C..+0x28 (rge_write 0x4BEBD0).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
