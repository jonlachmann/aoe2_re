// C_TribePopUpHelp — vtable class 0x620274 (gfx anchor, ui method). This TU
// carries the byte-verified toggle (0x4A1E20): outer slot +0x20 and the +0xD0
// slot of the subobject at +0x3C. Fields +0x3C and +0x78 are proven there.
#pragma once

#include "Function.hpp"

// Subobject at [C_TribePopUpHelp+0x3C]. It dispatches one argument through
// slot +0xD0 (index 52), so a 52-slot base precedes the used slot.
class T4A1E20SubBase {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
};

class T4A1E20Sub : public T4A1E20SubBase {
public:
    virtual void Vat_d0(int v);   // +0xD0 (index 52)
};

// Node reached through the chain at +0x58: object pointer at +0x00, next node
// at +0x08. The object dispatches one-argument slot +0x20 and plain slot +0x54.
#include "ui/C_vt621F6C.hpp"   // folded: T4A05D0Node, T4A1440Node

class T4A1440Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int v);    // +0x20
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();         // +0x54
};

// Object at +0x40: +0x7C gate and a three-argument slot +0x24 (index 9).
class T4A1440Field40 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09(int a1, int a2, int a3);  // +0x24
    char pad_04[0x7c - 0x04];
    int field_7c;                 // +0x7C
};

// Object at +0x20 with the gate word at +0x04.
struct T4A1440Field20 {
    char pad_00[4];
    int field_4;                  // +0x04
};

// 0x45ABD0 icon list: count byte, then three parallel 5-int arrays.
struct HelpIcons_45ABD0 {
    unsigned char count;          // +0x00
    char pad_01[3];
    int a[5];                     // +0x04
    int b[5];                     // +0x18
    int c[5];                     // +0x2C
};

// vtable 0x620274 (was C_TribePopUpHelp)
class TribePopUpHelp : public TPanel {
public:
    // 0x407C20/0x407C40: shared return-0 bodies (merged from the old gfx/ view)
    int Nop_407C20(int a, int b, int c);
    int Nop_407C40(int a, int b, int c, int d, int e);
    virtual void SetStyle_F4(int style, int c0, int c1, int c2, int c3, int c4, int c5); // +0xF4 (slot 61)

    int field_f8;                 // +0xF8
    int field_fc;                 // +0xFC
    struct Spot { int a, b, c, d, e; } spot_100[4];   // +0x100 hot spots
    int field_150;                // +0x150
    int field_154;                // +0x154
    int field_158;                // +0x158
    int field_15c;                // +0x15C
    int field_160[6];             // +0x160
    int field_178;                // +0x178
    int field_17c;                // +0x17C
    int field_180;                // +0x180
    int width_184;                // +0x184 text width
    class TTextPanel* txt_188;     // +0x188 text panel
    int style_18c;                // +0x18C border style 1..7
    unsigned char col_190[6];     // +0x190 border colours
    unsigned char field_196;      // +0x196
    char pad_197;
    int border_198;               // +0x198 border width (from the style)

    void SetFocus_4A1E20(int v);
    TribePopUpHelp* Init_45A510();   // 0x45A510 ctor body
    void SetRect_45AB50(int a1, int a2, int w, int h);   // slot +0x1C
    void SetIcons_45ABD0(int x, int y, int w, int h, HelpIcons_45ABD0* icons);
    void SetStyle_45ADD0(int style, unsigned char c0, unsigned char c1, unsigned char c2,
                         unsigned char c3, unsigned char c4, unsigned char c5);
    int Lines_45AF20();
    void SetColor_45AF40(int color, int shadow);
    void SetStyle_45AF70(int style);
    int Create_45A820(int parent, int out, int a3, int a4, int w, int h, int font, int a8,
                      int a9, int a10, int a11, int a12, int a13);   // 0x45A820 new popup into *out
    int* Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6);   // 0x45AB10 outer size
    void Set_45AE80(int a, int b, int c, int d, int e, int f);    // 0x45AE80 +0x150..+0x174
    void SetMarkupText_45AEF0(int a, int b, int c);   // 0x45AEF0 text panel slot +0x108
    void M_45B520(int a1);        // 0x45B520 text panel 0x4BD7A0
    int M_4A1440();
    int Setup_45A670(int a1, int a2, int a3, int a4, int w, int h, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13, int a14);   // 0x45A670
    void DrawBorder_45B330();     // 0x45B330 border by style +0x18C
    TribePopUpHelp* D_45A5C0(int flags);   // 0x45A5C0 scalar deleting dtor (slot 0)
};
