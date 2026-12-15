// C_vt6258F8 — setup screen on the random-map path (vtable 0x6258F8, 93 slots,
// panel_ez-derived; anchor 0x4F5A90). Fields/methods are added as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_cluster_4CED80.hpp"
class C_pnl_lst;                  // ui/C_pnl_lst.hpp

// Load-percentage bar (tpnl_per, vtable 0x62BD70, ctor 0x5AC0F0).
class T6258Per : public C_vt621F6C {
public:
    void M_5AC1C0(int percent);   // 0x5AC1C0 set_percentage (clamped 0..100)
};

// Drop-down list panel (vtable 0x622744, ctor 0x4B1230, created by panel_ez
// slot +0x134 0x4A4ED0). Authoritative class: the row/drop-down bodies live in
// ui/C_pnl_lst.cpp and use the fields and method signatures declared here.
class C_vt622744 : public C_vt621F6C {
public:
    C_vt622744* M_4B1230();                 // ctor body
    int M_4B1390(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                 unsigned char a9, int a10, int a11, int a12, int a13, int a14,
                 short a15, int a16, int a17, int a18, int a19, int a20,
                 int* a21, int a22, int a23, int a24, int a25, int a26, int a27,
                 int a28, int a29);          // child control setup
    int MouseDown_4B17C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4B1870(int x, int y, int ctrl, int shift);
    int Key_4B1890(unsigned key, int a5, int alt, int ctrl, int shift);  // slot +0x58
    int Notify_4B1970(C_vt621F6C* who, int code, int id1, int id2);       // slot +0xC4
    void M_4B1A20(int a1, int a2, int a3, int a4);
    void M_4B1AE0(int v);
    void M_4B1AB0(int color, int b);   // 0x4B1AB0 set text colours
    void M_4B1B10(int v);
    void M_4B1B40(int v);
    void M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6);
    void M_4B1B80(int mode, int a2, int a3, int a4,
                  int a5, int a6, int a7);
    void M_4B1E60(int v);
    int M_4B2710();
    void M_4B2730(int v);         // 0x4B2730 -> 0x4B2810
    void M_4B2740(int a1);
    void M_4B27C0(C_vt621F6C* prev, C_vt621F6C* next);   // slot +0xD4 override
    void M_4B2810(int v);         // select by value
    int M_4B28B0(int v);
    int M_4B2910(char* text, int value);
    int M_4B2940(int text, int value);
    int M_4B2970(int a, int b, int c);
    int M_4B29A0(int a, int b, int c);
    int M_4B2A10(int v);
    int M_4B2A30(int a1);         // 0x4B2A30 list 0x4BD430
    int M_4B2A70(int a1);
    char* M_4B2A50();             // selected text
    int M_4B2A90();
    void M_4B2AD0();              // clear
    void M_4B2860(char* text);    // select by text
    int M_4B26F0();
    void M_4B27F0(int v);
    void M_4B2AF0(int v);
    void M_4B1710();
    int M_4B27A0();
    int M_4B29D0(int a);
    int M_4B29F0();
    int M_4B2AB0(int a);

    void* field_f8;               // +0xF8 text panel node
    void* field_fc;               // +0xFC drop button table owner
    void* field_100;              // +0x100 row-owner pointer (list)
    void* field_104;              // +0x104 shape owner (scroll bar)
    int field_108;                // +0x108 drop state (1 closed, 2 open)
    short field_10c;              // +0x10C
    char pad_10e[0x110 - 0x10e];
    int field_110;                // +0x110 text width
    int field_114;                // +0x114 text height
    int field_118;                // +0x118 button width
    int field_11c;                // +0x11C button height
    int field_120;                // +0x120 list width
    int field_124;                // +0x124 list height
    int field_128;                // +0x128 scroll bar width
    int field_12c;                // +0x12C
    int field_130;                // +0x130
    unsigned char field_134;      // +0x134 opened upwards
    char pad_135[0x138 - 0x135];
    int field_138;                // +0x138 row height
    unsigned char field_13c;      // +0x13C (stored as a dword by 0x4B1390)
    char pad_13d[0x140 - 0x13d];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void* field_148;              // +0x148
    int field_14c;                // +0x14C colour scheme
    unsigned char field_150[6];   // +0x150 scheme colours
    char pad_156[0x158 - 0x156];
    int field_158;                // +0x158
    int field_15c;                // +0x15C
    int field_160;                // +0x160
    int field_164;                // +0x164
    int field_168;                // +0x168
    int field_16c;                // +0x16C
    C_vt622744* D_4B12F0(int flags);   // 0x4B12F0 scalar deleting dtor (slot 0)
};


// 0x158-byte settings block filled by 0x434530 (comm +0x15F0) and applied to
// the controls by 0x4FF020. Each value byte is followed by its "present" flag.
class S434530;
struct T4FF020Settings {
    unsigned char Flag(int i) { if (i > 15) return 0; return flags_00[i]; }
    int IsSet(int i) { return i <= 15 && flags_00[i] == 1; }
    unsigned char flags_00[15];   // +0x00 per-entry availability (1 = offer)
    unsigned char field_0f;       // +0x0F apply the availability lists
    unsigned char field_10;       // +0x10
    unsigned char field_11;       // +0x11
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char flags_116[16];  // +0x116
    unsigned char field_126;      // +0x126
    unsigned char field_127;
    unsigned char field_128;
    unsigned char field_129;
    unsigned char field_12a;
    unsigned char field_12b;
    unsigned char field_12c;
    char pad_12d[0x130 - 0x12d];
    int field_130;                // +0x130
    unsigned char field_134;
    unsigned char field_135;
    unsigned char field_136;
    unsigned char field_137;
    unsigned char field_138;
    unsigned char field_139;
    unsigned char field_13a;
    char pad_13b[0x13c - 0x13b];
    int field_13c;                // +0x13C
    unsigned char field_140;
    unsigned char field_141;
    unsigned char field_142;
    unsigned char field_143;
    unsigned char field_144;
    unsigned char field_145;
    unsigned char field_146;
    unsigned char field_147;
    unsigned char field_148;
    unsigned char field_149;
    unsigned char field_14a;
    unsigned char field_14b;
    unsigned char field_14c;
    unsigned char field_14d;
    unsigned char field_14e;
    unsigned char field_14f;
    unsigned char field_150;
    unsigned char field_151;
    unsigned char field_152;
    unsigned char field_153;
    unsigned char field_154;
    unsigned char field_155;
    unsigned char field_156;
    unsigned char field_157;
};
class S434530 {
public:
    int M_434530(T4FF020Settings* out);
};
// Game message passed to C_global_66451C::M_4332E0 (0x4FAB10, 0x4FB500).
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

class C_vt6258F8 : public C_vt622060 {
public:
    // panel_ez slots 78..86 (not named yet; 75..77 are declared in
    // ui/C_vt622060.hpp), then this class's 87..92.
    virtual void slot_78(); virtual void slot_79(); virtual void slot_80();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85(); virtual void slot_86();
    virtual void slot87_4FAB10();             // +0x15C refresh
    virtual void slot88_4FF020();             // +0x160
    virtual void slot_89();                   // +0x164 (0x4F5AB0)
    virtual int slot90_4F8000(int a);         // +0x168
    virtual int slot91_4F8710();              // +0x16C launch (0x4F8000 returns its result)
    virtual void slot92_4FE3B0(int a1);       // +0x170

    char pad_484[0x7e4 - 0x484];
    int field_7e4;                // +0x7E4 music pending (0x4F6C50)
    C_vt621F6C* field_7e8;        // +0x7E8 deferred notify: who
    int field_7ec;                // +0x7EC deferred notify: code
    int field_7f0;                // +0x7F0 deferred notify: id1
    int field_7f4;                // +0x7F4 deferred notify: id2
    char pad_7f8[0x810 - 0x7f8];
    C_pnl_txt* field_810;         // +0x810 title
    char pad_814[0x840 - 0x814];
    C_pnl_txt* field_840[8];      // +0x840 per-player name labels
    char pad_860[0x880 - 0x860];
    C_pnl_txt* field_880[8];      // +0x880 per-player civ labels
    C_pnl_txt* field_8a0[8];      // +0x8A0
    C_vt621F6C* field_8c0[8];     // +0x8C0
    C_pnl_txt* field_8e0[8];      // +0x8E0
    C_pnl_txt* field_900[8];      // +0x900 per-player number labels
    C_pnl_txt* field_920[8];      // +0x920 per-player team labels
    T6258Per* field_940[8];       // +0x940 per-player load percentage bars
    C_pnl_btn* field_960[8];      // +0x960 per-player colour/slot buttons
    C_pnl_btn* field_980[8];      // +0x980 per-player team buttons
    C_vt622744* field_9a0[8];     // +0x9A0 per-player drop-downs
    C_vt622744* field_9c0[8];     // +0x9C0 per-player civ drop-downs
    C_vt622744* field_9e0[8];     // +0x9E0 per-player drop-downs (second column)
    C_vt621F6C* field_a00;        // +0xA00 (tab ring member, has +0x6C active)
    char pad_a04[0xa08 - 0xa04];
    C_pnl_lst* chat_a08;          // +0xA08 chat lines
    char pad_a0c[0xa10 - 0xa0c];
    C_vt621F6C* field_a10;        // +0xA10
    C_pnl_txt* field_a14;         // +0xA14
    char pad_a18[0xa1c - 0xa18];
    C_pnl_txt* field_a1c[20];     // +0xA1C summary text lines (0x4FB500)
    char pad_a6c[0xabc - 0xa6c];
    C_pnl_txt* field_abc;         // +0xABC
    C_vt622744* field_ac0;        // +0xAC0
    char pad_ac4[0xac8 - 0xac4];
    C_vt621F6C* field_ac8;        // +0xAC8 (tab ring member)
    char pad_acc[0xad4 - 0xacc];
    C_vt621F6C* field_ad4;        // +0xAD4 (tab ring member)
    C_vt621F6C* field_ad8;        // +0xAD8 button (0x4F6C50: busy)
    C_vt621F6C* field_adc;        // +0xADC (tab ring member)
    C_vt621F6C* field_ae0;        // +0xAE0 button (0x4F6C50: leave)
    char pad_ae4[0xae8 - 0xae4];
    C_pnl_txt* field_ae8;         // +0xAE8 label/drop-down pairs
    C_vt622744* field_aec;
    C_pnl_txt* field_af0;
    C_vt622744* field_af4;
    C_pnl_txt* field_af8;
    C_vt622744* field_afc;
    C_pnl_txt* field_b00;
    C_vt622744* field_b04;
    C_pnl_txt* field_b08;
    C_vt622744* field_b0c;
    C_pnl_txt* field_b10;
    C_vt622744* field_b14;
    C_pnl_txt* field_b18;
    C_vt622744* field_b1c;
    C_pnl_txt* field_b20;
    C_vt622744* field_b24;
    C_pnl_txt* field_b28;
    C_vt622744* field_b2c;
    C_pnl_txt* field_b30;
    C_vt622744* field_b34;
    char pad_b38[0xb3c - 0xb38];
    C_pnl_btn* field_b3c;         // +0xB3C check buttons
    char pad_b40[0xb44 - 0xb40];
    C_pnl_btn* field_b44;
    C_pnl_btn* field_b48;
    char pad_b4c[0xb50 - 0xb4c];
    C_pnl_txt* field_b50;
    char pad_b54[0xb58 - 0xb54];
    C_pnl_txt* field_b58;
    C_pnl_txt* field_b5c;
    C_pnl_txt* field_b60;
    C_vt622744* field_b64;
    C_pnl_txt* field_b68;
    C_vt622744* field_b6c;
    C_pnl_txt* field_b70;
    C_pnl_btn* field_b74;
    C_pnl_txt* field_b78;
    C_pnl_btn* field_b7c;
    C_pnl_txt* field_b80;
    C_pnl_btn* field_b84;
    char pad_b88[0xb94 - 0xb88];
    int field_b94;                // +0xB94 selected map-type index
    char pad_b98[0xb9c - 0xb98];
    int field_b9c;                // +0xB9C sound id (0x4F9AE0 launch)
    char pad_ba0[0xba4 - 0xba0];
    int field_ba4;                // +0xBA4 player being kicked (0x4FC310)
    int field_ba8;                // +0xBA8 player count
    int field_bac;                // +0xBAC my civ (reset by 0x4F9AE0)
    int field_bb0;                // +0xBB0
    int field_bb4;                // +0xBB4 my colour
    int field_bb8;                // +0xBB8 my team (reset by 0x4F9AE0)
    int field_bbc;                // +0xBBC
    char name_bc0[0x100];         // +0xBC0 last scenario name (0x4FB500)
    int field_cc0;                // +0xCC0 no scenario loaded
    int field_cc4;                // +0xCC4 last sent +0xBBC
    int field_cc8[8];             // +0xCC8 per-player reset flags
    char pad_ce8[0xd18 - 0xce8];
    C_cluster_4CED80* field_d18;  // +0xD18 scenario player table
    int field_d1c;                // +0xD1C (0x5C21A0 of the table)
    int field_d20;                // +0xD20 selectable player count
    int field_d24;                // +0xD24
    C_vt621F6C* field_d28;        // +0xD28 button (0x4F6C50: IP dialog)
    C_pnl_btn* field_d2c;         // +0xD2C
    C_vt621F6C* field_d30;        // +0xD30 button
    int field_d34;                // +0xD34 ready flag
    unsigned char field_d38[8];   // +0xD38 default player colours
    int field_d40[8];             // +0xD40
    char pad_d60[0xd88 - 0xd60];
    int field_d88;                // +0xD88 settings dirty
    char pad_d8c[0xd9c - 0xd8c];
    int field_d9c;                // +0xD9C
    char pad_da0[0xda8 - 0xda0];
    int field_da8;                // +0xDA8 ignore user commands
    unsigned long field_dac;      // +0xDAC countdown end time
    int field_db0;                // +0xDB0 countdown seconds
    int field_db4;                // +0xDB4
    int field_db8;                // +0xDB8

    void M_4F6B70(int a);
    void Countdown_4F6BE0(int code);
    int Notify_4F6C50(C_vt621F6C* who, int code, int id1, int id2);   // slot +0xC4
    void M_4FDEA0();
    void M_4FED00();
    int M_4F9170(int a);          // returns nonzero when it handled the request
    void M_4F8D70();              // random colour slots for the humans
    void M_4F8EE0();              // "IPDialog": list our host addresses
    void M_4F9480(int name, int a2);
    void M_4F9520(int a);
    int M_4F9AE0(unsigned msg, int arg);   // slot 25 (+0x64) user/comm commands
    void M_4FB4D0(int a);
    void M_4FC310(int player);
    void M_4FA930(int index, int flag);
    void M_4FA9E0(int index, int flag);
    void M_4FAA80(int index, int flag);
    void M_4FB500();
    void M_4FC370(int a);
    void M_4FC3B0();              // set the tab ring
    void M_4FC490();              // copy the player setup into the game object
    void M_4FC680();              // fill the per-player colour buttons
    void M_4FC7D0();              // create the option labels/drop-downs
    void M_4FD4A0();              // fill the drop-downs from the game settings
    void M_4FE070();
    C_vt6258F8* D_4F5A90(int flags);   // 0x4F5A90 scalar deleting dtor
};
