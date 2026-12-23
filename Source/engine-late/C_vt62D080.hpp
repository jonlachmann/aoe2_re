// TRIBE_Main_View — the main game view (vtable 0x62D080, 78 slots; derives from
// RGE_View 0x62CC3C, which is not modelled as a base here). Owner header created
// by the S6 structure pass; S7 folded the TU-local views of C_vt62D080.cpp
// (E5DF_View, E5DF_SView, E5E0_View, E5E2_View) into it. Fields are the ones
// the bodies use, at their offsets; the rest is padding. Slot names follow
// their callers; record types (E5E2*) are TU-local views in C_vt62D080.cpp.
#pragma once

#include "Function.hpp"

struct E5DF_Area;                 // +0x20 draw area (hwnd at +4)
class E5DFOwner40;                // +0x40 owner panel
class RGE_Game_World;                 // +0x108 object table (world)
class E5E2Player;                 // +0x10C current player
class RGE_Map;                   // +0x110 map
struct E5E2Obj;                   // game object
struct E5E2Entry;                 // +0x36C 0x14-byte entries
struct E5E2Pick;                  // 0x5E1A50 pick result
struct E5E2Kind;                  // object master
class TPanel;                 // RGE panel base (ui/C_vt621F6C.hpp)

#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

// vtable 0x62D080 (was C_vt62D080)
class TRIBE_Main_View {
public:
    virtual void Destroy_00(); virtual void slot_01(); virtual void SetRect_08(); virtual void SetPos_0c();
    virtual void slot_04(); virtual void SetActive_14(); virtual void slot_06(); virtual void slot_07();
    virtual void Redraw_20(int on);                                   // +0x20 set redraw
    virtual void slot_09();
    virtual void BeginDraw_28(int a);                                 // +0x28 pre-draw
    virtual void EndDraw_2c();                                        // +0x2C post-draw
    virtual void Draw_30(); virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void DrawBackground2_3c();
    virtual void slot_16(); virtual void slot_17(); virtual void Input_48(); virtual void slot_19();
    virtual void Resize_50(); virtual void slot_21(); virtual void Key_58(); virtual void Char_5c();
    virtual void Command_60(); virtual void User_64(); virtual void Timer_68(); virtual void slot_27();
    virtual void MouseDown_70(); virtual void MouseMove_74(); virtual void MouseUp_78(); virtual void DoubleClick_7c();
    virtual void Wheel_80(); virtual void slot_33(); virtual void slot_34(); virtual void slot_35();
    virtual void slot_36(); virtual void slot_37(); virtual void slot_38(); virtual void slot_39();
    virtual void slot_40(); virtual void LeftDoubleClick_a4(); virtual void slot_42(); virtual void slot_43();
    virtual void slot_44(); virtual void slot_45(); virtual void RightDoubleClick_b8(); virtual void OwnKey_bc();
    virtual void OwnChar_c0(); virtual void Notify_c4(); virtual void slot_50(); virtual void Contains_cc();
    virtual void Focus_d0(); virtual void TabLinks_d4(); virtual void LinkTabRing_d8(); virtual void HelpText_dc();
    virtual void slot_56(); virtual void ChildrenOk_e4(); virtual void slot_58(); virtual void slot_59();
    virtual void slot_60(); virtual void slot_61();
    virtual int Score_f8(E5E2Obj* o, int level);                      // +0xF8
    virtual int Slot63(int code, int a, int b, int c, int d);         // +0xFC (0x5E0F30)
    virtual int Slot64(int a, int b);                                  // +0x100 (0x5E0F80)
    virtual void Cancel_104();                                         // +0x104
    virtual void slot_66(); virtual void slot_67(); virtual void slot_68();
    virtual int Hits_114(int x, int y, int a3, int a4, int a5, int a6, int a7); // +0x114
    virtual void slot_70();
    virtual char Click_11c(int x, int y, int a3);                     // +0x11C (0x5E1070)
    virtual int Select_120(int x, int y, int a3, int a4, int alt);    // +0x120
    virtual void Click_124(int x, int y);                              // +0x124
    virtual void Click_128(int x, int y, int a3);                      // +0x128
    virtual void Box_12c(int a, int b, int c, int d, int e);           // +0x12C (0x5E25D0)
    virtual E5E2Obj* Find_130(int x, int y, int* out, int a4, int a5, PTRINT a6, PTRINT a7, int a8); // +0x130
    virtual void Slot77();                                             // +0x134 arrow-key scroll (0x5DF370)
    char pad_04[PAD(0x20 - 4, 40)];
    E5DF_Area* area_20;           // +0x20
    TRect rect_24;            // +0x24
    char pad_34[0x40 - 0x34];
    E5DFOwner40* owner_40;        // +0x40
    void *f_44;  // +0x44
    void *f_48;  // +0x48
    void *f_4c;  // +0x4C
    void *f_50;  // +0x50
    void *f_54;  // +0x54
    void *f_58;  // +0x58
    char pad_5C[PAD(0x1C, 40)];
    int f_78;  // +0x78 aka f78
    char pad_7C[PAD(0x48, 80)];
    int field_c4;                 // +0xC4
    int mouse_x_c8;                      // +0xC8 last mouse x
    int mouse_y_cc;                      // +0xCC last mouse y
    char pad_d0[0xf0 - 0xd0];
    unsigned char mouse_f0;       // +0xF0 panel mouse state
    char pad_f1[0xf3 - 0xf1];
    unsigned char bg_color;       // +0xF3
    char pad_f4[PAD(0x108 - 0xf4, 28)];
    RGE_Game_World* table_108;         // +0x108
    E5E2Player* player_10c;       // +0x10C
    RGE_Map* map_110;             // +0x110
    char pad_114_2[0x28];
    float f_13c;  // +0x13C
    float f_140;  // +0x140
    char pad_144[0x4];
    int box_148[4];               // +0x148..+0x154
    char pad_158_2[PAD(0x10, 28)];
    void *f_168;  // +0x168
    unsigned char drag_16c;           // +0x16C
    char pad_16d[0x178 - 0x16d];
    E5E2Obj* preview_178;                // +0x178
    E5E2Obj* f17c[4];             // +0x17C
    void *f_18c;  // +0x18C
    void *f_190;  // +0x190
    void *f_194;  // +0x194
    void *f_198;  // +0x198
    char pad_19C[PAD(0x154, 352)];
    void *f_2f0;  // +0x2F0
    char pad_2F4[PAD(0x4C, 112)];
    void *f_340;  // +0x340
    char pad_344[0x4];
    void *f_348;  // +0x348
    void *f_34c;  // +0x34C
    char pad_350[PAD(0x1C, 40)];
    E5E2Entry* table_36c;         // +0x36C
    char pad_370[0x4];
    int table_n_374;              // +0x374
    char pad_378[PAD(0x8b0 - 0x378, 2352)];
    TPanel* child_8b0;             // +0x8B0 child panel redrawn with the view
    unsigned long last_8b4;       // +0x8B4 edge-scroll time
    int scrolling_8b8;            // +0x8B8
    int last_x_8bc;               // +0x8BC last select click
    int last_y_8c0;               // +0x8C0
    int last_8c4;                // +0x8C4
    int scrolling_8c8;                     // +0x8C8
    E5E2Obj* f8cc;                // +0x8CC
    E5E2Obj* marks_8d0[10];       // +0x8D0 marker objects
    int mark_ids_8f8[10];         // +0x8F8 their type ids
    int mark_next_920;            // +0x920 next marker slot

    void Init_5D1F50();
    TRIBE_Main_View* Init_5DEF00();
    void Dtor_5DEFD0();
    TRIBE_Main_View* Delete_5DEFB0(int flags);
    // main game view
    int EdgeScroll_5DF040();
    int Base_4A1160();
    int Update_5DF020();
    int MouseUp_4A19E0(int a, int b, int c, int d, int e);
    int CaptureMouse_4A1C70();
    void Hook_4A1CD0();
    int Base_5DA620(int a, int b, int c, int d, int e);
    int Base_5DA7F0(int a, int b);
    int Slot30_5DF750(int a, int b, int c, int d, int e);
    int Slot36_5DF7A0(int a, int b, int c, int d);
    int Slot37_5DF7F0(int a, int b, int c, int d);
    int Slot39_5DFE40(int a, int b, int c, int d);
    int Slot40_5DFF50(int x, int y, int c, int d);
    int Slot42_5E0B60(int a, int b, int c, int d);
    int Slot44_5E0C10(int a, int b, int c, int d);
    int Slot45_5E0C90(int x, int y, int ctrl, int shift);
    int Slot63_5E0F30(int a, int b, int c, int d, int e);
    int Slot64_5E0F80(int a, int b);
    void Draw_5D46C0();
    void Draw_5E0FC0();
    unsigned char Click_5E1070(int x, int y, int notify);
    int Order_5E1470(int x, int y, int a3, int a4, int a5);
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, E5E2Pick* out,
                     E5E2Obj* sel, int any);
    E5E2Obj* Find_5E1F30(int x, int y, int* out, short act, int score_only, E5E2Kind* kind,
                         E5E2Obj* actor, int a8);
    int Cmd_5E2370(int x, int y);
    int Cmd_5E2450(int x, int y, int a3);
    int Slot75_5E25D0(int a, int b, int c, int d, int e);
    char Tip_5E25F0(char** text, int* value, int x, int y);
    void Clamp_5E2690(float* p);
    void Sub_5E2710(int v);
    E5E2Obj* Mark_5E2760(int id, float x, float y, char flags, int a5, int clear);
    void ClearMarks_5E2850();
    void ClearMarkers_5C5500();
    int M_5C56B0(int code, int a, int b, int c, int d);
    void SetRect_5D40F0(int a, int b, int c, int d);
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
    char* Text_4A2180(int id);
    char Tip_4A21D0(char** text, int* value, int x, int y);
};
