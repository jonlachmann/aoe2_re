// C_scr_sed — the "Scenario Editor Screen" (vtable 0x626338, 87 slots,
// panel_ez-derived; dtor 0x5061F0, ctor body 0x506290). Its non-virtual
// helpers run 0x505xxx..0x519xxx (callers pass the screen as ecx). Fields
// are added at their offsets as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"
#include "app/C_vt61DF78.hpp"     // T41F840Player
#include "ui/C_vt6258F8.hpp"       // C_vt622744 drop-down list
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_cluster_4A6040.hpp"
#include "ui/C_cluster_4BD5A0.hpp"

// 0x66-byte name/id record of the +0xAD8 table (0x5152D0).
struct TSedRec { char name[100]; short id_64; };

class TSedTrig;
class C_scr_sed : public C_vt622060 {
public:
    char pad_484_2[0xC];
    void *f_490;  // +0x490
    char pad_494_2[0x4];
    int f_498;  // +0x498
    char pad_49C[0x348];
    int f_7e4;  // +0x7E4 aka field_7e4
    void* field_7e8;              // +0x7E8 (zeroed by 0x50DCA0)
    struct TSedObj* pick_unit1_7ec;    // +0x7EC first picked unit
    struct TSedObj* pick_unit2_7f0;    // +0x7F0 second picked unit
    char pad_7F4[0x10];
    int f_804;  // +0x804 aka field_804
    int f_808;  // +0x808 aka field_808
    struct TSedObj* trig_source_80c;    // +0x80C trigger source unit
    int trig_source_id_810;                // +0x810 its id
    struct TSedObj* trig_target_814;    // +0x814 trigger target unit
    int trig_target_id_818;                // +0x818 its id
    int pick_area_81c, pick_area_820, pick_area_824, pick_area_828; // +0x81C picked area
    int pick_x_82c, pick_y_830;     // +0x82C picked point
    int pick_count_834;                // +0x834 picked unit count
    int pick_ids_838[25];            // +0x838 picked unit ids
    TSedRec* unit_recs_89c;           // +0x89C unit drop-down records
    short unit_rec_count_8a0;              // +0x8A0 their count
    short pad_8a2;
    int trig_sel_8a4;                // +0x8A4 trigger list selection
    int cond_sel_8a8;                // +0x8A8 condition/effect list selection
    int effect_val_8ac;                // +0x8AC effect drop-down value
    int cond_val_8b0;                // +0x8B0 condition drop-down value
    int field_8b4, field_8b8, field_8bc, field_8c0;   // +0x8B4 row colours (flagged)
    int field_8c4, field_8c8, field_8cc, field_8d0;   // +0x8C4 row colours (normal)
    int pick_mode_8d4;                // +0x8D4 map pick mode
    int tab_8d8;                // +0x8D8 current tab (1..10)
    int gen_mode_8dc;                // +0x8DC map generation mode
    int field_8e0;                // +0x8E0
    int brush_size_8e4;                // +0x8E4 brush size button (1..5)
    int list_mode_8e8;                // +0x8E8 list mode
    int unit_list_kind_8ec;                // +0x8EC unit list kind
    int rec_filter_8f0;                // +0x8F0 record filter mode
    int field_8f4;                // +0x8F4
    short player_sel_8f8;              // +0x8F8 player selection
    short edit_player_8fa;              // +0x8FA player being edited
    int field_8fc;                // +0x8FC
    unsigned char unsaved_900;      // +0x900 unsaved changes
    unsigned char mark_unsaved_901;      // +0x901 mark edits as unsaved
    char pad_902[0x904 - 0x902];
    void* field_904;              // +0x904 (zeroed by 0x50DCA0)
    C_vt621F6C* field_908;        // +0x908
    C_vt621F6C* field_90c;        // +0x90C
    C_vt621F6C* help_text_910;        // +0x910 help text
    C_vt621F6C* ctl_parent_914;        // +0x914 parent panel of the editor controls
    C_pnl_btn* field_918[10];     // +0x918 buttons
    C_pnl_btn* field_940;         // +0x940 button
    C_pnl_btn* field_944;         // +0x944 button
    C_pnl_btn* field_948[3];      // +0x948 toggle buttons
    C_vt621F6C* field_954;        // +0x954 label
    C_vt621F6C* field_958;        // +0x958 label
    C_vt621F6C* field_95c;        // +0x95C label
    C_vt621F6C* field_960;        // +0x960 label
    C_vt621F6C* field_964;        // +0x964 label
    C_vt622744* field_968;        // +0x968 drop-down
    C_vt621F6C* field_96c;        // +0x96C label
    C_vt622744* field_970;        // +0x970 drop-down
    C_vt621F6C* field_974;        // +0x974 label
    C_vt622744* field_978;        // +0x978 drop-down
    C_vt621F6C* field_97c;        // +0x97C label
    C_vt621F6C* field_980;        // +0x980 edit box
    C_vt621F6C* field_984;        // +0x984 label
    C_vt621F6C* field_988;        // +0x988 text
    C_pnl_btn* field_98c;         // +0x98C button
    C_vt621F6C* field_990;        // +0x990 label
    C_vt621F6C* field_994;        // +0x994 label
    C_pnl_btn* field_998[5];      // +0x998 toggle buttons
    C_vt621F6C* field_9ac;        // +0x9AC label
    C_vt621F6C* field_9b0;        // +0x9B0 label
    C_vt621F6C* field_9b4;        // +0x9B4 label
    C_vt621F6C* field_9b8;        // +0x9B8 label
    C_vt621F6C* field_9bc;        // +0x9BC label
    C_vt621F6C* field_9c0;        // +0x9C0 label
    C_pnl_btn* field_9c4[5];      // +0x9C4 toggle buttons
    C_vt621F6C* field_9d8;        // +0x9D8 label
    C_vt621F6C* field_9dc;        // +0x9DC label
    C_vt621F6C* field_9e0;        // +0x9E0 label
    C_vt621F6C* field_9e4;        // +0x9E4 label
    C_vt621F6C* field_9e8;        // +0x9E8 label
    C_vt621F6C* field_9ec;        // +0x9EC label
    C_pnl_lst* list_9f0;         // +0x9F0 list
    C_vt621F6C* list_scroll_9f4;        // +0x9F4 list scroll bar
    C_pnl_btn* field_9f8;         // +0x9F8 button
    C_pnl_btn* field_9fc;         // +0x9FC button
    C_pnl_btn* field_a00;         // +0xA00 button
    C_pnl_btn* field_a04;         // +0xA04 button
    C_pnl_btn* field_a08;         // +0xA08 button
    C_vt621F6C* field_a0c;        // +0xA0C label
    C_pnl_btn* field_a10;         // +0xA10 button
    C_vt622744* field_a14;        // +0xA14 drop-down
    C_vt621F6C* field_a18;        // +0xA18 label
    C_vt621F6C* field_a1c;        // +0xA1C label
    C_vt622744* field_a20;        // +0xA20 drop-down
    C_vt621F6C* field_a24;        // +0xA24 label
    C_vt622744* field_a28;        // +0xA28 drop-down
    C_vt622744* field_a2c;        // +0xA2C drop-down
    C_vt622744* field_a30;        // +0xA30 drop-down
    char pad_a34[0xa38 - 0xa34];
    C_vt621F6C* field_a38[4];     // +0xA38 label
    char pad_a48[0xa54 - 0xa48];
    C_vt621F6C* field_a54[4];     // +0xA54 edit box
    C_vt621F6C* field_a64[3];     // +0xA64 (not used yet)
    C_vt621F6C* field_a70;        // +0xA70 label
    C_vt621F6C* field_a74;        // +0xA74 edit box
    C_vt621F6C* field_a78[2];     // +0xA78 label
    C_vt621F6C* field_a80;        // +0xA80 label
    C_vt621F6C* field_a84[2];     // +0xA84 drop-down
    C_vt621F6C* field_a8c;        // +0xA8C drop-down
    C_vt621F6C* field_a90;        // +0xA90 label
    C_vt621F6C* field_a94;        // +0xA94 label
    C_vt621F6C* field_a98;        // +0xA98 edit box
    C_vt622744* field_a9c;        // +0xA9C drop-down
    C_vt621F6C* field_aa0;        // +0xAA0 label
    C_vt622744* field_aa4;        // +0xAA4 drop-down
    C_pnl_btn* field_aa8[5];      // +0xAA8 toggle buttons
    C_vt621F6C* field_abc;        // +0xABC label
    C_vt621F6C* field_ac0;        // +0xAC0 label
    C_vt621F6C* field_ac4;        // +0xAC4 label
    C_vt621F6C* field_ac8;        // +0xAC8 label
    C_vt621F6C* field_acc;        // +0xACC label
    C_pnl_lst* field_ad0;         // +0xAD0 list
    C_vt621F6C* field_ad4;        // +0xAD4 list scroll bar
    TSedRec* rec_table_ad8;           // +0xAD8 record table
    C_vt621F6C* field_adc;        // +0xADC label
    C_pnl_lst* field_ae0;         // +0xAE0 list
    C_vt621F6C* field_ae4;        // +0xAE4 button
    C_vt621F6C* field_ae8;        // +0xAE8 label
    C_vt621F6C* field_aec;        // +0xAEC list scroll bar
    C_pnl_btn* field_af0[9];      // +0xAF0 button
    C_pnl_btn* field_b14[4];      // +0xB14 toggle buttons
    struct TSed515120* field_b24; // +0xB24
    T51E7F0Entry* unit_btn_shape_b28;      // +0xB28 "btnunit.shp"
    T51E7F0Entry* bld_icons_b2c[5];   // +0xB2C "ico_bld%d.shp" ([0] = [1])
    class T523A40Panel* unit_panel_b40;// +0xB40 0x970-byte panel (ctor 0x523A40)
    short rec_count_b44;              // +0xB44 record count
    char pad_b46[0xb48 - 0xb46];
    C_pnl_btn* field_b48;         // +0xB48 check button
    C_pnl_btn* field_b4c;         // +0xB4C check button
    C_pnl_btn* field_b50;         // +0xB50 check button
    C_pnl_btn* field_b54[2];      // +0xB54 toggle buttons
    C_vt621F6C* field_b5c;        // +0xB5C label
    C_vt621F6C* field_b60;        // +0xB60 label
    C_vt621F6C* field_b64;        // +0xB64 label
    C_vt621F6C* field_b68;        // +0xB68 label
    C_vt621F6C* field_b6c;        // +0xB6C label
    C_vt621F6C* field_b70;        // +0xB70 label
    C_vt621F6C* field_b74;        // +0xB74 label
    C_vt621F6C* field_b78;        // +0xB78 label
    C_vt621F6C* field_b7c;        // +0xB7C label
    C_vt621F6C* field_b80;        // +0xB80 edit box
    C_vt621F6C* field_b84;        // +0xB84 edit box
    C_vt621F6C* field_b88;        // +0xB88 label
    C_vt621F6C* field_b8c;        // +0xB8C label
    C_vt621F6C* field_b90;        // +0xB90 label
    C_vt621F6C* field_b94;        // +0xB94 label
    C_vt621F6C* field_b98;        // +0xB98 label
    C_pnl_btn* field_b9c[5];      // +0xB9C toggle buttons
    C_vt621F6C* field_bb0;        // +0xBB0 label
    C_vt622744* field_bb4;        // +0xBB4 drop-down
    C_vt621F6C* field_bb8;        // +0xBB8 label
    C_vt622744* field_bbc;        // +0xBBC drop-down
    C_vt621F6C* field_bc0;        // +0xBC0 edit box
    C_pnl_btn* field_bc4[5];      // +0xBC4 toggle buttons
    C_vt621F6C* field_bd8[5];     // +0xBD8 labels (laid out in a loop by 0x511830)
    C_vt621F6C* field_bec;        // +0xBEC label
    C_vt621F6C* field_bf0;        // +0xBF0 edit box
    int field_bf4;                // +0xBF4
    C_vt621F6C* field_bf8[3];     // +0xBF8 labels (laid out in a loop by 0x511830)
    C_vt621F6C* field_c04;        // +0xC04 label
    C_vt622744* field_c08[4];     // +0xC08 drop-downs
    C_vt621F6C* field_c18;        // +0xC18 label
    C_pnl_btn* field_c1c;         // +0xC1C check button
    C_vt622744* field_c20;        // +0xC20 drop-down
    C_vt621F6C* field_c24;        // +0xC24 label
    C_vt622744* field_c28;        // +0xC28 drop-down
    C_pnl_btn* field_c2c[3];      // +0xC2C toggle buttons
    C_vt621F6C* field_c38[3];     // +0xC38 labels
    C_vt621F6C* field_c44;        // +0xC44 text
    C_vt621F6C* field_c48;        // +0xC48 label
    C_vt621F6C* field_c4c;        // +0xC4C label
    C_cluster_4BD5A0* field_c50;  // +0xC50 list
    C_vt621F6C* field_c54;        // +0xC54 list scroll bar
    C_pnl_lst* field_c58;         // +0xC58 list
    C_vt621F6C* field_c5c;        // +0xC5C list scroll bar
    C_pnl_btn* field_c60;         // +0xC60 button
    C_pnl_btn* field_c64;         // +0xC64 button
    C_pnl_btn* field_c68;         // +0xC68 button
    C_pnl_btn* field_c6c;         // +0xC6C button
    C_pnl_btn* field_c70;         // +0xC70 button
    C_pnl_btn* field_c74;         // +0xC74 button
    char pad_c78[0xc98 - 0xc78];
    C_vt621F6C* field_c98[8];     // +0xC98 texts
    C_vt622744* field_cb8;        // +0xCB8 drop-down
    C_vt621F6C* field_cbc;        // +0xCBC label
    C_vt621F6C* field_cc0;        // +0xCC0 label
    C_vt621F6C* field_cc4;        // +0xCC4 label
    C_vt621F6C* field_cc8;        // +0xCC8 label
    C_pnl_btn* field_ccc[8][3];   // +0xCCC [8][3] toggle button rows
    C_pnl_btn* field_d2c[8];      // +0xD2C check buttons
    C_pnl_lst* field_d4c;         // +0xD4C list
    C_vt621F6C* field_d50;        // +0xD50 list scroll bar
    C_vt621F6C* field_d54;        // +0xD54 label
    C_pnl_btn* field_d58;         // +0xD58 button
    C_pnl_btn* field_d5c;         // +0xD5C button
    C_pnl_btn* field_d60;         // +0xD60 button
    C_pnl_btn* field_d64;         // +0xD64 arrow button
    C_pnl_btn* field_d68;         // +0xD68 arrow button
    C_pnl_lst* field_d6c;         // +0xD6C list
    C_vt621F6C* field_d70;        // +0xD70 list scroll bar
    C_vt621F6C* field_d74;        // +0xD74 label
    C_pnl_btn* field_d78;         // +0xD78 arrow button
    C_pnl_btn* field_d7c;         // +0xD7C arrow button
    C_pnl_btn* field_d80;         // +0xD80 button
    C_pnl_btn* field_d84;         // +0xD84 button
    C_pnl_btn* field_d88;         // +0xD88 button
    C_vt621F6C* field_d8c;        // +0xD8C label
    C_vt622744* field_d90;        // +0xD90 drop-down
    C_vt621F6C* field_d94;        // +0xD94 label
    C_vt621F6C* field_d98;        // +0xD98 edit box
    C_vt621F6C* field_d9c;        // +0xD9C label
    C_vt621F6C* field_da0;        // +0xDA0 edit box
    C_vt621F6C* field_da4;        // +0xDA4 label
    C_vt621F6C* field_da8;        // +0xDA8 edit box
    C_vt621F6C* field_dac;        // +0xDAC label
    C_pnl_btn* field_db0[2];      // +0xDB0 toggle buttons
    C_vt621F6C* field_db8;        // +0xDB8 label
    C_pnl_btn* field_dbc[2];      // +0xDBC toggle buttons
    C_vt621F6C* field_dc4;        // +0xDC4 edit box
    C_vt621F6C* field_dc8;        // +0xDC8 label
    C_vt621F6C* field_dcc;        // +0xDCC label
    C_pnl_btn* field_dd0[2];      // +0xDD0 toggle buttons
    C_vt621F6C* field_dd8;        // +0xDD8 label
    C_vt622744* field_ddc;        // +0xDDC drop-down
    C_vt621F6C* field_de0;        // +0xDE0 label
    C_vt622744* field_de4;        // +0xDE4 drop-down
    C_vt621F6C* field_de8;        // +0xDE8 label
    C_vt621F6C* field_dec;        // +0xDEC edit box
    C_pnl_btn* field_df0;         // +0xDF0 button
    C_pnl_btn* field_df4;         // +0xDF4 button
    C_pnl_btn* field_df8;         // +0xDF8 button
    C_pnl_btn* field_dfc;         // +0xDFC button
    C_pnl_btn* field_e00;         // +0xE00 button
    C_pnl_btn* field_e04;         // +0xE04 button
    C_pnl_btn* field_e08;         // +0xE08 button
    C_pnl_btn* field_e0c;         // +0xE0C button
    C_pnl_btn* field_e10;         // +0xE10 button
    C_pnl_btn* field_e14;         // +0xE14 button
    C_vt621F6C* field_e18;        // +0xE18 label
    C_vt622744* field_e1c;        // +0xE1C drop-down
    C_vt621F6C* field_e20;        // +0xE20 label
    C_vt622744* field_e24;        // +0xE24 drop-down
    C_vt621F6C* field_e28;        // +0xE28 label
    C_vt621F6C* field_e2c;        // +0xE2C edit box
    C_vt621F6C* field_e30;        // +0xE30 label
    C_vt621F6C* field_e34;        // +0xE34 edit box
    C_vt621F6C* field_e38;        // +0xE38 label
    C_vt622744* field_e3c;        // +0xE3C drop-down
    C_vt621F6C* field_e40;        // +0xE40 label
    C_vt622744* field_e44;        // +0xE44 drop-down
    C_vt621F6C* field_e48;        // +0xE48 label
    C_vt622744* field_e4c;        // +0xE4C drop-down
    C_vt621F6C* field_e50;        // +0xE50 label
    C_vt622744* field_e54;        // +0xE54 drop-down
    C_vt621F6C* field_e58;        // +0xE58 label
    C_vt622744* field_e5c;        // +0xE5C drop-down
    C_vt621F6C* field_e60;        // +0xE60 label
    C_vt622744* field_e64;        // +0xE64 drop-down
    C_vt622744* field_e68;        // +0xE68 drop-down
    C_vt621F6C* field_e6c;        // +0xE6C label
    C_vt621F6C* field_e70;        // +0xE70 edit box
    C_vt621F6C* field_e74;        // +0xE74 label
    C_vt621F6C* field_e78;        // +0xE78 edit box
    C_vt621F6C* field_e7c;        // +0xE7C label
    C_vt621F6C* field_e80;        // +0xE80 edit box
    C_vt621F6C* field_e84;        // +0xE84 label
    C_vt622744* field_e88;        // +0xE88 drop-down
    C_vt621F6C* field_e8c;        // +0xE8C label
    C_vt622744* field_e90;        // +0xE90 drop-down
    C_vt621F6C* field_e94;        // +0xE94 label
    C_vt622744* field_e98;        // +0xE98 drop-down
    C_vt621F6C* field_e9c;        // +0xE9C label
    C_vt622744* field_ea0;        // +0xEA0 drop-down
    C_vt621F6C* field_ea4;        // +0xEA4 label
    C_vt622744* field_ea8;        // +0xEA8 drop-down
    C_vt621F6C* field_eac;        // +0xEAC label
    C_vt622744* field_eb0;        // +0xEB0 drop-down
    struct T514World* field_eb4;  // +0xEB4
    unsigned field_eb8;           // +0xEB8 +0x908 redraw interval
    unsigned field_ebc;           // +0xEBC
    unsigned field_ec0;           // +0xEC0 +0x90C redraw interval
    unsigned field_ec4;           // +0xEC4 last +0x90C redraw

    void YesNoCancelId_4A6040(int str, const char* name, int w, int h); // panel_ez popup
    int FillFiles_5135E0(C_vt622744* list, const char* dir,
                         const char* ext, char none1,
                         char none2, char keepExt);
    int M_513700(int unused);
    void M_513790();
    int Setup_513A90(int load, int unused, int mode, int w, int h, int progress);
    void PlayersTab_5099A0(short player, char save, char load); // 0x5099A0 switch the players tab
    void Open_513DB0();
    void Quit_513E50();
    char* TestScenario_5142F0();             // 0x5142F0 scenario to test (0 = none)
    void SetVisible_514450(int on);
    int SetCiv_5145C0(int player, int civ);
    int SetAge_514730(int player, int age);
    int Fill_514FE0(int kind, int player);
    void M_515120();
    void Hide_515210();
    void Show_515270();
    int M_5152D0();
    int M_5154F0(class TSedPlayer* p, int mode);
    void M_515F00();
    void FillList_515F40(int mode);
    void M_506270(char* dst, int id, int len);              // 0x506270
    // Control factories (0x506290..0x507100, 0x513970/0x513A00): create one
    // control on `parent` into *out through the panel_ez creators; 0 on failure.
    int MakeButton_506290(C_vt621F6C* parent, void* out, int text, int a4);  // button
    int M_5062E0(C_vt621F6C* parent, void* out, const char* text, int a4, int a5, int a6);
    int MakeLabel_5063B0(C_vt621F6C* parent, void* out, int text);          // label
    int MakeText_506400(C_vt621F6C* parent, void* out, const char* text);  // text
    int M_506450(C_vt621F6C* parent, void* out, const char* text, int max,
                 int a5, int a6, int a7);                             // edit box
    int MakeDropDown_5064B0(C_vt621F6C* parent, void* out);                    // drop-down
    int MakeList_507100(C_vt621F6C* parent, void* out, void* scroll);      // list
    void M_50A190(int a1, int on);
    int Resize_50A1C0(int w, int h);                                 // slot +0x50
    int Tick_50A1F0();                                               // slot +0x4C
    int Mouse_50A2A0(int x, int y, int a3, int a4);
    int Key_50A3E0(unsigned key, int a5, int alt, int ctrl, int shift); // slot +0x58
    int ExportStrings_51A2E0();               // 0x51A2E0 export the scenario string table
    int DumpTriggers_519B40();               // 0x519B40 debug dump of the trigger texts
    void Layout_511830();         // 0x511830 lay out the controls
    int Notify_50A8A0(C_vt621F6C* who, int code, int id1, int id2); // vtable +0xC4 (slot_49) override
    // Tab/button handlers called by Notify_50A8A0 (bodies not reconstructed).
    void M_408650(int type);      // 0x408650 (empty, folded)
    void BusyOn_4A61E0();
    void M_506210();
    void M_507F10(int tab);
    void M_509000();
    void M_509060(int mode, int show);
    void M_5091B0(int mode, int show);
    void M_509320(int i);
    void M_5093F0(int i, int a);
    void M_509930(short v);
    void M_509970(int v);
    void M_509F50(short player, int v);
    void M_509F70(int v);
    void M_50A060(short sel);
    int M_50D640();
    void Draw_50D4C0();                                              // scr_sed::draw (slot +0x30)
    void M_50DB40(int player);
    void M_50DC00(int sel);
    void Zero_50DCA0();           // 0x50DCA0 zero the control pointers (ctor)
    void M_513EE0(int close, int mode);
    void SaveAs_514140(int mode);
    char* SaveDefault_5142F0();
    int FillUnitLists_514980(int kind, int player); // 0x514980 fill the units-tab lists
    int M_516DB0(int a, int b, int c);
    int M_516E20(int a, int b, int c);
    void M_516920();
    void M_516EA0(TSedTrig* e);
    void M_517440(TSedTrig* e);
    char* Name_514260();
    void M_5142D0();
    void M_5193A0(int none);
    void M_519420(int none);
    int M_518110();
    int M_518730(int t, int sel);
    int M_518850(int t);
    int M_5181C0(int t, int kind, int v);
    int M_519230(int t, int sel);
    int ReadCondition_518950(TSedTrig* c);      // 0x518950 condition controls -> condition
    int ReadEffect_518C20(TSedTrig* e);      // 0x518C20 effect controls -> effect
    void M_519380();
    int M_5194A0();
    int M_5195E0();
    int M_519720();
    int M_5197D0();
    void M_50D610();
    void New_50D6D0();
    void SaveVictory_50D710();     // 0x50D710 victory tab into the scenario
    void LoadVictory_50D960();     // 0x50D960 victory tab from the scenario
    unsigned char Modified_514400();
    void M_5168E0();
    int M_519890();
    int Mode_5199A0(int id);
    int DumpTriggers_51A120();     // 0x51A120 write trigger_info.txt       // 0x5199A0 record-filter mode of a master type
    void Setup_50E2C0();                                             // 0x50E2C0 build controls
    int MakeCheckButton_513970(C_vt621F6C* parent, void* out);                    // check button
    int MakeToggleButton_513A00(C_vt621F6C* parent, void* out);                    // toggle button
    int M_515780(TSedRec* recs, int n, T41F840Player* p, int mode); // 0x515780
    int M_516220(int player);
    int M_5162E0(int sel);
    void M_516540(int sel);
    int ShowTrigger_516600(int t);        // 0x516600 show trigger t
    void M_5168A0();
    C_scr_sed* D_5061F0(int flags);   // 0x5061F0 scalar deleting dtor
};
