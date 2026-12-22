// tribe_dialog_vote.cpp: TU078 of the original link order (0x45B600-0x45CEA0), low confidence; name: inferred: core vt:0x6203EC TRIBE_Dialog_Vote.
// Classes: vt:0x6203EC nv:0x45BE30 nv:0x45BFD0; "Vote System Dialog" (panel_ez screen)
// Assembled by Scripts/tu_move.py from Source/gfx/C_vt6203EC.cpp, Source/ui/C_TRIBE_Screen_Options.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_vt6203EC.cpp
// TRIBE_Dialog_Vote — the "Vote System Dialog" (vtable 0x6203EC; scalar deleting dtor
// 0x45BDA0 lives in ui/C_TRIBE_Screen_Options.cpp). Vote bookkeeping over the
// comm object g_comm_handler_664520 and the debug sink 0x4378C0.
#include "Function.hpp"
#include "gfx/C_vt6203EC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/S48F970Get.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_inp.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B3220.hpp"
#include "ui/C_cluster_4AF870.hpp"
#include "ui/C_scr_game.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "game/S422D50.hpp"

extern "C" void __cdecl sub_4378C0(void* self, int level, const char* fmt, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" void __cdecl sub_619860(int a1);
extern void __cdecl sub_5F90B0(void* p);
extern S422D50* g_chat_log_664524;
extern char g_662be0[];

// Local views of the world's per-player record and its palette entry at
// +0x158, exactly as the tpnl button draw uses them.
#include "game/C_vt61E15C.hpp"   // folded: Pal6203EC, T44B330Civ
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x45B600 — constructor (parent, player, name, status): screen base
// 0x4B0F30 "Vote System Dialog", vtable 0x6203EC, clear the child slots,
// load "dlg_plbn.shp" (+0x898), the 0x208 x 0x212 dialog frame (0x4B0FA0),
// the title (0x23C5 when player_940 is set, else 0x23C7) and the three column
// headers; one name/latency/vote row per human player 1..8; the abstain/yes/no
// radio buttons, the drop button (only with player_940), the chat history list
// (+0x890, filled from the g_chat_log_664524 chat ring) and the chat edit (+0x884);
// stamp the creation time; a spectator (state 3) gets abstain/yes disabled
// and no relabelled "Exit"; then reset the eight vote rows (0x45C2F0).
// Original quirk kept: the -1 loop writes voter_8bc[1..8], so index 8 lands
// on created_8dc (overwritten with the creation time further down).
// Written over an address-suffixed view so the real screen-base ctor/dtor
// (0x4B0F30/0x4B11A0) give the EH frame.
#ifndef MATCHED_NATIVE
#include "ui/S4AGetBulk.hpp"
#include <string.h>
class B45B600_4B0F30 {            // local view: screen base ctor/dtor and panel_ez creators
public:
    B45B600_4B0F30(char* name);   // 0x4B0F30
    ~B45B600_4B0F30();            // 0x4B11A0
    int Setup_4B0FA0(void* area, TPanel* owner, int w, int h, char* pic, int picId, int a7);
    char* GetString_4A2180(int id);
    int Label_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);
    int Text_4A4570(void* parent, void* out, int text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int Button_4A3D40(void* parent, void* out, int text, int text2, int x, int y, int w,
                      int h, int a9, int a10, int a11);
    int Scroll_4A55F0(void* out, void* list, int w);
    int Edit_4A4CE0(void* parent, void* out, char* text, int a4, int a5, int x, int y, int w,
                    int h, int font, int a11, int a12, int a13);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0x14];
    int width_14;                 // +0x14
    char pad_18[0x328 - 0x18];
    unsigned char bevel_328[6];   // +0x328 bevel colours
    char pad_32e[0x800 - 0x32e];
};
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl *Sprintf2_45B600)(char* dst, char* fmt);
class C_vt6203EC_45B600 : public B45B600_4B0F30 {
public:
    C_vt6203EC_45B600(TPanel* parent, int player, char* name, int status);
    int CountVoters_45BE60();
    void SetVote_45C2F0(int player, int state);
    void* child_800;              // +0x800
    void* child_804;              // +0x804
    void* child_808;              // +0x808
    void* child_80c;              // +0x80C
    void* arr_810[8];             // +0x810
    void* arr_830[8];             // +0x830
    void* buttons_850[8];         // +0x850
    TButtonPanel* btnAbstain_870;    // +0x870
    TButtonPanel* btnYes_874;        // +0x874
    TButtonPanel* btnNo_878;         // +0x878
    TButtonPanel* btnDrop_87c;       // +0x87C
    void* field_880;              // +0x880
    TEditPanel* chatEdit_884;     // +0x884
    void* field_888;              // +0x888
    void* field_88c;              // +0x88C
    TListPanel* list_890;          // +0x890
    void* field_894;              // +0x894
    TShape* entry_898;      // +0x898
    int players_89c[8];           // +0x89C
    int voter_8bc[8];             // +0x8BC
    unsigned long created_8dc;    // +0x8DC
    char pad_8e0[0x8e4 - 0x8e0];
    int state_8e4[9];             // +0x8E4
    char pad_908[0x90c - 0x908];
    int saved_90c[9];             // +0x90C
    char pad_930[0x938 - 0x930];
    int humans_938;               // +0x938
    void* log_93c;                // +0x93C
    int player_940;               // +0x940
    char name_944[0xa48 - 0x944]; // +0x944
    int status_a48;               // +0xA48
    unsigned int time_a4c;        // +0xA4C
};
#endif

// 0x45BF80 — send the vote message (type 0x38, status, this player).
struct T45BF80Msg {
    unsigned char type;           // +0x00 0x38
    char pad_01[3];
    int f4;                       // +0x04 filled by 0x431D60
    int status;                   // +0x08
    unsigned char player;         // +0x0C
    char pad_0d[3];
};

// 0x45BFD0 — refresh the eight vote-row labels from each voter's ping:
// every 200 ms, per non-empty row, show "connection lost" when the state is 5,
// else the latency text (or clear it when negative / this player), then set
// the visible flag and colour the text by latency bands.
// PARKED (register rotation): body is byte-aligned except the state==5 arm,
// where the original materialises the sprintf dst in eax (`lea eax,[esp+0xc]`
// / `push eax`) and we get ecx. Tried: typedef return int/void/char, direct
// variadic extern call, `(char*)0x6527b8` fmt, `&buf[0]` vs `buf` vs a local
// `char* pb`, buf declared inside/at-top/after-lat, `ADDR`. All still ecx; the
// eax/ecx rotation is intrinsic to the allocator phase (docs/matching.md 190).
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl* Sprintf2_45BFD0)(char*, int);
typedef int (__cdecl* Sprintf3_45BFD0)(char*, int, int);

// 0x45C100 — per-tick vote check: refresh the rows; when every other comm
// player has left or dropped and the host's vote count holds, close the
// dialog (0x45C880). Otherwise flag players silent for over 20 s as PROBLEM
// (state 5, old state kept at +0x90C) and restore them once they speak again.
class B45C100 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual void F8_45C100(int msg);
};

// 0x45C4E0 — game-can-continue status: 1 when nobody has voted yet (or, on
// the host, when somebody voted 2); 0 while any player is 0/5/3; otherwise
// log, and unless two players still voting 2 are not mutual allies (slot
// +0x1C, +0x154 flag), clear the game screen flag (0x4E8610).
#include "ui/C_vt622368.hpp"   // folded: P45C4E0, P45C8B0

#ifndef MATCHED_NATIVE
// 0x45C8B0 — destructor body: install the 0x6203EC vtable, clear the comm
// object's vote state, scan the seated players for two allied vote records
// whose +0x154 bytes disagree (found flag at stack +0x20), clear the game
// screen's +0x1818 when none, release the comm object, destroy every child
// slot in the original order (0x4A2120), delete the +0x898 entry (0x51EAE0 +
// 0x5F90B0), then the 0x4B11A0 base dtor (panel_ez = TDialogPanel).
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B45C8B0_4B11A0 {
public:
    virtual void vslot_00();
    ~B45C8B0_4B11A0();                     // 0x4B11A0 (masked)
    void Destroy_4A2120(void* slot);       // 0x4A2120
    char pad_04[0x800 - 4];
};
class C_vt6203EC_45C8B0 : public B45C8B0_4B11A0 {
public:
    void* child_800;                       // +0x800
    void* child_804;                       // +0x804
    void* child_808;                       // +0x808
    void* child_80c;                       // +0x80C
    void* arr_810[8];                      // +0x810
    void* arr_830[8];                      // +0x830
    void* arr_850[8];                      // +0x850 (per-row vote buttons)
    void* btn_870;                         // +0x870
    void* btn_874;                         // +0x874
    void* btn_878;                         // +0x878
    void* btn_87c;                         // +0x87C
    void* f_880;                           // +0x880
    void* chat_884;                        // +0x884
    void* f_888;                           // +0x888
    void* f_88c;                           // +0x88C
    void* list_890;                        // +0x890
    void* f_894;                           // +0x894
    TShape* entry_898;               // +0x898
    int players_89c[8];                    // +0x89C
    int voter_8bc[8];                      // +0x8BC
    unsigned long created_8dc;             // +0x8DC
    char pad_8e0[4];                       // +0x8E0
    int state_8e4[9];                      // +0x8E4
    virtual void vslot_00();
    ~C_vt6203EC_45C8B0();
};
#endif

// The chat-edit branch body lives in an inline member helper: in the original
// its prologue pushes ebp only where it is inlined (after the a2 load), and its
// early returns all land in a helper-local epilogue that pops ebp.
inline int TRIBE_Dialog_Vote::ChatEdit_Inline_45CBA0(int a2)
{
    if (a2 != 0)
        return 1;
    TRIBE_Screen_Game* parent = (TRIBE_Screen_Game*)parent_40;
    if ((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0() == 0)
        return 1;
    if (((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0())[0] == 0)
        return 1;
    char buf[0x44];
    strcpy(buf, (char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0());
    if (buf[0] == 0)
        return 1;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    if (g_game_6645c4->slot_023(world->curr_player_94, buf) != 0)
        goto done;
    if (g_game_6645c4->Get9AA_4217C0() != 0) {
        if (g_game_6645c4->gameMode_1D8 != 5)
            g_comm_handler_664520->ChatToAll_42A6A0(buf);
    } else {
        parent->Sound_4DCB10((int)buf, 0);
    }
done:
    chatEdit_884->SetText_4B3160(g_662be0);
    return 1;
}

// 0x45CBA0 — child-notify handler for the dialog's controls: the chat edit
// returns status through the parent, the four vote buttons send one of the
// status codes (0/2/3 or the drop flow), anything else returns 1. Both branches
// live in inline member helpers: the chat helper's late push ebp/epilogue and
// the buttons helper's esi=1 register range reproduce the original's split.
inline int TRIBE_Dialog_Vote::VoteButtons_Inline_45CBA0(TPanel* who, int a2)
{
    int r = 1;
    if (who == btnAbstain_870) {
        if (a2 == r) {
            SendVote_45BF80(0);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 0);
        }
        return r;
    }
    if (who == btnDrop_87c) {
        if (a2 == r) {
            g_comm_handler_664520->M_433500(g_comm_handler_664520->GetMe_42D470(), 2);
            g_game_6645c4->QuitGame_5B8800();
        }
        return r;
    }
    if (who == btnYes_874) {
        if (a2 == r) {
            SendVote_45BF80(2);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 2);
        }
        return r;
    }
    if (who == btnNo_878) {
        if (a2 == r) {
            SendVote_45BF80(3);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 3);
        }
        return r;
    }
    return r;
}

// Vote-row button view: the original calls its vtable slot at +0xF8 with a
// single message id (0x23BF/0x23C1/0x23C4/0x3331/0x3333).
class B45C2F0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void F8_45C2F0(int msg);
};

// ---- from Source/ui/C_TRIBE_Screen_Options.cpp
#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/C_vt6203EC.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "gfx/C_vt61F900.hpp"
#include "gfx/C_vt61F5B8.hpp"
#include "gfx/C_vt61EEA0.hpp"
#include "gfx/C_vt61EAD8.hpp"
#include "gfx/C_TribeTechHelpScreen.hpp"
#include "gfx/C_vt61FEAC.hpp"
#include "gfx/C_vt61FD48.hpp"
#include "gfx/C_vt61F71C.hpp"
#include "gfx/C_vt61F268.hpp"
#include "gfx/C_vt61F084.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_lst.hpp"
#include "game/C_global_6645C4.hpp"
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

class Td447530 {
public:
    void Other_447530();
};

class Td448960 {
public:
    void Other_448960();
};

class Td44c170 {
public:
    void Other_44c170();
};

class Td45c8b0 {
public:
    void Other_45c8b0();
};
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char g_662be0[];
// 0x503350 — options screen default constructor ("Options", "scr6"): the
// title, the 0x3EA back button, four numbered tab buttons (+0x800..+0x80C)
// and the hotkey info text (+0x7F0), the hotkey group list (+0x81C, with
// scroll bar) and key list (+0x828, with scroll bar) with their labels, the
// "waiting for key" note (+0x830, hidden); help ids, hotkeys loaded
// (0x5047A0), tab ring. Address-suffixed EH ctor view over the screen base
// (0x4B9B30 / 0x4B9B50), like 0x500940.
class T503350Ctl {
public:
    int SetTextId_4AF720(short state, int stringId);
    void SetTextColors_4BBA80(int color, int shadow);
    void M_4BBA40(int v);
    void M_4BBA00(int v);
    void M_4BD680(int v);
};
class B503350 {                   // local view kept: real screen-base ctor/dtor for the EH frame
public:
    virtual void vslot_00(int a1);
    B503350(char* name);          // 0x4B9B30
    ~B503350();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int M_4A4570(void* parent, TPanel** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, TPanel** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A3DE0(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A4830(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, TPanel** out, int x, int y, int w, int h, int font);
    int M_4A55F0(TPanel** out, TPanel* list, int w);
    void SetInt_4A6500(TPanel* p);
    void M_4A6520(TPanel* child, int id, int a3);
    void SetCurrChild_4A1DD0(TPanel* p);
    void M_4A1FF0(TPanel** list, short n);
    char pad_04[0x14 - 4];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char pad_1c[0xdc - 0x1c];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x330 - 0xe0];
    int field_330;                // +0x330
    int field_334;                // +0x334
    char pad_338[0x7e4 - 0x338];
};
class C_TRIBE_Screen_Options_503350 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_503350();
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848
};
#define CTL503350(p) ((T503350Ctl*)(p))

// 0x446EA0 — TRIBE_Dialog_About constructor ("About Dialog"): a 580x502 frame with
// the parent's picture, two background text panels (+0x824/+0x828), the title,
// the version line, the product-id block (registry "PID", circle picture
// +0x834 when the 0x2424 string is empty), the copyright text, the logos
// picture (+0x838) and the Credits / OK buttons (Esc on OK) in a tab ring.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include <stdio.h>
#include <string.h>
#include "ui/S4AGetBulk.hpp"
#include "ui/T4A5920Ctl.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;
extern void* g_66451c;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T446EA0Panel {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31();
    virtual void Vt_32(); virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35();
    virtual void Vt_36(); virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39();
    virtual void Vt_40(); virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43();
    virtual void Vt_44(); virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47();
    virtual void Vt_48(); virtual void Vt_49(); virtual void Vt_50(); virtual void Vt_51();
    virtual void Vt_52(); virtual void Vt_53(); virtual void Vt_54(); virtual void Vt_55();
    virtual void Vt_56(); virtual void Vt_57(); virtual void Vt_58(); virtual void Vt_59();
    virtual void Vt_60(); virtual void Vt_61(); virtual void Vt_62(); virtual void Vt_63();
    virtual void Vt_64(); virtual void Vt_65(); virtual void Vt_66();
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5);  // +0x10C
    void SetBackground_4BBAC0(int a, unsigned char b);
    int GetTextRect_4BD6A0(TRect* r);
    char pad_04[0x2a8 - 4];
    int hotkey_2a8;               // +0x2A8 (button hotkey: key, shift, ctrl, alt)
    int hotkeyShift_2ac;
    int hotkeyCtrl_2b0;
    int hotkeyAlt_2b4;
};
class T446EA0Pic {
public:
    T446EA0Pic();                 // 0x4B7F20
    int Setup_4B8040(void* area, void* parent, int x, int y, int w, int h, char* name,
                     int id, int a9, int a10);
    void M_4B81A0(int a1, int a2);
    int GetX_47DA00();
    int GetWidth_5C07A0();
    char pad_00[0x244];
};
#include "types/game/C_cluster_421880.h"
class T446EA0Reg { public: char* M_4BE010(int a1, char* name); };
class B446EA0_4B0F30 {
public:
    B446EA0_4B0F30(char* name);   // 0x4B0F30
    ~B446EA0_4B0F30();            // 0x4B11A0
    char pad_00[0x0c];
    int x_0c;                     // +0x0C
    char pad_10[0x20 - 0x10];
    void* area_20;                // +0x20 draw area
    char pad_24[0x328 - 0x24];
    unsigned char colors_328[6];  // +0x328 text colours
    char pad_32e[0x800 - 0x32e];
};
class C_vt61EAD8_446EA0 : public B446EA0_4B0F30 {
public:
    T446EA0Panel* title_800;      // +0x800
    T446EA0Panel* version_804;    // +0x804
    T446EA0Panel* pidLabel_808;   // +0x808
    T446EA0Panel* pidText_80c;    // +0x80C
    T446EA0Panel* label_810;      // +0x810
    T446EA0Panel* text_814;       // +0x814
    T446EA0Panel* label_818;      // +0x818
    T446EA0Panel* pid_81c;        // +0x81C
    T446EA0Panel* copyright_820;  // +0x820
    T446EA0Panel* back_824;       // +0x824
    T446EA0Panel* back_828;       // +0x828
    T446EA0Panel* credits_82c;    // +0x82C
    T446EA0Panel* ok_830;         // +0x830
    T446EA0Pic* circle_834;       // +0x834
    T446EA0Pic* logos_838;        // +0x838
    C_vt61EAD8_446EA0(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    int Text_4A4830(void* parent, T446EA0Panel** out, char* text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int Label_4A4570(void* parent, T446EA0Panel** out, int id, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);
    int Pic_4A5920(void* parent, T446EA0Pic** out, char* name, int id, int x, int y, int w,
                   int h, int a9, int a10, int a11, int a12, int a13);
    int Add_4A3D40(void* parent, T446EA0Panel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    char* GetString_4A2180(int id);
    void GetString_4A2140(int id, char* buf, int len);
    void Link_4A1FF0(T446EA0Panel** list, short n);
    void SetCurrChild_4A1DD0(T446EA0Panel* child);
};
#endif
#ifndef MATCHED_NATIVE
// 0x447530 — TRIBE_Dialog_About destructor body: drop the fifteen child panels
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B447530_4B11A0 {
public:
    virtual void vslot_00();
    ~B447530_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61EAD8_447530 : public B447530_4B11A0 {
public:
    void* f_800[15];              // +0x800..+0x838 child panels
    virtual void vslot_00();
    ~C_vt61EAD8_447530();
};
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class T447650Credits { public: T447650Credits(); char pad_00[0xc28]; };   // 0x4D6120
#endif
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_pnl_scbr.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/C_cluster_45DF20.hpp"
// 0x447E00 — TRIBE_Dialog_Config constructor ("Config Dialog", dlg_gam): the 724x506 frame,
// title, game speed radio group (+0x818), sound / music / scroll-speed sliders
// (+0x84C, +0x85C, +0x86C), mouse-button radio group (+0x834), screen-size radio
// group (+0x884, modes the display lacks disabled), hotkey group (+0x8A0), the
// +0x8AC check box and the OK / Cancel / Help buttons with a tab ring.
// WIP: 2880/2880 B, one instruction out of order: the mouse-button loop preheader
// sets its induction variables as i, &mouse_834[i], y (xor ebp; lea ebx; mov edi,0x73),
// ours as i, y, ptr. Tried inline/pre-computed y, pointer locals, do/while, y-driven
// loops, block-scoped counters and permute.py (6x60): no change. Batch 48
// (sched.sh window 55, IL order): `0x73 + i * 0x23` / `0x23 * i` in either or
// both calls, `&text_824[1 + i]`, `text_824 + i + 1` / `mouse_834 + i`,
// `&(text_824 + 1)[i]`, `&mouse_834[i + 0]`: the IL order stays i, y, ptr.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
class B447E00_4B0F30 {
public:
    B447E00_4B0F30(char* name);   // 0x4B0F30
    ~B447E00_4B0F30();            // 0x4B11A0
    char pad_00[0x20];
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x800 - 0x24];
};
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
struct S447E00Snd {
    char pad_00[0x254];
    int volume_254;               // +0x254
};
class C_vt61EEA0_447E00 : public B447E00_4B0F30 {
public:
    int field_800;                // +0x800
    void* title_804;              // +0x804
    void* text_808[4];            // +0x808 game speed label + 3 captions
    TButtonPanel* speed_818[3];      // +0x818
    void* text_824[4];            // +0x824 mouse label + 3 captions
    TButtonPanel* mouse_834[3];      // +0x834
    void* text_840[3];            // +0x840 sound label, low/high
    TScrollBarPanel* sound_84c;        // +0x84C
    void* text_850[3];            // +0x850 music label, low/high
    TScrollBarPanel* music_85c;        // +0x85C
    void* text_860[3];            // +0x860 scroll label, low/high
    TScrollBarPanel* scroll_86c;       // +0x86C
    void* text_870[5];            // +0x870 screen size label + 3 captions
    TButtonPanel* size_884[4];       // +0x884
    void* text_894[3];            // +0x894 hotkey label + 2 captions
    TButtonPanel* hotkey_8a0[2];     // +0x8A0
    void* text_8a8;               // +0x8A8
    TButtonPanel* check_8ac;         // +0x8AC
    void* field_8b0[4];           // +0x8B0
    void* field_8c0[3];           // +0x8C0
    TButtonPanel* ok_8cc;            // +0x8CC
    TButtonPanel* cancel_8d0;        // +0x8D0
    TButtonPanel* help_8d4;          // +0x8D4
    int sound_8d8;                // +0x8D8
    int music_8dc;                // +0x8DC
    float speed_8e0;              // +0x8E0
    int scroll_8e4;               // +0x8E4
    int sound_8e8;                // +0x8E8
    int music_8ec;                // +0x8EC
    C_vt61EEA0_447E00(int a1, TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Label_4A4570(void* parent, void** out, int text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Button_4A4270(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Check_4A4010(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Scroll_4A5640(void* parent, TScrollBarPanel** out, int a3, int a4, int a5, int x, int y,
                      int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
#endif
#ifndef MATCHED_NATIVE
// 0x448960 — TRIBE_Dialog_Config destructor body: drop every child panel group
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B448960_4B11A0 {
public:
    virtual void vslot_00();
    ~B448960_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x804 - 4];
};
class C_vt61EEA0_448960 : public B448960_4B11A0 {
public:
    void* f_804;
    void* a_808[4];
    void* a_818[3];
    void* a_824[4];
    void* a_834[3];
    void* a_840[3];
    void* f_84c;
    void* a_850[3];
    void* f_85c;
    void* a_860[3];
    void* f_86c;
    void* a_870[5];
    void* a_884[4];
    void* a_894[3];
    void* a_8a0[2];
    void* f_8a8;
    void* f_8ac;
    void* a_8b0[4];
    void* a_8c0[3];
    void* f_8cc;
    void* f_8d0;
    void* f_8d4;
    virtual void vslot_00();
    ~C_vt61EEA0_448960();
};
#ifndef MATCHED_NATIVE
C_vt61EEA0_448960::~C_vt61EEA0_448960();   // moved to Source/ui/tribe_dialog_config.cpp
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x448B70 — Config Dialog notify (slot +0xC4): OK applies hotkeys, the
// check box, game speed, mouse buttons, volumes and the screen size, then
// returns to the game screen (or the main menu); the sliders apply volume
// and scroll speed live; Cancel restores the values saved on open; Help
// opens the options (hotkey) screen. The radio-button checks are six
// separate `return 1` ifs: one || condition makes a single return block
// with six jumps, which cross-jumping merges into Help's return instead of
// the music slider's.
#include "ui/S498DC0.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include "sim/C_cluster_5200F0.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "ui/C_vt6213C0.hpp"
#include <stdio.h>
extern int g_6542c0;
extern unsigned char g_6645d8;
#endif
#ifndef MATCHED_NATIVE
// 0x44BD30 — TRIBE_Dialog_Menu constructor ("Menu Dialog", dlg_men.sin): pick the
// optional rows from the game state (multiplayer / scenario / host flags),
// centre the 316x326 frame, then one 220x30 button per row from y (0x18,
// shrunk per hidden row), Esc on the last one, focus the first, tab ring,
// 0x4A38F0(0).
// WIP: register choice only: the original keeps all four flags on the stack and 0 in
// ebx (cmp byte [..], bl; push ebx); ours puts the mp flag in ebx and pushes immediate 0.
// Tried struct/array flags, init orders, if/else for the ternary, short n.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "engine-late/C_vt62D238.hpp"
class B44BD30_4B0F30 {
public:
    B44BD30_4B0F30(char* name);   // 0x4B0F30
    ~B44BD30_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F5B8_44BD30 : public B44BD30_4B0F30 {
public:
    TButtonPanel* f_800[11];
    C_vt61F5B8_44BD30(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
#endif
#ifndef MATCHED_NATIVE
// 0x44C170 — TRIBE_Dialog_Menu destructor body: drop the eleven child panels at
// +0x800 (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B44C170_4B11A0 {
public:
    virtual void vslot_00();
    ~B44C170_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61F5B8_44C170 : public B44C170_4B11A0 {
public:
    void* f_800[11];
    virtual void vslot_00();
    ~C_vt61F5B8_44C170();
};
#ifndef MATCHED_NATIVE
C_vt61F5B8_44C170::~C_vt61F5B8_44C170();   // moved to Source/ui/tribe_dialog_menu.cpp
#endif
#endif

#ifndef MATCHED_NATIVE
// 0x44C1E0 — menu button handler: save (1, 13 = save and quit; the
// multiplayer save screen outside 0x4217B0 mode), load (2), quit-and-load
// (3), back to the game (8), quit (4), options (5, 0x447E00), achievements
// (7), help (10, 0x446EA0), restart (11), resume (6), resign (12); every
// screen built with new (EH states 0..7).
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_scr_game.hpp"
extern int g_74067C;
class T44C1E0Load { public: T44C1E0Load(int a1, int a2, int a3, int a4); char pad_00[0xa18]; };  // 0x504EB0
class T44C1E0Opts { public: T44C1E0Opts(int a1, TPanel* parent); char pad_00[0x8f0]; };     // 0x447E00
class T44C1E0Ach { public: T44C1E0Ach(char* title, int a2); char pad_00[0xc9c]; };              // 0x4CFC10
class T44C1E0Help { public: T44C1E0Help(TPanel* parent); char pad_00[0x83c]; };             // 0x446EA0
class T44C1E0MpSave { public: T44C1E0MpSave(char* name, int quit); char pad_00[0xa10]; };       // 0x4FFE70
#endif

class T4A0C90Surface {
public:
    void Present_45EF10(int* rect);
};

// Global app object at 0x6645C4 as used by 0x4A3DE0: font lookup and the
// text colour table.
struct T4A3DE0Color {
    int c0;
    int c1;
    int c2;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "ui/C_cluster_49F630.hpp"
// 0x4A1C10 is called as a thiscall member here (ecx = this, unused by it).
struct TSplit { int Split_4A1C10(int flags, int packed, int* pt, int* ctrl, int* shift); };

// ---- 0x4A4010 / 0x4A4270 / 0x4A4600 / 0x4A5230: scaled child-panel creators.
// Each scales the (x, y, w, h) design rectangle by +0x14/+0xF8 and
// +0x18/+0xFC, news the child panel into *out and configures it from the
// screen's colour/font fields (+0x320..+0x350, +0x45C). Any failure sets the
// +0xDC error flag and returns 0.
extern char g_64DB20[];           // "" (0x64DB20)
extern char g_653680[];           // 0x653680

// 0x1A8-byte text panel (ctor 0x4B9F70).
class T4A4600Txt {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void SetText_61(int a1, int a2);                  // +0xF4
    virtual void slot_62();
    virtual void SetText_63(int a1, int a2);                  // +0xFC
    virtual void SetText_64(int a1, int a2, int a3, int a4);  // +0x100
    virtual void slot_65();
    virtual void SetText_66(int a1, int a2, int a3);          // +0x108
    virtual void SetColors_67(int a1, int a2, int a3, int a4, int a5,
                              int a6, int a7);                // +0x10C
    T4A4600Txt();
    int Setup_4BA190(void* a1, int a2, int x, int y, int w, int h, int* fonts,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    void SetTextColors_4BBA80(int a1, int a2);
    void M_4BBA40(int a1);
    void M_4BBAA0(int a1, int a2);
    void Scroll_4BBF20(int a1, int a2, int a3);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1a8 - 0xe0];
};

// 0x1CC-byte list panel (ctor 0x4B5950).
class T4A5230Lst : public T4A4600Txt {
public:
    T4A5230Lst();
    int Setup_4BA390(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, char** a16, int a17);
    short MoveSelection_4B60B0(int a1, short a2, int a3);
    char pad_1a8[0x1cc - 0x1a8];
};

// 0x1D8-byte text-derived panel created by 0x4A4B20 (ctor 0x4B4570).
class T4A4B20Txt : public T4A4600Txt {
public:
    T4A4B20Txt();
    int Setup_4B46C0(void* a1, int a2, int x, int y, int w, int h, int f0,
                     int f1, int f2, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16, int a17, int a18, int a19);
    char pad_1a8[0x1d8 - 0x1a8];
};

// 0x1C-byte shape entry (ctor 0x51E7F0, dtor 0x51EAE0); +0x14 = loaded.
class T4A3A50Shape {
public:
    char pad_00[0x14];
    unsigned char field_14;       // +0x14 loaded flag
    char pad_15[0x1c - 0x15];
    T4A3A50Shape(char* name, int id);
    ~T4A3A50Shape();
};

// 0x174-byte edit panel (ctor 0x4B2D50).
class T4A4CE0Edit {
public:
    T4A4CE0Edit();
    int Setup_4B2F60(void* a1, int a2, int x, int y, int w, int h, int font,
                     int a8, int a9, int a10, int a11);
    void SetDisplay_4B3760(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4B3740(int a1, int a2);
    void M_408050(int a1, int a2);
    void M_409CB0(int a1, int a2, unsigned char a3);
    void M_4B3830(int a1, int a2, int a3);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x174 - 0xe0];
};

// 0x170-byte drop-down list panel (vtable 0x622744, ctor 0x4B1230); its +0xF8
// text and +0x100 list children are text panels.
class T4A4ED0Drop {
public:
    T4A4ED0Drop();
    int Setup_4B1390(void* a1, int a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int x, int y, int w, int h, int a14,
                     int a15, int a16, int a17, int a18, int a19, int a20,
                     char** a21, int a22, int a23, int a24, int a25, int a26,
                     int a27, int a28, int a29);
    void M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6);
    void SetColorScheme_4B1B80(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void SetTextColors_4B1AB0(int a1, int a2);
    void Clear_4B2AD0();
    void M_4A1E50(int a1, int a2);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0xf8 - 0xe0];
    T4A4600Txt* field_f8;         // +0xF8 text child
    char pad_fc[0x100 - 0xfc];
    T4A4600Txt* field_100;        // +0x100 list child
    char pad_104[0x170 - 0x104];
};

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll
class T4A5640Scroll : public T4A5480Scroll {
public:
    T4A5640Scroll();
    int Setup_4B9D80(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14);
    char pad_1c8[0x1d0 - 0x1c8];
};
// Panel the 0x4A5480 scrollbar is attached to (0x4BA530).
class T4A5480Owner {
public:
    void SetScrollbar_4BA530(T4A5480Scroll* bar, int a2);
};

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

#ifndef MATCHED_NATIVE
// 0x4A5CE0..0x4A6160 — the message-box family: look the message up by
// string id (0x4A2140, 0x200 bytes) or take it as text, create the named
// dialog screen (0x814 bytes, ctor 0x44C790; default names "OKDialog",
// "YesNoDialog", "YesNoCancelDialog") and set it up (0x44C870) with this
// screen's button shape (+0x354/+0x458), the a3/a4 size, the button set
// (0 = OK, 2 = yes/no, 4 = yes/no/cancel) and the message.
class T4A5D40Dlg {
public:
    T4A5D40Dlg(char* name);       // 0x44C790
    int Setup_44C870(TEasy_Panel* parent, char* shape, int shapeId, int a4, int a5,
                     int buttons, char* text, int w, int h, int a10);
    char pad_00[0x814];
};
class T4A6160Dlg {
public:
    T4A6160Dlg(TEasy_Panel* parent, int a1, char* name, int a3, int a4, int a5); // 0x44B400
    char pad_00[0x914];
};

// 0x4A61E0 / 0x4A6240 — busy cursor on/off: flag +0x470, load the wait
// (IDC_WAIT) or arrow cursor into the game, cursor set 6/0, and save/restore
// the mouse pointer's +0x144 setting in +0x488.
class T4A61E0Ptr {
public:
    int GetHotRect_48A860();
    void SetInt_48A850(int v);
};

#endif  // MATCHED_NATIVE

#pragma intrinsic(abs)

// Text child at +0x828 of the options screen (pnl_txt layout: +0x100/+0x104
// shorts, +0x108 font; 0x4BCBC0 measures the text into a rect).
class T503FE0Txt {
public:
    virtual void Delete_00(int flags);
    char pad_04[0x100 - 4];
    short field_100;              // +0x100
    short pad_102;
    short field_104;              // +0x104
    short pad_106;
    int field_108;                // +0x108 font
    int GetFont() { return field_108; }
    void MeasureRow_4BCBC0(int dc, short a2, short a3, int* rect, int a5, int a6);
};
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

// 0x5038A0 — options screen constructor with a mode (+0x7E4; 1 returns to
// the "Game Screen"): as 0x503350, but the panel is set up centred on the
// 800x600 screen (0x4A23E0) and made the focus panel (0x4A1E50, 0x49F850);
// the cancel-side tab (+0x804) uses text 0x4D06.
struct T5038A0Dd {                // DirectDraw object (g->+0x6C)
    char pad_00[0x18];
    int w_18;                     // +0x18 screen width
    int h_1c;                     // +0x1C screen height
};
class C_TRIBE_Screen_Options_5038A0 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_5038A0(int mode);
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848

    int M_4A23E0(T5038A0Dd* dd, int a2, char* name, int id, int a5, int x, int y,
                 int w, int h, int a10);
    void M_4A1E50(int a1, short a2);
};
#endif

// 0x503E00 — options screen destructor: drop the 0x5047D0 hook, refresh the
// "Game Screen" panel (0x4DA260), release the child panels (0x4A2120 on
// +0x7EC/+0x7F4/+0x7FC[5]/+0x814), delete +0x828/+0x82C and the cleared
// +0x818..+0x824/+0x7F0 objects, then the screen base dtor 0x4B9B50.
// Written as an address-suffixed dtor view over a local vptr-carrying screen
// base (like 0x4ED7C0) so the vtable and EH-state stores are compiler-emitted.
class T503E00Obj {
public:
    virtual ~T503E00Obj();
};
class T503E00Game {
public:
    void RefreshHelp_4DA260();
};
class B503E00 {
public:
    virtual void vslot_00(int a1);
    ~B503E00();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    void M_5047D0();
    char pad_04[0x7ec - 4];
};
class C_TRIBE_Screen_Options_503E00 : public B503E00 {
public:
    virtual void vslot_00(int a1);
    ~C_TRIBE_Screen_Options_503E00();
    T503E00Obj* field_7ec;        // +0x7EC
    T503E00Obj* field_7f0;        // +0x7F0
    T503E00Obj* field_7f4;        // +0x7F4
    char pad_7f8[0x7fc - 0x7f8];
    T503E00Obj* field_7fc[5];     // +0x7FC
    char pad_810[0x814 - 0x810];
    T503E00Obj* field_814;        // +0x814
    T503E00Obj* field_818;        // +0x818
    T503E00Obj* field_81c;        // +0x81C
    T503E00Obj* field_820;        // +0x820
    T503E00Obj* field_824;        // +0x824
    T503E00Obj* field_828;        // +0x828
    T503E00Obj* field_82c;        // +0x82C
};
class Td503e00 {
public:
    void Other_503e00();
};

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_472E50.hpp"
#include "ui/C_vt621F6C_views.hpp"
// 0x504110 — slot +0xC4 (child notify): a click on the key list starts
// waiting for a key, a group-list pick refills the key list, "YesNoDialog"
// yes (0) restores all default hotkeys; the screen's buttons (type 3, code 1)
// by id: 0 quit (0x41F5F0), 1 reset the selected key to its default (clearing
// the line that already uses it), 2 back to the Game Screen (re-opening the
// Config Dialog) or the Main Menu, 3 wait for a key, 4 ask to reset all.
// Id 1 writes the default key back with the OLD ctrl/alt/shift flags (as
// the original does). Case bodies are in original body-address order.
class T504110Hk {                 // 0x472EF0 with byte flags (pushed as dwords)
public:
    void SetHotkey_472EF0(int row, int col, int key, unsigned char ctrl,
                          unsigned char alt, unsigned char shift, int id);
};
#define Hk504110(p) ((T504110Hk*)(p))
#endif

// 0x504560 — fill the selected-line list (+0x828) with the hotkeys of a
// group: one line per named entry, value (group << 16) + index, text the key
// name (with the ctrl/alt/shift bits cleared) or "???" when unbound; keep the
// selection.
class T504560Hk {
public:
    int Count_4731E0(int group);
    int Key_472E50(int row, int col, unsigned char* a, unsigned char* b,
                   unsigned char* c);
};
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Save_472CC0(int a1, int a2);
};

#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#else
#define TRACE_NOP_504970 __asm nop
#endif

// 0x5049E0 — bind the key to the selected hotkey line: clear the hotkey
// that already uses it (and blank its line), store it, rewrite the selected
// line with the key name, stop waiting and redraw.
// WIP: 45 diff lines. Original keeps `col` (sel & 0xFF) memory-only (computed
// in eax) with spill slots line=+4, col=+8; ours computes col via edi and
// swaps the two slots. Tried hit[3]/hit[2] arrays, sel reuse as line,
// in-place row/col, declaration order, permute.py; w6: separate v/row/col
// locals (45 lines). w6 also fixed `#ifndef MATCHED_NATIVE#pragma intrinsic`
// on one line (the strcpy pragma was swallowed; strcpy is now inline).
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
#define Lst5049E0(p) ((TListPanel*)(p))
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.

// 0x505380 — "commandlog - <day>.<month>.<year> - <hour>.<min>" for now.
struct T505380Tm {
    int sec, min, hour, mday, mon, year;
};

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(abs)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45B600)
C_vt6203EC_45B600::C_vt6203EC_45B600(TPanel* parent, int player, char* name, int status)
    : B45B600_4B0F30("Vote System Dialog")
{
    char buf[100];
    TButtonPanel* group[3];
    *(int*)this = 0x6203ec;
    humans_938 = CountVoters_45BE60();
    child_800 = 0;
    child_804 = 0;
    child_80c = 0;
    child_808 = 0;
    btnAbstain_870 = 0;
    btnDrop_87c = 0;
    btnYes_874 = 0;
    btnNo_878 = 0;
    player_940 = player;
    status_a48 = status;
    time_a4c = 0;
    log_93c = (void*)g_comm_handler_664520->log_160c;
    if (name)
        strcpy(name_944, name);
    else
        name_944[0] = 0;
    int i;
    for (i = 0; i < 8; i++) {
        arr_810[i] = 0;
        arr_830[i] = 0;
        buttons_850[i] = 0;
        players_89c[i] = 0;
    }
    chatEdit_884 = 0;
    field_888 = 0;
    field_88c = 0;
    field_894 = 0;
    entry_898 = 0;
    entry_898 = new TShape("dlg_plbn.shp", 0xc63a);
    if (entry_898 == 0)
        return;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x208, 0x212,
                      ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    if (player_940)
        ((Sprintf2_45B600)sub_5FCE14)(buf, GetString_4A2180(0x23c5));
    else
        ((Sprintf2_45B600)sub_5FCE14)(buf, GetString_4A2180(0x23c7));
    if (!Label_4A4830(this, &child_800, buf, 10, 3, width_14 - 0x14, 0x28, 1, 1, 1, 0))
        return;
    if (!Text_4A4570(this, &child_804, 0x333d, 0x32, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    if (!Text_4A4570(this, &child_808, 0x333e, 0xf0, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    if (!Text_4A4570(this, &child_80c, 0x333f, 0x140, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    for (i = 1; i < 9; i++) {
        voter_8bc[i] = -1;
        state_8e4[i] = 1;
        saved_90c[i] = 1;
    }
    int row = 0;
    int y = 0x41;
    for (i = 1; i < 9; i++) {
        int id = g_game_6645c4->Get_422210(i);
        if (id > 0) {
            int st = 0;
            for (int j = 1; j <= g_game_6645c4->Get9B3_4219F0(); j++) {
                if (g_game_6645c4->Get_422210(j) == id)
                    st = g_comm_handler_664520->PlayerState_42D580(j);
            }
            if (st == 2) {
                if (!Label_4A4830(this, &arr_810[row], (char*)g_comm_handler_664520->PlayerName_42DB70(i), 0x32, y,
                                  0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                if (!Label_4A4830(this, &arr_830[row], "--", 0xf0, y, 0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                if (!Text_4A4570(this, &buttons_850[row], 0x3330, 0x140, y, 0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                state_8e4[i] = 0;
                players_89c[row] = i;
                voter_8bc[row] = id;
                row++;
                y += 0x1e;
            }
        }
    }
    if (!Text_4A4570(this, &field_88c, 0x333b, 0, 0x140, 0x5a, 0x1e, 4, 1, 1, 0))
        return;
    if (!Button_4A3D40(this, &btnAbstain_870, 0x23bf, 0, 0x64, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    if (!Button_4A3D40(this, &btnYes_874, 0x3331, 0, 0xf0, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    if (!Button_4A3D40(this, &btnNo_878, 0x23c1, 0, 0x17c, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    group[0] = btnAbstain_870;
    group[1] = btnYes_874;
    group[2] = btnNo_878;
    btnAbstain_870->SetRadioGroup_4AF400(group, 3);
    btnYes_874->SetRadioGroup_4AF400(group, 3);
    btnNo_878->SetRadioGroup_4AF400(group, 3);
    btnAbstain_870->SelectRadio_4AF870();
    if (player_940) {
        if (!Button_4A3D40(this, &btnDrop_87c, 0x333c, 0, 0xb4, 0x1ef, 0xb4, 0x1e, 0xa, 0, 0))
            return;
    }
    if (!Label_4A4830(this, &list_890, g_662be0, 0xa, 0x165, 0x1f4, 0x60, 0xa, 0, 0, 0))
        return;
    if (!Scroll_4A55F0(&field_880, list_890, 0x14))
        return;
    list_890->SetBevel_10C(3, bevel_328[0], bevel_328[1], bevel_328[2], bevel_328[3], bevel_328[4],
                           bevel_328[5]);
    list_890->Clear_4BD5E0();
    if (!Text_4A4570(this, &field_888, 0x2668, 0, 0x1c9, 0x4b, 0x1e, 4, 1, 1, 0))
        return;
    if (!Edit_4A4CE0(this, &chatEdit_884, g_662be0, 0x41, 0, 0x42, 0x1ce, 0x1bb, 0x17, 0xb, 1, 0, 1))
        return;
    chatEdit_884->SetHelp_4A21B0(0x7850, -1);
    int n;
    int k;
    if (g_chat_log_664524->Get_422E10()) {
        n = g_chat_log_664524->GetBufLeft_438680();
        for (k = n + 1; k < 0x32; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
        for (k = 0; k <= n; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
    } else {
        n = g_chat_log_664524->GetBufLeft_438680();
        for (k = 0; k <= n; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
    }
    list_890->Scroll_4BBF20(7, 0, 1);
    SetCurrChild_4A1DD0(chatEdit_884);
    created_8dc = timeGetTime();
    sub_4378C0(log_93c, 1, "Vote Dialog - mCreationTime %ld", created_8dc);
    if (g_comm_handler_664520->PlayerState_42D580(g_comm_handler_664520->GetMe_42D470()) == 3) {
        btnAbstain_870->SetDisabled_4AF980(1);
        btnYes_874->SetDisabled_4AF980(1);
        btnNo_878->SetText_4AF510(0, "Exit");
    }
    for (i = 1; i < 9; i++)
        SetVote_45C2F0(i, 0);
}
#endif

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x45BDA0)
TRIBE_Dialog_Vote* TRIBE_Dialog_Vote::D_45BDA0(int flags)
{
    ((Td45c8b0*)this)->Other_45c8b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CTL503350

// 0x45BDC0 — slot +0x64: a resign command (0x17BC/0x17BD) for player 1..8
// marks that player's vote state 4 (0x45C2F0); then the screen base handler.
MATCH_FUNC(0x45BDC0)
int TRIBE_Dialog_Vote::User_45BDC0(unsigned msg, int player)
{
    if ((msg == 0x17bc || msg == 0x17bd) && player > 0 && player < 9) {
        sub_4378C0(log_93c, 1, "VoteDialog handle_user_command() Player Resigned - Player %d", player);
        state_8e4[player] = 4;
        SetVote_45C2F0(player, 4);
    }
    return M_4364F0(msg, player);
}

// 0x45BE30 — number of the eight comm players in state 2.
MATCH_FUNC(0x45BE30)
int TRIBE_Dialog_Vote::CountHumans_45BE30()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
            n++;
    }
    return n;
}

// 0x45BE60 — number of seated players that can still vote: state 2, or not
// resigned (+0x04), not dropped (app +0x1095) and not flagged (0x428AE0).
MATCH_FUNC(0x45BE60)
int TRIBE_Dialog_Vote::CountVoters_45BE60()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        int idx = g_game_6645c4->Get_422210(i);
        if (idx > 0) {
            if (g_comm_handler_664520->PlayerState_42D580(i) == 2) {
                n++;
            } else {
                RGE_Game_World* world = g_game_6645c4->world_41C;
                if (!world->players_4c[idx]->Get_48F970()
                    && !g_game_6645c4->array_1095[i] && !g_comm_handler_664520->Get_428AE0(i)) {
                    n++;
                }
            }
        }
    }
    return n;
}

// 0x45BEE0 — recommend dropping player when both the dialog and the
// player's last message are over a minute old and the player is in state 2.
MATCH_FUNC(0x45BEE0)
int TRIBE_Dialog_Vote::DropRecommended_45BEE0(int player)
{
    int now = timeGetTime();
    if (now - created_8dc > 60000) {
        int last = g_comm_handler_664520->time_1344[player];
        if (timeGetTime() - last > 60000 && g_comm_handler_664520->PlayerState_42D580(player) == 2) {
            sub_4378C0(log_93c, 1, "getDropRecommended() = TRUE - Player %d", player);
            sub_4378C0(log_93c, 1, "  mCreationTime %ld, timeGetTime() %ld", created_8dc, timeGetTime());
            return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x45BF80)
void TRIBE_Dialog_Vote::SendVote_45BF80(int status)
{
    T45BF80Msg m;
    m.type = 0x38;
    m.status = status;
    m.player = player_940;
    g_comm_handler_664520->M_431D60((char*)&m);
    sub_4378C0(log_93c, 1, "VoteDialog sendVoteMessage - status %d", status);
}

// pickwhatif 2026-12-17: only rr cursor -1 just before the sprintf lea buf (pick 3) matches: two hidden rr picks after the g_comm_handler_664520 load (pure count).
// 2026-12-21 (wave 4, 2): pickdiff: the extra pick is a `gone` eax pick on the Latency line; switch on
// the state (16), tt/pid/split locals, inline accessors for g_comm_handler_664520 / turnTiming, a slot pointer: 2..6.
// 2026-12-21 wave 6 (2): pickdiff: our extra rr pick is merged away on the Latency line; st/pid locals, an
// `int* sp` state pointer, `1 + i`, a turnTiming local: 2..6.
WIP_FUNC(0x45BFD0)
void TRIBE_Dialog_Vote::RefreshRows_45BFD0()
{
    unsigned long now = timeGetTime();
    if (now - time_a4c <= 200)
        return;
    time_a4c = now;
    for (int i = 0; i < 8; i++) {
        char buf[20];
        if (arr_830[i] == 0)
            continue;
        int lat = g_comm_handler_664520->turnTiming_15f8->Latency_438910(i + 1);
        if (state_8e4[i + 1] == 5) {
            ((Sprintf2_45BFD0)sub_5FCE14)(&buf[0], 0x6527b8);
            ((TTextPanel*)arr_830[i])->SetActive_14(1);
        } else if (lat >= 0 && i != g_comm_handler_664520->GetMe_42D470() - 1) {
            ((Sprintf3_45BFD0)sub_5FCE14)(buf, 0x64daf4, lat);
            ((TTextPanel*)arr_830[i])->SetActive_14(1);
        } else {
            buf[0] = 0;
            ((TTextPanel*)arr_830[i])->SetTextLines_FC(g_662be0, 0);
            ((TTextPanel*)arr_830[i])->SetActive_14(0);
        }
        if (state_8e4[i + 1] == 5)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff, 0);
        else if ((unsigned int)lat <= 500)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff00, 0);
        else if ((unsigned int)lat <= 1100)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xffff, 0);
        else
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff, 0);
        ((TTextPanel*)arr_830[i])->SetTextLines_FC(buf, 0);
    }
}

MATCH_FUNC(0x45C100)
void TRIBE_Dialog_Vote::Tick_45C100()
{
    int ok = 1;
    RefreshRows_45BFD0();
    int i;
    for (i = 1; i < 9; i++) {
        if (i == g_comm_handler_664520->GetMe_42D470())
            continue;
        if (g_comm_handler_664520->PlayerState_42D580(i) != 2 || g_game_6645c4->array_1095[i] || g_comm_handler_664520->Get_428AE0(i))
            ok = 0;
    }
    if (!ok && player_940 && CountHumans_45BE30() == humans_938
        && g_comm_handler_664520->AllReachedTurn_42AAF0()) {
        Close_45C880();
        return;
    }
    for (i = 1; i < 9; i++) {
        unsigned long last = g_comm_handler_664520->time_1344[i];
        if (timeGetTime() - last > 20000 && g_comm_handler_664520->PlayerState_42D580(i) == 2
            && i != g_comm_handler_664520->GetMe_42D470() && state_8e4[i] != 4 && state_8e4[i] != 5) {
            int k = Row_45C100(i);
            if (k == -1)
                continue;
            B45C100* b = (B45C100*)buttons_850[k];
            if (!b)
                continue;
            b->F8_45C100(0x23be);
            saved_90c[i] = state_8e4[i];
            state_8e4[i] = 5;
            sub_4378C0(log_93c, 1, "VoteDialog - setting player %d to PROBLEM", i);
        } else {
            unsigned long last2 = g_comm_handler_664520->time_1344[i];
            if (timeGetTime() - last2 <= 20000 && g_comm_handler_664520->PlayerState_42D580(i) == 2
                && i != g_comm_handler_664520->GetMe_42D470() && state_8e4[i] == 5) {
                SetVote_45C2F0(i, saved_90c[i]);
                sub_4378C0(log_93c, 1, "VoteDialog - setting player %d to %d", i,
                           saved_90c[i]);
            }
        }
    }
}

// 0x45C2F0 — record a player's vote state: find the player's row, message its
// button for the new state, store state_8e4, and refresh the dialog buttons.
// The `case 4: goto vote4;` + `default: vote4:` split keeps the switch range at
// 0..4 (cmp ebp,4 / 5-entry table) while one body serves both labels.
MATCH_FUNC(0x45C2F0)
void TRIBE_Dialog_Vote::SetVote_45C2F0(int player, int state)
{
    int idx = 0;
    for (; idx < 8; idx++) {
        if (players_89c[idx] == player)
            break;
    }
    if (idx >= 8)
        return;
    if (buttons_850[idx] == 0)
        return;
    if (player < 0)
        return;

    if (g_comm_handler_664520->PlayerState_42D580(player) == 2
        && !g_game_6645c4->array_1095[player]
        && g_comm_handler_664520->Get_428AE0(player) == 0) {

        switch (state) {
        case 0:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23bf);
            break;
        case 1:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3331);
            break;
        case 2:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23c1);
            break;
        case 3:
            g_comm_handler_664520->M_433500(player, 3);
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3333);
            break;
        case 4:
            goto vote4;
        default:
        vote4:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23c4);
            break;
        }
        state_8e4[player] = state;
        if (player == g_comm_handler_664520->GetMe_42D470()) {
            TButtonPanel* btn;
            switch (state) {
            case 0:
                btn = btnAbstain_870;
                break;
            case 2:
                if (player_940 == 0) {
                    char* s = g_game_6645c4->GetStringStatic_020(0x3342);
                    g_comm_handler_664520->ChatToAll_42A6A0(s);
                }
                btn = btnYes_874;
                break;
            case 3:
                btn = btnNo_878;
                break;
            default:
                btn = btnAbstain_870;
                break;
            }
            btn->SelectRadio_4AF870();
        }
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, state);
    } else {
        ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3333);
        g_comm_handler_664520->M_433500(player, 2);
        state_8e4[player] = 4;
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, 1);
    }
}

MATCH_FUNC(0x45C4E0)
int TRIBE_Dialog_Vote::CanContinue_45C4E0()
{
    int i;
    if (player_940) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] != 0)
                break;
        }
        if (i >= 9)
            return 1;
    }
    if (!player_940) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] == 2)
                return 1;
        }
    }
    for (i = 1; i < 9; i++) {
        int v = state_8e4[i];
        if (v == 0 || v == 5 || v == 3)
            return 0;
    }
    sub_4378C0(log_93c, 1, "UpdateStatus - getGameCanContinue returns TRUE");
    int bad = 0;
    if (g_game_6645c4->world_41C) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] != 2)
                continue;
            int a = g_game_6645c4->Get_422210(i);
            if (a <= 0 || a >= g_game_6645c4->world_41C->player_count_48)
                continue;
            RGE_Player* pa = g_game_6645c4->world_41C->players_4c[a];
            if (!pa)
                continue;
            for (int j = 1; j < 9; j++) {
                if (state_8e4[j] != 2)
                    continue;
                int b = g_game_6645c4->Get_422210(j);
                if (b <= 0 || a == b || b >= g_game_6645c4->world_41C->player_count_48)
                    continue;
                RGE_Player* pb = g_game_6645c4->world_41C->players_4c[b];
                if (!pb)
                    continue;
                if (!pa->IsSelf_4AAEE0(b) || !pb->IsSelf_4AAEE0(a) || !pa->b154 || !pb->b154)
                    bad = 1;
            }
        }
        if (bad)
            return 1;
    }
    if (g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->SetInt_4E8610(0);
    return 1;
}

// 0x45C6E0 — game-can-save status: returns 0 while any of the eight opponent
// slots (state_8e4[1..8]) is 0/2/5; otherwise logs, fills the caller's name
// buffer (from name_944, or the 0x26E2 status string), writes field_a48 to the
// out slot and returns 1.
MATCH_FUNC(0x45C6E0)
int TRIBE_Dialog_Vote::CanSave_45C6E0(char* buffer, int* out)
{
    for (int i = 1; i < 9; i++) {
        int v = state_8e4[i];
        if (v == 0 || v == 5 || v == 2)
            return 0;
    }
    sub_4378C0(log_93c, 1, "UpdateStatus - getGameCanSaveAndExit returns TRUE");
    if (name_944[0] != 0) {
        strcpy(buffer, name_944);
    } else {
        g_comm_handler_664520->MakeSaveName_426F50(buffer, g_game_6645c4->GetStringStatic_020(0x26e2), 1);
    }
    *out = status_a48;
    return 1;
}

// 0x45C790 — host-or-candidate test: when the first comm player equals this
// player, or when the drop-recommended scan ends on this player, log and
// return 1; otherwise 0.
MATCH_FUNC(0x45C790)
int TRIBE_Dialog_Vote::IsHostOrCandidate_45C790()
{
    int rec = -1;
    int h = g_comm_handler_664520->GetHostPlayer_42FBC0();
    if (h == g_comm_handler_664520->GetMe_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    for (int i = 0; i < 9; i++) {
        if (g_comm_handler_664520->GetHostPlayer_42FBC0() == i) {
            int j = i;
            for (; j < 9; j++) {
                if (g_comm_handler_664520->PlayerState_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                    rec = j;
            }
            if (j == 9) {
                j = 0;
                if (i > 0) {
                    for (; j < i; j++) {
                        if (g_comm_handler_664520->PlayerState_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                            rec = j;
                    }
                }
            }
        }
    }
    if (rec == g_comm_handler_664520->GetMe_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    return 0;
}

// 0x45C880 — close: back to the game screen, drop the dialog, clear the
// comm object's vote state (0x431D90).
MATCH_FUNC(0x45C880)
void TRIBE_Dialog_Vote::Close_45C880()
{
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Vote System Dialog");
    if (g_comm_handler_664520)
        g_comm_handler_664520->Clear206C_431D90();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45C8B0)
C_vt6203EC_45C8B0::~C_vt6203EC_45C8B0()
{
    int found;
    g_comm_handler_664520->IncrementVoteCount_426F10();
    found = 0;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    if (world) {
        for (int i = 1; i < 9; i++) {
            if (state_8e4[i] == 5 || state_8e4[i] == 1 || state_8e4[i] == 4)
                continue;
            int idx = g_game_6645c4->Get_422210(i);
            if (idx <= 0)
                continue;
            RGE_Game_World* world = g_game_6645c4->world_41C;
            if (idx >= world->player_count_48)
                continue;
            RGE_Player* rec = world->players_4c[idx];
            if (!rec)
                continue;
            for (int j = 1; j < 9; j++) {
                if (state_8e4[j] == 5 || state_8e4[j] == 1 || state_8e4[j] == 4)
                    continue;
                int other = g_game_6645c4->Get_422210(j);
                if (other <= 0 || idx == other)
                    continue;
                RGE_Game_World* w2 = g_game_6645c4->world_41C;
                if (other >= w2->player_count_48)
                    continue;
                RGE_Player* rec2 = w2->players_4c[other];
                if (!rec2)
                    continue;
                if (!rec->IsSelf_4AAEE0(other) || !rec2->IsSelf_4AAEE0(idx)
                    || !rec->b154 || !rec2->b154)
                    found = 1;
            }
        }
    }
    if (!found && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->SetInt_4E8610(0);
    if (g_comm_handler_664520)
        g_comm_handler_664520->Clear206C_431D90();
    Destroy_4A2120(&child_800);
    Destroy_4A2120(&child_80c);
    Destroy_4A2120(&child_804);
    Destroy_4A2120(&child_808);
    for (int i = 0; i < 8; i++) {
        Destroy_4A2120(&arr_810[i]);
        Destroy_4A2120(&arr_850[i]);
        Destroy_4A2120(&arr_830[i]);
    }
    Destroy_4A2120(&list_890);
    Destroy_4A2120(&f_880);
    Destroy_4A2120(&chat_884);
    Destroy_4A2120(&f_888);
    Destroy_4A2120(&f_88c);
    Destroy_4A2120(&f_894);
    Destroy_4A2120(&btn_870);
    Destroy_4A2120(&btn_87c);
    Destroy_4A2120(&btn_874);
    Destroy_4A2120(&btn_878);
    TShape* entry = entry_898;
    if (entry) {
        entry->Dtor_51EAE0();
        sub_5F90B0(entry);
    }
}
#endif

MATCH_FUNC(0x45CBA0)
int TRIBE_Dialog_Vote::Notify_45CBA0(TPanel* who, int a2, int a3, int a4)
{
    if (who) {
        if (who == chatEdit_884)
            return ChatEdit_Inline_45CBA0(a2);
        return VoteButtons_Inline_45CBA0(who, a2);
    }
    return Forward_4A1BE0(0, a2, a3, a4);
}

// 0x45CD80 — draw the eight vote rows: reset the panel shape, then for each
// row with a player index set that player's palette colour and draw the entry
// shape at (x+0x32, y+row*0x1e+0x43); post-draw the panel.
MATCH_FUNC(0x45CD80)
void TRIBE_Dialog_Vote::DrawRows_45CD80()
{
    Draw_4A2F40();
    if (entry_898 == 0)
        return;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    BeginDraw_28(0);
    int y = 0;
    int* p = voter_8bc;
    for (; y < 0xf0; y += 0x1e, p++) {
        int idx = *p;
        if (idx <= 0)
            continue;
        RGE_Player* player = world->players_4c[idx];
        RGE_Color_Table* pal = player->color_table_158;
        if (pal == 0)
            continue;
        sub_619860(pal->f_0C);
        entry_898->Draw_51EFF0(render_area_20, x_0c + 0x32, y_10 + y + 0x43, 0, 0);
    }
    EndDraw_2C();
}

// 0x45CE10 — while the in-game chat overlay is absent, append player a1's
// chat line to the history list; keep the list under 100 lines and, if the
// last line is the current one, scroll the view to the end.
MATCH_FUNC(0x45CE10)
void TRIBE_Dialog_Vote::AddChat_45CE10(int a1)
{
    if (g_game_6645c4->Get9A9_4217B0() != 0)
        return;
    int c = list_890->GetLineCount_4BCE40();
    int flag;
    if (c > 0 && (int)list_890->bottomLine_102 == c - 1)
        flag = 1;
    else
        flag = 0;
    if (c >= 0x64)
        list_890->RemoveLine_4BD310(0);
    list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(a1), 0, 0);
    if (flag)
        list_890->Scroll_4BBF20(7, 0, 1);
}
