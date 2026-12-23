// TPanel — the RGE panel base (vtable 0x621F6C, 61 slots, 0xF8 bytes).
// The authoritative polymorphic class TPanel (below) is what every panel
// class derives from: TButtonPanel/edit/inp/lst/pic/scbr/txt directly and panel_ez
// (TEasy_Panel, ui/C_vt622060.hpp) with the 87-slot screens on top of it.
// The vtable is installed by the constructors at 0x4A0270/0x4A00E0 and reset
// by the destructor path 0x4A03B0. Those constructors (and the 0x4B9F70 pnl_txt
// and 0x4A2370 panel_ez ones) are reconstructed as separate non-virtual
// ctor classes at the end of this header, carrying the function address in
// their names so the VC6 constructor symbols are byte-comparable and the
// vtable install stays a literal store.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TPanel;

#include "ui/TField20Obj.hpp"   // panel-side view of the [panel+0x20] draw area

// Child-chain node (0xC bytes, 0x4A0460): head at [panel+0x58] walked via
// +0x08, tail at [panel+0x5C] walked back via +0x04.
class T4A2280Node {
public:
    TPanel* panel_0;          // +0x00 panel
    T4A2280Node* prev_4;         // +0x04 prev
    T4A2280Node* next_8;         // +0x08 next
};

#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

// TPanel — the RGE panel base ("TPanel"): vtable 0x621F6C, 61 slots,
// 0xF8 bytes. Every pnl_* class (btn/edit/inp/lst/msg/pic/scbr/txt) and
// panel_ez (0x622060, base of the 87-slot screens such as
// TRIBE_Screen_Options) derives from it. Slot names carry the base
// implementation address where it is known; derived overrides are written as
// plain address-named members (match.py finds bodies by the _ADDR suffix), so
// virtual calls go through these base names.
class T4A2280Node;   // TU-local view in ui/C_vt621F6C.cpp
// engine: TPanel (field roles from 0x4A00E0/0x4A0630/0x4A1C70/0x4A1DD0/0x4A2040)
// vtable 0x621F6C (was C_vt621F6C)
class TPanel {
public:
    virtual void Delete_00();                                          // +0x00 scalar dtor
    virtual void Setup_04();
    virtual void slot02_4A0750(TRect r);                        // +0x08 set rect (l,t,r,b)
    virtual void SetPosSize_0C(int x, int y, int w, int h);                // +0x0C set position/size
    virtual void SetColor_10(unsigned char a1);
    virtual void SetActive_14(int active);                                // +0x14 set active (0x4A07A0)
    virtual void SetPositioning_18(int z0, int a1, PTRINT a2, int z1, int z2, int a3, int a3b, int a4, int a4b, PTRINT z3, PTRINT z4, PTRINT z5, PTRINT z6);
    virtual void SetFixedPos_1C(int a1, PTRINT a2, int a3, int a4);           // +0x1C (0x4A0890)
    virtual int SetRedraw_20(int v);                                      // +0x20 set redraw
    virtual void RedrawOverlaps_24(TPanel* item, TPanel* skip, int arg); // +0x24 (0x4A0920)
    virtual void BeginDraw_28(int a1);                                    // +0x28 pre-draw
    virtual void EndDraw_2C();                                          // +0x2C post-draw
    virtual void Draw_30();                                          // +0x30 draw
    virtual void DrawBackground_34(int* rect);                       // +0x34
    virtual void DrawOffset_38(int dx, int dy, int* rect);                 // +0x38 draw offset into rect (0x4A0B10)
    virtual void DrawBackground_3C(int* rect);                       // +0x3C
    virtual void DrawOffsetAlt_40();
    virtual void Present_44();
    virtual int HandleMessage_4A0CD0(PTRINT a2, unsigned a3, UPTRINT a4, int a5);  // +0x48 input dispatcher
    virtual int Idle_4C();
    virtual int Resize_50(int w, int h);                               // +0x50 resize (0x4A11F0)
    virtual void Paint_54();
    virtual int Key_58(UPTRINT a4, int a5, int alt, int ctrl, int shift); // +0x58 key
    virtual int Char_5C(UPTRINT a4, short a5);                      // +0x5C char
    virtual int Command_60(UPTRINT a4, int a5);                        // +0x60 WM_COMMAND
    virtual int User_64(UPTRINT a4, int a5);                        // +0x64 WM_USER
    virtual int Timer_68(UPTRINT a4, int a5);                        // +0x68 WM_TIMER
    virtual int Scroll_6C(PTRINT x, int y);                               // +0x6C
    virtual int MouseDown_70(char button, int x, int y, int ctrl, int shift); // +0x70 mouse down
    virtual int MouseMove_74(int x, int y, int ctrl, int shift);          // +0x74 mouse move
    virtual int MouseUp_78(int button, int x, int y, int ctrl, int shift); // +0x78 mouse up
    virtual int DblClick_7C(char button, int x, int y, int ctrl, int shift); // +0x7C double click
    virtual int Wheel_80(unsigned msg, UPTRINT w, int l);            // +0x80 wheel
    virtual int OwnWheel_84(int a1, int a2, int a3);                     // +0x84
    virtual int ExtraButton_88(unsigned msg, UPTRINT w, int l);            // +0x88
    virtual int OwnExtraButton_8C(unsigned msg, unsigned w, int l);            // +0x8C
    virtual int Move_90(int x, int y, int ctrl, int shift);          // +0x90
    virtual int LeftDown_94(int x, int y, int ctrl, int shift);          // +0x94
    virtual void LeftHold_98(int a, int b, int c, int d);                // +0x98
    virtual int LeftDrag_9C(int x, int y, int ctrl, int shift);          // +0x9C
    virtual int LeftUp_A0(int x, int y, int ctrl, int shift);          // +0xA0
    virtual int LeftDblClick_A4(int x, int y, int ctrl, int shift);          // +0xA4 left double click
    virtual int RightDown_A8(int x, int y, int ctrl, int shift);          // +0xA8
    virtual void RightHold_AC(int a, int b, int c, int d);                // +0xAC
    virtual int RightDrag_B0(int x, int y, int ctrl, int shift);          // +0xB0
    virtual int RightUp_B4(int x, int y, int ctrl, int shift);          // +0xB4
    virtual int RightDblClick_B8(int x, int y, int ctrl, int shift);          // +0xB8 right double click
    virtual int OwnKey_BC(unsigned a4, int a5, int alt, int ctrl, int shift); // +0xBC own key handler
    virtual int OwnChar_C0(unsigned a4, short a5);                      // +0xC0 own char handler
    virtual int Notify_C4(TPanel* who, int code, int id1, int id2); // +0xC4 child notify
    virtual void GetRect_C8();
    virtual int Contains_CC(int x, int y);                               // +0xCC point-in-panel test
    virtual void SetFocus_D0(int on);                                    // +0xD0 focus
    virtual void SetTabLinks_D4(TPanel* prev, TPanel* next);        // +0xD4 tab links
    virtual void slot54_4A1FF0(TPanel** list, short n);        // +0xD8 link a tab ring
    virtual unsigned char HelpAt_DC(char** text, int* id, int x, int y); // +0xDC help text at point (0x4A21D0)
    virtual void slot_56();
    virtual int AllOk_E4();                                           // +0xE4 all children ok (0x4A22A0)
    virtual void slot_58();
    virtual void slot_59();
    virtual void QueryPoint_F0();

    PTRINT prev_panel_04;                 // +0x04
    int prev_modal_08;                 // +0x08
    int x_0c;                 // +0x0C x
    int y_10;                 // +0x10 y
    int width_14;                 // +0x14 width
    int height_18;                 // +0x18 height
    char* name_1c;                 // +0x1C name pointer set by 0x4A2070
    TDrawArea* render_area_20;        // +0x20 draw area
    int clip_rect_24[4];              // +0x24 panel rect, swapped by 0x4A0AB0
    int position_mode_34;                 // +0x34
    int need_redraw_38;                 // +0x38 redraw state (2 = full)
    TPanel* curr_child_3c;               // +0x3C suspended by 0x4A1EA0
    TPanel* parent_40;         // +0x40 parent panel
    PTRINT left_border_44;                 // +0x44
    PTRINT top_border_48;                 // +0x48
    PTRINT right_border_4c;                 // +0x4C
    PTRINT bottom_border_50;                 // +0x50
    T4A2280Node* node_54;        // +0x54 own node in the parent chain
    T4A2280Node* first_child_58;        // +0x58 child chain head
    T4A2280Node* last_child_5c;        // +0x5C child chain tail
    PTRINT tab_prev_60;                 // +0x60
    PTRINT tab_next_64;                 // +0x64
    int mouse_captured_68;                 // +0x68
    int active_6c;                 // +0x6C active
    int visible_70;                 // +0x70 visible
    int tab_stop_74;                 // +0x74
    int have_focus_78;                 // +0x78
    int overlap_children_7c;                 // +0x7C
    int handle_mouse_80;                 // +0x80 mouse enable
    int just_drawn_84;                 // +0x84
    int active_88;                 // +0x88 active
    PTRINT clip_rgn_8c;                 // +0x8C clip region
    int rect_l_90;                 // +0x90
    int rect_t_94;                 // +0x94
    int rect_r_98;                 // +0x98
    int rect_b_9c;                 // +0x9C
    int field_a0;                 // +0xA0
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int hold_interval_c0;                 // +0xC0 hold threshold (default 0xFA)
    int move_tolerance_c4;                 // +0xC4 double-click distance
    int down_x_c8;                 // +0xC8 mouse-down x
    int down_y_cc;                 // +0xCC mouse-down y
    int down_ctrl_d0;                 // +0xD0 mouse-down ctrl
    int down_shift_d4;                 // +0xD4 mouse-down shift
    int down_time_d8;                 // +0xD8 mouse-down time
    int error_dc;                 // +0xDC error flag
    int z_order_e0;                 // +0xE0 child overlap/z priority (0x4A0920, 0x4A1EA0)
    int field_e4;                 // +0xE4
    int help_string_e8;                 // +0xE8 (default -1)
    int help_page_ec;                 // +0xEC (default -1)
    unsigned char mouse_action_f0;       // +0xF0 mouse state
    unsigned char down_button_f1;       // +0xF1 mouse-down button
    unsigned char panel_type_f2;       // +0xF2 panel kind
    unsigned char color_f3;       // +0xF3 background colour
    unsigned char fill_bg_f4;       // +0xF4
    unsigned char clip_to_parent_f5;       // +0xF5
    unsigned char draw_rect2_f6;       // +0xF6
    unsigned char need_restore_f7;       // +0xF7 cleared by 0x4A0C60
    // sizeof == 0xF8

    void Hook_4A0270();           // the base ctor 0x4A0270 called as a plain method
    int Setup_4A0460(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7);
    T4A2280Node* Insert_4A0530(T4A2280Node* node, T4A2280Node* at, int after);
    void Unlink_4A05D0(T4A2280Node* node);
    void SetPosSize_4A0630(int a1, int a2, int a3, int a4);
    void SetColor_4A0780(unsigned char v);
    void SetActive_4A07A0(int v);
    void SetPositioning_4A07E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11, int a12, int a13);
    void SetFixedPos_4A0890(int a1, int a2, int a3, int a4);
    void Hook_4A08C0(int a1);     // slot 8 body (set redraw)
    void RedrawOverlaps_4A0920(TPanel* item, TPanel* skip, int arg);
    void Draw_4A0A50();           // slot 12 (draw) base body
    void DrawRect_4A0AB0(int* a1);
    void DrawOffset_4A0B10(int dx, int dy, int* rect); // slot +0x38: draw offset into rect
    void DrawBackground_4A0BB0(int* rect);       // draw background with +0xF6 set
    void DrawOffsetAlt_4A0BE0(int dx, int dy, int* rect); // slot +0x40: 0x4A0B10 with +0xF6 set
    void EndDraw_4A0C60();
    void Present_4A0C90();              // slot +0x44: present + ValidateRect the +0x24 rect
    int GetWidth_5C07A0();                // tiny COMDAT getter: returns [this+0x14]
    int GetX_47DA00();                // tiny COMDAT getter: returns [this+0x0C] (x)
    PTRINT GetY_49F620();                // tiny COMDAT getter: returns [this+0x10] (y)
    int GetHeight_5C05A0();                // tiny COMDAT getter: returns [this+0x18] (height)
    void* GetRenderArea_460650();              // tiny COMDAT getter: returns [this+0x20] (draw area)
    int Idle_4A1160();               // hold-repeat tick + child slot-19 scan (body in ui/C_pnl_pic.cpp)
    int Resize_4A11F0(int w, int h);
    int Key_4A1500(unsigned a4, int a5, int alt, int ctrl, int shift); // slot +0x58
    int Char_4A15B0(unsigned a4, short a5); // slot +0x5C (char)
    int ExtraButton_4A1600(unsigned msg, unsigned w, int l); // slot +0x88
    int Wheel_4A1660(unsigned msg, unsigned w, int l); // slot +0x80
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4A1830(int x, int y, int ctrl, int shift);
    int MouseUp_4A19E0(int button, int x, int y, int ctrl, int shift);
    int DblClick_4A1AF0(char button, int x, int y, int ctrl, int shift); // slot +0x7C
    int Forward_4A1BE0(TPanel* who, int code, int id1, int id2);
    int CaptureMouse_4A1C70();
    void Hook_4A1CD0();           // release capture
    void Focus_4A1E20(int on);    // slot +0xD0 base body (focus)
    int Contains_4A1D10(int x, int y);
    int M_4A1D50(int x, int y, void* rect); // unresolved callee at 0x4A1D50
    int Clamp_4A1D80(int* x, int* y);       // 0x4A1D80 clamp inside the +0x24 rect
    void SetCurrChild_4A1DD0(TPanel* child);
    void SetChildOrder_4A1EA0(TPanel* child, unsigned char mode, short pos);
    void SetTabLinks_4A2040(PTRINT a, PTRINT b);
    void SetName_4A2070(char* a1);
    int Hook_4A2140(int a1, void* a2, int a3); // string lookup, unresolved callee at 0x4A2140
    char* GetString_4A2180(int id);
    void SetHelp_4A21B0(int id, int a2);   // help string id (+0xE8)
    unsigned char HelpAt_4A21D0(char** text, int* id, int x, int y); // slot +0xDC
    void M_4A2280();
    int AllOk_4A22A0();           // slot +0xE4
    void M_4A22D0();
    void Get_4A22F0(int* out);
    int QueryPoint_4A2320(int x, int y, int* a3, int* a4, int a5, int* a6, char* a7, int a8); // slot +0xF0
    TPanel* D_4A0250(int flags);   // 0x4A0250 scalar deleting dtor
    void M_4A0530(T4A2280Node* a1, T4A2280Node* a2, int a3);
    void M_4A05D0(T4A2280Node* node);
    PTRINT Get_4A2060();   // moved from S4A2060 (rename.py)
};

class C_vt621F6C_4A0270 {
public:
    int field_00;                  // +0x00 vtable word (raw, no virtual decl)
    int prev_panel_04;                  // +0x04
    int prev_modal_08;                  // +0x08
    int x_0c;                  // +0x0C
    int y_10;                  // +0x10
    int width_14;                  // +0x14
    int height_18;                  // +0x18
    int name_1c;                  // +0x1C
    int render_area_20;                  // +0x20
    char pad_24[0x34 - 0x24];
    int position_mode_34;                  // +0x34
    int need_redraw_38;                  // +0x38 default 2
    TPanel* curr_child_3c;                // +0x3C
    int parent_40;                  // +0x40
    int left_border_44;                  // +0x44
    int top_border_48;                  // +0x48
    int right_border_4c;                  // +0x4C
    int bottom_border_50;                  // +0x50
    int node_54;                  // +0x54
    int first_child_58;                  // +0x58
    int last_child_5c;                  // +0x5C
    int tab_prev_60;                  // +0x60
    int tab_next_64;                  // +0x64
    int mouse_captured_68;                  // +0x68
    int active_6c;                  // +0x6C default 1
    int visible_70;                  // +0x70
    int tab_stop_74;                  // +0x74
    int have_focus_78;                  // +0x78
    int overlap_children_7c;                  // +0x7C default 1
    int handle_mouse_80;                  // +0x80 default 1
    char pad_84[0x88 - 0x84];
    int active_88;                  // +0x88 default 1
    int clip_rgn_8c;                  // +0x8C
    int rect_l_90;                  // +0x90
    int rect_t_94;                  // +0x94
    int rect_r_98;                  // +0x98
    int rect_b_9c;                  // +0x9C
    int field_a0;                  // +0xA0
    int field_a4;                  // +0xA4
    int field_a8;                  // +0xA8
    int field_ac;                  // +0xAC
    int field_b0;                  // +0xB0
    int field_b4;                  // +0xB4
    int field_b8;                  // +0xB8
    int field_bc;                  // +0xBC
    int hold_interval_c0;                  // +0xC0 default 0xFA
    int move_tolerance_c4;                  // +0xC4
    int down_x_c8;                  // +0xC8
    int down_y_cc;                  // +0xCC
    int down_ctrl_d0;                  // +0xD0
    int down_shift_d4;                  // +0xD4
    int down_time_d8;                  // +0xD8
    int error_dc;                  // +0xDC
    int z_order_e0;                  // +0xE0
    int field_e4;                  // +0xE4
    int help_string_e8;                  // +0xE8 default -1
    int help_page_ec;                  // +0xEC default -1
    unsigned char mouse_action_f0;        // +0xF0
    unsigned char down_button_f1;        // +0xF1
    unsigned char panel_type_f2;        // +0xF2
    unsigned char color_f3;        // +0xF3
    unsigned char fill_bg_f4;        // +0xF4
    unsigned char clip_to_parent_f5;        // +0xF5
    unsigned char draw_rect2_f6;        // +0xF6

    C_vt621F6C_4A0270();
};

// C_pnl_txt_4B9F70 — the TTextPanel constructor at 0x4B9F70. It derives from the
// 0x621F6C base object, calls the base ctor at 0x4A0270, extends the layout from
// +0xF8 to +0x1A4, then installs the TTextPanel vtable 0x623318 at +0.
// The reconstruction class carries the ctor address in its name so the VC6
// constructor symbol is byte-comparable.
class C_pnl_txt_4B9F70 : public C_vt621F6C_4A0270 {
public:
    PTRINT lines_f8;                  // +0xF8
    short lineCount_fc;                // +0xFC
    short visibleLines_fe;                // +0xFE
    short topLine_100;               // +0x100
    short bottomLine_102;               // +0x102
    short curLine_104;               // +0x104
    short field_106;               // +0x106
    PTRINT font_108;                 // +0x108
    int field_10c;                 // +0x10C
    int field_110;                 // +0x110
    int field_114;                 // +0x114
    PTRINT field_118;                 // +0x118
    int lineHeight_11c;                 // +0x11C
    int field_120;                 // +0x120
    int field_124;                 // +0x124
    int field_128;                 // +0x128 default 7
    int field_12c;                 // +0x12C
    int field_130;                 // +0x130 default 2
    int field_134;                 // +0x134 default 2
    int textColor_138;                 // +0x138 default 0xFFFFFF
    int shadowColor_13c;                 // +0x13C
    int field_140;                 // +0x140 default 0xFFFF
    int field_144;                 // +0x144
    PTRINT scrollbar_148;                 // +0x148
    int field_14c;                 // +0x14C
    short field_150;               // +0x150
    int field_154;                 // +0x154
    int field_158;                 // +0x158
    PTRINT bgShape_15c;                 // +0x15C
    short bgTileW_160;               // +0x160
    short bgTileH_162;               // +0x162
    int bgMode_164;                 // +0x164
    unsigned char fillColor_168;       // +0x168 default 0xFF
    char pad_169[0x16c - 0x169];
    int field_16c;                 // +0x16C
    unsigned char frameColor_170;       // +0x170
    char pad_171[0x174 - 0x171];
    int field_174;                 // +0x174
    int field_178;                 // +0x178
    int field_17c;                 // +0x17C
    PTRINT field_180;                 // +0x180
    int field_184;                 // +0x184
    int bevelType_188;                 // +0x188
    unsigned char bevelColor0_18c;       // +0x18C
    unsigned char bevelColor1_18d;       // +0x18D
    unsigned char bevelColor2_18e;       // +0x18E
    unsigned char bevelColor3_18f;       // +0x18F
    unsigned char bevelColor4_190;       // +0x190
    unsigned char bevelColor5_191;       // +0x191
    char pad_192[0x194 - 0x192];
    PTRINT gdiObject_194;                 // +0x194
    int borderWidth_198;                 // +0x198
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
    PTRINT prev_panel_04;
    int prev_modal_08;
    int x_0c;
    int y_10;
    int width_14;
    int height_18;
    PTRINT name_1c;                  // name buffer pointer checked at the end
    PTRINT render_area_20;
    char pad_24[0x34 - 0x24];
    int position_mode_34;
    int need_redraw_38;                  // default 2
    PTRINT curr_child_3c;
    PTRINT parent_40;
    PTRINT left_border_44;
    PTRINT top_border_48;
    PTRINT right_border_4c;
    PTRINT bottom_border_50;
    PTRINT node_54;
    PTRINT first_child_58;
    PTRINT last_child_5c;
    PTRINT tab_prev_60;
    PTRINT tab_next_64;
    int mouse_captured_68;
    int active_6c;                  // default 1
    int visible_70;
    int tab_stop_74;
    int have_focus_78;
    int overlap_children_7c;                  // default 1
    int handle_mouse_80;                  // default 1
    int just_drawn_84;
    int active_88;                  // default 1
    PTRINT clip_rgn_8c;
    int rect_l_90;
    int rect_t_94;
    int rect_r_98;
    int rect_b_9c;
    int field_a0;
    int field_a4;
    int field_a8;
    int field_ac;
    int field_b0;
    int field_b4;
    int field_b8;
    int field_bc;
    int hold_interval_c0;                  // default 0xFA
    int move_tolerance_c4;
    int down_x_c8;
    int down_y_cc;
    int down_ctrl_d0;
    int down_shift_d4;
    int down_time_d8;
    int error_dc;
    int z_order_e0;
    int field_e4;
    int help_string_e8;                  // default -1
    int help_page_ec;                  // default -1
    unsigned char mouse_action_f0;
    unsigned char down_button_f1;
    unsigned char panel_type_f2;
    unsigned char color_f3;
    unsigned char fill_bg_f4;
    unsigned char clip_to_parent_f5;
    unsigned char draw_rect2_f6;
    unsigned char need_restore_f7;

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
    void* parent_40;               // +0x40 subobject
    char pad_44[0xe0 - 0x44];
    int z_order_e0;                 // +0xE0 mapped value
    void M_4A1E50(int a1, short a2);
};

// S4A2100 - per-function view of the panel base (body in ui/C_vt621F6C.cpp).
class S4A2100 {
public:
    char pad_00[0xe8];
    int help_string_e8;
    int help_page_ec;
    char pad_f0[0xf8 - 0xf0];
    int field_f8;
    int field_fc;
    void SetE8_4A21B0(int a, int b);
    void SetF8_4A3410(int a, int b);
};

// T4A5C10 - per-function view of the panel base (body in ui/C_vt621F6C.cpp).
class T4A5C10 {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void Vt_02();
    virtual void SetPosSize_0C();
    virtual void SetColor_10();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void SetFixedPos_1C();
    virtual void SetRedraw_20(int a1);   // +0x20 palette/rect refresh
    void* Other_4A5C10(int a2);
};
