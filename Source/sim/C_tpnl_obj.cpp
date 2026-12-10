// C_tpnl_obj bodies, moved out of sim/free_sim.cpp (cycle 54).
#include "C_tpnl_obj.hpp"
#include "matched_mem.h"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

// ---- 0x523A40-0x523AD0: the unit-info panel (vtable 0x626E04, derived from
// this panel; formerly in sim/free_sim.cpp).
// 0x523A40 / 0x523AD0 unit-info panel view (vtable 0x626E04, 0x970 bytes).
class S523A40 {
public:
    S523A40* Base_5A7420(int a1, int a2, int a3, int a4, int a5, int a6,
                         int a7, int a8, int a9);
    S523A40* Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                         int a7, int a8);
    void* vtbl_00;
    char pad_04[0x850 - 4];
    int player_850;                 // +0x850
    char pad_854[0x968 - 0x854];
    int unit_968;                   // +0x968
    int field_96c;                  // +0x96C player +0xA1 byte
    void Set_523AD0(int unit, int player);
};

// 0x523A40 — unit-info panel ctor (vtable 0x626E04, 0x970 bytes): the
// 0x5A7420 base with a 0 inserted as its 6th argument, then clear the
// +0x968 unit and +0x96C byte copy.
MATCH_FUNC(0x523A40)
S523A40* S523A40::Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                              int a7, int a8)
{
    Base_5A7420(a1, a2, a3, a4, a5, 0, a6, a7, a8);
    *(void**)this = (void*)0x626E04;
    unit_968 = 0;
    field_96c = 0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td523ac0 {
public:
    void Other_523ac0();
};
MATCH_FUNC(0x523AA0)
C_tpnl_obj* C_tpnl_obj::D_523AA0(int flags)
{
    ((Td523ac0*)this)->Other_523ac0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x523AC0 — install the vtable at 0x626E04 and forward to 0x5A77A0.
extern void sub_5A77A0();
MATCH_FUNC(0x523AC0)
void C_tpnl_obj::M_523AC0()
{
    *(void**)this = (void*)0x626E04;
    sub_5A77A0();
}

// 0x523AD0 — set the shown unit and its player (+0x96C = player +0xA1 byte).
MATCH_FUNC(0x523AD0)
void S523A40::Set_523AD0(int unit, int player)
{
    unit_968 = unit;
    player_850 = player;
    if (!player)
        field_96c = 0;
    else
        field_96c = *(unsigned char*)(player + 0xa1);
}

// 0x524130 — unit-info panel (0x626E04) slot +0xFC: draw stat line `row`:
// the item icon (frame `icon`, -1 none), then "a", "a+(b-a)", "a/b" or "a%"
// (mode 0..3) in white through GDI.
#include "ui/T51E7F0Entry.hpp"
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);          // sprintf
typedef int (__cdecl *Sprintf524130a)(char* dst, const char* fmt, int a);
typedef int (__cdecl *Sprintf524130b)(char* dst, const char* fmt, int a, int b);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
MATCH_FUNC(0x524130)
void C_tpnl_obj::DrawLine_524130(int row, int icon, int mode, int a, int b)
{
#ifndef MATCHED_NATIVE
    char text[20];
    if (field_108 && icon != -1 && field_20->Lock_45FD90(0, 1))
    {
        field_108->Draw_51EFF0(field_20, field_0c + 0x3c, field_10 + row * 18 + 0x1e, icon, 0);
        field_20->Unlock_45FE10(0);
    }
    switch (mode)
    {
    case 0:
        ((Sprintf524130a)sub_5FCE14)(text, "%d", a);
        break;
    case 1:
        if (b > a)
            ((Sprintf524130b)sub_5FCE14)(text, "%d+%d", a, b - a);
        else
            ((Sprintf524130a)sub_5FCE14)(text, "%d", a);
        break;
    case 2:
        ((Sprintf524130b)sub_5FCE14)(text, "%d/%d", a, b);
        break;
    case 3:
        ((Sprintf524130a)sub_5FCE14)(text, "%d%%", a);
        break;
    default:
        return;
    }
    if (text[0] && field_20->GetDC_45FE50(0))
    {
        SetBkMode(field_20->field_38, 1);
        SetTextColor(field_20->field_38, 0xffffff);
        SelectClipRgn(field_20->field_38, (void*)field_8c);
        void* old = SelectObject(field_20->field_38, (void*)field_f8);
        TextOutA(field_20->field_38, field_0c + 0x64, field_10 + row * 18 + 0x20, text, strlen(text));
        SelectObject(field_20->field_38, old);
        SelectClipRgn(field_20->field_38, 0);
        field_20->ReleaseDC_45FEA0(0);
    }
#endif
}

// 0x524300 — call the idle bookkeeping helper 0x4A1CD0 on this, then (the
// original keeps a dead read of the comm object's +0x1D8) return 1.
// WIP: /O2 folds the dead +0x1D8 load away here (ours 16 vs 24 bytes);
// comma-expression/void forms still fold; needs a form that keeps the load.
class S4A1CD0Fwd {
public:
    void M_4A1CD0();
};
WIP_FUNC(0x524300)
int C_tpnl_obj::M_524300(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    ((S4A1CD0Fwd*)this)->M_4A1CD0();
    return (*(int*)((char*)*(int*)ADDR(0x6645c4) + 0x1d8), 1);
}

// 0x524320 — first matching word pair in a small tag list.

MATCH_FUNC(0x524320)
int C_tpnl_obj::Lookup_524320()
{
    int* v1 = this->field_968;
    if (!v1)
        return 0;
    if (*(unsigned char*)((char*)v1 + 4) != 70)
        return 0;
    __int16 v3 = *(__int16*)((char*)v1 + 290);
    int count = v3;
    int result = 0;
    if (count > 0) {
        __int16* v4 = *(__int16**)((char*)v1 + 292);
        do {
            if (*v4 == 3)
                result = v4[1];
            v4 += 2;
            --count;
        } while (count);
    }
    return result;
}

#ifndef MATCHED_NATIVE
// 0x5A7420 — constructor: panel base (0x4A0270), vtable 0x62BC64, keep the
// config args, clear the object snapshot (no object id -1, poll 500 ms,
// mode 1), the per-player counters and the 0x29 record flags; base setup
// 0x4A0460(a1, a2) (failure sets +0xDC), then select player a9 and load the
// four panel shapes (each dropped again when it did not load).
#include "ui/T51E7F0Entry.hpp"
class C_tpnl_obj_Base {
public:
    C_tpnl_obj_Base();            // 0x4A0270
    ~C_tpnl_obj_Base();
    virtual void vslot_00();
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC setup failed
    char pad_e0[0xf8 - 0xe0];
};
class C_tpnl_obj_5A7420 : public C_tpnl_obj_Base {
public:
    C_tpnl_obj_5A7420(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, O5AADPlr* a9);
    virtual void vslot_00();
    void M_5A7870(O5AADPlr* p);
    int field_f8;                 // +0xF8
    int field_fc;                 // +0xFC
    int field_100;                // +0x100
    T51E7F0Entry* field_104;      // +0x104 "health.shp"
    T51E7F0Entry* field_108;      // +0x108 "itemicon.shp"
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    T51E7F0Entry* field_118;      // +0x118 "sundial.shp"
    T51E7F0Entry* field_11c;      // +0x11C "unithalo.shp"
    S5ABD60Rec rec[0x29];         // +0x120
    int f82c;                     // +0x82C
    int f830;                     // +0x830
    int f834;                     // +0x834
    int f838[5];                  // +0x838
    int f84c;                     // +0x84C
    int f850;                     // +0x850
    int f854;                     // +0x854
    int f858;                     // +0x858
    unsigned long f85c;           // +0x85C
    unsigned long f860;           // +0x860
    char b864;                    // +0x864
    char pad_865[3];
    int f868;                     // +0x868
    char pad_86c[4];
    short w870;                   // +0x870
    char pad_872[2];
    int f874;                     // +0x874
    char b878;                    // +0x878
    char pad_879[3];
    int f87c;                     // +0x87C
    char pad_880[0x88c - 0x880];
    int f88c;                     // +0x88C
    short w890, w892, w894;       // +0x890
    char pad_896[2];
    int f898;                     // +0x898
    int f89c;                     // +0x89C
    short w8a0, w8a2, w8a4;       // +0x8A0
    char b8a6;                    // +0x8A6
    char pad_8a7[0x90a - 0x8a7];
    char b90a;                    // +0x90A
    char pad_90b;
    int f90c;                     // +0x90C
    int f910;                     // +0x910
    int f914;                     // +0x914
    int f918;                     // +0x918
    char b91c;                    // +0x91C
    char pad_91d[3];
    int f920;                     // +0x920
    char pad_924[4];
    char b928;                    // +0x928
    char pad_929[3];
    int f92c[9];                  // +0x92C
    int f950;                     // +0x950
    char b954, b955, b956;        // +0x954
    char pad_957;
    short w958;                   // +0x958
    char pad_95a[2];
    int f95c;                     // +0x95C
    int f960;                     // +0x960
    short w964;                   // +0x964
};
MATCH_FUNC(0x5A7420)
C_tpnl_obj_5A7420::C_tpnl_obj_5A7420(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, O5AADPlr* a9)
{
    int i;
    field_f8 = a3;
    field_fc = a4;
    field_100 = a5;
    field_104 = 0;
    field_108 = 0;
    field_10c = a7;
    field_110 = a8;
    field_114 = a6;
    field_118 = 0;
    field_11c = 0;
    f850 = 0;
    f854 = 0;
    f858 = -1;
    f85c = 0;
    f860 = 500;
    b864 = 1;
    f868 = 0;
    w870 = -1;
    f874 = 0;
    b878 = 0;
    f87c = 0;
    f88c = 0;
    w890 = 0;
    w892 = 0;
    w894 = 0;
    f898 = 0;
    f89c = 0;
    w8a0 = 0;
    w8a2 = 0;
    w8a4 = 0;
    b8a6 = 0;
    b90a = 0;
    f90c = 0;
    f910 = 0;
    f914 = 0;
    f918 = 0;
    b91c = 0;
    f920 = 0;
    b928 = 0;
    f950 = 0;
    b954 = 0;
    b955 = 0;
    b956 = 0;
    w958 = -1;
    f95c = -1;
    f960 = 0;
    w964 = -1;
    for (i = 0; i < 9; i++)
        f92c[i] = 0;
    for (i = 0; i < 0x29; i++)
        rec[i].b28 = 0;
    f82c = -1;
    f830 = 0;
    if (!M_4A0460(a1, a2, 0, 0, 0, 0, 0)) {
        field_dc = 1;
        return;
    }
    M_5A7870(a9);
    field_104 = new T51E7F0Entry("health.shp", 0xc639);
    if (field_104 && !field_104->valid_14) {
        delete field_104;
        field_104 = 0;
    }
    field_108 = new T51E7F0Entry("itemicon.shp", 0xc62b);
    if (field_108 && !field_108->valid_14) {
        delete field_108;
        field_108 = 0;
    }
    field_118 = new T51E7F0Entry("sundial.shp", 0xc64c);
    if (field_118 && !field_118->valid_14) {
        delete field_118;
        field_118 = 0;
    }
    field_11c = new T51E7F0Entry("unithalo.shp", 0xcf0b);
    if (field_11c && !field_11c->valid_14) {
        delete field_11c;
        field_11c = 0;
    }
    f834 = 0;
    f84c = 0;
}

// 0x5A77A0 — destructor: free the four panel shapes, then the panel-base
// dtor (0x4A03B0).
class C_tpnl_obj_5A77A0 : public C_tpnl_obj_Base {
public:
    ~C_tpnl_obj_5A77A0();
    virtual void vslot_00();
    char pad_f8[0x104 - 0xf8];
    T51E7F0Entry* field_104;      // +0x104
    T51E7F0Entry* field_108;      // +0x108
    char pad_10c[0x118 - 0x10c];
    T51E7F0Entry* field_118;      // +0x118
    T51E7F0Entry* field_11c;      // +0x11C
};
MATCH_FUNC(0x5A77A0)
C_tpnl_obj_5A77A0::~C_tpnl_obj_5A77A0()
{
    if (field_104) {
        delete field_104;
        field_104 = 0;
    }
    if (field_108) {
        delete field_108;
        field_108 = 0;
    }
    if (field_118) {
        delete field_118;
        field_118 = 0;
    }
    if (field_11c) {
        delete field_11c;
        field_11c = 0;
    }
}
#endif

class Td5a77a0 {
public:
    void Other_5a77a0();
};
MATCH_FUNC(0x5A7780)
C_tpnl_obj* C_tpnl_obj::D_5A7780(int flags)
{
    ((Td5a77a0*)this)->Other_5a77a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// WIP: everything matches up to the unit (+0x854 type 0x50) section. There the
// original keeps `u = f854` as a separate variable (`mov edi,eax` after the
// type test) while VC6 here coalesces it into the load (`mov edi,[esi+0x854]`),
// which rotates the scratch registers of the rest of that section. Loading u
// through `O5AADObj*& ur = f854; u = ur;` fixes the whole phase except that one
// load (reload instead of the eax copy). Catalog size 1809 is short: the body
// runs to 0x5AB48D (aliases 0x5AB421/0x5AB483 are its tail).
// 0x5A7870 — C_tpnl_obj slot: select the player object at +0x850, then
// delegate to SetObj_5A78A0 with that player's current unit (or 0).
MATCH_FUNC(0x5A7870)
void C_tpnl_obj::M_5A7870(O5AADPlr* p)
{
#ifdef MATCHED_NATIVE
    (void)p;
#else
    f850 = p;
    if (p)
        SetObj_5A78A0(p->f1a4);
    else
        SetObj_5A78A0(0);
#endif
}

// WIP: only the final vptr reload register differs — original `mov eax,[esi]`
// then `call [eax+0x20]`, ours picks edx. Tried inline field_40 re-read (fixed
// the earlier edi phase), `this->slot_08(1)`, and permute.py (start 11 plateau).
WIP_FUNC(0x5A78A0)
void C_tpnl_obj::SetObj_5A78A0(O5AADObj* o)
{
#ifdef MATCHED_NATIVE
    (void)o;
#else
    f854 = o;
    if (o)
        f858 = o->f4;
    else
        f858 = -1;
    b864 = 1;
    if (g_O5AAD_6645C4->f1d8 != 7
        && slot_51(((O5AADScr*)field_40)->f12d8, ((O5AADScr*)field_40)->f12dc))
        ((O5AADScr*)field_40)->Redraw_4E00D0();
    Refresh_5AB490();
    slot_08(1);
#endif
}

// 0x5A7920 — store the mode byte +0x864, refresh the object panel, then ask
// the base panel to set redraw through slot_08 (+0x20 vtable) with 1.
MATCH_FUNC(0x5A7920)
void C_tpnl_obj::M_5A7920(int a)
{
    b864 = (char)a;
    Refresh_5AB490();
    slot_08(1);
}

#include "sim/S5AGetBulk.hpp"

MATCH_FUNC(0x5A7940)
unsigned char S5AGetBulk::Get_5A7940()
{
    return *(unsigned char*)((char*)this + 0x864);
}

WIP_FUNC(0x5AAD10)
int C_tpnl_obj::HandleIdle_5AAD10()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    M_4A1160();
    if (!field_6c)
        return 0;
    if (timeGetTime() - f85c < f860)
        return 0;
    f85c = timeGetTime();

    if (b864 == 2) {
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            O5AADWs* ws;
            if (p > 0 && f92c[p] != (ws = g_O5AAD_6645C4->f41c, ws->f4c[p]->f84->Get_4A2060())) {
                if (!field_38)
                    slot_08(1);
                Refresh_5AB490();
                return 0;
            }
        }
        return 0;
    }

    if ((f850 == 0 && f854 != 0) || (f850 != 0 && f850->f1a4 != f854)) {
        if (f850)
            SetObj_5A78A0(f850->f1a4);
        else
            SetObj_5A78A0(0);
        return 0;
    }
    if (f850 && f854 && f854->fc != f850 && f854->f8->w10 != 0x2d && f854->f8->w10 != 0x54
        && f850->f8c->f34->b8ece
        && f850->f88->Terrain_5DDB50((int)f854->f38, (int)f854->f3c) != 0xf) {
        O5AADObj* o = f854;
        if (o->f8->b4 < 0x32 || !o->b160 || !(g_O5AAD_772210 & o->f15c)) {
            f850->Select_4AD860(o);
            return 0;
        }
    }

    {
    int a = 0;
    int b = 0;
    short s0, s1;
    short x, y;
    float r0;
    int act;
    float r1;
    if (f854) {
    if (f854->fc != f920) {
        a = 1; b = 1;
    } else if (f854->b37 != b91c) {
        a = 1; b = 1;
    } else if (f854->f8 != f868) {
        a = 1; b = 1;
    } else if (f854->v_218() != w880) {
        a = 1; b = 1;
    } else if (f854->f44 != f874) {
        a = 1;
        if (f854->f44 == 0.0f || f874 == 0.0f)
            b = 1;
    } else if (f854->w4c != w870 || f854->f30 != f88c || f854->f8->f2c != f910) {
        a = 1;
    }

    if (f854->f8->b4 >= 0x46 && f854->f8->b4 != 0xf) {
        if (!b && f854->v_164() != b928) {
            b = 1;
            goto tail;
        }
        if (!a) {
            f854->v_340(&s0, &s1);
            if (s0 != w890) a = 1;
            else {
                f854->v_35c(&s0, &s1);
                if (s0 != w892) a = 1;
                else {
                    f854->v_344(&s0, &s1);
                    if (s0 != w894) a = 1;
                    else {
                        f854->v_348(&r0, &r1);
                        if (r0 != f898) a = 1;
                        else {
                            f854->v_34c(&r0, &r1);
                            if (r0 != f89c) a = 1;
                            else if (f854->f8->b4 == 0x50 && f854->b1b5 != b955) a = 1;
                        }
                    }
                }
            }
        }
        if (!b) {
            O5AADObj* o = f854;
            if (o->f8->b4 == 0x50 && (o->b1ec != b956 || o->w1ee != w958)) {
                b = 1;
                goto tail;
            }
            if (o->fc == f850 && o->Order_52BDA0() && b954 != f854->Order_52BDA0()->b169) {
                b = 1;
                goto tail;
            }
            if (f854->f78 != f95c) {
                b = 1;
                goto tail;
            }
            if (f854->f8->w16 != w964) {
                b = 1;
                goto tail;
            }
        }
    }

    if (!a) {
        O5AADObj* o = f854;
        O5AADType* t = o->f8;
        if (t->b4 >= 0x1e && g_O5AAD_6645C4->f1dc == 0x14 && g_O5AAD_6645C4->f1498) {
            if (o->b35 != b90a || t->fb8 != f90c)
                a = 1;
        }
    }
    if (!a || !b) {
        if (f854->f8->b4 == 0x50) {
            O5AADObj* u = f854;
            if (u->b48 != b878) {
                b = 1;
                goto tail;
            }
            if (!a || !b) {
                short hp = u->Hp_52F7A0();
                if (hp != f87c) {
                    a = 1;
                    if (hp > 99.0f) {
                        b = 1;
                        goto tail;
                    }
                }
            }
            if (!a || !b) {
                u->v_36c((short*)&act, &x, &y, 0, 0);
                if ((short)act != 0x67 && (short)act != 0x66 && (short)act != 0x7b && (short)act != 0x7c && (short)act != 0x7d) {
                    if (u->Busy_531380(&x, &y))
                        act = 0x66;
                }
                if ((short)act != w8a0 || x != w8a2 || y != w8a4) {
                    a = 1;
                    if ((short)act != w8a0 || x != w8a2) {
                        b = 1;
                    }
                }
            }
            if (!a || !b) {
                O5AADObj* o = f854;
                if (o->fc == f850 && (o->f8->w10 == 0x32 || o->f8->w10 == 0xc7)) {
                    O5AADHit* h = u->f130->Get_406170();
                    if (h) {
                        float r = h->f2c;
                        if (f950 != (int)(r + f854->f44 + 0.5f))
                            a = 1;
                    }
                }
            }
            if (!a || !b) {
                O5AADObj* o = f854;
                if (o->f8->w10 == 0x52 && o->fc == f850) {
                    float v = f850->fa8->fc;
                    if ((f960 < 400.0f && v >= 400.0f) || (f960 >= 400.0f && v < 400.0f)) {
                        b = 1;
                        goto tail;
                    }
                }
            }
        }
    }
    if (a) {
tail:
    if (!field_38)
        slot_08(1);
    Refresh_5AB490();
    if (g_O5AAD_6645C4->f1d8 != 7 && slot_51(((O5AADScr*)field_40)->f12d8, ((O5AADScr*)field_40)->f12dc))
        ((O5AADScr*)field_40)->Redraw_4E00D0();
    if (b)
        ((O5AADScr*)field_40)->v_0c4(this, 1, 0, 0);
    }
    }
    return 0;
    }
#endif
}

// 0x5AB490 — snapshot the shown object's state (owner, type, hp, attack,
// armour, range, order, garrison, ...) into the panel so the idle tick can
// detect changes; mode 2 instead caches every player's +0x84 counter.
MATCH_FUNC(0x5AB490)
void C_tpnl_obj::Refresh_5AB490()
{
#ifndef MATCHED_NATIVE
    if (b864 == 2) {
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            if (p > 0 && p < g_O5AAD_6645C4->f41c->w48)
                f92c[p] = g_O5AAD_6645C4->f41c->f4c[p]->f84->Get_4A2060();
        }
        return;
    }
    if (!f854)
        return;
    short s1;
    float r1;
    b91c = f854->b37;
    f868 = f854->f8;
    w870 = f854->w4c;
    f874 = f854->f44;
    f88c = f854->f30;
    w880 = f854->v_218();
    f910 = f854->f8->f2c;
    f920 = f854->fc;
    if (f854->f8->b4 >= 0x46 && f854->f8->b4 != 0xf) {
        b928 = f854->v_164();
        f854->v_340(&w890, &s1);
        f854->v_340(&w892, &s1);
        f854->v_344(&w894, &s1);
        f854->v_348(&f898, &r1);
        f854->v_34c(&f89c, &r1);
        if (f854->Order_52BDA0())
            b954 = f854->Order_52BDA0()->b169;
        else
            b954 = 0;
        if (f854->f8->b4 == 0x50) {
            b955 = f854->b1b5;
            b956 = f854->b1ec;
            w958 = f854->w1ee;
        }
        f95c = f854->f78;
        w964 = f854->f8->w16;
    }
    if (f854->f8->b4 >= 0x1e) {
        b90a = f854->b35;
        f90c = f854->fb8;
    }
    if (f854->f8->b4 == 0x50) {
        O5AADObj* o = f854;
        b878 = o->b48;
        f87c = (float)o->Hp_52F7A0();
        o->v_36c(&w8a0, &w8a2, &w8a4, 0, 0);
        if (w8a0 != 0x67 && w8a0 != 0x66 && w8a0 != 0x7b && w8a0 != 0x7c && w8a0 != 0x7d
            && o->Busy_531380(&w8a2, &w8a4))
            w8a0 = 0x66;
        O5AADPlr* pl = f850;
        f914 = (int)pl->fa8->f2c;
        f918 = (int)pl->fa8->f10;
        if (f854->fc == pl && (f854->f8->w10 == 0x32 || f854->f8->w10 == 0xc7)) {
            O5AADHit* h = o->f130->Get_406170();
            if (h) {
                float t = h->f2c;
                t += f854->f44;
                f950 = (int)(t + 0.5f);
            }
        }
    }
    f960 = f850->fa8->fc;
#endif
}

// 0x5AB7C0 — C_tpnl_obj slot +0x94: only in game modes 4/6/7, probe the
// records for (a1,a2); a hit stores it at +0x82C, redraws, plays the sound at
// the game's +0x1D8 sound array entry 1, captures the mouse and returns 1.
MATCH_FUNC(0x5AB7C0)
int C_tpnl_obj::M_5AB7C0(int a1, int a2, int a3, int a4)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7)
        return 0;
    int r = M_5ABD90(a1, a2);
    f82c = r;
    if (r == -1)
        return 0;
    f830 = 1;
    slot_08(1);
    C_cluster_520720* snd = (C_cluster_520720*)g_6645c4->Hook_41F6E0(1);
    if (snd)
    {
        if (snd->IsPlaying_520C40())
            snd->Stop_520BA0();
        snd->Play_520A80(1);
    }
    ((C_vt621F6C*)this)->CaptureMouse_4A1C70();
    return 1;
}

// 0x5ABD60 — C_tpnl_obj: drop the selected +0x82C record when its +0x148
// table byte has been cleared, then detach from the panel system.
MATCH_FUNC(0x5ABD60)
void C_tpnl_obj::M_5ABD60()
{
    if (f82c == -1)
        return;
    if (rec[f82c].b28)
        return;
    f82c = -1;
    ((C_vt621F6C*)this)->Hook_4A1CD0();
}

// 0x5ABD90 — C_tpnl_obj: scan the 0x29 +0x120 records backwards for the
// first flagged rect containing (a1,a2); return its index, else -1.
// WIP: frame/rect order now identical; only the callee-saved assignment
// rotates (orig ebx=a2 / ebp=i; ours ebp=a2 / ebx=i). Param-to-local copy,
// reordered decls and full stack reloads all keep the rotation.
WIP_FUNC(0x5ABD90)
int C_tpnl_obj::M_5ABD90(int a1, int a2)
{
    int i = 0x28;
    S5ABD60Rec* r = &rec[0x28];
    for (; i >= 0; i--)
    {
        if (r->b28 == 1)
        {
            int rect[4];
            rect[0] = field_0c + r->f0;
            rect[1] = field_10 + r->f4;
            rect[2] = r->f8 + rect[0] - 1;
            rect[3] = r->fc + rect[1] - 1;
            if (((C_vt621F6C*)this)->M_4A1D50(*(volatile int*)&a1, a2, rect))
                return i;
        }
        r--;
    }
    return -1;
}

// 0x5AB860 — C_tpnl_obj: probe the records for (a1,a2); when the found index
// differs from the tracked +0x82C one, redraw via slot +0x20 and store the
// "found current" flag at +0x830.
MATCH_FUNC(0x5AB860)
int C_tpnl_obj::M_5AB860(int a1, int a2, int a3, int a4)
{
    int eq = M_5ABD90(a1, a2) == f82c;
    if (f830 != eq)
    {
        slot_08(1);
        f830 = eq;
    }
    return 1;
}

// 0x5ABEA0 — C_tpnl_obj: hit selector over the +0x120 records. Two fixed
// rects around the screen produce 0xA424/0xA425 (+1000 when a3); a found
// record returns its +0x18 value (+1000 when a3) and writes +0x1C to *a4;
// otherwise a +0x834 row scan returns the matching +0x838 row.
// WIP remaining: guard emits mov/test vs original cmp [0x84C],ebp; loop
// rect pointer is pushed early (stores into post-push slots) vs original
// storing rect0/1/2 first and lea/push after rect1; record found block
// rotates dest/value/base registers (orig ecx/eax/esi, ours edx/ecx/eax).
WIP_FUNC(0x5ABEA0)
int C_tpnl_obj::M_5ABEA0(int a1, int a2, int a3, int* a4)
{
    int aa1 = a1;
    int aa2 = a2;
    int off = 0;
    if (f84c)
    {
        int rect[4];
        rect[0] = field_0c + 0xf;
        rect[1] = field_10 + 0x15;
        rect[2] = rect[0] + 0x28;
        rect[3] = rect[1] + 0x28;
        if (((C_vt621F6C*)this)->M_4A1D50(aa1, aa2, rect))
            return 0xa424 + (a3 ? 0x3e8 : 0);
        rect[0] = field_0c + 0xf;
        rect[1] = field_10 + 0x3d;
        rect[2] = rect[0] + 0x27;
        rect[3] = rect[1] + 4;
        if (((C_vt621F6C*)this)->M_4A1D50(aa1, aa2, rect))
            return 0xa425 + (a3 ? 0x3e8 : 0);
        rect[0] = field_0c + 0x39;
        rect[1] = field_10 + 0x38;
        rect[2] = rect[0] + 0x37;
        rect[3] = rect[1] + 0xb;
        if (((C_vt621F6C*)this)->M_4A1D50(aa1, aa2, rect))
            return 0xa425 + (a3 ? 0x3e8 : 0);
    }
    int r = M_5ABD90(aa1, aa2);
    if (r != -1)
    {
        *a4 = *(int*)((char*)this + r * 0x2c + 0x13c);
        char* rr = (char*)this + r * 0x2c;
        int v = *(int*)(rr + 0x138);
        if (a3 == 0)
            return v;
        return v + 0x3e8;
    }
    int i;
    for (i = off; i < f834; i++, off += 0x14)
    {
        int rect[4];
        rect[0] = field_0c + 0xf;
        rect[2] = rect[0] + 0x64;
        rect[1] = field_10 + off + 0x48;
        rect[3] = rect[1] + 0x12;
        int* pr = rect;
        if (((C_vt621F6C*)this)->M_4A1D50(aa1, aa2, pr))
        {
            if (a3)
                return f838[i] + 0x3e8;
            return f838[i];
        }
    }
    return 0;
}

// 0x5ABE20 — C_tpnl_obj slot: when the +/- selection slot +0xCC accepts
// (a1,a2), publish the game's +0xB48 help value at *a5, run the record
// selector, and write its raw/masked results to *a6/*a3, then copy *a7 to
// *a5 and clear *a8.
// WIP remaining: 128 vs 119. Callee-saved rotation: original keeps a1 in ebx,
// a2 in ebp, this in esi (and ecx still this for the v_0cc call), a5 reloaded
// in edx; ours puts this in ebx, a1 in ecx, a5 cached in esi. Param-copy locals
// (aa1/aa2) and direct *a5 stores did not move it; register plateau.
WIP_FUNC(0x5ABE20)
int C_tpnl_obj::M_5ABE20(int a1, int a2, int* a3, int a4, int* a5, int* a6, int* a7, char* a8, int a9)
{
    int aa1 = a1;
    int aa2 = a2;
    if (slot_51(aa1, aa2) == 0)
        return 0;
    int help = g_6645c4->field_B48;
    *a5 = help;
    int r = M_5ABEA0(aa1, aa2, help, a7);
    *a6 = r;
    *a3 = (r == -1) ? 0 : r;
    *a5 = *a7;
    if (a8)
        *a8 = 0;
    return 1;
}

// 0x5AC070 — draw one panel cell: clip to (x, y, w, h), optionally clear it,
// draw frame of shape there (frame -1 = none), then restore the panel clip.
#include "ui/T51E7F0Entry.hpp"
MATCH_FUNC(0x5AC070)
void C_tpnl_obj::DrawCell_5AC070(T51E7F0Entry* shape, short frame, int x, int y, int w, int h, char fill)
{
    int y1 = y + h - 1;
    int x1 = x + w - 1;
    field_20->SetClipBounds_460740(x, y, x1, y1);
    if (fill)
        field_20->FillRect_461490(x, y, x1, y1, 0);
    if (shape && frame != -1)
        shape->Draw_51EFF0(field_20, x, y, frame, 0);
    field_20->Hook_460660((int)field_24);
}
