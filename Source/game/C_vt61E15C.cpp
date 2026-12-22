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
MATCH_FUNC(0x423260)
RGE_Color_Table* RGE_Color_Table::Init_423260(int fd)
{
    *(int*)this = 0x61e15c;
    rge_read_4BE980(fd, &type_04, 4);
    rge_read_4BE980(fd, &f_0C, 4);
    rge_read_4BE980(fd, &f_10, 4);
    rge_read_4BE980(fd, &f_14, 4);
    rge_read_4BE980(fd, &f_18, 4);
    rge_read_4BE980(fd, &f_1C, 4);
    rge_read_4BE980(fd, &f_20, 4);
    rge_read_4BE980(fd, &f_24, 4);
    rge_read_4BE980(fd, &f_28, 4);
    map_08 = 0;
    if (type_04 == 10)
    {
        map_08 = (unsigned char*)sub_5F8F60(0x100);
        void* f = sub_5FCE01("data\\shadow.col", "r");
        if (f != 0)
        {
            for (int i = 0; i < 256; i++)
            {
                int v;
                ((Fscanf3Fn_423260)sub_5FE1FC)(f, "%d", &v);
                map_08[i] = (unsigned char)v;
            }
            sub_5FCD00(f);
        }
    }
    f_2C = 0;
    f_30 = 0;
    b34 = 0;
    b35 = 0;
    b36 = 0;
    b37 = 0;
    return this;
}
MATCH_FUNC(0x423360)
RGE_Color_Table* RGE_Color_Table::D_423360(int flags)
{
    Other_4235c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
// 0x423380 — ctor from a text line: type into +0x04, then the eight dwords
// +0x0C..+0x28 via fscanf("%d %d %d %d %d %d %d %d"). Clears +0x08, +0x2C..+0x37.
typedef int (__cdecl *Fscanf8Fn_423380)(void* f, const char* fmt, int* a, int* b, int* c,
                                        int* d, int* e, int* g, int* h, int* k);
MATCH_FUNC(0x423380)
RGE_Color_Table* RGE_Color_Table::Init_423380(void* f, int type)
{
    *(int*)this = 0x61e15c;
    type_04 = type;
    ((Fscanf8Fn_423380)sub_5FE1FC)(f, "%d %d %d %d %d %d %d %d", &f_0C, &f_10, &f_14, &f_18,
                                   &f_1C, &f_20, &f_24, &f_28);
    map_08 = 0;
    f_2C = 0;
    f_30 = 0;
    b34 = 0;
    b35 = 0;
    b36 = 0;
    b37 = 0;
    return this;
}
MATCH_FUNC(0x4233E0)
RGE_Color_Table* RGE_Color_Table::Init_4233E0(TDrawArea* area, int percent, PaletteEntry* tint,
                                    PaletteEntry* src)
{
    PaletteEntry target;
    PaletteEntry pal[256];
    PaletteEntry blended[256];
    int i, k, best, bestd, d, r, g, b, dr, dg, db;

    *(int*)this = 0x61e15c;
    if (src == 0)
    {
        area->CopyPalette_461C70((int*)pal);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            pal[i].peRed = src[i].peRed;
            pal[i].peGreen = src[i].peGreen;
            pal[i].peBlue = src[i].peBlue;
            pal[i].peFlags = src[i].peFlags;
        }
    }
    if (tint == 0)
    {
        target.peRed = 0;
        target.peBlue = 0;
        target.peGreen = 0;
        target.peFlags = 0;
    }
    else
    {
        target.peRed = tint->peRed;
        target.peBlue = tint->peBlue;
        target.peGreen = tint->peGreen;
        target.peFlags = tint->peFlags;
    }
    type_04 = -1;
    f_0C = -1;
    f_10 = -1;
    f_14 = -1;
    f_18 = -1;
    f_1C = -1;
    f_20 = -1;
    f_24 = -1;
    f_28 = -1;
    f_2C = -1;
    f_30 = -1;
    b34 = 0xff;
    b35 = 0xff;
    b36 = 0xff;
    b37 = 0xff;
    map_08 = (unsigned char*)sub_5F8F60(0x100);
    Blend_422E20(pal, blended, *(int*)&target, percent, -1, -1);
    for (i = 0; i <= 255; i++)
    {
        best = 0;
        bestd = 20000;
        k = 0;
        r = blended[i].peRed;
        g = blended[i].peGreen;
        b = blended[i].peBlue;
        for (; k <= 255; k++)
        {
            dr = r - pal[k].peRed;
            dg = g - pal[k].peGreen;
            db = b - pal[k].peBlue;
            d = db * db + dg * dg + dr * dr;
            if (d < bestd)
            {
                bestd = d;
                best = k;
            }
        }
        map_08[i] = (unsigned char)best;
    }
    return this;
}
// 0x4235C0 — reset the palette-map object: reinstall the 0x61E15C vtable and
// release the +0x08 table when present.
MATCH_FUNC(0x4235C0)
void RGE_Color_Table::Other_4235c0()
{
    void* p = map_08;
    vptr_00 = 0x61e15c;
    if (p)
    {
        sub_5F90B0(p);
        map_08 = 0;
    }
}

// 0x4235F0 — write the nine dwords +0x04, +0x0C..+0x28 (rge_write 0x4BEBD0).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x4235F0)
void RGE_Color_Table::Save_4235F0(int fd)
{
    sub_4BEBD0(fd, &type_04, 4);
    sub_4BEBD0(fd, &f_0C, 4);
    sub_4BEBD0(fd, &f_10, 4);
    sub_4BEBD0(fd, &f_14, 4);
    sub_4BEBD0(fd, &f_18, 4);
    sub_4BEBD0(fd, &f_1C, 4);
    sub_4BEBD0(fd, &f_20, 4);
    sub_4BEBD0(fd, &f_24, 4);
    sub_4BEBD0(fd, &f_28, 4);
}
