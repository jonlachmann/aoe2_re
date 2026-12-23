// T4A57B0Scroll - the 0x1D0-byte 0x6231A4 scroll panel created by
// TEasy_Panel::CreateScrollbar_4A57B0 (ctor 0x4B9E20, setup 0x4B9E70 matched in
// ui/C_vt6230B0.cpp), with its base T4A5480Scroll: the 0x1C8-byte scrollbar
// panel (ctor 0x4B8730) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters
// (ui/C_TRIBE_Screen_Options.cpp creates both).
#pragma once
#include "ptrint.h"

class T4A5480Scroll {
public:
    T4A5480Scroll();
    int Setup_4B88B0(void* a1, PTRINT a2, int x, int y, int w, int h, PTRINT a7,
                     PTRINT a8, PTRINT a9, PTRINT a10, int a11, int a12, void* a13,
                     int a14, int a15);
    void SetFrames_4B8C30(PTRINT shape, int a2, int a3, int a4, int a5);
    void SetBevel_4B8C70(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x100 - 0xe0];
    int field_100;                // +0x100
    int field_104;                // +0x104
    char pad_108[0x1c8 - 0x108];
};
class T4A57B0Scroll : public T4A5480Scroll {
public:
    T4A57B0Scroll();
    int Setup_4B9E70(void* a1, PTRINT a2, int x, int y, int w, int h, PTRINT a7,
                     PTRINT a8, int a9, int a10, int a11, int a12, int a13,
                     int a14);
    int field_1c8;                // +0x1C8
    int field_1cc;                // +0x1CC
};
