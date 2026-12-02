// C_vt61E15C — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "game/PalEntry422FF0.hpp"
class TDrawArea {
public:
    void CopyPalette_461C70(int* dest);
};
extern void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                                 int percent, int a5, int a6);

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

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
};
void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                          int percent, int a5, int a6);
MATCH_FUNC(0x423360)
Sd423360* Sd423360::D_423360(int flags)
{
    ((Td4235c0*)this)->Other_4235c0();
    if (flags & 1)
        sub_5F90B0((int)this);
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
        sub_5F90B0((int)p);
        field_08 = 0;
    }
}
