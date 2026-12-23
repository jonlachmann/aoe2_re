// TRIBE_Panel_Button — recovered panel-button class (vtable 0x62B970, 63 slots). The
// declarations preserve every vtable offset so slot calls in the body stay
// byte-exact. Fields begin after the implicit vtable pointer.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TDrawArea;
class C_tpnl_btn_parent;
class C_tpnl_btn_shape;

// Guest objects keep their 32-bit layout in the native matched build, so the
// pointer fields stay 4 bytes there (draw_5A6030 is VC6-only for now).
#if defined(MATCHED_NATIVE)
#define TPNL_BTN_PTR(T) unsigned int
#else
#define TPNL_BTN_PTR(T) T*
#endif

class C_cluster_5207B0;
// engine: tpnl_btn ("tpnl_btn::draw*" asserts in 0x5A6030), a pnl_btn derivative (same layout to +0x2D4)
// vtable 0x62B970 (was C_tpnl_btn)
class TRIBE_Panel_Button {
public:
    virtual void Delete_00();
    virtual void slot_001();
    virtual void slot_002();
    virtual void SetPosSize_0C();
    virtual void slot_004();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void slot_007(int x, int y, int w, int h);  // +0x1C set rect
    virtual void SetRedraw_20(int a1);
    virtual void slot_009();
    virtual void slot_010(int a1);
    virtual void slot_011();
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void slot_016();
    virtual void Present_44();
    virtual void slot_018();
    virtual void slot_019();
    virtual void Resize_50();
    virtual void slot_021();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void slot_027();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void LeftDblClick_A4();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void slot_050();
    virtual int HitTest_CC(int x, int y);         // +0xCC hit test
    virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void slot_054();
    virtual void HelpAt_DC();
    virtual void slot_056();
    virtual void AllOk_E4();
    virtual void slot_058();
    virtual void slot_059();
    virtual int HelpAt_F0(int x, int y, int* a, int* b, int* mode, int* page, char* buf, int len);  // +0xF0
    virtual int HelpAt_F4(int x, int y, int* a, int* b, int* mode, int* page, int* c, char* buf, int len);  // +0xF4
    virtual int HitTest_F8(int x, int y);         // +0xF8

    char pad_04[0x0c - 0x04];      // +0x04..+0x0C
    int x_0c;                   // +0x0C screen x
    int y_10;                  // +0x10 screen y
    void *f_14;  // +0x14
    char pad_18[0x4];
    void *f_1c;  // +0x1C
    TPNL_BTN_PTR(TDrawArea) render_area_20;           // +0x20 render area
    int rect_left_24;                  // +0x24 rect left
    int rect_top_28;                  // +0x28 rect top
    int rect_right_2c;                  // +0x2C rect right
    int rect_bottom_30;                  // +0x30 rect bottom
    char pad_34[0x38 - 0x34];      // +0x34
    int need_redraw_38;                  // +0x38 draw result
    char pad_3c[0x40 - 0x3c];      // +0x3C
    TPNL_BTN_PTR(C_tpnl_btn_parent) parent_40;   // +0x40 parent panel
    void *f_44;  // +0x44
    void *f_48;  // +0x48
    void *f_4c;  // +0x4C
    void *f_50;  // +0x50
    void *f_54;  // +0x54
    void *f_58;  // +0x58
    PTRINT f_5c;  // +0x5C
    char pad_60[0xC];
    int active_6c;                  // +0x6C
    int visible_70;                  // +0x70
    char pad_74[4];                // +0x74
    int have_focus_78;                  // +0x78
    char pad_7c[0x8c - 0x7c];      // +0x7C..+0x8C
    PTRINT font_8c;                  // +0x8C font
    int f_90;  // +0x90
    int f_94;  // +0x94
    int f_98;  // +0x98
    int f_9c;  // +0x9C
    char pad_A0[0x8];
    int f_a8;  // +0xA8
    int f_ac;  // +0xAC
    char pad_B0[0x41];
    char f_f1;  // +0xF1
    char pad_F2[0x3];
    char f_f5;  // +0xF5
    char pad_F6[0x4A];
    int overrideId1_140;                      // +0x140 (0x4E68A0 sets 0x13)
    int overrideId2_144;                      // +0x144 (0x4E68A0 stores the entry word)
    char pad_148[0x14c - 0x148];
    int drawMode_14c;                 // +0x14C
    char pad_150_2[0x4];
    C_cluster_5207B0 *f_154;  // +0x154
    TPNL_BTN_PTR(C_tpnl_btn_shape) shapes_158;   // +0x158 picture shape
    char pad_15c[0x17c - 0x15c];   // +0x15C..+0x17C
    short shapeFrames_17c[9];            // +0x17C per-state picture frame
    short pad_18e;
    int centerShape_190;                 // +0x190
    int shapeX_194;                 // +0x194
    int shapeY_198;                 // +0x198
    int field_19c;                 // +0x19C
    int invertBevel_1a0;                 // +0x1A0
    TPNL_BTN_PTR(char) text1_1a4[9];          // +0x1A4 text line 1
    TPNL_BTN_PTR(char) text2_1c8[9];          // +0x1C8 text line 2
    char pad_1EC[0x14];
    short f_200;  // +0x200
    short curState_202;               // +0x202 current state
    int isDown_204;                 // +0x204 pressed
    char pad_208_2[0x9C];
    int f_2a4;  // +0x2A4
    int hotkey_2a8;                 // +0x2A8 mapped command id (low byte)
    int hotkeyShift_2ac;                 // +0x2AC type flag 0x10000000
    int hotkeyCtrl_2b0;                 // +0x2B0 type flag 0x40000000
    int hotkeyAlt_2b4;                 // +0x2B4 type flag 0x20000000
    char pad_2b8[0x2c8 - 0x2b8];   // +0x2B8..+0x2C8
    int disabled_2c8;                 // +0x2C8
    char pad_2cc[0x2d0 - 0x2cc];   // +0x2CC..+0x2D0
    char rightEnable_2d0;                // +0x2D0
    char pad_2d1[0x2d4 - 0x2d1];   // +0x2D1..+0x2D4
    unsigned char field_2d4;       // +0x2D4
    char pad_2d5[0x2d8 - 0x2d5];   // +0x2D5
    int count_mode_2d8;                 // +0x2D8 count mode
    int count_2dc;                 // +0x2DC count
    int total_2e0;                 // +0x2E0 total (0x5A6720)
    unsigned char field_2e4;       // +0x2E4 (100 = plain pnl_btn draw)
    char pad_2e5[0x2e8 - 0x2e5];   // +0x2E5
    TPNL_BTN_PTR(C_tpnl_btn_shape) bg_shape_2e8;   // +0x2E8 background shape
    int player_color_2ec;                 // +0x2EC player color
    int running_total_2f0;                 // +0x2F0 running total
    char text_2f4[0x100];          // +0x2F4 text buffer (0xFF terminator at +0x3F3)
    int field_3f4;                 // +0x3F4
    int field_3f8;                 // +0x3F8
    char name_3fc[0x5fb - 0x3fc];  // +0x3FC name buffer (0x1FF)
    unsigned char zero_5fb;        // +0x5FB forced terminator
    unsigned char enabled_5fc;       // +0x5FC enabled flag
    unsigned char field_5fd;       // +0x5FD
    unsigned char reset_5fe;       // +0x5FE reset flag
    char pad_5ff[0x600 - 0x5ff];   // +0x5FF..+0x600
    int base_frame_600;                 // +0x600 base value
    char pad_604[0x608 - 0x604];   // +0x604..+0x608
    int tick_count_608;                 // +0x608 tick counter
    unsigned int elapsed_threshold_60c;        // +0x60C elapsed threshold
    unsigned int last_time_610;        // +0x610 last timestamp
    int field_614;                 // +0x614
    int field_618;                 // +0x618
    int field_61c;                 // +0x61C
    int running_total_620;                 // +0x620

    TRIBE_Panel_Button(PTRINT area, PTRINT parent, PTRINT pal, int f0, int f1, int f2, PTRINT shape); // 0x5A5C50
    int Contains_4A1D10(int x, int y);
    int Type_4AFA00();
    int Id_4AFA10();
    int HelpId_4A21A0();
    void Set_48A850(int v);
    void Sound_4B0EA0(int v);
    void SetNotifyIds_4AF4B0(short index, int a, int b);
    void SetHelp_4A21B0(int a, int b);
    void SetText_5A5DD0(char* text);
    void SetTextId_5A5D90(int id);
    void SetName_5A5E10(char* name);
    int MouseHit_5A5E50(int x, int y);
    int HoverHit_5A5EF0(int x, int y);
    void draw_5A6030();
    int Tick_5A6680();
    void ToggleFocus_5A6810(int a1);
    void SetDragFrame_5A67D0(int a1);
    void SetFrame_5A6870(int frame);
    void SetDisabled_4AF980(int v);
    void SetTextIds_4AF760(int a1, int a2, int a3);   // 0x4AF760 (0x4E6C30)
    void SetShape_4AF4D0(int index, PTRINT a, int b);
    void Cancel_4B0E30();
    void SetCountMode_5A6700(int v);
    void SetCount_5A6720(int count, int total);
    void Set_5A6780();            // +0x2D4 = 0
    void Set_5A6790();            // +0x2D4 = 1
    void M_5A67A0();
    void SetInt_5AED50(int a1);        // pnl_btn 0x5AED50
    void M_5A67B0(int frame);
    void M_5A6830(int frame);
};
