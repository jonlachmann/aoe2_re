// TRIBE_Diamond_Map — the diam_map-derived minimap with vtable 0x62CEE8 (70 slots:
// panel base 0..60, RGE diam_map 61..66, own 67..69; base init 0x443970 not
// modelled as a base class here). Owner header created by the S6 structure
// pass; S7 folded the TU-local view V62CEE8 (input slots 28..69) into it.
// Fields are the ones the bodies use, at their offsets.
#pragma once

#include "Function.hpp"

class V62CEE8_Player;             // +0xFC player view (C_vt62CEE8.cpp)
struct V62CEE8_Tile;              // map tile (opaque)

// vtable 0x62CEE8 (was C_vt62CEE8)
class TRIBE_Diamond_Map {
public:
    virtual void Destroy_00(); virtual void slot_01(); virtual void SetRect_08(); virtual void SetPos_0c();
    virtual void slot_04(); virtual void SetActive_14(); virtual void slot_06(); virtual void slot_07();
    virtual void SetRedraw_20(); virtual void slot_09(); virtual void BeginDraw_28(); virtual void EndDraw_2c();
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
    virtual void slot_60(); virtual void DrawTile_f4(); virtual void DrawSelectedArea_f8(); virtual void DrawObjects_fc();
    virtual void DrawObject_100(); virtual void Mark_104(); virtual void DrawView_108();
    virtual int Slot67(int x, int y);                             // +0x10C
    virtual void Slot68(int x, int y);                            // +0x110
    virtual void Slot69(int x, int y);                            // +0x114
    char pad_4[PAD(0xc4 - 4, 260)];
    int field_c4;                 // +0xC4
    char pad_c8[0xf0 - 0xc8];
    unsigned char b_f0;           // +0xF0 panel mouse state
    char pad_f1[PAD(0xfc - 0xf1, 15)];
    V62CEE8_Player* player_fc;    // +0xFC
    char pad_100[PAD(0x158 - 0x100, 104)];
    int dragging_158;                    // +0x158 drag in progress
    void Init_443970();
    TRIBE_Diamond_Map* Init_5DE810();
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    void CaptureMouse_4A1C70();
    void Hook_4A1CD0();
    int Pick_445560(int x, int y, short* col, short* row, V62CEE8_Tile** tile);
    void Press_4456A0(int x, int y);
    void Drag_445750(int x, int y);
    void Release_4457F0();
    int Slot28_5DE850(int button, int x, int y, int ctrl, int shift);
    int Slot37_5DE8A0(int x, int y, int c, int d);
    int Slot39_5DE970(int x, int y, int c, int d);
    int Slot40_5DE9E0(int x, int y, int c, int d);
    int Slot42_5DEB00(int x, int y, int c, int d);
    int Slot45_5DEB80(int x, int y, int c, int d);
    int Slot67_5DED30(int x, int y);
    int Slot68_5DEDC0(int x, int y);
    int Slot69_5DEE60(int x, int y);
};
