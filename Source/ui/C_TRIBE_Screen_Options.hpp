// C_TRIBE_Screen_Options — recovered name TRIBE_Screen_Options (also
// panel_ez); vtable 0x625F80, 87 slots; skeleton:
// Source/skeleton/ui/C_TRIBE_Screen_Options_625F80.h.
// This TU carries the 11 byte-verified methods. Only the virtual slot used by
// 0x4A0BB0 (+0x34) is declared here; data fields start after the vptr.
#pragma once

#include "Function.hpp"

// Object reached through the node chain walked by 0x4A2280/0x4A22D0. Slot
// +0xE0 (index 56) and +0xEC (index 59) are the ones those loops dispatch.
// Subobject reached through [C_TRIBE_Screen_Options+0x20] by 0x4A0C60.
class TField20Obj {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    char pad_20[0x38 - 0x20];
    void* field_38;               // +0x38
    void Hook_460660(int a1);     // unresolved callee at 0x460660
    // TDrawArea calls made by panel_ez::draw_background (0x4A2F90).
    int Lock_45FD90(const char* who, int flags);
    void Unlock_45FE10(const char* who);
    void Fill_460180(int* rect, int color);
    void Set_461B40(int v);
    void RemapRect_461B50(int left, int top, int right, int bottom);
    void Bevel6_461760(int x0, int y0, int x1, int y1, unsigned char c0,
                       unsigned char c1, unsigned char c2, unsigned char c3,
                       unsigned char c4, unsigned char c5);
};

class T4A2280Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int v);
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
    virtual int Vt_20(int w, int h);   // +0x50 parent resized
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
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();

    char pad_04[0x24 - 0x04];
    int field_24;                 // +0x24 rect left
    int field_28;                 // +0x28 rect top
    int field_2c;                 // +0x2C rect right
    int field_30;                 // +0x30 rect bottom
    char pad_34[0xe0 - 0x34];
    int field_e0;                 // +0xE0 overlap priority
    void M_4A0530(int a1, int a2, int a3);
};

// Chain node at [this+0x58]: it holds the object pointer at +0x00 and the next
// node at +0x08.
class T4A2280Node {
public:
    T4A2280Obj* field_0;
    char pad_4[4];
    T4A2280Node* field_8;
};

struct R4A0630Target {
    char pad_00[0x18];
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    char pad_20[0x24 - 0x20];
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30
};

// Shared screen input-dispatch target: the 0x4A0CD0 node chain and mouse/key
// fallbacks dispatch this same 87-slot object layout. Only the slots reached by
// the dispatcher are declared with real signatures; the placeholders keep the
// +0x48..+0x88 offsets.
class TInputDisp {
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
    virtual int Vt_18(int a2, unsigned a3, unsigned a4, int a5);   // +0x48
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual int Vt_22(unsigned a4, int a5, int ctrl, int alt, int shift); // +0x58
    virtual int Vt_23(unsigned a4, int a5);                        // +0x5C
    virtual int Vt_24(unsigned a4, int a5);                        // +0x60
    virtual int Vt_25(unsigned a4, int a5);                        // +0x64
    virtual int Vt_26(unsigned a4, int a5);                        // +0x68
    virtual int Vt_27(int x, int y);                               // +0x6C
    virtual int Vt_28(int button, int x, int y, int ctrl, int shift); // +0x70
    virtual int Vt_29(int x, int y, int ctrl, int shift);          // +0x74
    virtual int Vt_30(int button, int x, int y, int ctrl, int shift); // +0x78
    virtual int Vt_31(int button, int x, int y, int ctrl, int shift); // +0x7C
    virtual int Vt_32(unsigned msg, unsigned w, int l);            // +0x80
    virtual void Vt_33();
    virtual int Vt_34(unsigned msg, unsigned w, int l);            // +0x88
};

// Picture objects drawn by panel_ez::draw_background (0x4A2F90).
class T4A2F90Pic {
public:
    int M_51EB90(int* x0, int* y0, int* x1, int* y1, int index);
    void M_51EFF0(TField20Obj* area, int x, int y, int frame, int flags);
};

class T4A2F90Shape {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18 width
    int field_1c;                 // +0x1C height
    void M_460880(TField20Obj* area, int x, int y, int a4, int a5);
};

// Button object created by 0x4A3DE0: 0x2D4 bytes, ctor 0x4AF0E0.
class T4A3DE0Button {
public:
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x2d4 - 0xe0];
    T4A3DE0Button();              // 0x4AF0E0
    int M_4AF2E0(TField20Obj* area, int parent, int x, int y, int w, int h,
                 int a7, int font, int a9, int id);
    void M_4B0EA0(int sound);
    void M_4AF3A0(int text, int c0, int c1, int c2, int a5, int a6);
    void M_4AF510(int a1, int text2);
    void M_4AF930(int n, int c0, int c1, int c2, int c3, int c4, int c5);
    void M_4AF800(int index, int a, int b);
    void M_4AF830(int index, int a, int b);
    void M_4AF490(int a1);        // used by 0x4A4010
    void M_5AED50(int a1);        // used by 0x4A4010/0x4A4270
    void M_4AF4D0(int index, int shape, int frame); // used by 0x4A4010/0x4A4270
};

// Text panel created by 0x4A4600 (0x1A8 bytes, ctor 0x4B9F70) and list panel
// created by 0x4A5230 (0x1CC bytes, ctor 0x4B5950).
class T4A4600Txt;
class T4A5230Lst;

struct TPanelRect {
    int left, top, right, bottom;
};

class C_TRIBE_Screen_Options {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02(TPanelRect r);   // +0x08 set rect
    virtual void slot_03();
    virtual void slot_04(int a1);
    virtual void slot_05();
    virtual void slot_06(int z0, int a1, int a2, int z1, int z2, int a3, int a3b, int a4, int a4b, int z3, int z4, int z5, int z6);
    virtual void slot_07();
    virtual void slot_08(int v);
    virtual void slot_09();
    virtual void slot_10(int a1);   // +0x28, called with 0 by 0x4A2F90
    virtual void slot_11();
    virtual void slot_12();
    virtual void Vat_34(int v);
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual int M_4A0CD0(int a2, unsigned a3, unsigned a4, int a5);  // slot +0x048 input dispatcher
    virtual void slot_19();
    virtual void slot_20(int a1, int a2);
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
    virtual int slot_36(int x, int y, int ctrl, int shift);   // +0x90
    virtual int slot_37(int x, int y, int ctrl, int shift);   // +0x94
    virtual void slot_38();
    virtual int slot_39(int x, int y, int ctrl, int shift);   // +0x9C
    virtual int slot_40(int x, int y, int ctrl, int shift);   // +0xA0
    virtual void slot_41();
    virtual int slot_42(int x, int y, int ctrl, int shift);   // +0xA8
    virtual void slot_43();
    virtual int slot_44(int x, int y, int ctrl, int shift);   // +0xB0
    virtual int slot_45(int x, int y, int ctrl, int shift);   // +0xB4
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual int slot_51(int x, int y);  // +0xCC point-in-panel test
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66(int a1, int a2, int a3, int a4, int a5, int a6,
                         int a7, int a8, int a9, int a10, int a11);
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int* a8, int a9, int a10, int a11, int c1, int c2);
    virtual void slot_72();
    virtual void slot_73();
    virtual void slot_74(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11);

    char pad_04[0x0c - 4];
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C, name pointer set by 0x4A2070
    TField20Obj* field_20;        // +0x20, subobject cleared by 0x4A0C60
    int field_24[4];              // +0x24 swapped by 0x4A0AB0
    int field_34;                 // +0x34
    void* field_38;               // +0x38
    int field_3C;                 // +0x3C, suspended by 0x4A1EA0
    T4A2280Obj* field_40;         // +0x40, subobject toggled by 0x4A07A0
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    void* field_54;                // +0x54 node pointer
    T4A2280Node* field_58;        // +0x58, chain head
    T4A2280Node* field_5C;        // +0x5C, chain tail
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    int field_68;                  // +0x68
    int field_6C;                 // +0x6C
    int field_70;                 // +0x70
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80 mouse enable
    int field_84;                 // +0x84
    int field_88;                 // +0x88 active
    int field_8c;                 // +0x8C
    int field_90;                 // +0x90
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9C;                 // +0x9C
    int field_A0;                 // +0xA0
    int field_A4;                 // +0xA4
    int field_A8;                 // +0xA8
    int field_AC;                 // +0xAC
    int field_B0;                 // +0xB0
    int field_B4;                 // +0xB4
    int field_B8;                 // +0xB8
    int field_BC;                 // +0xBC
    int field_C0;                 // +0xC0
    int field_C4;                 // +0xC4 double-click distance
    int field_C8;                 // +0xC8 mouse-down x
    int field_CC;                 // +0xCC mouse-down y
    int field_D0;                 // +0xD0 mouse-down ctrl
    int field_D4;                 // +0xD4 mouse-down shift
    int field_D8;                 // +0xD8 mouse-down time
    int field_dc;                 // +0xDC error flag, set by 0x4A3DE0
    char pad_E0[0xE8 - 0xE0];
    int field_E8;                 // +0xE8
    int field_EC;                 // +0xEC
    unsigned char field_F0;       // +0xF0 mouse state
    unsigned char field_F1;       // +0xF1 mouse-down button
    char pad_F2[1];               // +0xF2
    unsigned char field_F3;       // +0xF3
    char pad_F4[1];               // +0xF4
    unsigned char field_F5;       // +0xF5
    unsigned char field_F6;       // +0xF6
    unsigned char field_F7;       // +0xF7, cleared by 0x4A0C60
    int field_F8;                 // +0xF8
    int field_FC;                 // +0xFC
    char pad_100[0x208 - 0x100];
    T4A2F90Pic* field_208;        // +0x208 background picture (normal)
    T4A2F90Pic* field_20C;        // +0x20C background picture (alternate)
    char pad_210[0x31C - 0x210];
    int field_31C;                // +0x31C background mode: 0 at pos, 1 centred, 2 tiled
    int field_320;                // +0x320 fill/bevel enable
    int field_324;                // +0x324 bevel enable
    unsigned char field_328[6];   // +0x328 bevel colours
    char pad_32E[0x330 - 0x32E];
    int field_330;                // +0x330 button colour pair 0
    int field_334;                // +0x334
    int field_338;                // +0x338 button colour pair 1
    int field_33C;                // +0x33C
    int field_340;                // +0x340 button colour pair 2
    int field_344;                // +0x344
    int field_348;                // +0x348 text colour pair
    int field_34C;                // +0x34C
    int field_350;                // +0x350 text style
    char pad_354[0x45C - 0x354];
    int field_45C;                // +0x45C button shape (0x4A4010/0x4A4270)
    int field_460;                // +0x460 remap table for the background
    char pad_464[0x468 - 0x464];
    unsigned char field_468;      // +0x468 fill colour (normal)
    unsigned char field_469;      // +0x469 fill colour (alternate)
    char pad_46A[0x478 - 0x46A];
    int field_478;                // +0x478 edit colour pair (0x4A4CE0)
    int field_47C;                // +0x47C
    T4A2F90Shape* field_480;      // +0x480 background shape

    int M_407C00(int a, int b);
    int M_407C10(int a, int b, int c, int d);
    void M_4237A0();
    int M_4364F0(int a, int b);
    int Get_4474F0();
    int Get_447500();
    void Hook_4A1CD0();           // unresolved callee at 0x4A1CD0
    int Hook_4A2140(int a1, void* a2, int a3); // unresolved callee at 0x4A2140
    void M_4A4570(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11);
    void M_4A3D40(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11);
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4A0920(T4A2280Obj* item, T4A2280Obj* skip, int arg);
    void M_4A0780(unsigned char v);
    void M_4A07E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11, int a12, int a13);
    void M_4A0630(int a1, int a2, int a3, int a4);
    void M_4A0890(int a1, int a2, int a3, int a4);
    void M_4A07A0(int v);
    void M_4A0C60();
    void M_4A2280();
    void M_4A22D0();
    void M_4A0AB0(int* a1);
    void M_4A4830(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
    void M_4A0BB0(int v);
    void M_4A2040(int a, int b);
    void Get_4A22F0(int* out);
    void SetF8_4A3410(int a, int b);
    void M_4A2070(char* a1);
    int M_5C6890(int a, int b, int c, int d, int e);
    void DrawBackground_4A2F90(int alt);
    int CreateButton_4A3DE0(int parent, T4A3DE0Button** out, int text, int text2,
                            int x, int y, int w, int h, int style, int font,
                            int id);
    int M_4A4010(int parent, T4A3DE0Button** out, int x, int y, int w, int h,
                 int font, int id);
    int M_4A4270(int parent, T4A3DE0Button** out, int x, int y, int w, int h,
                 int font, int id);
    int M_4A4600(int parent, T4A4600Txt** out, int text, int x, int y, int w,
                 int h, int* fonts, int a9, int a10, int a11, int a12, int a13);
    int M_4A5230(int parent, T4A5230Lst** out, int x, int y, int w, int h,
                 int font);
    char* GetString_4A2180(int id);
    T4A2280Node* Insert_4A0530(T4A2280Node* node, T4A2280Node* at, int after);
    void Unlink_4A05D0(T4A2280Node* node);
    int Resize_4A11F0(int w, int h);
    void SetChildOrder_4A1EA0(T4A2280Obj* child, unsigned char mode, short pos);
    void LoadButtonShape_4A3A50(char* name, int id);
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4A1830(int x, int y, int ctrl, int shift);
    int MouseUp_4A19E0(int button, int x, int y, int ctrl, int shift);
    int Forward_4A1BE0(int a1, int a2, int a3, int a4);
    int CaptureMouse_4A1C70();
    int Contains_4A1D10(int x, int y);
    void SetCurrChild_4A1DD0(class TPanelVt* child);
    int M_4A4CE0(int parent, class T4A4CE0Edit** out, int a3, int a4, int a5,
                 int x, int y, int w, int h, int font, int a11, int a12,
                 int a13);
    int M_4A5480(int parent, class T4A5480Scroll** out,
                 class T4A5480Owner* owner, int a4, int x, int y, int w,
                 int h);
    int M_4A5640(int parent, class T4A5640Scroll** out, int a3, int a4,
                 int a5, int x, int y, int w, int h);
};
