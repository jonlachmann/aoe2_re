#include "C_vt624100.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"

// 0x4D3C60 — the aftermath screen constructor ("Aftermath Screen", vtable
// 0x624100). Written as the ctor of an address-suffixed view over a local
// screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0), like 0x4EB4B0.
// Shows the scenario's victory (text 2) or defeat (text 3) aftermath text.
// WIP (~37 diff lines, same length +12): VC6 caches &field_7ec in ebx where the
// original caches &field_7e4 (orig ebx/ebp/edi = &7e4/&7f0/&7e8, &7ec inline),
// which shifts the scratch rotation so the two Text_4CFA00 branches are not
// tail-merged (orig loads the world into eax in both arms). Not moved by:
// store order (all orders), checking the 0x4A4570 result, a local for the
// +0x6C argument, permute.py --climb 8.
extern char g_vt_624100;
class P4D3C60 {                   // created child panels
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66();
    virtual void slot_67(int a1, int c0, int c1, int c2, int c3, int c4, int c5); // +0x10C
};
class T4D3C60Scn { public: char* Text_4CFA00(int i); };
class TScr4D3C60 {
public:
    TScr4D3C60(char* name);       // 0x4B9B30
    ~TScr4D3C60();                // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    int M_4A4570(void* parent, P4D3C60** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4830(void* parent, P4D3C60** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A55F0(P4D3C60** out, P4D3C60* list, int w);
    void M_4A66F0(P4D3C60* p);
    int M_4A3D40(void* parent, P4D3C60** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    void M_4A1DD0(P4D3C60* p);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char field_328[6];   // +0x328 bevel colours
    char pad_32e[0x7e4 - 0x32e];
};
class C_vt624100_4D3C60 : public TScr4D3C60 {
public:
    C_vt624100_4D3C60();
    P4D3C60* field_7e4;           // +0x7E4
    P4D3C60* field_7e8;           // +0x7E8
    P4D3C60* field_7ec;           // +0x7EC
    P4D3C60* field_7f0;           // +0x7F0
};
#ifndef MATCHED_NATIVE
WIP_FUNC(0x4D3C60)
C_vt624100_4D3C60::C_vt624100_4D3C60() : TScr4D3C60("Aftermath Screen")
{
    int dd;
    char* text;

    *(void**)this = &g_vt_624100;
    field_7e4 = 0;
    field_7f0 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1))
    {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    M_4A4570(this, &field_7e4, 0xc351, 3, 0xc, 0x31a, 0x28, 1, 1, 1, 0);
    if (g_6645c4->M_41F840()->field_a2 == 1)
        text = ((T4D3C60Scn*)g_6645c4->field_41c->obj_6c)->Text_4CFA00(2);
    else
        text = ((T4D3C60Scn*)g_6645c4->field_41c->obj_6c)->Text_4CFA00(3);
    M_4A4830(this, &field_7e8, text, 0x57, 0x57, 0x272, 0x1aa, 0xb, 0, 0, 1);
    M_4A55F0(&field_7ec, field_7e8, 0x14);
    M_4A66F0(field_7e8);
    field_7e8->slot_67(3, field_328[0], field_328[1], field_328[2], field_328[3],
                       field_328[4], field_328[5]);
    M_4A3D40(this, &field_7f0, 0xc352, 0, 0x131, 0x226, 0xbe, 0x25, 0, 0, 0);
    M_4A1DD0(field_7f0);
}
#endif

extern void __cdecl sub_5F90B0(void* p);
class Td4d3e70 {
public:
    void Other_4d3e70();
};
class Sd4D3E50 {
public:
    Sd4D3E50* D_4D3E50(int flags);
};
MATCH_FUNC(0x4D3E50)
Sd4D3E50* Sd4D3E50::D_4D3E50(int flags)
{
    ((Td4d3e70*)this)->Other_4d3e70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D3E70 — aftermath screen destructor: delete the four child panels
// through their virtual deleting dtors, then the screen base dtor 0x4B9B50.
class P4D3E70 {
public:
    virtual ~P4D3E70();
};
class B4D3E70 {
public:
    virtual void vslot_00(int a1);
    ~B4D3E70();                   // 0x4B9B50
    char pad_04[0x7e4 - 4];
};
class C_vt624100_4D3E70 : public B4D3E70 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624100_4D3E70();
    P4D3E70* field_7e4;           // +0x7E4
    P4D3E70* field_7e8;           // +0x7E8
    P4D3E70* field_7ec;           // +0x7EC
    P4D3E70* field_7f0;           // +0x7F0
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D3E70)
C_vt624100_4D3E70::~C_vt624100_4D3E70()
{
    if (field_7e4)
        delete field_7e4;
    if (field_7e8)
        delete field_7e8;
    if (field_7ec)
        delete field_7ec;
    if (field_7f0)
        delete field_7f0;
}
#endif

// 0x4D3F00 — slot +0x4C (idle): make sure the app is active, then the
// panel base tick 0x4A1160.
class S4D3F00 {
public:
    int M_4A1160();
    int M_4D3F00();
};
MATCH_FUNC(0x4D3F00)
int S4D3F00::M_4D3F00()
{
    if (!g_6645c4->field_200)
        g_6645c4->Hook_421EC0();
    return M_4A1160();
}

// 0x4D3F30 — slot +0xC4 (child notify): the continue button returns to the
// achievements screen and drops this one.
class S4D3F30 {
public:
    int M_4A6360(void* who, int code, int a3, int a4);
    int M_4D3F30(void* who, int code, int a3, int a4);
    char pad_00[0x7f0];
    void* field_7f0;              // +0x7F0 continue button
};
MATCH_FUNC(0x4D3F30)
int S4D3F30::M_4D3F30(void* who, int code, int a3, int a4)
{
    if (code == 1 && who == field_7f0)
    {
        g_66EA48.M_49F770("Achievements Screen", 0);
        g_66EA48.M_49F960("Aftermath Screen");
        return 1;
    }
    return M_4A6360(who, code, a3, a4);
}

