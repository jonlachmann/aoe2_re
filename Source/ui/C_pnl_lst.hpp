// C_pnl_lst — pnl_lst, 73-slot vtable 0x622B50. Its ctor 0x4B5950 calls the
// pnl_txt ctor 0x4B9F70, so the real base is C_pnl_txt; this header still
// mixes pnl_txt/pnl_edit-region methods with field views that disagree with
// C_pnl_txt at +0x158/+0x160, so it derives straight from the panel base
// C_vt621F6C (slots 0..60, fields to +0xF8) and declares slots 61..72 itself.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class C_pnl_lst : public C_vt621F6C {
public:
    virtual void slot_61(int a1, int a2);  // slot +0x0F4
    virtual void slot_62();  // slot +0x0F8
    virtual void slot_63(int a1, int a2);  // slot +0x0FC
    virtual void slot_64();  // slot +0x100
    virtual void slot_65();  // slot +0x104
    virtual void slot_66();  // slot +0x108
    virtual void slot_67(int mode, int c0, int c1, int c2, int c3, int c4, int c5);  // slot +0x10C colours
    virtual void slot_68();  // slot +0x110
    virtual void slot_69(int dc, int a2, short row, int flag);  // slot +0x114 draw row
    virtual int slot_70(int index, int text, int a3, int a4, int a5);  // slot +0x118 insert line
    virtual unsigned char* slot_71(int a1);  // slot +0x11C
    virtual void slot_72();  // slot +0x120

    int field_f8;                 // +0xF8 node chain head
    short field_fc;               // +0xFC clamp bound
    short field_fe;               // +0xFE
    short field_100;              // +0x100
    short field_102;              // +0x102
    short field_104;              // +0x104
    char pad_106[0x108 - 0x106];  // +0x106..+0x108
    int field_108;                // +0x108 font (0x4D6B20)
    char pad_10c[0x11c - 0x10c];  // +0x10C..+0x11C
    int field_11c;                // +0x11C line height (0x4D6C00)
    char pad_120[0x138 - 0x120];  // +0x120..+0x138
    int field_138;                // +0x138 text colour (0x4D6B20)
    int field_13c;                // +0x13C shadow colour
    char pad_140[0x150 - 0x140];  // +0x140..+0x150
    short field_150;              // +0x150
    char pad_152[0x154 - 0x152];  // +0x152..+0x154
    int field_154;                // +0x154
    unsigned char field_158;      // +0x158
    unsigned char field_159;      // +0x159
    unsigned char field_15a;      // +0x15A
    unsigned char field_15b;      // +0x15B
    unsigned char field_15c;      // +0x15C
    unsigned char field_15d;      // +0x15D
    char pad_15e[0x160 - 0x15e];  // +0x15E..+0x160
    int field_160;                // +0x160 display mode
    int field_164;                // +0x164
    unsigned char field_168;      // +0x168
    char pad_169[0x16c - 0x169];  // +0x169..+0x16C
    int field_16c;                // +0x16C
    unsigned char field_170;      // +0x170
    char pad_171[0x174 - 0x171];  // +0x171..+0x174
    int field_174;                // +0x174 bulk-add (no redraw) flag
    char pad_178[0x188 - 0x178];  // +0x178..+0x188
    int field_188;                // +0x188
    unsigned char field_18c;      // +0x18C
    unsigned char field_18d;      // +0x18D
    unsigned char field_18e;      // +0x18E
    unsigned char field_18f;      // +0x18F
    unsigned char field_190;      // +0x190
    unsigned char field_191;      // +0x191
    char pad_192[0x198 - 0x192];  // +0x192..+0x198
    int field_198;                // +0x198 active flag
    int field_19c;                // +0x19C mode
    char pad_1a0[0x1a8 - 0x1a0];  // +0x1A0..+0x1A8
    int field_1a8;                // +0x1A8 gate
    int field_1ac;                // +0x1AC last tick
    int field_1b0;                // +0x1B0 tick interval
    int field_1b4;                // +0x1B4 one-shot mode
    int field_1b8;                // +0x1B8 one-shot gate
    int field_1bc;                // +0x1BC draw the selection highlight
    int field_1c0;                // +0x1C0
    unsigned char field_1c4;      // +0x1C4 separator colour
    char pad_1c5[0x1c8 - 0x1c5];
    int field_1c8;                // +0x1C8 always highlight the selection
    char pad_1cc[0x38];           // +0x1CC..

    int Other_4BBD30(int v);
    void M_4BBC20(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void Other_4BCF90(int a1, int a2, int a3);

    int M_4B6840(int v);
    int M_4BD3E0();
    void M_4BCED0(int a1);
    int M_4BD490();
    void M_4BCEB0(short v);
    int M_4BCE60();
    int M_4BCE80();
    int M_4BD000(int a, int b, int c, int d);
    int M_4BD260(int a1, int a2, int a3, int a4);
    void M_4BAE20(int* a1, short a2);
    __int16 Hook_4B60B0(int a1, short a2, int a3); // unresolved callee at 0x4B60B0
    int Hook_4BA5C0(int a1, int a2); // unresolved callee at 0x4BA5C0

    void M_4B5690();
    void DrawHighlight_4B6560();
    void M_4BCBC0(int dc, short line, short row, int* rect, int a5, int a6);
    int M_4B6090(int a1, int a2, int a3, int a4);
    int M_4BC0B0(int a1, int a2, int a3, int a4);
    void M_4BBF20(int a1, short a2, int a3);
    int Key_4BBFE0(unsigned key, int a5, int alt, int ctrl, int shift); // slot +0x58
    void M_4BB990(int* a1, int a2, int a3);
    void M_4BB9E0(int a1, int a2);
    void M_4BBAE0(int a1, int a2);
    void M_4BBBD0(int a1, unsigned char a2);
    int M_4BA190(int a1, int a2, int a3, int a4, int a5, int a6, int* a7,
                 int a8, int a9, int a10, int a11, int a12, int a13, int a14,
                 int a15, int a16);
    int Hook_4BA250(int a1, int a2, int a3, int a4, int a5, int a6, int* a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16, int a17);
    void M_4BA310(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11, int a12, int a13,
                  int a14, int a15, int a16);
    void M_4BA390(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11, int a12, int a13,
                  int a14, int a15, int a16, int a17);
    int M_4B5AB0();
    void M_4B5A10(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4B3760(int a1, unsigned char a2, unsigned char a3, unsigned char a4, unsigned char a5, unsigned char a6, unsigned char a7);
    int M_4B5BA0(int a2, int a3, int a4, int a5);
    int M_4B5B60(int a1, int a2, int a3);
    int M_4B5C10(int a2, int a3, int a4, int a5);
    __int16 M_4B5DD0(int a2, int a3);
    __int16 M_4B5E30(int a2, int a3);
    int M_4D6A50(int a1);
    int M_4BCF50(int a2);
    void M_4BD5E0();              // clear (used by 0x4D47E0/0x4D4710)
    int M_4BCE40();               // line count
    void M_4BA810(int text, int a2, int a3);   // 0x4BA810 append text
    int M_4BCFB0(int text, int a2, int a3);   // append line
    int M_4BD2B0(int index, int text, int a3, int a4);  // replace line
    int M_4BD310(int index);      // remove line
    int M_4BD5B0(int index);      // line value (0x4BD5B0)
    void M_4BD710(int row, int a1, int a2, int a3, int a4);  // line colours
    int M_4BD430(char* text);     // find line by text (-1 if absent)
    int M_4BD400(int value);      // find line by value
    int M_4BD5A0();               // selected line's value
    int MouseMove_4B5C40(int x, int y, int ctrl, int shift); // slot +0x74
    int MouseUp_4B5D10(int x, int y, int ctrl, int shift);   // slot +0x78 tail
    int DblClick_4B5D60(int x, int y, int ctrl, int shift);
    int Key_4B5E60(unsigned key, int a2, int alt, int ctrl, int shift); // slot +0xBC
    void Focus_4B67F0(int on);    // slot +0xD0
    int Char_4B5F60(int ch, int count); // slot +0x5C
    void Draw_4B6330();           // slot +0x30
    C_pnl_lst* D_4B59D0(int flags);   // 0x4B59D0 scalar deleting dtor
    void M_4B59F0();
    void Set_4B6860(int a, unsigned char b);
};

// 0x4BCE40 view (body in ui/C_pnl_lst.cpp).
class S4BCE40 {
public:
    char pad_00[0xfc];
    int Get_4BCE40();
};

// 0x4BCE50 view (body in ui/C_pnl_lst.cpp).
class S4BCE50 {
public:
    char pad_00[0xfe];
    int Get_4BCE50();
};

// 0x4BCE90 view (body in ui/C_pnl_lst.cpp).
class S4BCE90 {
public:
    char pad_00[0x102];
    void Set_4BCE90(unsigned short v);
};

// 0x4BCEA0 view (body in ui/C_pnl_lst.cpp).
class S4BCEA0 {
public:
    char pad_00[0x100];
    void Set_4BCEA0(unsigned short v);
};

// S4BGetBulk - accessor views (bodies in ui/C_pnl_lst.cpp and ui/C_cluster_4B7720.cpp).
class S4BGetBulk {
public:
    int Get_4B67E0();
    int Get_4B7830();
};

// S4BSetBulk - accessor views (bodies in ui/C_pnl_lst.cpp and ui/C_cluster_4B7720.cpp).
class S4BSetBulk {
public:
    void SetInt_4B4600(int v);
    void SetInt_4B5A00(int v);
    void SetInt_4B67D0(int v);
    void SetInt_4B6880(int v);
    void SetInt_4B7840(int v);
};
