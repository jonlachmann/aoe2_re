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
                sub_619860(player_850->pal_158->fc);
            shape->Draw_51EFF0((TDrawArea*)area_20, x_0c + 2, y_10 + 0x21, icon, 0);
        } else if (type_968->sprite_18) {
            full = 0;
            if (type_968->sprite_18->Box_526060(&x0, &y0, &x1, &y1, 0))
                type_968->sprite_18->Draw_525B00(0, 0, x_0c - x0 + 10, y_10 - y0 + 0x28,
                                                 (RGE_Color_Table*)player_850->pal_158, (TDrawArea*)area_20, 0);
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
    field_104 = new TShape("health.shp", 0xc639);
    if (field_104 && !field_104->valid_14) {
        delete field_104;
        field_104 = 0;
    }
    field_108 = new TShape("itemicon.shp", 0xc62b);
    if (field_108 && !field_108->valid_14) {
        delete field_108;
        field_108 = 0;
    }
    field_118 = new TShape("sundial.shp", 0xc64c);
    if (field_118 && !field_118->valid_14) {
        delete field_118;
        field_118 = 0;
    }
    field_11c = new TShape("unithalo.shp", 0xcf0b);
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
    TShape* field_104;      // +0x104
    TShape* field_108;      // +0x108
    char pad_10c[0x118 - 0x10c];
    TShape* field_118;      // +0x118
    TShape* field_11c;      // +0x11C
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
TRIBE_Panel_Object* TRIBE_Panel_Object::D_5A7780(int flags)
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
// 0x5A7870 — TRIBE_Panel_Object slot: select the player object at +0x850, then
// delegate to SetObj_5A78A0 with that player's current unit (or 0).
MATCH_FUNC(0x5A7870)
void TRIBE_Panel_Object::M_5A7870(O5AADPlr* p)
{
#ifdef MATCHED_NATIVE
    (void)p;
#else
    player_850 = p;
    if (p)
        SetObj_5A78A0(p->f1a4);
    else
        SetObj_5A78A0(0);
#endif
}

// WIP: only the final vptr reload register differs — original `mov eax,[esi]`
// then `call [eax+0x20]`, ours picks edx. Earlier phases byte-exact. Tried:
// base/named `self`/`this->` locals, direct base cast, comma expression,
// explicit trailing `return;`, a member-function-pointer call (picks eax but
// lowers to a direct reloc call), permute.py plateau.
// W7-8: ralog -l: the final vptr pick needs one more (or two fewer) rr picks
// after the Contains_CC args; duplicated tails (f1d8 == 7 early exit,
// if/else arms, o arms) don't add one.
// W10: ternary f858 (worse, 13), parent local + named Contains_CC arg (no change).
// pickwhatif 2026-12-17: only rr cursor -1 just before the SetRedraw_20 vptr (pick 5) matches: two hidden rr picks after the Contains_CC args (pure count).
// WIP 2026-12-17 goto-join study (20 tries, build/study/goto_join_log.txt): best 2 (baseline), no drop. Early-exit tail copies merge when registers match (f1d8==7 goto join, 2) but surviving SetRedraw stays edx not eax; two early exits get eax but leave an extra edx copy (9); other arm/full-tail/if-else copies 8-17, combo 33.
// 2026-12-21 (wave 2): MATCH with the two Contains_CC args read into named locals, y (+0x12DC)
// before x (+0x12D8), inside an `if (f1d8 != 7)` block: the arg loads stop being rr picks
// (x-then-y order is 4).
MATCH_FUNC(0x5A78A0)
void TRIBE_Panel_Object::SetObj_5A78A0(O5AADObj* o)
{
#ifdef MATCHED_NATIVE
    (void)o;
#else
    obj_854 = o;
    if (o)
        id_858 = o->id_04;
    else
        id_858 = -1;
    mode_864 = 1;
    if (g_O5AAD_6645C4->f1d8 != 7) {
        int y = ((O5AADScr*)parent_40)->f12dc;
        int x = ((O5AADScr*)parent_40)->f12d8;
        if (Contains_CC(x, y))
            ((O5AADScr*)parent_40)->Redraw_4E00D0();
    }
    Refresh_5AB490();
    SetRedraw_20(1);
    return;
#endif
}

// 0x5A7920 — store the mode byte +0x864, refresh the object panel, then ask
// the base panel to set redraw through slot_08 (+0x20 vtable) with 1.
MATCH_FUNC(0x5A7920)
void TRIBE_Panel_Object::SetMode_5A7920(int a)
{
    mode_864 = (char)a;
    Refresh_5AB490();
    SetRedraw_20(1);
}

#include "sim/S5AGetBulk.hpp"

MATCH_FUNC(0x5A7940)
unsigned char S5AGetBulk::Get_5A7940()
{
    return *(unsigned char*)((char*)this + 0x864);
}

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
// logic-check 2026-12-16: imms 0/1, call pushes = codegen: the 0x267E/0x267F string id is a branch with two pushes in the original, neg/sbb + add 0x267F in ours (same values, same call)
// blk-near 2026-12-18: 8 tries + guided_search (no improvement), best blk 31 (baseline), no drop.
// Tried y order y_10+off+0x17 (198), reorder shape/off (198), regroup y_10+0x17+off (198), short off (365),
// local yPos (198), split off decl/init (198), hoist off before frame check (347), off+(y_10+0x17) (198); guided_search 31 -> 31.
// 2026-12-21 (wave 5): the IsEnemy id as two Hook_4A2140 calls (if/else, negated, with or without the
// local, 191..210) and the plain call ternary (210) all break the layout.
WIP_FUNC(0x5A7950)
void TRIBE_Panel_Object::Draw_5A7950()
{
#ifndef MATCHED_NATIVE
    O5AADObj* unit = 0;
    short x = 0;
    short y = 0;
    short icon = 0;
    int row;
    if (id_858 != -1 && player_850 != 0) {
        obj_854 = ((O5AADObj*)player_850->f8c->GetObject_5EA420(id_858));
        if (!obj_854)
            id_858 = -1;
    } else
        obj_854 = 0;
    row_count_834 = 0;
    f84c = 0;
    for (int i = 0; i < 0x29; i++)
        rec[i].b28 = 0;
    if (!render_area_20 || !visible_70 || !active_6c) {
        need_redraw_38 = 0;
        M_5ABD60();
        return;
    }
    if (mode_864 == 2) {
        DrawScore_5A9040();
        M_5ABD60();
        return;
    }
    if (parent_40)
        parent_40->DrawBackground_34(clip_rect_24);
    if (!obj_854) {
        need_redraw_38 = 0;
        M_5ABD60();
        return;
    }
    BeginDraw_28(0);
    if (player_850->f24c > 1) {
        DrawGroup_5AA4C0();
        EndDraw_2C();
        M_5ABD60();
        return;
    }
    short act = -1;
    unsigned char busy = 0;
    char work = 0;
    if (obj_854->master_08->type_04 == 0x50) {
        unit = obj_854;
        if (obj_854->owner_0c == player_850) {
            unit->v_36c(&act, &x, &y, 0, 0);
            if (act == 0x67 || act == 0x66 || act == 0x7b || act == 0x7c || act == 0x7d)
                busy = 1;
            if (!busy) {
                busy = unit->Busy_531380(&x, &y);
                if (busy)
                    act = 0x66;
            }
            if (busy && act == 0x66)
                work = 1;
        }
    }
    int idle = 0;
    if (obj_854->master_08->type_04 == 0x50 && !busy && !obj_854->object_state_48)
        idle = 1;
    int stack = 0;
    if (obj_854->Get_52C6A0() > 0 && obj_854->master_08->id_10 != 0x1c0 && obj_854->master_08->id_10 != 0x222)
        stack = 1;
    if (busy) {
        if (work)
            DrawResearch_5A9C40(y);
        else
            DrawProgress_5A9780(act, x, y);
    }
    if (stack)
        stack = DrawGarrison_5AA870(busy);

    if (render_area_20->Lock_45FD90("tpnl_obj::draw", 1)) {
        O5AADObj* o = obj_854;
        short frame = o->master_08->icon_id_54;
        if (frame != -1) {
            int off = 0;
            int shape;
            if (o->master_08->interface_kind_97 == 2 || o->master_08->interface_kind_97 == 0xa) {
                shape = ((int*)field_110)[o->b250];
                off = 1;
                frame += o->master_08->f1c2;
            } else
                shape = field_10c;
            if (o->owner_0c->f158)
                sub_619860(o->owner_0c->f158->fc);
            DrawCell_5AC070((TShape*)shape, frame, x_0c + off + 0x11, off + y_10 + 0x17, 0x24, 0x24, 1);
        } else
            DrawCell_5AC070(0, -1, x_0c + 0x12, y_10 + 0x18, 0x24, 0x24, 1);
        if (unithalo_shp_11c)
            unithalo_shp_11c->Draw_51EFF0(render_area_20, x_0c + 0xf, y_10 + 0x15, 0, 0);
        f84c = 1;
        TRIBE_Master_Building_Object* t = obj_854->master_08;
        if (!(t->selection_effect_b4 & 2)) {
            int hp = (int)obj_854->hp_30;
            int maxhp = t->hit_points_2a;
            if (hp > 0 && maxhp > 0) {
                if (hp == maxhp)
                    render_area_20->FillRect_461490(x_0c + 0xf, y_10 + 0x3d, x_0c + 0x36, y_10 + 0x40, 0xf1);
                else {
                    render_area_20->FillRect_461490(x_0c + 0xf, y_10 + 0x3d, x_0c + 0x36, y_10 + 0x40, 0x24);
                    render_area_20->FillRect_461490(x_0c + 0xf, y_10 + 0x3d, x_0c + hp * 40 / maxhp + 0xe, y_10 + 0x40, 0xf1);
                }
            }
        }
        render_area_20->Unlock_45FE10("tpnl_obj::draw");
    }

    if (render_area_20->GetDC_45FE50("tpnl_obj::draw")) {
        char name[100];
        char text[200];
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        SelectClipRgn(render_area_20->DC_38, (void*)clip_rgn_8c);
        void* font = SelectObject(render_area_20->DC_38, font_f8);
        short sid = obj_854->master_08->lang_name_0c;
        if (sid > 0)
            g_game_6645c4->GetString_41C920(sid, name, 100);
        else
            name[0] = 0;
        if (!name[0])
            strcpy(name, ((char*)obj_854->master_08->name_08));
        text[0] = 0;
        if (g_game_6645c4->debugInfo_1498)
            ((Sprintf5A7950b)sub_5FCE14)(text, "%d-%s", obj_854->id_04, name);
        else
            ((Sprintf5A7950a)sub_5FCE14)(text, "%s", name);
        TextOutA(render_area_20->DC_38, x_0c + 0xf, y_10 + 4, text, strlen(text));
        TRIBE_Game* g = g_game_6645c4;
        if (!g->debugInfo_1498 && obj_854->owner_0c->f9c && !stack) {
            O5AADPlr* owner = obj_854->owner_0c;
            if (owner != player_850 || (!busy && !idle)) {
                g->GetMessageText_028(0x69, owner->b155, 0, (int)name, 100);
                TextOutA(render_area_20->DC_38, x_0c + 0x96, y_10 + 0x22, name, strlen(name));
                ((Sprintf5A7950a)sub_5FCE14)(name, "%s", obj_854->owner_0c->f98);
                TextOutA(render_area_20->DC_38, x_0c + 0x96, y_10 + 0x36, name, strlen(name));
                if (obj_854->owner_0c != player_850) {
                    if (((O5AADPlrVt*)player_850)->IsAlly_1c(obj_854->owner_0c->f9c)) {
                        Hook_4A2140(0x267d, name, 100);
                        TextOutA(render_area_20->DC_38, x_0c + 0x96, y_10 + 0x4a, name, strlen(name));
                    } else {
                        int enemy = ((O5AADPlrVt*)player_850)->IsEnemy_20(obj_854->owner_0c->f9c);
                        Hook_4A2140(enemy ? 0x267e : 0x267f, name, 100);
                        TextOutA(render_area_20->DC_38, x_0c + 0x95, y_10 + 0x4b, name, strlen(name));
                        SetTextColor(render_area_20->DC_38, 0xff);
                        TextOutA(render_area_20->DC_38, x_0c + 0x96, y_10 + 0x4a, name, strlen(name));
                        SetTextColor(render_area_20->DC_38, 0);
                    }
                }
            }
        }
        if (obj_854->hp_30 > 0.0f) {
            SelectObject(render_area_20->DC_38, *(void**)g_game_6645c4->Font_41F6A0(6));
            ((Sprintf5A7950c)sub_5FCE14)(name, "%d/%d", (int)obj_854->hp_30, obj_854->master_08->hit_points_2a);
            TextOutA(render_area_20->DC_38, x_0c + 0x39, y_10 + 0x38, name, strlen(name));
        }
        SelectObject(render_area_20->DC_38, font);
        SelectClipRgn(render_area_20->DC_38, 0);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw");
    }

    short s1a;
    short s3e;
    short s46;
    float f20;
    float f2c;
    row = 0;
    if (g_game_6645c4->debugInfo_1498) {
        O5AADObj* o = obj_854;
        TRIBE_Master_Building_Object* t = o->master_08;
        if (g_game_6645c4->field_1DC == 0x14) {
            DrawStatRow_5A9580(row, "angl", o->fb8);
            row = 1;
            O5AADFound* f = obj_854->owner_0c->f78->Find_49A920(0x6d, -1.0f, -1.0f, 0, 2, 0);
            if (f) {
                DrawStatRow_5A9580(row, "to_a", obj_854->Diff_48CBC0(f, f->f38, f->f3c));
                row = 2;
            }
        } else if (g_game_6645c4->field_1DC == 0x12) {
            DrawStatRow_5A9580(0, "x", o->world_x_38);
            DrawStatRow_5A9580(1, "y", obj_854->world_y_3c);
            DrawStatRow_5A9580(2, "radx", obj_854->master_08->radius_x_34);
            DrawStatRow_5A9580(3, "rady", obj_854->master_08->radius_y_38);
            DrawStatRow_5A9580(4, "radz", obj_854->master_08->height_3c);
            row = 5;
        } else if (t->interface_kind_97 == 3 || t->cls_16 == 0x15 || t->cls_16 == 0x13 || t->cls_16 == 2) {
            DrawStatRow_5A9580(0, "rate", t->work_rate_104);
            DrawStatRow_5A9580(1, "cary", (float)t->resource_capacity_84);
            DrawStatRow_5A9580(2, "spd", t->speed);
            obj_854->v_344(&icon, &s1a);
            DrawStatRow_5A9580(3, "atak", (float)icon);
            obj_854->v_34c(&f20, &f2c);
            DrawStatRow_5A9580(4, "aspd", f20);
            DrawStatRow_5A9580(5, "los", obj_854->master_08->line_of_sight_2c);
            EndDraw_2C();
            M_5ABD60();
            return;
        } else if (t->type_04 >= 0x46) {
            O5AADGrp* grp;
            if (o->group_id_78 != -1 && (grp = ((O5AADGrp*)g_game_6645c4->world_41C->FindEffect_5EB0F0(o->group_id_78))) != 0) {
                ((Fn5A9690)sub_5A9690)(this, 0, "Group %d", grp->fc4);
                row = 1;
            }
            DrawStatRow_5A9580(row, "rate", t->work_rate_104);
            row++;
            DrawStatRow_5A9580(row, "spd", t->speed);
            row++;
            obj_854->v_344(&icon, &s1a);
            DrawStatRow_5A9580(row, "atak", (float)icon);
            row++;
            obj_854->v_34c(&f20, &f2c);
            DrawStatRow_5A9580(row, "aspd", f20);
            row++;
            obj_854->v_340(&icon, &s1a);
            DrawStatRow_5A9580(row, "armr", (float)icon);
            row++;
            obj_854->v_35c(&icon, &s1a);
            DrawStatRow_5A9580(row, "pier", (float)icon);
            row++;
            DrawStatRow_5A9580(row, "los", obj_854->master_08->line_of_sight_2c);
            EndDraw_2C();
            M_5ABD60();
            return;
        }
    }

    O5AADObj* o = obj_854;
    TRIBE_Master_Building_Object* t = o->master_08;
    char k = t->interface_kind_97;
    if (k == 3 || k == 9 || k == 4 || k == 5 || k == 6 || k == 7) {
        if (t->cls_16 == 0x36 || t->cls_16 == 0x33 || t->id_10 == 0x118 || t->id_10 == 0x1df) {
            o->v_36c(&act, &x, &y, 0, 0);
            if (act == 0x7c || act == 0x7d) {
                AddRow_f8(row, 9, 3, y, 0, 0, 0, 0xa426 + (act != 0x7c));
                row++;
            }
        }
        k = obj_854->master_08->interface_kind_97;
        if (k == 3 || k == 4 || k == 7) {
            obj_854->v_344(&icon, &s1a);
            AddRow_f8(row, 7, 1, s1a, icon, 0, 0, 0xa428);
            row++;
        }
        obj_854->v_340(&icon, &s1a);
        obj_854->v_35c(&s3e, &s46);
        if (icon > 0 || s3e > 0 || obj_854->master_08->interface_kind_97 == 4 || obj_854->master_08->interface_kind_97 == 6 || obj_854->master_08->interface_kind_97 == 7) {
            AddRow_f8(row, 8, 4, s1a, icon, s46, s3e, 0xa429);
            row++;
        }
        k = obj_854->master_08->interface_kind_97;
        if ((k == 4 || k == 6 || k == 7) && obj_854->master_08->cls_16 != 0x35) {
            obj_854->v_348(&f20, &f2c);
            if (f20 > 0.99f) {
                AddRow_f8(row, 6, 1, (int)f2c, (int)f20, 0, 0, 0xa42a);
                row++;
            }
        }
        if (obj_854->master_08->interface_kind_97 == 6 || obj_854->master_08->cls_16 == 0x35) {
            AddRow_f8(row, 9, 3, (int)(obj_854->attribute_amount_held_44 + 0.5f), 0, 0, 0, 0xa42b);
            row++;
        }
        O5AADObj* p = obj_854;
        if (p->owner_0c == player_850) {
            TRIBE_Master_Building_Object* pt = p->master_08;
            k = pt->interface_kind_97;
            if (k == 7) {
                AddRow_f8(row, 4, 2, p->Get_52C6A0(), pt->garrison_capacity_30, 0, 0, 0xa42c);
                EndDraw_2C();
                M_5ABD60();
                return;
            }
            if (k == 9) {
                if (p->attribute_type_held_4c == 0x11 || p->attribute_type_held_4c == 0)
                    icon = (int)(p->attribute_amount_held_44 + 0.5f);
                else
                    icon = 0;
                AddRow_f8(row, 2, 0, icon, 0, 0, 0, 0xa42d);
                EndDraw_2C();
                M_5ABD60();
                return;
            }
            if (k == 5) {
                int str = -1;
                if (p->attribute_amount_held_44 > 0.0f) {
                    icon = 3;
                    str = 0xa42e;
                } else {
                    switch (p->attribute_type_held_4c) {
                    case 0: case 15: case 16: case 17:
                        icon = 2;
                        break;
                    case 1:
                        icon = 0;
                        break;
                    case 2:
                        icon = 1;
                        break;
                    case 3:
                        icon = 3;
                        str = 0xa42e;
                        break;
                    case 56:
                        icon = 3;
                        break;
                    case 9:
                        icon = 5;
                        str = 0xa42f;
                        break;
                    default:
                        icon = -1;
                        break;
                    }
                }
                if (icon == -1) {
                    EndDraw_2C();
                    M_5ABD60();
                    return;
                }
                AddRow_f8(row, icon, 0, (int)(p->attribute_amount_held_44 + 0.5f), 0, 0, 0, str);
                EndDraw_2C();
                M_5ABD60();
                return;
            }
            if ((int)(p->attribute_amount_held_44 + 0.5f) > 0) {
                int str = -1;
                int gate = pt->cls_16 == 4;
                switch (p->attribute_type_held_4c) {
                case 0: case 15: case 16: case 17:
                    icon = 2;
                    str = gate ? 0xa430 : 0xa434;
                    break;
                case 1:
                    icon = 0;
                    str = gate ? 0xa431 : 0xa435;
                    break;
                case 2:
                    icon = 1;
                    str = gate ? 0xa433 : 0xa437;
                    break;
                case 3:
                    icon = 3;
                    str = gate ? 0xa432 : 0xa436;
                    break;
                case 56:
                    icon = 3;
                    break;
                case 9:
                    icon = 5;
                    break;
                case 57:
                    icon = 4;
                    break;
                default:
                    icon = -1;
                    break;
                }
                if (icon != -1)
                    AddRow_f8(row, icon, 0, (int)(p->attribute_amount_held_44 + 0.5f), 0, 0, 0, str);
            }
        }
        EndDraw_2C();
        M_5ABD60();
        return;
    }
    if (k == 1) {
        if (t->cls_16 == 0x28) {
            for (int r = 0; r < 6; r++) {
                if (o->w170[r] > 0) {
                    switch (r) {
                    case 0: case 2:
                        icon = 1;
                        break;
                    case 1:
                        icon = 0;
                        break;
                    case 3:
                        icon = 3;
                        break;
                    case 4:
                        icon = 2;
                        break;
                    }
                    AddRow_f8(row, icon, 0, o->w170[r], 0, 0, 0, -1);
                    row++;
                }
            }
            EndDraw_2C();
            M_5ABD60();
            return;
        }
        int str = -1;
        switch (o->attribute_type_held_4c) {
        case 0: case 15: case 16: case 17:
            icon = 2;
            str = 0xa434;
            break;
        case 1:
            icon = 0;
            str = 0xa435;
            break;
        case 2:
            icon = 1;
            str = 0xa437;
            break;
        case 3:
            icon = 3;
            str = 0xa436;
            break;
        case 56:
            icon = 3;
            break;
        case 9:
            icon = 5;
            break;
        default:
            icon = -1;
            break;
        }
        if (icon == -1) {
            EndDraw_2C();
            M_5ABD60();
            return;
        }
        AddRow_f8(row, icon, 0, (int)(o->attribute_amount_held_44 + 0.5f), 0, 0, 0, str);
        EndDraw_2C();
        M_5ABD60();
        return;
    }
    if (k == 2 || k == 0xa || k == 8) {
        if (t->type_04 == 0x50) {
            if (o->owner_0c == player_850 && !busy) {
                if (!unit->object_state_48)
                    DrawProgress_5A9780(0x65, unit->master_08->id_10, unit->Hp_52F7A0());
            }
            if (obj_854->owner_0c == player_850 && unit->object_state_48 && obj_854->master_08->garrison_capacity_30 > 0) {
                AddRow_f8(row, 4, 2, obj_854->Get_52C6A0(), obj_854->master_08->garrison_capacity_30, 0, 0, 0xa42c);
                row++;
            }
            if (obj_854->object_state_48) {
                unit->v_344(&icon, &s1a);
                if (icon > 0) {
                    AddRow_f8(row, 7, 5, s1a, icon, unit->M_531740(), 0, 0xa439);
                    row++;
                }
                unit->v_348(&f20, &f2c);
                int r = (int)f20;
                if (r > 0) {
                    AddRow_f8(row, 6, 1, (int)f2c, r, 0, 0, 0xa42a);
                    row++;
                }
                if (obj_854->master_08->id_10 == 0x32 || obj_854->master_08->id_10 == 0xc7) {
                    O5AADHit* h = unit->f130->CurrentAction_406170();
                    if (h) {
                        float r = h->f2c;
                        r += obj_854->attribute_amount_held_44;
                        AddRow_f8(row, 2, 0, (int)(r + 0.5f), 0, 0, 0, 0xa434);
                        row++;
                    }
                }
            }
        }
        o = obj_854;
        if (o->object_state_48 && o->object_state_48 == 2) {
            if (o->owner_0c == player_850 && !busy && o->master_08->id_10 != 0x2d && o->master_08->id_10 != 0x32 && o->master_08->id_10 != 0xc7) {
                short task = o->attribute_type_held_4c;
                if (task != -1 && (int)o->attribute_amount_held_44 > 0) {
                    icon = task;
                    int str = -1;
                    switch (o->attribute_type_held_4c) {
                    case 0: case 15: case 16: case 17:
                        icon = 2;
                        str = 0xa434;
                        break;
                    case 1:
                        icon = 0;
                        str = 0xa435;
                        break;
                    case 2:
                        icon = 1;
                        str = 0xa437;
                        break;
                    case 3:
                        icon = 3;
                        str = 0xa436;
                        break;
                    case 56:
                        icon = 3;
                        break;
                    case 9:
                        icon = 5;
                        break;
                    default:
                        icon = -1;
                        break;
                    }
                    if (icon != -1) {
                        AddRow_f8(row, icon, 0, (int)(o->attribute_amount_held_44 + 0.5f), 0, 0, 0, str);
                        row++;
                    }
                }
            }
            if (obj_854->owner_0c != player_850 && (obj_854->master_08->id_10 == 0x2d || obj_854->master_08->id_10 == 0x54)) {
                int cost = ((TRIBE_Player*)g_game_6645c4->CurrentPlayer_41F840())->Cost_5A4A70((TB5Obj*)obj_854);
                AddRow_f8(row, 3, 0, cost, 0, 0, 0, 0xa438);
                EndDraw_2C();
                M_5ABD60();
                return;
            }
        }
    }
    EndDraw_2C();
    M_5ABD60();
#endif
}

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
// WIP (94 diff lines, registers only): the original keeps (int)y in esi and
// spills ty = y + off to a frame slot (bottom = esi + ebp + 0xE, frame 0x90);
// ours keeps ty in esi (frame 0x8C). y + off + 0xE for the bottom instead
// gives y a register (120); off must stay declared after y (else ebp is lost).
// logic-check 2026-12-16: imms 1/1 = codegen: frame size (0x90 vs ours 0x8C)
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 48 (baseline), no drop.
// Tried declare ty at function scope and assign inside (48), declare ty=0 at function scope then assign inside (48);
// guided_search 48 -> 48.
// 2026-12-20 cleaned-types wave: SetRect's top as `y + off` (TextOut keeps ty) 48 -> 39. The original
// spills ty to [esp+0x14] (frame 0x90) and keeps (int)y in esi and off in ebp (bottom = esi+ebp+0xE);
// every form with frame 0x90 (ty everywhere, `y + off` everywhere, ty top + `y + off + 0xe` bottom, ty
// at function scope, 24 combos) is 55: ralog has the (int)y and y+off temps (or ty) at prio 240 taking
// esi/ebp before off (176), which then splits. Left: lower ty's priority below off's.
WIP_FUNC(0x5A9040)
void TRIBE_Panel_Object::DrawScore_5A9040()
{
#ifndef MATCHED_NATIVE
    if (!render_area_20 || !visible_70 || !active_6c) {
        need_redraw_38 = 0;
        return;
    }
    BeginDraw_28(0);
    render_area_20->Fill_460180(clip_rect_24, 0);
    if (render_area_20->GetDC_45FE50("tpnl_obj::draw_score")) {
        char name[100];
        int rect[4];
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        void* font = SelectObject(render_area_20->DC_38, font_f8);
        short x1 = x_0c + 3;
        short x2 = x_0c + 0x5a;
        short y = y_10 - 1;
        int off = 0;
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            if (p <= 0 || p >= g_O5AAD_6645C4->f41c->w48)
                continue;
            T5A9040Plr* pl = (T5A9040Plr*)g_O5AAD_6645C4->f41c->f4c[p];
            unsigned long color;
            switch (pl->f158->index_4) {
            case 0: color = 0xff0000; break;
            case 1: color = 0x2139c6; break;
            case 2: color = 0xffff; break;
            case 3: color = 0x4f73a3; break;
            case 4: color = 0xf77f3; break;
            case 5: color = 0xc700; break;
            case 6: color = 0x7b90a2; break;
            case 7: color = 0xadad00; break;
            default: color = 0xffffff; break;
            }
            SetTextColor(render_area_20->DC_38, color);
            strcpy(name, g_5A9040_664520->Name_42DB70(i));
            int ty = y + off;
            TextOutA(render_area_20->DC_38, x1, ty, name, strlen(name));
            ((Sprintf524130a)sub_5FCE14)(name, "%d", pl->f84->Get_4A2060());
            SetRect(rect, x2, y + off, width_14 + x_0c - 3, ty + 0xe);
            DrawTextA(render_area_20->DC_38, name, -1, rect, 0x22);
            off += 0xe;
        }
        SelectObject(render_area_20->DC_38, font);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_score");
    }
    EndDraw_2C();
#endif
}

// 0x5A92C0 — slot +0xF8: stat row `row` (0..3) of the object panel: the
// itemicon frame `icon`, the value text by mode (0 "%d" a; 1 a[+bonus];
// 5 a[+bonus] [(c)]; 4 "a[+b-a]/c[+d-c]"; 2 "a/b"; 3 "a%"), in black, then
// append the row's help string id `str` to the +0x838 list.
typedef int (__cdecl *Sprintf5A92C0c)(char* dst, const char* fmt, int a, int b, int c);
typedef int (__cdecl *Sprintf5A92C0s)(char* dst, const char* fmt, char* a, char* b);
MATCH_FUNC(0x5A92C0)
void TRIBE_Panel_Object::AddRow_5A92C0(int row, int icon, int mode, int a, int b, int c, int d, int str)
{
#ifndef MATCHED_NATIVE
    char s2[20];
    char s1[20];
    char text[40];
    if (row > 3)
        return;
    if (itemicon_shp_108 && icon != -1 && render_area_20->Lock_45FD90("tpnl_obj::draw_item", 1)) {
        itemicon_shp_108->Draw_51EFF0(render_area_20, x_0c + 0xf, y_10 + row * 20 + 0x48, icon, 0);
        render_area_20->Unlock_45FE10("tpnl_obj::draw_item");
    }
    switch (mode) {
    case 0:
        ((Sprintf524130a)sub_5FCE14)(text, "%d", a);
        break;
    case 1:
        if (b > a)
            ((Sprintf524130b)sub_5FCE14)(text, "%d+%d", a, b - a);
        else
            ((Sprintf524130a)sub_5FCE14)(text, "%d", a);
        break;
    case 5:
        if (b > a) {
            if (c > 0)
                ((Sprintf5A92C0c)sub_5FCE14)(text, "%d+%d (%d)", a, b - a, c);
            else
                ((Sprintf524130b)sub_5FCE14)(text, "%d+%d", a, b - a);
        } else {
            if (c > 0)
                ((Sprintf524130b)sub_5FCE14)(text, "%d (%d)", a, c);
            else
                ((Sprintf524130a)sub_5FCE14)(text, "%d", a);
        }
        break;
    case 4:
        if (b > a)
            ((Sprintf524130b)sub_5FCE14)(s1, "%d+%d", a, b - a);
        else
            ((Sprintf524130a)sub_5FCE14)(s1, "%d", a);
        if (d > c)
            ((Sprintf524130b)sub_5FCE14)(s2, "%d+%d", c, d - c);
        else
            ((Sprintf524130a)sub_5FCE14)(s2, "%d", c);
        ((Sprintf5A92C0s)sub_5FCE14)(text, "%s/%s", s1, s2);
        break;
    case 2:
        ((Sprintf524130b)sub_5FCE14)(text, "%d/%d", a, b);
        break;
    case 3:
        ((Sprintf524130a)sub_5FCE14)(text, "%d%%", a);
        break;
    default:
        goto done;
    }
    if (text[0] && render_area_20->GetDC_45FE50("tpnl_obj::draw_item")) {
        void** font = (void**)g_game_6645c4->Font_41F6A0(6);
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        void* old = SelectObject(render_area_20->DC_38, *font);
        TextOutA(render_area_20->DC_38, x_0c + 0x39, y_10 + row * 20 + 0x4a, text, strlen(text));
        SelectObject(render_area_20->DC_38, old);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_item");
    }
done:
    rows_838[row_count_834] = str;
    row_count_834++;
#endif
}

// 0x5A9580 — debug stat row `row` (0..5): "label" and the value as "%6.2f"
// in black through GDI, at y = row*13 + 0x1a.
typedef int (__cdecl *Sprintf5A9580)(char* dst, const char* fmt, double v);
MATCH_FUNC(0x5A9580)
void TRIBE_Panel_Object::DrawStatRow_5A9580(int row, char* label, float v)
{
#ifndef MATCHED_NATIVE
    char text[20];
    if (row > 5)
        return;
    ((Sprintf5A9580)sub_5FCE14)(text, "%6.2f", v);
    if (render_area_20->GetDC_45FE50("tpnl_obj::draw_item")) {
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        void* old = SelectObject(render_area_20->DC_38, font_f8);
        int y = row * 13 + 0x1a;
        TextOutA(render_area_20->DC_38, x_0c + 0x7c, y_10 + y, label, strlen(label));
        TextOutA(render_area_20->DC_38, x_0c + 0x96, y_10 + y, text, strlen(text));
        SelectObject(render_area_20->DC_38, old);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_item");
    }
#endif
}

// 0x5A9690 — printf-style debug row `row` (0..5) of panel `p`, in black
// through GDI at y = row*13 + 0x1a.
extern "C" int __cdecl sub_5FD11E(char* buf, const char* fmt, void* args);   // vsprintf
MATCH_FUNC(0x5A9690)
void __cdecl sub_5A9690(TRIBE_Panel_Object* p, int row, const char* fmt, ...)
{
#ifndef MATCHED_NATIVE
    char text[1024];
    if (row > 5)
        return;
    sub_5FD11E(text, fmt, (char*)&fmt + 4);
    if (p->render_area_20->GetDC_45FE50("tpnl_obj::draw_item")) {
        SetBkMode(p->render_area_20->DC_38, 1);
        SetTextColor(p->render_area_20->DC_38, 0);
        void* old = SelectObject(p->render_area_20->DC_38, p->font_f8);
        TextOutA(p->render_area_20->DC_38, p->x_0c + 0x7c, p->y_10 + row * 13 + 0x1a, text, strlen(text));
        SelectObject(p->render_area_20->DC_38, old);
        p->render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_item");
    }
#endif
}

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
MATCH_FUNC(0x5A9780)
void TRIBE_Panel_Object::DrawProgress_5A9780(int act, int x, int y)
{
#ifndef MATCHED_NATIVE
    int frame;
    int shape;
    int yoff = 0;
    char name[100];
    char verb[256];
    char text[256];
    int str;
    if (height_18 > 0x8c)
        yoff = 0xc;
    verb[0] = 0;
    name[0] = 0;
    if (act == 0x67) {
        shape = ((T5A9780Scr*)parent_40)->Get_4E8530();
        frame = W_5A9780()->f1f4->M_58FF05(x);
        Hook_4A2140(W_5A9780()->f1f4->M_58FF79(x), name, 100);
        if (!name[0])
            strcpy(name, W_5A9780()->f1f4->GetName_58FF3F(x));
        Hook_4A2140(0x5078, verb, 0x100);
        str = 0xa474;
    } else if (act == 0x7c || act == 0x7d) {
        int t = obj_854->master_08->id_10;
        shape = ((T5A9780Scr*)parent_40)->Get_4E8550();
        frame = (act != 0x7c) + 0xc;
        Hook_4A2140(((T5A9780Plr*)player_850)->f74[t]->lang_name_0c, name, 100);
        if (!name[0])
            strcpy(name, ((char*)((T5A9780Plr*)player_850)->f74[t]->name_08));
        if (act == 0x7c) {
            Hook_4A2140(0x5079, verb, 0x100);
            str = 0xa475;
        } else {
            Hook_4A2140(0x507a, verb, 0x100);
            str = 0xa476;
        }
    } else if (act == 0x65) {
        int t = obj_854->master_08->id_10;
        shape = ((T5A9780Scr*)parent_40)->Get_4E8550();
        frame = (obj_854->master_08->interface_kind_97 != 2) + 0x1e;
        Hook_4A2140(((T5A9780Plr*)player_850)->f74[t]->lang_name_0c, name, 100);
        if (!name[0])
            strcpy(name, ((char*)((T5A9780Plr*)player_850)->f74[t]->name_08));
        Hook_4A2140(0x507b, verb, 0x100);
        str = 0xa477;
    } else
        return;
    if (shape && frame != -1 && render_area_20->Lock_45FD90("tpnl_obj::draw_research", 1)) {
        AddCell_5ABB40(0, 0x7a, yoff + 0x30, 0x28, 0x28, (TShape*)shape, frame, 0,
                       act == 0x65 ? 0xa7 : 5, 0, str, -1);
        render_area_20->SetClipRect_460660(clip_rect_24);
        render_area_20->Unlock_45FE10("tpnl_obj::draw_research");
    }
    if (sundial_shp_118 && render_area_20->Lock_45FD90("tpnl_obj::draw_research", 1)) {
        int n = sundial_shp_118->count_18;
        int fr = n * y / 100;
        int w, h;
        sundial_shp_118->Size_51EB40(sundial_shp_118->count_18 - 1, &w, &h);
        DrawCell_5AC070(sundial_shp_118, fr, x_0c + 0xa6, y_10 + yoff + 0x4c, w, h, 1);
        render_area_20->Unlock_45FE10("tpnl_obj::draw_research");
    }
    if (render_area_20->GetDC_45FE50("tpnl_obj::draw_research")) {
        void* font = font_f8;
        if (width_14 < 0x136)
            font = *(void**)g_game_6645c4->Font_41F6A0(10);
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        void* old = SelectObject(render_area_20->DC_38, font);
        ((Sprintf5A9780)sub_5FCE14)(text, "%s - %d%%", verb, y);
        TextOutA(render_area_20->DC_38, x_0c + 0xa6, y_10 + yoff + 0x2e, text, strlen(text));
        if (name[0])
            TextOutA(render_area_20->DC_38, x_0c + 0xa6, y_10 + yoff + 0x3c, name, strlen(name));
        SelectObject(render_area_20->DC_38, old);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_research");
    }
#endif
}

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
// Matched in W10 with the SIB recipe: `int* py = &y_10; int* px = &x_0c;`
// first referenced just before the final GetDC block, after four dead pads,
// give the field loads named-base keys below yoff/sel, so the leas come out
// [yoff+field_10+...] and [sel+field_0c+0x7a]; `ty` reads *py too. Earlier
// keys: the cases set only str (VC6 threads `if (i == 0)` / `i < 2` after
// them), `busy` is tested again (threaded), `last` local for the min, re-read
// count_18 for the sundial clamp, x/ty locals before the rect stores.
MATCH_FUNC(0x5A9C40)
void TRIBE_Panel_Object::DrawResearch_5A9C40(int y)
{
#ifndef MATCHED_NATIVE
    char wrap;
    TRIBE_Building_Object* obj;
    int rect[4];
    float step;
    int max;
    char name[100];
    char text[256];
    char buf[256];
    int yoff;
    int i;
    int busy;
    float off;
    int per = width_14 < 0x136 ? 4 : 6;
    step = 41.0f;
    max = 0x28;
    if (obj_854->owner_0c == player_850 && obj_854->Get_52C6A0() > 0)
        max = 0x13;
    obj = (TRIBE_Building_Object*)obj_854;
    if (obj->carriedTotal_1E4 >= per + 1) {
        wrap = 1;
        float d = (float)(obj->carriedTotal_1E4 - 2);
        step = (float)(per - 1) * 41.0f / d;
        if (step < 16.4f)
            goto have;
    }
    wrap = 0;
have:
    Hook_4A2140(0x507c, buf, 0x100);
    name[0] = 0;
    yoff = 0;
    if (height_18 > 0x8c)
        yoff = 0xc;
    if (render_area_20->Lock_45FD90("tpnl_obj::draw_research", 1)) {
        int shape = ((T5A9C40Scr*)parent_40)->Get_4E8540();
        int last = obj->carriedTotal_1E4 - 1;
        i = max - 1;
        if (i >= last)
            i = last;
        for (; i >= 0; i--) {
            short t = obj->CarriedType_530F40(i);
            if (t == -1)
                continue;
            TRIBE_Master_Building_Object* type = ((TRIBE_Master_Building_Object**)obj->owner_0c->masters_74)[t];
            int str;
            if (!type)
                continue;
            Hook_4A2140(type->lang_name_0c, name, 100);
            if (!name[0])
                strcpy(name, ((char*)type->name_08));
            switch (type->cls_16) {
            case 4: case 13: case 51: case 54: case 55:
                if (i == 0) {
                    Hook_4A2140(0x507d, text, 0x100);
                    str = 0xa479;
                } else
                    str = 0xa478;
                break;
            case 2: case 20: case 21: case 22: case 53:
                if (i == 0) {
                    Hook_4A2140(0x507e, text, 0x100);
                    str = 0xa47a;
                } else
                    str = 0xa478;
                break;
            default:
                if (i == 0) {
                    Hook_4A2140(0x507c, text, 0x100);
                    str = 0xa47b;
                } else
                    str = 0xa478;
                break;
            }
            if (i == 0)
                ((Sprintf5A9C40a)sub_5FCE14)(buf, text);
            off = i < 2 ? 0.0f : (float)(i - 1) * step;
            AddCell_5ABB40(i, (int)(off + 122.0f), (i ? 0x2a : 0) + yoff + 0x30, 0x28, 0x28,
                           (TShape*)shape, type->icon_id_54, (O5AADPlr*)obj->owner_0c, 0x97, i, str, -1);
            if (!wrap)
                continue;
            render_area_20->Unlock_45FE10("tpnl_obj::draw_research2");
            if (render_area_20->GetDC_45FE50("tpnl_obj::draw_research")) {
                void** f = (void**)g_game_6645c4->Font_41F6A0(6);
                SetBkMode(render_area_20->DC_38, 1);
                void* old = SelectObject(render_area_20->DC_38, *f);
                SetTextColor(render_area_20->DC_38, 0xffffff);
                ((Sprintf5A9C40d)sub_5FCE14)(text, "%d", i + 1);
                int sel = (i == pressed_82c && hover_found_830) ? 1 : 0;
                off = i < 2 ? 0.0f : (float)(i - 1) * step;
                int x = (int)((float)(x_0c + sel + 0x7a) + off);
                int ty = y_10 + (i ? 0x2a : 0) + sel + yoff + 0x49;
                rect[0] = x;
                rect[2] = x + 0x25;
                rect[1] = ty;
                rect[3] = ty + 0x14;
                DrawTextA(render_area_20->DC_38, text, -1, rect, 0x22);
                SelectObject(render_area_20->DC_38, old);
                render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_research");
            }
            if (!render_area_20->Lock_45FD90("tpnl_obj::draw_research3", 1))
                break;
        }
        render_area_20->SetClipRect_460660(clip_rect_24);
        render_area_20->Unlock_45FE10("tpnl_obj::draw_research");
    }
    busy = 0;
    if (obj->field_1EE == 4 || obj->field_1EE == 0x20)
        busy = 1;
    {
        if (!busy && sundial_shp_118 && render_area_20->Lock_45FD90("tpnl_obj::draw_research", 1)) {
            int n = sundial_shp_118->count_18;
            short fr = n * y / 100;
            int w, h;
            if (fr >= sundial_shp_118->count_18)
                fr = sundial_shp_118->count_18 - 1;
            sundial_shp_118->Size_51EB40(sundial_shp_118->count_18 - 1, &w, &h);
            DrawCell_5AC070(sundial_shp_118, fr, x_0c + 0xa6, y_10 + yoff + 0x4c, w, h, 1);
            render_area_20->Unlock_45FE10("tpnl_obj::draw_research");
        }
    }
    // SIB keys (docs/matching.md "SIB base/index order"): named field pointers
    // with ids 0x168/0x169 (four dead pads first) make yoff and sel the base.
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0;
    int* py = &y_10;
    int* px = &x_0c;
    if (render_area_20->GetDC_45FE50("tpnl_obj::draw_research")) {
        SetBkMode(render_area_20->DC_38, 1);
        SetTextColor(render_area_20->DC_38, 0);
        void* old = SelectObject(render_area_20->DC_38, font_f8);
        if (busy) {
            text[0] = 0;
            if (obj->field_1EE == 4)
                Hook_4A2140(0x507f, text, 0x100);
            else if (obj->field_1EE == 0x20)
                Hook_4A2140(0x5080, text, 0x100);
            rect[0] = *px + 0xa5;
            rect[1] = *py + yoff + 0x36;
            rect[2] = rect[0] + 0x80;
            rect[3] = rect[1] + 0x1e;
            DrawTextA(render_area_20->DC_38, text, -1, rect, 0x10);
            SetTextColor(render_area_20->DC_38, 0xff);
            rect[0]++;
            rect[1]--;
            rect[2]++;
            rect[3]--;
            DrawTextA(render_area_20->DC_38, text, -1, rect, 0x10);
            SetTextColor(render_area_20->DC_38, 0);
        } else {
            if (obj->field_1EE != -1)
                ((Sprintf5A9C40b)sub_5FCE14)(text, "%s - 0%%", buf);
            else
                ((Sprintf5A9C40c)sub_5FCE14)(text, "%s - %d%%", buf, y);
            TextOutA(render_area_20->DC_38, *px + 0xa6, *py + yoff + 0x30, text, strlen(text));
            if (name[0])
                TextOutA(render_area_20->DC_38, *px + 0xa6, *py + yoff + 0x3e, name, strlen(name));
        }
        if (!wrap) {
            SelectObject(render_area_20->DC_38, *(void**)g_game_6645c4->Font_41F6A0(6));
            SetTextColor(render_area_20->DC_38, 0xffffff);
            int last = obj->carriedTotal_1E4 - 1;
            i = max - 1;
            if (i >= last)
                i = last;
            for (; i >= 0; i--) {
                ((Sprintf5A9C40d)sub_5FCE14)(text, "%d", i + 1);
                int sel = (i == pressed_82c && hover_found_830) ? 1 : 0;
                off = i < 2 ? 0.0f : (float)(i - 1) * step;
                int x = (int)((float)(*px + sel + 0x7a) + off);
                int ty = (i ? 0x2a : 0) + sel + *py + yoff + 0x49;
                rect[0] = x;
                rect[2] = x + 0x25;
                rect[1] = ty;
                rect[3] = ty + 0x14;
                DrawTextA(render_area_20->DC_38, text, -1, rect, 0x22);
            }
        }
        SelectObject(render_area_20->DC_38, old);
        render_area_20->ReleaseDC_45FEA0("tpnl_obj::draw_research");
    }
#endif
}

// 0x5AA4C0 — group page (several units selected): the selection (+0x1A8,
// newest first, at most 40) as a grid of 40x40 buttons (0x5ABB40, id -2),
// up to three rows of `per` cells 41 px apart (squeezed when more), each
// with its hp bar; the help string is 0xA488 for one unit, 0xA489 when all
// share a type (or are all class 3), else 0xA48A.
#ifndef MATCHED_NATIVE
class T5AA4C0Scr { public: int M_4E8510(); int Get_4E8540(); };
#endif
// WIP (control flow and x87 match; frame slots and two registers differ):
// the original keeps the type t in ebx and y in a frame slot (ours y in
// ebx, t in a slot), and assigns slots col 0x10, y 0x14, skip 0x18, per 0x1C,
// k 0x20, str 0x24, step 0x28, shape 0x2C, shape1 0x34, shape2 0x38; ours
// shift most of them by one. The a/b float locals give the fild/fdivp step,
// the break + i < cnt test the 0xA48A/0xA489 block order.
// WIP: blk 74 -> 73 via reversing the str condition to i >= cnt first (69 instr differ, was 71); guided on 73 no gain.
// W13: shape before x (109), hoisting decls (73/109), removing t alias (122), post-call master direct/local (122), single post-call use (73). Left: original keeps o in ebp, t in ebx, y/row shared slot, shape spilled; ours o ebx, t ebp, shape in register, per/k/row slots shifted.
// 2026-12-21 (wave 6, 73 -> 70): `int k = 0` before `int y = row * 42 + 4` (declmove.py).
WIP_FUNC(0x5AA4C0)
void TRIBE_Panel_Object::DrawGroup_5AA4C0()
{
#ifndef MATCHED_NATIVE
    int cols = (width_14 - 8) / 40;
    float step = 41.0f;
    if (!render_area_20->Lock_45FD90("tpnl_obj::draw_group", 1))
        return;
    int n = player_850->f24c;
    int per;
    if (n <= cols * 3)
        per = cols;
    else {
        per = (int)(n * 0.33333334f + 0.5f);
        if (per * 3 < n)
            per++;
        float a = (float)(cols - 1);
        float b = (float)(per - 1);
        step = 41.0f * a / b;
    }
    int shape1 = ((T5AA4C0Scr*)parent_40)->Get_4E8540();
    int shape2 = ((T5AA4C0Scr*)parent_40)->M_4E8510();
    O5AADPlr* pl = player_850;
    int skip = 0;
    int cnt = pl->f24c;
    if (cnt > 0x28)
        skip = cnt - 0x28;
    int row, col;
    if (cnt <= per) {
        row = 0;
        col = cnt - 1;
    } else {
        row = (cnt - 1) / per;
        if (row == 0)
            col = per - 1;
        else {
            col = cnt - per - 1;
            while (col >= per)
                col -= per;
        }
    }
    int str;
    if (cnt == 1)
        str = 0xa488;
    else {
        O5AADObj* first = 0;
        int i;
        for (i = 0; i < cnt; i++) {
            O5AADObj* o = pl->sel_1a8[i];
            if (!o)
                continue;
            if (!first) {
                first = o;
                continue;
            }
            if (o->master_08->id_10 != first->master_08->id_10 && (o->master_08->interface_kind_97 != 3 || first->master_08->interface_kind_97 != 3)) {
                break;
            }
        }
        if (i >= cnt)
            str = 0xa489;
        else
            str = 0xa48a;
    }
    int k = 0;
    int y = row * 42 + 4;
    for (int j = 0x27; j >= 0; j--) {
        if (k >= player_850->f24c)
            break;
        if (skip > 0) {
            skip--;
            continue;
        }
        O5AADObj* o = player_850->sel_1a8[j];
        if (!o)
            continue;
        TRIBE_Master_Building_Object* t = o->master_08;
        int shape;
        int x = (int)(col * step + 8.0f);
        shape = t->interface_kind_97 == 2 || t->interface_kind_97 == 0xa ? shape2 : shape1;
        AddCell_5ABB40(k, x, y, 0x28, 0x28, (TShape*)shape, t->icon_id_54, o->owner_0c, -2, o->id_04, str, t->lang_name_0c);
        k++;
        if (!(t->selection_effect_b4 & 2)) {
            int hp = (int)o->hp_30;
            int maxhp = t->hit_points_2a;
            if (hp > 0 && maxhp > 0) {
                render_area_20->SetClipRect_460660(clip_rect_24);
                int w = (int)step - 2;
                if (w >= 0x24)
                    w = 0x24;
                if (hp == maxhp)
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24, x_0c + w + x + 1,
                                              y_10 + y + 0x25, 0xf1);
                else {
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24, x_0c + w + x + 1,
                                              y_10 + y + 0x25, 0x24);
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24,
                                              w * hp / maxhp + x_0c + x + 1, y_10 + y + 0x25, 0xf1);
                }
            }
        }
        if (col == 0) {
            y -= 42;
            col = per - 1;
        } else
            col--;
    }
    render_area_20->SetClipRect_460660(clip_rect_24);
    render_area_20->Unlock_45FE10("tpnl_obj::draw_group");
#endif
}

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
// WIP: 56 instructions differ (was 98; permute: removed redundant t = o->master_08 re-read after AddCell; cleaned dead tail read). Left: control flow, x87 and block layout match; the
// original keeps the row y (row*42+4, -42 per wrapped row) in the dead busy
// param home [esp+0x44] and the type t in ebx; ours gives y ebx, so t is
// re-read through eax and the frame slots shift (orig rows/first/k 0x28,
// cols/cnt/i 0x30, shape 0x34; ours 0x20/0x34/0x38). Tried: busy reused as
// y, `row` + strength-reduced row*42+4, permute.py (decl order only).
// blk-near 2026-12-18: 3 tries + guided_search baseline --force no gain (blk 56);
// hoisted y decl (56), moved y assignment outside if (64), hoisted t to function scope (56).
// 2026-12-21 (wave 6, 56 -> 50): `t = o->master_08` read before the owner test (a pure load moved up
// a test, declmove.py; the binary's order there is unchanged) and `step` declared before cols. Left:
// step and the int at [esp+0x28] swap frame slots, the y/t register story above.
WIP_FUNC(0x5AA870)
int TRIBE_Panel_Object::DrawGarrison_5AA870(int busy)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int n = obj_854->Get_52C6A0();
    float step = 41.0f;
    int cols = width_14 < 0x136 ? 4 : 6;
    int cell = 0x28;
    int skip = 0;
    int rows = 3;
    if (obj_854->owner_0c != player_850) {
        n = 0;
        T5AA870List* l = ((T5AA870Obj*)obj_854)->f24;
        int c = !l ? 0 : l->count;
        for (int i = 0; i < c; i++) {
            if (l->items[i]->owner_0c == player_850)
                n++;
        }
    }
    if (n < 1)
        return 0;
    if (busy) {
        rows = 1;
        cell = 0x13;
    }
    if (n > cell) {
        skip = n - cell;
        n = cell;
    }
    if (!render_area_20->Lock_45FD90("tpnl_obj::draw_garrison", 1))
        return 1;
    int per;
    if (n <= rows * cols)
        per = cols;
    else {
        per = (int)((float)n / rows + 0.5f);
        if (per * 3 < n)
            per++;
        float a = (float)(cols - 1);
        float b = (float)(per - 1);
        step = a * 41.0f / b;
    }
    int shape = ((T5AA870Scr*)parent_40)->Get_4E8540();
    int row, col;
    if (n <= per) {
        row = 0;
        col = n - 1;
    } else {
        row = (n - 1) / per;
        if (row == 0)
            col = per - 1;
        else {
            col = n - per - 1;
            while (col >= per)
                col -= per;
        }
    }
    int big = obj_854->master_08->cls_16 == 0x14;
    int str;
    if (n == 1)
        str = big ? 0xa492 : 0xa493;
    else {
        O5AADObj* first = 0;
        int same = 1;
        T5AA870List* l = ((T5AA870Obj*)obj_854)->f24;
        if (l) {
            int cnt = l->count;
            for (int i = 0; i < cnt; i++) {
                O5AADObj* o = l->items[i];
                TRIBE_Master_Building_Object* t = o->master_08;
                if (t->type_04 == 0x46 && ((T5AA870Obj*)o)->f180 > 0)
                    continue;
                if (!o)
                    continue;
                if (!first) {
                    first = o;
                    continue;
                }
                if (t->id_10 != first->master_08->id_10 && (t->interface_kind_97 != 3 || first->master_08->interface_kind_97 != 3)) {
                    same = 0;
                    break;
                }
            }
        }
        if (same)
            str = big ? 0xa494 : 0xa495;
        else
            str = big ? 0xa496 : 0xa497;
    }
    int k = busy ? 0x14 : 0;
    int last = k + cell - 1;
    int total = !((T5AA870Obj*)obj_854)->f24 ? 0 : ((T5AA870Obj*)obj_854)->f24->count;
    int i = 0;
    if (i < total) {
    int y = row * 42 + 4;
    for (; i < total; i++) {
        if (skip > 0) {
            skip--;
            continue;
        }
        O5AADObj* o = ((T5AA870Obj*)obj_854)->f24->items[i];
        if (!o)
            continue;
        TRIBE_Master_Building_Object* t = o->master_08;
        if (obj_854->owner_0c != player_850 && o->owner_0c != player_850)
            continue;
        if (t->type_04 == 0x46 && ((T5AA870Obj*)o)->f180 > 0)
            continue;
        int x = (int)(col * step + 122.0f);
        AddCell_5ABB40(k, x, y, 0x28, 0x28, (TShape*)shape, t->icon_id_54, o->owner_0c, -3, o->id_04, str, t->lang_name_0c);
        k++;
        if (!(t->selection_effect_b4 & 2)) {
            int hp = (int)o->hp_30;
            int maxhp = t->hit_points_2a;
            if (hp > 0 && maxhp > 0) {
                render_area_20->SetClipRect_460660(clip_rect_24);
                int w = (int)step - 2;
                if (w >= 0x24)
                    w = 0x24;
                if (hp == maxhp)
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24, x_0c + w + x + 1,
                                              y_10 + y + 0x25, 0xf1);
                else {
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24, x_0c + w + x + 1,
                                              y_10 + y + 0x25, 0x24);
                    render_area_20->FillRect_461490(x_0c + x + 2, y_10 + y + 0x24,
                                              w * hp / maxhp + x_0c + x + 1, y_10 + y + 0x25, 0xf1);
                }
            }
        }
        if (col == 0) {
            y -= 42;
            col = per - 1;
        } else
            col--;
        if (k > last)
            break;
    }
    }
    render_area_20->SetClipRect_460660(clip_rect_24);
    render_area_20->Unlock_45FE10("tpnl_obj::draw_garrison");
    return 1;
#endif
}

// WIP: 9 instructions differ (was 24; moved `u = obj_854` alias after the hp block, using obj_854 directly for object_state/hp). Left: obj_854/master_08 load registers (orig eax/ecx + edi copy; ours ecx/eax).
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 10 (baseline), no drop.
// Tried alias u before b4==0x50 outer block (24), scoped master_08 pointer for b4 test (10),
// alias u inside b4 block before object_state/hp (24).
// W13: early u at block/outer start (24), remove u alias (95), guided baseline --force, test alias o (10); drop.
// 2026-12-21 (wave 4, 10 -> 3): the type-0x50 test reads obj_854 through a slot pointer (`O5AADObj** pu`)
// and u = obj_854 is defined right inside that test and used for the state and Hp reads (orig edi). Left:
// the original copies the type test's load into edi (`mov edi,eax`), ours reloads obj_854 (no pu: the
// reload too, 24; u = *pu, pu inside the arm: 3); and one rr pick at the final v_0c4 call (eax vs edx).
// 2026-12-21 (wave 5): no change from `(u = obj_854)->` in the test (24), `u = *pu` (24), u shared with the
// !a block's o (3), an accessor at the test or at u (24/3), void*/char* casts on the copy (24), the type test
// joined to `(!a || !b) &&` (24); accx/accg/retshape sweeps: nothing.
WIP_FUNC(0x5AAD10)
int TRIBE_Panel_Object::HandleIdle_5AAD10()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    M_4A1160();
    if (!active_6c)
        return 0;
    if (timeGetTime() - f85c < f860)
        return 0;
    f85c = timeGetTime();

    if (mode_864 == 2) {
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            O5AADWs* ws;
            if (p > 0 && f92c[p] != (ws = g_O5AAD_6645C4->f41c, ws->f4c[p]->f84->Get_4A2060())) {
                if (!need_redraw_38)
                    SetRedraw_20(1);
                Refresh_5AB490();
                return 0;
            }
        }
        return 0;
    }

    if ((player_850 == 0 && obj_854 != 0) || (player_850 != 0 && player_850->f1a4 != obj_854)) {
        if (player_850)
            SetObj_5A78A0(player_850->f1a4);
        else
            SetObj_5A78A0(0);
        return 0;
    }
    if (player_850 && obj_854 && obj_854->owner_0c != player_850 && obj_854->master_08->id_10 != 0x2d && obj_854->master_08->id_10 != 0x54
        && player_850->f8c->map_34->no_fog_8ece
        && player_850->f88->Get_5DDB50((int)obj_854->world_x_38, (int)obj_854->world_y_3c) != 0xf) {
        O5AADObj* o = obj_854;
        if (o->master_08->type_04 < 0x32 || !o->b160 || !(g_O5AAD_772210 & o->f15c)) {
            player_850->Select_4AD860(o);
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
    if (obj_854) {
    if (obj_854->owner_0c != owner_920) {
        a = 1; b = 1;
    } else if (obj_854->sel_group_37 != sel_group_91c) {
        a = 1; b = 1;
    } else if (obj_854->master_08 != master_868) {
        a = 1; b = 1;
    } else if (obj_854->Get_52C6A0() != w880) {
        a = 1; b = 1;
    } else if (obj_854->attribute_amount_held_44 != attribute_amount_held_874) {
        a = 1;
        if (obj_854->attribute_amount_held_44 == 0.0f || attribute_amount_held_874 == 0.0f)
            b = 1;
    } else if (obj_854->attribute_type_held_4c != attribute_type_held_870 || obj_854->hp_30 != hp_88c || obj_854->master_08->line_of_sight_2c != line_of_sight_910) {
        a = 1;
    }

    if (obj_854->master_08->type_04 >= 0x46 && obj_854->master_08->type_04 != 0xf) {
        if (!b && obj_854->v_164() != b928) {
            b = 1;
            goto tail;
        }
        if (!a) {
            obj_854->v_340(&s0, &s1);
            if (s0 != w890) a = 1;
            else {
                obj_854->v_35c(&s0, &s1);
                if (s0 != w892) a = 1;
                else {
                    obj_854->v_344(&s0, &s1);
                    if (s0 != w894) a = 1;
                    else {
                        obj_854->v_348(&r0, &r1);
                        if (r0 != f898) a = 1;
                        else {
                            obj_854->v_34c(&r0, &r1);
                            if (r0 != f89c) a = 1;
                            else if (obj_854->master_08->type_04 == 0x50 && obj_854->b1b5 != b955) a = 1;
                        }
                    }
                }
            }
        }
        if (!b) {
            O5AADObj* o = obj_854;
            if (o->master_08->type_04 == 0x50 && (o->b1ec != b956 || o->w1ee != w958)) {
                b = 1;
                goto tail;
            }
            if (o->owner_0c == player_850 && o->Order_52BDA0() && b954 != obj_854->Order_52BDA0()->b169) {
                b = 1;
                goto tail;
            }
            if (obj_854->group_id_78 != group_id_95c) {
                b = 1;
                goto tail;
            }
            if (obj_854->master_08->cls_16 != cls_964) {
                b = 1;
                goto tail;
            }
        }
    }

    if (!a) {
        O5AADObj* o = obj_854;
        TRIBE_Master_Building_Object* t = o->master_08;
        if (t->type_04 >= 0x1e && g_O5AAD_6645C4->f1dc == 0x14 && g_O5AAD_6645C4->f1498) {
            if (o->facet_35 != facet_90a || t->outline_x_b8 != f90c)
                a = 1;
        }
    }
    if (!a || !b) {
        O5AADObj** pu = &obj_854;
        if ((*pu)->master_08->type_04 == 0x50) {
            O5AADObj* u = obj_854;
            if (u->object_state_48 != object_state_878) {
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
                O5AADObj* o = obj_854;
                if (o->owner_0c == player_850 && (o->master_08->id_10 == 0x32 || o->master_08->id_10 == 0xc7)) {
                    O5AADHit* h = u->f130->CurrentAction_406170();
                    if (h) {
                        float r = h->f2c;
                        if (f950 != (int)(r + obj_854->attribute_amount_held_44 + 0.5f))
                            a = 1;
                    }
                }
            }
            if (!a || !b) {
                O5AADObj* o = obj_854;
                if (o->master_08->id_10 == 0x52 && o->owner_0c == player_850) {
                    float v = player_850->fa8->fc;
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
    if (!need_redraw_38)
        SetRedraw_20(1);
    Refresh_5AB490();
    if (g_O5AAD_6645C4->f1d8 != 7 && Contains_CC(((O5AADScr*)parent_40)->f12d8, ((O5AADScr*)parent_40)->f12dc))
        ((O5AADScr*)parent_40)->Redraw_4E00D0();
    if (b)
        ((O5AADScr*)parent_40)->v_0c4(this, 1, 0, 0);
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
void TRIBE_Panel_Object::Refresh_5AB490()
{
#ifndef MATCHED_NATIVE
    if (mode_864 == 2) {
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            if (p > 0 && p < g_O5AAD_6645C4->f41c->w48)
                f92c[p] = g_O5AAD_6645C4->f41c->f4c[p]->f84->Get_4A2060();
        }
        return;
    }
    if (!obj_854)
        return;
    short s1;
    float r1;
    sel_group_91c = obj_854->sel_group_37;
    master_868 = obj_854->master_08;
    attribute_type_held_870 = obj_854->attribute_type_held_4c;
    attribute_amount_held_874 = obj_854->attribute_amount_held_44;
    hp_88c = obj_854->hp_30;
    w880 = obj_854->Get_52C6A0();
    line_of_sight_910 = obj_854->master_08->line_of_sight_2c;
    owner_920 = obj_854->owner_0c;
    if (obj_854->master_08->type_04 >= 0x46 && obj_854->master_08->type_04 != 0xf) {
        b928 = obj_854->v_164();
        obj_854->v_340(&w890, &s1);
        obj_854->v_340(&w892, &s1);
        obj_854->v_344(&w894, &s1);
        obj_854->v_348(&f898, &r1);
        obj_854->v_34c(&f89c, &r1);
        if (obj_854->Order_52BDA0())
            b954 = obj_854->Order_52BDA0()->b169;
        else
            b954 = 0;
        if (obj_854->master_08->type_04 == 0x50) {
            b955 = obj_854->b1b5;
            b956 = obj_854->b1ec;
            w958 = obj_854->w1ee;
        }
        group_id_95c = obj_854->group_id_78;
        cls_964 = obj_854->master_08->cls_16;
    }
    if (obj_854->master_08->type_04 >= 0x1e) {
        facet_90a = obj_854->facet_35;
        f90c = obj_854->fb8;
    }
    if (obj_854->master_08->type_04 == 0x50) {
        O5AADObj* o = obj_854;
        object_state_878 = o->object_state_48;
        f87c = (float)o->Hp_52F7A0();
        o->v_36c(&w8a0, &w8a2, &w8a4, 0, 0);
        if (w8a0 != 0x67 && w8a0 != 0x66 && w8a0 != 0x7b && w8a0 != 0x7c && w8a0 != 0x7d
            && o->Busy_531380(&w8a2, &w8a4))
            w8a0 = 0x66;
        O5AADPlr* pl = player_850;
        f914 = (int)pl->fa8->f2c;
        f918 = (int)pl->fa8->f10;
        if (obj_854->owner_0c == pl && (obj_854->master_08->id_10 == 0x32 || obj_854->master_08->id_10 == 0xc7)) {
            O5AADHit* h = o->f130->CurrentAction_406170();
            if (h) {
                float t = h->f2c;
                t += obj_854->attribute_amount_held_44;
                f950 = (int)(t + 0.5f);
            }
        }
    }
    f960 = player_850->fa8->fc;
#endif
}

// 0x5AB7C0 — TRIBE_Panel_Object slot +0x94: only in game modes 4/6/7, probe the
// records for (a1,a2); a hit stores it at +0x82C, redraws, plays the sound at
// the game's +0x1D8 sound array entry 1, captures the mouse and returns 1.
MATCH_FUNC(0x5AB7C0)
int TRIBE_Panel_Object::MouseDown_5AB7C0(int a1, int a2, int a3, int a4)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7)
        return 0;
    int r = HitRecord_5ABD90(a1, a2);
    pressed_82c = r;
    if (r == -1)
        return 0;
    hover_found_830 = 1;
    SetRedraw_20(1);
    C_cluster_520720* snd = (C_cluster_520720*)g_game_6645c4->Sound_41F6E0(1);
    if (snd)
    {
        if (snd->IsPlaying_520C40())
            snd->Stop_520BA0();
        snd->Play_520A80(1);
    }
    CaptureMouse_4A1C70();
    return 1;
}

// 0x5ABD60 — TRIBE_Panel_Object: drop the selected +0x82C record when its +0x148
// table byte has been cleared, then detach from the panel system.
MATCH_FUNC(0x5ABD60)
void TRIBE_Panel_Object::M_5ABD60()
{
    if (pressed_82c == -1)
        return;
    if (rec[pressed_82c].b28)
        return;
    pressed_82c = -1;
    Hook_4A1CD0();
}

// 0x5ABD90 — TRIBE_Panel_Object: scan the 0x29 +0x120 records backwards for the
// first flagged rect containing (a1,a2); return its index, else -1.
MATCH_FUNC(0x5ABD90)
int TRIBE_Panel_Object::HitRecord_5ABD90(int a1, int a2)
{
    int rect[4];
    for (int i = 0x28; i >= 0; i--)
    {
        if (rec[i].b28 == 1)
        {
            rect[0] = x_0c + rec[i].f0;
            rect[1] = y_10 + rec[i].f4;
            rect[2] = rec[i].f8 + rect[0] - 1;
            rect[3] = rec[i].fc + rect[1] - 1;
            if (M_4A1D50(a1, a2, rect))
                return i;
        }
    }
    return -1;
}

// 0x5AB860 — TRIBE_Panel_Object: probe the records for (a1,a2); when the found index
// differs from the tracked +0x82C one, redraw via slot +0x20 and store the
// "found current" flag at +0x830.
MATCH_FUNC(0x5AB860)
int TRIBE_Panel_Object::Hover_5AB860(int a1, int a2, int a3, int a4)
{
    int eq = HitRecord_5ABD90(a1, a2) == pressed_82c;
    if (hover_found_830 != eq)
    {
        SetRedraw_20(1);
        hover_found_830 = eq;
    }
    return 1;
}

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
WIP_FUNC(0x5AB8B0)
int TRIBE_Panel_Object::MouseUp_5AB8B0(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    Hook_4A1CD0();
    T5AB8B0Game* g = g_5AB8B0_6645C4;
    int mode = g->f1d8;
    if (mode != 4 && mode != 6 && mode != 7)
        return 1;
    if (pressed_82c == -1)
        return 1;
    if (!hover_found_830) {
        pressed_82c = -1;
        return 1;
    }
    switch (rec[pressed_82c].f20) {
    case -3: {
        char kind;
        if (a4 && a3)
            kind = 6;
        else if (a3)
            kind = 5;
        else kind = a4 ? 4 : 3;
        ((T5AB8B0Cmd*)g->world_41c->sim_68)->Order_58E5E0(&obj_854, 1, -1.0f, -1.0f, kind, rec[pressed_82c].f24);
        break;
    }
    case -2: {
        O5AADObj* o = ((O5AADObj*)g->world_41c->GetObject_5EA420(rec[Pressed_5AB8B0(this)].f24));
        if (!o)
            break;
        int i;
        if (a4 && a3) {
            for (i = 0; i < 0x28; i++) {
                if (rec[i].b28 && rec[i].f20 == -2) {
                    O5AADObj* p = ((O5AADObj*)g_5AB8B0_6645C4->world_41c->GetObject_5EA420(rec[i].f24));
                    if (p && (o->master_08->id_10 == p->master_08->id_10 || (o->master_08->interface_kind_97 == 3 && p->master_08->interface_kind_97 == 3)))
                        player_850->Select_4AD860(p);
                }
            }
        } else if (a3)
            player_850->Select_4AD860(o);
        else if (a4) {
            for (i = 0; i < 0x28; i++) {
                if (rec[i].b28 && rec[i].f20 == -2) {
                    O5AADObj* p = ((O5AADObj*)g_5AB8B0_6645C4->world_41c->GetObject_5EA420(rec[i].f24));
                    if (p && o->master_08->id_10 != p->master_08->id_10 && (o->master_08->interface_kind_97 != 3 || p->master_08->interface_kind_97 != 3))
                        player_850->Select_4AD860(p);
                }
            }
        } else {
            player_850->Clear_4AD800();
            player_850->Set_4AD680(o, 0);
        }
        break;
    }
    case -1:
        if (mode_864 == 1)
            SetMode_5A7920(3);
        else
            SetMode_5A7920(1);
        break;
    default:
        ((O5AADScr*)parent_40)->v_0c4(this, 2, rec[pressed_82c].f20, rec[pressed_82c].f24);
        break;
    }
    pressed_82c = -1;
    hover_found_830 = 0;
    SetRedraw_20(1);
#endif
    return 1;
}

// 0x5ABB40 — TRIBE_Panel_Object: fill record idx (rect, shape/frame, the +0x18..+0x24
// values, active) and draw its button: the frame shape (+0x114, pressed frame
// 0x25 while the press +0x82C/+0x830 is on it) at the bottom-right corner and
// top-left, then the icon `shape` frame `frame` (in player's palette),
// shifted by the press and by 1 (2 for the +0x10C shape).
MATCH_FUNC(0x5ABB40)
void TRIBE_Panel_Object::AddCell_5ABB40(int idx, int x, int y, int w, int h, TShape* shape,
                                int frame, O5AADPlr* player, int v20, int v24, int v18, int v1c)
{
    rec[idx].f0 = x;
    rec[idx].f4 = y;
    rec[idx].f8 = w;
    rec[idx].fc = h;
    rec[idx].f10 = (int)shape;
    rec[idx].f14 = frame;
    rec[idx].f20 = v20;
    rec[idx].f24 = v24;
    rec[idx].b28 = 1;
    rec[idx].f18 = v18;
    rec[idx].f1c = v1c;
    render_area_20->SetClipBounds_460740(x_0c + x, y_10 + y, x_0c + x + w - 1, y_10 + y + h - 1);
    ((TShape*)shape_114)->Draw_51EFF0(render_area_20, x_0c + x + w - 0x36, y_10 + y + h - 0x36,
                                            (pressed_82c == idx && hover_found_830 ? 1 : 0) + 0x24, 0);
    render_area_20->SetClipBounds_460740(x_0c + x, y_10 + y, x_0c + x + w - 3, y_10 + y + h - 3);
    ((TShape*)shape_114)->Draw_51EFF0(render_area_20, x_0c + x, y_10 + y,
                                            (pressed_82c == idx && hover_found_830 ? 1 : 0) + 0x24, 0);
    if (player && player->f158)
        sub_619860(player->f158->fc);
    int p = idx == pressed_82c && hover_found_830 ? 1 : 0;
    int d = 1;
    if ((int)shape == field_10c)
        d = 2;
    render_area_20->SetClipBounds_460740(x_0c + p + x + 2, y_10 + p + y + 2, x_0c + x + w - 3,
                                   y_10 + y + h - 3);
    shape->Draw_51EFF0(render_area_20, x_0c + d + p + x, y_10 + d + p + y, frame, 0);
}

// 0x5ABEA0 — TRIBE_Panel_Object: hit selector over the +0x120 records. Two fixed
// rects around the screen produce 0xA424/0xA425 (+1000 when a3); a found
// record returns its +0x18 value (+1000 when a3) and writes +0x1C to *a4;
// otherwise a +0x834 row scan returns the matching +0x838 row.
// WIP remaining: guard emits mov/test vs original cmp [0x84C],ebp; loop
// rect pointer is pushed early (stores into post-push slots) vs original
// storing rect0/1/2 first and lea/push after rect1; record found block
// rotates dest/value/base registers (orig ecx/eax/esi, ours edx/ecx/eax).
// W10: the original holds `off` (=0) in ebp and C2 reuses it for every 0
// compare/store while off is still 0 (f84c, a3==0, i=0, loop entry); ours
// has no 0-constant candidate (ralog). `i = 0`, rr-first record block, and
// compares spelled against `off` (constant-folded back): no change.
// WIP: 23 instructions differ (was 42; permute: split reassigned off in loop into off_s1). Left: guard mov/test, rect pointer push timing, record-found register rotation.
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 18 (baseline), no drop.
// Tried moving int off = 0 declaration before aa1/aa2 (18), using off in first rect[0] expression (18),
// removing int* pr = rect alias and passing rect directly in loop (18); guided_search 18 -> 18.
// 2026-12-20: a clean rewrite (no aa1/aa2/off_s1, rec[r].f1c/f18) scores 29; typed rec[r]
// in this form is still 18 (kept the cast-free reads). The original's ebp = off from the entry
// (xor ebp,ebp before the f84c compare) is never reproduced: ours sinks off to the loop.
// MATCH 2026-12-21 (wave 4, blk 18 -> 0): the row loop writes `y_10 + i * 0x14 + 0x48` (C2's strength-
// reduced IV starts from the #0 constant, which then holds ebp from the entry like the original; the
// permuter's off/off_s1 counter was the 18), and the record arm returns the +0x138 read in each arm
// after the a3 test (no v local: the original compares a3 before the load).
MATCH_FUNC(0x5ABEA0)
int TRIBE_Panel_Object::M_5ABEA0(int a1, int a2, int a3, int* a4)
{
    int aa1 = a1;
    int aa2 = a2;
    if (f84c)
    {
        int rect[4];
        rect[0] = x_0c + 0xf;
        rect[1] = y_10 + 0x15;
        rect[2] = rect[0] + 0x28;
        rect[3] = rect[1] + 0x28;
        if (M_4A1D50(aa1, aa2, rect))
            return 0xa424 + (a3 ? 0x3e8 : 0);
        rect[0] = x_0c + 0xf;
        rect[1] = y_10 + 0x3d;
        rect[2] = rect[0] + 0x27;
        rect[3] = rect[1] + 4;
        if (M_4A1D50(aa1, aa2, rect))
            return 0xa425 + (a3 ? 0x3e8 : 0);
        rect[0] = x_0c + 0x39;
        rect[1] = y_10 + 0x38;
        rect[2] = rect[0] + 0x37;
        rect[3] = rect[1] + 0xb;
        if (M_4A1D50(aa1, aa2, rect))
            return 0xa425 + (a3 ? 0x3e8 : 0);
    }
    int r = HitRecord_5ABD90(aa1, aa2);
    if (r != -1)
    {
        *a4 = *(int*)((char*)this + r * 0x2c + 0x13c);
        char* rr = (char*)this + r * 0x2c;
        if (a3 == 0)
            return *(int*)(rr + 0x138);
        return *(int*)(rr + 0x138) + 0x3e8;
    }
    for (int i = 0; i < row_count_834; i++)
    {
        int rect[4];
        rect[0] = x_0c + 0xf;
        rect[1] = y_10 + i * 0x14 + 0x48;
        rect[2] = rect[0] + 0x64;
        rect[3] = rect[1] + 0x12;
        if (M_4A1D50(aa1, aa2, rect))
        {
            if (a3)
                return rows_838[i] + 0x3e8;
            return rows_838[i];
        }
    }
    return 0;
}

// 0x5ABE20 — TRIBE_Panel_Object slot: when the +/- selection slot +0xCC accepts
// (a1,a2), publish the game's +0xB48 help value at *a5, run the record
// selector, and write its raw/masked results to *a6/*a3, then copy *a7 to
// *a4 and clear *a8. (W10: the last copy goes to *a4, an int*, not *a5: that
// logic bug was the whole "register plateau".)
MATCH_FUNC(0x5ABE20)
int TRIBE_Panel_Object::M_5ABE20(int a1, int a2, int* a3, int* a4, int* a5, int* a6, int* a7, char* a8, int a9)
{
    int aa1 = a1;
    int aa2 = a2;
    if (Contains_CC(aa1, aa2) == 0)
        return 0;
    int help = g_game_6645c4->helpMode_B48;
    *a5 = help;
    int r = M_5ABEA0(aa1, aa2, help, a7);
    *a6 = r;
    *a3 = (r == -1) ? 0 : r;
    *a4 = *a7;
    if (a8)
        *a8 = 0;
    return 1;
}

// 0x5AC070 — draw one panel cell: clip to (x, y, w, h), optionally clear it,
// draw frame of shape there (frame -1 = none), then restore the panel clip.
#include "ui/T51E7F0Entry.hpp"
MATCH_FUNC(0x5AC070)
void TRIBE_Panel_Object::DrawCell_5AC070(TShape* shape, short frame, int x, int y, int w, int h, char fill)
{
    int y1 = y + h - 1;
    int x1 = x + w - 1;
    render_area_20->SetClipBounds_460740(x, y, x1, y1);
    if (fill)
        render_area_20->FillRect_461490(x, y, x1, y1, 0);
    if (shape && frame != -1)
        shape->Draw_51EFF0(render_area_20, x, y, frame, 0);
    render_area_20->SetClipRect_460660(clip_rect_24);
}
