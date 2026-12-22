// TMessagePanel — pnl_msg panel (vtable 0x622C74, 62 slots; ctor 0x4B6890 calls
// the panel-base ctor 0x4A0270, deleting dtor 0x4B69A0 / dtor body 0x4B69C0).
// Fields from +0xF8 are its own.
#include "Function.hpp"
#include "C_pnl_msg.hpp"

#ifndef MATCHED_NATIVE
// Constructor shape written as a real C++ ctor so VC6 emits the EH frame; the
// base subobject is the panel base (ctor 0x4A0270).
#include "ui/TField20Obj.hpp"
class C_pnl_msg_Base {
public:
    C_pnl_msg_Base();             // 0x4A0270
    ~C_pnl_msg_Base();
    virtual void vslot_00();
    void SetActive_4A07A0(int v);
    void SetPosSize_4A0630(int a1, int a2, int a3, int a4);
    char pad_04[0x0c - 4];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    int field_1c;                 // +0x1C name pointer
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x80 - 0x24];
    int field_80;                 // +0x80
    char pad_84[0xf7 - 0x84];
    unsigned char field_f7;       // +0xF7
};
class C_pnl_msg_4B6890 : public C_pnl_msg_Base {
public:
    C_pnl_msg_4B6890(int a1, int a2, int a3);
    int field_f8;                 // +0xF8
    unsigned char field_fc;       // +0xFC
    char pad_fd[0x2fc - 0xfd];
    int field_2fc;                // +0x2FC
    int field_300;                // +0x300
    int field_304;                // +0x304 default 10000
    int field_308;                // +0x308 a1
    int field_30c;                // +0x30C a2
    int field_310;                // +0x310 a3
    unsigned char field_314;      // +0x314
    unsigned char field_315;      // +0x315
    char pad_316[0x324 - 0x316];
    int field_324;                // +0x324 default 2
    int field_328;                // +0x328
    int field_32c;                // +0x32C
    int field_330;                // +0x330
    int field_334;                // +0x334
    int field_338;                // +0x338
    int field_33c;                // +0x33C
    int field_340;                // +0x340
    int field_344;                // +0x344
    int field_348[4];             // +0x348 copied rect
    char pad_358[0x368 - 0x358];
    int field_368;                // +0x368 default -1
    int field_36c;                // +0x36C default -1
    int field_370;                // +0x370
    int field_374;                // +0x374
    int field_378;                // +0x378
    int field_37c;                // +0x37C
    int field_380;                // +0x380
    int field_384;                // +0x384 default -1
    char pad_388[4];
    int field_38c;                // +0x38C
    int field_390;                // +0x390
    int field_394;                // +0x394
};

// 0x4B6890 — constructor: panel base, keep a1/a2/a3 at +0x308/+0x30C/+0x310,
// clear the message state (+0x304 = 10000, +0x324 = 2, three -1 fields),
// vtable 0x622C74, then the base 0x4A07A0(0).
// Matched by writing the stores in field (offset) order; the scheduler then
// produces the original interleaving.
MATCH_FUNC(0x4B6890)
C_pnl_msg_4B6890::C_pnl_msg_4B6890(int a1, int a2, int a3)
{
    field_f8 = 0;
    field_2fc = 0;
    field_300 = 0;
    field_304 = 10000;
    field_308 = a1;
    field_30c = a2;
    field_310 = a3;
    field_314 = 0;
    field_315 = 0;
    field_324 = 2;
    field_328 = 0;
    field_32c = 0;
    field_330 = 0;
    field_334 = 0;
    field_368 = -1;
    field_36c = -1;
    field_370 = 0;
    field_374 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = -1;
    field_38c = 0;
    field_390 = 0;
    field_394 = 0;
    *(int*)this = 0x622c74;
    field_fc = 0;
    field_80 = 0;
    SetActive_4A07A0(0);
}

#endif

extern void __cdecl sub_5F90B0(void* p);
class Td4b69c0 {
public:
    void Other_4b69c0();
};
MATCH_FUNC(0x4B69A0)
TMessagePanel* TMessagePanel::D_4B69A0(int flags)
{
    ((Td4b69c0*)this)->Other_4b69c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4B69C0 — destructor body: release the +0x330 GDI object and the +0x334
// draw area, stop the +0x384 sound on the game's sound manager, free the
// +0x38C chain (next link at +0x240), then the panel-base destructor.
#include "sim/C_cluster_520CE0.hpp"
class S4B69C0Game {
public:
    char pad_00[0x90];
    TSound_Driver* field_90;       // +0x90 sound manager
};
extern S4B69C0Game* g_game_6645c4;
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw
extern int (__stdcall *g_61C098)(void* a1);
class C_pnl_msg_4B69C0 : public C_pnl_msg_Base {
public:
    ~C_pnl_msg_4B69C0();
    char pad_f8[0x330 - 0xf8];
    int field_330;                // +0x330 GDI object
    int field_334;                // +0x334 draw area
    char pad_338[0x384 - 0x338];
    int field_384;                // +0x384 sound id (-1 = none)
    char pad_388[4];
    int field_38c;                // +0x38C chain head
};
MATCH_FUNC(0x4B69C0)
C_pnl_msg_4B69C0::~C_pnl_msg_4B69C0()
{
    if (field_330 != 0)
    {
        g_61C098((void*)field_330);
        field_330 = 0;
    }
    TDrawArea* d = (TDrawArea*)field_334;
    if (d != 0)
    {
        d->Destroy_45FA20();
        sub_5F90B0(d);
        field_334 = 0;
    }
    if (field_384 != -1)
    {
        if (g_game_6645c4->field_90)
            g_game_6645c4->field_90->Release_521470(field_384);
        field_384 = -1;
    }
    while (field_38c != 0)
    {
        int n = field_38c;
        field_38c = *(int*)(n + 0x240);
        sub_5F90B0((void*)n);
    }
}
#endif

#ifndef MATCHED_NATIVE

// 0x4B6AA0 — vtable slot +0x0C: configure the message panel's rect, cull the
// old draw area and create the 0x208 one, then copy the rect or clear the two
// sentinels and notify slot +0x20.
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw
class S4B6AAArea208 {
public:
    S4B6AAArea208(char* name, int a2);
    char pad_00[0x208];
};
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class S4B6AAVT {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void V20(int a1);     // +0x20 slot
};
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);
extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x4B6AA0)
void TMessagePanel::SetPosition_4B6AA0(int a1, int a2, int a3, int a4)
{
    SetPosSize_4A0630(a1, a2, a3, a4);
    int old;
    S4B6AAArea208* p;
    if (width_14 <= areaWidth_368 && height_18 <= areaHeight_36c &&
        areaWidth_368 + a1 < render_area_20->Width)
        goto tail;
    if (gdiObject_330 != 0) {
        g_61C098((void*)gdiObject_330);
        gdiObject_330 = 0;
    }
    old = drawArea_334;
    if (old != 0) {
        ((TDrawArea*)old)->Destroy_45FA20();
        sub_5F90B0((void*)old);
        drawArea_334 = 0;
    }
    p = new S4B6AAArea208((char*)0x653750, 0);
    drawArea_334 = (int)p;
    ((TDrawArea*)p)->Attach_45FB60(((int)render_area_20->DrawSystem_0), width_14, height_18, 0, 0);
    areaWidth_368 = width_14;
    areaHeight_36c = height_18;
    field_338 = 0;
    field_33c = 0;
    field_340 = width_14 - 1;
    field_344 = height_18 - 1;
    gdiObject_330 = g_61C088(0, 0, field_340, field_344);
tail:
    if (drawArea_334 != 0) {
        *(TRect*)&savedRect_348 = *(TRect*)&field_338;
    } else {
        areaWidth_368 = -1;
        areaHeight_36c = -1;
    }
    need_restore_f7 = 1;
    ((S4B6AAVT*)this)->V20(1);
}
#endif

// sub_4B6C30 (VA 0x4B6C30) - member: stores three args at +0x324, +804, +808.

MATCH_FUNC(0x4B6C30)
void TMessagePanel::M_4B6C30(int a, int b, int c)
{
    field_324 = a;
    field_328 = b;
    field_32c = c;
}

#ifndef MATCHED_NATIVE
// 0x4B75E0 — the visible text rect: the +0x358 one when the +0x334 draw area
// exists and the panel is drawable with text (+0x2FC), else the +0x90 rect.
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
MATCH_FUNC(0x4B75E0)
void TMessagePanel::GetRect_4B75E0(int* out)
{
    if (drawArea_334 && render_area_20 && this->visible_70 && this->active_6c
        && hasText_2fc)
        *(TRect*)out = *(TRect*)((char*)this + 0x358);
    else
        *(TRect*)out = *(TRect*)((char*)this + 0x90);
}

// 0x4B7EE0 — set the message (a1) with its two parameters; on change mark
// dirty (+0xF7) and redraw (slot +0x20).
MATCH_FUNC(0x4B7EE0)
void TMessagePanel::SetText_4B7EE0(int a1, int a2, int a3)
{
    if (msgId_308 != a1)
    {
        msgId_308 = a1;
        msgParam1_30c = a2;
        msgParam2_310 = a3;
        need_restore_f7 = 1;
        ((S4B6AAVT*)this)->V20(1);
    }
}
#endif
