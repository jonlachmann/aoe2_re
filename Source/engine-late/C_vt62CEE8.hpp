// C_vt62CEE8 — the diam_map-derived minimap with vtable 0x62CEE8 (70 slots:
// panel base 0..60, RGE diam_map 61..66, own 67..69; base init 0x443970 not
// modelled as a base class here). Owner header created by the S6 structure
// pass; S7 folded the TU-local view V62CEE8 (input slots 28..69) into it.
// Fields are the ones the bodies use, at their offsets.
#pragma once

#include "Function.hpp"

class V62CEE8_Player;             // +0xFC player view (C_vt62CEE8.cpp)
struct V62CEE8_Tile;              // map tile (opaque)

class C_vt62CEE8 {
public:
    virtual void slot_00(); virtual void slot_01(); virtual void slot_02(); virtual void slot_03();
    virtual void slot_04(); virtual void slot_05(); virtual void slot_06(); virtual void slot_07();
    virtual void slot_08(); virtual void slot_09(); virtual void slot_10(); virtual void slot_11();
    virtual void slot_12(); virtual void slot_13(); virtual void slot_14(); virtual void slot_15();
    virtual void slot_16(); virtual void slot_17(); virtual void slot_18(); virtual void slot_19();
    virtual void slot_20(); virtual void slot_21(); virtual void slot_22(); virtual void slot_23();
    virtual void slot_24(); virtual void slot_25(); virtual void slot_26(); virtual void slot_27();
    virtual void slot_28(); virtual void slot_29(); virtual void slot_30(); virtual void slot_31();
    virtual void slot_32(); virtual void slot_33(); virtual void slot_34(); virtual void slot_35();
    virtual void slot_36(); virtual void slot_37(); virtual void slot_38(); virtual void slot_39();
    virtual void slot_40(); virtual void slot_41(); virtual void slot_42(); virtual void slot_43();
    virtual void slot_44(); virtual void slot_45(); virtual void slot_46(); virtual void slot_47();
    virtual void slot_48(); virtual void slot_49(); virtual void slot_50(); virtual void slot_51();
    virtual void slot_52(); virtual void slot_53(); virtual void slot_54(); virtual void slot_55();
    virtual void slot_56(); virtual void slot_57(); virtual void slot_58(); virtual void slot_59();
    virtual void slot_60(); virtual void slot_61(); virtual void slot_62(); virtual void slot_63();
    virtual void slot_64(); virtual void slot_65(); virtual void slot_66();
    virtual int Slot67(int x, int y);                             // +0x10C
    virtual void Slot68(int x, int y);                            // +0x110
    virtual void Slot69(int x, int y);                            // +0x114
    char pad_4[0xc4 - 4];
    int field_c4;                 // +0xC4
    char pad_c8[0xf0 - 0xc8];
    unsigned char b_f0;           // +0xF0 panel mouse state
    char pad_f1[0xfc - 0xf1];
    V62CEE8_Player* player_fc;    // +0xFC
    char pad_100[0x158 - 0x100];
    int f_158;                    // +0x158 drag in progress
    void Init_443970();
    C_vt62CEE8* Init_5DE810();
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    void CaptureMouse_4A1C70();
    void Hook_4A1CD0();
    int Pick_445560(int x, int y, short* col, short* row, V62CEE8_Tile** tile);
    void M_4456A0(int x, int y);
    void M_445750(int x, int y);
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
