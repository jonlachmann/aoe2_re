// C_vt61E948 — vtable class 0x61E948 (0xCEC logging/device object). Bodies
// live in gfx/C_vt61E948.cpp; the raw vtbl_00 int keeps the guest layout
// natively (no real vptr).
#pragma once

#include "Function.hpp"

class C_vt61E948 {
public:
    int vtbl_00;                  // +0x00 vtable 0x61E948
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;                 // +0x14 state flag
    int field_18;
    int field_1c;                 // +0x1C probe-found flag
    int field_20;                 // +0x20 no-name fallback flag
    int field_24;                 // +0x24 elapsed stamp
    int field_28;                 // +0x28 reset by M_440D00
    int field_2c;                 // +0x2C logger pointer
    char pad_30[0xbe8 - 0x30];
    char probe_path[0xc68 - 0xbe8];   // +0xBE8 formatted probe path
    char probe_name[0xce8 - 0xc68];   // +0xC68 probe name
    void* field_ce8;              // +0xCE8 probe file handle
    int* M_440F70(int a1);        // 0x440F70 called with this in ecx (thiscall
                                  // shape) although the callee ignores ecx
    C_vt61E948* M_440A90();
    void M_440B40(int a1);
    void M_440B80(int a1);
    void M_440BC0(int a1);
    void M_440C00(int a1);
    void M_440CC0(int a1);
    void M_440D00(int a1);
    void M_440D40(char* a1, int a2);
    void M_440C40();
    void M_440F00();
    C_vt61E948* D_440B10(int flags);   // 0x440B10 scalar deleting dtor
};
