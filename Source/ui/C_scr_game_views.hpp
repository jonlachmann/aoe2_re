// C_scr_game_views — the names ui/C_scr_game.cpp's thiscall forwarders call:
// 0x4A08C0 (TPanel::Hook_4A08C0) and 0x4364F0 (TRIBE_Screen_Options::M_4364F0);
// host/matched_pe_aliases.cpp defines the native forwarders.
#pragma once
#include "ui/C_vt621F6C.hpp"
#include "ptrint.h"

class T4A08C0 {
public:
    void Other_4A08C0(int a1);
};
class T4364F0 {
public:
    int Other_4364F0(PTRINT a1, PTRINT a2);
};

// The minimap's help slot, after TPanel's own.
class TMapHelpPanel : public TPanel {
public:
    virtual int HelpAt_F4(int x, int y, int* a, int* b, int* mode, int* page, int* c, char* buf, int len);  // +0xF4
};
