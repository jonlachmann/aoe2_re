// TribeTechHelpScreen — tech-tree help screen (vtable 0x620090, dtor body
// 0x4511A0). Methods 0x44F1D0..0x45A1xx lay out the tech tree: the tech data
// object at +0x80C (C_cluster_5942E0), a list of node-A items (0x60 bytes,
// head/tail +0x81C/+0x820, next +0x5C) and node-B items (0x538 bytes,
// head/tail +0x824/+0x828, next +0x534), the per-column table at +0x7FC
// (count +0x7F8) and the row table at +0x804 (count +0x800).
// Panel base fields (0..0x7F8) are not modelled here.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/C_cluster_5942E0.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/T51E7F0Entry.hpp"

struct TTechNodeB;

// 0x60-byte node built by 0x456540 (one tech/unit box).
struct TTechNodeA {
    int f0;                       // +0x00
    int record_id_4;                       // +0x04 record id
    int f8;                       // +0x08
    int childCount;               // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int f1c;                      // +0x1C
    int has_prereqs_20;                      // +0x20 has prerequisites
    int prereq[5];                // +0x24
    int f38;                      // +0x38
    int f3c;                      // +0x3C
    int f40;                      // +0x40
    int f44;                      // +0x44
    TTechNodeB* child[5];         // +0x48
    TTechNodeA* next;             // +0x5C
};

// 0x538-byte node built by 0x456650: 13 5x5 tables from +0x18.
struct TTechNodeB {
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int t18[5][5];                // +0x18
    int t7c[5][5];                // +0x7C
    int te0[5][5];                // +0xE0
    int t144[5][5];               // +0x144
    int t1a8[5][5];               // +0x1A8
    int t20c[5][5];               // +0x20C
    int t270[5][5];               // +0x270
    int t2d4[5][5];               // +0x2D4
    int t338[5][5];               // +0x338
    int t39c[5][5];               // +0x39C
    int t400[5][5];               // +0x400
    int t464[5][5];               // +0x464
    int t4c8[5][5];               // +0x4C8
    int f52c;                     // +0x52C
    TTechNodeA* parent;           // +0x530
    TTechNodeB* next;             // +0x534
};

// 0x290-byte cell of a row (5x5 per row, from row +0x24), filled by 0x453FC0.
struct TTechCell {
    int f0;                       // +0x000 row index
    int f4;                       // +0x004 running item index
    int id_8;                     // +0x008 unit/tech id (node-B t18)
    int fc;                       // +0x00C row building (+0x0C)
    int f10;                      // +0x010
    char name_14[120];            // +0x014 unit name
    char name_8c[120];            // +0x08C full label ("a\nb")
    char line1_104[120];          // +0x104 first label line
    char line2_17c[120];          // +0x17C second label line
    int f1f4;                     // +0x1F4 record depth
    int f1f8;                     // +0x1F8 record column
    int f1fc;                     // +0x1FC state (node-B t7c)
    int f200;                     // +0x200 (node-B t20c)
    int kind_204;                 // +0x204 3 tech / 4 unit (node-B te0)
    int f208;                     // +0x208
    unsigned char b20c;           // +0x20C link count
    char pad_20d[3];
    int ids_210[5];               // +0x210 link ids
    int kinds_224[5];             // +0x224 link kinds
    PTRINT res_238[5];               // +0x238 0x459C90 results
    int f24c;                     // +0x24C (node-B t270)
    int f250;                     // +0x250 (node-B t39c)
    int f254;                     // +0x254 (node-B t338)
    int f258;                     // +0x258 (node-B t2d4)
    int f25c;                     // +0x25C (node-B t400)
    int f260;                     // +0x260 (node-B t464)
    int f264;                     // +0x264 (node-B t4c8)
    int f268;                     // +0x268 (node-B t1a8)
    int f26c;                     // +0x26C
    int f270;                     // +0x270 name string id
    int f274;                     // +0x274
    int f278;                     // +0x278
    int f27c;                     // +0x27C
    int f280;                     // +0x280
    int f284;                     // +0x284
    int f288;                     // +0x288
    int f28c;                     // +0x28C
};

// 0x405C-byte row (+0x804 table), one per node-B.
struct TTechRow {
    int f0;                       // +0x00 row index
    int f4;                       // +0x04 (node-B +0x08)
    int f8;                       // +0x08
    int fc;                       // +0x0C building (node-B +0x0C)
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int f1c;                      // +0x1C anchor cell row
    int f20;                      // +0x20 anchor cell column
    TTechCell cell[5][5];         // +0x24
    int f4034;                    // +0x4034 (node-B +0x52C)
    char pad_4038[0x4050 - 0x4038];
    int f4050;                    // +0x4050
    int f4054;                    // +0x4054
    int f4058;                    // +0x4058
};

// 0x2E8-byte column record (+0x7FC table), one per node-A.
struct TTechCol {
    int f0;                       // +0x000 column index
    int id_4;                     // +0x004 record id
    int f8;                       // +0x008
    int fc;                       // +0x00C
    int f10;                      // +0x010
    int f14;                      // +0x014
    int f18;                      // +0x018 unit id
    int f1c;                      // +0x01C
    int f20;                      // +0x020
    char name_24[120];            // +0x024 unit name
    char name_9c[120];            // +0x09C full label ("a\nb")
    char line1_114[120];          // +0x114 first label line
    char line2_18c[120];          // +0x18C second label line
    int f204;                     // +0x204
    int f208;                     // +0x208
    int f20c;                     // +0x20C
    int f210;                     // +0x210
    int f214;                     // +0x214 label needs splitting
    int f218;                     // +0x218
    unsigned char b21c;           // +0x21C link count
    char pad_21d[3];
    int ids_220[5];               // +0x220 link ids
    int kinds_234[5];             // +0x234 link kinds
    PTRINT res_248[5];               // +0x248 0x459C90 results
    int f25c;                     // +0x25C
    int f260;                     // +0x260
    int f264;                     // +0x264
    int f268;                     // +0x268
    int f26c;                     // +0x26C
    int f270;                     // +0x270
    int f274;                     // +0x274
    int f278;                     // +0x278
    int f27c;                     // +0x27C
    int f280;                     // +0x280 name string id
    int f284;                     // +0x284
    int f288;                     // +0x288
    int f28c;                     // +0x28C
    int f290;                     // +0x290
    int f294;                     // +0x294
    int f298;                     // +0x298
    int f29c;                     // +0x29C
    int f2a0;                     // +0x2A0
    int f2a4;                     // +0x2A4
    int f2a8[5];                  // +0x2A8 prerequisites
    int f2bc;                     // +0x2BC
    char pad_2c0[0x2d8 - 0x2c0];
    int f2d8;                     // +0x2D8
    int f2dc;                     // +0x2DC
    int f2e0;                     // +0x2E0
    int f2e4;                     // +0x2E4
};

// Prerequisite list view passed to 0x456310 (count byte +0x0C, ids +0x10).
struct TTechReqList {
    char pad_00[0xc];
    unsigned char count_c;        // +0x0C
    char pad_0d[3];
    int* ids_10;                  // +0x10
};

// Text child at +0x1C78: slot +0x108 sets its text.
#define TTECH_V(n) virtual void v_##n();
class TTechTextPanel {
public:
    TTECH_V(0) TTECH_V(1) TTECH_V(2) TTECH_V(3) TTECH_V(4) TTECH_V(5) TTECH_V(6) TTECH_V(7)
    TTECH_V(8) TTECH_V(9) TTECH_V(10) TTECH_V(11) TTECH_V(12) TTECH_V(13) TTECH_V(14) TTECH_V(15)
    TTECH_V(16) TTECH_V(17) TTECH_V(18) TTECH_V(19) TTECH_V(20) TTECH_V(21) TTECH_V(22) TTECH_V(23)
    TTECH_V(24) TTECH_V(25) TTECH_V(26) TTECH_V(27) TTECH_V(28) TTECH_V(29) TTECH_V(30) TTECH_V(31)
    TTECH_V(32) TTECH_V(33) TTECH_V(34) TTECH_V(35) TTECH_V(36) TTECH_V(37) TTECH_V(38) TTECH_V(39)
    TTECH_V(40) TTECH_V(41) TTECH_V(42) TTECH_V(43) TTECH_V(44) TTECH_V(45) TTECH_V(46) TTECH_V(47)
    TTECH_V(48) TTECH_V(49) TTECH_V(50) TTECH_V(51) TTECH_V(52) TTECH_V(53) TTECH_V(54) TTECH_V(55)
    TTECH_V(56) TTECH_V(57) TTECH_V(58) TTECH_V(59) TTECH_V(60) TTECH_V(61) TTECH_V(62) TTECH_V(63)
    TTECH_V(64) TTECH_V(65)
    virtual void SetText_108(char* text, int a2, int a3);  // +0x108
};
#undef TTECH_V

// Civ selector at +0x1CD4.
class TTechCivList {
public:
    int M_4B28B0(int civ);
    void Redraw_4B1710();
    int M_4B2A90();               // 0x4B2A90 selected civ
};

// Player's tech tree (+0x102C): 0x5903AB is a tech's state (3 = researched).
class TTechTree {
public:
    short M_5903AB(int id);
};

#include "game/C_vt61E15C.hpp"   // folded: O5AADPal, TTechCiv
// +0x0C palette id (0x619860)

// Player view used by 0x451DE0 (+0x814).
struct TTechPlayer {
    char pad_00[0xa8];
    float* attrs_a8;              // +0xA8 attribute values
    char pad_ac[0x155 - 0xac];
    unsigned char civ_155;        // +0x155
    char pad_156[2];
    class RGE_Color_Table* civ_158;     // +0x158 civ record (+0x0C palette id)
    char pad_15c[0x168 - 0x15c];
    float view_x_168;                   // +0x168 view x
    float view_y_16c;                   // +0x16C view y
    char pad_170[0x102c - 0x170];
    class TTechTree* tree_102c;   // +0x102C researched-tech tree
    char pad_1030[0x16c6 - 0x1030];
    unsigned char stance_16c6[9]; // +0x16C6 per-player stance (4 = ally)
    TTechTree* Tree() { return tree_102c; }
};

class C_cluster_5942E0;
class S4A2060;
// vtable 0x620090 (was C_TribeTechHelpScreen)
class TribeTechHelpScreen : public TEasy_Panel {
public:
    char pad_484_2[0xC];
    void *f_490;  // +0x490
    char pad_494_2[0x4];
    int f_498;  // +0x498
    char pad_49C[0x35C];
    int colCount_7f8;             // +0x7F8
    TTechCol* cols_7fc;           // +0x7FC
    int rowCount_800;             // +0x800
    TTechRow* rows_804;           // +0x804
    TPanel* panel_808;                  // +0x808 the panel to return to
    C_cluster_5942E0* tech_80c;   // +0x80C tech tree data
    C_cluster_5942E0* tech_810;                     // +0x810
    TTechPlayer* player_814;      // +0x814
    int civ_818;                  // +0x818
    TTechNodeA* headA_81c;        // +0x81C
    TTechNodeA* tailA_820;        // +0x820
    TTechNodeB* headB_824;        // +0x824
    TTechNodeB* tailB_828;        // +0x828
    TDrawArea* area_82c;          // +0x82C "Close Button Main" draw area
    TDrawArea* area_830;          // +0x830 "Scroll Left Button Main"
    TDrawArea* area_834;          // +0x834 "Scroll Right Button Main"
    int f838;                     // +0x838
    int f83c;                     // +0x83C
    int vals_840[50];             // +0x840
    int arr_908[150];             // +0x908
    int arr_b60[150];             // +0xB60
    int parent_width_db8;                     // +0xDB8 parent width
    int parent_height_dbc;                     // +0xDBC parent height
    int fdc0;                     // +0xDC0 x
    PTRINT fdc4;                     // +0xDC4 y
    int fdc8;                     // +0xDC8
    int fdcc;                     // +0xDCC
    int fdd0;                     // +0xDD0
    int fdd4;                     // +0xDD4
    float res_scale_dd8;                   // +0xDD8 resolution scale
    int fddc;                     // +0xDDC
    int close_dialog_up_de0;                     // +0xDE0 close-program dialog up
    int scroll_key_held_de4;                     // +0xDE4 scroll key held
    unsigned long last_scroll_time_de8;           // +0xDE8 last scroll time
    int fdec;                     // +0xDEC
    int fdf0;                     // +0xDF0
    float fdf4;                   // +0xDF4
    float scroll_speed_df8;                   // +0xDF8 scroll speed
    float scroll_time_unit_dfc;                   // +0xDFC scroll time unit
    int fe00;                     // +0xE00
    int fe04;                     // +0xE04
    int scroll_dir_e08;                     // +0xE08 scroll direction (1 left, 2 right)
    int fe0c;                     // +0xE0C
    float fe10;                   // +0xE10
    float fe14;                   // +0xE14
    PTRINT hovered_item_e18;                     // +0xE18 hovered item
    int fe1c;                     // +0xE1C
    int popup_armed_e20;                     // +0xE20 hover popup armed
    unsigned long time_e24;           // +0xE24 hover start time
    int fe28;                     // +0xE28
    int popup_width_e2c;                     // +0xE2C popup width
    int popup_height_e30;                     // +0xE30 popup height
    int fe34;                     // +0xE34
    int fe38;                     // +0xE38
    unsigned long create_time_e3c;           // +0xE3C creation time
    int fe40;                     // +0xE40
    TTechCell* fe44;                     // +0xE44
    int fe48;                     // +0xE48
    int fe4c;                     // +0xE4C
    int fe50;                     // +0xE50
    int fe54;                     // +0xE54
    int fe58;                     // +0xE58
    int fe5c;                     // +0xE5C
    int fe60;                     // +0xE60
    int fe64;                     // +0xE64
    int techback_frame_e68;                     // +0xE68 techback frame
    int techback_width_e6c;                     // +0xE6C techback width
    int techages_frame_e70;                     // +0xE70 techages frame base
    int techages_width_e74;                     // +0xE74 techages width
    int techages_label_width_e78;                     // +0xE78 techages label width
    int fe7c;                     // +0xE7C
    int fe80;                     // +0xE80
    int fe84;                     // +0xE84
    int fe88;                     // +0xE88
    int fe8c;                     // +0xE8C
    int fe90;                     // +0xE90
    int fe94;                     // +0xE94
    int fe98;                     // +0xE98
    int fe9c;                     // +0xE9C
    int fea0;                     // +0xEA0
    int fea4;                     // +0xEA4
    int fea8;                     // +0xEA8
    int feac;                     // +0xEAC
    int feb0;                     // +0xEB0
    int feb4;                     // +0xEB4
    int feb8;                     // +0xEB8
    int febc;                     // +0xEBC
    int fec0;                     // +0xEC0
    int fec4;                     // +0xEC4
    int fec8;                     // +0xEC8
    int fecc;                     // +0xECC
    int fed0;                     // +0xED0
    int fed4;                     // +0xED4
    int fed8;                     // +0xED8
    int fedc;                     // +0xEDC
    int stringId_ee0;             // +0xEE0 civ text string id
    int fee4;                     // +0xEE4
    int fee8;                     // +0xEE8
    int feec[6];                  // +0xEEC
    int ff04;                     // +0xF04
    int ff08;                     // +0xF08
    int ff0c;                     // +0xF0C
    int ff10;                     // +0xF10 0x451DE0 result
    char str_f14[5][120];         // +0xF14
    char str_116c[120];           // +0x116C
    char str_11e4[5][120];        // +0x11E4 age names (0x4E93..0x4E96)
    char text_143c[0x800];        // +0x143C civ text
    int player_age_1c3c;                    // +0x1C3C player age (-1 if not this civ)
    int f1c40;                    // +0x1C40 font +4
    int f1c44;                    // +0x1C44 font +8
    int font_1c48;                // +0x1C48 font index
    TShape* shp_1c4c;       // +0x1C4C "btntech.shp"
    TShape* shp_1c50;       // +0x1C50 "ico_unit.shp"
    TShape* shp_1c54;       // +0x1C54 "ico_bld1.shp"
    TShape* shp_1c58;       // +0x1C58 "technode.slp"
    TShape* shp_1c5c;       // +0x1C5C "techback.slp"
    TShape* shp_1c60;       // +0x1C60 "techages.slp"
    TShape* shp_1c64;       // +0x1C64 "tech_tile.slp"
    TShape* shp_1c68;       // +0x1C68 "arrows.slp"
    TButtonPanel* btn_1c6c;          // +0x1C6C close button
    TButtonPanel* btn_1c70;          // +0x1C70 scroll left
    TButtonPanel* btn_1c74;          // +0x1C74 scroll right
    TTechTextPanel* text_1c78;    // +0x1C78
    TPanel* popup_1c7c;       // +0x1C7C hover popup panel
    TTextPanel* txt_1c80[5][2];    // +0x1C80
    TTextPanel* txt_1ca8[5][2];    // +0x1CA8
    TTextPanel* txt_1cd0;          // +0x1CD0
    TTechCivList* civs_1cd4;      // +0x1CD4
    TTextPanel* txt_1cd8[4];       // +0x1CD8
    TTextPanel* txt_1ce8[2];       // +0x1CE8
    int color_1cf0[29];           // +0x1CF0 palette indices (0x1D0C unused)
    int color_1d64[13];           // +0x1D64 copies of color_1cf0 entries
    // sizeof == 0x1D98

    int Setup_4B9B60(PTRINT a1, PTRINT a2, int a3, int a4);   // panel_ez forwarder
    int Button_4A3D40(TPanel* parent, TButtonPanel** out, int text, int text2, PTRINT x, int y,
                      int w, int h, int a9, int a10, int a11);   // panel_ez 0x4A3D40 (slot +0x108 result)
    int Text_4A4570(TPanel* parent, void* out, int text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);         // panel_ez 0x4A4570 (slot +0x128 result)
    int M_4A2140(int id, char* buf, int len);       // string lookup
    int User_45B540(unsigned msg, int a2);            // 0x45B540 slot +0x64
    int Input_45B5A0(int a1, unsigned msg, unsigned a3, int a4);   // 0x45B5A0 slot +0x48
    int M_4364F0(int a, int b);   // screen base WM_USER handler (returns 0)
    int Idle_451A60();            // 0x451A60
    int Scroll_451BA0();          // 0x451BA0 arrow-key scrolling
    int EdgeScroll_459400();
    void M_45A1D0();
    int Mouse_451860(int a1, int x, int y, int a4, int a5);   // 0x451860
    int Move_4518E0(int x, int y, int a3, int a4);            // 0x4518E0
    int Key_451970(int key, int a2, int alt, int ctrl, int shift);   // 0x451970
    int Notify_451440(TPanel* who, int code, int a3, int a4);   // 0x451440
    PTRINT HitTest_4596A0(int x, int y);
    int M_4598F0(int x, int y);
    int SelectCiv_451DE0();
    void M_459E20(int a1);
    int M_451DC0(PTRINT a1, PTRINT a2, int a3, int a4, PTRINT a5, int a6, int a7);
    int Rebuild_4520E0();
    int Reset_4521E0();
    int M_4522D0();
    int M_452CE0();
    int M_453FC0();
    void MarkDoneRows_455590();
    void SplitLabels_4556E0();
    void M_455930();
    void AlignColumns_455D00();
    PTRINT FindItem_459C90(int id, int kind);
    int SumBoxes_456310(TTechReqList* list);
    int BoxCount_456360(int id);
    void InsertNodeA_4563C0(TTechNodeA* prev, TTechNodeA* node);
    void InsertNodeB_456410(TTechNodeB* prev, TTechNodeB* node);
    TTechNodeA* BuildBoxes_456470(int a1, int* a2, TTechNodeA* prev, S5953D0Rec* rec, PTRINT a5);
    TTechNodeA* NewNodeA_456540(int a1, int a2, S5953D0Rec* rec, int kind, PTRINT a5);
    TTechNodeB* NewNodeB_456650(int a1, S5953D0Rec* rec, TTechNodeA* parent, int a4);
    int InTable908_456730(int v);
    int InTableB60_456760(int v);
    void AddTableB60_456790(int v);
    void AddTable908_4567C0(int v);
    int Add_4567F0(int v);
    void AddChild_456820(TTechNodeA* node, TTechNodeB* child);
    void M_456840();
    short RowHeight_456980(int* a1, TTechRow* row);
    int ScrollX_456A10(int d);
    int SetScrollX_456A70(int v);
    int SetScrollY_456AC0(int v);
    int ColumnOf_456B10(int* a1);
    int CanPlaceUnit_457460(int col, int row, int id, int nextRow, TTechNodeB* node, int* parent,
                 int* colRec, S595470Rec* rec);   // 0x457460
    int CanPlaceTech_4575E0(int col, int row, int id, int nextRow, TTechNodeB* node, int* parent,
                 int* colRec, S595420* rec);      // 0x4575E0
    int PlaceUnit_456FD0(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                 TTechNodeB* a7, int* a8, int* a9, S595470Rec* a10);   // 0x456FD0 place a unit
    int PlaceTech_456B60(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                 TTechNodeB* a7, int* a8, int* a9, S595420* a10);
    TribeTechHelpScreen* D_451180(int flags);   // 0x451180 scalar deleting dtor (slot 0)
    void Draw_457760();           // 0x457760 slot +0x30 draw
    void DrawBackgroundArt_457EC0();
    void DrawLines_458120();      // 0x458120 TribeTechHelpScreen::draw_lines
    void DrawHighlight_458960();
    void DrawNodePic_459090(TTechCell cell);   // draw_node_pic
    void DrawNodeText_459310(TTechCell cell);   // draw_node_text
};
