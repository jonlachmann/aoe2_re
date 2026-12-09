// C_pnl_msg — pnl_msg panel (vtable 0x622C74, 62 slots; ctor 0x4B6890 calls
// the panel-base ctor 0x4A0270, deleting dtor 0x4B69A0 / dtor body 0x4B69C0).
// Fields from +0xF8 are its own.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
// Constructor shape written as a real C++ ctor so VC6 emits the EH frame; the
// base subobject is the panel base (ctor 0x4A0270).
class TField20Obj {
public:
    int field_00;                 // +0x00
    char pad_04[0x18 - 4];
    int field_18;                 // +0x18 width
};
class C_pnl_msg_Base {
public:
    C_pnl_msg_Base();             // 0x4A0270
    ~C_pnl_msg_Base();
    virtual void vslot_00();
    void M_4A07A0(int v);
    void M_4A0630(int a1, int a2, int a3, int a4);
    char pad_04[0x0c - 4];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    int field_1c;                 // +0x1C name pointer
    TField20Obj* field_20;        // +0x20 draw area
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
    void M_4B6AA0(int a1, int a2, int a3, int a4);
    void GetRect_4B75E0(int* out);
    void SetText_4B7EE0(int a1, int a2, int a3);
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
    M_4A07A0(0);
}

#endif

extern void __cdecl sub_5F90B0(void* p);
class Td4b69c0 {
public:
    void Other_4b69c0();
};
class Sd4B69A0 {
public:
    Sd4B69A0* D_4B69A0(int flags);
};
MATCH_FUNC(0x4B69A0)
Sd4B69A0* Sd4B69A0::D_4B69A0(int flags)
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
class S4B69C0Sound {
public:
    int M_521470(int a1);
};
class S4B69C0Game {
public:
    char pad_00[0x90];
    S4B69C0Sound* field_90;       // +0x90 sound manager
};
extern S4B69C0Game* g_6645c4;
class S4B69C0Draw {
public:
    void Destroy_45FA20();
};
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
    S4B69C0Draw* d = (S4B69C0Draw*)field_334;
    if (d != 0)
    {
        d->Destroy_45FA20();
        sub_5F90B0(d);
        field_334 = 0;
    }
    if (field_384 != -1)
    {
        if (g_6645c4->field_90)
            g_6645c4->field_90->M_521470(field_384);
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
class S4B6AADraw {
public:
    void Destroy_45FA20();
};
class S4B6AAArea208 {
public:
    S4B6AAArea208(char* name, int a2);
    char pad_00[0x208];
};
class S4B6AAEffect {
public:
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
};
struct S4B6AARect {
    int x_0;
    int y_4;
    int w_8;
    int h_c;
};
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
void C_pnl_msg_4B6890::M_4B6AA0(int a1, int a2, int a3, int a4)
{
    M_4A0630(a1, a2, a3, a4);
    int old;
    S4B6AAArea208* p;
    if (field_14 <= field_368 && field_18 <= field_36c &&
        field_368 + a1 < field_20->field_18)
        goto tail;
    if (field_330 != 0) {
        g_61C098((void*)field_330);
        field_330 = 0;
    }
    old = field_334;
    if (old != 0) {
        ((S4B6AADraw*)old)->Destroy_45FA20();
        sub_5F90B0((void*)old);
        field_334 = 0;
    }
    p = new S4B6AAArea208((char*)0x653750, 0);
    field_334 = (int)p;
    ((S4B6AAEffect*)p)->M_45FB60(field_20->field_00, field_14, field_18, 0, 0);
    field_368 = field_14;
    field_36c = field_18;
    field_338 = 0;
    field_33c = 0;
    field_340 = field_14 - 1;
    field_344 = field_18 - 1;
    field_330 = g_61C088(0, 0, field_340, field_344);
tail:
    if (field_334 != 0) {
        *(S4B6AARect*)&field_348 = *(S4B6AARect*)&field_338;
    } else {
        field_368 = -1;
        field_36c = -1;
    }
    field_f7 = 1;
    ((S4B6AAVT*)this)->V20(1);
}
#endif

// sub_4B6C30 (VA 0x4B6C30) - member: stores three args at +0x324, +804, +808.
class S4B6C30 {
public:
    char pad_00[0x324];
    int field_a;
    int field_b;
    int field_c;
    void M_4B6C30(int a, int b, int c);
};

MATCH_FUNC(0x4B6C30)
void S4B6C30::M_4B6C30(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

#ifndef MATCHED_NATIVE
// 0x4B75E0 — the visible text rect: the +0x358 one when the +0x334 draw area
// exists and the panel is drawable with text (+0x2FC), else the +0x90 rect.
struct S4B75E0Rect {
    int l, t, r, b;
};
MATCH_FUNC(0x4B75E0)
void C_pnl_msg_4B6890::GetRect_4B75E0(int* out)
{
    if (field_334 && field_20 && *(int*)((char*)this + 0x70) && *(int*)((char*)this + 0x6c)
        && field_2fc)
        *(S4B75E0Rect*)out = *(S4B75E0Rect*)((char*)this + 0x358);
    else
        *(S4B75E0Rect*)out = *(S4B75E0Rect*)((char*)this + 0x90);
}

// 0x4B7EE0 — set the message (a1) with its two parameters; on change mark
// dirty (+0xF7) and redraw (slot +0x20).
MATCH_FUNC(0x4B7EE0)
void C_pnl_msg_4B6890::SetText_4B7EE0(int a1, int a2, int a3)
{
    if (field_308 != a1)
    {
        field_308 = a1;
        field_30c = a2;
        field_310 = a3;
        field_f7 = 1;
        ((S4B6AAVT*)this)->V20(1);
    }
}
#endif
