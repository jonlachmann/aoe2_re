// TRIBE_Screen_Sed — the "Scenario Editor Screen" (vtable 0x626338, 87 slots,
// panel_ez-derived; dtor 0x5061F0, ctor body 0x506290). Its non-virtual
// helpers run 0x505xxx..0x519xxx (callers pass the screen as ecx). Fields
// are added at their offsets as bodies match.
#pragma once
#include "ptrint.h"
#include "ui/C_vt622060.hpp"
#include "app/C_vt61DF78.hpp"     // T41F840Player
#include "ui/C_vt6258F8.hpp"       // TDropDownPanel drop-down list
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_cluster_4A6040.hpp"
#include "ui/C_cluster_4BD5A0.hpp"

// 0x66-byte name/id record of the +0xAD8 table (0x5152D0).
struct TSedRec { char name[100]; short id_64; };

class TSedTrig;
// vtable 0x626338 (was C_scr_sed)
class TRIBE_Screen_Sed : public TEasy_Panel {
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
    int mode_8e0;                // +0x8E0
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
    TPanel* panel_908;        // +0x908
    TPanel* panel_90c;        // +0x90C
    TPanel* help_text_910;        // +0x910 help text
    TPanel* ctl_parent_914;        // +0x914 parent panel of the editor controls
    TButtonPanel* buttons_918[10];     // +0x918 buttons
    TButtonPanel* button_940;         // +0x940 button
    TButtonPanel* button_944;         // +0x944 button
    TButtonPanel* field_948[3];      // +0x948 toggle buttons
    TPanel* panel_954;        // +0x954 label
    TPanel* panel_958;        // +0x958 label
    TPanel* panel_95c;        // +0x95C label
    TPanel* panel_960;        // +0x960 label
    TPanel* panel_964;        // +0x964 label
    TDropDownPanel* drop_down_panel_968;        // +0x968 drop-down
    TPanel* panel_96c;        // +0x96C label
    TDropDownPanel* drop_down_panel_970;        // +0x970 drop-down
    TPanel* panel_974;        // +0x974 label
    TDropDownPanel* drop_down_panel_978;        // +0x978 drop-down
    TPanel* panel_97c;        // +0x97C label
    TPanel* panel_980;        // +0x980 edit box
    TPanel* panel_984;        // +0x984 label
    TPanel* panel_988;        // +0x988 text
    TButtonPanel* button_98c;         // +0x98C button
    TPanel* panel_990;        // +0x990 label
    TPanel* panel_994;        // +0x994 label
    TButtonPanel* field_998[5];      // +0x998 toggle buttons
    TPanel* panel_9ac;        // +0x9AC label
    TPanel* panel_9b0;        // +0x9B0 label
    TPanel* panel_9b4;        // +0x9B4 label
    TPanel* panel_9b8;        // +0x9B8 label
    TPanel* panel_9bc;        // +0x9BC label
    TPanel* panel_9c0;        // +0x9C0 label
    TButtonPanel* field_9c4[5];      // +0x9C4 toggle buttons
    TPanel* panel_9d8;        // +0x9D8 label
    TPanel* panel_9dc;        // +0x9DC label
    TPanel* panel_9e0;        // +0x9E0 label
    TPanel* panel_9e4;        // +0x9E4 label
    TPanel* panel_9e8;        // +0x9E8 label
    TPanel* panel_9ec;        // +0x9EC label
    TListPanel* list_9f0;         // +0x9F0 list
    TPanel* list_scroll_9f4;        // +0x9F4 list scroll bar
    TButtonPanel* button_9f8;         // +0x9F8 button
    TButtonPanel* button_9fc;         // +0x9FC button
    TButtonPanel* button_a00;         // +0xA00 button
    TButtonPanel* button_a04;         // +0xA04 button
    TButtonPanel* button_a08;         // +0xA08 button
    TPanel* text_a0c;        // +0xA0C label
    TButtonPanel* button_a10;         // +0xA10 button
    TDropDownPanel* drop_down_panel_a14;        // +0xA14 drop-down
    TPanel* panel_a18;        // +0xA18 label
    TPanel* panel_a1c;        // +0xA1C label
    TDropDownPanel* drop_down_panel_a20;        // +0xA20 drop-down
    TPanel* panel_a24;        // +0xA24 label
    TDropDownPanel* drop_down_panel_a28;        // +0xA28 drop-down
    TDropDownPanel* drop_down_panel_a2c;        // +0xA2C drop-down
    TDropDownPanel* drop_down_panel_a30;        // +0xA30 drop-down
    char pad_a34[0xa38 - 0xa34];
    TPanel* label_a38[4];     // +0xA38 label
    char pad_a48[0xa54 - 0xa48];
    TPanel* edit_a54[4];     // +0xA54 edit box
    TPanel* field_a64[3];     // +0xA64 (not used yet)
    TPanel* panel_a70;        // +0xA70 label
    TPanel* panel_a74;        // +0xA74 edit box
    TPanel* label_a78[2];     // +0xA78 label
    TPanel* panel_a80;        // +0xA80 label
    TPanel* drop_down_panel_a84[2];     // +0xA84 drop-down
    TPanel* drop_down_panel_a8c;        // +0xA8C drop-down
    TPanel* panel_a90;        // +0xA90 label
    TPanel* panel_a94;        // +0xA94 label
    TPanel* panel_a98;        // +0xA98 edit box
    TDropDownPanel* drop_down_panel_a9c;        // +0xA9C drop-down
    TPanel* panel_aa0;        // +0xAA0 label
    TDropDownPanel* drop_down_panel_aa4;        // +0xAA4 drop-down
    TButtonPanel* field_aa8[5];      // +0xAA8 toggle buttons
    TPanel* panel_abc;        // +0xABC label
    TPanel* panel_ac0;        // +0xAC0 label
    TPanel* panel_ac4;        // +0xAC4 label
    TPanel* panel_ac8;        // +0xAC8 label
    TPanel* panel_acc;        // +0xACC label
    TListPanel* list_ad0;         // +0xAD0 list
    TPanel* panel_ad4;        // +0xAD4 list scroll bar
    TSedRec* rec_table_ad8;           // +0xAD8 record table
    TPanel* panel_adc;        // +0xADC label
    TListPanel* list_ae0;         // +0xAE0 list
    TPanel* panel_ae4;        // +0xAE4 button
    TPanel* panel_ae8;        // +0xAE8 label
    TPanel* panel_aec;        // +0xAEC list scroll bar
    TButtonPanel* button_af0[9];      // +0xAF0 button
    TButtonPanel* field_b14[4];      // +0xB14 toggle buttons
    struct TSed515120* field_b24; // +0xB24
    TShape* unit_btn_shape_b28;      // +0xB28 "btnunit.shp"
    TShape* bld_icons_b2c[5];   // +0xB2C "ico_bld%d.shp" ([0] = [1])
    class T523A40Panel* unit_panel_b40;// +0xB40 0x970-byte panel (ctor 0x523A40)
    short rec_count_b44;              // +0xB44 record count
    char pad_b46[0xb48 - 0xb46];
    TButtonPanel* button_b48;         // +0xB48 check button
    TButtonPanel* button_b4c;         // +0xB4C check button
    TButtonPanel* button_b50;         // +0xB50 check button
    TButtonPanel* field_b54[2];      // +0xB54 toggle buttons
    TPanel* panel_b5c;        // +0xB5C label
    TPanel* panel_b60;        // +0xB60 label
    TPanel* panel_b64;        // +0xB64 label
    TPanel* panel_b68;        // +0xB68 label
    TPanel* panel_b6c;        // +0xB6C label
    TPanel* panel_b70;        // +0xB70 label
    TPanel* panel_b74;        // +0xB74 label
    TPanel* panel_b78;        // +0xB78 label
    TPanel* panel_b7c;        // +0xB7C label
    TPanel* panel_b80;        // +0xB80 edit box
    TPanel* panel_b84;        // +0xB84 edit box
    TPanel* panel_b88;        // +0xB88 label
    TPanel* panel_b8c;        // +0xB8C label
    TPanel* panel_b90;        // +0xB90 label
    TPanel* panel_b94;        // +0xB94 label
    TPanel* panel_b98;        // +0xB98 label
    TButtonPanel* field_b9c[5];      // +0xB9C toggle buttons
    TPanel* panel_bb0;        // +0xBB0 label
    TDropDownPanel* drop_down_panel_bb4;        // +0xBB4 drop-down
    TPanel* panel_bb8;        // +0xBB8 label
    TDropDownPanel* drop_down_panel_bbc;        // +0xBBC drop-down
    TPanel* panel_bc0;        // +0xBC0 edit box
    TButtonPanel* field_bc4[5];      // +0xBC4 toggle buttons
    TPanel* labels_bd8[5];     // +0xBD8 labels (laid out in a loop by 0x511830)
    TPanel* panel_bec;        // +0xBEC label
    TPanel* panel_bf0;        // +0xBF0 edit box
    int field_bf4;                // +0xBF4
    TPanel* labels_bf8[3];     // +0xBF8 labels (laid out in a loop by 0x511830)
    TPanel* panel_c04;        // +0xC04 label
    TDropDownPanel* drop_downs_c08[4];     // +0xC08 drop-downs
    TPanel* panel_c18;        // +0xC18 label
    TButtonPanel* button_c1c;         // +0xC1C check button
    TDropDownPanel* drop_down_panel_c20;        // +0xC20 drop-down
    TPanel* panel_c24;        // +0xC24 label
    TDropDownPanel* drop_down_panel_c28;        // +0xC28 drop-down
    TButtonPanel* field_c2c[3];      // +0xC2C toggle buttons
    TPanel* labels_c38[3];     // +0xC38 labels
    TPanel* panel_c44;        // +0xC44 text
    TPanel* panel_c48;        // +0xC48 label
    TPanel* panel_c4c;        // +0xC4C label
    C_cluster_4BD5A0* panel_c50;  // +0xC50 list
    TPanel* panel_c54;        // +0xC54 list scroll bar
    TListPanel* list_c58;         // +0xC58 list
    TPanel* panel_c5c;        // +0xC5C list scroll bar
    TButtonPanel* button_c60;         // +0xC60 button
    TButtonPanel* button_c64;         // +0xC64 button
    TButtonPanel* button_c68;         // +0xC68 button
    TButtonPanel* button_c6c;         // +0xC6C button
    TButtonPanel* button_c70;         // +0xC70 button
    TButtonPanel* button_c74;         // +0xC74 button
    char pad_c78[0xc98 - 0xc78];
    TPanel* texts_c98[8];     // +0xC98 texts
    TDropDownPanel* drop_down_panel_cb8;        // +0xCB8 drop-down
    TPanel* panel_cbc;        // +0xCBC label
    TPanel* panel_cc0;        // +0xCC0 label
    TPanel* panel_cc4;        // +0xCC4 label
    TPanel* panel_cc8;        // +0xCC8 label
    TButtonPanel* toggle_rows_ccc[8][3];   // +0xCCC [8][3] toggle button rows
    TButtonPanel* check_buttons_d2c[8];      // +0xD2C check buttons
    TListPanel* list_d4c;         // +0xD4C list
    TPanel* panel_d50;        // +0xD50 list scroll bar
    TPanel* panel_d54;        // +0xD54 label
    TButtonPanel* button_d58;         // +0xD58 button
    TButtonPanel* button_d5c;         // +0xD5C button
    TButtonPanel* button_d60;         // +0xD60 button
    TButtonPanel* button_d64;         // +0xD64 arrow button
    TButtonPanel* button_d68;         // +0xD68 arrow button
    TListPanel* list_d6c;         // +0xD6C list
    TPanel* panel_d70;        // +0xD70 list scroll bar
    TPanel* panel_d74;        // +0xD74 label
    TButtonPanel* button_d78;         // +0xD78 arrow button
    TButtonPanel* button_d7c;         // +0xD7C arrow button
    TButtonPanel* button_d80;         // +0xD80 button
    TButtonPanel* button_d84;         // +0xD84 button
    TButtonPanel* button_d88;         // +0xD88 button
    TPanel* panel_d8c;        // +0xD8C label
    TDropDownPanel* drop_down_panel_d90;        // +0xD90 drop-down
    TPanel* panel_d94;        // +0xD94 label
    TPanel* panel_d98;        // +0xD98 edit box
    TPanel* panel_d9c;        // +0xD9C label
    TPanel* panel_da0;        // +0xDA0 edit box
    TPanel* panel_da4;        // +0xDA4 label
    TPanel* panel_da8;        // +0xDA8 edit box
    TPanel* panel_dac;        // +0xDAC label
    TButtonPanel* field_db0[2];      // +0xDB0 toggle buttons
    TPanel* panel_db8;        // +0xDB8 label
    TButtonPanel* field_dbc[2];      // +0xDBC toggle buttons
    TPanel* panel_dc4;        // +0xDC4 edit box
    TPanel* panel_dc8;        // +0xDC8 label
    TPanel* panel_dcc;        // +0xDCC label
    TButtonPanel* field_dd0[2];      // +0xDD0 toggle buttons
    TPanel* panel_dd8;        // +0xDD8 label
    TDropDownPanel* drop_down_panel_ddc;        // +0xDDC drop-down
    TPanel* panel_de0;        // +0xDE0 label
    TDropDownPanel* drop_down_panel_de4;        // +0xDE4 drop-down
    TPanel* panel_de8;        // +0xDE8 label
    TPanel* panel_dec;        // +0xDEC edit box
    TButtonPanel* button_df0;         // +0xDF0 button
    TButtonPanel* button_df4;         // +0xDF4 button
    TButtonPanel* button_df8;         // +0xDF8 button
    TButtonPanel* button_dfc;         // +0xDFC button
    TButtonPanel* button_e00;         // +0xE00 button
    TButtonPanel* button_e04;         // +0xE04 button
    TButtonPanel* button_e08;         // +0xE08 button
    TButtonPanel* button_e0c;         // +0xE0C button
    TButtonPanel* button_e10;         // +0xE10 button
    TButtonPanel* button_e14;         // +0xE14 button
    TPanel* panel_e18;        // +0xE18 label
    TDropDownPanel* drop_down_panel_e1c;        // +0xE1C drop-down
    TPanel* panel_e20;        // +0xE20 label
    TDropDownPanel* drop_down_panel_e24;        // +0xE24 drop-down
    TPanel* panel_e28;        // +0xE28 label
    TPanel* panel_e2c;        // +0xE2C edit box
    TPanel* panel_e30;        // +0xE30 label
    TPanel* panel_e34;        // +0xE34 edit box
    TPanel* panel_e38;        // +0xE38 label
    TDropDownPanel* drop_down_panel_e3c;        // +0xE3C drop-down
    TPanel* panel_e40;        // +0xE40 label
    TDropDownPanel* drop_down_panel_e44;        // +0xE44 drop-down
    TPanel* panel_e48;        // +0xE48 label
    TDropDownPanel* drop_down_panel_e4c;        // +0xE4C drop-down
    TPanel* panel_e50;        // +0xE50 label
    TDropDownPanel* drop_down_panel_e54;        // +0xE54 drop-down
    TPanel* panel_e58;        // +0xE58 label
    TDropDownPanel* drop_down_panel_e5c;        // +0xE5C drop-down
    TPanel* panel_e60;        // +0xE60 label
    TDropDownPanel* drop_down_panel_e64;        // +0xE64 drop-down
    TDropDownPanel* drop_down_panel_e68;        // +0xE68 drop-down
    TPanel* panel_e6c;        // +0xE6C label
    TPanel* panel_e70;        // +0xE70 edit box
    TPanel* panel_e74;        // +0xE74 label
    TPanel* panel_e78;        // +0xE78 edit box
    TPanel* panel_e7c;        // +0xE7C label
    TPanel* panel_e80;        // +0xE80 edit box
    TPanel* panel_e84;        // +0xE84 label
    TDropDownPanel* drop_down_panel_e88;        // +0xE88 drop-down
    TPanel* panel_e8c;        // +0xE8C label
    TDropDownPanel* drop_down_panel_e90;        // +0xE90 drop-down
    TPanel* panel_e94;        // +0xE94 label
    TDropDownPanel* drop_down_panel_e98;        // +0xE98 drop-down
    TPanel* panel_e9c;        // +0xE9C label
    TDropDownPanel* drop_down_panel_ea0;        // +0xEA0 drop-down
    TPanel* panel_ea4;        // +0xEA4 label
    TDropDownPanel* drop_down_panel_ea8;        // +0xEA8 drop-down
    TPanel* panel_eac;        // +0xEAC label
    TDropDownPanel* drop_down_panel_eb0;        // +0xEB0 drop-down
    struct T514World* world_eb4;  // +0xEB4
    unsigned redraw_interval_908_eb8;           // +0xEB8 +0x908 redraw interval
    unsigned field_ebc;           // +0xEBC
    unsigned redraw_interval_90c_ec0;           // +0xEC0 +0x90C redraw interval
    unsigned last_redraw_90c_ec4;           // +0xEC4 last +0x90C redraw

    void YesNoCancelId_4A6040(int str, const char* name, int w, int h); // panel_ez popup
    int FillFiles_5135E0(TDropDownPanel* list, const char* dir,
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
    int MakeButton_506290(TPanel* parent, void* out, int text, int a4);  // button
    int M_5062E0(TPanel* parent, void* out, const char* text, int a4, int a5, int a6);
    int MakeLabel_5063B0(TPanel* parent, void* out, int text);          // label
    int MakeText_506400(TPanel* parent, void* out, const char* text);  // text
    int M_506450(TPanel* parent, void* out, const char* text, int max,
                 int a5, int a6, int a7);                             // edit box
    int MakeDropDown_5064B0(TPanel* parent, void* out);                    // drop-down
    int MakeList_507100(TPanel* parent, void* out, void* scroll);      // list
    void M_50A190(int a1, int on);
    int Resize_50A1C0(int w, int h);                                 // slot +0x50
    int Tick_50A1F0();                                               // slot +0x4C
    int Mouse_50A2A0(int x, int y, int a3, int a4);
    int Key_50A3E0(unsigned key, int a5, int alt, int ctrl, int shift); // slot +0x58
    int ExportStrings_51A2E0();               // 0x51A2E0 export the scenario string table
    int DumpTriggers_519B40();               // 0x519B40 debug dump of the trigger texts
    void Layout_511830();         // 0x511830 lay out the controls
    int Notify_50A8A0(TPanel* who, int code, PTRINT id1, PTRINT id2); // vtable +0xC4 (slot_49) override
    // Tab/button handlers called by Notify_50A8A0 (bodies not reconstructed).
    void M_408650(PTRINT type);      // 0x408650 (empty, folded)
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
    int MakeCheckButton_513970(TPanel* parent, void* out);                    // check button
    int MakeToggleButton_513A00(TPanel* parent, void* out);                    // toggle button
    int M_515780(TSedRec* recs, int n, T41F840Player* p, int mode); // 0x515780
    int M_516220(int player);
    int M_5162E0(int sel);
    void M_516540(int sel);
    int ShowTrigger_516600(int t);        // 0x516600 show trigger t
    void M_5168A0();
    TRIBE_Screen_Sed* D_5061F0(int flags);   // 0x5061F0 scalar deleting dtor
};
