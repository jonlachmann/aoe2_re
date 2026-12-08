// C_vt61E15C — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "game/PalEntry422FF0.hpp"
#include "gfx/TDrawArea.hpp"
extern void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                                 int percent, int a5, int a6);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td4235c0 {
public:
    int field_00;                 // +0x00 vtable word
    char pad_04[4];
    void* field_08;               // +0x08 palette map
    void Other_4235c0();
};
class Sd423360 {
public:
    Sd423360* D_423360(int flags);
};

// 0x4233E0 — ctor of the vtable-0x61E15C colour-remap object (dtor 0x423360):
// take the palette from `src` (or the draw area via 0x461C70), blend it toward
// `tint` by `percent` through 0x422E20, then for every blended entry store the
// index of the nearest original colour (squared RGB distance) in the 256-byte
// table at +0x08.
extern void* __cdecl sub_5F8F60(int a1);
class TPalMap4233E0 {
public:
    virtual void slot_000();
    int field_04;               // +0x04
    unsigned char* map_08;      // +0x08, 256-entry nearest-colour table
    int f_0C, f_10, f_14, f_18, f_1C, f_20, f_24, f_28, f_2C, f_30;
    unsigned char b34, b35, b36, b37;
    TPalMap4233E0* Init_4233E0(TDrawArea* area, int percent, PalEntry422FF0* tint,
                               PalEntry422FF0* src);
    TPalMap4233E0* Init_423260(int fd);
    TPalMap4233E0* Init_423380(void* f, int type);
    void Save_4235F0(int fd);
};
void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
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
TPalMap4233E0* TPalMap4233E0::Init_423260(int fd)
{
    *(int*)this = 0x61e15c;
    rge_read_4BE980(fd, &field_04, 4);
    rge_read_4BE980(fd, &f_0C, 4);
    rge_read_4BE980(fd, &f_10, 4);
    rge_read_4BE980(fd, &f_14, 4);
    rge_read_4BE980(fd, &f_18, 4);
    rge_read_4BE980(fd, &f_1C, 4);
    rge_read_4BE980(fd, &f_20, 4);
    rge_read_4BE980(fd, &f_24, 4);
    rge_read_4BE980(fd, &f_28, 4);
    map_08 = 0;
    if (field_04 == 10)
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
Sd423360* Sd423360::D_423360(int flags)
{
    ((Td4235c0*)this)->Other_4235c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
// 0x423380 — ctor from a text line: type into +0x04, then the eight dwords
// +0x0C..+0x28 via fscanf("%d %d %d %d %d %d %d %d"). Clears +0x08, +0x2C..+0x37.
typedef int (__cdecl *Fscanf8Fn_423380)(void* f, const char* fmt, int* a, int* b, int* c,
                                        int* d, int* e, int* g, int* h, int* k);
MATCH_FUNC(0x423380)
TPalMap4233E0* TPalMap4233E0::Init_423380(void* f, int type)
{
    *(int*)this = 0x61e15c;
    field_04 = type;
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
TPalMap4233E0* TPalMap4233E0::Init_4233E0(TDrawArea* area, int percent, PalEntry422FF0* tint,
                                          PalEntry422FF0* src)
{
    PalEntry422FF0 target;
    PalEntry422FF0 pal[256];
    PalEntry422FF0 blended[256];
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
            pal[i].r = src[i].r;
            pal[i].g = src[i].g;
            pal[i].b = src[i].b;
            pal[i].f = src[i].f;
        }
    }
    if (tint == 0)
    {
        target.r = 0;
        target.b = 0;
        target.g = 0;
        target.f = 0;
    }
    else
    {
        target.r = tint->r;
        target.b = tint->b;
        target.g = tint->g;
        target.f = tint->f;
    }
    field_04 = -1;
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
        r = blended[i].r;
        g = blended[i].g;
        b = blended[i].b;
        for (; k <= 255; k++)
        {
            dr = r - pal[k].r;
            dg = g - pal[k].g;
            db = b - pal[k].b;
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
void Td4235c0::Other_4235c0()
{
    void* p = field_08;
    field_00 = 0x61e15c;
    if (p)
    {
        sub_5F90B0(p);
        field_08 = 0;
    }
}

// 0x4235F0 — write the nine dwords +0x04, +0x0C..+0x28 (rge_write 0x4BEBD0).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x4235F0)
void TPalMap4233E0::Save_4235F0(int fd)
{
    sub_4BEBD0(fd, &field_04, 4);
    sub_4BEBD0(fd, &f_0C, 4);
    sub_4BEBD0(fd, &f_10, 4);
    sub_4BEBD0(fd, &f_14, 4);
    sub_4BEBD0(fd, &f_18, 4);
    sub_4BEBD0(fd, &f_1C, 4);
    sub_4BEBD0(fd, &f_20, 4);
    sub_4BEBD0(fd, &f_24, 4);
    sub_4BEBD0(fd, &f_28, 4);
}
