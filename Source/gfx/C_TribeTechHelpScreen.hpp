// C_TribeTechHelpScreen — tech-tree help screen (vtable 0x620090, dtor body
// 0x4511A0). Methods 0x44F1D0..0x45A1xx lay out the tech tree: the tech data
// object at +0x80C (C_cluster_5942E0), a list of node-A items (0x60 bytes,
// head/tail +0x81C/+0x820, next +0x5C) and node-B items (0x538 bytes,
// head/tail +0x824/+0x828, next +0x534), the per-column table at +0x7FC
// (count +0x7F8) and the row table at +0x804 (count +0x800).
// Panel base fields (0..0x7F8) are not modelled here.
#pragma once

#include "Function.hpp"
#include "sim/C_cluster_5942E0.hpp"
#include "ui/C_vt622060.hpp"

struct TTechNodeB;

// 0x60-byte node built by 0x456540 (one tech/unit box).
struct TTechNodeA {
    int f0;                       // +0x00
    int f4;                       // +0x04 record id
    int f8;                       // +0x08
    int childCount;               // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int f1c;                      // +0x1C
    int f20;                      // +0x20 has prerequisites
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

// 0x290-byte cell of a row (5x5 per row).
struct TTechCell {
    int f0;                       // +0x000
    char pad_004[0x84 - 4];
    char name_84[120];            // +0x084 full label ("a\nb")
    char line1_fc[120];           // +0x0FC first label line
    char line2_174[120];          // +0x174 second label line
    char pad_1ec[0x1fc - 0x1ec];
    int f1fc;                     // +0x1FC
    char pad_200[0x244 - 0x200];
    int f244;                     // +0x244
    char pad_248[0x290 - 0x248];
};

// 0x405C-byte row (+0x804 table).
struct TTechRow {
    char pad_00[0x10];
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    char pad_1c[0x2c - 0x1c];
    TTechCell cell[5][5];         // +0x2C
    char pad_403c[0x405c - 0x403c];
};

// 0x2E8-byte column record (+0x7FC table).
struct TTechCol {
    int f0;                       // +0x000
    int id_4;                     // +0x004
    char pad_008[0x9c - 8];
    char name_9c[120];            // +0x09C full label ("a\nb")
    char line1_114[120];          // +0x114 first label line
    char line2_18c[120];          // +0x18C second label line
    char pad_204[0x214 - 0x204];
    int f214;                     // +0x214 label needs splitting
    char pad_218[0x2bc - 0x218];
    int f2bc;                     // +0x2BC
    char pad_2c0[0x2e8 - 0x2c0];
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
};

// Player view used by 0x451DE0 (+0x814).
struct TTechPlayer {
    char pad_00[0xa8];
    float* attrs_a8;              // +0xA8 attribute values
    char pad_ac[0x155 - 0xac];
    unsigned char civ_155;        // +0x155
};

class C_TribeTechHelpScreen : public C_vt622060 {
public:
    char pad_484[0x7f8 - 0x484];
    int colCount_7f8;             // +0x7F8
    TTechCol* cols_7fc;           // +0x7FC
    int rowCount_800;             // +0x800
    TTechRow* rows_804;           // +0x804
    int f808;                     // +0x808
    C_cluster_5942E0* tech_80c;   // +0x80C tech tree data
    int f810;                     // +0x810
    TTechPlayer* player_814;      // +0x814
    int civ_818;                  // +0x818
    TTechNodeA* headA_81c;        // +0x81C
    TTechNodeA* tailA_820;        // +0x820
    TTechNodeB* headB_824;        // +0x824
    TTechNodeB* tailB_828;        // +0x828
    int f82c;                     // +0x82C
    char pad_830[0x838 - 0x830];
    int f838;                     // +0x838
    int f83c;                     // +0x83C
    int vals_840[50];             // +0x840
    int arr_908[150];             // +0x908
    int arr_b60[150];             // +0xB60
    int fdb8;                     // +0xDB8
    int fdbc;                     // +0xDBC
    char pad_dc0[0xdd0 - 0xdc0];
    int fdd0;                     // +0xDD0
    int fdd4;                     // +0xDD4
    char pad_dd8[0xddc - 0xdd8];
    int fddc;                     // +0xDDC
    int fde0;                     // +0xDE0 close-program dialog up
    int fde4;                     // +0xDE4 scroll key held
    unsigned long fde8;           // +0xDE8 last scroll time
    char pad_dec[0xdf8 - 0xdec];
    float fdf8;                   // +0xDF8 scroll speed
    float fdfc;                   // +0xDFC scroll time unit
    int fe00;                     // +0xE00
    int fe04;                     // +0xE04
    int fe08;                     // +0xE08 scroll direction (1 left, 2 right)
    char pad_e0c[0xe10 - 0xe0c];
    float fe10;                   // +0xE10
    float fe14;                   // +0xE14
    int fe18;                     // +0xE18 hovered item
    int fe1c;                     // +0xE1C
    int fe20;                     // +0xE20 hover popup armed
    unsigned long fe24;           // +0xE24 hover start time
    int fe28;                     // +0xE28
    char pad_e2c[0xe34 - 0xe2c];
    int fe34;                     // +0xE34
    int fe38;                     // +0xE38
    char pad_e3c[0xe40 - 0xe3c];
    int fe40;                     // +0xE40
    int fe44;                     // +0xE44
    int fe48;                     // +0xE48
    int fe4c;                     // +0xE4C
    int fe50;                     // +0xE50
    char pad_e54[0xee0 - 0xe54];
    int stringId_ee0;             // +0xEE0 civ text string id
    int fee4;                     // +0xEE4
    int fee8;                     // +0xEE8
    int feec[6];                  // +0xEEC
    int ff04;                     // +0xF04
    int ff08;                     // +0xF08
    int ff0c;                     // +0xF0C
    char pad_f10[0x143c - 0xf10];
    char text_143c[0x800];        // +0x143C civ text
    int f1c3c;                    // +0x1C3C player age (-1 if not this civ)
    char pad_1c40[0x1c78 - 0x1c40];
    TTechTextPanel* text_1c78;    // +0x1C78
    C_vt621F6C* popup_1c7c;       // +0x1C7C hover popup panel
    char pad_1c80[0x1cd4 - 0x1c80];
    TTechCivList* civs_1cd4;      // +0x1CD4

    int M_4B9B60(int a1, int a2, int a3, int a4);   // panel_ez forwarder
    int M_4A2140(int id, char* buf, int len);       // string lookup
    int User_45B540(unsigned msg, int a2);            // 0x45B540 slot +0x64
    int Input_45B5A0(int a1, unsigned msg, unsigned a3, int a4);   // 0x45B5A0 slot +0x48
    int M_4364F0(int a, int b);   // screen base WM_USER handler (returns 0)
    int Idle_451A60();            // 0x451A60
    int Scroll_451BA0();          // 0x451BA0 arrow-key scrolling
    void M_459400();
    void M_45A1D0();
    int Mouse_451860(int a1, int x, int y, int a4, int a5);   // 0x451860
    int Move_4518E0(int x, int y, int a3, int a4);            // 0x4518E0
    int Key_451970(int key, int a2, int alt, int ctrl, int shift);   // 0x451970
    int M_4596A0(int x, int y);
    int M_4598F0(int x, int y);
    int M_451DE0();
    int M_459E20(int a1);
    int M_451DC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    int M_4520E0();
    int M_4521E0();
    int M_4522D0();
    int M_452CE0();
    int M_453FC0();
    void M_455590();
    void M_4556E0();
    void M_455930();
    void M_455D00();
    int M_456310(TTechReqList* list);
    int M_456360(int id);
    void M_4563C0(TTechNodeA* prev, TTechNodeA* node);
    void M_456410(TTechNodeB* prev, TTechNodeB* node);
    TTechNodeA* M_456470(int a1, int* a2, TTechNodeA* prev, S5953D0Rec* rec, int a5);
    TTechNodeA* M_456540(int a1, int a2, S5953D0Rec* rec, int kind, int a5);
    TTechNodeB* M_456650(int a1, S5953D0Rec* rec, TTechNodeA* parent, int a4);
    int M_456730(int v);
    int M_456760(int v);
    void M_456790(int v);
    void M_4567C0(int v);
    int Add_4567F0(int v);
    void M_456820(TTechNodeA* node, TTechNodeB* child);
    short M_456980(int* a1, TTechRow* row);
    int M_456A10(int d);
    int M_456A70(int v);
    int M_456AC0(int v);
    int M_456B10(int* a1);
    int M_457460(int col, int row, int id, int nextRow, TTechNodeB* node, int* parent,
                 int* colRec, S595470Rec* rec);   // 0x457460
    int M_4575E0(int col, int row, int id, int nextRow, TTechNodeB* node, int* parent,
                 int* colRec, S595420* rec);      // 0x4575E0
    int M_456B60(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                 TTechNodeB* a7, int* a8, int* a9, S595420* a10);
    C_TribeTechHelpScreen* D_451180(int flags);   // 0x451180 scalar deleting dtor (slot 0)
};
