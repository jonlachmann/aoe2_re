// tribe_screen_main_menu.cpp: TU170 of the original link order (0x4EB4B0-0x4F2390), medium confidence; name: inferred: core vt:0x6251E4 TRIBE_Screen_Main_Menu.
// Classes: vt:0x6251E4 nv:0x4ECE90; "Main Menu" screen (TRIBE main menu)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4ED280.cpp, Source/ui/C_cluster_4EE210.cpp, Source/ui/C_vt6251E4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6251E4.cpp
#include "C_vt6251E4.hpp"
#include "globals.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern void __cdecl Free_5F90B0(void* p);

// The 0x6645C4 app's +0x1C game-settings object.
class T4EFD70Game {
public:
    int Get_5BFBF0();
    int Tables_464E80(char*** names, int* a2);
    void SelectCampaign_464DB0(int idx);
    void M_464FB0(int a1);
    // Inline wrapper: clearing *names inside it is what places the zero store
    // after both argument pushes (as in the original) instead of before them.
    int GetNames(char*** names, int* a2)
    {
        *names = 0;
        return Tables_464E80(names, a2);
    }
};

// The 0x6645C4 app object as used here.
class T4EFD70App {
public:
    char pad_00[4];
    unsigned char field_4;        // +0x04 current menu mode
    char pad_05[0x1c - 0x05];
    T4EFD70Game* field_1c;        // +0x1C
    char pad_20[0x9e0 - 0x20];
    int field_9e0;                // +0x9E0 profile ready

    int M_41CE60();
    int M_41F0C0(int a1);
    void M_41F5F0();
    int M_41F8A0();
    int M_421A50();
    void M_421AF0(int a1);
    void Hook_421E60();
    void SetByte_5B4550(int a1);
};

#include "ui/C_cluster_49F630.hpp"   // the 0x66EA48 screen manager

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)

// 0x4EB4B0 — the menu's constructor ("Main Menu"). It is written as the ctor of a
// separate address-suffixed class over the real base screen (ctor 0x4B9B30,
// dtor 0x4B9B50, which is the EH state-0 unwind action); the panel_ez helpers
// it calls are declared on that base. Registry: HKCR\http\shell\open\command
// gives the browser path (+0xB07) and command line (+0xA08).
#include <stdio.h>

typedef void* HKEY_;
extern "C" __declspec(dllimport) long __stdcall RegCreateKeyExA(HKEY_ key, const char* sub,
    unsigned long res, char* cls, unsigned long opt, unsigned long sam, void* sa,
    HKEY_* out, unsigned long* disp);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(HKEY_ key, const char* name,
    unsigned long* res, unsigned long* type, unsigned char* data, unsigned long* cb);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(HKEY_ key);

extern char g_vt_6251E4;
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;

#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

// Child panel interface used by the screen (vtable slots used here only).
class T6251Panel {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);                                     // +0x14
    virtual void Vt_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                       int a8, int a9, int a10, int a11, int a12, int a13);  // +0x18
    virtual void Vt_07(int x, int y, int w, int h);                 // +0x1C
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62(int id);                                     // +0xF8
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67(int a1, int a2, int a3, int a4, int a5, int a6, int a7);  // +0x10C

    void M_4A1E50(int a1, short a2);
    void SetTextColors_4BBA80(int a1, int a2);
    void SetBackground_4BBAC0(int a1, unsigned char a2);
    int M_4BD6A0(TRect* r);
    void SetNotifyIds_4AF4B0(short a1, int a2, int a3);
    void SetSound_4AF860(int a1);
    void M_4B0EA0(int a1);
    void M_5A6780();
    void M_5A67A0();
    void M_5A67B0(int a1);
    void M_5A6830(int a1);

    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC
    char pad_e0[0x174 - 0xe0];
    int field_174;                // +0x174

    void Set174(int v) { field_174 = v; }
};

// 0x624-byte button (ctor 0x5A5C50).
class T6251Button : public T6251Panel {
public:
    T6251Button(int a1, void* a2, int a3, int a4, int a5, int a6, void* a7);
    char pad_178[0x624 - 0x178];
};

// 0x244-byte picture (ctor 0x4B7F20). The name buffer and resource/flags the
// 0x4B8040 setter writes live at +0xF8/+0x1FC/+0x200/+0x204/+0x20C/+0x210/
// +0x214 are addressed as raw offsets so this declaration keeps the original
// 0x244-byte tail layout (naming them in the class changed the 4EB4B0 EH frame).
class T6251Pic : public T6251Panel {
public:
    T6251Pic();
    int M_4B8040(int a1, void* a2, int a3, int a4, int a5, int a6, char* a7,
                 int a8, int a9, int a10);
    int GetX_47DA00();
    int Get_5C07A0();
    char pad_178[0x244 - 0x178];
};

// Callees of the picture setter, matched elsewhere and called on this object.
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_pnl_pic.hpp"
class T4B81C0 {
public:
    int M_4B81C0();
};
class T51EB40 {
public:
    char Size_51EB40(int a2, int* a3, int* a4);
};

// 0x2584-byte object at +0x9F8 (ctor 0x4378D0).
class T6251Obj9F8 {
public:
    T6251Obj9F8();
    ~T6251Obj9F8();               // 0x4378C0 (empty, folded)
    char pad[0x2584];
};

// Join list at +0x9F4 (dtor 0x437BF0).
class T6251Join9F4 {
public:
    T6251Join9F4(void* net);      // 0x437B50
    ~T6251Join9F4();
    int M_437FD0(int a1, int a2); // 0x437FD0 refresh the session list
    int M_437C40();               // session count
    char* M_437C60(int i);        // session name
    int M_437CA0(int i);          // session flag (string 0x2402 prefix)
    int Get204_437CC0(int i);          // session checksum
    char* Text_437CE0(int i);        // session guid string
    struct TCommGuid* GetInst_437D00(int i); // session instance guid
    char pad_00[0x4b5a0];
};

// 0x1C-byte shape at +0xC20 (ctor 0x51E7F0).
class T6251Shape {
public:
    T6251Shape(char* name, int id);
    ~T6251Shape();                // 0x51EAE0
    char pad_00[0x14];
    unsigned char field_14;       // +0x14 loaded
    char pad_15[0x1c - 0x15];
};

struct T6251Pal {
    int f0, f4, f8;
};

class T6251App {
public:
    T6251Pal* Entry_41F6A0(int index);
    int Sound_41F6E0(int a1);
    char* M_41CE60();
    int M_4218A0(int a1);
    void Set9D0_421B60(unsigned char v);
    char pad_00[4];
    unsigned char field_04;       // +0x04
    char pad_05[0x6c - 5];
    int field_6c;                 // +0x6C
};

#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
#include "game/C_cluster_423AC0.hpp"

class T6251Reg {
public:
    char* M_4BE010(int a1, char* name);
};

extern void* g_66451c;
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)

// Base screen (ctor 0x4B9B30, dtor 0x4B9B50).
class TScreen6251 {
public:
    TScreen6251(char* name);
    ~TScreen6251();

    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetF8_4A3410(int a, int b);
    char* GetString_4A2180(int id);
    void GetString_4A2140(int id, char* buf, int len);
    int M_4A4830(void* parent, T6251Panel** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4570(void* parent, T6251Panel** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, T6251Panel** out, int id, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10, int a11);
    int M_4A3DE0(void* parent, T6251Panel** out, char* text, int id, int x, int y, int w,
                 int h, int font, int a10, int a11);
    int M_4A4CE0(void* parent, T6251Panel** out, char* text, int len, int a5, int x, int y,
                 int w, int h, int font, int a11, int a12, int a13);
    int CreateList_4A5230(void* parent, T6251Panel** out, int x, int y, int w, int h, int font);
    int M_4A55F0(T6251Panel** out, T6251Panel* list, int w);
    int CreateScrollbar_4A5640(void* parent, T6251Panel** out, int a3, int a4, int a5, int x, int y,
                 int w, int h);
    void M_4A66F0(T6251Panel* p);
    void SetInt_4A3900(int v);
    void SetInt_4A6500(T6251Panel* p);
    void Set_4A64F0();
    void M_4A6520(T6251Panel* p, int id, int a3);

    char pad_00[0xc];
    int field_c;                  // +0x0C
    char pad_10[0x20 - 0x10];
    int field_20;                 // +0x20
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC
    char pad_e0[0x328 - 0xe0];
    unsigned char field_328;      // +0x328
    unsigned char field_329;
    unsigned char field_32a;
    unsigned char field_32b;
    unsigned char field_32c;
    unsigned char field_32d;
    char pad_32e[0x7ec - 0x32e];
};

// The main-menu fields from +0x7EC, shared by the ctor/method view and the
// dtor view (0x4ED7C0) as a non-virtual second base at +0x7EC.
struct F6251E4Fields {
    int field_7ec;                // +0x7EC
    int field_7f0;
    int field_7f4;
    int field_7f8;
    T6251Panel* field_7fc;        // +0x7FC
    int field_800;
    int field_804;
    int field_808;
    T6251Button* field_80c[9];    // +0x80C
    T6251Panel* field_830[9];     // +0x830
    T6251Panel* field_854[19];    // +0x854
    T6251Panel* field_8a0;        // +0x8A0
    T6251Panel* field_8a4;
    T6251Panel* field_8a8;
    T6251Panel* field_8ac;
    T6251Panel* field_8b0;
    T6251Panel* field_8b4;
    T6251Panel* field_8b8;
    T6251Panel* field_8bc;
    T6251Panel* field_8c0;
    T6251Panel* field_8c4;
    T6251Panel* field_8c8;
    T6251Pic* field_8cc;
    T6251Panel* field_8d0;
    int field_8d4;
    T6251Panel* field_8d8;
    T6251Panel* field_8dc;
    int field_8e0;
    int field_8e4;
    T6251Panel* field_8e8;
    T6251Panel* field_8ec;
    int field_8f0;
    T6251Panel* field_8f4;
    T6251Panel* field_8f8;
    T6251Panel* field_8fc;
    T6251Panel* field_900;
    T6251Panel* field_904;
    T6251Panel* field_908;
    T6251Panel* field_90c;
    T6251Panel* field_910;
    T6251Panel* field_914;
    T6251Panel* field_918;
    T6251Panel* field_91c;
    T6251Panel* field_920;
    T6251Panel* field_924;
    T6251Panel* field_928;
    T6251Panel* field_92c;
    T6251Panel* field_930;
    T6251Panel* field_934;
    T6251Panel* field_938[4];     // +0x938 (optional, paired with +0x948)
    T6251Panel* field_948[4];     // +0x948
    T6251Panel* field_958[3];     // +0x958 (optional, paired with +0x964)
    T6251Panel* field_964[3];     // +0x964
    T6251Panel* field_970;
    T6251Panel* field_974;
    T6251Panel* field_978;
    T6251Panel* field_97c;
    T6251Panel* field_980;
    int field_984;
    T6251Panel* field_988;
    T6251Panel* field_98c;
    T6251Panel* field_990;
    T6251Panel* field_994;
    T6251Panel* field_998;
    T6251Panel* field_99c;
    T6251Panel* field_9a0;
    T6251Panel* field_9a4;
    char pad_9a8[0x9b8 - 0x9a8];
    T6251Panel* field_9b8;        // +0x9B8
    char pad_9bc[0x9e8 - 0x9bc];
    T6251Panel* field_9e8;        // +0x9E8
    T6251Panel* field_9ec;
    T6251Panel* field_9f0;
    int field_9f4;
    T6251Obj9F8* field_9f8;
    int field_9fc;
    int field_a00;
    int field_a04;
    char field_a08[0xff];         // +0xA08 browser command line
    char field_b07[0x105];        // +0xB07 browser path
    int field_c0c;
    char pad_c10[0xc18 - 0xc10];
    int field_c18;
    int field_c1c;
    T6251Shape* field_c20;
    unsigned char field_c24;
    unsigned char field_c25;
    char pad_c26[0xc2c - 0xc26];
    unsigned char field_c2c;
};

class C_vt6251E4_4EB4B0 : public TScreen6251, public F6251E4Fields {
public:
    C_vt6251E4_4EB4B0();

    void BuildResolutionPanel_4ED000();
    void BuildPanel948_4ED180();
    void BuildOptions_4ED280();
    void FillServiceList_4F0D70();
    void ActivateButtons_4ED630(int a1);
    void SetMode_4EFD70(int a1);
    void Free_4EE210();
    void M_4EE2D0();
};

extern void __cdecl sub_5F90B0(void* p);
class Td4ed7c0 {
public:
    void Other_4ed7c0();
};

// 0x4ECF80 — two virtual slots on this object (+0x10C and +0x120) guard the
// final +0xF4 call on the +0x974 subobject, gated by +0x1C90 on 0x6645C4.
class T4ECF80Sub {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061(int a1);
};
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

// 0x4ED7C0 — main-menu destructor: drop the child panels (0x4A2120), the
// service list (+0x9F8), join list (+0x9F4) and shape (+0xC20), then the
// screen base dtor 0x4B9B50.
// The vtable store must be compiler-emitted (before the EH state = 0 store),
// so the dtor view has a local vptr-carrying screen base (B4ED7C0, dtor
// 0x4B9B50) with the main-menu fields as a second base at +0x7EC.
class B4ED7C0 {
public:
    virtual void vslot_00(int a1);
    ~B4ED7C0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7ec - 4];
};
class C_vt6251E4_4ED7C0 : public B4ED7C0, public F6251E4Fields {
public:
    virtual void vslot_00(int a1);
    ~C_vt6251E4_4ED7C0();
};

// 0x4EE340 — the main menu's action handler (from, code, p1, p2): the
// multiplayer-name edit (+0x9B8) and service list (+0x9E8) store their values
// in the registry, +0x8E8 joins a selected game, and in mode 7 (options) the
// player list, profile buttons, volume sliders, speed/hint/resolution/scroll
// checkboxes act on the app; a click on one of the nine mode buttons switches
// the menu mode (0x4EFD70), on one of the sub-panel buttons runs 0x4F0480;
// +0x8A0 stops the menu sounds. Everything else goes to the base 0x4A6360.
#ifndef MATCHED_NATIVE
#include <string.h>

#include "sim/C_cluster_520CE0.hpp"
#include "types/sim/C_cluster_520120.h"
#include "types/ui/C_cluster_498E00.h"
class T4EE340App {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();         // +0x60 music on
    virtual void Vt_25();         // +0x64 music off

    void M_41CE70(int a1);
    void M_5B1CD0();
    char* M_41CE60();
    void PlaySound_4222C0(int a1, int a2, int a3);
    void M_421F60(int w, int h);
    void M_421F90(int a1);
    void M_41F5F0();

    char pad_04[0x08 - 0x04];
    int field_8;                  // +0x08 sound id
    int field_c;                  // +0x0C sound id
    char pad_10[0x1c - 0x10];
    T4EFD70Game* field_1c;        // +0x1C
    char pad_20[0x24 - 0x20];
    ProgInfo* field_24;         // +0x24
    char pad_28[0x80 - 0x28];
    C_cluster_520120* field_80;       // +0x80
    C_cluster_498E00* field_84;         // +0x84
    char pad_88[0x90 - 0x88];
    TSound_Driver* field_90;         // +0x90
    char pad_94[0x1c90 - 0x94];
    int field_1c90;               // +0x1C90
};
#define APP340 ((T4EE340App*)g_game_6645c4)

class T4EE340Ctl : public T6251Ctl {
public:
    char* M_4B32E0();
    void SetText_4B3160(char* text);
    int M_4BD5A0();
    char* GetCurLineValue_4BD490();
    int M_4BD3E0();
    int M_4BD5B0(int i);
    int M_4AF9F0();
    int FindText_4BD430(char* text);
    void SetCurLine_4BCEB0(int i);
    void AddLine_4BCF90(char* text, int a2, int a3);
};
#define CTL340(p) ((T4EE340Ctl*)(p))

class T4EE340Reg {
public:
    void WriteString_4BDFB0(int a1, char* name, char* value, int len);
    void WriteInt_4BDF50(int a1, char* name, int value);
};
#define REG340 ((T4EE340Reg*)g_66451c)

#include "sim/S58A780.hpp"   // folded: T4EE340Svc
class T4EE340Net {
public:
    S58A780* GetDisplay_422A70();
};
extern int g_chat_log_664524;

struct T6251Guid : TCommGuid {   // same 16-byte guid the comm object takes by value
};
inline int operator==(const T6251Guid& x, const T6251Guid& y)
{
    return !memcmp(&x, &y, sizeof(T6251Guid));
}
extern T6251Guid g_62e3a8;
class T4EE340Svcs {
public:
    T6251Guid M_4379E0(int i);
};

class T4EE340Join {
public:
    int M_437C40();
};

extern void __cdecl sub_4378C0(int a1, char* fmt, ...);

class T44CBD0_4EE340 {
public:
    virtual void slot_000();
    char pad_04[0x828 - 0x04];
    T44CBD0_4EE340(void* parent, char* text, int a3, int mode);
};
#include "gfx/C_vt61F900.hpp"   // the PlayerName dialog (0x44CFC0)
class T503350_4EE340 {
public:
    virtual void slot_000();
    char pad_04[0x84c - 0x04];
    T503350_4EE340();
};

class C_vt6251E4_4EE340 : public C_vt6251E4_4EB4B0 {
public:
    int Action_4EE340(T6251Panel* from, int code, int p1, int p2);
    int M_4A6360(T6251Panel* from, int code, int p1, int p2);
    void SetCurrChild_4A1DD0(T6251Panel* p);
    void LeaveSession_4ECE90();
    void M_4EE2D0();
    void SetTabRing_4F0F70(int a1);
    void HostService_4F1010();
    void JoinSession_4F1440();
    void M_4F0480(int a1);
    void Nop_4378C0();            // 0x4378C0 (empty)
};

#endif

// 0x4EDC50 — tail-call forwarder to 0x4B9BA0.
extern void sub_4B9BA0();

// 0x4EDC60 — thiscall forwarder to 0x4B9BB0.
class T4B9BB0 {
public:
    void SetActive_4B9BB0(int a1);
};

#include "sim/C_cluster_520CE0.hpp"
extern int (__stdcall *g_61C3C8)();   // timeGetTime
class T6251Slots {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);   // slot +0x14
};

// 0x4EDD40 — refresh the session list of the selected service: create the
// join object (string 0x2401 when that fails) and enumerate (0x437FD0;
// DPERR 0x88770118 or a failure drops the object), then rebuild the +0x8E8
// list from the sessions (string 0x2402 prefix for flagged ones) keeping the
// selection, or show string 0x2403. Returns whether the list is valid.

#ifndef MATCHED_NATIVE

// 0x4EE0A0 — main-menu key handler (slot +0xBC): with Ctrl, 'S' shows the CPU
// speed estimate, 'L' test-loads the game world (message 0x7D7 on failure) and
// 'C' opens the "Credits Screen" in place of the "Main Menu".
#include "ui/C_vt624614.hpp"
extern double __cdecl CpuSpeed_4BD830();

#endif

// 0x4EEC90 — mode 7 (options) sub-panel: title 0x2522, hide the other
// sub-panel controls, set the scroll-speed / sound / music sliders from the
// game settings, attach the help strings, refresh the player list
// (0x4EF0D0) and link the five-control tab ring.
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/C_vt621F6C_views.hpp"

// 0x4EEFC0 — mode 9 sub-panel: hide the title/+0x9A0/+0x8F4, show +0x8D0,
// probe the +0xB07 path, then lay out the single button +0x854 (string
// 0x2545, id 0x795E) as the only tab stop and redraw.
extern "C" long __cdecl sub_5FEB15(const char* spec, void* fd);   // _findfirst

// 0x4EF0D0 — in mode 7 refill the +0x988 list with the names 0x464E10
// returns (select the current one), enabling +0x998/+0x99C only when there
// are any, and show the app's current name in +0x8F4.
#include "ui/C_pnl_lst.hpp"
#include "gfx/T464FD0.hpp"

// 0x4EF220 — build the single-player sub-panel: hide the app's +0x24 game
// (0x421AF0/0x5B4530), title +0x8FC with string 0x251C, lay out the seven
// buttons +0x854..+0x86C in a column at x=0x1DC with their labels, ids and
// help strings, and disable (0x4F22F0) the campaign button when
// campaign\*.cpn holds only the stock camN.cpn files, the scenario button when
// the scenario dir has only aoecomb.scn/default*, and the load button when
// there is no saved game (*.gam) or recorded game (*.mgl). The enabled ones
// become the tab order (slot +0xD8), +0x854 gets the focus, then redraw.
#ifndef MATCHED_NATIVE
struct T4EF220Find {
    unsigned attrib;
    long time_create;
    long time_access;
    long time_write;
    unsigned long size;
    char name[260];               // +0x14
};
extern "C" long __cdecl _findfirst(const char* spec, T4EF220Find* fd);
extern "C" int __cdecl _findnext(long h, T4EF220Find* fd);
typedef int (__cdecl* Sprintf4EF220)(char* dst, const char* fmt, char* a1);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);

#include "sim/C_cluster_5B4530.hpp"   // folded: T4EF220App
struct T4EF220CtlState {
    char pad_00[0x6c];
    int field_6c;                 // +0x6C visible
    char pad_70[0x2c8 - 0x70];
    int field_2c8;                // +0x2C8 disabled
};

static inline int Usable_4EF220(T6251Ctl* c)
{
    return c->active_6c && !c->f_2c8;
}

#endif

// 0x4EF780 — multiplayer sub-panel: rescan the saved multiplayer games,
// clear the nine comm player slots, title 0x251D, lay out and label the four
// buttons (+0x854.., strings 0x2411..0x2414), show the service list; without
// a loadable saved game the fourth button is hidden and the third moves to
// its place. Help strings, service notify (0x4EE340), tab ring, redraw.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_438F10.hpp"
extern TSavedGameList* g_saved_game_list_66450c;
extern char g_662be0[];
#endif

// 0x4F0480 — run a main-menu sub-panel button (a1 = button index): set the
// game-mode flags and open the scenario / campaign / saved-game / editor /
// credits screens (each new screen is activated, then "Main Menu" is
// destroyed), join a multiplayer service (9: TCP/IP-aware session create via
// closedpw.exe, then "MP Setup Screen" or "Create Dialog"), or launch the
// browser command line (+0xA08).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned int __stdcall WinExec(const char* cmd, unsigned int show);
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(T6251Guid* guid);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(void* wnd, unsigned int msg,
    unsigned int wp, long lp);
typedef int (__cdecl* Sprintf4F0480)(char* dst, const char* fmt, char* a1);
extern T6251Guid g_62e3b8;
extern T6251Guid g_62e3d8;

class T4F0480App {
public:
    char* M_41CE60();
    void M_41F5F0();
    int M_41F8A0();
    void Set928_421A60(unsigned char v);
    void Set9D4_421AB0(int v);
    void Set9D8_421AC0(int v);
    void M_421AF0(int v);
    void Hook_421E60();
    void M_5B44D0(int id, char* name, int a3, int a4);
    int M_5BA080(char* name, int a2);
    void SetByte_5BB1E0(unsigned char v);
    void SetByte_5BB1F0(unsigned char v);
    void SetByte_5BB210(unsigned char v);
};
#define APP480 ((T4F0480App*)g_game_6645c4)

class T4F0480Net {
public:
    void UnlinkToLevel_42D020(int a1);
    void SetSessionName_42E1E0(char* text, int a2);
    void SetMyName_42E2F0(char* name);
    int HostSession_42E730(T6251Guid* guid, int a2, int a3);
    void SetGuid_42F0B0(T6251Guid g);
    void M_4320E0(unsigned char v);
    char pad_00[0x12dc];
    T6251Guid field_12dc;         // +0x12DC
};
#define NET480 ((T4F0480Net*)g_comm_handler_664520)

// The draw system's IDirectDraw (+0x18): slot 10 = FlipToGDISurface.
class T4F0480DD {
public:
    virtual long __stdcall s0(); virtual long __stdcall s1(); virtual long __stdcall s2();
    virtual long __stdcall s3(); virtual long __stdcall s4(); virtual long __stdcall s5();
    virtual long __stdcall s6(); virtual long __stdcall s7(); virtual long __stdcall s8();
    virtual long __stdcall s9();
    virtual long __stdcall FlipToGDISurface_28();
};
struct T4F0480Sys {
    char pad_00[0x18];
    T4F0480DD* dd;                // +0x18
    char pad_1c[0x3c - 0x1c];
    unsigned char field_3c;
    unsigned char field_3d;
};
struct T4F0480Area {
    T4F0480Sys* sys;
};
struct T4F0480Ctl {
    char pad_00[0x6c];
    int field_6c;
};

class T4F0480MP { public: T4F0480MP(); char pad[0xdbc]; };          // 0x4F4920
class T4F0480Scn { public: T4F0480Scn(); char pad[0x854]; };        // 0x51C320
class T4F0480CGame { public: T4F0480CGame(); char pad[0x98c]; };    // 0x4E8620
class T4F0480CSel { public: T4F0480CSel(); char pad[0x838]; };      // 0x4D53F0
class T4F0480Load { public: T4F0480Load(); char pad[0x800]; };      // 0x4EAB30
class T4F0480EdOpen { public: T4F0480EdOpen(); char pad[0x800]; };  // 0x51BB40
class T4F0480CEd { public: T4F0480CEd(); char pad[0x830]; };        // 0x4D3F90
class T4F0480MPLoad { public: T4F0480MPLoad(); char pad[0x808]; };  // 0x4F25D0
class T4F0480Credits { public: T4F0480Credits(); char pad[0xc28]; }; // 0x4D6120

#endif

// 0x4F0D70 — fill the +0x9E8 service list from the +0x9F8 service table:
// every valid named entry is added; the TCP/IP provider (GUID 0x62E3B8) gets
// string 0x2594 and its index in +0xC18. The entry named like the registry
// "Default Age Of Empires Multiplayer Service" value (else "") is selected.
struct G4F0D70 { unsigned long d[4]; };
class T4F0D70Svc {
public:
    int Count_437950();
    char* Name_437970(int i);
    G4F0D70 Guid_4379E0(int i);
    int Valid_437A70(int i);
};
class T4F0D70List {
public:
    void Clear_4BD5E0();
    void Add_4BCF90(char* s, int a2, int a3);
    void SetText_4BCFE0(int id, int a2);
    short FindValue_4BD400(int v);
    void SetCurLine_4BCEB0(short v);
    short M_4BD3E0();
    void MoveSelection_4B60B0(int a1, short a2, int a3);
};
class T4F0D70Reg { public: char* ReadString_4BE010(int a1, char* key); };
#include <string.h>
inline int operator==(const G4F0D70& a, const G4F0D70& b) { return !memcmp(&a, &b, sizeof(G4F0D70)); }

// 0x4B8040 sits after 0x4EB4B0 on purpose: defined earlier in the TU, VC6
// drops the constructor's EH-state stores around its call (0x4EB4B0 breaks).
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
// Field view of the picture's setter state (T6251Pic keeps raw padding, see above).
// Notes: the a5/a6 defaults are overwritten in place, and the two out values of
// 51EB40 are function-scope locals (inner-scope or &a7 forms change the slots).
struct T6251PicF {
    char pad_00[0xf8];
    char name_f8[0x104];          // +0xF8
    int field_1fc;                // +0x1FC
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    int field_20c;                // +0x20C
    char* field_210;              // +0x210
    T51EB40* field_214;           // +0x214
};

extern double g_73fac0;
extern char g_73fac8;

// 0x4F2350 — two chained helper calls.
extern void __cdecl sub_4EE2D0();

// 0x4F1010 — host a game on the selected service: the matchmaking service
// (guid 0x62E3B8) opens its 0x4477D0 dialog instead; otherwise reset the
// session, remember the service in the registry, pass the player name and
// the service guid (TCP/IP for -2 or the 0x62E3A8 guid flag +0xC25) to the
// comm object, start hosting (0x42EC50) and continue through 0x4EDD40.

// 0x4F1280 — join the named game: keep the name (+0xC2C), reset the session
// state (0x4ECE90); with a service selected, flag the game object, hand the
// service guid (TCP/IP when the selection is -2) and the name to the comm
// object and continue through 0x4EDD40.

// 0x4F1390 — join: reset the session state (0x4ECE90); with a service
// selected, flag the game object, hand the service guid (TCP/IP when the
// selection is -2) to the comm object and continue through 0x4F1C80.

// 0x4F1440 — join the session selected in the +0x8E8 list: show the status
// text (0x4C5 for the matchmaking service), restore our player name and, for
// a saved game (0x437CA0), find and load its header (0x439530/0x439C90) and
// take its player name (error 0x2F57 when it is missing); join (0x42ECB0,
// errors 0x2F52..0x2F56); for the matchmaking service remember the session
// in the registry's ten RecentGameName/Addr slots (newest last), then pass
// the session name to the comm object and wait for the launch (+0xC0C/+0xC10).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
typedef void (__cdecl* Log4F1440a)(int h, int lvl, const char* fmt, int a, int b, int c);
typedef void (__cdecl* Log4F1440b)(int h, int lvl, const char* fmt, char* a, int b);
typedef int (__cdecl* Sprintf4F1440)(char* dst, const char* fmt, int a);
// Second name for 0x4A5D40 (batch 43 trick): keeps SP5 from cross-jumping the
// two identical message-box exits.
struct Alias_4F1440 {
    void Box_4A5D40(char* t, int a2, int a3, int a4, int a5); // = TRIBE_Screen_Main_Menu::MessageBox_4A5D40
    char* Name_437C60(int i);     // = T6251Join9F4::M_437C60
};
#endif

// 0x4F1C80 — host the saved multiplayer game `a1`: show the "Join Screen"
// status text (0x4C3 for the matchmaking service), run closedpw.exe around
// hosting, load the saved header, pass the own player name and the saved
// session to the comm object and host it (0x42E730); on success open the
// "MP Setup Screen" for it, else return to the main menu (message 0x25AD
// unless cancelled).
#ifndef MATCHED_NATIVE
class T4F1C80Setup {              // local view kept: the 0x4F3460 setup-screen ctor for the new-expression EH state
public:
    T4F1C80Setup(char* name);
    char pad[0x1c24];
};
#endif

// 0x4F1F50 — slot +0x64 (WM_USER) of the main menu: 0x17C1 (lobby launch)
// opens the "MP Setup Screen", for a saved game found by its session guid
// (string 0x2418 when it is missing or unreadable); 0x17B1/0x17B3/0x17BB and
// 0x17B2 drop the session back to the main menu with message 0x2F55 / 0x25CA.
// SP5 cross-jumps the identical tails of the two `new` arms, the two 0x2418
// error boxes and the 0x17B1/0x17B2 drop paths unless one copy calls its
// callees by a second name (Alias_4F1F50).
#ifndef MATCHED_NATIVE
#include "ui/C_scr_game_views.hpp"
// Second names for callees the identical arms share (batch 43 trick): call
// targets are masked, but SP5 no longer cross-jumps the arms.
struct Alias_4F1F50
{
    void Set9BF_421710(int v);              // = RGE_Base_Game::Set9BF_421710
    int Show_49F770(const char* n, int a2); // = TPanelSystem::SetCurrentPanel_49F770
    int Kill_49F960(const char* n);         // = TPanelSystem::DestroyPanel_49F960
    void Box_4A5D40(char* t, int a2, int a3, int a4, int a5); // = MessageBox_4A5D40
    void Box_4A5CE0(int t, int a2, int a3, int a4, int a5);   // = MessageBoxId_4A5CE0
};
#define AL4F1F50(p) ((Alias_4F1F50*)(p))
#endif

#include "ui/T4A22A0.hpp"
extern void __cdecl sub_4EE210();

#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#undef AL4F1F50
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// ---- from Source/ui/C_cluster_4ED280.cpp
#include "C_cluster_4ED280.hpp"
#include "sim/C_vt62C1E0.hpp"   // structure pass 2: the global
#include "matched_mem.h"

extern int g_chat_log_664524;
extern int __cdecl sub_5FF460(char* a1, char* a2);

#include "ui/C_cluster_4AF360.hpp"
#include "ui/C_cluster_4AF870.hpp"
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)

class S4ED000Draw { public: int M_45E2C0(int w, int a2, int bpp); };

// Owner of the two pnl_btn calls made by 0x4F22F0: 0x4AF980 (set disabled)
// and 0x4AF800 (set the state's text/shadow colour pair).
class S4F22F0Btn {
public:
    void SetDisabled_4AF980(int disabled);
    void Set_4AF800(int index, int a, int b);
};

// ---- from Source/ui/C_cluster_4EE210.cpp
#include "C_cluster_4EE210.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_740690;

// ---- functions of the source files the moved code calls
double __cdecl CpuSpeed_4BD830();   // defined in Source/ui/C_vt6251E4.cpp

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
// Matched with: the vtable written as the first body statement, field stores in
// binary order, the 0x6645C4 +0x6C argument read into a local first and the
// +0x174 clear through an inline setter (both only fix VC6's register choice
// for later temps), and `rect.x1 - field_c + k` for the two x positions.
MATCH_FUNC(0x4EB4B0)
C_vt6251E4_4EB4B0::C_vt6251E4_4EB4B0() : TScreen6251("Main Menu")
{
    *(void**)this = &g_vt_6251E4;
    field_7ec = 0;
    field_7f0 = 0;
    field_7f4 = 0;
    field_7f8 = 0;
    field_7fc = 0;
    field_800 = 0;
    field_804 = 0;
    field_808 = 0;
    field_c0c = 0;
    field_8a4 = 0;
    field_8a8 = 0;
    field_8ac = 0;
    field_8b0 = 0;
    field_8b4 = 0;
    field_8b8 = 0;
    field_8bc = 0;
    field_8c0 = 0;
    field_8c4 = 0;
    field_8c8 = 0;
    field_8cc = 0;
    field_8d0 = 0;
    field_9f4 = 0;
    field_c2c = 0;
    field_9fc = -10;
    field_c18 = -1;
    field_8e8 = 0;
    field_8ec = 0;
    field_8e0 = 0;
    field_8e4 = 0;
    field_8d4 = 0;
    field_8d8 = 0;
    field_8dc = 0;
    field_8fc = 0;
    field_c20 = 0;
    field_c24 = 0xff;
    field_8f0 = 0;
    field_9b8 = 0;
    field_9e8 = 0;
    field_9ec = 0;
    field_9f0 = 0;
    field_c25 = 0;
    field_c1c = 0;
    field_a00 = 0;
    field_a04 = 0;
    field_900 = 0;
    field_904 = 0;
    field_908 = 0;
    field_90c = 0;
    field_910 = 0;
    field_914 = 0;
    field_918 = 0;
    field_91c = 0;
    field_920 = 0;
    field_924 = 0;
    field_928 = 0;
    field_92c = 0;
    field_8f4 = 0;
    field_930 = 0;
    field_934 = 0;
    field_938[3] = 0;
    field_938[2] = 0;
    field_938[1] = 0;
    field_938[0] = 0;
    field_958[2] = 0;
    field_958[1] = 0;
    field_958[0] = 0;
    field_948[3] = 0;
    field_948[2] = 0;
    field_948[1] = 0;
    field_948[0] = 0;
    field_964[2] = 0;
    field_964[1] = 0;
    field_964[0] = 0;
    field_970 = 0;
    field_974 = 0;
    field_978 = 0;
    field_97c = 0;
    field_980 = 0;
    field_988 = 0;
    field_98c = 0;
    field_8f8 = 0;
    field_9a0 = 0;
    field_9a4 = 0;

    T6251Pal* pal;
    int x;
    HKEY_ key;
    unsigned long type;
    unsigned long cb;
    TRect rect;
    unsigned long disp;
    char text[0x200];
    char data[0x100];
    char line[0x600];
    int i;

    g_comm_handler_664520->cmdLog_1610->Reset_423AC0();
    for (i = 0; i < 9; i++)
    {
        field_80c[i] = 0;
        field_830[i] = 0;
    }
    for (i = 0; i < 19; i++)
        field_854[i] = 0;

    int a6c = APP6251->field_6c;
    if (!M_4B9B60(a6c, "main", 0xc3a1, 1))
    {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetF8_4A3410(800, 600);
    field_9f8 = new T6251Obj9F8();
    pal = APP6251->Entry_41F6A0(6);
    field_c20 = new T6251Shape("main.slp", 0xc437);
    if (!field_c20 || !field_c20->field_14)
    {
        field_dc = 1;
        return;
    }

    sprintf(text, GetString_4A2180(0x3ee), g_64d4b0);
    M_4A4830(this, &field_7fc, text, 0x186, 0x1fb, 0x195, 0x5a, 10, 0, 0, 1);
    M_4A66F0(field_7fc);
    ((TRIBE_Screen_Main_Menu*)this)->M_4ECF00();
    BuildResolutionPanel_4ED000();
    BuildPanel948_4ED180();
    ((TRIBE_Screen_Main_Menu*)this)->M_4ECF80();
    BuildOptions_4ED280();

    if (!M_4A4830(this, &field_9a0, "", 0x1c2, 5, 0x144, 0x35, 0xb, 0, 0, 1))
        return;
    if (!M_4A4830(this, &field_9a4, "", 0x1b5, 0x44, 0x162, 0x18b, 0xb, 0, 0, 1))
        return;
    field_9a0->Vt_67(3, field_328, field_329, field_32a, field_32b, field_32c, field_32d);
    field_9a4->Vt_67(3, field_328, field_329, field_32a, field_32b, field_32c, field_32d);
    field_9a0->M_4A1E50(2, 0);
    field_9a4->M_4A1E50(2, 0);
    field_9a0->Vt_05(0);
    field_9a4->Vt_05(0);

    if (!M_4A3D40(this, &field_8a0, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    field_8a0->Vt_06(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);

    x = APP6251->Sound_41F6E0(0x1c);
    for (i = 0; i < 9; i++)
    {
        field_80c[i] = new T6251Button(field_20, this, x, pal->f0, pal->f4, pal->f8, field_c20);
        if (!field_80c[i] || field_80c[i]->field_dc)
        {
            field_dc = 1;
            return;
        }
        field_80c[i]->M_5A6780();
        field_80c[i]->M_4B0EA0(i + 0x1c);
    }
    for (i = 0; i < 9; i++)
    {
        M_4A4830(this, &field_830[i], "", 0, 0, 0, 0, 0xb, 1, 0, 0);
        M_4A66F0(field_830[i]);
        field_830[i]->M_4A1E50(1, 0);
    }

    field_80c[0]->SetNotifyIds_4AF4B0(0, 0, 0);
    field_80c[1]->SetNotifyIds_4AF4B0(0, 1, 0);
    field_80c[2]->SetNotifyIds_4AF4B0(0, 2, 0);
    field_80c[3]->SetNotifyIds_4AF4B0(0, 3, 0);
    field_80c[4]->SetNotifyIds_4AF4B0(0, 4, 0);
    field_80c[5]->SetNotifyIds_4AF4B0(0, 5, 0);
    field_80c[6]->SetNotifyIds_4AF4B0(0, 6, 0);
    field_80c[7]->SetNotifyIds_4AF4B0(0, 7, 0);
    field_80c[8]->SetNotifyIds_4AF4B0(0, 8, 0);
    field_80c[0]->SetSound_4AF860(x);
    field_80c[1]->SetSound_4AF860(x);
    field_80c[2]->SetSound_4AF860(x);
    field_80c[3]->SetSound_4AF860(x);
    field_80c[4]->SetSound_4AF860(x);
    field_80c[5]->SetSound_4AF860(x);
    field_80c[6]->SetSound_4AF860(x);
    field_80c[7]->SetSound_4AF860(x);
    field_80c[8]->SetSound_4AF860(x);
    field_80c[3]->M_4A1E50(1, 0);
    field_830[3]->M_4A1E50(1, 0);

    field_80c[0]->Vt_07(0x132, 7, 0x7d, 0xc5);
    field_80c[1]->Vt_07(0x102, 0xd6, 0x69, 0x88);
    field_80c[3]->Vt_07(0x64, 0xa1, 0x6d, 0x67);
    field_80c[2]->Vt_07(0xc2, 0x10f, 0x4c, 0x48);
    field_80c[4]->Vt_07(0x86, 0x24, 0x94, 0x5b);
    field_80c[6]->Vt_07(0, 0x215, 0xa2, 0x43);
    field_80c[5]->Vt_07(0, 4, 0x7d, 0xbb);
    field_80c[7]->Vt_07(0x61, 0x158, 0x64, 0x69);
    field_80c[8]->Vt_07(0x10c, 0x16c, 0x4a, 0x46);
    field_80c[0]->M_5A6830(0xa);
    field_80c[1]->M_5A6830(0xe);
    field_80c[3]->M_5A6830(0x1e);
    field_80c[2]->M_5A6830(0x1a);
    field_80c[4]->M_5A6830(0x2a);
    field_80c[6]->M_5A6830(0x2e);
    field_80c[5]->M_5A6830(0x16);
    field_80c[7]->M_5A6830(0x22);
    field_80c[8]->M_5A6830(0x12);
    field_80c[0]->M_5A67B0(0xb);
    field_80c[1]->M_5A67B0(0xf);
    field_80c[3]->M_5A67B0(0x1f);
    field_80c[2]->M_5A67B0(0x1b);
    field_80c[4]->M_5A67B0(0x2b);
    field_80c[6]->M_5A67B0(0x2f);
    field_80c[5]->M_5A67B0(0x17);
    field_80c[7]->M_5A67B0(0x23);
    field_80c[8]->M_5A67B0(0x13);
    field_80c[0]->M_5A67A0();
    field_80c[1]->M_5A67A0();
    field_80c[3]->M_5A67A0();
    field_80c[2]->M_5A67A0();
    field_80c[4]->M_5A67A0();
    field_80c[6]->M_5A67A0();
    field_80c[5]->M_5A67A0();
    field_80c[7]->M_5A67A0();
    field_80c[8]->M_5A67A0();

    field_830[0]->Vt_07(0x119, 0x15, 0xb4, 0x12);
    field_830[1]->Vt_07(0xe2, 0xe0, 0xb4, 0x12);
    field_830[3]->Vt_07(0x44, 0xab, 0xb4, 0x12);
    field_830[2]->Vt_07(0x8e, 0x116, 0xb4, 0x12);
    field_830[6]->Vt_07(0, 0x232, 0xa0, 0x12);
    field_830[5]->Vt_07(0, 0x10, 0x7f, 0x12);
    field_830[7]->Vt_07(0x3c, 0x160, 0xb4, 0x12);
    field_830[8]->Vt_07(0xd7, 0x173, 0xb4, 0x12);
    field_830[0]->Vt_62(0x251c);
    field_830[1]->Vt_62(0x251d);
    field_830[3]->Vt_62(0x2521);
    field_830[2]->Vt_62(0x2520);
    field_830[6]->Vt_62(0x2525);
    field_830[5]->Vt_62(0x251f);
    field_830[7]->Vt_62(0x2522);
    field_830[8]->Vt_62(0x251e);
    field_830[0]->SetBackground_4BBAC0(2, 0);
    field_830[1]->SetBackground_4BBAC0(2, 0);
    field_830[3]->SetBackground_4BBAC0(2, 0);
    field_830[2]->SetBackground_4BBAC0(2, 0);
    field_830[4]->SetBackground_4BBAC0(2, 0);
    field_830[6]->SetBackground_4BBAC0(2, 0);
    field_830[5]->SetBackground_4BBAC0(2, 0);
    field_830[7]->SetBackground_4BBAC0(2, 0);
    field_830[8]->SetBackground_4BBAC0(2, 0);

    SetInt_4A3900(0);
    for (i = 0; i < 19; i++)
    {
        if (!M_4A3DE0(this, &field_854[i], "", 0, 0x1c2, 0x84 + i * 0x32, 0x96, 0x28, 0, 0, 0))
            return;
        if (field_854[i])
            field_854[i]->Vt_05(0);
    }

    if (!CreateList_4A5230(this, &field_8e8, 0x1c8, 0xe1, 0x12c, 0x96, 0xb))
        return;
    if (!M_4A55F0(&field_8ec, field_8e8, 0x14))
        return;
    field_8e8->Vt_05(0);
    field_8e8->Set174(0);
    if (!CreateList_4A5230(this, &field_9e8, 0x1b1, 0x5f, 0x168, 0x46, 0xb))
        return;
    if (!M_4A55F0(&field_9ec, field_9e8, 0x14))
        return;
    field_9e8->Vt_05(0);

    if (APP6251->M_41CE60())
        strcpy(line, APP6251->M_41CE60());
    else
        line[0] = 0;
    if (REG6251->M_4BE010(1, "Default Age Of Empires MP Gamename"))
        strcpy(line, REG6251->M_4BE010(1, "Default Age Of Empires MP Gamename"));
    else
        strcpy(line, "My Game");
    if (!M_4A4CE0(this, &field_9b8, line, 0x28, 0, 0x1c8, 0x52, 0x12c, 0x17, 0xb, 1, 0, 1))
        return;
    field_9b8->Vt_05(0);

    line[0] = 0;
    M_4A4830(this, &field_9f0, line, 0xc8, 0x226, 0x12c, 0x32, 0xb, 1, 0, 0);
    field_9f0->Vt_05(0);
    M_4A4830(this, &field_8f4, "", 0x1e3, 0x1e, 0xf7, 0x12, 0xb, 1, 0, 0);
    M_4A66F0(field_8f4);
    field_8f4->Vt_05(0);
    GetString_4A2140(0x23fb, text, 0x200);
    M_4A4830(this, &field_8d8, text, 0x161, 0x3b, 0x12c, 0x32, 0xb, 1, 0, 0);
    field_8d8->Vt_05(0);
    GetString_4A2140(0x23fc, text, 0x200);
    M_4A4830(this, &field_8dc, text, 0x158, 0x46, 0x12c, 0x32, 0xb, 1, 0, 0);
    field_8dc->Vt_05(0);
    field_8dc->SetTextColors_4BBA80(0xffffff, 0xffffff);
    M_4A4830(this, &field_8fc, "", 0x1e3, 8, 0xf7, 0x18, 0, 1, 0, 0);
    M_4A66F0(field_8fc);

    if (!CreateScrollbar_4A5640(this, &field_904, 0x64, 0xa, 0x14, 0x1c2, 0x10e, 0x14, 0x64))
        return;
    if (!CreateScrollbar_4A5640(this, &field_900, 0x64, 0xa, 0x14, 0x214, 0x10e, 0x14, 0x64))
        return;
    if (!CreateScrollbar_4A5640(this, &field_908, 0x64, 0xa, 0x14, 0x26b, 0x10e, 0x14, 0x64))
        return;
    M_4A4570(this, &field_918, 0x252b, 0x1c2, 0xe6, 0x6c, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_920, 0x252c, 0x1dc, 0x10e, 0x50, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_91c, 0x252d, 0x1dc, 0x14c, 0x50, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_90c, 0x252a, 0x214, 0xe6, 0x6c, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_914, 0x252c, 0x22e, 0x10e, 0x50, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_910, 0x252d, 0x22e, 0x14c, 0x50, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_924, 0x252e, 0x26e, 0xe6, 0x6c, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_92c, 0x252f, 0x288, 0x10e, 0x50, 0x28, 0xb, 0, 0, 1);
    M_4A4570(this, &field_928, 0x2530, 0x288, 0x14c, 0x50, 0x28, 0xb, 0, 0, 1);

    M_4A3D40(this, &field_980, 0x2539, 0, 0x1c2, 0xbc, 0xd2, 0x22, 0, 0, 0);
    if (!CreateList_4A5230(this, &field_988, 0x1c2, 0x5b, 0xd2, 0x5a, 0xb))
        return;
    if (!M_4A55F0(&field_98c, field_988, 0x14))
        return;
    field_8e8->Vt_05(0);
    GetString_4A2140(0x23fd, text, 0x200);
    M_4A4830(this, &field_990, text, 0x1cc, 0x46, 0x78, 0x12, 0xb, 0, 0, 0);
    GetString_4A2140(0x23fe, text, 0x200);
    if (!M_4A3DE0(this, &field_994, text, 0, 0x298, 0x5b, 0x6e, 0x1c, 0xb, 0, 0))
        return;
    GetString_4A2140(0x23ff, text, 0x200);
    if (!M_4A3DE0(this, &field_998, text, 0, 0x298, 0x79, 0x6e, 0x1c, 0xb, 0, 0))
        return;
    GetString_4A2140(0x2400, text, 0x200);
    if (!M_4A3DE0(this, &field_99c, text, 0, 0x298, 0x97, 0x6e, 0x1c, 0xb, 0, 0))
        return;
    field_990->Vt_05(0);
    field_994->Vt_05(0);
    field_998->Vt_05(0);
    field_99c->Vt_05(0);
    ((TRIBE_Screen_Main_Menu*)this)->ShowAll_4ED360(0);
    FillServiceList_4F0D70();

    M_4A4830(this, &field_8a4, "", 0x1b4, 0x49, 0x152, 0x199, 0xa, 0, 0, 0);
    field_8a4->Vt_67(3, field_328, field_329, field_32a, field_32b, field_32c, field_32d);
    M_4A4570(this, &field_8a8, 0x2419, 0x1b8, 0x34, 0x14a, 0x32, 4, 0, 0, 1);
    sprintf(line, GetString_4A2180(0x241a), APP6251->M_4218A0(g_64d4ac));
    M_4A4830(this, &field_8ac, line, 0x1b8, 0x62, 0x14a, 0x12, 0xb, 0, 0, 0);
    GetString_4A2140(0x2424, text, 0x200);
    if (text[0] == 0)
    {
        M_4A4570(this, &field_8b0, 0x241b, 0x1b8, 0x74, 0x14a, 0x14, 0xa, 0, 0, 0);
        if (field_8b0 && field_8b0->M_4BD6A0(&rect))
        {
            field_8cc = new T6251Pic();
            if (field_8cc)
            {
                field_8cc->M_4B8040(field_20, this, rect.right - field_c + 6, 0x77, 0xf, 0xe,
                                    "circlep", 0xc4e0, 0, 1);
                sprintf(line, GetString_4A2180(0x241c), g_64d4b0);
                M_4A4830(this, &field_8b4, line,
                         field_8cc->GetX_47DA00() - field_c + field_8cc->Get_5C07A0(),
                         0x74, 0x14a, 0x14, 0xa, 0, 0, 0);
            }
        }
    }
    else
    {
        strcpy(text, GetString_4A2180(0x241b));
        strcat(text, GetString_4A2180(0x2424));
        strcat(text, " ");
        sprintf(line, GetString_4A2180(0x241c), g_64d4b0);
        strcat(text, line);
        M_4A4830(this, &field_8b0, text, 0x1b8, 0x96, 0x14a, 0x14, 0xa, 0, 0, 0);
    }
    M_4A4570(this, &field_8b8, 0x241d, 0x1b8, 0x88, 0x14a, 0x14, 0xa, 0, 0, 0);
    sprintf(line, GetString_4A2180(0x2423), g_64d4b4);
    M_4A4830(this, &field_8bc, line, 0x1b8, 0x9c, 0x14a, 0x66, 0xa, 0, 0, 1);
    M_4A4570(this, &field_8c0, 0x241e, 0x1b8, 0x107, 0x5f, 0x14, 0xa, 0, 0, 0);
    if (field_8c0 && field_8c0->M_4BD6A0(&rect))
    {
        char* pid = REG6251->M_4BE010(0, "PID");
        if (!pid)
            pid = "00000-000-0000000-00000";
        sprintf(line, "%s", pid);
        M_4A4830(this, &field_8c4, line, rect.right - field_c + 4, 0x107, 0xc8, 0x14, 0xb, 0, 0, 0);
    }
    GetString_4A2140(0x241f, line, 0x600);
    M_4A4830(this, &field_8c8, line, 0x1b8, 0x120, 0x14a, 0xdc, 0xa, 0, 0, 1);
    ActivateButtons_4ED630(0);
    g_comm_handler_664520->Set1C68_4329B0(0);
    M_4A4570(this, &field_8d0, 0x2544, 0x1cc, 0x78, 0x122, 0xc8, 0xb, 0, 0, 1);
    field_8d0->Vt_67(3, field_328, field_329, field_32a, field_32b, field_32c, field_32d);
    field_8d0->Vt_05(0);

    field_a08[0] = 0;
    field_b07[0] = 0;
    RegCreateKeyExA((HKEY_)0x80000000, "http\\shell\\open\\command", 0, 0, 0, 0xf003f, 0,
                    &key, &disp);
    type = 1;
    cb = 0xff;
    long rc = RegQueryValueExA(key, 0, 0, &type, (unsigned char*)data, &cb);
    if (key)
    {
        RegCloseKey(key);
        key = 0;
    }
    if (rc == 0)
    {
        strncpy(text, data + 1, strlen(data));
        char* q = strchr(text, '"');
        if (q)
        {
            int n = q - text + 1;
            strncpy(field_b07, text, n - 1);
            field_b07[n - 1] = 0;
        }
        char* r = strstr(data, "\"%1");
        if (r)
            *r = 0;
        char* zone = REG6251->M_4BE010(0, "Zone");
        if (zone)
            sprintf(field_a08, "%s %s", data, zone);
        else
            sprintf(field_a08, "%s %s", data, GetString_4A2180(0x2546));
    }

    M_4A4830(this, &field_8f8, "", 0x186, 0x1fa, 0x189, 0x5e, 0xb, 0, 0, 1);
    M_4A66F0(field_8f8);
    field_8f8->Vt_05(0);
    SetInt_4A6500(field_8f8);
    Set_4A64F0();
    M_4A6520(field_80c[0], 0x7918, 0x23);
    M_4A6520(field_80c[1], 0x7919, 0x23);
    M_4A6520(field_80c[3], 0x791d, 0x23);
    M_4A6520(field_80c[2], 0x791c, 0x23);
    M_4A6520(field_80c[4], 0x7920, 0x23);
    M_4A6520(field_80c[6], 0x7921, 0x23);
    M_4A6520(field_80c[5], 0x791b, 0x23);
    M_4A6520(field_80c[7], 0x791e, 0x23);
    M_4A6520(field_80c[8], 0x791a, 0x23);
    APP6251->Set9D0_421B60(0);
    SetMode_4EFD70(APP6251->field_04);
    Free_4EE210();
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
MATCH_FUNC(0x4ECE70)
TRIBE_Screen_Main_Menu* TRIBE_Screen_Main_Menu::D_4ECE70(int flags)
{
    ((Td4ed7c0*)this)->Other_4ed7c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
// 0x4ECE90 — leave the multiplayer session state: comm level 2, free the
// join list, clear the selection and the game object's mp flags.
MATCH_FUNC(0x4ECE90)
void TRIBE_Screen_Main_Menu::LeaveSession_4ECE90()
{
    g_comm_handler_664520->UnlinkToLevel_42D020(2);
    session_list_active_a00 = 0;
    T6251Join9F4* j = join_list_9f4;
    if (j) {
        j->~T6251Join9F4();
        sub_5F90B0(j);
        join_list_9f4 = 0;
    }
    field_c25 = 0;
    game_list_8e8->ClearSelection_4BD5E0();
    field_c28 = 0;
    g_game_6645c4->M_421AF0(0);
    g_game_6645c4->SetInt_5B4530(0);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
// 0x4ECF00 — the +0x934 sibling of 0x4ECF80: two slot guards on this object
// (+0x10C then +0x120), then the +0xF4 subobject call only when the deep
// +0x6645C4+0x24 object reports the word +0x8E0 equal to 2.
MATCH_FUNC(0x4ECF00)
void TRIBE_Screen_Main_Menu::M_4ECF00()
{
    if (MakePicButton_10C(this, &two_button_check_934, 0x24e, 0x1cd, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (MakeText_120(this, &two_button_label_930, 0x2538, 0x272, 0x1ca, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (g_game_6645c4->progInfo_24->mode_8e0 == 2)
            {
                ((T4ECF80Sub*)two_button_check_934)->slot_061(1);
            }
        }
    }
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
MATCH_FUNC(0x4ECF80)
void TRIBE_Screen_Main_Menu::M_4ECF80()
{
    if (MakePicButton_10C(this, &garrison_check_974, 0x24e, 0x1a7, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (MakeText_120(this, &garrison_label_970, 0x2537, 0x272, 0x1a4, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (g_game_6645c4->field_1C90 != 0)
            {
                ((T4ECF80Sub*)garrison_check_974)->slot_061(1);
            }
        }
    }
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

// 0x4ED000 — build the screen-resolution panel: title +0x938, three rows
// (label +0x93C[k] id 0x2532+k, radio +0x958[k]) at y = 401 + 30*k; group the
// radios (0x4AF400), select by the app config width (+0x8F4: 1024 -> [1],
// 1280 -> [2], else [0]) and disable (0x4F22F0) each mode 0x45E2C0 rejects.
MATCH_FUNC(0x4ED000)
void T4ED280Self::BuildResolutionPanel_4ED000()
{
    if (!Vt_72((__int16**)this, (__int16**)&resTitle_938, 0x2531, 0x1be, 0x17d,
               0xa1, 0x12, 0xb, 0, 1, 0))
        return;
    int k;
    for (k = 0; k < 3; k++)
    {
        if (!Vt_72((__int16**)this, (__int16**)&resLabels_93c[k], k + 0x2532,
                   0x1de, 0x191 + k * 0x1e, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Vt_68((__int16**)this, (__int16**)&resRadios_958[k], 0x1be,
                   0x191 + k * 0x1e, 0x1c, 0x1c, 0, 0))
            return;
    }
    for (k = 0; k < 3; k++)
        ((S4AF400*)resRadios_958[k])->SetRadioGroup_4AF400((int*)resRadios_958, 3);
    switch (*(int*)(*(char**)((char*)g_game_6645c4 + 0x24) + 0x8f4))
    {
    case 0x400:
        ((C_cluster_4AF870*)resRadios_958[1])->SelectRadio_4AF870();
        break;
    case 0x500:
        ((C_cluster_4AF870*)resRadios_958[2])->SelectRadio_4AF870();
        break;
    default:
        ((C_cluster_4AF870*)resRadios_958[0])->SelectRadio_4AF870();
        break;
    }
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x320, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[0], 1);
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x400, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[1], 1);
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x500, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[2], 1);
}

// 0x4ED180 — build the +0x948 panel: a +0x120 call for the title, then three
// rows (label +0x94C[k] with id 0x253A+k, button +0x964[k] via +0x110) at
// y = 270 + 30*k, bailing on the first failure. Then 0x4AF400(&+0x964, 3) on
// each button and select one by the 0x6645C4 app's 0x421FB0 value (1 -> [2],
// 2 -> [1], 3/default -> [0]) through 0x4AF870. Returns void (eax garbage).
// Matched with a `k < 3` index loop (VC6 rewrites the test to y < 0x168) and
// separate `case 3` / `default` bodies (the cross-jumped `dec eax`).
MATCH_FUNC(0x4ED180)
void T4ED280Self::BuildPanel948_4ED180()
{
    if (!Vt_72((__int16**)this, (__int16**)&field_948, 0x253d, 0x2bc, 0xe6,
               0x62, 0x28, 0xb, 0, 1, 1))
        return;
    int k;
    for (k = 0; k < 3; k++)
    {
        if (!Vt_72((__int16**)this, (__int16**)&field_94c[k], k + 0x253a,
                   0x2da, 0x10e + k * 0x1e, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Vt_68((__int16**)this, (__int16**)&field_964[k], 0x2bc,
                   0x10e + k * 0x1e, 0x1c, 0x1c, 0, 0))
            return;
    }
    for (k = 0; k < 3; k++)
        ((S4AF400*)field_964[k])->SetRadioGroup_4AF400((int*)field_964, 3);
    switch (((RGE_Base_Game*)g_game_6645c4)->Get_421FB0())
    {
    case 1:
        ((C_cluster_4AF870*)field_964[2])->SelectRadio_4AF870();
        break;
    case 2:
        ((C_cluster_4AF870*)field_964[1])->SelectRadio_4AF870();
        break;
    case 3:
        ((C_cluster_4AF870*)field_964[0])->SelectRadio_4AF870();
        break;
    default:
        ((C_cluster_4AF870*)field_964[0])->SelectRadio_4AF870();
        break;
    }
}

// 0x4ED280 — dispatch the object's +0x10C slot (this, &field_97c, 0x24E,
// 0x181, 0x1C, 0x1C, 0, 0); when nonzero dispatch +0x120 (this, &field_978,
// 0x2536, 0x272, 0x17E, 0x9E, 0x26, 0xB, 0, 1, 1); when nonzero require the
// 0x664524 global, run its 0x422A70 entry, then the 0x58A800 entry on the
// result; only when that entry returns zero call the +0x97C object's +0xF4
// slot with 1.
MATCH_FUNC(0x4ED280)
void T4ED280Self::BuildOptions_4ED280()
{
    if (Vt_67((int)this, (int*)&field_97c, 0x24E, 0x181, 0x1C, 0x1C, 0, 0) == 0)
        return;
    if (Vt_72((__int16**)this, (__int16**)field_978, 0x2536, 0x272, 0x17E, 0x9E, 0x26, 0xB,
              0, 1, 1) == 0)
        return;
    T4ED280Global* g = ((T4ED280Global*)ADDR(g_chat_log_664524));
    if (g == 0)
        return;
    int r = g->GetDisplay_422A70();
    if (r == 0)
        return;
    if (((T4ED280Bulk*)r)->M_58A800() != 0)
        return;
    ((T4ED280Obj*)field_97c)->SetState_F4(1);
}

// 0x4ED310 — pass a1 to slot +0x14 of the +0x990, +0x988, +0x994, +0x998
// and +0x99C controls (in that order, no null checks).
MATCH_FUNC(0x4ED310)
void T4ED280Self::ActivateGroup_4ED310(int a1)
{
    field_990->SetActive_14(a1);
    field_988->SetActive_14(a1);
    field_994->SetActive_14(a1);
    field_998->SetActive_14(a1);
    field_99c->SetActive_14(a1);
}

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
// 0x4ED360 — show/hide (slot +0x14) every main-menu child panel with a1, then
// reset the text colour (0x4BBA80: 0xFAFAFA, 0) of the label panels. The
// +0x938/+0x958 rows and +0x980 are optional; +0x990 is recoloured twice.
MATCH_FUNC(0x4ED360)
void TRIBE_Screen_Main_Menu::ShowAll_4ED360(int a1)
{
    int i;

    ((T6251Ctl*)slider_900)->SetActive_14(a1);
    ((T6251Ctl*)slider_904)->SetActive_14(a1);
    ((T6251Ctl*)slider_908)->SetActive_14(a1);
    sound_label_90c->SetActive_14(a1);
    sound_off_910->SetActive_14(a1);
    sound_high_914->SetActive_14(a1);
    music_label_918->SetActive_14(a1);
    music_off_91c->SetActive_14(a1);
    music_high_920->SetActive_14(a1);
    scroll_label_924->SetActive_14(a1);
    scroll_slow_928->SetActive_14(a1);
    scroll_fast_92c->SetActive_14(a1);
    two_button_label_930->SetActive_14(a1);
    two_button_check_934->SetActive_14(a1);
    for (i = 0; i < 4; i++) {
        if (field_938[i])
            field_938[i]->SetActive_14(a1);
        if (field_948[i])
            field_948[i]->SetActive_14(a1);
    }
    for (i = 0; i < 3; i++) {
        if (display_btns_958[i])
            display_btns_958[i]->SetActive_14(a1);
        if (display_btns_958[i + 3])
            display_btns_958[i + 3]->SetActive_14(a1);
    }
    garrison_label_970->SetActive_14(a1);
    garrison_check_974->SetActive_14(a1);
    field_978->SetActive_14(a1);
    voice_check_97c->SetActive_14(a1);
    if (hotkeys_btn_980)
        hotkeys_btn_980->SetActive_14(a1);
    field_990->SetActive_14(a1);
    ((T6251Ctl*)list_988)->SetActive_14(a1);
    add_name_btn_994->SetActive_14(a1);
    change_name_btn_998->SetActive_14(a1);
    delete_name_btn_99c->SetActive_14(a1);

    sound_label_90c->SetTextColor_4BBA80(0xfafafa, 0);
    sound_off_910->SetTextColor_4BBA80(0xfafafa, 0);
    sound_high_914->SetTextColor_4BBA80(0xfafafa, 0);
    music_label_918->SetTextColor_4BBA80(0xfafafa, 0);
    music_off_91c->SetTextColor_4BBA80(0xfafafa, 0);
    music_high_920->SetTextColor_4BBA80(0xfafafa, 0);
    scroll_label_924->SetTextColor_4BBA80(0xfafafa, 0);
    scroll_slow_928->SetTextColor_4BBA80(0xfafafa, 0);
    scroll_fast_92c->SetTextColor_4BBA80(0xfafafa, 0);
    two_button_label_930->SetTextColor_4BBA80(0xfafafa, 0);
    for (i = 0; i < 4; i++) {
        if (field_938[i])
            field_938[i]->SetTextColor_4BBA80(0xfafafa, 0);
        if (field_948[i])
            field_948[i]->SetTextColor_4BBA80(0xfafafa, 0);
    }
    garrison_label_970->SetTextColor_4BBA80(0xfafafa, 0);
    field_978->SetTextColor_4BBA80(0xfafafa, 0);
    field_990->SetTextColor_4BBA80(0xfafafa, 0);
    field_990->SetTextColor_4BBA80(0xfafafa, 0);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

// 0x4ED630 — +0x8A4 button gets slot +0x14 with 0, the ten +0x8A8.. buttons
// with a1; then +0x8A8..+0x8C8 (nine) get colour 0xFAFAFA through 0x4BBA80.
MATCH_FUNC(0x4ED630)
void T4ED280Self::ActivateButtons_4ED630(int a1)
{
    if (buttons_8a4[0])
        buttons_8a4[0]->SetActive_14(0);
    if (buttons_8a4[1])
        buttons_8a4[1]->SetActive_14(a1);
    if (buttons_8a4[2])
        buttons_8a4[2]->SetActive_14(a1);
    if (buttons_8a4[3])
        buttons_8a4[3]->SetActive_14(a1);
    if (buttons_8a4[4])
        buttons_8a4[4]->SetActive_14(a1);
    if (buttons_8a4[5])
        buttons_8a4[5]->SetActive_14(a1);
    if (buttons_8a4[6])
        buttons_8a4[6]->SetActive_14(a1);
    if (buttons_8a4[7])
        buttons_8a4[7]->SetActive_14(a1);
    if (buttons_8a4[8])
        buttons_8a4[8]->SetActive_14(a1);
    if (buttons_8a4[9])
        buttons_8a4[9]->SetActive_14(a1);
    if (buttons_8a4[10])
        buttons_8a4[10]->SetActive_14(a1);
    if (buttons_8a4[1])
        buttons_8a4[1]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[2])
        buttons_8a4[2]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[3])
        buttons_8a4[3]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[4])
        buttons_8a4[4]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[5])
        buttons_8a4[5]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[6])
        buttons_8a4[6]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[7])
        buttons_8a4[7]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[8])
        buttons_8a4[8]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[9])
        buttons_8a4[9]->SetTextColors_4BBA80(0xfafafa, 0);
}

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4ED7C0)
C_vt6251E4_4ED7C0::~C_vt6251E4_4ED7C0()
{
    int i;

    ((C_vt6251E4_4EB4B0*)this)->M_4EE2D0();
    Destroy_4A2120(&field_7ec);
    Destroy_4A2120(&field_7f0);
    Destroy_4A2120(&field_7f4);
    Destroy_4A2120(&field_7fc);
    Destroy_4A2120(&field_800);
    Destroy_4A2120(&field_804);
    Destroy_4A2120(&field_808);
    Destroy_4A2120(&field_7f8);
    Destroy_4A2120(&field_8a4);
    Destroy_4A2120(&field_8a8);
    Destroy_4A2120(&field_8ac);
    Destroy_4A2120(&field_8b0);
    Destroy_4A2120(&field_8b4);
    Destroy_4A2120(&field_8b8);
    Destroy_4A2120(&field_8bc);
    Destroy_4A2120(&field_8c0);
    Destroy_4A2120(&field_8c4);
    Destroy_4A2120(&field_8c8);
    Destroy_4A2120(&field_8cc);
    Destroy_4A2120(&field_8d0);
    Destroy_4A2120(&field_8a0);
    delete field_9f8;
    for (i = 0; i < 9; i++) {
        Destroy_4A2120(&field_80c[i]);
        Destroy_4A2120(&field_830[i]);
    }
    for (i = 0; i < 19; i++)
        Destroy_4A2120(&field_854[i]);
    Destroy_4A2120(&field_934);
    Destroy_4A2120(&field_930);
    for (i = 0; i < 4; i++) {
        Destroy_4A2120(&field_938[i]);
        Destroy_4A2120(&field_948[i]);
    }
    for (i = 0; i < 3; i++) {
        Destroy_4A2120(&field_958[i]);
        Destroy_4A2120(&field_964[i]);
    }
    Destroy_4A2120(&field_970);
    Destroy_4A2120(&field_974);
    Destroy_4A2120(&field_978);
    Destroy_4A2120(&field_97c);
    Destroy_4A2120(&field_8e8);
    Destroy_4A2120(&field_8ec);
    Destroy_4A2120(&field_8e0);
    Destroy_4A2120(&field_8e4);
    Destroy_4A2120(&field_9e8);
    Destroy_4A2120(&field_9ec);
    Destroy_4A2120(&field_9b8);
    Destroy_4A2120(&field_9f0);
    Destroy_4A2120(&field_8f0);
    if (field_9f4) {
        delete (T6251Join9F4*)field_9f4;
        field_9f4 = 0;
    }
    Destroy_4A2120(&field_8f4);
    Destroy_4A2120(&field_8d4);
    Destroy_4A2120(&field_8d8);
    Destroy_4A2120(&field_8dc);
    if (field_c20) {
        delete field_c20;
        field_c20 = 0;
    }
    Destroy_4A2120(&field_8f8);
    Destroy_4A2120(&field_8fc);
    Destroy_4A2120(&field_900);
    Destroy_4A2120(&field_904);
    Destroy_4A2120(&field_908);
    Destroy_4A2120(&field_90c);
    Destroy_4A2120(&field_910);
    Destroy_4A2120(&field_914);
    Destroy_4A2120(&field_918);
    Destroy_4A2120(&field_91c);
    Destroy_4A2120(&field_920);
    Destroy_4A2120(&field_924);
    Destroy_4A2120(&field_928);
    Destroy_4A2120(&field_92c);
    Destroy_4A2120(&field_980);
    Destroy_4A2120(&field_990);
    Destroy_4A2120(&field_994);
    Destroy_4A2120(&field_998);
    Destroy_4A2120(&field_99c);
    Destroy_4A2120(&field_988);
    Destroy_4A2120(&field_98c);
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
MATCH_FUNC(0x4EDC50)
void __cdecl sub_4EDC50()
{
    sub_4B9BA0();
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
MATCH_FUNC(0x4EDC60)
void TRIBE_Screen_Main_Menu::M_4EDC60(int a1)
{
    ((T4B9BB0*)this)->SetActive_4B9BB0(a1);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
// 0x4EDC70 — main-menu slot: one-shot (0x740694) refresh; restart the
// music keys when active, hide the +0x7FC object, then the panel base 0x4A1160.
MATCH_FUNC(0x4EDC70)
int TRIBE_Screen_Main_Menu::M_4EDC70()
{
    if (g_in_refresh_740694 != 0)
        return 0;
    g_in_refresh_740694 = 1;
    if (field_78 != 0)
    {
        TRIBE_Game* g = g_game_6645c4;
        void* obj = g->soundManager_90;
        if (obj != 0)
        {
            int a = g->sound_08;
            int b = g->sound_0C;
            if (((TSound_Driver*)obj)->IsPlaying_5217F0(a) == 0)
                ((TSound_Driver*)obj)->Play_5215F0(b);
        }
    }
    TRIBE_Game* gm = g_game_6645c4;
    if (*(int*)((char*)field_8f8 + 0x6c) != 0)
        ((T6251Slots*)field_7fc)->Vt_05(0);
    TRIBE_Game* gt = g_game_6645c4;
    if (gt->field_200 == 0)
        gt->Hook_421EC0();
    if (menu_mode_c24 == 1 && field_c25 != 0)
    {
        unsigned int t = (unsigned int)g_61C3C8();
        if (t - clock_base_c08 > 0x1388)
            RefreshSessions_4EDD40();
    }
    g_in_refresh_740694 = 0;
    return ((TPicturePanel*)this)->M_4A1160();
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EDD40)
int TRIBE_Screen_Main_Menu::RefreshSessions_4EDD40()
{
    int ok;
    char sel[0x80];
    char line[0x80];
    char fmt[0x400];
    clock_base_c08 = (unsigned int)g_61C3C8();
    ok = 1;
    g_game_6645c4->Hook_421E60();
    g_game_6645c4->M_41F8A0();
    session_list_valid_a04 = 0;
    field_c28 = 0;
    if (g_game_6645c4->soundManager_90)
        g_game_6645c4->soundManager_90->M_5214E0();
    if (!session_list_active_a00)
    {
        join_list_9f4 = new T6251Join9F4(g_comm_handler_664520);
        if (!join_list_9f4)
        {
            GetString_4A2140(0x2401, fmt, 0x400);
            game_list_8e8->SetPicture_FC((int)fmt, 0);
            return 1;
        }
        session_list_active_a00 = 1;
        int e;
        if (field_c25)
            e = join_list_9f4->M_437FD0(0, field_c25);
        else
            e = join_list_9f4->M_437FD0(1, 0);
        if (e == 0)
            ok = 1;
        else if (e == 0x88770118)
        {
            ok = 0;
            T6251Join9F4* j = join_list_9f4;
            if (j)
            {
                j->~T6251Join9F4();
                sub_5F90B0(j);
                join_list_9f4 = 0;
            }
            session_list_active_a00 = 0;
            field_c25 = 0;
        }
        else
        {
            field_c25 = 0;
            ok = 0;
        }
    }
    else if (join_list_9f4->M_437FD0(0, field_c25))
    {
        ok = 0;
        T6251Join9F4* j = join_list_9f4;
        if (j)
        {
            j->~T6251Join9F4();
            sub_5F90B0(j);
            join_list_9f4 = 0;
        }
        session_list_active_a00 = 0;
        field_c25 = 0;
    }
    if (g_game_6645c4->soundManager_90)
        g_game_6645c4->soundManager_90->M_5214E0();
    if (ok)
    {
        sel[0] = 0;
        field_c28 = join_list_9f4->M_437C40();
        if (field_c28 > 0)
        {
            if (CTL340(game_list_8e8)->GetCurLineValue_4BD490())
                strcpy(sel, CTL340(game_list_8e8)->GetCurLineValue_4BD490());
            game_list_8e8->ClearSelection_4BD5E0();
            for (int i = 0; i < field_c28; i++)
            {
                if (join_list_9f4->M_437CA0(i))
                {
                    GetString_4A2140(0x2402, fmt, 0x400);
                    sprintf(line, "%s %s", fmt, join_list_9f4->M_437C60(i));
                }
                else
                    sprintf(line, "%s", join_list_9f4->M_437C60(i));
                CTL340(game_list_8e8)->AddLine_4BCF90(line, 0, 0);
            }
        }
        else
        {
            GetString_4A2140(0x2403, fmt, 0x400);
            if (field_c25)
                game_list_8e8->SetPicture_FC((int)fmt, 0);
            else
                game_list_8e8->SetPicture_FC((int)g_662be0, 0);
        }
        if (sel[0])
        {
            int k = CTL340(game_list_8e8)->FindText_4BD430(sel);
            if (k != -1)
                CTL340(game_list_8e8)->SetCurLine_4BCEB0(k);
        }
    }
    else
        field_c25 = 0;
    session_list_valid_a04 = 1;
    return ok;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EE0A0)
int TRIBE_Screen_Main_Menu::Key_4EE0A0(int key, int a2, int alt, int ctrl, int shift)
{
    char buf[100];
    if (ctrl)
    {
        switch (key)
        {
        case 'S':
        {
            double d = CpuSpeed_4BD830();
            sprintf(buf, "%f", d);
        }
            MessageBox_4A5D40(buf, 0, 0x1c2, 0x64, 1);
            return 1;
        case 'L':
            if (g_game_6645c4->Get9B4_421850())
            {
                M_4EE2D0();
                if (!g_game_6645c4->TestLoadWorld_5B5740())
                    MessageBoxId_4A5CE0(0x7d7, 0, 0x1c2, 0x64, 1);
            }
            return 1;
        case 'C':
            M_4EE2D0();
            new TRIBE_Screen_Credits();
            SCREENS->SetCurrentPanel_49F770("Credits Screen", 0);
            SCREENS->DestroyPanel_49F960("Main Menu");
            return 1;
        }
    }
    return 0;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

// 0x4EE210 — do nothing when the +0x90 subobject is null; otherwise fill the
// +0x08/+0x0C fields with 0x521090(0x654658/0x654648, 0, 0, 8) while they equal
// -1, and when the 0x740690 one-shot flag is clear, run one update pair through
// 0x521780/0x5215F0 if the +0x84 gate object's +0x254 value is above -0x2328,
// then set 0x740690 = 1.
MATCH_FUNC(0x4EE210)
void Free_4EE210()
{
    TSound_Driver* sub = (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90;
    if (sub == 0)
        return;
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_8 == -1)
        (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8 = sub->LoadEx_521090(0x654658, 0, 0, 8);
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_c == -1)
        (((T4EE210Global*)ADDR(g_game_6645c4)))->field_c = sub->LoadEx_521090(0x654648, 0, 0, 8);
    if (g_740690 != 0)
        return;
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_84 != 0)
    {
        int v = ((T4EE210Gate*)(((T4EE210Global*)ADDR(g_game_6645c4)))->field_84)->field_254;
        if (v > -0x2328)
        {
            (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90->SetVolume_521780(
                (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8, v);
            (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90->Play_5215F0(
                (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8);
        }
    }
    g_740690 = 1;
}

// 0x4EE2D0 — clear the +0x08/+0x0C keys of the global object when its +0x90
// child exists: for each key, if 0x5217F0 accepts it release through 0x521720,
// then always release through 0x521470. After releasing the first key set +0x08
// to -1; after the second set +0x0C to -1 (both reuse one -1 register).
MATCH_FUNC(0x4EE2D0)
void sub_4EE2D0()
{
    TRIBE_Game* g = g_game_6645c4;
    TSound_Driver* child = g->soundManager_90;
    int a = g->sound_08;
    int b = g->sound_0C;
    if (child != 0)
    {
        if (child->IsPlaying_5217F0(a) != 0)
            child->Stop_521720(a);
        if (child->IsPlaying_5217F0(b) != 0)
            child->Stop_521720(b);
        child->Release_521470(a);
        g_game_6645c4->sound_08 = -1;
        child->Release_521470(b);
        g_game_6645c4->sound_0C = -1;
    }
}

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EE340)
int C_vt6251E4_4EE340::Action_4EE340(T6251Panel* from, int code, int p1, int p2)
{
    TSound_Driver* sub = APP340->field_90;
    int musicVol = 0;
    int i;

    if (from == 0)
        goto base;
    if (code == 4 && from == field_9b8)
    {
        if (strcmp(CTL340(field_9b8)->M_4B32E0(), g_662be0) == 0)
            CTL340(field_9b8)->SetText_4B3160("My Game");
        REG340->WriteString_4BDFB0(1, "Default Age Of Empires MP Gamename",
            CTL340(field_9b8)->M_4B32E0(), strlen(CTL340(field_9b8)->M_4B32E0()) + 1);
        return 1;
    }
    if (from == field_8e8 && code == 3)
    {
        if (field_9f4 && ((T4EE340Join*)field_9f4)->M_437C40() >= 1)
        {
            M_4EE2D0();
            JoinSession_4F1440();
            return 1;
        }
        return 0;
    }
    if (from == field_9e8 && code == 2)
    {
        if (field_9fc != CTL340(field_9e8)->M_4BD5A0())
        {
            if (APP340->field_90)
                APP340->field_90->M_5214E0();
            REG340->WriteString_4BDFB0(1, "Default Age Of Empires Multiplayer Service",
                CTL340(field_9e8)->GetCurLineValue_4BD490(), strlen(CTL340(field_9e8)->GetCurLineValue_4BD490()) + 1);
            SetTabRing_4F0F70(1);
            field_9fc = CTL340(field_9e8)->M_4BD5A0();
            CTL340(field_9e8)->SetActive_14(0);
            CTL340(field_9e8)->SetActive_14(1);
            LeaveSession_4ECE90();
            if (CTL340(field_9e8)->M_4BD5A0() == -2
                || (CTL340(field_9e8)->M_4BD5A0() != -1
                    && ((T4EE340Svcs*)field_9f8)->M_4379E0(CTL340(field_9e8)->M_4BD5A0()) == g_62e3a8))
            {
                SetTabRing_4F0F70(0);
                HostService_4F1010();
                return 1;
            }
        }
        goto ret1;
    }
    if (field_c24 == 7)
    {
        if (from == field_988 && (code == 3 || code == 2))
        {
            int sel = CTL340(field_988)->M_4BD5A0();
            if (sel != -1)
            {
                APP340->M_41CE70(sel);
                APP340->M_5B1CD0();
            }
            ((T6251Ctl*)field_8f4)->SetPicture_FC((int)APP340->M_41CE60(), 0);
            if (code == 3)
                new T44CBD0_4EE340(this, GetString_4A2180(0x2404), 2, -1);
            return 1;
        }
        if (from == field_994 && code == 1)
        {
            SetCurrChild_4A1DD0(field_988);
            new T44CBD0_4EE340(this, GetString_4A2180(0x240f), 1, -1);
            goto ret1;
        }
        if (from == field_998 && code == 1)
        {
            SetCurrChild_4A1DD0(field_988);
            new T44CBD0_4EE340(this, GetString_4A2180(0x2404), 2, -1);
        ret1:
            return 1;
        }
        if (from == field_99c && code == 1)
        {
            SetCurrChild_4A1DD0(field_988);
            if (APP340->field_1c->Get_5BFBF0() != -1)
            {
                T44CBD0_4EE340* dlg = new T44CBD0_4EE340(this, GetString_4A2180(0x2410), 0, -1);
                if (dlg)
                {
                    int sel = CTL340(field_988)->M_4BD3E0();
                    if (sel != -1)
                        ((TRIBE_Dialog_Player_Name*)dlg)->SetInt_44CFC0(CTL340(field_988)->M_4BD5B0(sel));
                }
            }
            return 1;
        }
        if (from == field_980 && code == 1)
        {
            new T503350_4EE340();
            SCREENS->SetCurrentPanel_49F770("Options", 0);
            return 1;
        }
        if (from == field_900 && (code == 5 || code == 0 || code == 1 || code == 3 || code == 2))
        {
            if (APP340->field_80)
            {
                APP340->field_80->M_520410(p1 * -100, 1);
                APP340->PlaySound_4222C0(4, 0, 0);
            }
            return 1;
        }
        if (from == field_904 && code == 4)
        {
            C_cluster_520120* music = APP340->field_80;
            if (music)
                musicVol = music->M_4A2060();
            if (APP340->field_84)
            {
                int vol = p1 * -100;
                APP340->field_84->SetVolume_498E00(vol, 1);
                if (music)
                    music->M_520410(musicVol, 1);
                if (sub->IsPlaying_5217F0(APP340->field_8))
                {
                    if (vol < -9000)
                        sub->SetVolume_521780(APP340->field_8, -10000);
                    else
                        sub->SetVolume_521780(APP340->field_8, p1 * -20);
                }
                else if (sub->IsPlaying_5217F0(APP340->field_c))
                {
                    if (vol < -9000)
                        sub->SetVolume_521780(APP340->field_c, -10000);
                    else
                        sub->SetVolume_521780(APP340->field_c, p1 * -20);
                }
            }
            ProgInfo* cfg = APP340->field_24;
            if (p1 >= 99)
            {
                if (cfg->sound_8a4)
                {
                    cfg->sound_8a4 = 0;
                    APP340->Vt_25();
                    return 1;
                }
            }
            else if (cfg->sound_8a4 == 0)
            {
                cfg->sound_8a4 = 1;
                REG340->WriteInt_4BDF50(1, "Music Volume", p1 * 100);
                APP340->Vt_24();
            }
            return 1;
        }
        if (from == field_908 && code == 4)
        {
            ProgInfo* cfg = APP340->field_24;
            cfg->scroll_8cc = p1 + 10;
            cfg->stepDiv_8d4 = p1 + 10;
            return 1;
        }
        if (from == field_934 && code == 1)
        {
            if (CTL340(field_934)->M_4AF9F0())
                APP340->field_24->mode_8e0 = 2;
            else
                APP340->field_24->mode_8e0 = 1;
            return 1;
        }
        if (from == field_974 && code == 1)
        {
            if (CTL340(field_974)->M_4AF9F0())
                APP340->field_1c90 = 1;
            else
                APP340->field_1c90 = 0;
            return 1;
        }
        if (from == field_97c && code == 1)
        {
            if (g_chat_log_664524)
            {
                S58A780* svc = ((T4EE340Net*)g_chat_log_664524)->GetDisplay_422A70();
                if (svc)
                {
                    if (CTL340(field_97c)->M_4AF9F0())
                    {
                        svc->M_58A7F0(0);
                        return 1;
                    }
                    svc->M_58A7F0(1);
                }
            }
            return 1;
        }
        if (code == 1 && (from == field_958[0] || from == field_958[1] || from == field_958[2]))
        {
            int w = 0;
            int h = 0;
            if (CTL340(field_958[0])->M_4AF9F0())
            {
                w = 800;
                h = 600;
            }
            else if (CTL340(field_958[1])->M_4AF9F0())
            {
                w = 1024;
                h = 768;
            }
            else if (CTL340(field_958[2])->M_4AF9F0())
            {
                w = 1280;
                h = 1024;
            }
            APP340->M_421F60(w, h);
            return 1;
        }
        if (code == 1 && (from == field_964[0] || from == field_964[1] || from == field_964[2]))
        {
            if (CTL340(field_964[0])->M_4AF9F0())
                APP340->M_421F90(3);
            else if (CTL340(field_964[1])->M_4AF9F0())
                APP340->M_421F90(2);
            else if (CTL340(field_964[2])->M_4AF9F0())
                APP340->M_421F90(1);
            return 1;
        }
    }
    if (code == 1)
    {
        for (i = 0; i < 9; i++)
            if (field_80c[i] == from)
            {
                SetMode_4EFD70(p1);
                return 1;
            }
        for (i = 0; i < 19; i++)
            if (field_854[i] == from)
            {
                M_4F0480(p1);
                return 1;
            }
    }
    if (from == field_8a0 && code == 1)
    {
        if (sub)
        {
            if (sub->IsPlaying_5217F0(APP340->field_8))
            {
                APP340->field_90->Stop_521720(APP340->field_8);
                APP340->field_90->Release_521470(APP340->field_8);
            }
            sub = APP340->field_90;
            if (sub->IsPlaying_5217F0(APP340->field_c))
            {
                APP340->field_90->Stop_521720(APP340->field_c);
                APP340->field_90->Release_521470(APP340->field_c);
            }
        }
        APP340->M_41F5F0();
        return 1;
    }
base:
    return M_4A6360(from, code, p1, p2);
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EEC90)
int TRIBE_Screen_Main_Menu::OptionsPanel_4EEC90()
{
    T6251Ctl* list[10];
    title_8fc->SetTextId_F8(0x2522);
    title_8fc->SetActive_14(1);
    ShowAll_4ED360(1);
    submenu_854[0]->SetActive_14(0);
    submenu_854[1]->SetActive_14(0);
    submenu_854[2]->SetActive_14(0);
    submenu_854[3]->SetActive_14(0);
    submenu_854[4]->SetActive_14(0);
    submenu_854[5]->SetActive_14(0);
    submenu_854[6]->SetActive_14(0);
    game_list_8e8->SetActive_14(0);
    service_list_9e8->SetActive_14(0);
    mp_name_edit_9b8->SetActive_14(0);
    field_8d8->SetActive_14(0);
    field_8dc->SetActive_14(0);
    slider_908->SetPos_4B8B20(g_game_6645c4->progInfo_24->scroll_8cc - 10);
    void* snd = g_game_6645c4->music_84;
    slider_904->SetPos_4B8B20(snd ? *(int*)((char*)snd + 0x254) / -100 : 99);
    void* mus = g_game_6645c4->soundSystem_80;
    slider_900->SetPos_4B8B20(mus ? ((TPanel*)mus)->Get_4A2060() / -100 : 99);
    SetHelp_4A6520((T6251Btn*)list_988, 0x7972, -1);
    SetHelp_4A6520((T6251Btn*)add_name_btn_994, 0x7973, -1);
    SetHelp_4A6520((T6251Btn*)change_name_btn_998, 0x7974, -1);
    SetHelp_4A6520((T6251Btn*)delete_name_btn_99c, 0x7975, -1);
    SetHelp_4A6520((T6251Btn*)slider_904, 0x79ae, -1);
    SetHelp_4A6520((T6251Btn*)slider_900, 0x79af, -1);
    SetHelp_4A6520((T6251Btn*)slider_908, 0x79b1, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[0], 0x79b2, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[1], 0x79b3, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[2], 0x79b4, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[3], 0x79ba, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[4], 0x79bb, -1);
    SetHelp_4A6520((T6251Btn*)display_btns_958[5], 0x79bc, -1);
    SetHelp_4A6520((T6251Btn*)garrison_check_974, 0x79b9, -1);
    SetHelp_4A6520((T6251Btn*)voice_check_97c, 0x79b0, -1);
    SetHelp_4A6520((T6251Btn*)two_button_check_934, 0x79b7, -1);
    SetHelp_4A6520((T6251Btn*)hotkeys_btn_980, 0x79b8, -1);
    SetCurrChild_4A1DD0(0);
    FillNameList_4EF0D0();
    list[0] = (T6251Ctl*)list_988;
    list[1] = add_name_btn_994;
    list[2] = change_name_btn_998;
    list[3] = delete_name_btn_99c;
    list[4] = hotkeys_btn_980;
    SetTabRing_D8(list, 5);
    SetCurrChild_4A1DD0((T6251Ctl*)list_988);
    return 0;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
MATCH_FUNC(0x4EEFC0)
int TRIBE_Screen_Main_Menu::ZonePanel_4EEFC0()
{
    T6251Ctl* list;
    char fd[0x118];
    title_8fc->SetActive_14(0);
    field_9a0->SetActive_14(0);
    field_8f4->SetActive_14(0);
    zone_text_8d0->SetActive_14(1);
    sub_5FEB15(text_b07, fd);
    submenu_854[0]->SetRect_1C(0x1dc, 0x168, 0x104, 0x28);
    submenu_854[0]->SetTextId_4AF720_4AF720(0, 0x2545);
    submenu_854[0]->SetNotifyIds_4AF4B0(0, 0x10, 0);
    SetHelp_4A6520((T6251Btn*)submenu_854[0], 0x795e, -1);
    submenu_854[0]->SetActive_14(1);
    if (submenu_854[0]->active_6c) {
        SetCurrChild_4A1DD0(submenu_854[0]);
        list = submenu_854[0];
        SetTabRing_D8(&list, 1);
    } else
        SetCurrChild_4A1DD0(0);
    Redraw_4A66F0(zone_text_8d0);
    return 0;
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
MATCH_FUNC(0x4EF0D0)
void TRIBE_Screen_Main_Menu::FillNameList_4EF0D0()
{
    if (menu_mode_c24 != 7)
        return;
    list_988->Clear_4BD5E0();
    int sel;
    char** names;
    RGE_Game_Info* prof = g_game_6645c4->playerProfile_1C;
    names = 0;
    int n = prof->Names_464E10(&names, &sel);
    if (!n) {
        EnableRowButton_4F22F0(change_name_btn_998, 1);
        EnableRowButton_4F22F0(delete_name_btn_99c, 1);
        return;
    }
    EnableRowButton_4F22F0(change_name_btn_998, 0);
    EnableRowButton_4F22F0(delete_name_btn_99c, 0);
    list_988->bulkAdd_174 = 1;
    int i;
    for (i = 0; i < n; i++)
        list_988->AddLine_4BCF90((int)names[i], i, 0);
    list_988->SetCurLine_4BCEB0(list_988->FindValue_4BD400(sel));
    list_988->MoveSelection_4B60B0(1, list_988->GetSelection_4BD3E0(), 1);
    for (i = 0; i < n; i++)
        sub_5F90B0(names[i]);
    sub_5F90B0(names);
    field_8f4->SetPicture_FC((int)g_game_6645c4->M_41CE60(), 0);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EF220)
int TRIBE_Screen_Main_Menu::Setup_4EF220()
{
    T6251Ctl* list[10];
    char path[100];
    T4EF220Find fd;
    long h;
    long r;
    int n;

    g_game_6645c4->M_421AF0(0);
    g_game_6645c4->SetInt_5B4530(0);
    title_8fc->SetTextId_F8(0x251c);
    title_8fc->SetActive_14(1);
    submenu_854[0]->SetRect_1C(0x1dc, 0x58, 0x104, 0x28);
    submenu_854[1]->SetRect_1C(0x1dc, 0x99, 0x104, 0x28);
    submenu_854[2]->SetRect_1C(0x1dc, 0xcb, 0x104, 0x28);
    submenu_854[3]->SetRect_1C(0x1dc, 0xfd, 0x104, 0x28);
    submenu_854[4]->SetRect_1C(0x1dc, 0x13e, 0x104, 0x28);
    submenu_854[5]->SetRect_1C(0x1dc, 0x170, 0x104, 0x28);
    submenu_854[6]->SetRect_1C(0x1dc, 0x1b1, 0x104, 0x28);
    submenu_854[0]->SetTextId_4AF720_4AF720(0, 0x2408);
    submenu_854[1]->SetTextId_4AF720_4AF720(0, 0x240a);
    submenu_854[2]->SetTextId_4AF720_4AF720(0, 0x240c);
    submenu_854[3]->SetTextId_4AF720_4AF720(0, 0x240b);
    submenu_854[4]->SetTextId_4AF720_4AF720(0, 0x240d);
    submenu_854[5]->SetTextId_4AF720_4AF720(0, 0x240e);
    submenu_854[6]->SetTextId_4AF720_4AF720(0, 0x2407);
    submenu_854[0]->SetNotifyIds_4AF4B0(0, 4, 0);
    submenu_854[1]->SetNotifyIds_4AF4B0(0, 0, 0);
    submenu_854[2]->SetNotifyIds_4AF4B0(0, 2, 0);
    submenu_854[3]->SetNotifyIds_4AF4B0(0, 1, 0);
    submenu_854[4]->SetNotifyIds_4AF4B0(0, 5, 0);
    submenu_854[5]->SetNotifyIds_4AF4B0(0, 3, 0);
    submenu_854[6]->SetNotifyIds_4AF4B0(0, 6, 0);
    submenu_854[0]->SetActive_14(1);
    submenu_854[1]->SetActive_14(1);
    submenu_854[2]->SetActive_14(1);
    submenu_854[3]->SetActive_14(1);
    submenu_854[4]->SetActive_14(1);
    submenu_854[5]->SetActive_14(1);
    submenu_854[6]->SetActive_14(1);

    ProgInfo* cfg = g_game_6645c4->progInfo_24;
    ((Sprintf4EF220)sub_5FCE14_sprintf)(path, "%s*.cpn", cfg->dir_e49);
    h = _findfirst("campaign\\*.cpn", &fd);
    r = h;
    while (r != -1)
    {
        if (strncmp(fd.name, "cam", 3) != 0 || strlen(fd.name) != 8)
            goto have_cpn;
        r = _findnext(h, &fd);
    }
    EnableRowButton_4F22F0(submenu_854[4], 1);
have_cpn:
    ((Sprintf4EF220)sub_5FCE14_sprintf)(path, "%s*.scn", cfg->dir_d44);
    h = _findfirst(path, &fd);
    if (h != -1)
    {
        for (;;) {
            if (strcmp(fd.name, "aoecomb.scn") != 0 && strncmp(fd.name, "default", 7) != 0)
                goto have_scn;
            if (_findnext(h, &fd) == -1)
                break;
        }
    }
    EnableRowButton_4F22F0(submenu_854[5], 1);
have_scn:
    ((Sprintf4EF220)sub_5FCE14_sprintf)(path, "%s*.gam", cfg->dir_b3a);
    int noGam = _findfirst(path, &fd) == -1;
    ((Sprintf4EF220)sub_5FCE14_sprintf)(path, "%s*.mgl", cfg->dir_b3a);
    if (noGam && _findfirst(path, &fd) == -1)
        EnableRowButton_4F22F0(submenu_854[6], 1);

    SetHelp_4A6520((T6251Btn*)submenu_854[0], 0x7936, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[1], 0x7937, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[2], 0x7938, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[3], 0x7939, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[4], 0x793a, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[5], 0x793b, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[6], 0x793c, -1);

    list[0] = submenu_854[0];
    list[1] = submenu_854[1];
    list[2] = submenu_854[2];
    list[3] = submenu_854[3];
    n = 4;
    if (Usable_4EF220(submenu_854[4]))
        list[n++] = submenu_854[4];
    if (Usable_4EF220(submenu_854[5]))
        list[n++] = submenu_854[5];
    if (Usable_4EF220(submenu_854[6]))
        list[n++] = submenu_854[6];
    SetTabRing_D8(list, n);
    SetCurrChild_4A1DD0(submenu_854[0]);
    SetRedraw_20(1);
    return 0;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EF780)
int TRIBE_Screen_Main_Menu::MultiplayerPanel_4EF780()
{
    T6251Ctl* list[10];
    char name[0x104];
    R439840Hdr hdr;
    int i;
    g_saved_game_list_66450c->Scan_439030();
    for (i = 0; i < 9; i++)
    {
        g_comm_handler_664520->SetPlayerState_42D5B0(i, 0);
        g_comm_handler_664520->SetName_42E360(i, g_662be0);
    }
    title_8fc->SetTextId_F8(0x251d);
    title_8fc->SetActive_14(1);
    submenu_854[0]->SetRect_1C(0x1f5, 0xb3, 0xc8, 0x28);
    submenu_854[1]->SetRect_1C(0x20e, 0x17b, 0x96, 0x28);
    submenu_854[2]->SetRect_1C(0x1c5, 0x1b4, 0x96, 0x28);
    submenu_854[3]->SetRect_1C(0x261, 0x1b4, 0x96, 0x28);
    submenu_854[0]->SetText_4AF510_4AF510(0, GetString_4A2180(0x2411));
    submenu_854[1]->SetText_4AF510_4AF510(0, GetString_4A2180(0x2412));
    submenu_854[2]->SetText_4AF510_4AF510(0, GetString_4A2180(0x2413));
    submenu_854[3]->SetText_4AF510_4AF510(0, GetString_4A2180(0x2414));
    submenu_854[0]->SetNotifyIds_4AF4B0(0, 7, 0);
    submenu_854[1]->SetNotifyIds_4AF4B0(0, 8, 0);
    submenu_854[2]->SetNotifyIds_4AF4B0(0, 9, 0);
    submenu_854[3]->SetNotifyIds_4AF4B0(0, 10, 0);
    game_list_8e8->SetActive_14(1);
    submenu_854[0]->SetActive_14(1);
    submenu_854[1]->SetActive_14(1);
    submenu_854[2]->SetActive_14(1);
    submenu_854[3]->SetActive_14(1);
    service_list_9e8->SetActive_14(1);
    field_8dc->SetActive_14(1);
    for (i = g_saved_game_list_66450c->count_E58 - 1; i >= 0; i--)
    {
        g_saved_game_list_66450c->GetName_4393A0(i, name);
        int ok = g_saved_game_list_66450c->Load_439C90(&hdr, name);
        if (hdr.field_14 && hdr.valid_18 && ok)
            goto found;
    }
    submenu_854[3]->SetActive_14(0);
    submenu_854[2]->SetRect_1C(0x20e, 0x1b4, 0x96, 0x28);
found:
    SetHelp_4A6520((T6251Btn*)service_list_9e8, 0x794a, -1);
    SetHelp_4A6520((T6251Btn*)game_list_8e8, 0x794c, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[0], 0x794b, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[1], 0x794d, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[2], 0x794e, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[3], 0x794f, -1);
    field_9fc = -10;
    Notify_C4(service_list_9e8, 2, CTL340(service_list_9e8)->M_4BD5A0(), 0);
    list[0] = service_list_9e8;
    list[1] = submenu_854[0];
    list[2] = game_list_8e8;
    list[3] = submenu_854[1];
    list[4] = submenu_854[2];
    int n = 5;
    if (submenu_854[3]->active_6c)
    {
        list[5] = submenu_854[3];
        n = 6;
    }
    SetTabRing_D8(list, n);
    SetCurrChild_4A1DD0(service_list_9e8);
    SetRedraw_20(1);
    return 0;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
// 0x4EFB00 — mode 2 sub-panel: title string 0x2520, then three buttons
// +0x854..+0x85C in a column at x=0x1DC (strings 0x242E/0x242F/0x2431, ids
// 0xB..0xD, help 0x7986..0x7988) as the tab order, focus +0x854, redraw.
MATCH_FUNC(0x4EFB00)
int TRIBE_Screen_Main_Menu::EditorPanel_4EFB00()
{
    T6251Ctl* list[12];
    title_8fc->SetTextId_F8(0x2520);
    title_8fc->SetActive_14(1);
    submenu_854[0]->SetRect_1C(0x1dc, 0x58, 0x104, 0x28);
    submenu_854[1]->SetRect_1C(0x1dc, 0x8a, 0x104, 0x28);
    submenu_854[2]->SetRect_1C(0x1dc, 0xcb, 0x104, 0x28);
    submenu_854[0]->SetTextId_4AF720_4AF720(0, 0x242e);
    submenu_854[1]->SetTextId_4AF720_4AF720(0, 0x242f);
    submenu_854[2]->SetTextId_4AF720_4AF720(0, 0x2431);
    submenu_854[0]->SetNotifyIds_4AF4B0(0, 0xb, 0);
    submenu_854[1]->SetNotifyIds_4AF4B0(0, 0xc, 0);
    submenu_854[2]->SetNotifyIds_4AF4B0(0, 0xd, 0);
    submenu_854[0]->SetActive_14(1);
    submenu_854[1]->SetActive_14(1);
    submenu_854[2]->SetActive_14(1);
    SetHelp_4A6520((T6251Btn*)submenu_854[0], 0x7986, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[1], 0x7987, -1);
    SetHelp_4A6520((T6251Btn*)submenu_854[2], 0x7988, -1);
    list[0] = submenu_854[0];
    list[1] = submenu_854[1];
    list[2] = submenu_854[2];
    SetTabRing_D8(list, 3);
    SetCurrChild_4A1DD0(submenu_854[0]);
    SetRedraw_20(1);
    return 0;
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
// 0x4EFCA0 — show the mode-4 sub-panel: the +0x9A4 text gets string 0x2524
// (slot +0xF8), is shown and moved to (0x1B5, 0x27, 0x162, 0x1A4); hide +0x8FC,
// +0x9A0 and +0x8F4; the +0x854 list control is placed at (0x212, 0x22A, 0xF0,
// 0x28), labelled 0x2523, configured, shown and reset; then 0x4ED630(1).
MATCH_FUNC(0x4EFCA0)
void TRIBE_Screen_Main_Menu::AboutPanel_4EFCA0()
{
    about_text_9a4->SetTextId_F8(0x2524);
    about_text_9a4->SetActive_14(1);
    about_text_9a4->SetRect_1C(0x1b5, 0x27, 0x162, 0x1a4);
    title_8fc->SetActive_14(0);
    field_9a0->SetActive_14(0);
    field_8f4->SetActive_14(0);
    submenu_854[0]->SetRect_1C(0x212, 0x22a, 0xf0, 0x28);
    submenu_854[0]->SetTextId_4AF720_4AF720(0, 0x2523);
    submenu_854[0]->SetNotifyIds_4AF4B0(0, 0x12, 0);
    submenu_854[0]->SetActive_14(1);
    submenu_854[0]->M_4A1E50(1, 0);
    ActivateButtons_4ED630(1);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
// 0x4EFD70 — switch the main menu to mode `mode` (0..8, 0xFF = none). Without
// a player profile (+0x1C getter == -1) modes 0/1/5/7 reset the menu and open
// the 0x44CBD0 dialog instead. Otherwise, when the mode changes: hide every
// sub-panel, reset the nine buttons and their help ids, then per mode press
// the button, build the sub-panel and record the mode (+0xC24 and app +4);
// mode 3 opens the History Screen, mode 5 finds the "cam8" campaign and opens
// the Game Mission Dialog.
// Matched with: if/else-if instead of early returns, `goto done` exits,
// case 5 written last (that puts the shared Vt_08 tail right after case 0),
// the GetNames inline wrapper, and a function defined before it in the TU
// (as the only function in a TU, VC6 copies the EH epilogue into every exit).
MATCH_FUNC(0x4EFD70)
void TRIBE_Screen_Main_Menu::SetMode_4EFD70(int mode)
{
    if (APP->field_1c->Get_5BFBF0() == -1
        && (mode == 0 || mode == 1 || mode == 5 || mode == 7))
    {
        SetMode_4EFD70(0xff);
        APP->M_41F8A0();
        new T44CBD0_44CBD0(this, GetString_4A2180(0x240f), 1, mode);
    }
    else if (menu_mode_c24 != mode)
    {
    title_8fc->SetActive_14(0);
    about_text_9a4->SetActive_14(0);
    about_text_9a4->SetRect_1C(0x1b5, 0x44, 0x162, 0x18b);
    field_8f4->SetActive_14(0);
    int i;
    for (i = 0; i < 19; i++)
        submenu_854[i]->SetActive_14(0);
    ShowAll_4ED360(0);
    ActivateGroup_4ED310(0);
    ActivateButtons_4ED630(0);
    zone_text_8d0->SetActive_14(0);
    game_list_8e8->SetActive_14(0);
    service_list_9e8->SetActive_14(0);
    mp_name_edit_9b8->SetActive_14(0);
    field_8d8->SetActive_14(0);
    field_8dc->SetActive_14(0);
    EnableRowButton_4F22F0(submenu_854[0], 0);
    for (i = 4; i < 7; i++)
        EnableRowButton_4F22F0(submenu_854[i], 0);
    if (mode != 0xff && APP->field_1c->Get_5BFBF0() != -1)
    {
        field_8f4->SetPicture_FC(APP->M_41CE60(), 0);
        field_8f4->SetActive_14(1);
    }
    single_player_btn_80c->Switch_5A67D0(0);
    multiplayer_btn_810->Switch_5A67D0(0);
    history_btn_818->Switch_5A67D0(0);
    map_editor_btn_814->Switch_5A67D0(0);
    about_btn_81c->Switch_5A67D0(0);
    exit_btn_824->Switch_5A67D0(0);
    learn_btn_820->Switch_5A67D0(0);
    options_btn_828->Switch_5A67D0(0);
    zone_btn_82c->Switch_5A67D0(0);
    Set_4A64F0();
    SetHelp_4A6520(single_player_btn_80c, 0x7918, 0x23);
    SetHelp_4A6520(multiplayer_btn_810, 0x7919, 0x23);
    SetHelp_4A6520(history_btn_818, 0x791d, 0x23);
    SetHelp_4A6520(map_editor_btn_814, 0x791c, 0x23);
    SetHelp_4A6520(about_btn_81c, 0x7920, 0x23);
    SetHelp_4A6520(exit_btn_824, 0x7921, 0x23);
    SetHelp_4A6520(learn_btn_820, 0x791b, 0x23);
    SetHelp_4A6520(options_btn_828, 0x791e, 0x23);
    SetHelp_4A6520(zone_btn_82c, 0x791a, 0x23);
    if (menu_mode_c24 == 1 && mode != 1)
    {
        field_c25 = 0;
        LeaveSession_4ECE90();
    }
    switch (mode)
    {
    case 0:
        if (APP->field_9e0 == 0)
        {
            if (APP->M_41F0C0(0) == 0)
            {
                MessageBoxId_4A5CE0(0x7d8, 0, 0x1c2, 0x64, 1);
                goto done;
            }
            APP->field_9e0 = 1;
        }
        single_player_btn_80c->Switch_5A67D0(1);
        Setup_4EF220();
        menu_mode_c24 = 0;
        APP->field_4 = 0;
        break;
    case 1:
        multiplayer_btn_810->Switch_5A67D0(1);
        MultiplayerPanel_4EF780();
        menu_mode_c24 = 1;
        APP->field_4 = 1;
        break;
    case 2:
        if (APP->field_9e0 == 0)
        {
            if (APP->M_41F0C0(0) == 0)
            {
                MessageBoxId_4A5CE0(0x7d8, 0, 0x1c2, 0x64, 1);
                goto done;
            }
            APP->field_9e0 = 1;
        }
        map_editor_btn_814->Switch_5A67D0(1);
        EditorPanel_4EFB00();
        menu_mode_c24 = 2;
        APP->field_4 = 2;
        break;
    case 3:
        menu_mode_c24 = 0xff;
        APP->field_4 = 0xff;
        history_btn_818->Switch_5A67D0(1);
        APP->Hook_421E60();
        new T4EA260_4EA260;
        SCREENS->SetCurrentPanel_49F770("History Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        goto done;
    case 4:
        about_btn_81c->Switch_5A67D0(1);
        AboutPanel_4EFCA0();
        menu_mode_c24 = 4;
        break;
    case 6:
        M_4EE2D0();
        APP->M_41F5F0();
        menu_mode_c24 = 6;
        break;
    case 7:
        options_btn_828->Switch_5A67D0(1);
        menu_mode_c24 = 7;
        APP->field_4 = 7;
        OptionsPanel_4EEC90();
        SetRedraw_20(1);
        break;
    case 8:
        zone_btn_82c->Switch_5A67D0(1);
        ZonePanel_4EEFC0();
        menu_mode_c24 = 8;
        APP->field_4 = 8;
        break;
    case 5:
    {
        menu_mode_c24 = 0xff;
        APP->field_4 = 0xff;
        learn_btn_820->Switch_5A67D0(1);
        int found = -1;
        APP->M_421A50();
        int extra;
        char** names;
        int n = APP->field_1c->GetNames(&names, &extra);
        if (n <= 0)
            break;
        for (i = 0; i < n; i++)
        {
            if (strcmp(names[i], "cam8") == 0)
            {
                found = i;
                break;
            }
        }
        for (i = 0; i < n; i++)
            Free_5F90B0(names[i]);
        Free_5F90B0(names);
        if (found == -1)
            break;
        M_4EE2D0();
        APP->M_421AF0(0);
        APP->field_1c->SelectCampaign_464DB0(found);
        APP->field_1c->M_464FB0(8);
        APP->SetByte_5B4550(8);
        APP->Hook_421E60();
        new T4E91A0_4E91A0(g_str_empty_662BE0, 0, 0, 0);
        SCREENS->SetCurrentPanel_49F770("Game Mission Dialog", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        goto done;
    }
    }
    SetRedraw_20(1);
    }
done:;
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
// Matched with: cases in body-address order, the 0x62E3B8 GUID test as an
// if/else with the 0x5B44D0 call in both arms (a ternary gives cmpsb + sbb),
// a 100-byte text buffer, and the +0x20 area read before the screen switch.
MATCH_FUNC(0x4F0480)
void C_vt6251E4_4EE340::M_4F0480(int a1)
{
    Nop_4378C0();
    switch (a1) {
    case 0:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Set9D4_421AB0(0);
        APP480->Set9D8_421AC0(0);
        APP480->Set928_421A60(0);
        APP480->SetByte_5BB1E0(0);
        APP480->SetByte_5BB210(0);
        APP480->SetByte_5BB1F0(0);
        APP480->Hook_421E60();
        new T4F0480MP;
        SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 2:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Set9D4_421AB0(0);
        APP480->Set9D8_421AC0(0);
        APP480->Set928_421A60(0);
        APP480->SetByte_5BB1E0(0);
        APP480->SetByte_5BB210(0);
        APP480->Hook_421E60();
        APP480->SetByte_5BB1F0(1);
        new T4F0480MP;
        SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 1:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Set9D4_421AB0(0);
        APP480->Set9D8_421AC0(0);
        APP480->Set928_421A60(0);
        APP480->SetByte_5BB1E0(1);
        APP480->SetByte_5BB210(0);
        APP480->SetByte_5BB1F0(0);
        APP480->Hook_421E60();
        new T4F0480MP;
        SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 3:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Set9D4_421AB0(0);
        APP480->Set9D8_421AC0(0);
        APP480->Set928_421A60(1);
        APP480->SetByte_5BB1E0(0);
        APP480->SetByte_5BB210(0);
        APP480->SetByte_5BB1F0(0);
        APP480->Hook_421E60();
        new T4F0480Scn;
        SCREENS->SetCurrentPanel_49F770("Select Scenario Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 4:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Hook_421E60();
        new T4F0480CGame;
        SCREENS->SetCurrentPanel_49F770("Campaign Game Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 5:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Hook_421E60();
        new T4F0480CSel;
        SCREENS->SetCurrentPanel_49F770("Campaign Selection Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 6:
        M_4EE2D0();
        APP480->M_421AF0(0);
        APP480->Hook_421E60();
        new T4F0480Load;
        SCREENS->SetCurrentPanel_49F770("Load Saved Game Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 11:
        M_4EE2D0();
        APP480->M_5BA080(0, 0);
        break;
    case 12:
        M_4EE2D0();
        new T4F0480EdOpen;
        SCREENS->SetCurrentPanel_49F770("Scenario Editor Open", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 13:
        M_4EE2D0();
        APP480->Hook_421E60();
        new T4F0480CEd;
        SCREENS->SetCurrentPanel_49F770("Campaign Editor Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    case 7:
        if (((T4F0480Ctl*)field_9e8)->field_6c && !field_c25 && !field_c1c)
            HostService_4F1010();
        break;
    case 8:
        if (field_9f4 && ((T4EE340Join*)field_9f4)->M_437C40() >= 1) {
            M_4EE2D0();
            JoinSession_4F1440();
        }
        break;
    case 10:
        M_4EE2D0();
        if (CTL340(field_9e8)->M_4BD5A0() != -1) {
            new T4F0480MPLoad;
            SCREENS->SetCurrentPanel_49F770("Load Multiplayer Saved Game Screen", 0);
        }
        break;
    case 9:
        M_4EE2D0();
        if (CTL340(field_9e8)->M_4BD5A0() != -1) {
            char buf[100];
            T6251Guid guid;
            LeaveSession_4ECE90();
            APP480->Hook_421E60();
            APP480->M_421AF0(1);
            if (CTL340(field_9e8)->M_4BD5A0() == -2)
                NET480->SetGuid_42F0B0(((T4EE340Svcs*)field_9f8)->M_4379E0(field_c18));
            else
                NET480->SetGuid_42F0B0(((T4EE340Svcs*)field_9f8)->M_4379E0(CTL340(field_9e8)->M_4BD5A0()));
            NET480->M_4320E0(0);
            NET480->SetMyName_42E2F0(APP480->M_41CE60());
            ((Sprintf4F0480)sub_5FCE14_sprintf)(buf, GetString_4A2180(0x2415), APP480->M_41CE60());
            NET480->SetSessionName_42E1E0(buf, 0);
            NET480->SetSessionName_42E1E0(buf, 1);
            T4F0480Area* area = (T4F0480Area*)field_20;
            SCREENS->SetCurrentPanel_49F770("Main Menu", 0);
            APP480->M_41F8A0();
            T6251Guid cur = NET480->field_12dc;
            if (cur == g_62e3b8)
                APP480->M_5B44D0(0x4c3, "scr3", 0xc385, 0);
            else
                APP480->M_5B44D0(0x4c2, "scr3", 0xc385, 0);
            APP480->M_41F8A0();
            WinExec("data\\closedpw.exe", 0);
            T4F0480Sys* sys = area->sys;
            if (sys->field_3c == 2 && sys->field_3d == 2)
                sys->dd->FlipToGDISurface_28();
            CoCreateGuid(&guid);
            int ok = NET480->HostSession_42E730(&guid, 0,
                CTL340(field_9e8)->M_4BD5A0() >= 0
                && ((T4EE340Svcs*)field_9f8)->M_4379E0(CTL340(field_9e8)->M_4BD5A0()) == g_62e3d8);
            void* wnd = FindWindowA("closedpw", "closedpw");
            if (wnd)
                SendMessageA(wnd, 0x10, 0, 0);
            if (!ok) {
                NET480->M_4320E0(0);
                new T4F0480MP;
                SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
                SCREENS->DestroyPanel_49F960("Main Menu");
            } else {
                NET480->UnlinkToLevel_42D020(2);
                SCREENS->SetCurrentPanel_49F770("Main Menu", 0);
                SCREENS->DestroyPanel_49F960("Create Dialog");
            }
        }
        break;
    case 16:
        M_4EE2D0();
        APP480->Hook_421E60();
        WinExec(field_a08, 3);
        APP480->M_41F5F0();
        break;
    case 18:
        M_4EE2D0();
        new T4F0480Credits;
        SCREENS->SetCurrentPanel_49F770("Credits Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        break;
    }
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
MATCH_FUNC(0x4F0D70)
void TRIBE_Screen_Main_Menu::FillServiceList_4F0D70()
{
    int sel;
    int count;
    char name[0x400];
    service_list_9e8->ClearSelection_4BD5E0();
    count = ((T4F0D70Svc*)services_9f8)->Count_437950();
    sel = -1;
    if ((*(T4F0D70Reg**)&g_registry_66451C)->ReadString_4BE010(1, g_str_default_age_of_empires_multi_654668))
        strcpy(name, (*(T4F0D70Reg**)&g_registry_66451C)->ReadString_4BE010(1, g_str_default_age_of_empires_multi_654668));
    else
        strcpy(name, g_str_empty_662BE0);
    for (int i = 0; i < count; i++)
    {
        if (((T4F0D70Svc*)services_9f8)->Valid_437A70(i) && ((T4F0D70Svc*)services_9f8)->Name_437970(i))
        {
            ((T4F0D70List*)service_list_9e8)->Add_4BCF90(((T4F0D70Svc*)services_9f8)->Name_437970(i), i, 0);
            if (((T4F0D70Svc*)services_9f8)->Guid_4379E0(i) == *(G4F0D70*)g_DPSPGUID_TCPIP_62E3B8)
            {
                ((T4F0D70List*)service_list_9e8)->SetText_4BCFE0(0x2594, -2);
                tcp_service_c18 = i;
                if (strcmp(GetString_4A2180(0x2594), name) == 0)
                    sel = -2;
            }
            if (strcmp(((T4F0D70Svc*)services_9f8)->Name_437970(i), name) == 0)
                sel = i;
        }
    }
    if (sel != -1)
    {
        ((T4F0D70List*)service_list_9e8)->SetCurLine_4BCEB0(((T4F0D70List*)service_list_9e8)->FindValue_4BD400(sel));
        ((T4F0D70List*)service_list_9e8)->MoveSelection_4B60B0(1, ((T4F0D70List*)service_list_9e8)->M_4BD3E0(), 1);
    }
    field_9fc = -10;
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
// 0x4F0F70 — set the +0x854 control's mode (0x4F22F0) and link the tab ring:
// the service list, +0x854[0] unless +0x2C8, +0x8E8, +0x858, +0x85C and
// +0x860 when active.
MATCH_FUNC(0x4F0F70)
void TRIBE_Screen_Main_Menu::SetTabRing_4F0F70(int a1)
{
    T6251Ctl* list[10];
    EnableRowButton_4F22F0(submenu_854[0], a1 == 0);
    list[0] = service_list_9e8;
    int n = 1;
    if (!submenu_854[0]->f_2c8) {
        list[1] = submenu_854[0];
        n = 2;
    }
    list[n] = game_list_8e8;
    n++;
    list[n] = submenu_854[1];
    n++;
    list[n] = submenu_854[2];
    n++;
    if (submenu_854[3]->active_6c) {
        list[n] = submenu_854[3];
        n++;
    }
    SetTabRing_D8(list, n);
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#pragma intrinsic(strlen)
MATCH_FUNC(0x4F1010)
void TRIBE_Screen_Main_Menu::HostService_4F1010()
{
    field_c25 = 0;
    if (CTL340(service_list_9e8)->M_4BD5A0() == -1)
        return;
    if (CTL340(service_list_9e8)->M_4BD5A0() != -2
        && services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()) == g_62e3b8)
    {
        new T4477D0_4477D0(this);
        return;
    }
    LeaveSession_4ECE90();
    g_game_6645c4->M_421AF0(1);
    g_game_6645c4->Hook_421E60();
    REG340->WriteString_4BDFB0(1, "Default Age Of Empires Multiplayer Service",
        CTL340(service_list_9e8)->GetCurLineValue_4BD490(), strlen(CTL340(service_list_9e8)->GetCurLineValue_4BD490()) + 1);
    g_comm_handler_664520->SetMyName_42E2F0(APP340->M_41CE60());
    if (CTL340(service_list_9e8)->M_4BD5A0() == -2)
    {
        field_c25 = 1;
        g_comm_handler_664520->SetGuid_42F0B0(services_9f8->M_4379E0(tcp_service_c18));
        g_comm_handler_664520->M_42EC50(1, 0);
    }
    else
    {
        if (CTL340(service_list_9e8)->M_4BD5A0() == -2)
            return;
        if (services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()) == g_62e3a8)
        {
            field_c25 = 1;
            g_comm_handler_664520->SetGuid_42F0B0(
                services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()));
        }
        else
            g_comm_handler_664520->SetGuid_42F0B0(
                services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()));
        g_comm_handler_664520->M_42EC50(0, 0);
    }
    RefreshSessions_4EDD40();
}
#pragma function(strlen)
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#pragma function(strlen)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4F1280)
void TRIBE_Screen_Main_Menu::JoinNamed_4F1280(char* name)
{
    strcpy(text_c2c, name);
    LeaveSession_4ECE90();
    if (CTL340(service_list_9e8)->M_4BD5A0() == -1)
        return;
    g_game_6645c4->M_421AF0(1);
    g_game_6645c4->Hook_421E60();
    if (CTL340(service_list_9e8)->M_4BD5A0() == -2)
        g_comm_handler_664520->SetGuid_42F0B0(services_9f8->M_4379E0(tcp_service_c18));
    else
        g_comm_handler_664520->SetGuid_42F0B0(
            services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()));
    g_comm_handler_664520->M_42EC50(0, (int)name);
    RefreshSessions_4EDD40();
}
#pragma function(strcpy)
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F1390)
void TRIBE_Screen_Main_Menu::Join_4F1390(int a1)
{
    LeaveSession_4ECE90();
    if (CTL340(service_list_9e8)->M_4BD5A0() != -1) {
        g_game_6645c4->M_421AF0(1);
        if (CTL340(service_list_9e8)->M_4BD5A0() == -2)
            g_comm_handler_664520->SetGuid_42F0B0(services_9f8->M_4379E0(tcp_service_c18));
        else
            g_comm_handler_664520->SetGuid_42F0B0(
                services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()));
        g_game_6645c4->Hook_421E60();
        HostSavedGame_4F1C80(a1);
    }
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
// WIP (full size, 2064 vs 2104 B; switch, logs, guards and the registry block
// structure match). Left: (1) `this` in ebp / sel in ebx (orig ebx/ebp): ralog shows
// the cached names[i] of the save loop (CSE temp, prio 96) coloured before `this`
// (prio 80) and taking ebx; (2) frame slots in the registry block: orig sel @0x14,
// guid/flags @0x18, addrs @0x28, names @0x50 (ours guid @0x14, sel @0x24, names @0x28,
// addrs @0x50; declaration order changes nothing); (3) the M_4328E0(1) arm sits after
// the error-log block in the orig (ours right after the (0) arm; labels/goto/negated
// forms give the same layout); (4) the inline strcmp loads both bytes (`mov cl,[esi];
// mov dl,[edi]`), ours compares with memory. Batch 48 (2112 vs 2104 B now):
// both deletes are guarded in the orig (`if (names[i])` added); writing
// strcpy(addrs[9], text_c2c) in both arms gives the orig's `lea ebp,[this+0xc2c]`
// CSE temp reused by the if-arm (`mov edi,ebp; jmp`), and that fixed (1):
// `this` is ebx now. Left: the frame slots (2), the strcmp byte loads (4; orig
// has addrs[9] in esi and the text copy in edi, ours eax/esi; swapping the
// arguments moves addrs[9] to esi but keeps the `cmp dl,[mem]` form), (3).
#pragma intrinsic(strcpy, strcat, strlen, strcmp)
// logic-check 2026-12-17: +0xc field flag is false positive; original copies
// 16-byte field_12dc Guid to stack (0xc is its fourth dword), ours compares
// the same 16 bytes directly via lea edi,[eax+0x12dc] and repe cmpsd.
// WIP: 116 instructions differ (was 166; permute: removed temp cur=NET480->field_12dc in both blocks, comm swap g_62e3b8==field kept in both for gain; removed neutral fp1 and formatted if/else normally; parked entry removed). Left: register/scheduling differences.
// big-WIP 2026-12-17 (no change, 116): the original does copy the Guid to the stack
// (`T6251Guid cur = NET480->field_12dc; if (cur == g_62e3b8)` with the if/else call:
// right bytes for the compare), but that spills `this` and grows the frame by 4 (166).
// wave 3 2026-12-21 (blk 97 -> 90): the registry/join-list strings copied into names[]/addrs[] are named
// call results (`rn`, `ra`, `jn`) before the inline strcpy; SymPad 0..40 re-scanned (flat at 20). Structure pass 2: 0..19 flat at 109 / 90, 20+ worse after the TU gained globals.hpp: 16.
enum { kSymPad4F1440_0, kSymPad4F1440_1, kSymPad4F1440_2, kSymPad4F1440_3, kSymPad4F1440_4, kSymPad4F1440_5, kSymPad4F1440_6, kSymPad4F1440_7, kSymPad4F1440_8, kSymPad4F1440_9, kSymPad4F1440_10, kSymPad4F1440_11, kSymPad4F1440_12, kSymPad4F1440_13, kSymPad4F1440_14, kSymPad4F1440_15 };
WIP_FUNC(0x4F1440)
int TRIBE_Screen_Main_Menu::JoinSession_4F1440()
{
    char name[500];
    char buf[0x400];
    R439840Hdr hdr;
    int sel = ((TListPanel*)game_list_8e8)->GetCurLine_4BCE60();
    int svc = CTL340(service_list_9e8)->M_4BD5A0();
    if (svc == -1)
        goto ret0;
    {
        
        if (g_62e3b8 == NET480->field_12dc)
            APP480->M_5B44D0(0x4c5, "scr3", 0xc385, 0);
        else
            APP480->M_5B44D0(0x4c4, "scr3", 0xc385, 0);
    }
    APP480->M_41F8A0();
    buf[0] = 0;
    if (!join_list_9f4) {
        g_game_6645c4->M_5B4520();
        GetString_4A2140(0x2f51, buf, 0x400);
        MessageBox_4A5D40(buf, 0, 0x1c2, 0x64, 1);
        return 1;
    }
    g_comm_handler_664520->SetMyName_42E2F0(APP480->M_41CE60());
    if (field_c28 > 0) {
    int h;
    if (join_list_9f4->M_437CA0(sel)) {
        strcpy(buf, join_list_9f4->M_437C60(sel));
        buf[strlen(buf) - 4] = 0;
        strcat(buf, ".hed");
        int found = g_saved_game_list_66450c->FindText_439530(join_list_9f4->Text_437CE0(sel), join_list_9f4->Get204_437CC0(sel), name);
        int ok = 0;
        if (found) {
            ok = g_saved_game_list_66450c->Load_439C90(&hdr, name);
            if (hdr.field_14 && ok) {
                g_comm_handler_664520->M_432110(name);
                g_comm_handler_664520->SetMyName_42E2F0(hdr.players_5c4[hdr.me_590].name_10);
                g_game_6645c4->Set9BF_421710(1);
                if (hdr.valid_18 && hdr.field_58c == join_list_9f4->Get204_437CC0(sel))
                    g_comm_handler_664520->M_4328E0(0);
                else
                    g_comm_handler_664520->M_4328E0(1);
                goto join;
            }
        } else {
            g_saved_game_list_66450c->Default_439410(&hdr);
        }
        ((Log4F1440a)sub_4378C0)(g_comm_handler_664520->log_160c, 5,
            "Failed to get matching header. match %d, hi.valid %d, retval %d", found, hdr.field_14, ok);
        h = g_comm_handler_664520->log_160c;
        ((Log4F1440b)sub_4378C0)(h, 5, "GuidStr %s, SessionChecksum %ld",
            join_list_9f4->Text_437CE0(sel), join_list_9f4->Get204_437CC0(sel));
        g_game_6645c4->M_5B4520();
        MessageBoxId_4A5CE0(0x2f57, 0, 0x1c2, 0x64, 1);
        return 1;
    }
    g_game_6645c4->Set9BF_421710(0);
join:
    int r;
    r = g_comm_handler_664520->JoinSession_42ECB0(join_list_9f4->GetInst_437D00(sel));
    if (r != 0) {
    switch (r) {
    case 1:
        GetString_4A2140(0x2f52, buf, 0x400);
        goto fail;
    case 2:
        GetString_4A2140(0x2f53, buf, 0x400);
        goto fail;
    case 3:
        GetString_4A2140(0x2f54, buf, 0x400);
        goto fail;
    case 4:
        GetString_4A2140(0x2f55, buf, 0x400);
        goto fail;
    case 5:
        GetString_4A2140(0x2f56, buf, 0x400);
        goto fail;
    default:
        GetString_4A2140(0x2f55, buf, 0x400);
    fail:
        g_game_6645c4->M_5B4520();
        MessageBox_4A5D40(buf, 0, 0x1c2, 0x64, 1);
        g_comm_handler_664520->M_4328E0(0);
        return 1;
    }
    }
    {
        
        if (g_62e3b8 == NET480->field_12dc && svc != -2) {
            char flags[10];
            char* names[10];
            char* addrs[10];
            int i;
            for (i = 0; i < 10; i++) {
                names[i] = new char[0xff];
                addrs[i] = new char[0xff];
            }
            for (i = 9; i >= 0; i--) {
                flags[i] = 0;
                ((Sprintf4F1440)sub_5FCE14_sprintf)(name, "RecentGameName%d", i);
                if (REG6251->M_4BE010(1, name)) {
                    { char* rn = REG6251->M_4BE010(1, name); strcpy(names[i], rn); }
                    ((Sprintf4F1440)sub_5FCE14_sprintf)(name, "RecentGameAddr%d", i);
                    if (REG6251->M_4BE010(1, name)) {
                        flags[i] = 1;
                        { char* ra = REG6251->M_4BE010(1, name); strcpy(addrs[i], ra); }
                    }
                }
            }
            if (flags[9]) {
                if (strcmp(addrs[9], text_c2c)) {
                    for (i = 0; i < 9; i++) {
                        if (flags[i + 1]) {
                            flags[i] = 1;
                            strcpy(names[i], names[i + 1]);
                            strcpy(addrs[i], addrs[i + 1]);
                        }
                    }
                }
                strcpy(names[9], ((Alias_4F1440*)join_list_9f4)->Name_437C60(sel));
                strcpy(addrs[9], text_c2c);
            } else {
                { char* jn = join_list_9f4->M_437C60(sel); strcpy(names[9], jn); }
                strcpy(addrs[9], text_c2c);
            }
            flags[9] = 1;
            for (i = 0; i < 10; i++) {
                if (flags[i]) {
                    ((Sprintf4F1440)sub_5FCE14_sprintf)(name, "RecentGameName%d", i);
                    REG340->WriteString_4BDFB0(1, name, names[i], strlen(names[i]) + 1);
                    ((Sprintf4F1440)sub_5FCE14_sprintf)(name, "RecentGameAddr%d", i);
                    REG340->WriteString_4BDFB0(1, name, addrs[i], strlen(names[i]) + 1);   // sic: names[i]'s length
                }
            }
            for (i = 0; i < 10; i++) {
                if (names[i])
                    delete names[i];
                if (addrs[i])
                    delete addrs[i];
            }
        }
    }
    if (!join_list_9f4) {
        g_game_6645c4->M_5B4520();
        GetString_4A2140(0x2f55, buf, 0x400);
        ((Alias_4F1440*)this)->Box_4A5D40(buf, 0, 0x1c2, 0x64, 1);
        return 1;
    }
    g_comm_handler_664520->SetSessionName_42E1E0(join_list_9f4->M_437C60(sel), 0);
    g_game_6645c4->Hook_421E60();
    lobby_pending_c0c = 1;
    join_time_c10 = timeGetTime();
    return 1;
    }
ret0:
    return 0;
}
#pragma function(strcpy, strcat, strlen, strcmp)
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#pragma function(strcat)
#pragma function(strcmp)
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F1C80)
int TRIBE_Screen_Main_Menu::HostSavedGame_4F1C80(int a1)
{
    T6251Guid cur;
    R439840Hdr hdr;
    char* name = (char*)a1;
    g_game_6645c4->Hook_421E60();
    T4F0480Area* area = (T4F0480Area*)render_area_20;
    SCREENS->SetCurrentPanel_49F770("Join Screen", 0);
    APP480->M_41F8A0();
    cur = NET480->field_12dc;
    if (cur == g_62e3b8)
        APP480->M_5B44D0(0x4c3, "scr3", 0xc385, 0);
    else
        APP480->M_5B44D0(0x4c2, "scr3", 0xc385, 0);
    APP480->M_41F8A0();
    WinExec("data\\closedpw.exe", 0);
    T4F0480Sys* sys = area->sys;
    if (sys->field_3c == 2 && sys->field_3d == 2)
        sys->dd->FlipToGDISurface_28();
    g_saved_game_list_66450c->Load_439C90(&hdr, name);
    char* pname = hdr.players_5c4[hdr.me_590].name_10;
    g_game_6645c4->M_41CE50();
    NET480->SetMyName_42E2F0(pname);
    g_comm_handler_664520->M_42DFB0((char*)&hdr + 0x120, &hdr, hdr.field_58c);
    int ok = NET480->HostSession_42E730((T6251Guid*)&hdr, hdr.field_58c,
        CTL340(service_list_9e8)->M_4BD5A0() >= 0
        && services_9f8->M_4379E0(CTL340(service_list_9e8)->M_4BD5A0()) == g_62e3d8);
    void* wnd = FindWindowA("closedpw", "closedpw");
    if (wnd)
        SendMessageA(wnd, 0x10, 0, 0);
    if (!ok)
    {
        NET480->M_4320E0(1);
        g_comm_handler_664520->M_432110(name);
        new T4F1C80Setup(name);
        SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
        SCREENS->DestroyPanel_49F960("Status Screen");
        SCREENS->DestroyPanel_49F960("Create Dialog");
        SCREENS->DestroyPanel_49F960("Main Menu");
    }
    else
    {
        NET480->M_4320E0(0);
        SCREENS->SetCurrentPanel_49F770("Main Menu", 0);
        SCREENS->DestroyPanel_49F960("Create Dialog");
        SCREENS->DestroyPanel_49F960("Status Screen");
        if (ok != 0x88770118)
            MessageBoxId_4A5CE0(0x25ad, 0, 0x1c2, 0x64, 1);
    }
    return 0;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define AL4F1F50(p) ((Alias_4F1F50*)(p))
#endif
#pragma function(strcat)
#pragma function(strcmp)
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F1F50)
int TRIBE_Screen_Main_Menu::Msg_4F1F50(unsigned msg, int wp)
{
    switch (msg)
    {
    case 0x17c1:
        if (!lobby_pending_c0c)
            break;
        if (g_comm_handler_664520->Get1E31_432100())
        {
            int v;
            G4396F0 guid;
            char name[0x104];
            g_comm_handler_664520->M_432970((int)&guid, &v);
            if (g_saved_game_list_66450c->FindGuid_439460(&guid, v, name))
            {
                R439840Hdr hdr;
                if (!g_saved_game_list_66450c->Load_439C90(&hdr, name))
                {
                    char text[0x400];
                    sprintf(text, GetString_4A2180(0x2418));
                    AL4F1F50(this)->Box_4A5D40(text, 0, 0x1c2, 0x64, 1);
                    return 1;
                }
                NET480->M_4320E0(1);
                g_comm_handler_664520->M_432110(name);
                char* pname = hdr.players_5c4[hdr.me_590].name_10;
                g_game_6645c4->M_41CE50();
                NET480->SetMyName_42E2F0(pname);
                new T4F1C80Setup(name);
                AL4F1F50(g_game_6645c4)->Set9BF_421710(1);
                AL4F1F50(SCREENS)->Show_49F770("MP Setup Screen", 0);
                AL4F1F50(SCREENS)->Kill_49F960("Main Menu");
                return 1;
            }
            else
            {
                char text[0x400];
                sprintf(text, GetString_4A2180(0x2418));
                MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                return 1;
            }
        }
        new T4F0480MP;
        g_game_6645c4->Set9BF_421710(0);
        SCREENS->SetCurrentPanel_49F770("MP Setup Screen", 0);
        SCREENS->DestroyPanel_49F960("Main Menu");
        return 1;
    case 0x17b1:
    case 0x17b3:
    case 0x17bb:
        if (!lobby_pending_c0c)
            break;
        g_comm_handler_664520->UnlinkToLevel_42D020(5);
        lobby_pending_c0c = 0;
        g_comm_handler_664520->M_4328E0(0);
        SCREENS->SetCurrentPanel_49F770("Main Menu", 0);
        SCREENS->DestroyPanel_49F960("Status Screen");
        g_game_6645c4->Hook_421EC0();
        MessageBoxId_4A5CE0(0x2f55, 0, 0x1c2, 0x64, 1);
        return 1;
    case 0x17b2:
        if (!lobby_pending_c0c)
            break;
        g_comm_handler_664520->UnlinkToLevel_42D020(5);
        lobby_pending_c0c = 0;
        g_comm_handler_664520->M_4328E0(0);
        SCREENS->SetCurrentPanel_49F770("Main Menu", 0);
        SCREENS->DestroyPanel_49F960("Status Screen");
        g_game_6645c4->Hook_421EC0();
        AL4F1F50(this)->Box_4A5CE0(0x25ca, 0, 0x1c2, 0x64, 1);
        return 1;
    }
    return ((T4364F0*)this)->Other_4364F0(msg, wp);
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#undef AL4F1F50
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4F22F0 — enable/disable a row button: forward a2 to 0x4AF980, then colour
// state 0 grey (0x8A8E93 twice) when disabled, else with this screen's
// +0x330/+0x334 text colours. A null control is ignored.
MATCH_FUNC(0x4F22F0)
void T4ED280Self::EnableRowButton_4F22F0(int* ctl, int a2)
{
    if (ctl == 0)
        return;
    ((S4F22F0Btn*)ctl)->SetDisabled_4AF980(a2);
    if (a2)
        ((S4F22F0Btn*)ctl)->Set_4AF800(0, 0x8a8e93, 0x8a8e93);
    else
        ((S4F22F0Btn*)ctl)->Set_4AF800(0, *(int*)((char*)this + 0x330),
                                       *(int*)((char*)this + 0x334));
}

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define AL4F1F50(p) ((Alias_4F1F50*)(p))
#endif
#pragma function(strcat)
#pragma function(strcmp)
#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4F2350)
void TRIBE_Screen_Main_Menu::M_4F2350()
{
    sub_4EE2D0();
    ((TRIBE_Screen_Options*)this)->M_4A2280();
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#undef AL4F1F50
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define AL4F1F50(p) ((Alias_4F1F50*)(p))
#endif
#pragma function(strcat)
#pragma function(strcmp)
#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4F2370)
void TRIBE_Screen_Main_Menu::M_4F2370()
{
    sub_4EE210();
    ((T4A22A0*)this)->AllOk_4A22A0();
}
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#undef AL4F1F50
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
