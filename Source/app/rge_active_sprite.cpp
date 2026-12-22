// rge_active_sprite.cpp: TU038 of the original link order (0x41AC60-0x41B020), low confidence; name: inferred: core vt:0x61DE70 RGE_Active_Sprite.
// Classes: vt:0x61DE70
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DDB0.cpp, Source/app/C_vt61DE70.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61DE70.cpp
#include "C_vt61DE70.hpp"
#include "C_vt61DEB8.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x41AC60 — constructor: vtable, graphic, a random start frame for
// graphics flagged 4 (rand() * frames / 0x7FFF, clamped to the last frame),
// and with `shadow` the graphic's 0x525880 setup at (a2, a3).
extern int __cdecl rand_5FCA45();
class G41AC60 { public: void Sound_525880(int a1, int a2, int a3, int a4, int a5, int a6); };

// 0x41AD20 — load ctor: vtable, kind 1, the graphic by saved id from the
// table (-1 = none), then the draw offset, frame and owner-only flag.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);

// 0x41ADD0 — save: kind byte, the graphic's id (+0x72, -1 without one), the
// draw offset, frame and owner-only flag.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
struct G41ADD0 { char pad_00[0x72]; short id_72; };

// ---- from Source/app/C_vt61DDB0.cpp
#include "C_vt61DDB0.hpp"

// 0x41A740 — call the thiscall helper then store the argument at +4.
#include "app/C_vt61DDB0.hpp"

// 0x41A4E0 — slot +0x30: load one sprite record by its flag byte (0 = end,
// 1 = plain sprite 0x41AD20, 2 = animated sprite 0x41B190), prepend it and,
// from data version 9.23 on, read its group/flags/count bytes.
// local view kept: the sprite load ctors need real C++ ctors for the new EH states.
class S41A4E0Plain { public: S41A4E0Plain(int fd, int a2); char pad_00[0x18]; };
class S41A4E0Anim { public: S41A4E0Anim(int fd, int a2); char pad_00[0x2c]; };
extern float g_6611fc;

// 0x41B000 / 0x41B010 — sprite accessors through the +0x04 graphic object
// (0x526430 byte, 20 when absent; 0x5267D0 int, 0 when absent). +0x04 holds a
// guest pointer in an int field, so the bodies are guest-only.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_525610.hpp"   // folded: CC40Sprite, G41A760, S406830, T48F6A0Sub, T48F860Sub, T526430
#include "sim/C_cluster_525610.hpp"

#endif


// WIP: original keeps `gfx` in eax and copies it to edi only inside the
// frame branch (mov edi,eax after the flag test); ours holds it in edi from
// entry (tried param vs local, field_04 reads, short temp).
// Sweep 2: permuter --loose --types no gain; g from field_04 (in branch and/or
// condition), cached flags byte, inline Gfx helpers (Multi/Rand), member
// inline taking g, else-first form: VC6 still coalesces gfx and g in edi.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W5-01: `int r = rand(); C_vt61DEB8_Gfx* g2 = (C_vt61DEB8_Gfx*)field_04;` in
// the branch (g2 read after the call) gets the entry right (gfx in eax, the
// flag byte in cl; 11 lines left: g2 = mov edi,[esi+4] after the call instead
// of mov edi,eax before it). g2 = g / g2 from field_04 before the call: edi.
// w8: a named frames local, g = field_04 reassigned in the branch: no gain.
WIP_FUNC(0x41AC60)
RGE_Active_Sprite* RGE_Active_Sprite::Ctor_41AC60(int gfx, int a2, int a3, unsigned char shadow)
{
    C_vt61DEB8_Gfx* g = (C_vt61DEB8_Gfx*)gfx;
    *(int*)this = 0x61de70;
    *((unsigned char*)this + 8) = 1;
    field_04 = (C_vt61DEB8_Drawer*)(int)g;
    field_0C = 0;
    field_10 = 0;
    field_14 = 0;
    field_16 = 0;
    if (g->flags & 4) {
        field_14 = (unsigned short)(rand_5FCA45() * g->frames / 0x7fff);
        if ((short)field_14 >= g->frames)
            field_14 = g->frames - 1;
    } else
        field_14 = 0;
    if (shadow && field_04)
        ((G41AC60*)field_04)->Sound_525880(0, 1, a2, a3, 0, 0);
    return this;
}

MATCH_FUNC(0x41AD00)
RGE_Active_Sprite* RGE_Active_Sprite::D_41AD00(int flags)
{
    Init_41ADA0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x41AD20)
RGE_Active_Sprite* RGE_Active_Sprite::Load_41AD20(int fd, int* gfx_table)
{
    short id;
    *(int*)this = 0x61de70;
    *((unsigned char*)this + 8) = 1;
    sub_4BE980(fd, &id, 2);
    if (id >= 0)
        field_04 = (C_vt61DEB8_Drawer*)gfx_table[id];
    else
        field_04 = 0;
    sub_4BE980(fd, &field_0C, 4);
    sub_4BE980(fd, &field_10, 4);
    sub_4BE980(fd, &field_14, 2);
    sub_4BE980(fd, &field_16, 1);
    return this;
}

MATCH_FUNC(0x41ADA0)
void RGE_Active_Sprite::Init_41ADA0()
{
    *(int*)((char*)this) = 0x61de70;
    this->field_04 = 0;
}

MATCH_FUNC(0x41ADB0)
void RGE_Active_Sprite::M_41ADB0(int a, int b)
{
    int* f = (int*)this;
    f[0x0c / 4] = a;
    f[0x10 / 4] = b;
}

MATCH_FUNC(0x41ADD0)
void RGE_Active_Sprite::Save_41ADD0(int fd)
{
    short id;
    if (field_04)
        id = ((G41ADD0*)field_04)->id_72;
    else
        id = -1;
    sub_4BEBD0(fd, pad_08, 1);
    sub_4BEBD0(fd, &id, 2);
    sub_4BEBD0(fd, &field_0C, 4);
    sub_4BEBD0(fd, &field_10, 4);
    sub_4BEBD0(fd, &field_14, 2);
    sub_4BEBD0(fd, &field_16, 1);
}

MATCH_FUNC(0x41AE50)
void RGE_Active_Sprite::Draw_41AE50(short facing, int x, int y, int a4, int a5,
                             int a6, int a7, C_vt61DEB8_View* view)
{
    if (field_16) {
        if (view && view->own_0c->id_9c == view->own_0c->plr_8c->id_94 && field_04)
            field_04->Draw_525D20(facing, (short)field_14,
                field_0C + x, field_10 + y, a4, a5, a6, a7, 0);
    } else if (field_04)
        field_04->Draw_525D20(facing, (short)field_14,
            field_0C + x, field_10 + y, a4, a5, a6, a7, 0);
}

MATCH_FUNC(0x41AED0)
void RGE_Active_Sprite::M_41AED0(short a1, int x, int y, int a4, int a5, int view)
{
    (void)view;
    if (field_04)
        field_04->Draw_525E50(a1, (short)field_14, field_0C + x,
            field_10 + y, a4, a5);
}

MATCH_FUNC(0x41AF10)
void RGE_Active_Sprite::M_41AF10(short a1, int a2, int a3, int a4, int a5, char a6)
{
    if (field_04)
        field_04->Draw_525F50(a1, (short)field_14, a2, a3, a4, a5, a6);
}

MATCH_FUNC(0x41AF50)
void RGE_Active_Sprite::Set_41AF50(unsigned short v)
{
    this->field_14 = v;
}

MATCH_FUNC(0x41AF60)
void RGE_Active_Sprite::Shadow_41AF60(short facing, C_vt61DEB8_View* view)
{
    if (field_04)
        field_04->Shadow_525880(0, 1, facing, view, 0, 0);
}

MATCH_FUNC(0x41AF90)
bool RGE_Active_Sprite::M_41AF90(int unused)
{
    (void)unused;
    return true;
}

// 0x41AFA0 — read a short from the drawer's 0x525A40 lookup (0 without one).
MATCH_FUNC(0x41AFA0)
unsigned short RGE_Active_Sprite::Get_41AFA0(short a1)
{
    short r = 0;
    if (field_04)
        field_04->Frame_525A40(a1, 0, &r);
    return r;
}

MATCH_FUNC(0x41AFD0)
char RGE_Active_Sprite::M_41AFD0(int a1, int a2, int a3, int a4, int a5)
{
    if (!field_04)
        return 0;
    return field_04->Box_526160(a1, a2, a3, a4, a5, 0);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41B000)
unsigned char T41AAC0::M_41B000()
{
    if (id_04)
        return ((RGE_Sprite*)id_04)->MinType_526430();
    return 20;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41B010)
int T41AAC0::M_41B010()
{
    if (id_04)
        return ((RGE_Sprite*)id_04)->Small_5267D0();
    return 0;
}
#endif
