// TRIBE_Panel_Object bodies, moved out of sim/free_sim.cpp (cycle 54).
#include "C_tpnl_obj.hpp"
#include "matched_mem.h"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

// ---- 0x523A40-0x523AD0: the unit-info panel (vtable 0x626E04, derived from
// this panel; formerly in sim/free_sim.cpp).
// 0x523A40 / 0x523AD0 unit-info panel view (vtable 0x626E04, 0x970 bytes).

// 0x523A40 — unit-info panel ctor (vtable 0x626E04, 0x970 bytes): the
// 0x5A7420 base with a 0 inserted as its 6th argument, then clear the
// +0x968 unit and +0x96C byte copy.
MATCH_FUNC(0x523A40)
TRIBE_Panel_Unit_Info* TRIBE_Panel_Unit_Info::Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                              int a7, int a8)
{
    Base_5A7420(a1, a2, a3, a4, a5, 0, a6, a7, a8);
    *(void**)this = (void*)0x626E04;
    type_968 = 0;
    field_96c = 0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "sim/C_tpnl_obj.hpp"   // folded: Td523ac0
MATCH_FUNC(0x523AA0)
TRIBE_Panel_Unit_Info* TRIBE_Panel_Unit_Info::D_523AA0(int flags)
{
    this->Dtor_523AC0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x523AC0 — install the vtable at 0x626E04 and forward to 0x5A77A0.
extern void sub_5A77A0();
MATCH_FUNC(0x523AC0)
void TRIBE_Panel_Unit_Info::Dtor_523AC0()
{
    *(void**)this = (void*)0x626E04;
    sub_5A77A0();
}

// 0x523AD0 — set the shown unit and its player (+0x96C = player +0xA1 byte).
MATCH_FUNC(0x523AD0)
void TRIBE_Panel_Unit_Info::Set_523AD0(int unit, int player)
{
    type_968 = unit;
    player_850 = (O5AADPlr*)player;
    if (!player)
        field_96c = 0;
    else
        field_96c = *(unsigned char*)(player + 0xa1);
}

// 0x523B10 — unit-info panel (0x626E04) draw: mode 2 hands off to 0x5A9040;
// without a unit only the +0x40 child redraws. Otherwise the unit's icon
// (or its sprite record's frame 0), then the owner's name ("Gaia" for
// "Unknown"), the unit name and "hp/hp" in white through GDI, and the stat
// lines through slot +0xFC: the first carried resource for class 1, attack /
// armor / range for classes 2 and 10, attack / armor / 0x524320 / range for
// 3..7 and 9.
#ifndef MATCHED_NATIVE
#include <string.h>
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "sim/C_cluster_525610.hpp"
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);          // sprintf
typedef int (__cdecl *Sprintf523B10a)(char* dst, const char* fmt, char* s);
typedef int (__cdecl *Sprintf523B10b)(char* dst, const char* fmt, int a, int b);
extern "C" void __cdecl sub_619860(int pal);
class T523B10Area {
public:
    void Fill_460180(void* rect, int a2);
    int Lock_45FD90(int who, int flags);
    void Unlock_45FE10(int who);
    int GetDC_45FE50(int who);
    void ReleaseDC_45FEA0(int who);
    char pad_00[0x38];
    void* dc_38;                  // +0x38
};
class T523B10Child {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c();
    virtual void Invalidate_34(void* rect);                       // +0x34
};
#include "types/ui/C_cluster_4AD860.h"
struct T523B10Type {
    char pad_00[8];
    char* name_08;                // +0x08
    short name_id_0c;             // +0x0C
    char pad_0e[0x18 - 0x0e];
    RGE_Sprite* sprite_18;  // +0x18
    char pad_1c[0x2a - 0x1c];
    short hp_2a;                  // +0x2A
    char pad_2c[0x54 - 0x2c];
    short icon_54;                // +0x54
    char pad_56[0x72 - 0x56];
    short res_72[3];              // +0x72 resource types
    float amount_78[3];           // +0x78 resource amounts
    char pad_84[0x97 - 0x84];
    unsigned char class_97;       // +0x97
    char pad_98[0x134 - 0x98];
    float range_134;              // +0x134
    char pad_138[0x15c - 0x138];
    short armor_15c;              // +0x15C
    short attack_15e;             // +0x15E
    float range_160;              // +0x160
    char pad_164[0x1c2 - 0x164];
    short icon_add_1c2;           // +0x1C2
};
class T523B10 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09();
    virtual void Begin_28(int a1);                                // +0x28
    virtual void End_2c();                                        // +0x2C
#define V523B10_4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V523B10_4(3) V523B10_4(4) V523B10_4(5) V523B10_4(6) V523B10_4(7) V523B10_4(8)
    V523B10_4(9) V523B10_4(10) V523B10_4(11) V523B10_4(12) V523B10_4(13) V523B10_4(14)
#undef V523B10_4
    virtual void s3c(); virtual void s3d(); virtual void s3e();
    virtual void Line_FC(int row, int icon, int mode, int a, int b); // +0xFC
    void Draw_523B10();
    __forceinline void DrawBody_inl(int& full);
    __forceinline void DrawStats_inl(int full);
    void DrawScore_5A9040();
    int Lookup_524320();
    char pad_04[0x0c - 4];
    int x_0c;                     // +0x0C
    int y_10;                     // +0x10
    char pad_14[0x20 - 0x14];
    T523B10Area* area_20;         // +0x20
    char rect_24[0x38 - 0x24];    // +0x24
    int dirty_38;                 // +0x38
    char pad_3c[0x40 - 0x3c];
    T523B10Child* child_40;       // +0x40
    char pad_44[0x6c - 0x44];
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    char pad_74[0x8c - 0x74];
    void* clip_8c;                // +0x8C
    char pad_90[0xf8 - 0x90];
    void* font_f8;                // +0xF8
    char pad_fc[0x10c - 0xfc];
    TShape* icons_10c;      // +0x10C
    TShape** civ_icons_110; // +0x110
    char pad_114[0x850 - 0x114];
    C_cluster_4AD860* player_850;    // +0x850
    char pad_854[0x864 - 0x854];
    char mode_864;                // +0x864
    char pad_865[0x968 - 0x865];
    T523B10Type* type_968;        // +0x968
    int civ_96c;                  // +0x96C
};
__forceinline void T523B10::DrawBody_inl(int& full)
{
    char name[100];
    char text[100];
    int x0, y0, x1, y1;
    Begin_28(0);
    area_20->Fill_460180(rect_24, 0);
    if (area_20->Lock_45FD90(0, 1)) {
        full = 1;
        short icon = type_968->icon_54;
        if (icon != -1) {
            TShape* shape;
            if (type_968->class_97 == 2 || type_968->class_97 == 0xa) {
                shape = civ_icons_110[civ_96c];
                icon += type_968->icon_add_1c2;
            } else {
                shape = icons_10c;
            }
            if (player_850)
                sub_619860(player_850->pal_158->f_0C);
            shape->Draw_51EFF0((TDrawArea*)area_20, x_0c + 2, y_10 + 0x21, icon, 0);
        } else if (type_968->sprite_18) {
            full = 0;
            if (type_968->sprite_18->Box_526060(&x0, &y0, &x1, &y1, 0))
                type_968->sprite_18->Draw_525B00(0, 0, x_0c - x0 + 10, y_10 - y0 + 0x28,
                                                 player_850->pal_158, (TDrawArea*)area_20, 0);
        }
        area_20->Unlock_45FE10(0);
    }
    if (area_20->GetDC_45FE50(0)) {
        SetBkMode(area_20->dc_38, 1);
        SetTextColor(area_20->dc_38, 0xffffff);
        SelectClipRgn(area_20->dc_38, clip_8c);
        void* old = SelectObject(area_20->dc_38, font_f8);
        if (player_850) {
            g_game_6645c4->GetMessageText_028(0x69, player_850->id_9c, 0, (int)name, 100);
            if (strcmp(name, "Unknown") == 0)
                strcpy(name, "Gaia");
            TextOutA(area_20->dc_38, x_0c + 2, y_10, name, strlen(name));
        }
        if (type_968->name_id_0c > 0)
            g_game_6645c4->GetString_41C920(type_968->name_id_0c, text, 100);
        else
            text[0] = 0;
        if (!text[0])
            strcpy(text, type_968->name_08);
        ((Sprintf523B10a)sub_5FCE14)(name, "%s", text);
        TextOutA(area_20->dc_38, x_0c + 2, y_10 + 0xf, name, strlen(name));
        if (full) {
            ((Sprintf523B10b)sub_5FCE14)(text, "%d/%d", type_968->hp_2a, type_968->hp_2a);
            TextOutA(area_20->dc_38, x_0c + 5, y_10 + 0x55, text, strlen(text));
            SelectObject(area_20->dc_38, old);
            SelectClipRgn(area_20->dc_38, 0);
        }
        area_20->ReleaseDC_45FEA0(0);
    }
    DrawStats_inl(full);
}
__forceinline void T523B10::DrawStats_inl(int full)
{
    if (full) {
        int row = 0;
        unsigned char cls = type_968->class_97;
        if (cls == 3 || cls == 9 || cls == 4 || cls == 5 || cls == 6 || cls == 7) {
            if (type_968->class_97 == 3 || type_968->class_97 == 4) {
                Line_FC(0, 7, 1, type_968->attack_15e, type_968->attack_15e);
                row = 1;
            }
            short armor = type_968->armor_15c;
            if (type_968->class_97 == 4 || type_968->class_97 == 6) {
                Line_FC(row, 8, 1, armor, armor);
                row++;
            }
            short v = Lookup_524320();
            if (type_968->class_97 == 4 || type_968->class_97 == 6) {
                Line_FC(row, 0xa, 1, v, v);
                row++;
            }
            if (type_968->class_97 == 4 || type_968->class_97 == 6)
                Line_FC(row, 6, 1, (short)(int)type_968->range_160, v);
        } else if (cls == 1) {
            short res = -1;
            int i;
            for (i = 0; i < 3; i++) {
                if (type_968->amount_78[i] > 0.0f) {
                    res = type_968->res_72[i];
                    break;
                }
            }
            int ic;
            switch (res) {
            case 0:
            case 15:
            case 16:
            case 17:
                ic = 2;
                break;
            case 1:
                ic = 0;
                break;
            case 2:
                ic = 1;
                break;
            case 3:
                ic = 3;
                break;
            default:
                goto done;
            }
            Line_FC(0, ic, 0, (int)type_968->amount_78[i], 0);
            goto done;
        } else if (cls == 2 || cls == 0xa) {
            Line_FC(0, 7, 1, type_968->attack_15e, type_968->attack_15e);
            Line_FC(1, 8, 1, type_968->armor_15c, type_968->armor_15c);
            int r = (int)type_968->range_134;
            Line_FC(2, 6, 1, r, r);
            goto done;
        }
    }
done:
    End_2c();
}
// Matched in W10: the class-1 and class-2/10 arms `goto done` instead of their
// own `End_2c(); return;`, so every path leaves the Begin_28 region through the
// one `done` block and VC6 pushes ebx/esi late (gta2 shrink-wrap rule); the
// inner 3/4 test re-reads type_968->class_97, so jump threading keeps the
// original's re-test of 3 (only cls == 3 jumps straight to the attack line).
MATCH_FUNC(0x523B10)
void T523B10::Draw_523B10()
{
    int full = 0;
    if (!area_20 || !field_70 || !field_6c) {
        dirty_38 = 0;
        return;
    }
    if (mode_864 == 2) {
        DrawScore_5A9040();
        return;
    }
    if (!type_968) {
        if (child_40)
            child_40->Invalidate_34(rect_24);
        dirty_38 = 0;
        return;
    }
    DrawBody_inl(full);
}
#endif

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
void TRIBE_Panel_Unit_Info::DrawLine_524130(int row, int icon, int mode, int a, int b)
{
#ifndef MATCHED_NATIVE
    char text[20];
    if (itemicon_shp_108 && icon != -1 && render_area_20->Lock_45FD90(0, 1))
    {
        itemicon_shp_108->Draw_51EFF0(render_area_20, x_0c + 0x3c, y_10 + row * 18 + 0x1e, icon, 0);
        render_area_20->Unlock_45FE10(0);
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
    if (text[0] && render_area_20->GetDC_45FE50(0))
    {
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0xffffff);
        SelectClipRgn(render_area_20->DC_38, (void*)clip_rgn_8c);
        void* old = SelectObject(render_area_20->DC_38, font_f8);
        TextOutA(render_area_20->DC_38, x_0c + 0x64, y_10 + row * 18 + 0x20, text, strlen(text));
        SelectObject(render_area_20->DC_38, old);
        SelectClipRgn(render_area_20->DC_38, 0);
        render_area_20->ReleaseDC_45FEA0(0);
    }
#endif
}

// 0x524300 — call the idle bookkeeping helper 0x4A1CD0 on this, then (the
// original keeps a dead read of the comm object's +0x1D8) return 1. The
// volatile re-assignment keeps the load and reuses eax as the base, exactly
// like the original (`mov eax,[0x6645c4]; mov eax,[eax+0x1d8]`).
class S4A1CD0Fwd {
public:
    void M_4A1CD0();
};
MATCH_FUNC(0x524300)
int TRIBE_Panel_Object::M_524300(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    Hook_4A1CD0();
    int comm = (int)g_game_6645c4;
    comm = *(volatile int*)((char*)comm + 0x1d8);
    return 1;
}

// 0x524320 — first matching word pair in a small tag list.

MATCH_FUNC(0x524320)
int TRIBE_Panel_Unit_Info::Lookup_524320()
{
    int* v1 = (int*)this->type_968;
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
    TShape* field_104;      // +0x104 "health.shp"
    TShape* field_108;      // +0x108 "itemicon.shp"
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    TShape* field_118;      // +0x118 "sundial.shp"
    TShape* field_11c;      // +0x11C "unithalo.shp"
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
    float f874;                     // +0x874
    char b878;                    // +0x878
    char pad_879[3];
    float f87c;                     // +0x87C
    char pad_880[0x88c - 0x880];
    float f88c;                     // +0x88C
    short w890, w892, w894;       // +0x890
    char pad_896[2];
    float f898;                     // +0x898
    float f89c;                     // +0x89C
    short w8a0, w8a2, w8a4;       // +0x8A0
    char b8a6;                    // +0x8A6
    char pad_8a7[0x90a - 0x8a7];
    char b90a;                    // +0x90A
    char pad_90b;
    float f90c;                     // +0x90C
    float f910;                     // +0x910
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
    float f960;                     // +0x960
    short w964;                   // +0x964
};

// 0x5A77A0 — destructor: free the four panel shapes, then the panel-base
// dtor (0x4A03B0).
class C_tpnl_obj_5A77A0 : public C_tpnl_obj_Base {
public:
    ~C_tpnl_obj_5A77A0();
    virtual void vslot_00();
    char pad_f8[0x104 - 0xf8];
    TShape* field_104;      // +0x104
    TShape* field_108;      // +0x108
    char pad_10c[0x118 - 0x10c];
    TShape* field_118;      // +0x118
    TShape* field_11c;      // +0x11C
};
#ifndef MATCHED_NATIVE
C_tpnl_obj_5A77A0::~C_tpnl_obj_5A77A0();   // moved to Source/sim/tpnl_obj.cpp
#endif
#endif

class Td5a77a0 {
public:
    void Other_5a77a0();
};

#include "sim/S5AGetBulk.hpp"

// 0x5A7950 — tpnl_obj::draw (slot +0x30): the shown object's icon, hp bar,
// name / owner / diplomacy text, then one stat row per attribute through
// slot +0xF8 (0x5A92C0), by the object's type class.
// WIP (full size, ~12 small spots left): VC6 picks `neg/sbb` for the
// IsEnemy ? 0x267e : 0x267f argument where the original pushes the two
// constants in branches (if/else with two calls, id local, casts all tried);
// `lea [esi+edx+0x17]` vs original `[edx+esi+0x17]` for the shape y; and
// scratch-register picks (eax vs ecx/edx) at three AddRow_f8 pushes plus the
// k==5 default storing -1 as an immediate instead of the str register.
// Layout lessons: `if (icon == -1) { exit }` after a `default: icon = -1;
// break;` makes VC6 move the cross-jumped case stubs past the epilogue as in
// the original; `if (!busy) { busy = Busy(); ... }` moves the Busy block.
#include "sim/C_vt62B5A0.hpp"
extern "C" void __cdecl sub_619860(int pal);
extern void __cdecl sub_5A9690(TRIBE_Panel_Object* p, int row, const char* fmt, ...);
typedef void (__cdecl *Fn5A9690)(TRIBE_Panel_Object* p, int row, const char* fmt, int v);
typedef int (__cdecl *Sprintf5A7950a)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *Sprintf5A7950b)(char* dst, const char* fmt, int a, char* b);
typedef int (__cdecl *Sprintf5A7950c)(char* dst, const char* fmt, int a, int b);

// 0x5A9040 — the score page (mode byte +0x864 == 2): clear the panel, then
// for players 1..8 that exist, one row 14 px apart: the name (0x42DB70 of the
// comm object 0x664520) in the player's colour (+0x158 +0x04 index) and the
// score (+0x84 0x4A2060) right-aligned through DrawTextA.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* dc, const char* s, int n, int* rect,
                                                         unsigned int fmt);
extern "C" __declspec(dllimport) int __stdcall SetRect(int* rect, int l, int t, int r, int b);
class T5A9040Comm { public: char* Name_42DB70(int player); };
extern T5A9040Comm* g_5A9040_664520;
class T5A9040Color { public: char pad_0[4]; int index_4; };
class T5A9040Plr { public: char pad_0[0x84]; O5AADPc* f84; char pad_88[0x158 - 0x88]; T5A9040Color* f158; };
#endif

// 0x5A92C0 — slot +0xF8: stat row `row` (0..3) of the object panel: the
// itemicon frame `icon`, the value text by mode (0 "%d" a; 1 a[+bonus];
// 5 a[+bonus] [(c)]; 4 "a[+b-a]/c[+d-c]"; 2 "a/b"; 3 "a%"), in black, then
// append the row's help string id `str` to the +0x838 list.
typedef int (__cdecl *Sprintf5A92C0c)(char* dst, const char* fmt, int a, int b, int c);
typedef int (__cdecl *Sprintf5A92C0s)(char* dst, const char* fmt, char* a, char* b);

// 0x5A9580 — debug stat row `row` (0..5): "label" and the value as "%6.2f"
// in black through GDI, at y = row*13 + 0x1a.
typedef int (__cdecl *Sprintf5A9580)(char* dst, const char* fmt, double v);

// 0x5A9690 — printf-style debug row `row` (0..5) of panel `p`, in black
// through GDI at y = row*13 + 0x1a.
extern "C" int __cdecl sub_5FD11E(char* buf, const char* fmt, void* args);   // vsprintf
void __cdecl sub_5A9690(TRIBE_Panel_Object* p, int row, const char* fmt, ...);   // moved to Source/sim/tpnl_obj.cpp

// 0x5A9780 — research/training progress page for action `act` (0x67 tech
// x, 0x65 train / 0x7C / 0x7D build unit type x) at y percent: the item's
// button (0x5ABB40, id -1), the progress bar frame (sundial +0x118, frame
// count*y/100) and "<verb> - y%" plus the item name through GDI.
#ifndef MATCHED_NATIVE
#include "types/sim/T59C600Tech.h"
class T5A9780Wld { public: char pad_0[0x1f4]; T59C600Tech* f1f4; };
class T5A9780Scr { public: int Get_4E8530(); int Get_4E8550(); };
static inline T5A9780Wld* W_5A9780() { return (T5A9780Wld*)g_game_6645c4->world_41C; }
class T5A9780Plr { public: char pad_0[0x74]; TRIBE_Master_Building_Object** f74; };
typedef int (__cdecl *Sprintf5A9780)(char* dst, const char* fmt, char* a, int b);
#endif

// 0x5A9C40 — production-queue page: the queued items (+0x1E4 count, 0x530F40
// type per slot, newest drawn first, at most 40, or 19 for an own building
// whose slot +0x218 says so) as 40x40 buttons (0x5ABB40, id = slot): slot 0 on
// the top row with its verb (0x507D/0x507E/0x507C by type class), the rest on
// the second row `step` px apart (squeezed past `per`), numbered "%d" in white
// when squeezed; then the sundial progress frame (or 0x507F/0x5080 for states
// 4/0x20) and "<verb> - y%" plus the item name through GDI.
#ifndef MATCHED_NATIVE
class T5A9C40Scr { public: int Get_4E8540(); };
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
#include "sim/C_vt627428.hpp"   // folded: T5A9C40Obj
typedef int (__cdecl *Sprintf5A9C40a)(char* dst, const char* fmt);
typedef int (__cdecl *Sprintf5A9C40b)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *Sprintf5A9C40c)(char* dst, const char* fmt, char* a, int b);
typedef int (__cdecl *Sprintf5A9C40d)(char* dst, const char* fmt, int a);
#endif

// 0x5AA4C0 — group page (several units selected): the selection (+0x1A8,
// newest first, at most 40) as a grid of 40x40 buttons (0x5ABB40, id -2),
// up to three rows of `per` cells 41 px apart (squeezed when more), each
// with its hp bar; the help string is 0xA488 for one unit, 0xA489 when all
// share a type (or are all class 3), else 0xA48A.
#ifndef MATCHED_NATIVE
class T5AA4C0Scr { public: int M_4E8510(); int Get_4E8540(); };
#endif

// 0x5AA870 — garrison page: the units inside the selected object (+0x854
// list +0x24; only our own when the object is someone else's) as a grid of
// 40x40 buttons (0x5ABB40, id -3), up to three rows of 4/6 cells (one row of
// at most 19 when busy), hp bars as in 0x5AA4C0. Help string 0xA492..0xA497:
// one unit / all of one type / mixed, the even ones for type 20 holders.
// Returns 0 when there is nothing to show.
#ifndef MATCHED_NATIVE
class T5AA870Scr { public: int Get_4E8540(); };
class T5AA870List { public: O5AADObj** items; int count; };
class T5AA870Obj {
public:
    char pad_00[0x0c];
    O5AADPlr* fc;                  // +0x0C owner
    char pad_10[0x24 - 0x10];
    T5AA870List* f24;              // +0x24 garrisoned units
    char pad_28[0x180 - 0x28];
    int f180;                      // +0x180
};
#endif

// 0x5AB8B0 — TRIBE_Panel_Object slot +0x98 (mouse up): release the capture; in game
// modes 4/6/7 act on the pressed +0x82C record when the press is still on it
// (+0x830): -3 orders the shown object (+0x854) at the record's target
// (kind 3..6 by a3/a4), -2 selects the record's object (a4: every other
// shown object of the same / a different type; a3: add; else select only),
// -1 toggles the mode page (0x5A7920 3 / 1), anything else goes to the parent
// panel's slot +0xC4. Then clear the press and redraw.
#ifndef MATCHED_NATIVE
class T5AB8B0Cmd {
public:
    void Order_58E5E0(O5AADObj** objs, int n, float x, float y, char kind, int target);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T5AB8B0World
struct T5AB8B0Game {
    char pad_00[0x1d8];
    int f1d8;                     // +0x1D8 game mode
    char pad_1dc[0x41c - 0x1dc];
    RGE_Game_World* world_41c;      // +0x41C
};
extern T5AB8B0Game* g_5AB8B0_6645C4;
#endif
// logic-check 2026-12-17: +0x28 immediate flag is false positive; both loops
// run 0x28 iterations (original stores 0x28 to stack counter, ours mov ebp,0x28).
// WIP (145 diff lines, one cause): the original keeps o in ebp and both 0x28
// record loops count down in a3's dead home; ours colours o last (ebx, then
// clobbered by the `mov bl,3` constant and reloaded from a spill slot) and
// puts the second loop's counter in ebp. Tried o at function scope, an a3
// copy, if/else nesting, condition spellings.
// W10 (layout fixed, diff 144 -> 158 only because the frame still differs by
// the o spill slot): the original lays out (a4&&a3), (a3), (a4), else — a flat
// `if (a4 && a3) .. else if (a3) .. else if (a4) .. else ..` chain (jump
// threading drops the re-tests). The nested if/else turned the -3 kind into a
// neg/sbb select and put both loops before the !a4 arm. Left: o (split piece,
// prio -6 in ralog) loses ebp to the second loop's counter temp; the original
// keeps o in ebp, both counters in a3's dead slot and #3 in bl in both loops.
// WIP: 72 instructions differ (was 116; permute: if->ternary for kind, parens around left comparison; cleaned redundant parens preserving outer OR parens). Left: register roles/scheduling differences.
// 2026-12-21 (wave 5, 75 -> 24): the -2 case reads the pressed index through an inline accessor (accessor
// sweep; the record pointer is then no longer CSE'd into a callee-saved register; all six sites 24, the
// others alone 75); the permuter's extra braces around the a4 && a3 loop removed (neutral). Left: the
// original keeps &rec[pressed] in eax for the -3/default arms (ours edi), `kind` as branch stores (ours
// setne: the if/else spelling is 35, a record pointer local 75).
static inline int Pressed_5AB8B0(TRIBE_Panel_Object* t) { return t->pressed_82c; }

// 0x5AC070 — draw one panel cell: clip to (x, y, w, h), optionally clear it,
// draw frame of shape there (frame -1 = none), then restore the panel clip.
#include "ui/T51E7F0Entry.hpp"
