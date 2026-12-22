// tribe_screen_mp_setup.cpp: TU174 of the original link order (0x4F4920-0x4FFC10), medium confidence; name: inferred: core vt:0x6258F8 TRIBE_Screen_MP_Setup.
// Classes: vt:0x6258F8; "MP Setup Screen" (multiplayer chat/game-setup screen)
// Assembled by Scripts/tu_move.py from Source/ui/C_vt6256F8.cpp, Source/ui/C_vt6258F8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6258F8.cpp
#include "ui/C_vt6258F8.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "matched_mem.h"

extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl *Sprintf1Fn_4FD4A0)(char*, const char*, int);

#include <string.h>
#include "globals.hpp"
#include "game/C_global_66451C.hpp"   // g_comm_handler_664520

extern void __cdecl sub_4378C0(int a1, ...);
typedef void (__cdecl *Log4Fn_4FAB10)(int, const char*, int, int);
typedef void (__cdecl *Log5Fn_4FB500)(int, int, const char*, int, int);

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
#include "game/S422D50.hpp"
#include "sim/C_cluster_520CE0.hpp"
extern S422D50* g_chat_log_664524;
extern int g_664528;
extern unsigned char g_64d4ac;

// 0x4F4920 — the "MP Setup Screen" constructor (vtable 0x6258F8). Written as
// the ctor of an address-suffixed view (so the symbol carries the address)
// over a local polymorphic screen base (ctor 0x4B9B30, dtor 0x4B9B50 = the EH
// state-0 unwind; vptr store compiler-emitted). The panel_ez creation helpers
// are its virtual slots 64..80 (plus 87 0x4FAB10, 89 0x4F5AB0), which VC6
// calls directly inside a ctor. Builds the title/labels, the eight player
// rows (drop-downs, buttons, labels, the AI-script list), the load bars, the
// summary lines, the chat box and the bottom buttons, then fills them
// (0x4FC3B0, 0x4FC7D0, 0x4FB500). The catalog size (542) is wrong: the body
// runs to 0x4F5A88 (0x1170 bytes).
// WIP (compared over the full 0x1170 bytes): same length and instruction
// stream, but the scratch-register rotation is shifted one step through the
// whole body (orig eax/ecx/edx where ours picks ecx/edx/eax, from the first
// temp after the unchecked 0x4A4830 call on), and two stack-slot pairs are
// swapped: `this` (orig +0x18) vs the tpnl_per new-temp (+0x1C), and the
// "ai\\*.ai" spec (+0x354) vs the "%d" buffer (+0x458). Not moved by: a dummy
// function before it, compiling it in the 0x6256F8 TU, non-virtual vs
// devirtualized slot calls, a void result for the unchecked 0x4A4830, direct
// vs typedef'd sprintf/log calls, local declaration order.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_423AC0.hpp"
#include "ui/T51E7F0Entry.hpp"
struct T4920Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T4920Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T4920Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(void* pal,
    unsigned long color);

class T4920Ctl {                  // panel base slots used here
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void slot_05(int active);                                   // +0x14
    virtual void slot_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13); // +0x18
};
class T4920Txt : public T4920Ctl {
public:
    void SetAlign_4BB9E0(int a1, int a2);
};
class T4920Txt63 : public T4920Ctl {
public:
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void s61(); virtual void s62();
    virtual void slot_63(char* text, int a2);                         // +0xFC
    virtual void s64(); virtual void s65(); virtual void s66();
    virtual void slot_67(int a1, int c0, int c1, int c2, int c3, int c4, int c5); // +0x10C
    void SetAlign_4BB9E0(int a1, int a2);
    void Clear_4BD5E0();
};
class T4920Btn : public T4920Ctl {
public:
    void SetInt_5AED50(int v);
    void M_4AF360(TShape* shape, int a2, int a3, int a4, int a5, int a6);
    void SetMultiState_4AF490(short n);
    void SetNotifyIds_4AF4B0(short index, int a2, int a3);
    int SetText_4AF510_4AF510(short index, char* text);
    void SetTextColors_4AF800(int index, int color, int a3);
    void SetHiTextColors_4AF830(int index, int color, int a3);
    void SetDisabled_4AF980(int disabled);
    char pad_04[0x2a8 - 4];
    int field_2a8;                // +0x2A8
    int field_2ac;
    int field_2b0;
    int field_2b4;
    char pad_2b8[0x2d0 - 0x2b8];
    unsigned char field_2d0;      // +0x2D0
};
class T4920Drop : public T4920Ctl {
public:
    void SetTextColors_4B1AB0(int color, int b);
    void M_4B1AE0(int v);
    void M_4B1B10(int v);
    void M_4B1B40(int v);
    void M_4B27F0(int v);
    void SelectByValue_4B2810(int v);
    int SelectByText_4B2860(char* text);
    int AddText_4B2910(char* text, int value);
    int AddString_4B2940(int text, int value);
    int M_4B29F0();
    void Clear_4B2AD0();
};
class T4920Per : public T4920Ctl {
public:
    T4920Per(int dd, void* parent, int x, int y, int w, int h, unsigned char color); // 0x5AC0F0
    void M_4A1E50(int a1, int a2);
    char pad_04[0x100 - 4];
};
#include "game/C_cluster_422A40.hpp"
#include "game/C_global_66451C.hpp"
struct T4920Pal { char pad_00[8]; void* pal_08; };
struct T4920Area { T4920Pal* field_00; };

class TScreen4F4920 {
public:
    virtual void vslot_00(int a1);
    virtual void vs_1(); virtual void vs_2(); virtual void vs_3(); virtual void vs_4(); virtual void vs_5();
    virtual void vs_6(); virtual void vs_7(); virtual void vs_8(); virtual void vs_9(); virtual void vs_10();
    virtual void vs_11(); virtual void vs_12(); virtual void vs_13(); virtual void vs_14(); virtual void vs_15();
    virtual void vs_16(); virtual void vs_17(); virtual void vs_18(); virtual void vs_19(); virtual void vs_20();
    virtual void vs_21(); virtual void vs_22(); virtual void vs_23(); virtual void vs_24(); virtual void vs_25();
    virtual void vs_26(); virtual void vs_27(); virtual void vs_28(); virtual void vs_29(); virtual void vs_30();
    virtual void vs_31(); virtual void vs_32(); virtual void vs_33(); virtual void vs_34(); virtual void vs_35();
    virtual void vs_36(); virtual void vs_37(); virtual void vs_38(); virtual void vs_39(); virtual void vs_40();
    virtual void vs_41(); virtual void vs_42(); virtual void vs_43(); virtual void vs_44(); virtual void vs_45();
    virtual void vs_46(); virtual void vs_47(); virtual void vs_48(); virtual void vs_49(); virtual void vs_50();
    virtual void vs_51(); virtual void vs_52(); virtual void vs_53(); virtual void vs_54(); virtual void vs_55();
    virtual void vs_56(); virtual void vs_57(); virtual void vs_58(); virtual void vs_59(); virtual void vs_60();
    virtual void vs_61(); virtual void vs_62(); virtual void vs_63();
    virtual void SetF8_4A3410(int a, int b);
    virtual int M_4A3D40(void* parent, void* out, int id, int a4, int x, int y, int w, int h, int a9, int a10, int a11);
    virtual int M_4A3DE0(void* parent, void* out, char* text, int id, int x, int y, int w, int h, int font, int a10, int a11);
    virtual int M_4A4010(void* parent, void* out, int x, int y, int w, int h, int a7, int a8);
    virtual void vs_68(); virtual void vs_69(); virtual void vs_70(); virtual void vs_71();
    virtual int M_4A4570(void* parent, void* out, int id, int x, int y, int w, int h, int font, int a9, int a10, int a11);
    virtual void vs_73();
    virtual int M_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h, int font, int a9, int a10, int a11);
    virtual void vs_75();
    virtual int M_4A4CE0(void* parent, void* out, char* text, int len, int a5, int x, int y, int w, int h, int font, int a11, int a12, int a13);
    virtual int M_4A4ED0(void* parent, void* out, int x, int a4, int a5, int y, int w, int h, int font);
    virtual void vs_78(); virtual void vs_79();
    virtual int M_4A55F0(void* out, void* list, int w);
    virtual void vs_81(); virtual void vs_82(); virtual void vs_83(); virtual void vs_84(); virtual void vs_85();
    virtual void vs_86();
    virtual void M_4FAB10();
    virtual void vs_88();
    virtual void M_4F5AB0();
    virtual void vs_90(); virtual void vs_91(); virtual void vs_92();
    TScreen4F4920(char* name);    // 0x4B9B30
    ~TScreen4F4920();             // 0x4B9B50

    int M_4A23E0(int a1, int a2, char* a3, int a4, int a5, int a6, int a7, int a8,
                 int a9, int a10);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int v);
    void GetString_4A2140(int id, char* buf, int len);
    char* GetString_4A2180(int id);
    void Make_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);   // 0x4A4830, result unused
    void SetInt_4A6500(void* p);
    void SetCurrChild_4A1DD0(void* p);

    char pad_04[0x14 - 4];
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[0x20 - 0x1c];
    T4920Area* field_20;          // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0xf8 - 0xe0];
    int field_F8;                 // +0xF8
    int field_FC;                 // +0xFC
    char pad_100[0x328 - 0x100];
    unsigned char field_328[6];   // +0x328
    char pad_32e[0x330 - 0x32e];
    int field_330;
    int field_334;
    int field_338;
    int field_33C;
    int field_340;
    int field_344;
    int field_348;
    int field_34C;
    int field_350;
    char pad_354[0x7e4 - 0x354];
};

class C_vt6258F8_4F4920 : public TScreen4F4920 {
public:
    virtual void vslot_00(int a1);
    C_vt6258F8_4F4920();

    void SetTabRing_4FC3B0();
    void CreateOptionRows_4FC7D0();
    void UpdateSummary_4FB500();
    void CopyPlayerSetup_4FC490();

    char pad_7e4[0x7f8 - 0x7e4];
    T4920Txt* field_7f8;          // +0x7F8 title
    T4920Txt* field_7fc;
    T4920Txt* field_800;
    T4920Txt* field_804;
    T4920Txt* field_808;
    T4920Txt* field_80c;
    char pad_810[0x814 - 0x810];
    T4920Txt* field_814;
    T4920Txt* field_818;
    char pad_81c[0x840 - 0x81c];
    T4920Txt* field_840[8];       // +0x840
    T4920Txt63* field_860[8];     // +0x860
    T4920Txt* field_880[8];       // +0x880
    T4920Txt* field_8a0[8];       // +0x8A0
    T4920Txt* field_8c0[8];       // +0x8C0
    T4920Txt* field_8e0[8];       // +0x8E0
    T4920Txt* field_900[8];       // +0x900
    T4920Txt* field_920[8];       // +0x920
    T4920Per* field_940[8];       // +0x940
    T4920Btn* field_960[8];       // +0x960
    T4920Btn* field_980[8];       // +0x980
    T4920Drop* field_9a0[8];      // +0x9A0
    T4920Drop* field_9c0[8];      // +0x9C0
    T4920Drop* field_9e0[8];      // +0x9E0
    T4920Ctl* field_a00;          // +0xA00
    T4920Txt* field_a04;
    T4920Txt63* field_a08;
    T4920Ctl* field_a0c;
    T4920Btn* field_a10;
    T4920Txt* field_a14;
    char pad_a18[0xa1c - 0xa18];
    T4920Txt* field_a1c[20];      // +0xA1C
    char pad_a6c[0xac8 - 0xa6c];
    T4920Btn* field_ac8;          // +0xAC8
    char pad_acc[0xad4 - 0xacc];
    T4920Btn* field_ad4;          // +0xAD4
    char pad_ad8[0xadc - 0xad8];
    T4920Btn* field_adc;          // +0xADC
    T4920Ctl* field_ae0;          // +0xAE0
    T4920Txt* field_ae4;          // +0xAE4
    char pad_ae8[0xb90 - 0xae8];
    TShape* field_b90;      // +0xB90 button shapes
    char pad_b94[0xd28 - 0xb94];
    T4920Btn* field_d28;          // +0xD28
    T4920Btn* field_d2c;          // +0xD2C
    char pad_d30[0xd34 - 0xd30];
    int field_d34;                // +0xD34
    char pad_d38[0xd94 - 0xd38];
    void* field_d94;              // +0xD94
    char pad_d98[0xd9c - 0xd98];
    int field_d9c;                // +0xD9C
    int field_da0;                // +0xDA0
    int field_da4;                // +0xDA4
    char pad_da8[0xdb8 - 0xda8];
    int field_db8;                // +0xDB8
};

// W11-2: one round-robin pick ahead from 0x12B on; frame: orig has spec[] below
// num[] and `this` 4 lower. Swapping the num/spec declarations: no change (slot
// order follows ref counts, not declarations).
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 195 instructions differ (was 197; permute: field ptr fp1=&field_20->field_00 hoisted, parens around 0x18; cleaned 0x18 parens; kept fp1 for gain). Left: register/scheduling differences.
// big-WIP 2026-12-17: 195 -> 10 by round-robin picks (pickdiff/pickwhatif): the
// permuter's fp1 removed (the original's first pick is g_669558); `int dd =
// g_game_6645c4->drawArea_6C;` before M_4A23E0 like the sibling screen ctors (two rr
// picks); the two `->field_2d0 = 1` stores through a block pointer local (the
// original loads field_960[i] into the dying &field_960[i] register, no rr pick).
// Left: frame slots (orig `this` at 0x18 and the new-T4920Per temp at 0x1C, ours
// swapped; spec[] below num[]) and one rr pick before the T4920Per args.
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 10 (baseline), no drop.
// Tried scoped T4920Per* p around new expression (37), p only around following calls (37),
// scoped loop counter ii for T4920Per loop (10, shifted diff from register roles to frame slots).
static inline int DA_4F4920() { return g_game_6645c4->drawArea_6C; }
#endif

extern void __cdecl sub_5F90B0(void* p);
class Td4f6080 {
public:
    void Other_4f6080();
};

// 0x4F6080 — destructor (vtable 0x6258F8): delete the +0xD18 player table,
// abort the comm transfers (0x431680) and the receiving file (0x430A70),
// destroy the named screens/dialogs this one may have opened (the scenario
// screen only when 0x4217C0), delete every child control through 0x4A2120
// (some slots twice, as in the original), free the +0xB90 button shapes
// and run the panel_ez screen dtor 0x4B9B50. The view base gives the
// compiler-emitted vptr store and the EH frame.
#include "ui/C_cluster_49F630.hpp"     // g_panel_system_66ea48 panel system
class SdBase4F6080 {
public:
    virtual void Vt_00();
    ~SdBase4F6080();               // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7f8 - 4];
};
class C_vt6258F8_4F6080 : public SdBase4F6080 {
public:
    TPanel* title_7f8;        // +0x7F8
    TPanel* field_7fc;
    TPanel* field_800;
    TPanel* field_804;
    TPanel* field_808;
    TPanel* field_80c;
    TPanel* field_810;
    TPanel* field_814;
    TPanel* field_818;
    char pad_81c[0x840 - 0x81c];
    TPanel* name_label_840[8];
    TPanel* ai_list_860[8];
    TPanel* civ_label_880[8];
    TPanel* field_8a0[8];
    TPanel* cd_label_8c0[8];
    TPanel* field_8e0[8];
    TPanel* color_label_900[8];
    TPanel* team_label_920[8];
    TPanel* percent_940[8];
    TPanel* color_btn_960[8];
    TPanel* team_btn_980[8];
    TPanel* player_drop_9a0[8];
    TPanel* civ_drop_9c0[8];
    TPanel* field_9e0[8];
    TPanel* chat_input_a00;   // +0xA00
    TPanel* field_a04;
    TPanel* chat_a08;
    TPanel* field_a0c;
    TPanel* settings_btn_a10;
    TPanel* info_text_a14;
    TPanel* field_a18;
    TPanel* summary_a1c[20];  // +0xA1C
    TPanel* field_a6c[20];    // +0xA6C
    TPanel* other_players_lbl_abc;   // +0xABC
    TPanel* other_players_ac0;
    TPanel* field_ac4;
    TPanel* start_btn_ac8;
    TPanel* field_acc;
    TPanel* field_ad0;
    TPanel* cancel_btn_ad4;
    TPanel* field_ad8;
    TPanel* ready_btn_adc;
    TPanel* close_btn_ae0;
    TPanel* field_ae4;
    TPanel* game_type_lbl_ae8;   // +0xAE8 label/drop-down pairs
    TPanel* game_type_aec;
    TPanel* map_type_lbl_af0;
    TPanel* map_type_af4;
    TPanel* map_size_lbl_af8;
    TPanel* map_size_afc;
    TPanel* difficulty_lbl_b00;
    TPanel* difficulty_b04;
    TPanel* resources_lbl_b08;
    TPanel* resources_b0c;
    TPanel* start_age_lbl_b10;
    TPanel* start_age_b14;
    TPanel* population_lbl_b18;
    TPanel* population_b1c;
    TPanel* victory_lbl_b20;
    TPanel* victory_b24;
    TPanel* score_lbl_b28;
    TPanel* score_b2c;
    TPanel* time_lbl_b30;
    TPanel* time_b34;
    TPanel* check_b38[5];     // +0xB38 check buttons
    TPanel* check_lbl_b4c[5]; // +0xB4C their labels
    TPanel* game_speed_lbl_b60;
    TPanel* game_speed_b64;
    TPanel* reveal_map_lbl_b68;
    TPanel* reveal_map_b6c;
    TPanel* lock_speed_lbl_b70;
    TPanel* lock_speed_b74;
    TPanel* lock_teams_lbl_b78;
    TPanel* lock_teams_b7c;
    TPanel* record_lbl_b80;
    TPanel* record_b84;
    char pad_b88[0xb90 - 0xb88];
    TShape* shapes_b90;     // +0xB90 button shapes
    char pad_b94[0xd18 - 0xb94];
    T6258Deletable* player_table_d18;   // +0xD18
    char pad_d1c[0xd28 - 0xd1c];
    TPanel* ip_btn_d28;       // +0xD28
    TPanel* tech_tree_btn_d2c;
    TPanel* reset_btn_d30;
    virtual void Vt_00();
    ~C_vt6258F8_4F6080();
};

// 0x4F6BE0 — log and broadcast countdown message `code` (type 0x37); the
// final counts (10, 5, 1) and the abort also update the local display.
struct T4F6BE0Msg {
    char b_00;
    char type_01;
    char pad_02[6];
    int code_08;
    int pad_0c;
};

// 0x4F6C50 — slot +0xC4 (child notify) of the setup screen, shared with the
// 0x6256F8 screen: the bottom buttons (ready, leave, busy, IP dialog, tech
// tree), the per-player colour/team/type/civ controls, the chat edit box,
// the option drop-downs and the dialogs it opened (by panel name).
#include "ui/C_vt6256F8.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/T464FD0.hpp"
#include "app/C_vt61C62C.hpp"
#include "ui/C_cluster_49F630.hpp"
// local view kept: the tech tree screen class (ctor 0x44F1D0) is TU-local in gfx/C_TribeTechHelpScreen.cpp
class T6258TechTree {
public:
    T6258TechTree(TRIBE_Screen_MP_Setup* parent, void* player, int civ);   // 0x44F1D0
    virtual void Destroy_00(int flags);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1d98 - 0xe0];
};
// local view kept: the scenario selection screen (ctor 0x51C320) has no header class
class T6258ScnScreen { public: T6258ScnScreen(); char pad[0x854]; };
// local view kept: the base slot 0 is declared without its flags argument
class T6258Dialog { public: virtual void Destroy_00(int flags); };

// 0x4F8000 — slot +0x168 launch check (multiplayer): reset the chat filters,
// then refuse (message box) unless the host may launch: everyone ready, the
// scenario/colour/civ rules hold, the teams and human count are valid and the
// computer players' names fit; on success start the countdown (a != 0) or
// launch through slot +0x16C.
// WIP: only block layout differs (+0x5C bytes of the team section): the
// original puts the team loop's state-2 arm (used[team-1] test) and the 2nd
// civ check's error block out of line right after the 2nd civ loop (behind a
// jmp to the teams<2 test); ours keeps the arm inline and emits that error
// block after the 0x25C3 block. Tried: continue/goto/inverted arm, inline
// helper for the civ loop, no shared few: label (layout unchanged).
#include "ui/C_pnl_lst.hpp"
typedef int (__cdecl *Sprintf3_4F8000)(char*, char*, int);

// 0x4F8D70 — when the colour drop-down offers enough colours, give every
// human (state 2/4) a random free colour (first free one as fallback).
extern int __cdecl rand_5FCA45();

// 0x4F8EE0 — show our host names/addresses (0x423670 resolver) in an
// "IPDialog" message box, or string 0x238D when there are none.
#include "game/C_cluster_423670.hpp"
class T4F8EE0Ip : public TLocalAddressList {   // local view kept: real ctor (0x423670) / dtor (0x4237B0) for the new/delete EH state
public:
    T4F8EE0Ip(TCommunications_Handler* owner);
    ~T4F8EE0Ip();
};

// 0x4F9170 — cancel the setup screen: single player (or a scenario game) goes
// back to "Select Scenario Screen" / "Main Menu"; outside a lobby launch the
// session is closed (0x42D020(5)) and the main menu is built; a lobby launch
// (a1) or a host's first cancel shows the "Main Error Screen" (0x96A) or the
// "SessionCancelledOKDialog". Returns 1 when the cancel was deferred.
#ifndef MATCHED_NATIVE
#include "ui/S4FFDE0.hpp"         // S4FFE00 (screen text forwarder)
class T4F9170Menu {               // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4F9170Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
class T4F9170Err {                // local view kept: real ctor (0x4F2390) for the new-expression EH state
public:
    T4F9170Err();                 // 0x4F2390
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7f0 - 0xe0];
};
#endif

#include "ui/C_pnl_lst.hpp"

// 0x4F9890 — apply a player-setting change received from the host (called by
// the comm object, 0x432ECC..): 0x17CF colour, 0x17D0 civ, 0x17D1 team of
// player `player` (1-based) set to `value`; refresh its labels, store it in
// the game object and re-send it when that player is us. Ignored once the
// session status (0x42D0D0) is 13 or more. The view's name is the caller's
// (game/C_global_66451C.cpp).
#include "ui/T4F9890.hpp"

// 0x4FC370 — unless 0x4F9170 handled it, show message 0x25C9 (a set) or
// 0x25CA on the current screen.
#include "ui/C_cluster_49F630.hpp"

#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
extern int __cdecl sub_5FCA45();   // 0x5FCA45 rand, second name (keeps the two colour ladders apart)
#pragma intrinsic(memset)

// 0x4FE070 — multiplayer: show the +0xD30 button unless the host's settings
// block (comm +0x15F0, 0x434530, same defaults as 0x4FF020) locks any option;
// M_42D490 false: hide. Get4FE070 loads the source before &s (the original's
// lea-after-load order).
struct T4FE070Src {
    char pad_00[0x178];
    int field_178;                // +0x178 settings present
};
#pragma intrinsic(strcpy)
static inline void Init4FE070(T4FF020Settings* s)
{
    memset(s->civs_00, 1, sizeof(s->civs_00));
    s->civs_set_0f = 0;
    s->game_type_10 = 0;
    s->game_type_set_11 = 0;
    strcpy(s->name_12, g_662be0);
    s->map_types_set_126 = 0;
    memset(s->map_types_116, 1, sizeof(s->map_types_116));
    s->map_size_127 = 2;
    s->map_size_set_128 = 0;
    s->field_157 = 3;
    s->field_155 = 1;
    s->field_156 = 0;
    s->difficulty_129 = 2;
    s->difficulty_set_12a = 0;
    s->resources_12b = 0;
    s->resources_set_12c = 0;
    s->population_130 = 100;
    s->population_set_134 = 0;
    s->game_speed_135 = 1;
    s->game_speed_set_136 = 0;
    s->start_age_137 = 0;
    s->start_age_set_138 = 0;
    s->victory_139 = 0;
    s->victory_set_13a = 0;
    s->victory_value_13c = 0;
    s->victory_value_set_140 = 0;
    s->team_together_141 = 0;
    s->team_together_set_142 = 0;
    s->lock_teams_143 = 0;
    s->lock_teams_set_144 = 0;
    s->record_set_147 = 0;
    s->record_148 = 0;
    s->lock_speed_145 = 0;
    s->lock_speed_set_146 = 0;
    s->reveal_map_149 = 0;
    s->reveal_map_set_14a = 0;
    s->all_techs_14b = 0;
    s->all_techs_set_14c = 0;
    s->cheats_14d = 0;
    s->cheats_set_14e = 0;
    s->my_civ_14f = 0xe;
    s->my_civ_set_150 = 0;
    s->my_color_151 = 1;
    s->my_color_set_152 = 0;
    s->my_team_153 = 1;
    s->my_team_set_154 = 0;
}
static inline int Get4FE070(T4FF020Settings* s)
{
    S434530* src = g_comm_handler_664520->lobby_15f0;
    return src->GetSettings_434530(s);
}

#include "globals.hpp"               // g_662be0
#include <string.h>
#pragma intrinsic(memset)
#pragma intrinsic(strcpy)

#pragma function(memset)
#pragma intrinsic(strcpy)

// ---- from Source/ui/C_vt6256F8.cpp
#include "C_vt6256F8.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "globals.hpp"
#include "C_pnl_btn.hpp"

typedef int (__cdecl *Sprintf3Fn_4F6850)(char*, int, int);

class T4F6850Ctl {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void SetVisible_14(int v);
    void SetColor_4BBA80(int color, int b);
};
// +0xFC is far down the vtable: declare via padding slots.
class T4F6850Text : public T4F6850Ctl {
public:
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void s61(); virtual void s62();
    virtual void SetText_fc(char* text, int b);
    void SetTextColors_4BBA80(int color, int shadow);
};
class T6256Label {
public:
    char pad_00[0x108];
    int field_108;                  // +0x108
    int M_4B2A10(int a1);
    int SelectByValue_4B2810(int a1);
    int GetSelectedText_4B2A50();
    int M_4B28B0(int v);
    int M_4B2A90();
};
#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
#include "game/S438120.hpp"
#include "sim/C_cluster_520CE0.hpp"
class T4F6850Btn { public: void SetDisabled_4AF980(int v); };
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class Td4f37c0 {
public:
    void Other_4f37c0();
};

// 0x4F37C0 — destructor: release the eight +0xDBC controls (0x4A2120), then
// the setup-screen base dtor 0x4F6080 (shadow base for the compiler-emitted
// vptr store and EH frame).
class SdBase4F37C0 {             // local view kept: real base dtor (0x4F6080) for the EH frame
public:
    virtual void Vt_00();
    ~SdBase4F37C0();
    char pad_04[0xda4 - 4];
};
class C_vt6256F8_4F37C0 : public SdBase4F37C0 {
public:
    int f_da4;                    // +0xDA4
    char pad_da8[0xdbc - 0xda8];
    void* f_dbc[8];               // +0xDBC
    virtual void Vt_00();
    ~C_vt6256F8_4F37C0();
    void Destroy_4A2120(void* slot);
};

// 0x4F3460 — constructor: setup-screen base ctor 0x4F4920, then eight hidden
// "hourglas.slp" pictures down the player column (+0xDBC), blank the eight
// +0x840 player name texts, and with a game name load it (0x4F3560).
class SdBase4F3460 {             // local view kept: real base ctor (0x4F4920) / dtor (0x4F6080) for the EH frame
public:
    virtual void Vt_00();
    SdBase4F3460();
    ~SdBase4F3460();
    char pad_04[0x840 - 4];
    T4F6850Text* name_840[8];     // +0x840
    char pad_860[0xda4 - 0x860];
};
class TPic4F3460 : public T4F6850Ctl {   // local view kept: real ctor 0x4B7F20 for the new-expression EH state
public:
    TPic4F3460();
    int M_4B8040(int a1, void* parent, int x, int y, int w, int h, char* file,
                 int id, int a9, int a10);
    char pad_04[0x244 - 4];
};
class C_vt6256F8_4F3460 : public SdBase4F3460 {
public:
    int f_da4;                    // +0xDA4
    char pad_da8[0xdbc - 0xda8];
    TPic4F3460* f_dbc[8];         // +0xDBC
    virtual void Vt_00();
    C_vt6256F8_4F3460(char* game);
    void Load_4F3560(char* game);
};
extern char g_662be0[];

// 0x4F3560 — load saved game `game` into the +0xDDC header, take over our
// name, player number and checksum, copy our civ/colour/team into the
// screen and the game object and the controls, blank the name labels,
// refresh, then mark every saved human/computer slot's state.
extern TSavedGameList* g_saved_game_list_66450c;

typedef void (__cdecl *Log4_4F3B70)(int, int, char*, int);
typedef void (__cdecl *Log5_4F3B70)(int, int, char*, int, int);
typedef void (__cdecl *LogS_4F3B70)(int, int, char*, int, char*);
typedef int (__cdecl *Sprintf2_4F3B70)(char*, char*);
typedef int (__cdecl *Sprintf3_4F3B70)(char*, char*, int);
typedef int (__cdecl *Sprintf3s_4F3B70)(char*, char*, char*);
#define REC hdr_ddc.players_5c4[slot]

#undef REC

// 0x4F4420 — slot +0x64 override: COMM_LAUNCH_GAME (0x17AF) starts the saved
// game (stop the +0xB9C sound, reset the chat, load the comm object's save
// name); everything else goes to the base handler 0x4F9AE0.
#include "game/S422D50.hpp"
typedef void (__cdecl *Log4_4F4420)(int, char*, int, int);

#include "ui/C_cluster_49F630.hpp"

extern "C" void __cdecl sub_5FCA3B(unsigned int seed);   // srand
class T4F5AB0Prof {
public:
    void ApplySetup_465110();
    void Apply_465140();
};

// 0x4F6610 — when our civ selection changed (or nothing plays), stop the
// +0xB9C stream and start the civ's music (stream\\<civ>.mp3).
// Left: switch and prologue exact; the restart tail's block layout differs. The
// original keeps the ba0 == -1 block first (snd load via ecx) and the "civ
// changed" arm jumps back into it; the "same civ" arm loads snd via eax. Tried
// three PLAY copies, a goto, arm orders, an snd local per arm.
// W8 (jumps/ralog): the layout follows registers: the original's changed arm
// loads g into ecx like the -1 block, so its `ba0 = M(); snd = sm` tail
// cross-jumps into the -1 block; ours gets edx (= the same arm's copy). The
// original makes one more rr pick first: `mov ecx,[ba0]; cmp ecx,eax` where
// ours compares memory. It also hoists the IsPlaying arg setup above the je.
// `M() != ba0` and a goto-fresh form compile the same.
// WIP: 80 instructions differ (was 82; permute: moved soundManager cache in same-civ arm, parenthesised p expression; cleaned pad/tmp1/parens).
// WIP: 77 instructions differ (was 80; permute: if_negate_swap nested arms, temp tmp3 soundManager read, parens around field_ba0/snd; cleaned pad, redundant tmp1, parens and brace formatting; tmp3 kept because removing loses gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 5/0xe, calls 12/13 = codegen: 5/0xe are switch index-table bytes after ret; M_4B2A90 3/4: the original's changed arm jumps back into the -1 block's `ba0 = M()`, ours has its own copy
// blk-near 2026-12-18: 4 tries + cached guided_search (no improvement), best blk 25 (baseline), no drop.
// Tried reorder -1 arm first flattened (32), invert outer condition preserving nested inner if (32),
// combined condition shared tail (53), explicit set_music goto label (28); guided_search 25 -> 25.
// cleaned-types wave 2026-12-20 (blk 25 -> 17): -1 / changed / same arms as one if-else chain, no
// snd local (the load reads g->soundManager_90 itself): the IsPlaying setup is hoisted above the je
// and ba0 is compared from a register like the original. Left: the original loads the manager in the
// -1 block and in the same-civ arm (eax) before the shared LoadEx and the changed arm cross-jumps into
// the -1 block's `ba0 = M()`; with a per-arm `snd = sm` (flat, 29) the hoist is lost; three LoadEx
// copies (31), gotos into the -1 block (22..31) tried.
static inline TSound_Driver* Snd_4F6610() { return g_game_6645c4->soundManager_90; }

#undef REC

#ifndef MATCHED_NATIVE
// wave 3 2026-12-21 (blk 10 -> 6): the T4920Per loop reads the draw area through an inline accessor
// (a named local there 40, the y ternary as if/else 44+). Left: only frame slots (this / new-temp
// 0x1C/0x20 and the spec/num arrays swapped).
WIP_FUNC(0x4F4920)
C_vt6258F8_4F4920::C_vt6258F8_4F4920() : TScreen4F4920("MP Setup Screen")
{
    int i;
    int k;
    char name[260];
    char text[280];
    T4920Find fd;
    char num[256];
    char spec[260];

    sub_4378C0(g_669558, "$$$ CHAT SCREEN: CONSTRUCTOR BEGIN");
    field_d9c = 0;
    field_da4 = 0;
    field_db8 = 0;
    M_4F5AB0();
    g_comm_handler_664520->cmdLog_1610->Reset_423AC0();
    g_chat_log_664524->ClearLines_422D00();
    for (i = 1; i < 9; i++)
        g_chat_log_664524->SetChatTo_422D50(i, 1);
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4A23E0(dd, 0, "scr3", 0xc385, 1, 0, 0, 0, 0, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x320, 0x258);
    Make_4A4830(this, &field_7f8, g_662be0, 0x186, 0x1fa, 0x189, 0x5e, 0xb, 0, 0, 1);
    ((TEasy_Panel*)this)->M_4A66F0((class S4BBA00*)field_7f8);
    SetInt_4A6500(field_7f8);
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!M_4A4570(this, &field_7fc, 0x25ce, 0x64, 0xd, 0x258, 0x25, 1, 1, 0, 0))
            return;
    } else {
        if (g_game_6645c4->Get928_421760())
            GetString_4A2140(0x240e, name, 0x100);
        else if (g_game_6645c4->Get_5BB150())
            GetString_4A2140(0x240c, name, 0x100);
        else if (g_game_6645c4->Get_5BB140())
            GetString_4A2140(0x240b, name, 0x100);
        else
            GetString_4A2140(0x240a, name, 0x100);
        if (!M_4A4830(this, &field_7fc, name, 0x64, 0xa, 0x258, 0x25, 1, 1, 0, 0))
            return;
    }
    if (!M_4A4570(this, &field_800, 0x25d0, 0x33, 0x36, 0xa0, 0x1e, 0, 0, 1, 0))
        return;
    if (g_game_6645c4->Get9A9_4217B0()
        && !M_4A4570(this, &field_804, 0x25d8, 0x33, 0x80, 0xa0, 0x1e, 0, 0, 1, 0))
        return;
    if (g_game_6645c4->Get9AA_4217C0()
        && !M_4A4570(this, &field_808, 0x2641, 0xb5, 0x36, 0xa0, 0x1e, 0, 0, 1, 0))
        return;
    if (!M_4A4570(this, &field_80c, 0x25d1, 0xec, 0x36, 0xa0, 0x1e, 0, 0, 1, 0))
        return;
    if (!M_4A4570(this, &field_814, 0x25ae, 0x146, 0x36, 0x64, 0x1e, 0, 0, 1, 0))
        return;
    field_814->SetAlign_4BB9E0(0, 2);
    if (!M_4A4570(this, &field_818, 0x25af, 0x18d, 0x36, 0x64, 0x1e, 0, 0, 1, 0))
        return;
    field_818->SetAlign_4BB9E0(0, 2);
    field_b90 = new TShape("btnmain.shp", 0xcb60);
    if (!M_4A3D40(this, &field_d2c, -1, 0, 0x12c, 0x1ea, 0x25, 0x25, 0, 0, 0))
        return;
    field_d2c->SetInt_5AED50(9);
    field_d2c->M_4AF360(field_b90, 0x10, 0, 0, 1, 0);
    ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_d2c, 0x7606, -1);

    for (i = 0; i < 8; i++) {
        int y;
        if (i > 0 && g_game_6645c4->Get9A9_4217B0())
            y = 0x32;
        else
            y = 0;
        y += i * 0x18 + 0x54;
        if (!M_4A4ED0(this, &field_9a0[i], 0x9e, 0x64, 0x20, y, 0x8a, 0x18, 0xb))
            return;
        if (g_game_6645c4->Get9A9_4217B0()) {
            field_9a0[i]->SetTextColors_4B1AB0(field_348, field_34C);
            field_9a0[i]->M_4B1AE0(field_350);
        }
        field_9a0[i]->M_4B1B10(1);
        field_9a0[i]->M_4B1B40(0);
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_9a0[i], 0x75f9, -1);
        field_9a0[i]->Clear_4B2AD0();
        if (g_game_6645c4->Get9AA_4217C0()) {
            field_9a0[i]->AddString_4B2940(0x25d3, 4);
            field_9a0[i]->AddString_4B2940(0x25d4, 1);
            field_9a0[i]->AddString_4B2940(0x25d5, 0);
        } else {
            if (i == 0)
                field_9a0[0]->AddText_4B2910((char*)g_game_6645c4->M_41CE60(), 2);
            field_9a0[i]->AddString_4B2940(0x25d3, 4);
            field_9a0[i]->SelectByValue_4B2810(0);
        }
        if (g_game_6645c4->Get9A9_4217B0()) {
            sub_5FCE14(spec, "ai\\*.ai");
            long h = sub_5FEB15(spec, &fd);
            if (h != -1) {
                do {
                    int n = strlen(fd.name) - 3;
                    sub_5FCB40(name, fd.name, n);
                    name[n] = 0;
                    sub_5FCE14(text, "%s%s", GetString_4A2180(0x34bd), name);
                    field_9a0[i]->AddText_4B2910(text, 4);
                } while (sub_5FEBDF(h, &fd) != -1);
            }
            if (i > 0 && *g_game_6645c4->M_5BB060(i)) {
                sub_5FCE14(text, "%s%s", GetString_4A2180(0x34bd),
                                                 g_game_6645c4->M_5BB060(i));
                field_9a0[i]->SelectByText_4B2860(text);
                if (!field_9a0[i]->M_4B29F0())
                    g_game_6645c4->SetRecord_5BB080(i, 0);
            }
        }
        if (!M_4A4ED0(this, &field_9c0[i], 0x78, 0x64, 0xf1, y, 0x64, 0x18, 0xb))
            return;
        field_9c0[i]->M_4B1B10(1);
        field_9c0[i]->SetTextColors_4B1AB0(field_348, field_34C);
        field_9c0[i]->M_4B1AE0(field_350);
        field_9c0[i]->M_4B1B40(0);
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_9c0[i], 0x75fa, -1);
        field_9c0[i]->Clear_4B2AD0();
        field_9c0[i]->M_4B27F0(1);
        for (k = 1; k <= 13; k++)
            field_9c0[i]->AddString_4B2940(k + 0x27f6, k);
        field_9c0[i]->M_4B27F0(0);
        field_9c0[i]->AddString_4B2940(0x27f6, 0x1e);
        if (!M_4A4ED0(this, &field_9e0[i], 0x28, 0x64, 0x15d, y, 0x28, 0x18, 0xb))
            return;
        field_9e0[i]->M_4B1B10(1);
        field_9e0[i]->SetTextColors_4B1AB0(field_348, field_34C);
        field_9e0[i]->M_4B1AE0(field_350);
        field_9e0[i]->M_4B1B40(0);
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_9e0[i], 0x75fb, -1);
        if (!M_4A3DE0(this, &field_960[i], g_662be0, 0, 0x16f, y, 0x1e, 0x18, 0xb, 0, 1))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_960[i], 0x7604, -1);
        { T4920Btn* p = field_960[i]; p->field_2d0 = 1; }
        if (!M_4A4830(this, &field_900[i], g_662be0, 0x16a, y, 0x28, 0x18, 0xb, 1, 1, 0))
            return;
        field_900[i]->SetAlign_4BB9E0(0, 0);
        field_900[i]->slot_05(0);
        ((TEasy_Panel*)this)->M_4A66F0((class S4BBA00*)field_900[i]);
        if (!M_4A3D40(this, &field_980[i], 0x25b0, 0, 0x1c9, y, 0x1e, 0x18, 0xb, 0, 1))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_980[i], 0x7603, -1);
        field_980[i]->SetMultiState_4AF490(5);
        { T4920Btn* p = field_980[i]; p->field_2d0 = 1; }
        field_980[i]->SetTextColors_4AF800(1, field_330, field_334);
        field_980[i]->SetHiTextColors_4AF830(1, field_338, field_33C);
        for (k = 1; k < 5; k++) {
            sub_5FCE14(num, "%d", k);
            field_980[i]->SetText_4AF510_4AF510(k, num);
            field_980[i]->SetNotifyIds_4AF4B0(k, k + 1, 0);
        }
        if (!M_4A4830(this, &field_920[i], g_662be0, 0x1c4, y, 0x28, 0x18, 0xb, 1, 1, 0))
            return;
        field_920[i]->SetAlign_4BB9E0(0, 0);
        if (!M_4A4830(this, &field_840[i], g_662be0, 0x35, y, 0x8b, 0x18, 0xb, 0, 0, 0))
            return;
        field_840[i]->SetAlign_4BB9E0(0, 1);
        if (g_game_6645c4->Get9AA_4217C0())
            ((TEasy_Panel*)this)->M_4A66F0((class S4BBA00*)field_840[i]);
        if (!M_4A4830(this, &field_860[i], g_662be0, 0xc1, y + 3, 0x1c, 0x16, 6, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A66F0((class S4BBA00*)field_860[i]);
        if (!M_4A4830(this, &field_880[i], g_662be0, 0x106, y, 0x64, 0x18, 0xb, 0, 0, 0))
            return;
        field_880[i]->SetAlign_4BB9E0(0, 1);
        if (!M_4A4830(this, &field_8a0[i], g_662be0, 0x172, y, 0x28, 0x18, 0xb, 0, 0, 0))
            return;
        field_8a0[i]->SetAlign_4BB9E0(0, 1);
        if (!M_4A4570(this, &field_8c0[i], 0x25df, 0x194, y, 0x14, 0x18, 6, 0, 0, 0))
            return;
        field_8c0[i]->SetAlign_4BB9E0(0, 1);
        if (!M_4A4830(this, &field_8e0[i], g_662be0, 0x1a6, y, 0x1d, 0x18, 6, 0, 0, 0))
            return;
        field_8e0[i]->SetAlign_4BB9E0(0, 1);
        field_8c0[i]->slot_05(0);
        field_860[i]->slot_63(g_662be0, 0);
        field_860[i]->slot_05(1);
    }

    unsigned char color = (unsigned char)GetNearestPaletteIndex(field_20->field_00->pal_08, 0xff00);
    for (i = 0; i < 8; i++) {
        int y = ((g_game_6645c4->Get9A9_4217B0() ? 0x32 : 0) + i * 0x18 + 0x69) * field_18 / field_FC;
        int x = field_14 * 0x36 / field_F8;
        field_940[i] = new T4920Per(DA_4F4920(), this, x, y, 0x8a, 5, color);
        field_940[i]->slot_05(0);
        field_940[i]->M_4A1E50(1, 0);
    }
    if (g_game_6645c4->Get9A9_4217B0() || g_comm_handler_664520->IsHost_42D490()) {
        if (!M_4A3D40(this, &field_a10, 0x25d2, 0, 0x20d, 0x2d, 0xc8, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_a10, 0x75fc, -1);
    }
    if (!M_4A4830(this, &field_a14, g_662be0, 0x20d, 0x54, 0xdc, 0x44, 0xb, 0, 0, 1))
        return;
    for (i = 0; i < 20; i++) {
        if (!M_4A4830(this, &field_a1c[i], g_662be0, 0x20d, i * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
            return;
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!M_4A4570(this, &field_a04, 0x25d7, 0x23, 0x11b, 0x64, 0x14, 4, 0, 1, 0))
            return;
        if (!M_4A4830(this, &field_a08, g_662be0, 0x23, 0x12f, 0x1c4, 0x88, 0xa, 0, 0, 0))
            return;
        if (!((TEasy_Panel*)this)->M_4A55F0(&field_a0c, field_a08, 0x14))
            return;
        if (!M_4A4CE0(this, &field_a00, g_662be0, 0xf7, 0, 0x23, 0x1bd, 0x1c4, 0x17, 0xa, 1, 0, 1))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_a00, 0x75fe, -1);
        field_a08->slot_67(3, field_328[0], field_328[1], field_328[2], field_328[3],
                           field_328[4], field_328[5]);
        ((TEasy_Panel*)this)->M_4A66F0((class S4BBA00*)field_a08);
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_a08, 0x75fd, -1);
        field_a08->Clear_4BD5E0();
    }
    field_d34 = 0;
    if (g_game_6645c4->Get9A9_4217B0()) {
        if (!M_4A3D40(this, &field_ac8, 0x25ee, 0, 0x25, 0x226, 0xa4, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_ac8, 0x75ff, -1);
        SetCurrChild_4A1DD0(field_ac8);
        if (!M_4A3D40(this, &field_ad4, 0xfa2, 0, 0xd8, 0x226, 0xa4, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_ad4, 0x7532, -1);
    } else if (g_comm_handler_664520->IsHost_42D490()) {
        if (!M_4A4010(this, &field_adc, 0x25, 0x1e0, 0x25, 0x25, 0, 0))
            return;
        if (!M_4A4570(this, &field_ae4, 0x25bf, 0x4f, 0x1e0, 0x96, 0x25, 0, 0, 1, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_adc, 0x7602, -1);
        if (!M_4A3D40(this, &field_ac8, 0x25ee, 0, 0x25, 0x226, 0xa4, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_ac8, 0x7605, -1);
        field_ac8->SetDisabled_4AF980(1);
        if (!M_4A3D40(this, &field_ad4, 0xfa2, 0, 0xd8, 0x226, 0xa4, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_ad4, 0x7532, -1);
        if (!M_4A3D40(this, &field_d28, 0x25ef, 0, 0x157, 0x1ea, 0x25, 0x25, 0xb, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_d28, 0x7601, -1);
        g_comm_handler_664520->SetMyReadiness_42F3E0(0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
    } else {
        if (!M_4A4010(this, &field_adc, 0x25, 0x1e0, 0x25, 0x25, 0, 0))
            return;
        if (!M_4A4570(this, &field_ae4, 0x25bf, 0x4f, 0x1e0, 0x96, 0x25, 0, 0, 1, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_adc, 0x7602, -1);
        if (!M_4A3D40(this, &field_ad4, 0xfa2, 0, 0x7e, 0x226, 0xa4, 0x25, 0, 0, 0))
            return;
        ((TEasy_Panel*)this)->M_4A6520((TPanel*)field_ad4, 0x7532, -1);
    }
    if (!M_4A3D40(this, &field_ae0, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    field_ae0->slot_06(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    T4920Btn* ok = field_ad4;
    ok->field_2a8 = 0x1b;
    ok->field_2ac = 0;
    ok->field_2b0 = 0;
    ok->field_2b4 = 0;
    SetTabRing_4FC3B0();
    CreateOptionRows_4FC7D0();
    g_comm_handler_664520->M_432C50(0, 0);
    sub_4378C0(g_669558, "$$$ CHAT SCREEN: UPDATE SUMMARY");
    UpdateSummary_4FB500();
    if (g_game_6645c4->Get9A9_4217B0()) {
        CopyPlayerSetup_4FC490();
        M_4FAB10();
    }
    (g_comm_handler_664520)->ClearReceivingFile_430A70();
    field_d94 = g_game_6645c4->soundSystem_80;
    g_comm_handler_664520->Set1C68_4329B0(1);
    field_da0 = g_comm_handler_664520->log_160c;
    sub_4378C0(g_669558, "$$$ CHAT SCREEN: CONSTRUCTOR DONE");
}
#endif

MATCH_FUNC(0x4F5A90)
TRIBE_Screen_MP_Setup* TRIBE_Screen_MP_Setup::D_4F5A90(int flags)
{
    ((Td4f6080*)this)->Other_4f6080();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4F5AB0)
void TRIBE_Screen_MP_Setup_Load::ResetFields_4F5AB0()
{
    int i;

    field_7f8 = 0;
    field_7fc = 0;
    field_800 = 0;
    field_808 = 0;
    field_80c = 0;
    title_810 = 0;
    field_814 = 0;
    field_818 = 0;
    field_d64 = 0;
    music_pending_7e4 = 0;
    notify_who_7e8 = 0;
    notify_code_7ec = 0;
    notify_id1_7f0 = 0;
    notify_id2_7f4 = 0;
    countdown_end_dac = 0;
    countdown_secs_db0 = 0;
    ignore_commands_da8 = 0;
    sound_b9c = -1;
    field_ba0 = -1;
    for (i = 0; i < 8; i++) {
        latency_time_d68[i] = 0;
        player_drop_9a0[i] = 0;
        civ_drop_9c0[i] = 0;
        array_9e0[i] = 0;
        percent_940[i] = 0;
        color_btn_960[i] = 0;
        team_btn_980[i] = 0;
        name_label_840[i] = 0;
        latency_860[i] = 0;
        civ_label_880[i] = 0;
        array_8a0[i] = 0;
        cd_label_8c0[i] = 0;
        array_8e0[i] = 0;
        color_label_900[i] = 0;
        team_label_920[i] = 0;
    }
    chat_input_a00 = 0;
    field_a04 = 0;
    field_a0c = 0;
    chat_a08 = 0;
    field_b90 = 0;
    settings_btn_a10 = 0;
    info_text_a14 = 0;
    field_a18 = 0;
    for (i = 0; i < 20; i++) {
        summary_a1c[i] = 0;
        array_a6c[i] = 0;
        reset_flags_cc8[i] = 1;
    }
    other_players_lbl_abc = 0;
    other_players_ac0 = 0;
    field_ac4 = 0;
    field_ae4 = 0;
    start_btn_ac8 = 0;
    field_acc = 0;
    field_ad0 = 0;
    cancel_btn_ad4 = 0;
    field_ad8 = 0;
    ready_btn_adc = 0;
    close_btn_ae0 = 0;
    game_type_lbl_ae8 = 0;
    game_type_aec = 0;
    map_type_lbl_af0 = 0;
    map_type_af4 = 0;
    map_size_lbl_af8 = 0;
    map_size_afc = 0;
    victory_lbl_b20 = 0;
    victory_b24 = 0;
    score_lbl_b28 = 0;
    score_b2c = 0;
    time_lbl_b30 = 0;
    time_b34 = 0;
    difficulty_lbl_b00 = 0;
    difficulty_b04 = 0;
    start_age_lbl_b10 = 0;
    start_age_b14 = 0;
    resources_lbl_b08 = 0;
    resources_b0c = 0;
    population_lbl_b18 = 0;
    population_b1c = 0;
    game_speed_lbl_b60 = 0;
    game_speed_b64 = 0;
    lock_speed_lbl_b70 = 0;
    lock_speed_b74 = 0;
    lock_teams_lbl_b78 = 0;
    lock_teams_b7c = 0;
    record_b84 = 0;
    for (i = 0; i < 5; i++) {
        array_b38[i] = 0;
        array_b4c[i] = 0;
    }
    game_speed_lbl_b60 = 0;
    game_speed_b64 = 0;
    lock_speed_lbl_b70 = 0;
    lock_speed_b74 = 0;
    lock_teams_lbl_b78 = 0;
    lock_teams_b7c = 0;
    map_type_index_b94 = -2;
    field_b98 = 0;
    kick_player_ba4 = 0;
    my_civ_bac = 0;
    field_bb0 = -1;
    my_color_bb4 = 0;
    my_team_bb8 = 0;
    field_bbc = 0;
    name_bc0 = 0;
    no_scenario_cc0 = g_game_6645c4->IsZero928_421770();
    selectable_count_d20 = 8;
    player_count_ba8 = 8;
    field_cc4 = 0;
    player_table_d18 = 0;
    field_d1c = 0;
    field_d24 = 0;
    ip_btn_d28 = 0;
    tech_tree_btn_d2c = 0;
    reset_btn_d30 = 0;
    ready_d34 = 0;
    for (i = 0; i < 8; i++)
        array_d40[i] = 0;
    field_d60 = 0;
    settings_dirty_d88 = 0;
    g_game_6645c4->Set9D0_421B60(0);
    if (g_game_6645c4->Get9AA_4217C0()) {
        g_game_6645c4->Set9D4_421AB0(0);
        g_game_6645c4->Set9D8_421AC0(0);
        g_game_6645c4->Set928_421A60(0);
        g_game_6645c4->M_421A80(g_662be0);
        g_game_6645c4->playerProfile_1C->Apply_465140();
        g_game_6645c4->SetInt_5BAF20(1);
        g_game_6645c4->SetInt_5BAF40(1);
        g_game_6645c4->Set9B3_421B90(8);
        g_game_6645c4->Set9B1_421B70(1);
        g_game_6645c4->Set9AE_421B40(0);
        g_game_6645c4->SetByte_5BB180(0);
        g_game_6645c4->SetByte_5BB170(1);
        g_game_6645c4->Set9BF_421710(0);
        g_game_6645c4->SetByte_5BB1D0(0);
        g_game_6645c4->SetByte_5BB1E0(0);
        g_game_6645c4->SetByte_5BB1F0(0);
        g_game_6645c4->SetByte_5BB210(0);
        g_game_6645c4->Set9AE_421B40(0);
        sub_5FCA3B(timeGetTime());
        for (i = 0; i < 8; i++) {
            default_colors_d38[i] = (unsigned char)(i + 1);
            g_game_6645c4->SetByte_5BAFA0(i, 0x1e);
            g_game_6645c4->SetInt_5BAFD0(i, i);
            g_game_6645c4->SetBit_421BB0(i, 0);
            g_game_6645c4->M_421BD0(i, g_64d4ac);
            g_game_6645c4->Set_5BB000(i, default_colors_d38[i]);
            g_game_6645c4->Set_421C30(i, 1);
            g_game_6645c4->SetByte2_5BB040(i, 0);
            g_game_6645c4->SetRecord_5BB080(i, 0);
        }
        if (g_comm_handler_664520->IsHost_42D490()) {
            g_game_6645c4->M_421BD0(0, g_64d4ac);
            g_game_6645c4->slot_019();
            settings_dirty_d88 = 0;
        }
    } else {
        sub_5FCA3B(timeGetTime());
        g_game_6645c4->playerProfile_1C->ApplySetup_465110();
        g_game_6645c4->Set9D4_421AB0(0);
        g_game_6645c4->Set9D8_421AC0(0);
        g_game_6645c4->SetInt_5BAF20(1);
        g_game_6645c4->SetInt_5BAF40(1);
        g_game_6645c4->Set9B1_421B70(1);
        g_game_6645c4->Set9AE_421B40(1);
        g_game_6645c4->SetByte_5BB180(0);
        g_game_6645c4->SetByte_5BB170(1);
        g_game_6645c4->SetByte_5BB1D0(0);
        g_game_6645c4->SetByte_5BB210(0);
        for (i = 0; i < 8; i++) {
            g_game_6645c4->SetBit_421BB0(i, 0);
            g_game_6645c4->M_421BD0(i, g_64d4ac);
        }
        if (g_game_6645c4->Get928_421760())
            g_game_6645c4->Set_5BAF70(0, 0);
    }
}

MATCH_FUNC(0x4F6080)
C_vt6258F8_4F6080::~C_vt6258F8_4F6080()
{
    int i;
    if (player_table_d18) {
        player_table_d18->Destroy_4(1);
        player_table_d18 = 0;
    }
    g_comm_handler_664520->AbortTransfers_431680();
    g_comm_handler_664520->ClearReceivingFile_430A70();
    g_panel_system_66ea48.DestroyPanel_49F960("Game Settings Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
    if (g_game_6645c4->Get9AA_4217C0())
        g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Select Tribe Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Kick Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("SessionCancelledOKDialog");
    g_panel_system_66ea48.DestroyPanel_49F960("OKDialog");
    g_panel_system_66ea48.DestroyPanel_49F960("YesNoDialog");
    Destroy_4A2120(&title_7f8);
    Destroy_4A2120(&field_7fc);
    Destroy_4A2120(&field_800);
    Destroy_4A2120(&field_808);
    Destroy_4A2120(&field_80c);
    Destroy_4A2120(&field_810);
    Destroy_4A2120(&field_814);
    Destroy_4A2120(&field_818);
    Destroy_4A2120(&info_text_a14);
    for (i = 0; i < 8; i++) {
        Destroy_4A2120(&player_drop_9a0[i]);
        Destroy_4A2120(&civ_drop_9c0[i]);
        Destroy_4A2120(&field_9e0[i]);
        Destroy_4A2120(&color_btn_960[i]);
        Destroy_4A2120(&team_btn_980[i]);
        Destroy_4A2120(&name_label_840[i]);
        Destroy_4A2120(&ai_list_860[i]);
        Destroy_4A2120(&civ_label_880[i]);
        Destroy_4A2120(&field_8a0[i]);
        Destroy_4A2120(&cd_label_8c0[i]);
        Destroy_4A2120(&field_8e0[i]);
        Destroy_4A2120(&color_label_900[i]);
        Destroy_4A2120(&team_label_920[i]);
        Destroy_4A2120(&percent_940[i]);
    }
    Destroy_4A2120(&chat_input_a00);
    Destroy_4A2120(&field_a04);
    Destroy_4A2120(&chat_a08);
    Destroy_4A2120(&field_a0c);
    Destroy_4A2120(&settings_btn_a10);
    Destroy_4A2120(&info_text_a14);
    Destroy_4A2120(&field_a18);
    for (i = 0; i < 20; i++) {
        Destroy_4A2120(&summary_a1c[i]);
        Destroy_4A2120(&field_a6c[i]);
    }
    Destroy_4A2120(&map_size_lbl_af8);
    Destroy_4A2120(&map_size_afc);
    Destroy_4A2120(&map_type_lbl_af0);
    Destroy_4A2120(&map_type_af4);
    Destroy_4A2120(&other_players_lbl_abc);
    Destroy_4A2120(&other_players_ac0);
    Destroy_4A2120(&field_ac4);
    Destroy_4A2120(&victory_lbl_b20);
    Destroy_4A2120(&victory_b24);
    Destroy_4A2120(&start_btn_ac8);
    Destroy_4A2120(&cancel_btn_ad4);
    Destroy_4A2120(&close_btn_ae0);
    Destroy_4A2120(&game_type_lbl_ae8);
    Destroy_4A2120(&game_type_aec);
    Destroy_4A2120(&map_type_lbl_af0);
    Destroy_4A2120(&map_type_af4);
    Destroy_4A2120(&map_size_lbl_af8);
    Destroy_4A2120(&map_size_afc);
    Destroy_4A2120(&victory_lbl_b20);
    Destroy_4A2120(&victory_b24);
    Destroy_4A2120(&score_lbl_b28);
    Destroy_4A2120(&score_b2c);
    Destroy_4A2120(&time_lbl_b30);
    Destroy_4A2120(&time_b34);
    Destroy_4A2120(&difficulty_lbl_b00);
    Destroy_4A2120(&difficulty_b04);
    Destroy_4A2120(&start_age_lbl_b10);
    Destroy_4A2120(&start_age_b14);
    Destroy_4A2120(&resources_lbl_b08);
    Destroy_4A2120(&resources_b0c);
    Destroy_4A2120(&population_lbl_b18);
    Destroy_4A2120(&population_b1c);
    for (i = 0; i < 5; i++) {
        Destroy_4A2120(&check_b38[i]);
        Destroy_4A2120(&check_lbl_b4c[i]);
    }
    Destroy_4A2120(&game_speed_lbl_b60);
    Destroy_4A2120(&game_speed_b64);
    Destroy_4A2120(&lock_speed_lbl_b70);
    Destroy_4A2120(&lock_speed_b74);
    Destroy_4A2120(&lock_teams_lbl_b78);
    Destroy_4A2120(&lock_teams_b7c);
    Destroy_4A2120(&record_lbl_b80);
    Destroy_4A2120(&record_b84);
    Destroy_4A2120(&reveal_map_lbl_b68);
    Destroy_4A2120(&reveal_map_b6c);
    Destroy_4A2120(&ready_btn_adc);
    Destroy_4A2120(&field_ae4);
    Destroy_4A2120(&ip_btn_d28);
    Destroy_4A2120(&tech_tree_btn_d2c);
    Destroy_4A2120(&field_ad8);
    Destroy_4A2120(&reset_btn_d30);
    delete shapes_b90;
}

// wave 3 2026-12-21 (blk 17 -> 7): the sound manager read through an inline accessor Snd_4F6610() at
// all seven sites (single sites 11..27). Left: the -1/changed arm layout (nested goto 32, full arms 12).
// wave 4 2026-12-21: the per-arm `snd = sm` form (the original loads the manager in the -1 and same-civ
// arms before the shared LoadEx) with every 2^8 accessor/direct choice over its eight manager reads:
// 22..32 (the two IsPlaying heads are no longer hoisted above the je).
WIP_FUNC(0x4F6610)
int TRIBE_Screen_MP_Setup_Load::PlayCivMusic_4F6610()
{
    char buf[0x400];
    if (!Snd_4F6610())
        return 0;
    g_game_6645c4->Hook_421E60();
    int p = g_comm_handler_664520->GetMe_42D470() - 1;
    if (p < 0 || p > 7)
        return 0;
    if (!civ_drop_9c0[p])
        return 0;
    switch (civ_drop_9c0[p]->M_4B2A90()) {
    case 1: sub_5FCE14(buf, "stream\\british.mp3"); break;
    case 7: sub_5FCE14(buf, "stream\\byzantin.mp3"); break;
    case 13: sub_5FCE14(buf, "stream\\celt.mp3"); break;
    case 6: sub_5FCE14(buf, "stream\\chinese.mp3"); break;
    case 2: sub_5FCE14(buf, "stream\\french.mp3"); break;
    case 3: sub_5FCE14(buf, "stream\\goth.mp3"); break;
    case 5: sub_5FCE14(buf, "stream\\japanese.mp3"); break;
    case 12: sub_5FCE14(buf, "stream\\mongol.mp3"); break;
    case 8: sub_5FCE14(buf, "stream\\persian.mp3"); break;
    case 9: sub_5FCE14(buf, "stream\\saracen.mp3"); break;
    case 4: sub_5FCE14(buf, "stream\\teuton.mp3"); break;
    case 10: sub_5FCE14(buf, "stream\\turk.mp3"); break;
    case 11: sub_5FCE14(buf, "stream\\viking.mp3"); break;
    case 30: sub_5FCE14(buf, "stream\\random.mp3"); break;
    default: return 0;
    }
    if (field_ba0 == -1) {
        field_ba0 = civ_drop_9c0[p]->M_4B2A90();
    } else if (field_ba0 != civ_drop_9c0[p]->M_4B2A90()) {
        if (Snd_4F6610()->IsPlaying_5217F0(sound_b9c)) {
            Snd_4F6610()->Stop_521720(sound_b9c);
            Snd_4F6610()->Release_521470(sound_b9c);
        }
        field_ba0 = civ_drop_9c0[p]->M_4B2A90();
    } else {
        if (Snd_4F6610()->IsPlaying_5217F0(sound_b9c))
            return 0;
    }
    sound_b9c = Snd_4F6610()->LoadEx_521090((int)buf, 1, 0, 6);
    Snd_4F6610()->Play_5215F0(sound_b9c);
    return 0;
}

MATCH_FUNC(0x4F6850)
int TRIBE_Screen_MP_Setup_Load::Idle_4F6850()
{
#ifndef MATCHED_NATIVE
    unsigned long now = timeGetTime();
    if (music_pending_7e4 && g_game_6645c4->soundManager_90) {
        if (!g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
            V_c4(notify_who_7e8, notify_code_7ec, notify_id1_7f0, notify_id2_7f4);
            return 1;
        }
    } else {
        if (!g_game_6645c4->field_200)
            g_game_6645c4->Hook_421EC0();
        if (g_game_6645c4->Get9AA_4217C0()) {
            g_comm_handler_664520->M_433350();
            if (field_d64 == 0) {
                field_d64 = now;
            } else if (now - field_d64 > 200) {
                field_d64 = now;
                for (int i = 0; i < 8; i++) {
                    char buf[20];
                    TCommunications_Handler* g = g_comm_handler_664520;
                    int lat = g->turnTiming_15f8->Latency_438910(i + 1);
                    if (lat >= 0 && i != g_comm_handler_664520->GetMe_42D470() - 1) {
                        if (latency_time_d68[i] == 0)
                            latency_time_d68[i] = now;
                        ((Sprintf3Fn_4F6850)sub_5FCE14)(buf, 0x64daf4, lat);
                        latency_860[i]->SetVisible_14(1);
                    } else {
                        latency_time_d68[i] = 0;
                        buf[0] = 0;
                        latency_860[i]->SetText_fc(g_662be0, 0);
                        latency_860[i]->SetVisible_14(0);
                    }
                    if ((unsigned int)lat <= 400)
                        latency_860[i]->SetColor_4BBA80(0xff00, 0);
                    else if ((unsigned int)lat <= 1000)
                        latency_860[i]->SetColor_4BBA80(0xffff, 0);
                    else
                        latency_860[i]->SetColor_4BBA80(0xff, 0);
                    if (now - latency_time_d68[i] > 5000)
                        latency_860[i]->SetText_fc(buf, 0);
                }
            }
            if (field_d60 && g_comm_handler_664520->IsHost_42D490())
                g_comm_handler_664520->SendSharedData_428C20(0, 1);
            field_d60 = now;
            if (countdown_end_dac) {
                if (!g_comm_handler_664520->AllReady_42F680() && g_comm_handler_664520->IsHost_42D490()) {
                    StopCountdown_4F6B70(1);
                } else {
                    unsigned int secs = 10 - (timeGetTime() - countdown_end_dac) / 1000;
                    if (secs == 0 || secs > 10) {
                        countdown_end_dac = 0;
                        countdown_secs_db0 = 0;
                        if (g_comm_handler_664520->IsHost_42D490() && !V_168(0)) {
                            start_btn_ac8->SetDisabled_4AF980(0);
                            Countdown_4F6BE0(0x29a);
                        }
                        return 1;
                    }
                    if (secs != countdown_secs_db0) {
                        countdown_secs_db0 = secs;
                        if (g_comm_handler_664520->IsHost_42D490()) {
                            Countdown_4F6BE0(countdown_secs_db0);
                            return M_4A1160();
                        }
                        if (countdown_secs_db0 == 10 || countdown_secs_db0 == 5 || countdown_secs_db0 == 1) {
                            ShowCountdown_4F9520(countdown_secs_db0);
                            return M_4A1160();
                        }
                    }
                }
            }
        }
        return M_4A1160();
    }
    return 1;
#else
    return 1;
#endif
}

// 0x4F6B70 — stop a running launch countdown: re-enable the start button,
// reset via slot 92 and broadcast the abort (a 1: 0x29A, a 2: 0x29B).
MATCH_FUNC(0x4F6B70)
void TRIBE_Screen_MP_Setup::StopCountdown_4F6B70(int a)
{
    if (g_comm_handler_664520->IsHost_42D490() && countdown_end_dac) {
        ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(0);
        UpdateControls_4FE3B0(0);
        if (a == 1)
            Countdown_4F6BE0(0x29a);
        else if (a == 2)
            Countdown_4F6BE0(0x29b);
        countdown_end_dac = 0;
        countdown_secs_db0 = 0;
    }
}

MATCH_FUNC(0x4F6BE0)
void TRIBE_Screen_MP_Setup::Countdown_4F6BE0(int code)
{
    T4F6BE0Msg msg;
    sub_4378C0(g_comm_handler_664520->log_160c, 1, "Sending countdown message: secstillstart", code);
    msg.type_01 = 0x37;
    msg.code_08 = code;
    g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
    if (code == 10 || code == 5 || code == 1 || code == 0x29a)
        ShowCountdown_4F9520(code);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F6C50)
int TRIBE_Screen_MP_Setup::Notify_4F6C50(TPanel* who, int code, int id1, int id2)
{
    if (who) {
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "IPDialog")) {
            g_panel_system_66ea48.DestroyPanel_49F960("IPDialog");
            RefreshPlayers_4FAB10();
            return 1;
        }
        if (who == start_btn_ac8 && code == 1) {
            if (g_game_6645c4->Get9AA_4217C0()) {
                if (g_comm_handler_664520->IsHost_42D490())
                    g_game_6645c4->playerProfile_1C->ReadSetup2_465120();
            } else {
                TSound_Driver* snd = g_game_6645c4->soundManager_90;
                void* mus = g_game_6645c4->soundSystem_80;
                if (snd || mus) {
                    int vol = -10000;
                    if (mus)
                        vol = ((TPanel*)mus)->Get_4A2060();
                    if (!music_pending_7e4 && vol > -9000) {
                        notify_who_7e8 = who;
                        notify_code_7ec = 1;
                        notify_id1_7f0 = id1;
                        notify_id2_7f4 = id2;
                        ((TRIBE_Screen_MP_Setup_Load*)this)->PlayCivMusic_4F6610();
                        music_pending_7e4 = 1;
                        return 1;
                    }
                }
                if (!g_game_6645c4->Get928_421760())
                    g_game_6645c4->playerProfile_1C->ReadSetup_465100();
            }
            music_pending_7e4 = 0;
            if (!LaunchCheck_4F8000(1) && g_comm_handler_664520->IsHost_42D490())
                ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(0);
            return 1;
        }
        if (who == ready_btn_adc && code == 1) {
            if (!field_d9c && (g_comm_handler_664520->IsSending_431750() || g_comm_handler_664520->IsReceiving_431740())) {
                UpdateControls_4FE3B0(0);
                field_d9c = 1;
            }
            if (((TButtonPanel*)ready_btn_adc)->GetState_4AF9F0()) {
                if (g_comm_handler_664520->IsReceiving_431740() || g_comm_handler_664520->IsSending_431750()) {
                    ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
                    MessageBox_4A5D40(GetString_4A2180(0x263b), 0, 0x1c2, 0x64, 1);
                    return 1;
                }
                if (g_comm_handler_664520->field_475c) {
                    ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
                    MessageBoxId_4A5CE0(0x3341, 0, 0x1c2, 0x64, 1);
                    return 1;
                }
                if (field_db8 && !field_db4) {
                    ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
                    MessageBox_4A5D40(GetString_4A2180(0x2f50), 0, 0x1c2, 0x64, 1);
                    return 1;
                }
                if (!((RGE_Action_Bird*)g_comm_handler_664520)->M_409A10() && !g_comm_handler_664520->Get26A4_432B50()) {
                    sub_4378C0(g_669558, "$$$ SELECTED I'M READY");
                    if (g_comm_handler_664520->IsHost_42D490()) {
                        StoreSettings_4FED00();
                        g_comm_handler_664520->SetMyReadiness_42F3E0(1, 0, 0, 0, 0, 0, 0, 0, 0, 1);
                    } else {
                        if ((unsigned char)g_game_6645c4->Get_421880(0) != g_64d4ac) {
                            ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
                            MessageBox_4A5D40(GetString_4A2180(0x25e3), 0, 0x1c2, 0x64, 1);
                            return 1;
                        }
                        int me = g_comm_handler_664520->GetMe_42D470() - 1;
                        sub_4378C0(g_669558, "$$$ SAVING MYCIV & MYTEAM");
                        my_civ_bac = civ_drop_9c0[me]->M_4B2A90();
                        field_bb0 = field_9e0[me]->M_4B2A90();
                        my_color_bb4 = color_btn_960[me]->GetNotifyId1_4AFA00();
                        my_team_bb8 = team_btn_980[me]->GetState_4AF9F0() + 1;
                        if (g_game_6645c4->Get928_421760()) {
                            char name[260];
                            sub_5FCE14(name, "%s.scn", g_game_6645c4->Ptr9A9_4217A0());
                            field_bbc = g_game_6645c4->M_4221E0(name);
                        } else {
                            field_bbc = 0;
                        }
                        g_comm_handler_664520->SetMyReadiness_42F3E0(1, my_civ_bac, field_bb0 + 1, g_game_6645c4->CheckCD_41F0C0(0) + 1,
                                           my_color_bb4, my_team_bb8, field_bbc, g_64d4ac, 0, 0xe);
                    }
                    if (chat_input_a00 && chat_input_a00->active_6c)
                        SetCurrChild_4A1DD0(chat_input_a00);
                    ready_d34 = 1;
                    RefreshPlayers_4FAB10();
                    UpdateControls_4FE3B0(0);
                } else {
                    ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
                    if (((RGE_Action_Bird*)g_comm_handler_664520)->M_409A10())
                        MessageBox_4A5D40(GetString_4A2180(0x25f4), 0, 0x1c2, 0x64, 1);
                    else
                        MessageBox_4A5D40(GetString_4A2180(0x25f5), 0, 0x1c2, 0x64, 1);
                    return 1;
                }
            } else {
                sub_4378C0(g_669558, "$$$ SELECTED NOT READY");
                int n = g_comm_handler_664520->IsHost_42D490() ? 0 : g_game_6645c4->CheckCD_41F0C0(0) + 1;
                g_comm_handler_664520->SetMyReadiness_42F3E0(0, 0, 0, n, 0, 0, 0, 0, 2, 0xe);
                if (chat_input_a00 && chat_input_a00->active_6c)
                    SetCurrChild_4A1DD0(chat_input_a00);
                ready_d34 = 0;
                RefreshPlayers_4FAB10();
            }
            StopCountdown_4F6B70(1);
            tech_tree_btn_d2c->SetDisabled_4AF980(ready_d34);
            if (g_comm_handler_664520->IsHost_42D490()) {
                ((TButtonPanel*)settings_btn_a10)->SetDisabled_4AF980(ready_d34);
                ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(ready_d34 == 0);
                g_game_6645c4->slot_019();
                settings_dirty_d88 = 0;
            }
            return 1;
        }
        if (who == panel_ad8 && code == 1) {
            BusyOn_4A61E0();
            return 1;
        }
        if (who == close_btn_ae0 && code == 1) {
            if (g_game_6645c4->Get9AA_4217C0()) {
                if (g_comm_handler_664520->IsHost_42D490())
                    g_game_6645c4->playerProfile_1C->ReadSetup2_465120();
            } else if (!g_game_6645c4->Get928_421760()) {
                g_game_6645c4->playerProfile_1C->ReadSetup_465100();
            }
            if (g_game_6645c4->soundManager_90 && g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
                g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
                g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
            }
            g_comm_handler_664520->SendHostExit_42A990();
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if (who == cancel_btn_ad4 && code == 1) {
            if (g_game_6645c4->Get9AA_4217C0()) {
                if (g_comm_handler_664520->IsHost_42D490())
                    g_game_6645c4->playerProfile_1C->ReadSetup2_465120();
            } else if (!g_game_6645c4->Get928_421760()) {
                g_game_6645c4->playerProfile_1C->ReadSetup_465100();
            }
            if (g_game_6645c4->soundManager_90 && g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
                g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
                g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
            }
            for (int i = 0; i < 8; i++)
                g_game_6645c4->SetRecord_5BB080(i, 0);
            g_comm_handler_664520->SendHostExit_42A990();
            Cancel_4F9170(0);
            return 1;
        }
        if (who == ip_btn_d28 && code == 1) {
            ShowIP_4F8EE0();
            return 1;
        }
        if (who == reset_btn_d30 && code == 1)
            ResetSettings_4FDEA0();
        if (who == tech_tree_btn_d2c && code == 1) {
            g_game_6645c4->Hook_421E60();
            if (!g_game_6645c4->world_41C)
                g_game_6645c4->CreateWorld_5B57F0();
            int idx = g_game_6645c4->Get9AA_4217C0() ? g_comm_handler_664520->GetMe_42D470() - 1 : 0;
            int civ = civ_drop_9c0[idx]->M_4B2A90();
            if (civ == 30)
                civ = 1;
            int c = civ > 0 ? civ : 1;
            T6258TechTree* t = new T6258TechTree(this, 0, c);
            if (t) {
                if (!t->field_dc) {
                    g_panel_system_66ea48.SetCurrentPanel_49F770("One Button Tech Tree Screen", 0);
                    return 1;
                }
                t->Destroy_00(1);
            }
            return 1;
        }
        if (code == 1 || code == 4) {
            for (int i = 0; i < 8; i++) {
                if (who == color_btn_960[i]) {
                    g_game_6645c4->Set_5BB000(i, color_btn_960[i]->GetNotifyId1_4AFA00());
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        if (g_comm_handler_664520->IsHost_42D490())
                            g_game_6645c4->slot_019();
                        else
                            my_color_bb4 = color_btn_960[i]->GetNotifyId1_4AFA00();
                    }
                    T6258Msg msg;
                    msg.cmd_1 = 0x35;
                    msg.value_8 = color_btn_960[i]->GetNotifyId1_4AFA00();
                    g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
                    return 1;
                }
                if (who == team_btn_980[i]) {
                    g_game_6645c4->Set_421C30(i, team_btn_980[i]->GetState_4AF9F0() + 1);
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        if (g_comm_handler_664520->IsHost_42D490())
                            g_game_6645c4->slot_019();
                        else
                            my_team_bb8 = team_btn_980[i]->GetState_4AF9F0() + 1;
                    }
                    T6258Msg msg;
                    msg.cmd_1 = 0x36;
                    msg.value_8 = team_btn_980[i]->GetState_4AF9F0() + 1;
                    g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
                    return 1;
                }
            }
        }
        if (who == chat_input_a00 && code == 0 && ((TEditPanel*)chat_input_a00)->GetText_4B32E0()
            && *((TEditPanel*)chat_input_a00)->GetText_4B32E0()) {
            if (*((TEditPanel*)chat_input_a00)->GetText_4B32E0() == ';') {
                for (int i = 0; i < 8; i++) {
                    if (team_btn_980[i]->GetState_4AF9F0() + 1 == team_btn_980[g_comm_handler_664520->GetMe_42D470() - 1]->GetState_4AF9F0() + 1)
                        g_chat_log_664524->SetChatTo_422D50(i + 1, 1);
                    else
                        g_chat_log_664524->SetChatTo_422D50(i + 1, 0);
                }
                g_comm_handler_664520->ChatToSelected_42A630((int)((TEditPanel*)chat_input_a00)->GetText_4B32E0());
            } else {
                g_comm_handler_664520->ChatToAll_42A6A0(((TEditPanel*)chat_input_a00)->GetText_4B32E0());
            }
            ((TEditPanel*)chat_input_a00)->SetText_4B3160(g_662be0);
            return 1;
        }
        if (who == game_type_aec && code == 0) {
            UpdateControls_4FE3B0(0);
            if (game_type_aec->M_4B2A90() == 3) {
                g_game_6645c4->Hook_421E60();
                new T6258ScnScreen;
                g_panel_system_66ea48.SetCurrentPanel_49F770("Select Scenario Screen", 0);
                return 1;
            }
            map_type_index_b94 = game_type_aec->M_4B2A90();
            StoreSettings_4FED00();
            return 1;
        }
        if (who == victory_b24 && code == 0) {
            UpdateControls_4FE3B0(0);
            StoreSettings_4FED00();
            return 1;
        }
        if (who == reveal_map_b6c && code == 0) {
            UpdateControls_4FE3B0(0);
            StoreSettings_4FED00();
            return 1;
        }
        if (who == other_players_ac0 && code == 0) {
            g_game_6645c4->Set9B3_421B90(other_players_ac0->M_4B2A90());
            UpdateSummary_4FB500();
            return 1;
        }
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "Select Scenario Screen")) {
            if (code == 1) {
                info_text_a14->SetTextLines_FC(g_game_6645c4->Ptr9A9_4217A0(), 0);
                map_type_index_b94 = game_type_aec->M_4B2A90();
                StoreSettings_4FED00();
            } else if (code == 2) {
                game_type_aec->SelectByValue_4B2810(game_type_aec->M_4B2A10(map_type_index_b94));
                UpdateControls_4FE3B0(0);
            }
            if (game_type_aec->M_4B2A90() == 3)
                field_db4 = 1;
            return 1;
        }
        if (code == 0 && (who == map_type_af4 || who == map_size_afc || who == difficulty_b04 || who == resources_b0c
                || who == start_age_b14 || who == population_b1c || who == victory_b24 || who == score_b2c
                || who == time_b34 || who == game_speed_b64)) {
            StoreSettings_4FED00();
            return 1;
        }
        if (code == 1 && (who == team_together_b3c || who == all_techs_b44 || who == allow_cheats_b48 || who == lock_speed_b74
                || who == lock_teams_b7c)) {
            StoreSettings_4FED00();
            return 1;
        }
        if (code == 1 && who == record_b84)
            g_game_6645c4->Set9D0_421B60(record_b84->GetState_4AF9F0());
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "SessionCancelledOKDialog")) {
            g_panel_system_66ea48.DestroyPanel_49F960("SessionCancelledOKDialog");
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "Game Settings Screen")) {
            if (code) {
                UpdateSummary_4FB500();
                if (!g_game_6645c4->Get9A9_4217B0()) {
                    g_game_6645c4->slot_019();
                    settings_dirty_d88 = 0;
                }
            }
            g_panel_system_66ea48.SetCurrentPanel_49F770("MP Setup Screen", 0);
            return 1;
        }
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "Kick Dialog")) {
            if (code == 0) {
                int sel = player_drop_9a0[kick_player_ba4 - 1]->M_4B2A90();
                g_comm_handler_664520->Kick_42F940(kick_player_ba4);
                g_comm_handler_664520->SetPlayerState_42D5B0(kick_player_ba4, sel);
                player_drop_9a0[kick_player_ba4 - 1]->SelectByValue_4B2810(player_drop_9a0[kick_player_ba4 - 1]->M_4B2A10(sel));
            } else {
                player_drop_9a0[kick_player_ba4 - 1]->SelectByValue_4B2810(0);
            }
            ((T6258Dialog*)who)->Destroy_00(1);
            return 1;
        }
        if (code == 0) {
            for (int i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
                if (who == player_drop_9a0[i]) {
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        if (player_drop_9a0[i]->M_4B29F0() > 0 && g_comm_handler_664520->IsHumanPlayer_42D610(i + 1))
                            AskKick_4FC310(i + 1);
                        else
                            g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, player_drop_9a0[i]->M_4B2A90());
                    } else {
                        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, player_drop_9a0[i]->M_4B2A90());
                        if (player_drop_9a0[i]->M_4B2A90() == 2) {
                            color_btn_960[i]->SetActive_14(1);
                            civ_drop_9c0[i]->SetActive_14(1);
                            team_btn_980[i]->SetActive_14(1);
                            color_label_900[i]->SetActive_14(0);
                            civ_label_880[i]->SetActive_14(0);
                            team_label_920[i]->SetActive_14(0);
                        } else if (player_drop_9a0[i]->M_4B2A90() == 4) {
                            color_btn_960[i]->SetActive_14(0);
                            civ_drop_9c0[i]->SetActive_14(1);
                            team_btn_980[i]->SetActive_14(1);
                            color_label_900[i]->SetActive_14(0);
                            civ_label_880[i]->SetActive_14(0);
                            team_label_920[i]->SetActive_14(0);
                        } else {
                            color_btn_960[i]->SetActive_14(0);
                            civ_drop_9c0[i]->SetActive_14(0);
                            team_btn_980[i]->SetActive_14(0);
                        }
                    }
                    if (player_drop_9a0[i]->M_4B2A90() == 2) {
                        g_game_6645c4->SetRecord_5BB080(i, 0);
                    } else if (player_drop_9a0[i]->M_4B2A90() == 4) {
                        if (!strcmp(player_drop_9a0[i]->GetSelectedText_4B2A50(), GetString_4A2180(0x25d3))
                            || !strcmp(player_drop_9a0[i]->GetSelectedText_4B2A50(), GetString_4A2180(0x25d6)))
                            g_game_6645c4->SetRecord_5BB080(i, 0);
                        else
                            g_game_6645c4->SetRecord_5BB080(i, player_drop_9a0[i]->GetSelectedText_4B2A50()
                                                      + strlen(GetString_4A2180(0x34bd)));
                    }
                    return 1;
                }
                if (who == civ_drop_9c0[i]) {
                    g_game_6645c4->SetByte_5BAFA0(i, civ_drop_9c0[i]->M_4B2A90());
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        if (g_comm_handler_664520->IsHost_42D490())
                            g_game_6645c4->slot_019();
                        else
                            my_civ_bac = civ_drop_9c0[i]->M_4B2A90();
                        T6258Msg msg;
                        msg.cmd_1 = 0x34;
                        msg.value_8 = civ_drop_9c0[i]->M_4B2A90();
                        g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
                        return 1;
                    }
                    return 1;
                }
                if (who == field_9e0[i]) {
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        g_game_6645c4->SetInt_5BAFD0(i, field_9e0[i]->M_4B2A90());
                        if (g_comm_handler_664520->IsHost_42D490()) {
                            g_game_6645c4->slot_019();
                            return 1;
                        }
                        field_bb0 = field_9e0[i]->M_4B2A90();
                        return 1;
                    }
                    g_game_6645c4->SetInt_5BAFD0(0, field_9e0[0]->M_4B2A90());
                    int n = 1;
                    for (int j = 0; j < 8; j++) {
                        if (j != g_game_6645c4->Get_5BAFC0(0) && player_table_d18->Get_4CEDC0(j)) {
                            g_game_6645c4->SetInt_5BAFD0(n, j);
                            n++;
                            if (n >= g_game_6645c4->Get9B3_4219F0())
                                break;
                        }
                    }
                    RefreshPlayers_4FAB10();
                    return 1;
                }
            }
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, id1, id2);
}
#endif

// W11-2: team loop as `switch (state) { case 2/4 }` (either case order): 196, the
// state-2 arm stays inline (orig puts it after the 2nd civ loop).
// WIP: blk 67 -> 66 via normalized team arm (st==2 first, else if st==4) and guided on 66 no gain (79 instr differ, was 78; permute: split second loop i into i_s1, negated/swap state arms, swapped teams++/used store; cleaned parens). Left: remaining register/scheduling differences.
// wave 5 2026-12-21 (blk 66 -> 5): the permuter's split `i_s1` copy of the 2nd civ loop counter removed
// (plain `for (i = 0; ..)`, 66 -> 7) and `teams++` before the used[] store in the state-2 arm (5).
// Left: the original lays the state-2 arm out of line after the 2nd civ loop (`cmp eax,2; je`, and a
// `jmp` after that loop's `mov ebp,[teams]`); ours keeps it inline. `st != 2` / `st == 4` first /
// `continue` / switch forms: 7..24.
WIP_FUNC(0x4F8000)
int TRIBE_Screen_MP_Setup::LaunchCheck_4F8000(int a)
{
    int used[8];
    char msg[256];
    char text[1024];
    int i;
    int humans;
    int teams;
    int k;
    int st;
    for (i = 1; i < 9; i++)
        g_chat_log_664524->SetChatTo_422D50(i, 1);
    if (g_game_6645c4->Get9A9_4217B0())
        StoreSettings_4FED00();
    int has4;
    has4 = 0;
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); ) {
        i++;
        if (g_comm_handler_664520->PlayerState_42D580(i) == 4) {
            has4 = 1;
            break;
        }
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!g_comm_handler_664520->IsHost_42D490())
            goto fail;
        if (!g_comm_handler_664520->AllReady_42F680()) {
            MessageBoxId_4A5CE0(0x25c1, 0, 0x1c2, 0x64, 1);
            return 0;
        }
        if (has4 && g_game_6645c4->IsZero928_421770()
            && (g_game_6645c4->Get_5BAEA0() == 0x15 || g_game_6645c4->Get_5BAEA0() == 0xf)) {
            MessageBoxId_4A5CE0(0x9cf, 0, 0x1c2, 0x64, 1);
            return 0;
        }
        if (g_game_6645c4->Get928_421760()) {
            for (i = 0; i < 8; i++) {
                if (i + 1 != g_comm_handler_664520->GetMe_42D470() && g_comm_handler_664520->PlayerState_42D580(i + 1) == 2
                    && field_d40[i] != field_bbc) {
                    ((Sprintf3_4F8000)sub_5FCE14)(text, GetString_4A2180(0x25e1), (int)g_comm_handler_664520->PlayerName_42DB70(i + 1));
                    M_4A5D40_alias(text, 0, 0x1c2, 0x64, 1);
                    return 0;
                }
            }
        }
        {
            for (i = 0; i < 8; i++) {
                if (i + 1 != g_comm_handler_664520->GetMe_42D470() && g_comm_handler_664520->PlayerState_42D580(i + 1) == 2
                    && (unsigned char)g_game_6645c4->Get_421880(i) != g_64d4ac) {
                    ((Sprintf3_4F8000)sub_5FCE14)(text, GetString_4A2180(0x25e2), (int)g_comm_handler_664520->PlayerName_42DB70(i + 1));
                    MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                    return 0;
                }
            }
        }
    }
    if (g_game_6645c4->Get928_421760() && !player_table_d18) {
        MessageBoxId_4A5CE0(0x25c2, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    if (g_game_6645c4->Get9AA_4217C0() && g_game_6645c4->Get928_421760()) {
        k = 0;
        for (i = 0; i < 8; i++) {
            st = g_comm_handler_664520->PlayerState_42D580(i + 1);
            if (st == 2 || st == 4) {
                g_game_6645c4->SetInt_5BAFD0(i, field_9e0[0]->M_4B2AB0(k));
                k++;
                if (k >= field_9e0[0]->list_100->GetLineCount_4BCE40())
                    k = 0;
            }
        }
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        for (i = 0; i < 8; i++)
            used[i] = 0;
        teams = 0;
        for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
            st = g_comm_handler_664520->PlayerState_42D580(i + 1);
            if (st == 2) {
                if (!used[g_game_6645c4->Get_5BAFF0(i) - 1]) {
                    teams++;
                    used[g_game_6645c4->Get_5BAFF0(i) - 1] = 1;
                }
            } else if (st == 4)
                teams++;
        }
        if (g_game_6645c4->Get928_421760()) {
            for (i = 0; i < 8; i++) {
                if (i + 1 != g_comm_handler_664520->GetMe_42D470() && g_comm_handler_664520->PlayerState_42D580(i + 1) == 2
                    && field_d40[i] != field_bbc) {
                    ((Sprintf3_4F8000)sub_5FCE14)(text, GetString_4A2180(0x25e1), (int)g_comm_handler_664520->PlayerName_42DB70(i + 1));
                    MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                    return 0;
                }
            }
        }
        if (teams < 2)
            goto few;
        if (g_game_6645c4->Get928_421760() && teams > player_count_ba8) {
            ((Sprintf3_4F8000)sub_5FCE14)(msg, GetString_4A2180(0x25c3), player_count_ba8);
            MessageBox_4A5D40(msg, 0, 0x1c2, 0x64, 1);
            return 0;
        }
        if (g_game_6645c4->Get928_421760() && field_d1c && teams != player_count_ba8) {
            ((Sprintf3_4F8000)sub_5FCE14)(msg, GetString_4A2180(0x25c5), player_count_ba8);
            MessageBox_4A5D40(msg, 0, 0x1c2, 0x64, 1);
            return 0;
        }
        humans = 0;
        for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); ) {
            i++;
            if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
                humans++;
        }
        if (humans < 2) {
        few:
            MessageBoxId_4A5CE0(0x25c6, 0, 0x1c2, 0x64, 1);
        fail:
            return 0;
        }
        g_game_6645c4->SetBit_421BB0(g_comm_handler_664520->GetMe_42D470() - 1, g_game_6645c4->CheckCD_41F0C0(0));
        if (!g_game_6645c4->CheckCD_41F0C0(humans)) {
            MessageBoxId_4A5CE0(0x7d9, 0, 0x1c2, 0x64, 1);
            return 0;
        }
    }
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
        if (g_comm_handler_664520->PlayerState_42D580(i + 1) == 4 && *g_game_6645c4->M_5BB060(i)) {
            if (strlen(player_drop_9a0[i]->GetSelectedText_4B2A50()) - strlen(GetString_4A2180(0x34bd)) > 30) {
                MessageBoxId_4A5CE0(0x34bc, 0, 0x1c2, 0x64, 1);
                return 0;
            }
        }
    }
    if (g_game_6645c4->Get9AA_4217C0() && a) {
        ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(1);
        UpdateControls_4FE3B0(1);
        countdown_end_dac = timeGetTime();
        countdown_secs_db0 = 0;
        return 1;
    }
    return Launch_4F8710();
}

#pragma intrinsic(memset)
// 0x4F8710 — the launch/settings pass of the setup screen: validate the
// scenario players, assign random colours, fix up civ/colour ids for the
// current game mode, rebuild the per-player tables and close the setup
// overlay; returns 1 when a game was started, 0 when the launch failed.
// WIP remainder: (1) colors[] init loop — original `xor edx,edx` before the
// ai rep-stosd then `lea eax,[edx+1]; mov [esp+edx*4+0x1c],eax; mov edx,eax;
// cmp edx,8; jl` (index form); ours strength-reduces to a pointer
// (`lea ecx,[esp+0x1c]; inc eax; mov [ecx],eax; add ecx,4`, +1 byte);
// tried for/while/1-based/unsigned/block-scoped counters. (2) tail block
// order: original inlines the fail path and `jne success` to a success tail
// placed after it; ours keeps success inline and the fail epilogue after
// (je fail), unchanged by `if (!launched)`, goto-success and launch-result
// arg forms. (3) dup check `cmp eax,ebp` (original) vs `cmp ebp,eax` (ours).
// wave 5 2026-12-21 (parked, blk 13 -> 4): (1) the colour counter declared before the ai/civs fills
// (`int c = 0;`, the original's early `xor edx,edx`) and written `int v = c + 1; colors[c] = v; c = v;`
// gives the index form; (2) `if (!launched) { MessageBox(.., launched, ..); return 0; }` gives the
// original's fail-inline layout and `push eax`. Left: the loop compares v (`cmp eax,8` before the copy,
// orig `mov edx,eax; cmp edx,8`; `c++`/`c = colors[c]`/`colors[c] = ++c`: 6..11) and (3): naming the
// j-side call result (`int a = Get(j); if (Get(i) != a)`) fixes both compares but swaps ready/n
// (ebp/ebx) in the second half (21..25 over 15 spellings and n positions).
// wave 6 2026-12-21 (blk 4 -> 2): both dup compares written `Get(i) != Get(j)` / `Get(i) == Get(j)`:
// C2 still calls Get(j) first (its call tree has the larger reshaping key) but keeps the source
// operand order in the cmp (`cmp eax,ebp` like the original). Left: the colour loop compares v
// (`cmp eax,8` before `mov edx,eax`); do-while/for(;;)-break/c++/int-long-unsigned v and c/`c = *&v`/
// `int* pc` forms: 2..6.
WIP_FUNC(0x4F8710)
int TRIBE_Screen_MP_Setup::Launch_4F8710()
{
    int ready = 0;
    char flag;
    if (g_game_6645c4->Get928_421760() && g_game_6645c4->Get_5BB0F0()) {
        RandomColors_4F8D70();
        if (g_game_6645c4->Get9AA_4217C0())
            ready = 1;
    }
    flag = 0;
    int i;
    for (i = 0; i < 8; i++) {
        int state = g_comm_handler_664520->PlayerState_42D580(i + 1);
        if (state == 2 || state == 4) {
            if (g_game_6645c4->GetId_5BAF90(i) != 0x1e)
                flag = 1;
        }
    }
    g_game_6645c4->Clear_5BC460();
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
        if (g_comm_handler_664520->PlayerState_42D580(i + 1) == 4
            || g_comm_handler_664520->PlayerState_42D580(i + 1) == 2) {
            if (g_game_6645c4->GetId_5BAF90(i) == 0x1e) {
                char dup;
                int color;
                for (;;) {
                    color = rand_5FCA45() % 13 + 1;
                    if (color > 13)
                        color = 1;
                    g_game_6645c4->SetByte_5BAFA0(i, color);
                    dup = 0;
                    int j;
                    for (j = 0; j < i; j++) {
                        if (flag
                            && g_game_6645c4->GetIndexed9C0_421A00(i)
                                   != g_game_6645c4->GetIndexed9C0_421A00(j))
                            continue;
                        if (g_game_6645c4->GetId_5BAF90(i)
                            == g_game_6645c4->GetId_5BAF90(j))
                            dup = 1;
                    }
                    if (!dup)
                        break;
                }
            }
            g_game_6645c4->SetByte2_5BB040(
                i, g_game_6645c4->M_5BC3A0(g_game_6645c4->GetId_5BAF90(i)));
            ready = 1;
        }
    }
    int anyFour = 0;
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
        if (g_comm_handler_664520->PlayerState_42D580(i + 1) == 4) {
            anyFour = 1;
            break;
        }
    }
    if (g_game_6645c4->IsZero928_421770() && g_game_6645c4->Get_5BAEA0() == 0x18) {
        int color = 13;
        if (anyFour) {
            int rA = rand_5FCA45() % 100;
            if (rA < 10)
                color = 10;
            else if (rA < 20)
                color = 11;
            else if (rA < 30)
                color = 13;
            else if (rA < 40)
                color = 14;
            else if (rA < 50)
                color = 0x12;
            else if (rA < 60)
                color = 9;
            else if (rA < 70)
                color = 0x14;
            else if (rA < 80)
                color = 0x16;
            else if (rA < 90)
                color = 0x13;
            else if (rA < 100)
                color = 0x17;
        } else {
            int rB = sub_5FCA45() % 100;
            if (rB < 9)
                color = 10;
            else if (rB < 18)
                color = 11;
            else if (rB < 28)
                color = 13;
            else if (rB < 37)
                color = 14;
            else if (rB < 46)
                color = 0x12;
            else if (rB < 55)
                color = 9;
            else if (rB < 64)
                color = 0x14;
            else if (rB < 73)
                color = 0x15;
            else if (rB < 82)
                color = 0x16;
            else if (rB < 91)
                color = 0x13;
            else if (rB < 100)
                color = 0x17;
        }
        g_game_6645c4->M_5BAEC0(color);
        ready = 1;
    }
    if (g_game_6645c4->Get9A9_4217B0()) {
        int count = g_game_6645c4->Get9B3_4219F0();
        if (count < 8) {
            int p = count + 1;
            do {
                g_comm_handler_664520->SetPlayerState_42D5B0(p, 0);
                p++;
            } while (p < 9);
        }
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
            if (g_game_6645c4->GetId_5BAF90(i) >= 0x32) {
                sub_4378C0(g_669558, g_str_host_reset2_civ_50_654B3C);
                g_game_6645c4->SetByte_5BAFA0(
                    i, g_game_6645c4->GetId_5BAF90(i) - 0x32);
                ready = 1;
            }
            if (g_game_6645c4->GetIndexed9C0_421A00(i) >= 0x32) {
                sub_4378C0(g_669558, g_str_host_reset2_team_50_654B24);
                g_game_6645c4->Set_421C30(
                    i, g_game_6645c4->GetIndexed9C0_421A00(i) - 0x32);
                ready = 1;
            }
        }
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        int colors[8];
        int civs[8];
        int ai[8];
        int c = 0;
        for (i = 0; i < 8; i++)
            ai[i] = 1;
        for (i = 0; i < 8; i++)
            civs[i] = 0x1e;
        while (c < 8) {
            int v = c + 1;
            colors[c] = v;
            c = v;
        }
        int n = 0;
        for (i = 0; i + 1 < 9; i++) {
            int state = g_comm_handler_664520->PlayerState_42D580(i + 1);
            if (state == 2 || state == 4) {
                colors[n] = g_game_6645c4->Get_5BAFF0(i);
                civs[n] = g_game_6645c4->GetId_5BAF90(i);
                ai[n] = g_game_6645c4->GetIndexed9C0_421A00(i);
                n++;
            }
        }
        if (n > 0) {
            for (i = 0; i < 8; i++) {
                g_game_6645c4->Set_5BB000(i, colors[i]);
                g_game_6645c4->SetByte_5BAFA0(i, civs[i]);
                g_game_6645c4->Set_421C30(i, ai[i]);
            }
            ready = 1;
        }
    }
    g_panel_system_66ea48.DestroyPanel_49F960(g_str_status_screen_64D90C);
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (g_game_6645c4->soundManager_90) {
            if (g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
                g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
                g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
            }
        }
        if (ready || settings_dirty_d88) {
            g_game_6645c4->slot_019();
            settings_dirty_d88 = 0;
        }
        g_comm_handler_664520->StartGameSession_42EE70();
        g_chat_log_664524->M_422D40(g_664528);
        g_comm_handler_664520->SetWindow_42E3D0(g_664528);
    }
    int launched = g_game_6645c4->StartGame_5B7BC0(0);
    if (!launched) {
        MessageBoxId_4A5CE0(0x961, launched, 0x1c2, 0x64, 1);
        return 0;
    }
    if (g_game_6645c4->Get9AA_4217C0())
        g_comm_handler_664520->ResetSaveChecksum_4266D0();
    return 1;
}
#pragma function(memset)

MATCH_FUNC(0x4F8D70)
void TRIBE_Screen_MP_Setup::RandomColors_4F8D70()
{
    int pick = 0;
    int free_cnt = 0;
    int humans = 0;
    int i;
    int slots[8];
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); ) {
        i++;
        int st = g_comm_handler_664520->PlayerState_42D580(i);
        if (st == 2 || st == 4)
            humans++;
    }
    for (i = 0; i < 8; i++) {
        if (field_9e0[0]->M_4B2A10(i) == -1)
            slots[i] = -2;
        else {
            slots[i] = -1;
            free_cnt++;
        }
    }
    if (humans > free_cnt)
        return;
    for (int k = 0; k < g_game_6645c4->Get9B3_4219F0(); k++) {
        int st = g_comm_handler_664520->PlayerState_42D580(k + 1);
        if (st == 2 || st == 4) {
            int j;
            for (j = 0; j < player_count_ba8; j++)
                if (slots[j] == -1) {
                    pick = j;
                    break;
                }
            for (j = 0; j < 1000; j++) {
                int n = player_count_ba8;
                int r = rand_5FCA45() * n / 32767;
                if (r >= n)
                    r = n - 1;
                else if (r < 0)
                    r = 0;
                if (slots[r] == -1) {
                    pick = r;
                    break;
                }
            }
            g_game_6645c4->SetInt_5BAFD0(k, pick);
            slots[pick] = k;
        }
    }
}

MATCH_FUNC(0x4F8EE0)
void TRIBE_Screen_MP_Setup::ShowIP_4F8EE0()
{
    char text[0x400];
    char line[0x100];
    T4F8EE0Ip* ip = new T4F8EE0Ip(g_comm_handler_664520);
    if (!ip)
        return;
    unsigned int n = ip->count_218;
    text[0] = 0;
    if (n > 0) {
        strcat(text, "\n\n");
        sub_5FCE14(line, GetString_4A2180(0x238c), ip->GetHostName_423810());
        strcat(text, line);
        strcat(text, "\n");
        for (unsigned int i = 0; i < n; i++) {
            if (ip->HostName_4238D0(i)) {
                strcat(text, ip->HostName_4238D0(i));
                strcat(text, " ");
            }
            if (ip->Address_423900(i))
                strcat(text, ip->Address_423900(i));
            strcat(text, "\n");
        }
        MessageBox_4A5D40(text, (int)"IPDialog", 0x1c2, n * 18 + 100, 1);
    } else
        MessageBoxId_4A5CE0(0x238d, 0, 0x1c2, 0x64, 1);
    delete ip;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F9170)
int TRIBE_Screen_MP_Setup::Cancel_4F9170(int a)
{
    sub_4378C0(*(int*)pad_da0, 8, "cancelScreen()");
    if (g_game_6645c4->Get9A9_4217B0()) {
        g_game_6645c4->Hook_421E60();
        if (g_game_6645c4->Get928_421760()) {
            new T6258ScnScreen;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Select Scenario Screen", 0);
        } else {
            new T4F9170Menu;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
        }
        g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
        return 0;
    }
    if (g_comm_handler_664520->IsLobbyLaunched_42DBB0()) {
        sub_4378C0(*(int*)pad_da0, 8, "cancelScreen() - lobby launched");
        if (a) {
            sub_4378C0(*(int*)pad_da0, 8, "cancelScreen() - lobbyTimeout");
            T4F9170Err* e = new T4F9170Err;
            if (e && !e->field_dc) {
                ((S4FFE00*)e)->SetTextId_4FFE00(0x96a);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Error Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
                return 0;
            }
        } else if (!g_comm_handler_664520->IsHost_42D490() && !ignore_commands_da8) {
            ignore_commands_da8 = 1;
            sub_4378C0(*(int*)pad_da0, 8, "cancelScreen() - !lobbyTimeout");
            if ((TRIBE_Screen_MP_Setup*)g_panel_system_66ea48.GetCurrentPanel_49F620() != this) {
                T4F9170Err* e = new T4F9170Err;
                if (e && !e->field_dc) {
                    ((S4FFE00*)e)->SetTextId_4FFE00(0x96a);
                    g_panel_system_66ea48.SetCurrentPanel_49F770("Main Error Screen", 0);
                    g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
                    return 1;
                }
            } else {
                TEasy_Panel* cur = (TEasy_Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (cur)
                    cur->MessageBoxId_4A5CE0(0x25ca, (int)"SessionCancelledOKDialog", 0x1c2, 0x64, 1);
            }
            return 1;
        }
        g_game_6645c4->M_41F5F0();
        return 0;
    }
    g_game_6645c4->Hook_421E60();
    g_comm_handler_664520->UnlinkToLevel_42D020(5);
    new T4F9170Menu;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
    return 0;
}
#endif

// 0x4F9480 — append a chat line (dropping the oldest at 100), optionally
// colour it, and keep the list scrolled to the end if it was there.
MATCH_FUNC(0x4F9480)
void TRIBE_Screen_MP_Setup::AddChat_4F9480(int name, int a2)
{
    int n = chat_a08->GetLineCount_4BCE40();
    int at_end;
    if (n > 0 && chat_a08->bottomLine_102 == n - 1)
        at_end = 1;
    else
        at_end = 0;
    if (n >= 100)
        chat_a08->RemoveLine_4BD310(0);
    chat_a08->WordWrapAppend_4BA810(name, 0, 0);
    if (a2)
        chat_a08->SetLineColors_4BD710(chat_a08->GetLineCount_4BCE40() - 1, 0xffff, 0, 0, 0xffffff);
    if (at_end)
        chat_a08->Scroll_4BBF20(7, 0, 1);
}

// 0x4F9520 — show the start countdown: 666/667 (cancelled) re-enable the
// controls and print the cancel text, 10 prints the three-line warning, >1
// "starting in %d", else "starting"; scroll the chat to the end, and at 10
// (our civ's theme) or -1 (the countdown stream) play the music.
MATCH_FUNC(0x4F9520)
void TRIBE_Screen_MP_Setup::ShowCountdown_4F9520(int secs)
{
    char path[260];
    char text[1024];
    sub_4378C0(g_comm_handler_664520->log_160c, 5, "showCountdown() - timeTillStart %d", secs);
    if (secs == 0x29a) {
        if (g_comm_handler_664520->IsHost_42D490())
            ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(0);
        UpdateControls_4FE3B0(0);
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4d));
        AddChat_4F9480((int)text, 1);
    } else if (secs == 0x29b) {
        if (g_comm_handler_664520->IsHost_42D490())
            ((TButtonPanel*)start_btn_ac8)->SetDisabled_4AF980(0);
        UpdateControls_4FE3B0(0);
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x333a));
        AddChat_4F9480((int)text, 1);
    } else if (secs == 10) {
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4a), secs);
        AddChat_4F9480((int)text, 1);
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4e));
        AddChat_4F9480((int)text, 1);
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4f));
        AddChat_4F9480((int)text, 1);
    } else if (secs > 1) {
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4a), secs);
        AddChat_4F9480((int)text, 1);
    } else {
        sub_5FCE14(text, g_game_6645c4->GetStringStatic_020(0x2f4b));
        AddChat_4F9480((int)text, 1);
    }
    chat_a08->Scroll_4BBF20(7, 0, 1);
    if ((secs == 10 || secs == -1) && g_game_6645c4->soundManager_90) {
        int me = g_comm_handler_664520->GetMe_42D470() - 1;
        if (me >= 0 && me <= 7 && civ_drop_9c0[me]) {
            if (secs == -1)
                sub_5FCE14(path, "stream\\countdwn.mp3");
            else {
                switch (civ_drop_9c0[me]->M_4B2A90()) {
                case 1: sub_5FCE14(path, "stream\\british.mp3"); break;
                case 7: sub_5FCE14(path, "stream\\byzantin.mp3"); break;
                case 13: sub_5FCE14(path, "stream\\celt.mp3"); break;
                case 6: sub_5FCE14(path, "stream\\chinese.mp3"); break;
                case 2: sub_5FCE14(path, "stream\\french.mp3"); break;
                case 3: sub_5FCE14(path, "stream\\goth.mp3"); break;
                case 5: sub_5FCE14(path, "stream\\japanese.mp3"); break;
                case 12: sub_5FCE14(path, "stream\\mongol.mp3"); break;
                case 8: sub_5FCE14(path, "stream\\persian.mp3"); break;
                case 9: sub_5FCE14(path, "stream\\saracen.mp3"); break;
                case 4: sub_5FCE14(path, "stream\\teuton.mp3"); break;
                case 10: sub_5FCE14(path, "stream\\turk.mp3"); break;
                case 11: sub_5FCE14(path, "stream\\viking.mp3"); break;
                case 30: sub_5FCE14(path, "stream\\random.mp3"); break;
                default: return;
                }
            }
            TSound_Driver* snd = g_game_6645c4->soundManager_90;
            sound_b9c = snd->LoadEx_521090((int)path, 1, 0, 6);
            g_game_6645c4->soundManager_90->Play_5215F0(sound_b9c);
        }
    }
}

MATCH_FUNC(0x4F9890)
void T4F9890::M_4F9890(int id, int player, int arg)
{
    char* line1;
    int i;
    switch (id) {
    case 0x17d1: {
        char* line2;
        if (g_comm_handler_664520->SessionStatus_42D0D0() >= 0xd)
            return;
        i = player - 1;
        team_btn_980[i]->SetState_F4(arg - 1);
        int c = team_btn_980[i]->GetState_4AF9F0();
        team_btn_980[i]->GetText_4AFA20(c, &line1, &line2);
        team_label_920[i]->SetTextLines_FC(line1, 0);
        g_game_6645c4->Set_421C30(i, team_btn_980[i]->GetState_4AF9F0() + 1);
        SyncTeam_4FA9E0(i, g_comm_handler_664520->GetMe_42D470() == i + 1);
        break;
    }
    case 0x17d0:
        if (g_comm_handler_664520->SessionStatus_42D0D0() >= 0xd)
            return;
        i = player - 1;
        civ_drop_9c0[i]->M_4B28B0(arg);
        civ_label_880[i]->SetTextLines_FC(civ_drop_9c0[i]->GetSelectedText_4B2A50(), 0);
        color_btn_960[i]->SetRedraw_20(1);
        color_label_900[i]->SetRedraw_20(1);
        g_game_6645c4->SetByte_5BAFA0(i, civ_drop_9c0[i]->M_4B2A90());
        SyncCiv_4FAA80(i, g_comm_handler_664520->GetMe_42D470() == i + 1);
        break;
    case 0x17cf: {
        char* line2;
        int color;
        int shadow;
        if (g_comm_handler_664520->SessionStatus_42D0D0() >= 0xd)
            return;
        i = player - 1;
        color_btn_960[i]->SelectById_4AF8F0(arg);
        int c = color_btn_960[i]->GetState_4AF9F0();
        color_btn_960[i]->GetText_4AFA20(c, &line1, &line2);
        color_btn_960[i]->GetColors_4AFA60(c, &color, &shadow);
        color_label_900[i]->SetTextLines_FC(line1, 0);
        color_label_900[i]->SetTextColors_4BBA80(color, shadow);
        g_game_6645c4->Set_5BB000(i, color_btn_960[i]->GetNotifyId1_4AFA00());
        SyncColor_4FA930(i, g_comm_handler_664520->GetMe_42D470() == i + 1);
        break;
    }
    }
}

// 0x4F9AE0 — slot 25 (+0x64): user/comm command handler of the setup screen
// (COMM_* notifications 0x17A6..0x17D5). Logs every command and always
// returns 1. Case bodies are in original body-address order; the out-param
// slot of 0x42F540 is unsigned (keeps `slot - 1` from being CSE'd, which
// also fixes the frame layout).
MATCH_FUNC(0x4F9AE0)
int TRIBE_Screen_MP_Setup::UserCommand_4F9AE0(unsigned msg, int arg)
{
    if (ignore_commands_da8 == 0) {
        sub_4378C0(g_669558, "$$$ USER_COMMAND: (%d,%d)", msg, arg);
        if (g_game_6645c4->Get9A9_4217B0()) {
            sub_4378C0(g_669558, "$$$ Single Player!!");
            return 1;
        }
        switch (msg) {
        case 0x17D2:
            if (arg == 0x29a) {
                countdown_end_dac = 0;
                countdown_secs_db0 = 0;
                ShowCountdown_4F9520(arg);
                return 1;
            }
            if (countdown_end_dac != 0)
                break;
            countdown_end_dac = timeGetTime() + arg * 1000 - 10000;
            countdown_secs_db0 = arg;
            ShowCountdown_4F9520(arg);
            return 1;
        case 0x17C7:
            g_game_6645c4->Set928_421A60(1);
            UpdateSummary_4FB500();
            return 1;
        case 0x17AB:
            if (g_game_6645c4->Get928_421760()) {
                char text[1024];
                sub_5FCE14(text, GetString_4A2180(0x3337), g_game_6645c4->Ptr9A9_4217A0());
                MessageBox_4A5D40(text, 0, 0x1c2, 100, 1);
                return 1;
            }
            MessageBoxId_4A5CE0(0x2642, 0, 0x1c2, 100, 1);
            return 1;
        case 0x17AA:
            if (arg > 0) {
                percent_940[arg - 1]->SetPercent_5AC1C0(0);
                percent_940[arg - 1]->SetActive_14(0);
                sub_4378C0(g_comm_handler_664520->log_160c, 3, "playerPercent[%d]->set_percentage(0)", arg - 1);
            }
            UpdateSummary_4FB500();
            return 1;
        case 0x17C9:
            if (ready_d34) {
                sub_4378C0(g_669558, "$$$ SELECTED NOT READY");
                int n = g_comm_handler_664520->IsHost_42D490() ? 0 : g_game_6645c4->CheckCD_41F0C0(0) + 1;
                g_comm_handler_664520->SetMyReadiness_42F3E0(0, 0, 0, n, 0, 0, 0, 0, 2, 0xe);
                if (chat_input_a00 && chat_input_a00->active_6c)
                    SetCurrChild_4A1DD0(chat_input_a00);
                ready_d34 = 0;
                RefreshPlayers_4FAB10();
            }
            MessageBoxId_4A5CE0(0x3339, 0, 0x1c2, 100, 1);
            UpdateSummary_4FB500();
            return 1;
        case 0x17A8:
            if (!field_d9c && (g_comm_handler_664520->IsSending_431750() || g_comm_handler_664520->IsReceiving_431740())) {
                UpdateControls_4FE3B0(0);
                RefreshPlayers_4FAB10();
                field_d9c = 1;
            }
            if (arg > 0) {
                int pct = g_comm_handler_664520->GetLoadPercent_431CD0(arg);
                if (pct != -1) {
                    percent_940[arg - 1]->SetPercent_5AC1C0(pct);
                    percent_940[arg - 1]->SetActive_14(1);
                    sub_4378C0(g_comm_handler_664520->log_160c, 3, "playerPercent[%d]->set_percentage(%d)", arg - 1, pct);
                    return 1;
                }
                percent_940[arg - 1]->SetPercent_5AC1C0(0);
                percent_940[arg - 1]->SetActive_14(0);
                sub_4378C0(g_comm_handler_664520->log_160c, 3, "playerPercent[%d]->set_percentage(0)", arg - 1);
                UpdateSummary_4FB500();
                return 1;
            }
            return 1;
        case 0x17C4:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_SHARED_DATA_SENT (%d,%d)", msg, arg);
            if (g_comm_handler_664520->IsHost_42D490()) {
                for (int i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
                    if (g_game_6645c4->GetId_5BAF90(i) >= 50) {
                        sub_4378C0(g_669558, "$$$ HOST RESET CIV+50");
                        g_game_6645c4->SetByte_5BAFA0(i, g_game_6645c4->GetId_5BAF90(i) - 50);
                        settings_dirty_d88 = 1;
                    }
                    if (g_game_6645c4->GetIndexed9C0_421A00(i) >= 50) {
                        sub_4378C0(g_669558, "$$$ HOST RESET TEAM+50");
                        g_game_6645c4->Set_421C30(i, g_game_6645c4->GetIndexed9C0_421A00(i) - 50);
                        settings_dirty_d88 = 1;
                    }
                }
            }
            return 1;
        case 0x17D3:
            StopCountdown_4F6B70(2);
            return 1;
        case 0x17AC: {
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_UPDATE_PLAYERS (%d,%d)", msg, arg);
            int changed = 0;
            if (g_comm_handler_664520->IsHost_42D490() && !field_d24) {
                field_d24 = 1;
                if (g_game_6645c4->CheckCD_41F0C0(0)) {
                    changed = 1;
                    g_game_6645c4->SetBit_421BB0(g_comm_handler_664520->GetMe_42D470() - 1, 1);
                }
            }
            if (g_comm_handler_664520->IsHost_42D490()) {
                for (int i = 0; i < 8; i++) {
                    int player = i + 1;
                    int state = g_comm_handler_664520->PlayerState_42D580(player);
                    if (g_comm_handler_664520->GetMe_42D470() != player && state == 2) {
                        int a2, civ, ready, color, team, a8, a9;
                        unsigned int a4;
                        g_comm_handler_664520->GetPlayerOptions_42F540(player, &a2, &civ, &a4, &ready, &color, &team, &a8, &a9);
                        if (civ && civ != g_game_6645c4->GetId_5BAF90(i)) {
                            g_game_6645c4->SetByte_5BAFA0(i, civ);
                            changed = 1;
                        }
                        if (a4 && a4 - 1 != g_game_6645c4->Get_5BAFC0(i)) {
                            g_game_6645c4->SetInt_5BAFD0(i, a4 - 1);
                            changed = 1;
                        }
                        if (ready) {
                            if (ready == 1) {
                                if (g_game_6645c4->M_421860(i) == 1) {
                                    g_game_6645c4->SetBit_421BB0(i, 0);
                                    changed = 1;
                                }
                            } else if (ready == 2) {
                                if (!g_game_6645c4->M_421860(i)) {
                                    g_game_6645c4->SetBit_421BB0(i, 1);
                                    changed = 1;
                                }
                            }
                        }
                        if (color && color != g_game_6645c4->Get_5BAFF0(i)) {
                            g_game_6645c4->Set_5BB000(i, color);
                            sub_4378C0(g_comm_handler_664520->log_160c, 5, "setPlayerColor(%d, %d) - readiness", i, color);
                            changed = 1;
                        }
                        if (team && team != g_game_6645c4->GetIndexed9C0_421A00(i)) {
                            g_game_6645c4->Set_421C30(i, team);
                            changed = 1;
                        }
                        if (a8)
                            field_d40[i] = a8;
                        if (a9) {
                            g_game_6645c4->M_421BD0(i, a9);
                            changed = 1;
                        }
                    } else if (state != 2 && state != 4) {
                        reset_flags_cc8[i] = 1;
                        if (g_game_6645c4->GetId_5BAF90(i) != 30) {
                            g_game_6645c4->SetByte_5BAFA0(i, 30);
                            changed = 1;
                        }
                        if (g_game_6645c4->Get_5BAFC0(i) != i) {
                            g_game_6645c4->SetInt_5BAFD0(i, i);
                            changed = 1;
                        }
                        if (g_game_6645c4->M_421860(i)) {
                            g_game_6645c4->SetBit_421BB0(i, 0);
                            changed = 1;
                        }
                        if (g_game_6645c4->Get_5BAFF0(i) != default_colors_d38[i]) {
                            g_game_6645c4->Set_5BB000(i, default_colors_d38[i]);
                            sub_4378C0(g_comm_handler_664520->log_160c, 5, "setPlayerColor(%d, %d) - readiness - not human", i, default_colors_d38[i]);
                            changed = 1;
                        }
                        if (g_game_6645c4->GetIndexed9C0_421A00(i) != 1) {
                            g_game_6645c4->Set_421C30(i, 1);
                            changed = 1;
                        }
                        if ((unsigned char)g_game_6645c4->Get_421880(i)) {
                            g_game_6645c4->M_421BD0(i, 0);
                            changed = 1;
                        }
                        field_d40[i] = 0;
                    }
                }
                if (changed) {
                    StopCountdown_4F6B70(1);
                    g_game_6645c4->slot_019();
                    settings_dirty_d88 = 0;
                }
            }
            RefreshPlayers_4FAB10();
            SetRedraw_20(1);
            return 1;
        }
        case 0x17D5:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: CHAT_RECEIVED (%d,%d)", msg, arg);
            AddChatName_4FB4D0(arg);
            return 1;
        case 0x17AE: {
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_UPDATE_PARAMS (%d,%d)", msg, arg);
            g_game_6645c4->LoadOptions_050();
            for (int i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
                if (g_game_6645c4->GetId_5BAF90(i) >= 50) {
                    sub_4378C0(g_669558, "$$$ CIV2>50");
                    g_game_6645c4->SetByte_5BAFA0(i, g_game_6645c4->GetId_5BAF90(i) - 50);
                    if (i + 1 == g_comm_handler_664520->GetMe_42D470()) {
                        my_civ_bac = 0;
                        sub_4378C0(g_669558, "$$$ RESETTING MYCIV2");
                    }
                }
                if (g_game_6645c4->GetIndexed9C0_421A00(i) >= 50) {
                    sub_4378C0(g_669558, "$$$ TEAM2>50");
                    g_game_6645c4->Set_421C30(i, g_game_6645c4->GetIndexed9C0_421A00(i) - 50);
                    if (i + 1 == g_comm_handler_664520->GetMe_42D470()) {
                        my_team_bb8 = 0;
                        sub_4378C0(g_669558, "$$$ RESETTING MYTEAM2");
                    }
                }
            }
            if (field_bb0 && strcmp(name_bc0, g_game_6645c4->Ptr9A9_4217A0()) != 0)
                field_bb0 = -1;
            UpdateSummary_4FB500();
            if (g_comm_handler_664520->IsHost_42D490())
                return 1;
            if (field_d24 && field_bbc == field_cc4
                && g_comm_handler_664520->IsReady_42F5C0(g_comm_handler_664520->GetMe_42D470()) == ready_d34)
                return 1;
            field_d24 = 1;
            field_cc4 = field_bbc;
            g_comm_handler_664520->SetMyReadiness_42F3E0(ready_d34, 0, 0, g_game_6645c4->CheckCD_41F0C0(0) + 1, 0, 0,
                               field_bbc, g_64d4ac, 0, 0xe);
            return 1;
        }
        case 0x17AF:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_LAUNCH_GAME (%d,%d)", msg, arg);
            {
                for (int i = 1; i < 9; i++)
                    g_chat_log_664524->SetChatTo_422D50(i, 1);
            }
            if (g_game_6645c4->soundManager_90 && g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
                g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
                g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
            }
            g_chat_log_664524->M_422D40(g_664528);
            g_comm_handler_664520->SetWindow_42E3D0(g_664528);
            g_game_6645c4->StartGame_5B7BC0(0);
            g_comm_handler_664520->ResetSaveChecksum_4266D0();
            return 1;
        case 0x17B1:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_CANCEL_GAME (%d,%d)", msg, arg);
            StopCountdown_4F6B70(1);
            CancelMessage_4FC370(0);
            return 1;
        case 0x17B2:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_HOST_EXITED (%d,%d)", msg, arg);
            CancelMessage_4FC370(0);
            return 1;
        case 0x17BB:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_PLAYER_DROPPED (%d,%d)", msg, arg);
            StopCountdown_4F6B70(1);
            CancelMessage_4FC370(1);
            return 1;
        case 0x17B3:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_PLAYER_KICKED (%d,%d)", msg, arg);
            StopCountdown_4F6B70(1);
            CancelMessage_4FC370(1);
            return 1;
        case 0x17BC:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_OTHER_PLAYER_DROPPED (%d,%d)", msg, arg);
            StopCountdown_4F6B70(1);
            RefreshPlayers_4FAB10();
            return 1;
        case 0x17C0: {
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_PLAYER_SERVICE_ERROR (%d,%d)", msg, arg);
            char text[256];
            sub_5FCE14(text, GetString_4A2180(0x25de), g_comm_handler_664520->PlayerName_42DB70(arg));
            MessageBox_4A5D40(text, 0, 0x1c2, 100, 1);
            return 1;
        }
        case 0x17BF: {
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_BAD_VERSION (%d,%d)", msg, arg);
            char text[256];
            sub_5FCE14(text, GetString_4A2180(0x25dd), g_comm_handler_664520->PlayerName_42DB70(arg));
            MessageBox_4A5D40(text, 0, 0x1c2, 100, 1);
            return 1;
        }
        case 0x17C2:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_HOST_BUSY (%d,%d)", msg, arg);
            if (g_comm_handler_664520->IsLobbyLaunched_42DBB0()) {
                Cancel_4F9170(1);
                return 1;
            }
            CancelMessage_4FC370(0);
            return 1;
        case 0x17B7:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: COMM_NO_LINK (%d,%d)", msg, arg);
            Cancel_4F9170(0);
            return 1;
        default:
            sub_4378C0(g_669558, "$$$ USER_COMMAND: UNKNOWN (%d, %d)", msg, arg);
            break;
        case 0x17A6:
        case 0x17B0:
            break;
        }
    }
    return 1;
}

MATCH_FUNC(0x4FA920)
int TRIBE_Screen_MP_Setup_Load::M_4FA920(int a, int b)
{
    (void)a; (void)b;
    return 1;
}

MATCH_FUNC(0x4FA930)
void TRIBE_Screen_MP_Setup_Load::SyncColor_4FA930(int index, int flag)
{
    if (flag == 1 && my_color_bb4 != 0)
        color_btn_960[index]->SelectById_4AF8F0(my_color_bb4);
    else
        color_btn_960[index]->SelectById_4AF8F0(g_game_6645c4->Get_5BAFF0(index));
    int id = color_btn_960[index]->GetState_4AF9F0();
    char* line1;
    char* line2;
    color_btn_960[index]->GetText_4AFA20((short)id, &line1, &line2);
    int color;
    int shadow;
    color_btn_960[index]->GetColors_4AFA60((short)id, &color, &shadow);
    color_label_900[index]->SetText_fc(line1, 0);
    color_label_900[index]->SetTextColors_4BBA80(color, shadow);
}

MATCH_FUNC(0x4FA9E0)
void TRIBE_Screen_MP_Setup_Load::SyncTeam_4FA9E0(int index, int flag)
{
    if (flag == 1 && my_team_bb8 != 0) {
        team_btn_980[index]->SetState_F4(my_team_bb8 - 1);
    } else {
        int v = g_game_6645c4->GetIndexed9C0_421A00(index);
        if (v >= 0x32)
            v -= 0x32;
        team_btn_980[index]->SetState_F4(v - 1);
    }
    int id = team_btn_980[index]->GetState_4AF9F0();
    char* line1;
    char* line2;
    team_btn_980[index]->GetText_4AFA20((short)id, &line1, &line2);
    team_label_920[index]->SetText_fc(line1, 0);
}

MATCH_FUNC(0x4FAA80)
void TRIBE_Screen_MP_Setup_Load::SyncCiv_4FAA80(int index, int flag)
{
    if (civ_drop_9c0[index]->field_108 != 2) {
        int r;
        if (flag == 1 && my_civ_bac != 0)
            r = civ_drop_9c0[index]->M_4B2A10(my_civ_bac);
        else {
            int v = g_game_6645c4->GetId_5BAF90(index);
            if (v >= 0x32)
                v -= 0x32;
            r = civ_drop_9c0[index]->M_4B2A10(v);
        }
        civ_drop_9c0[index]->SelectByValue_4B2810(r);
    }
    civ_label_880[index]->SetText_fc((char*)civ_drop_9c0[index]->GetSelectedText_4B2A50(), 0);
}

// 0x4FAB10 — slot +0x15C: refresh the per-player rows (host: resolve
// duplicate colours first), then hide the unused rows.
MATCH_FUNC(0x4FAB10)
void TRIBE_Screen_MP_Setup::RefreshPlayers_4FAB10()
{
#ifndef MATCHED_NATIVE
    int sent = 0;
    g_game_6645c4->Get9AA_4217C0();
    if (g_game_6645c4->Get9AA_4217C0() && g_comm_handler_664520->IsHost_42D490()) {
        int changed = 0;
        for (int p = 0; p < g_game_6645c4->Get9B3_4219F0(); p++) {
            if (g_comm_handler_664520->IsReady_42F5C0(p + 1) && name_label_840[p]->textColor_138 == 0xff) {
                for (int q = 0; q < g_game_6645c4->Get9B3_4219F0(); q++) {
                    if (p != q && g_comm_handler_664520->IsReady_42F5C0(q + 1)
                        && g_game_6645c4->Get_5BAFF0(q) == g_game_6645c4->Get_5BAFF0(p)
                        && g_comm_handler_664520->PlayerState_42D580(q + 1) == 2) {
                        ((Log4Fn_4FAB10)sub_4378C0)(g_669558, "$$$ SETTING CIV/TEAM+50 (%d,%d)", p, q);
                        g_game_6645c4->SetByte_5BAFA0(q, g_game_6645c4->GetId_5BAF90(p) + 0x32);
                        g_game_6645c4->Set_421C30(q, g_game_6645c4->GetIndexed9C0_421A00(p) + 0x32);
                        changed = 1;
                    }
                }
            }
        }
        if (changed) {
            g_game_6645c4->slot_019();
            settings_dirty_d88 = 0;
            StopCountdown_4F6B70(1);
        }
    }

    int i;
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
        int type;
        int isLocal;
        if (g_game_6645c4->Get9AA_4217C0()) {
            type = g_comm_handler_664520->PlayerState_42D580(i + 1);
            if (type != 2)
                percent_940[i]->SetPercent_5AC1C0(0);
            isLocal = g_comm_handler_664520->GetMe_42D470() == i + 1;
        } else if (i == 0 && !player_drop_9a0[0]->M_4B29F0()) {
            type = 2;
            isLocal = 1;
        } else {
            type = 4;
            isLocal = 0;
        }

        if (g_game_6645c4->Get9AA_4217C0() && type == 2) {
            cd_label_8c0[i]->SetActive_14(g_game_6645c4->M_421860(i));
            field_8e0[i]->SetTextLines_FC((char*)g_game_6645c4->M_4218A0(i), 0);
            field_8e0[i]->SetActive_14(1);
        } else {
            cd_label_8c0[i]->SetActive_14(0);
            field_8e0[i]->SetActive_14(0);
        }

        int fresh;
        if (color_btn_960[i]->GetState_4AF9F0() == 0 && type == 2)
            fresh = 1;
        else
            fresh = 0;

        if (i == 0 || !g_game_6645c4->Get9AA_4217C0() || isLocal || type != 2
            || g_comm_handler_664520->IsReady_42F5C0(i + 1) || fresh)
            SyncColor_4FA930(i, isLocal);
        color_btn_960[i]->SetActive_14(0);
        color_label_900[i]->SetActive_14(0);
        if ((g_game_6645c4->Get9AA_4217C0() && isLocal && !ready_d34)
            || (g_game_6645c4->Get9A9_4217B0() && isLocal && selectable_count_d20 > 1)) {
            color_btn_960[i]->SetActive_14(1);
            color_btn_960[i]->SetDisabled_4AF980(0);
        } else if (type == 2) {
            color_label_900[i]->SetActive_14(1);
        }
        if (g_game_6645c4->Get9A9_4217B0()) {
            if (type == 4)
                color_label_900[i]->SetActive_14(0);
            else if (color_btn_960[i]->active_6c == 0)
                color_label_900[i]->SetActive_14(1);
        }

        if (i == 0 || !g_game_6645c4->Get9AA_4217C0() || isLocal || type != 2
            || g_comm_handler_664520->IsReady_42F5C0(i + 1) || fresh)
            SyncTeam_4FA9E0(i, isLocal);
        team_btn_980[i]->SetActive_14(0);
        team_label_920[i]->SetActive_14(0);
        if ((g_game_6645c4->Get9AA_4217C0()
             && ((isLocal && !ready_d34)
                 || (g_comm_handler_664520->IsHost_42D490() && type == 4 && !ready_d34)))
            || (g_game_6645c4->Get9A9_4217B0() && (isLocal || type == 4))) {
            team_btn_980[i]->SetActive_14(1);
            team_btn_980[i]->SetDisabled_4AF980(0);
        } else if (type == 2 || type == 4) {
            team_label_920[i]->SetActive_14(1);
        }

        if (g_game_6645c4->Get9AA_4217C0()) {
            int color;
            if (type == 2 && !g_comm_handler_664520->IsReady_42F5C0(i + 1))
                color = 0xff;
            else
                color = 0xff00;
            player_drop_9a0[i]->SetTextColors_4B1AB0(color, 0);
            name_label_840[i]->SetTextColors_4BBA80(color, 0);
        }

        if (g_game_6645c4->Get9AA_4217C0()) {
            if (!sent && type == 2 && player_drop_9a0[i]->M_4B2AB0(0) != 2) {
                T6258Msg msg;
                sent = 1;
                msg.cmd_1 = 0x35;
                msg.value_8 = my_color_bb4;
                g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
            }
            if (player_drop_9a0[i]->M_4B2AB0(0) == 2)
                player_drop_9a0[i]->M_4B29D0(0);
            if (type == 2)
                player_drop_9a0[i]->M_4B2970(0, g_comm_handler_664520->PlayerName_42DB70(i + 1), type);
            if (type != 4)
                player_drop_9a0[i]->SelectByValue_4B2810(player_drop_9a0[i]->M_4B2A10(type));
            else if (*g_game_6645c4->M_5BB060(i) == 0)
                player_drop_9a0[i]->SelectByValue_4B2810(player_drop_9a0[i]->M_4B2A10(4));
            else
                player_drop_9a0[i]->SelectByText_4B2860(g_game_6645c4->M_5BB060(i));
            name_label_840[i]->SetTextLines_FC(player_drop_9a0[i]->GetSelectedText_4B2A50(), 0);
        } else if (isLocal == 1) {
            name_label_840[i]->SetTextLines_FC((char*)g_game_6645c4->M_41CE60(), 0);
        } else {
            name_label_840[i]->SetTextLines_FC(player_drop_9a0[i]->GetSelectedText_4B2A50(), 0);
        }

        if (i == 0 || !g_game_6645c4->Get9AA_4217C0() || isLocal || type != 2
            || g_comm_handler_664520->IsReady_42F5C0(i + 1) || fresh)
            SyncCiv_4FAA80(i, isLocal);
        if (field_9e0[i]->drop_state_108 != 2) {
            if (isLocal == 1 && field_bb0 != -1)
                field_9e0[i]->SelectByValue_4B2810(field_9e0[i]->M_4B2A10(field_bb0));
            else
                field_9e0[i]->SelectByValue_4B2810(field_9e0[i]->M_4B2A10(g_game_6645c4->Get_5BAFC0(i)));
        }
        field_8a0[i]->SetTextLines_FC(field_9e0[i]->GetSelectedText_4B2A50(), 0);

        if (g_game_6645c4->Get9AA_4217C0() && g_comm_handler_664520->IsHost_42D490() && !isLocal && !ready_d34) {
            player_drop_9a0[i]->SetActive_14(1);
            name_label_840[i]->SetActive_14(0);
        } else {
            player_drop_9a0[i]->SetActive_14(0);
            name_label_840[i]->SetActive_14(1);
            if (g_game_6645c4->Get9A9_4217B0()) {
                if ((i == 0 && player_drop_9a0[0]->M_4B26F0() < 3)
                    || (i > 0 && player_drop_9a0[i]->M_4B26F0() < 2)) {
                    player_drop_9a0[i]->SetActive_14(0);
                    name_label_840[i]->SetActive_14(1);
                } else {
                    player_drop_9a0[i]->SetActive_14(1);
                    name_label_840[i]->SetActive_14(0);
                }
            }
        }
        civ_drop_9c0[i]->SetActive_14(0);
        civ_label_880[i]->SetActive_14(0);
        if ((g_game_6645c4->Get9AA_4217C0()
             && ((isLocal && !ready_d34)
                 || (g_comm_handler_664520->IsHost_42D490() && type == 4 && !ready_d34)))
            || (g_game_6645c4->Get9A9_4217B0() && (isLocal || type == 4))) {
            civ_drop_9c0[i]->SetActive_14(1);
        } else if (type == 2 || type == 4) {
            civ_label_880[i]->SetActive_14(1);
        }
        field_9e0[i]->SetActive_14(0);
        field_8a0[i]->SetActive_14(0);
    }
    for (; i < 8; i++) {
        player_drop_9a0[i]->SetActive_14(0);
        civ_drop_9c0[i]->SetActive_14(0);
        field_9e0[i]->SetActive_14(0);
        color_btn_960[i]->SetActive_14(0);
        color_label_900[i]->SetActive_14(0);
        team_btn_980[i]->SetActive_14(0);
        team_label_920[i]->SetActive_14(0);
        name_label_840[i]->SetActive_14(0);
        civ_label_880[i]->SetActive_14(0);
        field_8a0[i]->SetActive_14(0);
        cd_label_8c0[i]->SetActive_14(0);
        field_8e0[i]->SetActive_14(0);
    }
    FillColorButtons_4FC680();
#endif
}

// 0x4FB4D0 — 0x4F9480 for the name of chat/player slot a.
MATCH_FUNC(0x4FB4D0)
void TRIBE_Screen_MP_Setup::AddChatName_4FB4D0(int a)
{
    AddChat_4F9480(g_chat_log_664524->GetLine_422CE0(a), 0);
}

// 0x4FB500 — reload the scenario/player table when the scenario changed and
// rebuild the +0xA1C summary text lines.
// The local buffers are declared path, line, text (stack layout follows
// declaration order) and +0xD1C = 0 is stored before the two `= 8` stores;
// then the 8 is no longer CSE'd into ebx (Scripts/permute.py).
MATCH_FUNC(0x4FB500)
void TRIBE_Screen_MP_Setup::UpdateSummary_4FB500()
{
#ifndef MATCHED_NATIVE
    if (g_comm_handler_664520->IsSending_431750() || g_comm_handler_664520->IsReceiving_431740()) {
        UpdateControls_4FE3B0(0);
        field_d9c = 1;
        RefreshPlayers_4FAB10();
        return;
    }
    int forced = 0;
    if (field_d9c)
        forced = 1;
    char path[0x104];
    field_d9c = 0;
    char line[0x208];
    char text[0x208];
    T6258Msg msg;
    char big[0x208];
    if (g_game_6645c4->Get928_421760()) {
        if (no_scenario_cc0 || strcmp(g_game_6645c4->Ptr9A9_4217A0(), name_bc0))
            goto reload;
    } else if (!no_scenario_cc0) {
        goto reload;
    }
    if (forced) {
reload:
        if (g_game_6645c4->Get928_421760() && !g_comm_handler_664520->IsReceiving_431740()
            && !g_comm_handler_664520->Get26A4_432B50() && !g_comm_handler_664520->Get352C_432CB0()) {
            if (player_table_d18) {
                ((T6258Deletable*)player_table_d18)->Destroy_4(1);
                player_table_d18 = 0;
            }
            sub_5FCE14(text, "%s.scn", g_game_6645c4->Ptr9A9_4217A0());
            if (text[0] != '.')
                player_table_d18 = (C_cluster_4CED80*)g_game_6645c4->LoadGame_41CB00(text, 0);
            g_comm_handler_664520->M_432CC0(text);
            if (player_table_d18 == 0) {
                g_comm_handler_664520->M_432C50(1, text);
                g_game_6645c4->Set928_421A60(0);
            } else {
                int k;
                for (k = 0; k < 8; k++)
                    field_9e0[k]->Clear_4B2AD0();
                field_d1c = player_table_d18->AnyActive_5C21A0();
                selectable_count_d20 = 0;
                player_count_ba8 = 0;
                int j;
                for (j = 0; j < 9; j++) {
                    if (player_table_d18->Get_4CEDC0(j)) {
                        player_count_ba8++;
                        sub_5FCE14(line, "%d", j + 1);
                        if (g_game_6645c4->Get9AA_4217C0()
                            || (g_game_6645c4->Get9A9_4217B0() && player_table_d18->Get_4CED80(j) == 1)) {
                            selectable_count_d20++;
                            for (k = 0; k < 8; k++)
                                field_9e0[k]->AddText_4B2910(line, j);
                        }
                    }
                }
                int slot = -1;
                for (int p = 0; p < 8; p++) {
                    do {
                        slot++;
                        if (slot == 9)
                            slot = 0;
                    } while (!player_table_d18->Get_4CEDC0(slot));
                    default_colors_d38[p] = slot + 1;
                    g_game_6645c4->SetInt_5BAFD0(p, slot);
                    g_game_6645c4->Set_5BB000(p, default_colors_d38[p]);
                    ((Log5Fn_4FB500)sub_4378C0)(g_comm_handler_664520->log_160c, 5,
                        "setPlayerColor(%d, %d) - updateSummary", p, default_colors_d38[p]);
                    g_game_6645c4->Set_421C30(p, 1);
                    SyncColor_4FA930(p, 0);
                }
                if (!player_table_d18->Get_4CEDC0(my_color_bb4 - 1) && !g_comm_handler_664520->IsHost_42D490()) {
                    my_color_bb4 = g_game_6645c4->Get_5BAFF0(g_comm_handler_664520->GetMe_42D470() - 1);
                    msg.cmd_1 = 0x35;
                    msg.value_8 = my_color_bb4;
                    g_comm_handler_664520->SendGameMessage_4332E0(&msg, -1);
                }
            }
        } else if (!g_game_6645c4->Get928_421760()) {
            g_comm_handler_664520->M_432C50(0, 0);
        }
        if (g_game_6645c4->IsZero928_421770() && !g_comm_handler_664520->IsReceiving_431740()) {
            g_comm_handler_664520->M_432D30();
            for (int c = 0; c < 8; c++)
                field_9e0[c]->Clear_4B2AD0();
            field_d1c = 0;
            player_count_ba8 = 8;
            selectable_count_d20 = 8;
            int p;
            for (p = 0; p < 8; p++) {
                default_colors_d38[p] = p + 1;
                g_game_6645c4->SetInt_5BAFD0(p, p);
                g_game_6645c4->Set_5BB000(p, default_colors_d38[p]);
                ((Log5Fn_4FB500)sub_4378C0)(g_comm_handler_664520->log_160c, 5,
                    "setPlayerColor(%d, %d) - updateSummary", p, default_colors_d38[p]);
                g_game_6645c4->Set_421C30(p, 1);
                sub_5FCE14(line, "%d", p + 1);
                for (int k = 0; k < 8; k++)
                    field_9e0[k]->AddText_4B2910(line, p);
            }
        }
        if (g_game_6645c4->Get9A9_4217B0())
            CopyPlayerSetup_4FC490();
        no_scenario_cc0 = g_game_6645c4->IsZero928_421770();
        if (no_scenario_cc0)
            name_bc0[0] = 0;
        else
            strcpy(name_bc0, g_game_6645c4->Ptr9A9_4217A0());
        for (int c = 0; c < 8; c++)
            field_d40[c] = 0;
        if (g_game_6645c4->Get928_421760() && !g_comm_handler_664520->IsReceiving_431740()) {
            sub_5FCE14(path, "%s.scn", g_game_6645c4->Ptr9A9_4217A0());
            field_bbc = g_game_6645c4->M_4221E0(path);
        } else {
            field_bbc = 0;
        }
    }

    int n;
    for (n = 0; n < 20; n++)
        summary_a1c[n]->SetActive_14(0);
    if (g_game_6645c4->Get928_421760()) {
        info_text_a14->SetTextLines_FC(g_game_6645c4->Ptr9A9_4217A0(), 0);
        n = 3;
    } else {
        if (g_game_6645c4->Get_5BB140())
            Hook_4A2140(0x2617, text, 0x208);
        else if (g_game_6645c4->Get_5BB150())
            Hook_4A2140(0x2619, text, 0x208);
        else
            Hook_4A2140(0x25b5, text, 0x208);
        info_text_a14->SetTextLines_FC(text, 0);
        n = 1;
    }
    if (g_game_6645c4->IsZero928_421770()) {
        switch (g_game_6645c4->Get_5BAD70()) {
        case 0: strcpy(text, GetString_4A2180(0x2973)); break;
        case 1: strcpy(text, GetString_4A2180(0x2974)); break;
        case 2: strcpy(text, GetString_4A2180(0x2975)); break;
        case 3: strcpy(text, GetString_4A2180(0x2976)); break;
        case 4: strcpy(text, GetString_4A2180(0x2977)); break;
        case 5: strcpy(text, GetString_4A2180(0x2978)); break;
        }
        sub_5FCE14(line, GetString_4A2180(0x25da), text);
        summary_a1c[n]->SetTextLines_FC(line, 0);
        n++;
        sub_5FCE14(line, GetString_4A2180(0x25b6), g_game_6645c4->Get_5BAEB0());
        summary_a1c[n]->SetTextLines_FC(line, 0);
        n++;
    }
    if (g_game_6645c4->Get928_421760()) {
        if (field_d1c == 0 && player_count_ba8 != 2)
            sub_5FCE14(line, "%s %d - %d", GetString_4A2180(0x25b7), 2, player_count_ba8);
        else
            sub_5FCE14(line, "%s %d", GetString_4A2180(0x25b7), player_count_ba8);
    } else {
        sub_5FCE14(line, "%s 2 - 8", GetString_4A2180(0x25b7));
    }
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    switch (g_game_6645c4->Get_5BAF50()) {
    case 1:
        strcpy(text, GetString_4A2180(0x10e1));
        sub_5FCE14(line, GetString_4A2180(0x25bc), text);
        break;
    case 7:
        strcpy(text, GetString_4A2180(0x10e9));
        sub_5FCE14(line, GetString_4A2180(0x25be), text, g_game_6645c4->Get_5BAF60());
        break;
    case 8:
        strcpy(text, GetString_4A2180(0x10ea));
        sub_5FCE14(line, GetString_4A2180(0x25be), text, g_game_6645c4->Get_5BAF60());
        break;
    default:
        if (g_game_6645c4->IsZero928_421770())
            strcpy(text, GetString_4A2180(0x10ec));
        else
            strcpy(text, GetString_4A2180(0x10e7));
        sub_5FCE14(line, GetString_4A2180(0x25bc), text);
        break;
    case 9:
        strcpy(text, GetString_4A2180(0x10ec));
        sub_5FCE14(line, GetString_4A2180(0x25bc), text);
        break;
    }
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    int v = g_game_6645c4->Get_5BB120();
    if (v == 0)
        Hook_4A2140(0x10e7, text, 0x208);
    else if (v == 1)
        Hook_4A2140(0x106e, text, 0x208);
    else
        Hook_4A2140(v + 0x1067, text, 0x208);
    sub_5FCE14(line, GetString_4A2180(0x25e4), text);
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    v = g_game_6645c4->Get_5BB110();
    if (v == 0)
        Hook_4A2140(0x10e7, text, 0x208);
    else
        Hook_4A2140(v + 0x25e5, text, 0x208);
    sub_5FCE14(line, GetString_4A2180(0x25e5), text);
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    g_game_6645c4->Get9BE_4219E0();
    Hook_4A2140(g_game_6645c4->Get9BE_4219E0() + 0x2bd0, text, 0x208);
    Hook_4A2140(0x25e0, line, 0x208);
    sub_5FCE14(big, line, text);
    summary_a1c[n]->SetTextLines_FC(big, 0);
    n++;
    if (g_game_6645c4->Get_5BB0F0())
        Hook_4A2140(0xfa4, text, 0x208);
    else
        Hook_4A2140(0xfa3, text, 0x208);
    sub_5FCE14(line, GetString_4A2180(0x25e9), text);
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    if (g_game_6645c4->Get_5BAD50())
        strcpy(text, GetString_4A2180(0xfa3));
    else
        strcpy(text, GetString_4A2180(0xfa4));
    sub_5FCE14(line, GetString_4A2180(0x25b8), text);
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    if (g_game_6645c4->Get_5BB100())
        Hook_4A2140(0xfa3, text, 0x208);
    else
        Hook_4A2140(0xfa4, text, 0x208);
    sub_5FCE14(line, GetString_4A2180(0x25ec), text);
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (g_game_6645c4->Get9AE_421800())
            strcpy(text, GetString_4A2180(0xfa3));
        else
            strcpy(text, GetString_4A2180(0xfa4));
        sub_5FCE14(line, GetString_4A2180(0x25bb), text);
        summary_a1c[n]->SetTextLines_FC(line, 0);
        n++;
    }
    sub_5FCE14(line, GetString_4A2180(0x25f0), g_game_6645c4->Get_5BB160());
    summary_a1c[n]->SetTextLines_FC(line, 0);
    n++;
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (g_game_6645c4->GetC9_421D50())
            sub_5FCE14(line, GetString_4A2180(0x2643), (double)g_game_6645c4->Get9CC_421D20());
        else
            sub_5FCE14(line, GetString_4A2180(0x2644), (double)g_game_6645c4->Get9CC_421D20());
        summary_a1c[n]->SetTextLines_FC(line, 0);
        n++;
        if (g_game_6645c4->GetCA_421D60())
            Hook_4A2140(0xfa4, text, 0x208);
        else
            Hook_4A2140(0xfa3, text, 0x208);
        sub_5FCE14(line, GetString_4A2180(0x2645), text);
        summary_a1c[n]->SetTextLines_FC(line, 0);
    }
    RefreshPlayers_4FAB10();
    FillOptions_4FD4A0();
    UpdateControls_4FE3B0(0);
#endif
}

// 0x4FC310 — ask whether to kick player: remember the player, format string
// 0x25C8 with the player's name and open the "Kick Dialog" yes/no box.
MATCH_FUNC(0x4FC310)
void TRIBE_Screen_MP_Setup::AskKick_4FC310(int player)
{
    char buf[256];
    kick_player_ba4 = player;
    sub_5FCE14(buf, GetString_4A2180(0x25c8), g_comm_handler_664520->PlayerName_42DB70(player));
    YesNoBox_4A5EA0(buf, "Kick Dialog", 0x1c2, 0x64);
}

MATCH_FUNC(0x4FC370)
void TRIBE_Screen_MP_Setup::CancelMessage_4FC370(int a)
{
    if (!Cancel_4F9170(0)) {
        TEasy_Panel* cur = (TEasy_Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
        if (cur)
            cur->MessageBoxId_4A5CE0(a ? 0x25c9 : 0x25ca, 0, 0x1c2, 0x64, 1);
    }
}

// 0x4FC3B0 — link the tab ring: single player (ac8, ad4, a10) starting at
// ac8; otherwise a00 first, then (ac8, ad4, a10) when a10 exists, else
// (adc, ad4), and focus a00.
MATCH_FUNC(0x4FC3B0)
void TRIBE_Screen_MP_Setup::SetTabRing_4FC3B0()
{
    TPanel* list[4];
    if (g_game_6645c4->Get9A9_4217B0()) {
        list[0] = start_btn_ac8;
        list[1] = cancel_btn_ad4;
        list[2] = settings_btn_a10;
        slot54_4A1FF0(list, 3);
        SetCurrChild_4A1DD0(start_btn_ac8);
        return;
    }
    list[0] = chat_input_a00;
    if (settings_btn_a10) {
        list[1] = start_btn_ac8;
        list[2] = cancel_btn_ad4;
        list[3] = settings_btn_a10;
        slot54_4A1FF0(list, 4);
        SetCurrChild_4A1DD0(chat_input_a00);
        return;
    }
    list[1] = ready_btn_adc;
    list[2] = cancel_btn_ad4;
    slot54_4A1FF0(list, 3);
    SetCurrChild_4A1DD0(chat_input_a00);
}

// 0x4FC490 — copy the scenario player table (+0xD18) into the game object's
// player slots, moving the first human-controlled entry to slot 0; without a
// scenario just number the slots. Then reset the comm player states.
MATCH_FUNC(0x4FC490)
void TRIBE_Screen_MP_Setup::CopyPlayerSetup_4FC490()
{
    if (g_game_6645c4->Get928_421760()) {
        int first = -1;
        int firstCiv = -1;
        int firstColor = -1;
        if (player_table_d18) {
            int slot = 0;
            for (int i = 0; i < 9; i++) {
                if (player_table_d18->Get_4CEDC0(i)) {
                    g_game_6645c4->SetInt_5BAFD0(slot, i);
                    g_game_6645c4->SetByte_5BAFA0(slot, player_table_d18->Get_4CEDA0(i));
                    g_game_6645c4->Set_5BB000(slot, i + 1);
                    if (player_table_d18->Get_4CED80(i) == 1 && first == -1) {
                        first = i;
                        firstCiv = player_table_d18->Get_4CEDA0(i);
                        firstColor = i + 1;
                    }
                    slot++;
                }
            }
        }
        g_game_6645c4->Set9B3_421B90(player_count_ba8);
        if (first != -1) {
            for (int j = 1; j < player_count_ba8; j++) {
                if (g_game_6645c4->Get_5BAFC0(j) == first) {
                    g_game_6645c4->SetInt_5BAFD0(j, g_game_6645c4->Get_5BAFC0(0));
                    g_game_6645c4->SetByte_5BAFA0(j, g_game_6645c4->GetId_5BAF90(0));
                    g_game_6645c4->Set_5BB000(j, g_game_6645c4->Get_5BAFF0(0));
                    break;
                }
            }
            g_game_6645c4->SetInt_5BAFD0(0, first);
            g_game_6645c4->SetByte_5BAFA0(0, firstCiv);
            g_game_6645c4->Set_5BB000(0, firstColor);
        }
    } else {
        for (int i = 0; i < 8; i++)
            g_game_6645c4->Set_5BB000(i, i + 1);
    }
    g_comm_handler_664520->SetPlayerState_42D5B0(1, 2);
    for (int k = 2; k <= 8; k++)
        g_comm_handler_664520->SetPlayerState_42D5B0(k, 4);
    g_comm_handler_664520->SetPlayerState_42D5B0(9, 0);
}

// 0x4FC680 — fill each of the eight colour buttons with the player numbers
// 1..8 (only the scenario's active, human-controlled ones in single-player
// scenario mode) and their colours.
MATCH_FUNC(0x4FC680)
void TRIBE_Screen_MP_Setup::FillColorButtons_4FC680()
{
    for (int k = 0; k < 8; k++) {
        int i = 0;
        int n = 0;              // declared after i: VC6 zeroes esi after ebp
        for (; i < 8; i++) {
            if (g_game_6645c4->Get928_421760() && player_table_d18) {
                if (!player_table_d18->Get_4CEDC0(i))
                    continue;
                if (g_game_6645c4->Get9A9_4217B0() && player_table_d18->Get_4CED80(i) != 1)
                    continue;
            }
            char buf[16];
            sub_5FCE14(buf, "%d", i + 1);
            color_btn_960[k]->SetText_4AF510(n, buf);
            color_btn_960[k]->SetNotifyIds_4AF4B0(n, i + 1, 0);
            switch (i) {
            case 0: color_btn_960[k]->SetTextColors_4AF800(n, 0xff0000, 0); break;
            case 1: color_btn_960[k]->SetTextColors_4AF800(n, 0xff, 0); break;
            case 2: color_btn_960[k]->SetTextColors_4AF800(n, 0xff00, 0); break;
            case 3: color_btn_960[k]->SetTextColors_4AF800(n, 0xffff, 0); break;
            case 4: color_btn_960[k]->SetTextColors_4AF800(n, 0xffff00, 0); break;
            case 5: color_btn_960[k]->SetTextColors_4AF800(n, 0xff00ff, 0); break;
            case 6: color_btn_960[k]->SetTextColors_4AF800(n, 0xdfdfdf, 0); break;
            case 7: color_btn_960[k]->SetTextColors_4AF800(n, 0x182ff, 0); break;
            }
            n++;
        }
        color_btn_960[k]->SetMultiState_4AF490(n);
    }
}

// 0x4FC7D0 — build the option rows: title text, help button, the info text,
// then one label + drop-down row per setting (rows 0x1D apart, some only in
// multiplayer / scenario modes), the check-button rows, and hide the +0xA1C
// panels and +0xA10.
MATCH_FUNC(0x4FC7D0)
void TRIBE_Screen_MP_Setup::CreateOptionRows_4FC7D0()
{
    int y = 0x54;
    if (!slot_72(this, &title_810, 0x25d2, 0x1fc, 0x32, 0xa8, 0x1e, 0, 1, 1, 0))
        return;
    if (!slot_65(this, &reset_btn_d30, 0x2660, 0, 0x2a4, 0x34, 0x64, 0x1a, 0, 0, 0))
        return;
    M_4A6520(reset_btn_d30, 0x7647, -1);
    if (!slot_74((int)this, (int)&info_text_a14, (int)g_str_empty_662BE0, 0, 0, 0x78, 0x18, 0xb, 0, 0, 1))
        return;
    info_text_a14->SetFrame_4BBBD0(0, bevel_colors_328[5]);
    info_text_a14->SetBevel_10C(1, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                       bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!slot_72(this, &game_type_lbl_ae8, 0x34c6, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
            return;
        game_type_lbl_ae8->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &game_type_aec, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(game_type_aec, 0x7641, -1);
        y += 0x1d;
        info_text_a14->slot_07(0x1fe, y, 0x10f, 0x30);
        M_4A6520(info_text_a14, 0x7642, -1);
    } else {
        if (g_game_6645c4->Get928_421760()) {
            info_text_a14->slot_07(0x1fe, y, 0x10f, 0x30);
            M_4A6520(info_text_a14, 0x7642, -1);
            y += 0x3a;
        }
        if (!slot_72(this, &difficulty_lbl_b00, 0x34c9, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
            return;
        difficulty_lbl_b00->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &difficulty_b04, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(difficulty_b04, 0x763d, -1);
        y += 0x1d;
        if (g_game_6645c4->IsZero928_421770()) {
            if (!slot_72(this, &other_players_lbl_abc, 0x34e5, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
                return;
            other_players_lbl_abc->SetAlign_4BB9E0(0, 2);
            if (!CreateDropDown_134(this, &other_players_ac0, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
                return;
            M_4A6520(other_players_ac0, 0x7600, -1);
            y += 0x1d;
        }
    }
    if (g_game_6645c4->Get9AA_4217C0() || g_game_6645c4->IsZero928_421770()) {
        if (!slot_72(this, &map_type_lbl_af0, 0x34c7, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
            return;
        map_type_lbl_af0->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &map_type_af4, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(map_type_af4, 0x762b, -1);
        y += 0x1d;
        if (!slot_72(this, &map_size_lbl_af8, 0x34c8, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
            return;
        map_size_lbl_af8->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &map_size_afc, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(map_size_afc, 0x762a, -1);
        y += 0x1d;
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!slot_72(this, &difficulty_lbl_b00, 0x34c9, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
            return;
        difficulty_lbl_b00->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &difficulty_b04, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(difficulty_b04, 0x763d, -1);
        y += 0x1d;
    }
    if (!slot_72(this, &resources_lbl_b08, 0x34ca, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    resources_lbl_b08->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &resources_b0c, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(resources_b0c, 0x7632, -1);
    y += 0x1d;
    if (!slot_72(this, &population_lbl_b18, 0x34cc, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    population_lbl_b18->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &population_b1c, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(population_b1c, 0x763f, -1);
    y += 0x1d;
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!slot_72(this, &game_speed_lbl_b60, 0x34cd, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
            return;
        game_speed_lbl_b60->SetAlign_4BB9E0(0, 2);
        if (!CreateDropDown_134(this, &game_speed_b64, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
            return;
        M_4A6520(game_speed_b64, 0x7643, -1);
        y += 0x1d;
    }
    if (!slot_72(this, &reveal_map_lbl_b68, 0x34d2, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    reveal_map_lbl_b68->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &reveal_map_b6c, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(reveal_map_b6c, 0x7634, -1);
    y += 0x1d;
    if (!slot_72(this, &start_age_lbl_b10, 0x34cb, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    start_age_lbl_b10->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &start_age_b14, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(start_age_b14, 0x7631, -1);
    y += 0x1d;
    if (!slot_72(this, &victory_lbl_b20, 0x34ce, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    victory_lbl_b20->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &victory_b24, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(victory_b24, 0x762c, -1);
    y += 0x1d;
    if (!slot_72(this, &time_lbl_b30, 0x34cf, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    time_lbl_b30->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &time_b34, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(time_b34, 0x763b, -1);
    time_lbl_b30->SetActive_14(0);
    time_b34->SetActive_14(0);
    if (!slot_72(this, &score_lbl_b28, 0x34d0, 0x1ea, y, 0x78, 0x18, 0xb, 0, 0, 0))
        return;
    score_lbl_b28->SetAlign_4BB9E0(0, 2);
    if (!CreateDropDown_134(this, &score_b2c, 0xa8, 0x64, 0x265, y, 0xa8, 0x18, 0xb))
        return;
    M_4A6520(score_b2c, 0x763c, -1);
    score_lbl_b28->SetActive_14(0);
    score_b2c->SetActive_14(0);
    y += 0x1d;
    int* color = (int*)g_game_6645c4->Font_41F6A0(0xb);
    if (!slot_72(this, &team_together_lbl_b50, 0x34d1, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
        return;
    team_together_lbl_b50->SetAlign_4BB9E0(0, 2);
    if (!slot_67(this, &team_together_b3c, 0x265, y - 2, 0x18, 0x1c, 0, 0))
        return;
    team_together_b3c->SetFont_4AF7D0(color[0], color[1], color[2]);
    M_4A6520(team_together_b3c, 0x7633, -1);
    if (!slot_72(this, &lock_teams_lbl_b78, 0x34d3, 0x27e, y, 0x63, 0x18, 0xb, 0, 1, 0))
        return;
    lock_teams_lbl_b78->SetAlign_4BB9E0(0, 2);
    if (!slot_67(this, &lock_teams_b7c, 0x2e4, y - 2, 0x18, 0x1c, 0, 0))
        return;
    lock_teams_b7c->SetFont_4AF7D0(color[0], color[1], color[2]);
    M_4A6520(lock_teams_b7c, 0x7644, -1);
    y += 0x1d;
    if (!slot_72(this, &all_techs_lbl_b58, 0x34d4, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
        return;
    all_techs_lbl_b58->SetAlign_4BB9E0(0, 2);
    if (!slot_67(this, &all_techs_b44, 0x265, y - 2, 0x18, 0x1c, 0, 0))
        return;
    all_techs_b44->SetFont_4AF7D0(color[0], color[1], color[2]);
    M_4A6520(all_techs_b44, 0x7637, -1);
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (!slot_72(this, &lock_speed_lbl_b70, 0x34d5, 0x27e, y, 0x63, 0x18, 0xb, 0, 1, 0))
            return;
        lock_speed_lbl_b70->SetAlign_4BB9E0(0, 2);
        if (!slot_67(this, &lock_speed_b74, 0x2e4, y - 2, 0x18, 0x1c, 0, 0))
            return;
        lock_speed_b74->SetFont_4AF7D0(color[0], color[1], color[2]);
        M_4A6520(lock_speed_b74, 0x7645, -1);
        y += 0x1d;
        if (!slot_72(this, &allow_cheats_lbl_b5c, 0x34d6, 0x1ea, y, 0x78, 0x18, 0xb, 0, 1, 0))
            return;
        allow_cheats_lbl_b5c->SetAlign_4BB9E0(0, 2);
        if (!slot_67(this, &allow_cheats_b48, 0x265, y - 2, 0x18, 0x1c, 0, 0))
            return;
        allow_cheats_b48->SetFont_4AF7D0(color[0], color[1], color[2]);
        M_4A6520(allow_cheats_b48, 0x7638, -1);
    }
    if (!slot_72(this, &record_lbl_b80, 0x34e6, 0x27e, y, 0x63, 0x18, 0xb, 0, 1, 0))
        return;
    record_lbl_b80->SetAlign_4BB9E0(0, 2);
    if (!slot_67(this, &record_b84, 0x2e4, y - 2, 0x18, 0x1c, 0, 0))
        return;
    record_b84->SetFont_4AF7D0(color[0], color[1], color[2]);
    M_4A6520(record_b84, 0x7646, -1);
    for (int i = 0; i < 20; i++) {
        if (summary_a1c[i])
            summary_a1c[i]->SetActive_14(0);
    }
    if (settings_btn_a10)
        settings_btn_a10->SetActive_14(0);
}

// 0x4FD4A0 — fill the setup drop-downs with their entries and select the
// current game settings; set the check buttons from the game object.
MATCH_FUNC(0x4FD4A0)
void TRIBE_Screen_MP_Setup::FillOptions_4FD4A0()
{
    char num1[16];
    char num2[16];
    int i;
    if (game_type_aec) {
        game_type_aec->Clear_4B2AD0();
        game_type_aec->AddString_4B2940(0x25b5, 0);
        game_type_aec->AddString_4B2940(0x2619, 1);
        game_type_aec->AddString_4B2940(0x2617, 2);
        game_type_aec->AddString_4B2940(0x34e4, 3);
        if (g_game_6645c4->Get928_421760())
            game_type_aec->M_4B28B0(3);
        else if (g_game_6645c4->Get_5BB150())
            game_type_aec->M_4B28B0(1);
        else if (g_game_6645c4->Get_5BB140())
            game_type_aec->M_4B28B0(2);
        else
            game_type_aec->SelectByValue_4B2810(0);
        map_type_index_b94 = game_type_aec->M_4B2A90();
    }
    if (info_text_a14)
        info_text_a14->SetTextLines_FC(g_game_6645c4->Ptr9A9_4217A0(), 0);
    if (other_players_ac0) {
        other_players_ac0->Clear_4B2AD0();
        for (i = 2; i <= 8; i++) {
            ((Sprintf1Fn_4FD4A0)sub_5FCE14)(num1, "%d", i - 1);
            other_players_ac0->AddText_4B2910(num1, i);
        }
        other_players_ac0->SelectByValue_4B2810(other_players_ac0->M_4B2A10(g_game_6645c4->Get9B3_4219F0()));
    }
    if (map_type_af4) {
        map_type_af4->Clear_4B2AD0();
        map_type_af4->AddString_4B2940(0x2a7b, 9);
        map_type_af4->AddString_4B2940(0x2a7c, 0xa);
        map_type_af4->AddString_4B2940(0x2a7d, 0xb);
        map_type_af4->AddString_4B2940(0x2a7e, 0xc);
        map_type_af4->AddString_4B2940(0x2a7f, 0xd);
        map_type_af4->AddString_4B2940(0x2a80, 0xe);
        if (g_game_6645c4->Get9AA_4217C0())
            map_type_af4->AddString_4B2940(0x2a81, 0xf);
        map_type_af4->AddString_4B2940(0x2a82, 0x10);
        map_type_af4->AddString_4B2940(0x2a83, 0x11);
        map_type_af4->AddString_4B2940(0x2a84, 0x12);
        map_type_af4->AddString_4B2940(0x2a85, 0x13);
        map_type_af4->AddString_4B2940(0x2a86, 0x14);
        if (g_game_6645c4->Get9AA_4217C0())
            map_type_af4->AddString_4B2940(0x2a87, 0x15);
        map_type_af4->AddString_4B2940(0x2a88, 0x16);
        map_type_af4->AddString_4B2940(0x2a89, 0x17);
        map_type_af4->AddString_4B2940(0x2a8a, 0x18);
        map_type_af4->M_4B28B0(g_game_6645c4->Get_5BAEA0());
    }
    if (map_size_afc) {
        map_size_afc->Clear_4B2AD0();
        map_size_afc->AddString_4B2940(0x2973, 0);
        map_size_afc->AddString_4B2940(0x2974, 1);
        map_size_afc->AddString_4B2940(0x2975, 2);
        map_size_afc->AddString_4B2940(0x2976, 3);
        map_size_afc->AddString_4B2940(0x2977, 4);
        map_size_afc->AddString_4B2940(0x2978, 5);
        map_size_afc->SelectByValue_4B2810(map_size_afc->M_4B2A10(g_game_6645c4->Get_5BAD70()));
    }
    difficulty_b04->Clear_4B2AD0();
    difficulty_b04->AddString_4B2940(0x2bd4, 4);
    difficulty_b04->AddString_4B2940(0x2bd3, 3);
    difficulty_b04->AddString_4B2940(0x2bd2, 2);
    difficulty_b04->AddString_4B2940(0x2bd1, 1);
    difficulty_b04->AddString_4B2940(0x2bd0, 0);
    difficulty_b04->M_4B28B0(g_game_6645c4->Get9BE_4219E0());
    resources_b0c->Clear_4B2AD0();
    resources_b0c->AddString_4B2940(0x10e7, 0);
    resources_b0c->AddString_4B2940(0x2608, 1);
    resources_b0c->AddString_4B2940(0x2609, 2);
    resources_b0c->AddString_4B2940(0x260a, 3);
    resources_b0c->SelectByValue_4B2810(resources_b0c->M_4B2A10(g_game_6645c4->Get_5BB110()));
    start_age_b14->Clear_4B2AD0();
    start_age_b14->AddString_4B2940(0x10e7, 0);
    start_age_b14->AddString_4B2940(0x1069, 2);
    start_age_b14->AddString_4B2940(0x106a, 3);
    start_age_b14->AddString_4B2940(0x106b, 4);
    start_age_b14->AddString_4B2940(0x106c, 5);
    start_age_b14->AddString_4B2940(0x106d, 6);
    start_age_b14->SelectByValue_4B2810(start_age_b14->M_4B2A10(g_game_6645c4->Get_5BB120()));
    reveal_map_b6c->Clear_4B2AD0();
    reveal_map_b6c->AddString_4B2940(0x261b, 0);
    reveal_map_b6c->AddString_4B2940(0x261c, 1);
    reveal_map_b6c->AddString_4B2940(0x261d, 2);
    reveal_map_b6c->SelectByValue_4B2810(reveal_map_b6c->M_4B2A10(g_game_6645c4->Get_5BAD50()));
    population_b1c->Clear_4B2AD0();
    for (i = 0x19; i <= 0xc8; i += 0x19) {
        ((Sprintf1Fn_4FD4A0)sub_5FCE14)(num2, "%d", i);
        population_b1c->AddText_4B2910(num2, i);
    }
    population_b1c->SelectByValue_4B2810(population_b1c->M_4B2A10(g_game_6645c4->Get_5BB160()));
    if (game_speed_b64) {
        game_speed_b64->Clear_4B2AD0();
        game_speed_b64->AddString_4B2940(0x332d, 0);
        game_speed_b64->AddString_4B2940(0x332e, 1);
        game_speed_b64->AddString_4B2940(0x332f, 2);
        float speed = g_game_6645c4->Get9A9_4217B0() ? g_game_6645c4->Get108C_421D10()
                                                : g_game_6645c4->Get9CC_421D20();
        if (speed == 1.0)
            game_speed_b64->SelectByValue_4B2810(0);
        else if (speed == 1.5)
            game_speed_b64->SelectByValue_4B2810(1);
        else
            game_speed_b64->SelectByValue_4B2810(2);
    }
    victory_b24->Clear_4B2AD0();
    if (g_game_6645c4->Get928_421760()) {
        victory_b24->AddString_4B2940(0x10e7, 0);
        victory_b24->AddString_4B2940(0x10ec, 9);
    } else {
        victory_b24->AddString_4B2940(0x10ec, 0);
    }
    victory_b24->AddString_4B2940(0x10e1, 1);
    victory_b24->AddString_4B2940(0x10e9, 7);
    victory_b24->AddString_4B2940(0x10ea, 8);
    victory_b24->SelectByValue_4B2810(victory_b24->M_4B2A10(g_game_6645c4->Get_5BAF50()));
    time_b34->Clear_4B2AD0();
    time_b34->AddString_4B2940(0x2634, 15000);
    time_b34->AddString_4B2940(0x2635, 13000);
    time_b34->AddString_4B2940(0x2636, 11000);
    time_b34->AddString_4B2940(0x2637, 9000);
    time_b34->AddString_4B2940(0x2638, 7000);
    time_b34->AddString_4B2940(0x2639, 5000);
    time_b34->AddString_4B2940(0x263a, 3000);
    if (g_game_6645c4->Get_5BAF50() == 7)
        time_b34->SelectByValue_4B2810(time_b34->M_4B2A10(g_game_6645c4->Get_5BAF60()));
    else
        time_b34->SelectByValue_4B2810(time_b34->M_4B2A10(11000));
    score_b2c->Clear_4B2AD0();
    score_b2c->AddText_4B2910("14000", 14000);
    score_b2c->AddText_4B2910("13000", 13000);
    score_b2c->AddText_4B2910("12000", 12000);
    score_b2c->AddText_4B2910("11000", 11000);
    score_b2c->AddText_4B2910("10000", 10000);
    score_b2c->AddText_4B2910("9000", 9000);
    score_b2c->AddText_4B2910("8000", 8000);
    score_b2c->AddText_4B2910("7000", 7000);
    score_b2c->AddText_4B2910("6000", 6000);
    score_b2c->AddText_4B2910("5000", 5000);
    score_b2c->AddText_4B2910("4000", 4000);
    score_b2c->M_4B28B0(8000);
    if (g_game_6645c4->Get_5BAF50() == 8)
        score_b2c->M_4B28B0(g_game_6645c4->Get_5BAF60());
    team_together_b3c->SetState_F4(!g_game_6645c4->Get_5BB0F0());
    if (lock_teams_b7c)
        lock_teams_b7c->SetState_F4(g_game_6645c4->GetCA_421D60());
    if (g_game_6645c4->Get9A9_4217B0())
        g_game_6645c4->ClearC9_421D30();
    if (lock_speed_b74)
        lock_speed_b74->SetState_F4(g_game_6645c4->GetC9_421D50());
    all_techs_b44->SetState_F4(g_game_6645c4->Get_5BB100());
    if (allow_cheats_b48)
        allow_cheats_b48->SetState_F4(g_game_6645c4->Get9AE_421800());
    if (record_b84)
        record_b84->SetState_F4(g_game_6645c4->Get9D0_421820());
}

#pragma intrinsic(memset)
// 0x4FDEA0 — reset the game settings to the defaults (random map, 13
// map type, 75 population, no victory text, the 8 players to slot 1 / civ
// 0x1E), refresh the colour buttons for a local game or clear the scenario
// name for a multiplayer one, then refill the drop-downs (0x4FD4A0) and the
// summary (0x4FB500).
MATCH_FUNC(0x4FDEA0)
void TRIBE_Screen_MP_Setup::ResetSettings_4FDEA0()
{
    g_game_6645c4->Set9D0_421B60(0);
    g_game_6645c4->Set9AE_421B40(0);
    g_game_6645c4->M_5BAD80(1);
    g_game_6645c4->M_5BAEC0(0xd);
    g_game_6645c4->SetInt_5BAD60(0);
    g_game_6645c4->SetInt_5BAF20(1);
    g_game_6645c4->SetInt_5BAF40(1);
    g_game_6645c4->Set_5BAF70(0, 0);
    g_game_6645c4->SetByte_5BB170(1);
    g_game_6645c4->SetByte_5BB190(0);
    g_game_6645c4->SetByte_5BB1A0(0);
    g_game_6645c4->SetInt_5BB1B0(0);
    g_game_6645c4->SetInt_5BB1C0(0);
    g_game_6645c4->SetByte_5BB1D0(0);
    g_game_6645c4->SetByte_5BB200(0x4b);
    g_game_6645c4->M_5BAEE0(g_662be0);
    if (!g_game_6645c4->Get9AA_4217C0()) {
        for (int i = 0; i < 8; i++) {
            g_game_6645c4->Set_421C30(i, 1);
            g_game_6645c4->SetByte_5BAFA0(i, 0x1e);
        }
        color_btn_960[0]->SetState_F4(0);
        g_game_6645c4->Set_5BB000(0, color_btn_960[0]->GetNotifyId1_4AFA00());
        g_game_6645c4->Set9B3_421B90(3);
    } else {
        g_game_6645c4->Set928_421A60(0);
        g_game_6645c4->M_421A80(g_662be0);
        g_game_6645c4->SetByte_5BB1E0(0);
        g_game_6645c4->SetByte_5BB1F0(0);
    }
    g_game_6645c4->Set9BE_421C20(3);
    g_game_6645c4->ConditionC9_421D70(0);
    g_game_6645c4->ConditionCA_421D90(0);
    score_b2c->SetActive_14(0);
    score_lbl_b28->SetActive_14(0);
    FillOptions_4FD4A0();
    UpdateSummary_4FB500();
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x4FE070)
void TRIBE_Screen_MP_Setup::UpdateResetButton_4FE070()
{
    T4FF020Settings s;
    if (g_comm_handler_664520->IsHost_42D490()) {
        if (!g_comm_handler_664520->IsLobbyLaunched_42DBB0())
            goto fail;
        if (!((T4FE070Src*)(S434530*)g_comm_handler_664520->lobby_15f0)->field_178)
            goto ok;
        Init4FE070(&s);
        if (!Get4FE070(&s)) {
fail:
            reset_btn_d30->SetActive_14(1);
            return;
        }
        if (s.civs_set_0f || s.game_type_set_11 || s.map_types_set_126 || s.map_size_set_128 ||
            s.difficulty_set_12a || s.resources_set_12c || s.population_set_134 || s.game_speed_set_136 ||
            s.start_age_set_138 || s.victory_set_13a || s.victory_value_set_140 || s.team_together_set_142 ||
            s.lock_teams_set_144 || s.lock_speed_set_146 || s.record_148 || s.reveal_map_set_14a ||
            s.all_techs_set_14c || s.cheats_set_14e || s.my_civ_set_150 || s.my_color_set_152 ||
            s.my_team_set_154 || s.field_156) {
            reset_btn_d30->SetActive_14(0);
            return;
        }
ok:
        reset_btn_d30->SetActive_14(1);
        return;
    }
    reset_btn_d30->SetActive_14(0);
}
#pragma function(strcpy)
#pragma function(memset)
#pragma intrinsic(strcpy)

#pragma intrinsic(memset)
#pragma function(strcpy)
// 0x4FE3B0 — show/hide and enable the setup controls for the current
// multiplayer role (a1 = force read-only).
MATCH_FUNC(0x4FE3B0)
void TRIBE_Screen_MP_Setup::UpdateControls_4FE3B0(int a1)
{
    if (g_game_6645c4->Get9AA_4217C0() && (g_comm_handler_664520->IsSending_431750() || g_comm_handler_664520->IsReceiving_431740())) {
        if (ready_d34) {
            ((TButtonPanel*)ready_btn_adc)->SetState_F4(0);
            g_comm_handler_664520->SetMyReadiness_42F3E0(0, 0, 0, g_comm_handler_664520->IsHost_42D490() ? 0 : g_game_6645c4->CheckCD_41F0C0(0) + 1,
                               0, 0, 0, 0, 2, 0xe);
            ready_d34 = 0;
        }
        field_d9c = 1;
        info_text_a14->SetActive_14(1);
        info_text_a14->SetTextLines_FC(GetString_4A2180(0x263b), 0);
        game_type_aec->SetActive_14(0);
        game_type_lbl_ae8->SetActive_14(0);
        map_type_af4->SetActive_14(0);
        map_type_lbl_af0->SetActive_14(0);
        map_size_afc->SetActive_14(0);
        map_size_lbl_af8->SetActive_14(0);
        difficulty_b04->SetActive_14(0);
        difficulty_lbl_b00->SetActive_14(0);
        resources_b0c->SetActive_14(0);
        resources_lbl_b08->SetActive_14(0);
        population_b1c->SetActive_14(0);
        population_lbl_b18->SetActive_14(0);
        game_speed_b64->SetActive_14(0);
        game_speed_lbl_b60->SetActive_14(0);
        start_age_b14->SetActive_14(0);
        start_age_lbl_b10->SetActive_14(0);
        victory_b24->SetActive_14(0);
        victory_lbl_b20->SetActive_14(0);
        time_b34->SetActive_14(0);
        time_lbl_b30->SetActive_14(0);
        score_b2c->SetActive_14(0);
        score_lbl_b28->SetActive_14(0);
        team_together_b3c->SetActive_14(0);
        team_together_lbl_b50->SetActive_14(0);
        lock_teams_b7c->SetActive_14(0);
        lock_teams_lbl_b78->SetActive_14(0);
        lock_speed_b74->SetActive_14(0);
        lock_speed_lbl_b70->SetActive_14(0);
        record_b84->SetActive_14(0);
        record_lbl_b80->SetActive_14(0);
        reveal_map_b6c->SetActive_14(0);
        reveal_map_lbl_b68->SetActive_14(0);
        all_techs_b44->SetActive_14(0);
        all_techs_lbl_b58->SetActive_14(0);
        allow_cheats_b48->SetActive_14(0);
        allow_cheats_lbl_b5c->SetActive_14(0);
        reset_btn_d30->SetActive_14(0);
        return;
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        tech_tree_btn_d2c->SetDisabled_4AF980(ready_d34);
        game_type_aec->SetActive_14(1);
        game_type_lbl_ae8->SetActive_14(1);
        map_type_af4->SetActive_14(1);
        map_type_lbl_af0->SetActive_14(1);
        map_size_afc->SetActive_14(1);
        map_size_lbl_af8->SetActive_14(1);
        difficulty_b04->SetActive_14(1);
        difficulty_lbl_b00->SetActive_14(1);
        resources_b0c->SetActive_14(1);
        resources_lbl_b08->SetActive_14(1);
        population_b1c->SetActive_14(1);
        population_lbl_b18->SetActive_14(1);
        game_speed_b64->SetActive_14(1);
        game_speed_lbl_b60->SetActive_14(1);
        start_age_b14->SetActive_14(1);
        start_age_lbl_b10->SetActive_14(1);
        victory_b24->SetActive_14(1);
        victory_lbl_b20->SetActive_14(1);
        time_b34->SetActive_14(1);
        time_lbl_b30->SetActive_14(1);
        score_b2c->SetActive_14(1);
        score_lbl_b28->SetActive_14(1);
        team_together_b3c->SetActive_14(1);
        team_together_lbl_b50->SetActive_14(1);
        lock_teams_b7c->SetActive_14(1);
        lock_teams_lbl_b78->SetActive_14(1);
        lock_speed_b74->SetActive_14(1);
        lock_speed_lbl_b70->SetActive_14(1);
        record_b84->SetActive_14(1);
        record_lbl_b80->SetActive_14(1);
        reveal_map_b6c->SetActive_14(1);
        reveal_map_lbl_b68->SetActive_14(1);
        all_techs_b44->SetActive_14(1);
        all_techs_lbl_b58->SetActive_14(1);
        allow_cheats_b48->SetActive_14(1);
        allow_cheats_lbl_b5c->SetActive_14(1);
        UpdateResetButton_4FE070();
    }

    int v;
    if (g_game_6645c4->Get9AA_4217C0())
        v = game_type_aec->M_4B2A90() == 3;
    else
        v = g_game_6645c4->Get928_421760();
    if (info_text_a14)
        info_text_a14->SetActive_14(v);
    if (map_type_lbl_af0)
        map_type_lbl_af0->SetActive_14(v == 0);
    if (map_type_af4)
        map_type_af4->SetActive_14(v == 0);
    if (map_size_lbl_af8)
        map_size_lbl_af8->SetActive_14(v == 0);
    if (map_size_afc)
        map_size_afc->SetActive_14(v == 0);

    int w;
    if (g_game_6645c4->Get9AA_4217C0())
        w = game_type_aec->M_4B2A90() == 2;
    else
        w = g_game_6645c4->Get_5BB140();
    v = w == 0;
    resources_lbl_b08->SetActive_14(v);
    resources_b0c->SetActive_14(v);

    if (g_game_6645c4->Get9AA_4217C0())
        v = game_type_aec->M_4B2A90() == 1;
    else
        v = g_game_6645c4->Get_5BB150();
    victory_lbl_b20->SetActive_14(v == 0);
    victory_b24->SetActive_14(v == 0);
    if (v) {
        time_lbl_b30->SetActive_14(0);
        time_b34->SetActive_14(0);
        score_lbl_b28->SetActive_14(0);
        score_b2c->SetActive_14(0);
    } else {
        v = victory_b24->M_4B2A90() == 7;
        time_lbl_b30->SetActive_14(v);
        time_b34->SetActive_14(v);
        v = victory_b24->M_4B2A90() == 8;
        score_lbl_b28->SetActive_14(v);
        score_b2c->SetActive_14(v);
    }

    if (g_game_6645c4->Get9AA_4217C0()) {
        int locked;
        if (!g_comm_handler_664520->IsHost_42D490() || (g_comm_handler_664520->IsHost_42D490() && ready_d34))
            locked = 1;
        else
            locked = 0;
        if (a1)
            locked = 1;
        for (int i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
            if (locked) {
                player_drop_9a0[i]->SetActive_14(0);
                name_label_840[i]->SetActive_14(1);
            } else if (g_game_6645c4->Get9AA_4217C0() && g_comm_handler_664520->IsHost_42D490()
                       && i != g_comm_handler_664520->GetMe_42D470() - 1) {
                player_drop_9a0[i]->SetActive_14(1);
                name_label_840[i]->SetActive_14(0);
            } else {
                player_drop_9a0[i]->SetActive_14(0);
                name_label_840[i]->SetActive_14(1);
                if (g_game_6645c4->Get9A9_4217B0()) {
                    if ((i == 0 && player_drop_9a0[0]->M_4B26F0() < 3)
                        || (i > 0 && player_drop_9a0[i]->M_4B26F0() < 2)) {
                        player_drop_9a0[i]->SetActive_14(0);
                        name_label_840[i]->SetActive_14(1);
                    } else {
                        player_drop_9a0[i]->SetActive_14(1);
                        name_label_840[i]->SetActive_14(0);
                    }
                }
            }
        }
        UpdateResetButton_4FE070();
        record_b84->SetDisabled_4AF980(locked);
        game_type_aec->SetHighlight_4B2AF0(locked);
        map_type_af4->SetHighlight_4B2AF0(locked);
        map_size_afc->SetHighlight_4B2AF0(locked);
        difficulty_b04->SetHighlight_4B2AF0(locked);
        resources_b0c->SetHighlight_4B2AF0(locked);
        population_b1c->SetHighlight_4B2AF0(locked);
        game_speed_b64->SetHighlight_4B2AF0(locked);
        start_age_b14->SetHighlight_4B2AF0(locked);
        victory_b24->SetHighlight_4B2AF0(locked);
        time_b34->SetHighlight_4B2AF0(locked);
        score_b2c->SetHighlight_4B2AF0(locked);
        reveal_map_b6c->SetHighlight_4B2AF0(locked);
        team_together_b3c->SetDisabled_4AF980(locked);
        lock_teams_b7c->SetDisabled_4AF980(locked);
        lock_speed_b74->SetDisabled_4AF980(locked);
        reveal_map_b6c->SetHighlight_4B2AF0(locked);
        all_techs_b44->SetDisabled_4AF980(locked);
        allow_cheats_b48->SetDisabled_4AF980(locked);
        int style = locked ? 3 : 6;
        record_b84->SetInt_5AED50(style);
        team_together_b3c->SetInt_5AED50(style);
        lock_teams_b7c->SetInt_5AED50(style);
        lock_speed_b74->SetInt_5AED50(style);
        all_techs_b44->SetInt_5AED50(style);
        allow_cheats_b48->SetInt_5AED50(style);
        ((TButtonPanel*)reset_btn_d30)->SetDisabled_4AF980(ready_d34);
    }
    ReadSettings_4FF020();
}
#pragma function(memset)
#pragma intrinsic(strcpy)

#pragma intrinsic(memset)
#pragma function(strcpy)
// 0x4FED00 — copy the option drop-downs/check boxes into the game settings
// (map type, scenario name, map/size/style, ages, resources, population,
// victory, cheats, path finding, speed, lock teams, ...), then the settings
// update (slot +0x4C) and clear the dirty flag. Speeds are float bits
// (1.0f/1.5f/2.0f) through the int setters.
MATCH_FUNC(0x4FED00)
void TRIBE_Screen_MP_Setup::StoreSettings_4FED00()
{
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (game_type_aec->M_4B2A90() == 3) {
            g_game_6645c4->Set928_421A60(1);
            g_game_6645c4->M_421A80((char*)((TListPanel*)info_text_a14)->GetCurLineValue_4BD490());
        } else {
            g_game_6645c4->Set928_421A60(0);
            g_game_6645c4->M_421A80(g_662be0);
        }
        g_game_6645c4->SetByte_5BB1E0(game_type_aec->M_4B2A90() == 2);
        g_game_6645c4->SetByte_5BB1F0(game_type_aec->M_4B2A90() == 1);
    }
    if (g_game_6645c4->IsZero928_421770()) {
        g_game_6645c4->M_5BAEE0(map_type_af4->GetSelectedText_4B2A50());
        g_game_6645c4->M_5BAEC0(map_type_af4->M_4B2A90());
        g_game_6645c4->M_5BAD80(map_size_afc->M_4B2A90());
    }
    g_game_6645c4->Set9BE_421C20(difficulty_b04->M_4B2A90());
    if (g_game_6645c4->Get9A9_4217B0())
        g_game_6645c4->Set_422330(difficulty_b04->M_4B2A90());
    if (g_game_6645c4->Get_5BB140())
        g_game_6645c4->SetInt_5BB1B0(0);
    else
        g_game_6645c4->SetInt_5BB1B0(resources_b0c->M_4B2A90());
    g_game_6645c4->SetInt_5BB1C0(start_age_b14->M_4B2A90());
    g_game_6645c4->SetByte_5BB200(population_b1c->M_4B2A90());
    switch (victory_b24->M_4B2A90()) {
    case 7:
        g_game_6645c4->Set_5BAF70(7, time_b34->M_4B2A90());
        break;
    case 8:
        g_game_6645c4->Set_5BAF70(8, score_b2c->M_4B2A90());
        break;
    default:
        g_game_6645c4->Set_5BAF70(victory_b24->M_4B2A90(), 1);
        break;
    }
    g_game_6645c4->SetByte_5BB190(!team_together_b3c->GetState_4AF9F0());
    g_game_6645c4->SetInt_5BAD60(reveal_map_b6c->M_4B2A90());
    g_game_6645c4->SetByte_5BB1A0(all_techs_b44->GetState_4AF9F0());
    if (lock_teams_b7c->GetState_4AF9F0())
        g_game_6645c4->SetCA_421D00();
    else
        g_game_6645c4->ClearCA_421D40();
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (lock_speed_b74->GetState_4AF9F0())
            g_game_6645c4->SetC9_421CF0();
        else
            g_game_6645c4->ClearC9_421D30();
        if (g_game_6645c4->Get9A9_4217B0()) {
            switch (game_speed_b64->M_4B2A90()) {
            case 0:
                g_game_6645c4->Set108C_421CE0(1.0f);
                break;
            case 1:
                g_game_6645c4->Set108C_421CE0(1.5f);
                break;
            default:
                g_game_6645c4->Set108C_421CE0(2.0f);
                break;
            }
        } else {
            switch (game_speed_b64->M_4B2A90()) {
            case 0:
                g_game_6645c4->Set9CC_421CD0(1.0f);
                break;
            case 1:
                g_game_6645c4->Set9CC_421CD0(1.5f);
                break;
            default:
                g_game_6645c4->Set9CC_421CD0(2.0f);
                break;
            }
        }
        g_game_6645c4->Set9AE_421B40(allow_cheats_b48->GetState_4AF9F0());
    }
    g_game_6645c4->slot_019();
    settings_dirty_d88 = 0;
}
#pragma function(memset)
#pragma intrinsic(strcpy)

#pragma intrinsic(memset)
// 0x4FF020 - read the game-settings block from the comm object (+0x15F0)
// and apply each present value to its control. The defaults come from the
// same inline as 0x4FE070 (Init4FE070): its inlined symbols shift the C2 temp
// ids so the civ-flag load gets the original's SIB order [base+i]
// (docs/matching.md "SIB base/index order"); the population switch has an
// explicit case 75 (the original's jump table has its own entry for it).
MATCH_FUNC(0x4FF020)
void TRIBE_Screen_MP_Setup::ReadSettings_4FF020()
{
    T4FF020Settings s;
    Init4FE070(&s);

    if (!g_comm_handler_664520->lobby_15f0 || !g_comm_handler_664520->lobby_15f0->GetSettings_434530(&s))
        return;

    if (s.field_156 && !s.field_155)
        g_game_6645c4->SetByte_5BB180(1);

    if (s.civs_set_0f) {
        TDropDownPanel** p = civ_drop_9c0;
        for (int n = 8; n; n--, p++) {
            int v = (*p)->M_4B2A90();
            (*p)->Clear_4B2AD0();
            (*p)->M_4B27F0(1);
            for (int i = 1; i <= 13; i++) {
                if (i <= 15 && s.civs_00[i] == 1)
                    (*p)->AddString_4B2940(0x27f6 + i, i);
            }
            if (s.civs_00[14]) {
                (*p)->M_4B27F0(0);
                (*p)->AddString_4B2940(0x27f6, 0x1e);
            }
            if ((*p)->M_4B2A10(v) != -1)
                (*p)->M_4B28B0(v);
            else
                (*p)->SelectByValue_4B2810(0);
        }
    }

    if (s.game_type_set_11) {
        switch (s.game_type_10) {
        case 0:
            game_type_aec->M_4B28B0(0);
            game_type_aec->SetHighlight_4B2AF0(1);
            break;
        case 1:
            game_type_aec->M_4B28B0(1);
            game_type_aec->SetHighlight_4B2AF0(1);
            break;
        case 2:
            game_type_aec->M_4B28B0(2);
            game_type_aec->SetHighlight_4B2AF0(1);
            break;
        case 3:
            game_type_aec->Clear_4B2AD0();
            game_type_aec->AddString_4B2940(0x34e4, 3);
            game_type_aec->M_4B28B0(3);
            map_type_index_b94 = game_type_aec->M_4B2A90();
            field_db8 = 1;
            field_db4 = 0;
            break;
        default:
            game_type_aec->SelectByValue_4B2810(0);
            game_type_aec->SetHighlight_4B2AF0(1);
            break;
        }
    }

    if (s.map_types_set_126) {
        int v = map_type_af4->M_4B2A90();
        map_type_af4->Clear_4B2AD0();
        int n = 0;
        for (int i = 0; i < 16; i++) {
            if (s.map_types_116[i]) {
                n++;
                switch (i) {
                case 1: map_type_af4->AddString_4B2940(0x2a7c, 0xa); break;
                case 2: map_type_af4->AddString_4B2940(0x2a7d, 0xb); break;
                case 3: map_type_af4->AddString_4B2940(0x2a7e, 0xc); break;
                case 4: map_type_af4->AddString_4B2940(0x2a7f, 0xd); break;
                case 5: map_type_af4->AddString_4B2940(0x2a80, 0xe); break;
                case 6: map_type_af4->AddString_4B2940(0x2a81, 0xf); break;
                case 7: map_type_af4->AddString_4B2940(0x2a82, 0x10); break;
                case 8: map_type_af4->AddString_4B2940(0x2a83, 0x11); break;
                case 9: map_type_af4->AddString_4B2940(0x2a84, 0x12); break;
                case 10: map_type_af4->AddString_4B2940(0x2a85, 0x13); break;
                case 11: map_type_af4->AddString_4B2940(0x2a86, 0x14); break;
                case 12: map_type_af4->AddString_4B2940(0x2a87, 0x15); break;
                case 13: map_type_af4->AddString_4B2940(0x2a88, 0x16); break;
                case 14: map_type_af4->AddString_4B2940(0x2a89, 0x17); break;
                case 15: map_type_af4->AddString_4B2940(0x2a8a, 0x18); break;
                case 0: map_type_af4->AddString_4B2940(0x2a7b, 9); break;
                default: map_type_af4->AddString_4B2940(0x2a7b, 9); break;
                }
            }
        }
        if (map_type_af4->M_4B2A10(v) != -1)
            map_type_af4->M_4B28B0(v);
        else
            map_type_af4->SelectByValue_4B2810(0);
        if (n == 1)
            map_type_af4->SetHighlight_4B2AF0(1);
    }

    if (s.map_size_set_128) {
        switch (s.map_size_127) {
        case 0: map_size_afc->M_4B28B0(0); break;
        case 1: map_size_afc->M_4B28B0(1); break;
        case 3: map_size_afc->M_4B28B0(3); break;
        case 4: map_size_afc->M_4B28B0(4); break;
        case 5: map_size_afc->M_4B28B0(5); break;
        default: map_size_afc->M_4B28B0(2); break;
        }
        map_size_afc->SetHighlight_4B2AF0(1);
    }

    if (s.difficulty_set_12a) {
        switch (s.difficulty_129) {
        case 1: difficulty_b04->M_4B28B0(3); break;
        case 2: difficulty_b04->M_4B28B0(2); break;
        case 3: difficulty_b04->M_4B28B0(1); break;
        case 4: difficulty_b04->M_4B28B0(0); break;
        case 0: difficulty_b04->M_4B28B0(4); break;
        default: difficulty_b04->M_4B28B0(4); break;
        }
        difficulty_b04->SetHighlight_4B2AF0(1);
    }

    if (s.resources_set_12c) {
        switch (s.resources_12b) {
        case 1: resources_b0c->M_4B28B0(1); break;
        case 2: resources_b0c->M_4B28B0(2); break;
        case 3: resources_b0c->M_4B28B0(3); break;
        case 0: resources_b0c->M_4B28B0(0); break;
        default: resources_b0c->M_4B28B0(0); break;
        }
        resources_b0c->SetHighlight_4B2AF0(1);
    }

    if (s.population_set_134) {
        switch (s.population_130) {
        case 25: population_b1c->M_4B28B0(25); break;
        case 50: population_b1c->M_4B28B0(50); break;
        case 75: population_b1c->M_4B28B0(75); break;
        case 100: population_b1c->M_4B28B0(100); break;
        case 125: population_b1c->M_4B28B0(125); break;
        case 150: population_b1c->M_4B28B0(150); break;
        case 175: population_b1c->M_4B28B0(175); break;
        case 200: population_b1c->M_4B28B0(200); break;
        default: population_b1c->M_4B28B0(75); break;
        }
        population_b1c->SetHighlight_4B2AF0(1);
    }

    if (s.game_speed_set_136) {
        switch (s.game_speed_135) {
        case 1: game_speed_b64->M_4B28B0(1); break;
        case 2: game_speed_b64->M_4B28B0(2); break;
        case 0: game_speed_b64->M_4B28B0(0); break;
        default: game_speed_b64->M_4B28B0(1); break;
        }
        game_speed_b64->SetHighlight_4B2AF0(1);
    }

    if (s.start_age_set_138) {
        switch (s.start_age_137) {
        case 1: start_age_b14->M_4B28B0(2); break;
        case 2: start_age_b14->M_4B28B0(3); break;
        case 3: start_age_b14->M_4B28B0(4); break;
        case 4: start_age_b14->M_4B28B0(5); break;
        case 5: start_age_b14->M_4B28B0(6); break;
        case 0: start_age_b14->M_4B28B0(0); break;
        default: start_age_b14->M_4B28B0(0); break;
        }
        start_age_b14->SetHighlight_4B2AF0(1);
    }

    if (s.victory_set_13a) {
        switch (s.victory_139) {
        case 1:
            victory_b24->M_4B28B0(1);
            break;
        case 2:
            victory_b24->M_4B28B0(7);
            time_lbl_b30->SetActive_14(1);
            time_b34->SetActive_14(1);
            break;
        case 3:
            victory_b24->M_4B28B0(8);
            score_lbl_b28->SetActive_14(1);
            score_b2c->SetActive_14(1);
            break;
        case 0:
            victory_b24->M_4B28B0(9);
            break;
        default:
            victory_b24->M_4B28B0(9);
            break;
        }
        victory_b24->SetHighlight_4B2AF0(1);
    }

    if (s.victory_value_set_140 && s.victory_set_13a) {
        switch (s.victory_139) {
        case 3:
            score_b2c->SetHighlight_4B2AF0(1);
            score_b2c->M_4B28B0(s.victory_value_13c);
            break;
        case 2:
            time_b34->SetHighlight_4B2AF0(1);
            time_b34->M_4B28B0(s.victory_value_13c);
            break;
        }
    }

    if (s.team_together_set_142) {
        if (s.team_together_141)
            team_together_b3c->SetState_F4(1);
        else
            team_together_b3c->SetState_F4(0);
        team_together_b3c->SetDisabled_4AF980(1);
    }
    if (s.lock_teams_set_144) {
        if (s.lock_teams_143)
            lock_teams_b7c->SetState_F4(1);
        else
            lock_teams_b7c->SetState_F4(0);
        lock_teams_b7c->SetDisabled_4AF980(1);
    }
    if (s.lock_speed_set_146) {
        if (s.lock_speed_145)
            lock_speed_b74->SetState_F4(1);
        else
            lock_speed_b74->SetState_F4(0);
        lock_speed_b74->SetDisabled_4AF980(1);
    }
    if (s.record_set_147) {
        // Original bug, kept: the asm tests +0x145 (lock speed) here
        // (`mov al,[esp+0x159]`, block at esp+0x14), never +0x148.
        if (s.lock_speed_145)
            record_b84->SetState_F4(1);
        else
            record_b84->SetState_F4(0);
        record_b84->SetDisabled_4AF980(1);
    }

    if (s.reveal_map_set_14a) {
        switch (s.reveal_map_149) {
        case 1: reveal_map_b6c->M_4B28B0(1); break;
        case 2: reveal_map_b6c->M_4B28B0(2); break;
        case 3: reveal_map_b6c->M_4B28B0(3); break;
        case 0: reveal_map_b6c->M_4B28B0(0); break;
        default: reveal_map_b6c->M_4B28B0(0); break;
        }
        reveal_map_b6c->SetHighlight_4B2AF0(1);
    }

    if (s.all_techs_set_14c) {
        if (s.all_techs_14b)
            all_techs_b44->SetState_F4(1);
        else
            all_techs_b44->SetState_F4(0);
        all_techs_b44->SetDisabled_4AF980(1);
    }
    if (s.cheats_set_14e) {
        if (s.cheats_14d)
            allow_cheats_b48->SetState_F4(1);
        else
            allow_cheats_b48->SetState_F4(0);
        allow_cheats_b48->SetDisabled_4AF980(1);
    }

    if (s.my_civ_set_150) {
        int p = g_comm_handler_664520->GetMe_42D470() - 1;
        if (p >= 0 && p < 8) {
            if (civ_drop_9c0[p]->M_4B28B0(s.my_civ_14f) == 1)
                civ_drop_9c0[p]->SetHighlight_4B2AF0(1);
        }
    }
    if (s.my_color_set_152) {
        int p = g_comm_handler_664520->GetMe_42D470() - 1;
        if (p >= 0 && p < 8) {
            int c = s.my_color_151 - 1;
            if (c >= 0 && c < 8) {
                color_btn_960[p]->SelectById_4AF8F0(c);
                color_btn_960[p]->SetDisabled_4AF980(1);
            }
        }
    }
    if (s.my_team_set_154) {
        int p = g_comm_handler_664520->GetMe_42D470() - 1;
        if (p >= 0 && p < 8) {
            int c = s.my_team_153 - 1;
            if (c >= 0 && c < 5) {
                team_btn_980[p]->SelectById_4AF8F0(c);
                team_btn_980[p]->SetDisabled_4AF980(1);
            }
        }
    }
}
#pragma function(memset)
