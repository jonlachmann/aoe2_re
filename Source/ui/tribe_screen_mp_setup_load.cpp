// tribe_screen_mp_setup_load.cpp: TU173 of the original link order (0x4F3460-0x4F4920), medium confidence; name: inferred: core vt:0x6256F8 TRIBE_Screen_MP_Setup_Load.
// Classes: vt:0x6256F8; "Load Multiplayer Saved Game" setup screen (derived from the MP setup screen)
// Assembled by Scripts/tu_move.py from Source/ui/C_vt6256F8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6256F8.cpp
#include "C_vt6256F8.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "globals.hpp"
#include "C_pnl_btn.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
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

// 0x4F3B70 — slot +0x15C override (fillPlayers): with a saved game loaded,
// show each player slot's saved number, colour, team, name and civ in the
// player rows (the +0x840.. control columns of the 0x6258F8 base).
// WIP (full size, ~210 diff lines): register roles differ (original: this
// in ebp at entry, p in esi, slot in edi; ours this/edi, p/ebp, slot/esi;
// ralog: the row-pointer IV (prio 883) takes ebx, then c is coloured with
// ebp), which also stops the hoisted `push slot` before the valid/not-valid
// log branch. Drop-down fill: VC6 sinks the AddText_4B2910 call of the three
// type arms into one copy, the original keeps the type-3 call and lets the
// type-2/4 arm jump into the default arm's copy; the select (0x4B2A10 ->
// 0x4B2810) follows the st==2 arm in the original. Tried: nested/switch/
// goto shapes, per-arm select, callee alias for the type-3 call.
// logic-check 2026-12-16: calls 67/66 = codegen: AddText_4B2910 3/2, the sunk AddText copy described above
extern void __cdecl sub_4378C0(int a1, char* fmt, ...);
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
extern S422D50* g_chat_log_664524;
extern int g_664528;
typedef void (__cdecl *Log4_4F4420)(int, char*, int, int);

#include "ui/C_cluster_49F630.hpp"

// 0x4F5AB0 — reset the setup screen's state (slot 89, shared by the 0x6256F8
// and 0x6258F8 vtables): clear the control/value fields, then reset the game
// object's settings and the eight player slots (multiplayer: colours, teams,
// civs; single-player: the scenario defaults). Matched with the 15-array
// clear loop in the original's store order (Scripts/hc_order.py); the
// +0xB60..+0xB7C block really is cleared twice.
extern unsigned char g_64d4ac;
class T4F5AB0Prof {
public:
    void ApplySetup_465110();
    void Apply_465140();
};

#undef REC

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F3460)
C_vt6256F8_4F3460::C_vt6256F8_4F3460(char* game)
{
    int i;
    f_da4 = 0;
    for (i = 0; i < 8; i++) {
        f_dbc[i] = 0;
        f_dbc[i] = new TPic4F3460;
        f_dbc[i]->M_4B8040(*(int*)((char*)this + 0x20), this, 0xc6, 0x54 + i * 0x18,
                           0x64, 0x64, "hourglas.slp", 0xcf09, 1, 1);
        f_dbc[i]->SetVisible_14(0);
    }
    for (i = 0; i < 8; i++)
        name_840[i]->SetText_fc(g_662be0, 0);
    if (game)
        Load_4F3560(game);
}
#endif

MATCH_FUNC(0x4F3560)
void TRIBE_Screen_MP_Setup_Load::Load_4F3560(char* game)
{
    g_saved_game_list_66450c->Default_439410(&hdr_ddc);
    g_saved_game_list_66450c->Load_439C90(&hdr_ddc, game);
    g_comm_handler_664520->SetMyName_42E2F0(hdr_ddc.players_5c4[hdr_ddc.me_590].name_10);
    g_comm_handler_664520->SetSavedPos_433520(g_comm_handler_664520->GetMe_42D470(), hdr_ddc.me_590);
    g_comm_handler_664520->SetSaveChecksums_4329C0(hdr_ddc.field_58c + 1);
    int me = hdr_ddc.me_590;
    my_civ_bac = hdr_ddc.players_5c4[me].civ_98;
    my_color_bb4 = hdr_ddc.players_5c4[me].colour_94;
    my_team_bb8 = hdr_ddc.players_5c4[me].team_9c;
    g_game_6645c4->SetByte_5BAFA0(me - 1, my_civ_bac);
    g_game_6645c4->Set_5BB000(hdr_ddc.me_590 - 1, my_color_bb4);
    g_game_6645c4->Set_421C30(hdr_ddc.me_590 - 1, my_team_bb8);
    if (civ_drop_9c0[g_comm_handler_664520->GetMe_42D470() - 1])
        civ_drop_9c0[g_comm_handler_664520->GetMe_42D470() - 1]->M_4B28B0(my_civ_bac);
    if (color_btn_960[g_comm_handler_664520->GetMe_42D470() - 1])
        color_btn_960[g_comm_handler_664520->GetMe_42D470() - 1]->SelectById_4AF8F0(my_color_bb4);
    if (team_btn_980[g_comm_handler_664520->GetMe_42D470() - 1])
        team_btn_980[g_comm_handler_664520->GetMe_42D470() - 1]->SetState_F4((short)(my_team_bb8 - 1));
    saved_loaded_da4 = 1;
    int i;
    for (i = 0; i < 8; i++)
        ((T4F6850Text*)name_label_840[i])->SetText_fc(g_662be0, 0);
    s87();
    s88();
    for (i = 0; i < 8; i++) {
        int p = i + 1;
        if (!saved_loaded_da4)
            continue;
        int slot = g_comm_handler_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14)
            continue;
        int st = g_comm_handler_664520->PlayerState_42D580(p);
        if (st == 2) {
            g_comm_handler_664520->SetPlayerState_42D5B0(p, st);
            continue;
        }
        if (!hdr_ddc.players_5c4[slot].used_00)
            continue;
        int t = hdr_ddc.players_5c4[slot].type_04;
        if (t == 2)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 3);
        else if (t == 3)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 4);
        else if (t == 4)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 3);
    }
}

MATCH_FUNC(0x4F37C0)
C_vt6256F8_4F37C0::~C_vt6256F8_4F37C0()
{
    for (int i = 0; i < 8; i++)
        Destroy_4A2120(&f_dbc[i]);
}

// 0x4F3830 — show the loaded saved game's settings in the option controls
// (map type / scenario name, the drop-downs and check buttons), all disabled.
MATCH_FUNC(0x4F3830)
void TRIBE_Screen_MP_Setup_Load::ShowSavedSettings_4F3830()
{
    if (!saved_loaded_da4)
        return;
    if (hdr_ddc.field_e00)
        Base()->game_type_aec->M_4B28B0(1);
    else if (hdr_ddc.field_dfc)
        Base()->game_type_aec->M_4B28B0(2);
    else if (hdr_ddc.field_c04) {
        Base()->game_type_aec->M_4B28B0(3);
        Base()->map_type_af4->SetActive_14(0);
        Base()->map_size_afc->SetActive_14(0);
        Base()->map_type_lbl_af0->SetActive_14(0);
        Base()->map_size_lbl_af8->SetActive_14(0);
        Base()->info_text_a14->SetActive_14(1);
        Base()->info_text_a14->SetTextLines_FC(hdr_ddc.text_c08, 0);
    } else if (hdr_ddc.field_e04)
        Base()->game_type_aec->M_4B28B0(0);
    else
        Base()->game_type_aec->SelectByValue_4B2810(0);
    Base()->game_type_aec->SetHighlight_4B2AF0(1);
    Base()->map_type_af4->M_4B28B0(hdr_ddc.field_e0c);
    Base()->map_type_af4->SetHighlight_4B2AF0(1);
    Base()->map_size_afc->M_4B28B0(hdr_ddc.field_e08);
    Base()->map_size_afc->SetHighlight_4B2AF0(1);
    Base()->difficulty_b04->M_4B28B0(hdr_ddc.field_e20);
    Base()->difficulty_b04->SetHighlight_4B2AF0(1);
    Base()->resources_b0c->M_4B28B0(hdr_ddc.field_e1c);
    Base()->resources_b0c->SetHighlight_4B2AF0(1);
    Base()->population_b1c->M_4B28B0(hdr_ddc.field_e38);
    Base()->population_b1c->SetHighlight_4B2AF0(1);
    if (hdr_ddc.field_e3c < 1.5)
        Base()->game_speed_b64->M_4B28B0(0);
    else if (hdr_ddc.field_e3c > 1.5)
        Base()->game_speed_b64->M_4B28B0(2);
    else
        Base()->game_speed_b64->M_4B28B0(1);
    Base()->game_speed_b64->SetHighlight_4B2AF0(1);
    Base()->start_age_b14->M_4B28B0(hdr_ddc.field_e18);
    Base()->start_age_b14->SetHighlight_4B2AF0(1);
    Base()->victory_b24->M_4B28B0(hdr_ddc.field_e10);
    Base()->victory_b24->SetHighlight_4B2AF0(1);
    if (Base()->score_b2c)
        Base()->score_b2c->SetHighlight_4B2AF0(1);
    if (Base()->time_b34)
        Base()->time_b34->SetHighlight_4B2AF0(1);
    if (hdr_ddc.field_e10 == 7) {
        if (Base()->time_b34)
            Base()->time_b34->M_4B28B0(hdr_ddc.field_e14);
    } else if (hdr_ddc.field_e10 == 8) {
        if (Base()->score_b2c)
            Base()->score_b2c->M_4B28B0(hdr_ddc.field_e14);
    }
    Base()->team_together_b3c->SetState_F4(hdr_ddc.field_e24 == 0);
    Base()->team_together_b3c->SetDisabled_4AF980(1);
    Base()->lock_teams_b7c->SetState_F4((short)hdr_ddc.field_e44);
    Base()->lock_teams_b7c->SetDisabled_4AF980(1);
    Base()->reveal_map_b6c->M_4B28B0(hdr_ddc.field_e28);
    Base()->reveal_map_b6c->SetHighlight_4B2AF0(1);
    Base()->all_techs_b44->SetState_F4((short)hdr_ddc.field_e2c);
    Base()->all_techs_b44->SetDisabled_4AF980(1);
    Base()->allow_cheats_b48->SetState_F4((short)hdr_ddc.field_e30);
    Base()->allow_cheats_b48->SetDisabled_4AF980(1);
    Base()->lock_speed_b74->SetState_F4((short)hdr_ddc.field_e40);
    Base()->lock_speed_b74->SetDisabled_4AF980(1);
}

#define REC hdr_ddc.players_5c4[slot]
// big-WIP wave 2026-12-17: pickwhatif --scan best single shift @25-1 (type-3 sprintf, L369) -> 127; first phase break is already at L306, downstream of the p/slot colour swap above.
// wave 2 2026-12-21 (blk 152 -> 71): the two st==2 call results passed as arguments are named
// (`cd`, `nm`): two more ranges in that block raise the ranges it references, which gives the
// original's entry (this stays in ecx and its [esp+0x1c] home, the row base ebx). Not the original's
// shape in that arm (it loads the cd label's vtable into ebp before the M_421860 call, i.e. the
// nested call), so the real lever is elsewhere; left: st in ebp+spill, p/slot roles, the arm itself.
WIP_FUNC(0x4F3B70)
void TRIBE_Screen_MP_Setup_Load::RefreshPlayers_4F3B70()
{
    char buf[500];
    if (!saved_loaded_da4)
        return;
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        if (!saved_loaded_da4)
            return;
        int slot = g_comm_handler_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14 || slot < 0 || slot > 8)
            return;
        int st = g_comm_handler_664520->PlayerState_42D580(p);
        int mine = g_comm_handler_664520->GetMe_42D470() == p;
        if (st == 2) {
            ((TPanel*)pics_dbc[i])->SetActive_14(0);
            int cd = g_game_6645c4->M_421860(i);
            Base()->cd_label_8c0[i]->SetActive_14(cd);
            char* nm = (char*)g_game_6645c4->M_4218A0(i);
            Base()->field_8e0[i]->SetTextLines_FC(nm, 0);
            Base()->field_8e0[i]->SetActive_14(1);
        } else {
            Base()->percent_940[i]->SetPercent_5AC1C0(0);
            Base()->cd_label_8c0[i]->SetActive_14(0);
            Base()->field_8e0[i]->SetActive_14(0);
            if (hdr_ddc.players_5c4[p].type_04 == 3 || hdr_ddc.players_5c4[p].type_04 == 4)
                st = 4;
        }
        int colour;
        if (REC.used_00)
            colour = REC.colour_94;
        else
            colour = 0;
        ((Sprintf3_4F3B70)sub_5FCE14)(buf, "%d", colour);
        Base()->color_label_900[i]->SetTextLines_FC(buf, 0);
        switch (colour) {
        case 1: Base()->color_label_900[i]->SetTextColors_4BBA80(0xff0000, 0); break;
        case 2: Base()->color_label_900[i]->SetTextColors_4BBA80(0xff, 0); break;
        case 3: Base()->color_label_900[i]->SetTextColors_4BBA80(0xff00, 0); break;
        case 4: Base()->color_label_900[i]->SetTextColors_4BBA80(0xffff, 0); break;
        case 5: Base()->color_label_900[i]->SetTextColors_4BBA80(0xffff00, 0); break;
        case 6: Base()->color_label_900[i]->SetTextColors_4BBA80(0xff00ff, 0); break;
        case 7: Base()->color_label_900[i]->SetTextColors_4BBA80(0xdfdfdf, 0); break;
        case 8: Base()->color_label_900[i]->SetTextColors_4BBA80(0x182ff, 0); break;
        }
        if (st == 2 || st == 4)
            Base()->color_label_900[i]->SetActive_14(1);
        else
            Base()->color_label_900[i]->SetActive_14(0);
        Base()->color_btn_960[i]->SetDisabled_4AF980(1);
        int team;
        if (REC.used_00)
            team = REC.team_9c;
        else
            team = 1;
        team--;
        if (team == 0)
            strcpy(buf, "-");
        else
            ((Sprintf3_4F3B70)sub_5FCE14)(buf, "%d", team);
        Base()->team_label_920[i]->SetTextLines_FC(buf, 0);
        Base()->team_label_920[i]->SetActive_14(0);
        if (st == 2 || st == 4)
            Base()->team_label_920[i]->SetActive_14(1);
        Base()->team_btn_980[i]->SetDisabled_4AF980(1);
        Base()->team_btn_980[i]->SetState_F4(team);
        int c;
        if (st == 2 && !g_comm_handler_664520->IsReady_42F5C0(p))
            c = 0xff;
        else
            c = 0xff00;
        Base()->player_drop_9a0[i]->SetTextColors_4B1AB0(c, 0);
        Base()->name_label_840[i]->SetTextColors_4BBA80(c, 0);
        Base()->player_drop_9a0[i]->Clear_4B2AD0();
        if (st == 2) {
            Base()->player_drop_9a0[i]->AddText_4B2910((char*)g_comm_handler_664520->PlayerName_42DB70(p), st);
            Base()->player_drop_9a0[i]->AddString_4B2940(0x25d4, 1);
        } else if (!REC.used_00) {
            Base()->player_drop_9a0[i]->AddString_4B2940(0x25d4, 1);
        } else if (REC.type_04 == 2 || REC.type_04 == 4) {
            ((Sprintf2_4F3B70)sub_5FCE14)(buf, REC.name_10);
            Base()->player_drop_9a0[i]->AddText_4B2910(buf, 0);
        } else if (REC.type_04 == 3) {
            ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
            Base()->player_drop_9a0[i]->AddText_4B2910(buf, 4);
        } else {
            ((TPanel*)pics_dbc[i])->SetActive_14(1);
            ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
            Base()->player_drop_9a0[i]->AddString_4B2940(0x25d4, 1);
            Base()->player_drop_9a0[i]->AddText_4B2910(buf, 0);
        }
        Base()->player_drop_9a0[i]->SelectByValue_4B2810(Base()->player_drop_9a0[i]->M_4B2A10(REC.type_04 == 3 ? 4 : st));
        int ready = 0;
        if (REC.used_00) {
            ((Log4_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "fillPlayers: headerIndex is valid - %d", slot);
            if (st == 2) {
                if (g_comm_handler_664520->IsReady_42F5C0(p))
                    c = 0xff00;
                else
                    c = 0xff;
                strcpy(buf, REC.name_10);
            } else {
                int t = REC.type_04;
                if (t != 2 && t != 4) {
                    if (t == 3) {
                        ((Log5_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
                        c = 0xff00;
                    } else {
                        ((Log5_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                        ((TPanel*)pics_dbc[i])->SetActive_14(1);
                        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
                        c = 0xffff;
                    }
                } else {
                    ((Log5_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                    ((Sprintf2_4F3B70)sub_5FCE14)(buf, REC.name_10);
                    ready = 1;
                    c = 0xff00;
                }
            }
        } else {
            ((Log4_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "fillPlayers: headerIndex is NOT valid - %d", slot);
            strcpy(buf, Base()->GetString_4A2180(0x25d4));
            c = 0xff00;
        }
        Base()->name_label_840[i]->SetTextLines_FC(buf, 0);
        ((LogS_4F3B70)sub_4378C0)(g_comm_handler_664520->log_160c, 8, "playerNameText[%d]->set_text(%s)", i, buf);
        Base()->player_drop_9a0[i]->SetTextColors_4B1AB0(c, 0);
        Base()->name_label_840[i]->SetTextColors_4BBA80(c, 0);
        if (ready)
            Base()->name_label_840[i]->SetFontId_4BB930(8);
        int civ;
        if (REC.used_00)
            civ = REC.civ_98;
        else
            civ = 1;
        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", Base()->GetString_4A2180(civ + 0x27f6));
        Base()->civ_label_880[i]->SetTextLines_FC(buf, 0);
        Base()->civ_label_880[i]->SetActive_14(0);
        if (st == 2 || st == 4)
            Base()->civ_label_880[i]->SetActive_14(1);
        Base()->civ_drop_9c0[i]->SetActive_14(0);
        if (g_comm_handler_664520->IsHost_42D490() && !mine && !ready_d34
            && (REC.type_04 == 1 || REC.type_04 == 3) && REC.used_00) {
            Base()->player_drop_9a0[i]->SetActive_14(1);
            Base()->name_label_840[i]->SetActive_14(0);
        } else {
            Base()->player_drop_9a0[i]->SetActive_14(0);
            Base()->name_label_840[i]->SetActive_14(1);
        }
        Base()->field_8a0[i]->SetActive_14(0);
    }
}
#undef REC

// 0x4F4300 — slot +0x170 override: with a saved game loaded, run the base
// refresh (0x4FE3B0), disable +0xD30, then per player show the +0x9A0
// drop-down instead of the name label when another, open (type 1/3, used)
// slot of the saved game may be taken.
MATCH_FUNC(0x4F4300)
void TRIBE_Screen_MP_Setup_Load::UpdateControls_4F4300(int a1)
{
    if (!saved_loaded_da4)
        return;
    UpdateControls_4FE3B0(a1);
    ((TButtonPanel*)reset_btn_d30)->SetDisabled_4AF980(1);
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        int slot;
        if (!saved_loaded_da4)
            slot = 14;
        else
            slot = g_comm_handler_664520->M_4323F0((char*)&hdr_ddc, p);
        g_comm_handler_664520->PlayerState_42D580(p);
        int mine = g_comm_handler_664520->GetMe_42D470() == p;
        if (slot != 14 && g_comm_handler_664520->IsHost_42D490() && !mine && !ready_d34
            && (hdr_ddc.players_5c4[slot].type_04 == 1
                || hdr_ddc.players_5c4[slot].type_04 == 3)
            && hdr_ddc.players_5c4[slot].used_00) {
            ((T4F6850Ctl*)player_drop_9a0[i])->SetVisible_14(1);
            ((T4F6850Ctl*)name_label_840[i])->SetVisible_14(0);
        } else {
            ((T4F6850Ctl*)player_drop_9a0[i])->SetVisible_14(0);
            ((T4F6850Ctl*)name_label_840[i])->SetVisible_14(1);
        }
    }
}

MATCH_FUNC(0x4F4420)
int TRIBE_Screen_MP_Setup_Load::UserCommand_4F4420(unsigned msg, int arg)
{
    if (ignore_commands_da8)
        return 1;
    if (msg != 0x17af)
        return UserCommand_4F9AE0(msg, arg);
    ((Log4_4F4420)sub_4378C0)(g_669558, "$$$ USER_COMMAND: COMM_LAUNCH_GAME (%d,%d)", 0x17af, arg);
    if (g_game_6645c4->soundManager_90 && g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
        g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
        g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
    }
    g_chat_log_664524->M_422D40(g_664528);
    g_comm_handler_664520->SetWindow_42E3D0(g_664528);
    g_game_6645c4->LoadGame_5B7D90(g_comm_handler_664520->text_26cc);
    return 1;
}

// 0x4F4500 — launch check for a saved game: reset the chat filters, then
// refuse (message box) unless everyone is ready (0x42F680), the saved
// computer slots and the human slots each still form valid teams, at least
// two humans are present and the game object accepts the human count; on
// success close "Status Screen" and start the countdown (or launch).
MATCH_FUNC(0x4F4500)
int TRIBE_Screen_MP_Setup_Load::LaunchCheck_4F4500(int a1)
{
    int i;
    for (i = 1; i < 9; i++)
        g_chat_log_664524->SetChatTo_422D50(i, 1);
    if (!g_comm_handler_664520->IsHost_42D490())
        return 0;
    if (!g_comm_handler_664520->AllReady_42F680()) {
        MessageBoxId_4A5CE0(0x25c1, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    int bad_ai = 0;
    int team_ai = -1;
    int team_human = -1;
    int bad_human = 0;
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); i++) {
        int p = i + 1;
        int st = g_comm_handler_664520->PlayerState_42D580(p);
        g_comm_handler_664520->GetMe_42D470();
        int slot = p;
        int host = g_comm_handler_664520->savedPos_2014[1];
        if (host != 1) {
            if (i == 0)
                slot = host;
            else if (hdr_ddc.players_5c4[i + 1].used_00 && p == host)
                slot = 1;
        }
        if (hdr_ddc.players_5c4[slot].used_00 && hdr_ddc.players_5c4[slot].type_04 == 1) {
            if (team_ai == -1)
                team_ai = hdr_ddc.players_5c4[slot].team_9c;
            else if (team_ai != hdr_ddc.players_5c4[slot].team_9c || (team_ai == 1 && hdr_ddc.players_5c4[slot].team_9c == 1))
                bad_ai = 1;
        }
        if (st == 2 && hdr_ddc.players_5c4[slot].used_00) {
            if (team_human == -1)
                team_human = hdr_ddc.players_5c4[slot].team_9c;
            else if (team_human != hdr_ddc.players_5c4[slot].team_9c || (team_human == 1 && hdr_ddc.players_5c4[slot].team_9c == 1))
                bad_human = 1;
        }
    }
    if (bad_ai && !bad_human) {
        MessageBoxId_4A5CE0(0x263d, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    int humans = 0;
    for (i = 0; i < g_game_6645c4->Get9B3_4219F0(); ) {
        i++;
        if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
            humans++;
    }
    if (humans < 2) {
        MessageBoxId_4A5CE0(0x25c6, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_game_6645c4->SetBit_421BB0(g_comm_handler_664520->GetMe_42D470() - 1, g_game_6645c4->CheckCD_41F0C0(0));
    if (!g_game_6645c4->CheckCD_41F0C0(humans)) {
        MessageBoxId_4A5CE0(0x7d9, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    if (g_game_6645c4->Get9AA_4217C0() && a1) {
        countdown_end_dac = timeGetTime();
        return 1;
    }
    return s91();
}

// 0x4F47C0 — slot +0x16C override: launch the saved game. Flush pending
// settings, stop the +0xB9C sound, mark the saved computer slots, start the
// session, reset the chat and load the save (string 0x961 on failure).
MATCH_FUNC(0x4F47C0)
int TRIBE_Screen_MP_Setup_Load::Launch_4F47C0()
{
    if (settings_dirty_d88) {
        g_game_6645c4->slot_019();
        settings_dirty_d88 = 0;
    }
    if (g_game_6645c4->soundManager_90 && g_game_6645c4->soundManager_90->IsPlaying_5217F0(sound_b9c)) {
        g_game_6645c4->soundManager_90->Stop_521720(sound_b9c);
        g_game_6645c4->soundManager_90->Release_521470(sound_b9c);
    }
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        if (!saved_loaded_da4)
            continue;
        int slot = g_comm_handler_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14)
            continue;
        if (g_comm_handler_664520->PlayerState_42D580(p) == 2)
            continue;
        if (!hdr_ddc.players_5c4[slot].used_00)
            continue;
        int t = hdr_ddc.players_5c4[slot].type_04;
        if (t == 2)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 3);
        else if (t == 3)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 4);
        else if (t == 4)
            g_comm_handler_664520->SetPlayerState_42D5B0(p, 3);
    }
    g_comm_handler_664520->StartGameSession_42EE70();
    g_chat_log_664524->M_422D40(g_664528);
    g_comm_handler_664520->SetWindow_42E3D0(g_664528);
    if (!g_game_6645c4->LoadGame_5B7D90(g_comm_handler_664520->text_26cc)) {
        MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    return 1;
}
