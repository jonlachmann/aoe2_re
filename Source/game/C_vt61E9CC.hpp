// C_vt61E9CC — panel class with vtable 0x61E9CC (derives from the panel base
// TPanel). Destructor 0x443A70 (frees +0x12C/+0x130, then 0x4A03B0);
// setup 0x443B00 (base 0x4A0460 + the +0x168/+0x16C words).
#pragma once
#include "ptrint.h"

#include "ui/C_vt621F6C.hpp"

class C_vt61E9CC : public TPanel {
public:
    char pad_f8[0x12c - 0xf8];
    void* field_12c;              // +0x12C freed by the dtor
    void* field_130;              // +0x130 freed by the dtor
    char pad_134[0x168 - 0x134];
    int field_168;                // +0x168 cleared by setup
    PTRINT field_16c;                // +0x16C setup a9

    int Setup_443B00(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, PTRINT a9);
};
