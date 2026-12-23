// TRIBE_Screen_MP_Setup — setup screen on the random-map path (vtable 0x6258F8, 93 slots,
// panel_ez-derived; anchor 0x4F5A90). Fields/methods are added as bodies match.
#pragma once
#include "ptrint.h"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_cluster_4CED80.hpp"
class TListPanel;                  // ui/C_pnl_lst.hpp
class TScrollBarPanel;                 // ui/C_pnl_scbr.hpp

// Load-percentage bar (tpnl_per, vtable 0x62BD70, ctor 0x5AC0F0).
class T6258Per : public TPanel {
public:
    void SetPercent_5AC1C0(int percent);   // 0x5AC1C0 set_percentage (clamped 0..100)
};

// Drop-down list panel (vtable 0x622744, ctor 0x4B1230, created by panel_ez
// slot +0x134 0x4A4ED0). Authoritative class: the row/drop-down bodies live in
// ui/C_pnl_lst.cpp and use the fields and method signatures declared here.
// vtable 0x622744 (was C_vt622744)
class TDropDownPanel : public TPanel {
public:
    TDropDownPanel* Ctor_4B1230();                 // ctor body
    int Setup_4B1390(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7, int a8,
                 unsigned char a9, int a10, int a11, int a12, int a13, int a14,
                 short a15, int a16, int a17, int a18, int a19, int a20,
                 PTRINT* a21, int a22, int a23, int a24, int a25, int a26, int a27,
                 int a28, int a29);          // child control setup
    int MouseDown_4B17C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4B1870(int x, int y, int ctrl, int shift);
    int Key_4B1890(unsigned key, int a5, int alt, int ctrl, int shift);  // slot +0x58
    int Notify_4B1970(TPanel* who, int code, int id1, int id2);       // slot +0xC4
    void Resize_4B1A20(int a1, int a2, int a3, int a4);
    void M_4B1AE0(int v);
    void SetTextColors_4B1AB0(int color, int b);   // 0x4B1AB0 set text colours
    void M_4B1B10(int v);
    void M_4B1B40(int v);
    void M_4B1E00(PTRINT a1, int a2, int a3, int a4, int a5, int a6);
    void SetColorScheme_4B1B80(int mode, int a2, int a3, int a4,
                  int a5, int a6, int a7);
    void SetDropState_4B1E60(int v);
    int M_4B2710();
    void M_4B2730(int v);         // 0x4B2730 -> 0x4B2810
    void M_4B2740(int a1);
    void SetTabLinks_4B27C0(TPanel* prev, TPanel* next);   // slot +0xD4 override
    void SelectByValue_4B2810(int v);         // select by value
    int M_4B28B0(int v);
    int AddText_4B2910(char* text, int value);
    int AddString_4B2940(int text, int value);
    int M_4B2970(int a, PTRINT b, int c);
    int M_4B29A0(int a, int b, int c);
    int M_4B2A10(int v);
    int M_4B2A30(PTRINT a1);         // 0x4B2A30 list 0x4BD430
    PTRINT M_4B2A70(int a1);
    char* GetSelectedText_4B2A50();             // selected text
    int M_4B2A90();
    void Clear_4B2AD0();              // clear
    void SelectByText_4B2860(char* text);    // select by text
    int M_4B26F0();
    void M_4B27F0(int v);
    void SetHighlight_4B2AF0(PTRINT v);
    void Redraw_4B1710();
    PTRINT M_4B27A0();
    int M_4B29D0(int a);
    int M_4B29F0();
    int M_4B2AB0(int a);

    TTextPanel* text_f8;          // +0xF8 text panel
    TButtonPanel* button_fc;        // +0xFC drop button
    TListPanel* list_100;         // +0x100 the list
    TScrollBarPanel* scrollbar_104;   // +0x104 its scroll bar
    int drop_state_108;                // +0x108 drop state (1 closed, 2 open)
    short row_base_10c;              // +0x10C
    char pad_10e[0x110 - 0x10e];
    int text_w_110;                // +0x110 text width
    int text_h_114;                // +0x114 text height
    int btn_w_118;                // +0x118 button width
    int btn_h_11c;                // +0x11C button height
    int list_w_120;                // +0x120 list width
    int list_h_124;                // +0x124 list height
    int scroll_w_128;                // +0x128 scroll bar width
    int field_12c;                // +0x12C
    int field_130;                // +0x130
    unsigned char opens_up_134;      // +0x134 opened upwards
    char pad_135[0x138 - 0x135];
    int row_h_138;                // +0x138 row height
    unsigned char field_13c;      // +0x13C (stored as a dword by 0x4B1390)
    char pad_13d[0x140 - 0x13d];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void* highlight_148;              // +0x148
    int scheme_14c;                // +0x14C colour scheme
    unsigned char scheme_colors_150[6];   // +0x150 scheme colours
    char pad_156[0x158 - 0x156];
    int field_158;                // +0x158
    int field_15c;                // +0x15C
    int field_160;                // +0x160
    int field_164;                // +0x164
    int field_168;                // +0x168
    int field_16c;                // +0x16C
    TDropDownPanel* D_4B12F0(int flags);   // 0x4B12F0 scalar deleting dtor (slot 0)
};


// 0x158-byte settings block filled by 0x434530 (comm +0x15F0) and applied to
// the controls by 0x4FF020. Each value byte is followed by its "present" flag.
struct T4FF020Settings {
    unsigned char Flag(int i) { if (i > 15) return 0; return civs_00[i]; }
    int IsSet(int i) { return i <= 15 && civs_00[i] == 1; }
    unsigned char civs_00[15];   // +0x00 per-entry availability (1 = offer)
    unsigned char civs_set_0f;       // +0x0F apply the availability lists
    unsigned char game_type_10;       // +0x10
    unsigned char game_type_set_11;       // +0x11
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char map_types_116[16];  // +0x116
    unsigned char map_types_set_126;      // +0x126
    unsigned char map_size_127;
    unsigned char map_size_set_128;
    unsigned char difficulty_129;
    unsigned char difficulty_set_12a;
    unsigned char resources_12b;
    unsigned char resources_set_12c;
    char pad_12d[0x130 - 0x12d];
    int population_130;                // +0x130
    unsigned char population_set_134;
    unsigned char game_speed_135;
    unsigned char game_speed_set_136;
    unsigned char start_age_137;
    unsigned char start_age_set_138;
    unsigned char victory_139;
    unsigned char victory_set_13a;
    char pad_13b[0x13c - 0x13b];
    int victory_value_13c;                // +0x13C
    unsigned char victory_value_set_140;
    unsigned char team_together_141;
    unsigned char team_together_set_142;
    unsigned char lock_teams_143;
    unsigned char lock_teams_set_144;
    unsigned char lock_speed_145;
    unsigned char lock_speed_set_146;
    unsigned char record_set_147;
    unsigned char record_148;
    unsigned char reveal_map_149;
    unsigned char reveal_map_set_14a;
    unsigned char all_techs_14b;
    unsigned char all_techs_set_14c;
    unsigned char cheats_14d;
    unsigned char cheats_set_14e;
    unsigned char my_civ_14f;
    unsigned char my_civ_set_150;
    unsigned char my_color_151;
    unsigned char my_color_set_152;
    unsigned char my_team_153;
    unsigned char my_team_set_154;
    unsigned char field_155;
    unsigned char field_156;
    unsigned char field_157;
};
// Game message passed to TCommunications_Handler::SendGameMessage_4332E0 (0x4FAB10, 0x4FB500).
struct T6258Msg {
    unsigned char field_0;
    unsigned char cmd_1;          // +0x01 command (0x35 = set colour)
    char pad_2[6];
    int value_8;                  // +0x08
    int field_c;
};
// Deleting-destructor view of the +0xD18 table (vtable slot +0x04).
class T6258Deletable {
public:
    virtual void s0();
    virtual void Destroy_4(int flags);
};

class TShape;   // ui/T51E7F0Entry.hpp (the 0x51F8B0 cluster)
// vtable 0x6258F8 (was C_vt6258F8)
class TRIBE_Screen_MP_Setup : public TEasy_Panel {
public:
    // panel_ez slots 78..86 (not named yet; 75..77 are declared in
    // ui/C_vt622060.hpp), then this class's 87..92.
    virtual void MakeList_138(); virtual void slot_79(); virtual void slot_80();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85(); virtual void slot_86();
    virtual void RefreshPlayers_4FAB10();             // +0x15C refresh
    virtual void ReadSettings_4FF020();             // +0x160
    virtual void ResetFields_164();                   // +0x164 (0x4F5AB0)
    virtual int LaunchCheck_4F8000(int a);         // +0x168
    virtual int Launch_4F8710();              // +0x16C launch (0x4F8000 returns its result)
    virtual void UpdateControls_4FE3B0(int a1);       // +0x170

#include "ui/mp_setup_fields.inc"

    void StopCountdown_4F6B70(int a);
    void Countdown_4F6BE0(int code);
    int Notify_4F6C50(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void ResetSettings_4FDEA0();
    void StoreSettings_4FED00();
    int Cancel_4F9170(int a);          // returns nonzero when it handled the request
    void RandomColors_4F8D70();              // random colour slots for the humans
    void ShowIP_4F8EE0();              // "IPDialog": list our host addresses
    void AddChat_4F9480(char* text, int colour);
    void ShowCountdown_4F9520(int a);
    int UserCommand_4F9AE0(unsigned msg, int arg);   // slot 25 (+0x64) user/comm commands
    void AddChatName_4FB4D0(int a);
    void AskKick_4FC310(int player);
    void SyncColor_4FA930(int index, int flag);
    void SyncTeam_4FA9E0(int index, int flag);
    void SyncCiv_4FAA80(int index, int flag);
    void UpdateSummary_4FB500();
    void CancelMessage_4FC370(int a);
    void SetTabRing_4FC3B0();              // set the tab ring
    void CopyPlayerSetup_4FC490();              // copy the player setup into the game object
    void FillColorButtons_4FC680();              // fill the per-player colour buttons
    void CreateOptionRows_4FC7D0();              // create the option labels/drop-downs
    void FillOptions_4FD4A0();              // fill the drop-downs from the game settings
    void UpdateResetButton_4FE070();
    TRIBE_Screen_MP_Setup* D_4F5A90(int flags);   // 0x4F5A90 scalar deleting dtor
};
