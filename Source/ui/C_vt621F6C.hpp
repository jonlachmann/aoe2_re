// C_vt621F6C — the RGE panel base (vtable 0x621F6C, 61 slots, 0xF8 bytes).
// The authoritative polymorphic class C_vt621F6C (below) is what every panel
// class derives from: C_pnl_btn/edit/inp/lst/pic/scbr/txt directly and panel_ez
// (C_vt622060, ui/C_vt622060.hpp) with the 87-slot screens on top of it.
// The vtable is installed by the constructors at 0x4A0270/0x4A00E0 and reset
// by the destructor path 0x4A03B0. Those constructors (and the 0x4B9F70 pnl_txt
// and 0x4A2370 panel_ez ones) are reconstructed as separate non-virtual
// ctor classes at the end of this header, carrying the function address in
// their names so the VC6 constructor symbols are byte-comparable and the
// vtable install stays a literal store.
#pragma once

#include "Function.hpp"

class C_vt621F6C;

// Panel-side view of the TDrawArea at [panel+0x20] (gfx/TDrawArea.hpp is the
// real class). The panel TUs call it with byte-typed colours and a "who"
// tag pushed either as a string literal or as its guest address, so both
// Lock/Unlock spellings are declared.
class TField20Obj {
public:
    int field_00;                 // +0x00
    void* hwnd_4;                 // +0x04 owner HWND (pnl_edit)
    char pad_08[0x18 - 0x08];
    int field_18;                 // +0x18 width
    int field_1c;                 // +0x1C height
    char pad_20[0x28 - 0x20];
    int clip_28;                  // +0x28..+0x34 clip rect
    int clip_2c;
    int clip_30;
    int clip_34;
    void* field_38;               // +0x38 cached DC
    void Hook_460660(int a1);     // SetClipRect_460660
    int Lock_45FD90(const char* who, int flags);
    int Lock_45FD90(int who, int flags);
    void Unlock_45FE10(const char* who);
    void Unlock_45FE10(int who);
    int GetDC_45FE50(int who);
    int GetDC_45FE50(const char* who);
    void ReleaseDC_45FEA0(int who);
    void ReleaseDC_45FEA0(const char* who);
    void Fill_460180(int* rect, int color);
    void Blt_460880(TField20Obj* dst, int x, int y, int* rect, int trans);
    void SetPixel_460F20(int x, int y, unsigned char color);
    void SetClipBounds_460740(int left, int top, int right, int bottom);
    void FrameRect_461130(int x0, int y0, int x1, int y1, unsigned char color);
    void HLine_461370(int x, int y, int len, int color);
    void HLine_461370(int x, int y, int len, unsigned char color);
    void VLine_461400(int x, int y, int len, int color);
    void VLine_461400(int x, int y, int len, unsigned char color);
    void FillRect_461490(int x0, int y0, int x1, int y1, unsigned char color);
    void Bevel2_461590(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1);
    void Bevel3_461640(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3);
    void Bevel6_461760(int x0, int y0, int x1, int y1, unsigned char c0,
                       unsigned char c1, unsigned char c2, unsigned char c3,
                       unsigned char c4, unsigned char c5);
    void Bevel3_461900(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3);
    void Bevel6_4619E0(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5);
    void Set_461B40(int v);
    void RemapRect_461B50(int left, int top, int right, int bottom);
};

// Child-chain node (0xC bytes, 0x4A0460): head at [panel+0x58] walked via
// +0x08, tail at [panel+0x5C] walked back via +0x04.
class T4A2280Node {
public:
    C_vt621F6C* field_0;          // +0x00 panel
    T4A2280Node* field_4;         // +0x04 prev
    T4A2280Node* field_8;         // +0x08 next
};

struct TPanelRect {
    int left, top, right, bottom;
};

// C_vt621F6C — the RGE panel base ("TPanel"): vtable 0x621F6C, 61 slots,
// 0xF8 bytes. Every pnl_* class (btn/edit/inp/lst/msg/pic/scbr/txt) and
// panel_ez (0x622060, base of the 87-slot screens such as
// C_TRIBE_Screen_Options) derives from it. Slot names carry the base
// implementation address where it is known; derived overrides are written as
// plain address-named members (match.py finds bodies by the _ADDR suffix), so
// virtual calls go through these base names.
class T4A05D0Node;   // TU-local view in ui/C_vt621F6C.cpp
class C_vt621F6C {
public:
    virtual void slot_00();                                          // +0x00 scalar dtor
    virtual void slot_01();
    virtual void slot02_4A0750(TPanelRect r);                        // +0x08 set rect (l,t,r,b)
    virtual void slot_03(int x, int y, int w, int h);                // +0x0C set position/size
    virtual void slot_04(int a1);
    virtual void slot_05(int active);                                // +0x14 set active (0x4A07A0)
    virtual void slot_06(int z0, int a1, int a2, int z1, int z2, int a3, int a3b, int a4, int a4b, int z3, int z4, int z5, int z6);
    virtual void slot_07(int a1, int a2, int a3, int a4);           // +0x1C (0x4A0890)
    virtual int slot_08(int v);                                      // +0x20 set redraw
    virtual void slot_09();
    virtual void slot_10(int a1);                                    // +0x28 pre-draw
    virtual void slot_11();                                          // +0x2C post-draw
    virtual void slot_12();                                          // +0x30 draw
    virtual void DrawBackground_34(int* rect);                       // +0x34
    virtual void slot_14(int dx, int dy, int* rect);                 // +0x38 draw offset into rect (0x4A0B10)
    virtual void DrawBackground_3C(int* rect);                       // +0x3C
    virtual void slot_16();
    virtual void slot_17();
    virtual int M_4A0CD0(int a2, unsigned a3, unsigned a4, int a5);  // +0x48 input dispatcher
    virtual int slot_19();
    virtual int slot_20(int w, int h);                               // +0x50 resize (0x4A11F0)
    virtual void slot_21();
    virtual int slot_22(unsigned a4, int a5, int alt, int ctrl, int shift); // +0x58 key
    virtual int slot_23(unsigned a4, int a5);                        // +0x5C char
    virtual int slot_24(unsigned a4, int a5);                        // +0x60 WM_COMMAND
    virtual int slot_25(unsigned a4, int a5);                        // +0x64 WM_USER
    virtual int slot_26(unsigned a4, int a5);                        // +0x68 WM_TIMER
    virtual int slot_27(int x, int y);                               // +0x6C
    virtual int slot_28(char button, int x, int y, int ctrl, int shift); // +0x70 mouse down
    virtual int slot_29(int x, int y, int ctrl, int shift);          // +0x74 mouse move
    virtual int slot_30(int button, int x, int y, int ctrl, int shift); // +0x78 mouse up
    virtual int slot_31(char button, int x, int y, int ctrl, int shift); // +0x7C double click
    virtual int slot_32(unsigned msg, unsigned w, int l);            // +0x80 wheel
    virtual int slot_33(int a1, int a2, int a3);                     // +0x84
    virtual int slot_34(unsigned msg, unsigned w, int l);            // +0x88
    virtual int slot_35(unsigned msg, unsigned w, int l);            // +0x8C
    virtual int slot_36(int x, int y, int ctrl, int shift);          // +0x90
    virtual int slot_37(int x, int y, int ctrl, int shift);          // +0x94
    virtual void slot_38(int a, int b, int c, int d);                // +0x98
    virtual int slot_39(int x, int y, int ctrl, int shift);          // +0x9C
    virtual int slot_40(int x, int y, int ctrl, int shift);          // +0xA0
    virtual int slot_41(int x, int y, int ctrl, int shift);          // +0xA4 left double click
    virtual int slot_42(int x, int y, int ctrl, int shift);          // +0xA8
    virtual void slot_43(int a, int b, int c, int d);                // +0xAC
    virtual int slot_44(int x, int y, int ctrl, int shift);          // +0xB0
    virtual int slot_45(int x, int y, int ctrl, int shift);          // +0xB4
    virtual int slot_46(int x, int y, int ctrl, int shift);          // +0xB8 right double click
    virtual int slot_47(unsigned a4, int a5, int alt, int ctrl, int shift); // +0xBC own key handler
    virtual int slot_48(unsigned a4, int a5);                        // +0xC0 own char handler
    virtual int slot_49(C_vt621F6C* who, int code, int id1, int id2); // +0xC4 child notify
    virtual void slot_50();
    virtual int slot_51(int x, int y);                               // +0xCC point-in-panel test
    virtual void slot_52(int on);                                    // +0xD0 focus
    virtual void slot_53(C_vt621F6C* prev, C_vt621F6C* next);        // +0xD4 tab links
    virtual void slot54_4A1FF0(C_vt621F6C** list, short n);        // +0xD8 link a tab ring
    virtual unsigned char slot_55(char** text, int* id, int x, int y); // +0xDC help text at point (0x4A21D0)
    virtual void slot_56();
    virtual int slot_57();                                           // +0xE4 all children ok (0x4A22A0)
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();

    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    int field_1c;                 // +0x1C name pointer set by 0x4A2070
    TField20Obj* field_20;        // +0x20 draw area
    int field_24[4];              // +0x24 panel rect, swapped by 0x4A0AB0
    int field_34;                 // +0x34
    int field_38;                 // +0x38 redraw state (2 = full)
    int field_3c;                 // +0x3C suspended by 0x4A1EA0
    C_vt621F6C* field_40;         // +0x40 parent panel
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    T4A2280Node* field_54;        // +0x54 own node in the parent chain
    T4A2280Node* field_58;        // +0x58 child chain head
    T4A2280Node* field_5c;        // +0x5C child chain tail
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    int field_68;                 // +0x68
    int field_6c;                 // +0x6C active
    int field_70;                 // +0x70 visible
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80 mouse enable
    int field_84;                 // +0x84
    int field_88;                 // +0x88 active
    int field_8c;                 // +0x8C clip region
    int field_90;                 // +0x90
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
    int field_a0;                 // +0xA0
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int field_c0;                 // +0xC0 hold threshold (default 0xFA)
    int field_c4;                 // +0xC4 double-click distance
    int field_c8;                 // +0xC8 mouse-down x
    int field_cc;                 // +0xCC mouse-down y
    int field_d0;                 // +0xD0 mouse-down ctrl
    int field_d4;                 // +0xD4 mouse-down shift
    int field_d8;                 // +0xD8 mouse-down time
    int field_dc;                 // +0xDC error flag
    int field_e0;                 // +0xE0 child overlap/z priority (0x4A0920, 0x4A1EA0)
    int field_e4;                 // +0xE4
    int field_e8;                 // +0xE8 (default -1)
    int field_ec;                 // +0xEC (default -1)
    unsigned char field_f0;       // +0xF0 mouse state
    unsigned char field_f1;       // +0xF1 mouse-down button
    unsigned char field_f2;       // +0xF2 panel kind
    unsigned char field_f3;       // +0xF3 background colour
    unsigned char field_f4;       // +0xF4
    unsigned char field_f5;       // +0xF5
    unsigned char field_f6;       // +0xF6
    unsigned char field_f7;       // +0xF7 cleared by 0x4A0C60
    // sizeof == 0xF8

    void Hook_4A0270();           // the base ctor 0x4A0270 called as a plain method
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    T4A2280Node* Insert_4A0530(T4A2280Node* node, T4A2280Node* at, int after);
    void Unlink_4A05D0(T4A2280Node* node);
    void M_4A0630(int a1, int a2, int a3, int a4);
    void M_4A0780(unsigned char v);
    void M_4A07A0(int v);
    void M_4A07E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11, int a12, int a13);
    void M_4A0890(int a1, int a2, int a3, int a4);
    void Hook_4A08C0(int a1);     // slot 8 body (set redraw)
    void M_4A0920(C_vt621F6C* item, C_vt621F6C* skip, int arg);
    void Draw_4A0A50();           // slot 12 (draw) base body
    void M_4A0AB0(int* a1);
    void M_4A0B10(int dx, int dy, int* rect); // slot +0x38: draw offset into rect
    void M_4A0BB0(int* rect);       // draw background with +0xF6 set
    void M_4A0BE0(int dx, int dy, int* rect); // slot +0x40: 0x4A0B10 with +0xF6 set
    void M_4A0C60();
    void M_4A0C90();              // slot +0x44: present + ValidateRect the +0x24 rect
    int M_5C07A0();                // tiny COMDAT getter: returns [this+0x14]
    int M_47DA00();                // tiny COMDAT getter: returns [this+0x0C] (x)
    int M_49F620();                // tiny COMDAT getter: returns [this+0x10] (y)
    int M_5C05A0();                // tiny COMDAT getter: returns [this+0x18] (height)
    void* M_460650();              // tiny COMDAT getter: returns [this+0x20] (draw area)
    int M_4A1160();               // hold-repeat tick + child slot-19 scan (body in ui/C_pnl_pic.cpp)
    int Resize_4A11F0(int w, int h);
    int Key_4A1500(unsigned a4, int a5, int alt, int ctrl, int shift); // slot +0x58
    int Char_4A15B0(unsigned a4, int a5); // slot +0x5C (char)
    int M_4A1600(unsigned msg, unsigned w, int l); // slot +0x88
    int M_4A1660(unsigned msg, unsigned w, int l); // slot +0x80
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4A1830(int x, int y, int ctrl, int shift);
    int MouseUp_4A19E0(int button, int x, int y, int ctrl, int shift);
    int DblClick_4A1AF0(char button, int x, int y, int ctrl, int shift); // slot +0x7C
    int Forward_4A1BE0(C_vt621F6C* who, int code, int id1, int id2);
    int CaptureMouse_4A1C70();
    void Hook_4A1CD0();           // release capture
    void Focus_4A1E20(int on);    // slot +0xD0 base body (focus)
    int Contains_4A1D10(int x, int y);
    int M_4A1D50(int x, int y, void* rect); // unresolved callee at 0x4A1D50
    void SetCurrChild_4A1DD0(C_vt621F6C* child);
    void SetChildOrder_4A1EA0(C_vt621F6C* child, unsigned char mode, short pos);
    void M_4A2040(int a, int b);
    void M_4A2070(char* a1);
    int Hook_4A2140(int a1, void* a2, int a3); // string lookup, unresolved callee at 0x4A2140
    char* GetString_4A2180(int id);
    void SetHelp_4A21B0(int id, int a2);   // help string id (+0xE8)
    unsigned char HelpAt_4A21D0(char** text, int* id, int x, int y); // slot +0xDC
    void M_4A2280();
    int AllOk_4A22A0();           // slot +0xE4
    void M_4A22D0();
    void Get_4A22F0(int* out);
    int M_4A2320(int x, int y, int* a3, int* a4, int a5, int* a6, char* a7, int a8); // slot +0xF0
    C_vt621F6C* D_4A0250(int flags);   // 0x4A0250 scalar deleting dtor
    void M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3);
    void M_4A05D0(T4A05D0Node* node);
};

class C_vt621F6C_4A0270 {
public:
    int field_00;                  // +0x00 vtable word (raw, no virtual decl)
    int field_04;                  // +0x04
    int field_08;                  // +0x08
    int field_0c;                  // +0x0C
    int field_10;                  // +0x10
    int field_14;                  // +0x14
    int field_18;                  // +0x18
    int field_1c;                  // +0x1C
    int field_20;                  // +0x20
    char pad_24[0x34 - 0x24];
    int field_34;                  // +0x34
    int field_38;                  // +0x38 default 2
    int field_3c;                  // +0x3C
    int field_40;                  // +0x40
    int field_44;                  // +0x44
    int field_48;                  // +0x48
    int field_4c;                  // +0x4C
    int field_50;                  // +0x50
    int field_54;                  // +0x54
    int field_58;                  // +0x58
    int field_5c;                  // +0x5C
    int field_60;                  // +0x60
    int field_64;                  // +0x64
    int field_68;                  // +0x68
    int field_6c;                  // +0x6C default 1
    int field_70;                  // +0x70
    int field_74;                  // +0x74
    int field_78;                  // +0x78
    int field_7c;                  // +0x7C default 1
    int field_80;                  // +0x80 default 1
    char pad_84[0x88 - 0x84];
    int field_88;                  // +0x88 default 1
    int field_8c;                  // +0x8C
    int field_90;                  // +0x90
    int field_94;                  // +0x94
    int field_98;                  // +0x98
    int field_9c;                  // +0x9C
    int field_a0;                  // +0xA0
    int field_a4;                  // +0xA4
    int field_a8;                  // +0xA8
    int field_ac;                  // +0xAC
    int field_b0;                  // +0xB0
    int field_b4;                  // +0xB4
    int field_b8;                  // +0xB8
    int field_bc;                  // +0xBC
    int field_c0;                  // +0xC0 default 0xFA
    int field_c4;                  // +0xC4
    int field_c8;                  // +0xC8
    int field_cc;                  // +0xCC
    int field_d0;                  // +0xD0
    int field_d4;                  // +0xD4
    int field_d8;                  // +0xD8
    int field_dc;                  // +0xDC
    int field_e0;                  // +0xE0
    int field_e4;                  // +0xE4
    int field_e8;                  // +0xE8 default -1
    int field_ec;                  // +0xEC default -1
    unsigned char field_f0;        // +0xF0
    unsigned char field_f1;        // +0xF1
    unsigned char field_f2;        // +0xF2
    unsigned char field_f3;        // +0xF3
    unsigned char field_f4;        // +0xF4
    unsigned char field_f5;        // +0xF5
    unsigned char field_f6;        // +0xF6

    C_vt621F6C_4A0270();
};

// C_pnl_txt_4B9F70 — the C_pnl_txt constructor at 0x4B9F70. It derives from the
// 0x621F6C base object, calls the base ctor at 0x4A0270, extends the layout from
// +0xF8 to +0x1A4, then installs the C_pnl_txt vtable 0x623318 at +0.
// The reconstruction class carries the ctor address in its name so the VC6
// constructor symbol is byte-comparable.
class C_pnl_txt_4B9F70 : public C_vt621F6C_4A0270 {
public:
    int field_f8;                  // +0xF8
    short field_fc;                // +0xFC
    short field_fe;                // +0xFE
    short field_100;               // +0x100
    short field_102;               // +0x102
    short field_104;               // +0x104
    short field_106;               // +0x106
    int field_108;                 // +0x108
    int field_10c;                 // +0x10C
    int field_110;                 // +0x110
    int field_114;                 // +0x114
    int field_118;                 // +0x118
    int field_11c;                 // +0x11C
    int field_120;                 // +0x120
    int field_124;                 // +0x124
    int field_128;                 // +0x128 default 7
    int field_12c;                 // +0x12C
    int field_130;                 // +0x130 default 2
    int field_134;                 // +0x134 default 2
    int field_138;                 // +0x138 default 0xFFFFFF
    int field_13c;                 // +0x13C
    int field_140;                 // +0x140 default 0xFFFF
    int field_144;                 // +0x144
    int field_148;                 // +0x148
    int field_14c;                 // +0x14C
    short field_150;               // +0x150
    int field_154;                 // +0x154
    int field_158;                 // +0x158
    int field_15c;                 // +0x15C
    short field_160;               // +0x160
    short field_162;               // +0x162
    int field_164;                 // +0x164
    unsigned char field_168;       // +0x168 default 0xFF
    char pad_169[0x16c - 0x169];
    int field_16c;                 // +0x16C
    unsigned char field_170;       // +0x170
    char pad_171[0x174 - 0x171];
    int field_174;                 // +0x174
    int field_178;                 // +0x178
    int field_17c;                 // +0x17C
    int field_180;                 // +0x180
    int field_184;                 // +0x184
    int field_188;                 // +0x188
    unsigned char field_18c;       // +0x18C
    unsigned char field_18d;       // +0x18D
    unsigned char field_18e;       // +0x18E
    unsigned char field_18f;       // +0x18F
    unsigned char field_190;       // +0x190
    unsigned char field_191;       // +0x191
    char pad_192[0x194 - 0x192];
    int field_194;                 // +0x194
    int field_198;                 // +0x198
    int field_19c;                 // +0x19C
    char pad_1a0[0x1a4 - 0x1a0];
    int field_1a4;                 // +0x1A4

    C_pnl_txt_4B9F70();
};

// C_vt621F6C_4A00E0 — the one-argument base ctor at 0x4A00E0. Same 0x621F6C
// object layout as the default ctor, plus the +0x84 word and the +0xF7 byte
// that this ctor initializes, and the a1 name passed to M_4A2070.
class C_vt621F6C_4A00E0 {
public:
    int field_00;                  // +0x00 vtable word (raw, no virtual decl)
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;                  // name buffer pointer checked at the end
    int field_20;
    char pad_24[0x34 - 0x24];
    int field_34;
    int field_38;                  // default 2
    int field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    int field_5c;
    int field_60;
    int field_64;
    int field_68;
    int field_6c;                  // default 1
    int field_70;
    int field_74;
    int field_78;
    int field_7c;                  // default 1
    int field_80;                  // default 1
    int field_84;
    int field_88;                  // default 1
    int field_8c;
    int field_90;
    int field_94;
    int field_98;
    int field_9c;
    int field_a0;
    int field_a4;
    int field_a8;
    int field_ac;
    int field_b0;
    int field_b4;
    int field_b8;
    int field_bc;
    int field_c0;                  // default 0xFA
    int field_c4;
    int field_c8;
    int field_cc;
    int field_d0;
    int field_d4;
    int field_d8;
    int field_dc;
    int field_e0;
    int field_e4;
    int field_e8;                  // default -1
    int field_ec;                  // default -1
    unsigned char field_f0;
    unsigned char field_f1;
    unsigned char field_f2;
    unsigned char field_f3;
    unsigned char field_f4;
    unsigned char field_f5;
    unsigned char field_f6;
    unsigned char field_f7;

    C_vt621F6C_4A00E0(char* a1);
    ~C_vt621F6C_4A00E0();          // declared so derived ctors emit base-unwind EH
};

// C_vt622060_4A2370 — the constructor at 0x4A2370 for the 0x622060-vtable
// object. It derives from the one-argument 0x621F6C base object, forwards its
// argument to the base ctor at 0x4A00E0, installs the derived vtable word at
// +0 and runs the 0x4A2AC0 setup. The reconstruction class is non-virtual so the
// vtable install stays a literal store, and carries the ctor address for the
// VC6 constructor mangling.
class C_vt622060_4A2370 : public C_vt621F6C_4A00E0 {
public:
    C_vt622060_4A2370(char* a1);
};

// S4A1E50 - per-function view of the panel base (body in ui/C_vt621F6C.cpp).
class S4A1E50 {
public:
    char pad_00[0x40];
    void* field_40;               // +0x40 subobject
    char pad_44[0xe0 - 0x44];
    int field_e0;                 // +0xE0 mapped value
    void M_4A1E50(int a1, short a2);
};

// S4A2100 - per-function view of the panel base (body in ui/C_vt621F6C.cpp).
class S4A2100 {
public:
    char pad_00[0xe8];
    int field_e8;
    int field_ec;
    char pad_f0[0xf8 - 0xf0];
    int field_f8;
    int field_fc;
    void SetE8_4A21B0(int a, int b);
    void SetF8_4A3410(int a, int b);
};

// T4A5C10 - per-function view of the panel base (body in ui/C_vt621F6C.cpp).
class T4A5C10 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);   // +0x20 palette/rect refresh
    void* Other_4A5C10(int a2);
};
