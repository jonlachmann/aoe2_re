// C_vt627428 — vtable class 0x627428 (skeleton: Source/skeleton/sim/
// C_vt627428_627428.h holds all slots and lifted methods).
// This TU carries the 10 byte-verified methods. The layout is partial: fields
// at +0x08/+0x24 are generic pointers because two methods address different
// subobjects there; each body casts to its own helper type.
#pragma once

#include "Function.hpp"

struct S531B00Node {
    char pad_00[4];
    int field_4;
};

class S535EC0Sub {
public:
    char pad_00[0x16];
    short field_16;
};

class T537150 {
public:
    void M_537150();
};

class C_vt627428 {
public:
    char pad_00[8];
    void* field_08;               // +0x08, generic subobject pointer
    class Owner531120* owner_0C;  // +0x0C, owning player
    char pad_10[0x24 - 0x10];
    void* field_24;               // +0x24, generic subobject pointer
    char pad_28[0x1A0 - 0x28];
    int field_1A0;                // +0x1A0
    char pad_1A4[0x1C8 - 0x1A4];
    int* table[4];                // +0x1C8
    char pad_1D8[0x1DC - 0x1D8];
    short* id_1DC;                // +0x1DC
    char pad_1E0[2];
    short field_1E2;              // +0x1E2
    char pad_1E4[2];
    char field_1E6;               // +0x1E6
    char pad_1E7;
    class Acts531120* acts_1E8;   // +0x1E8
    char pad_1EC;
    char field_1ED;               // +0x1ED
    short field_1EE;              // +0x1EE
    char pad_1F0[0x1F8 - 0x1F0];
    int field_1F8;                // +0x1F8
    char pad_1FC[0x23C - 0x1FC];
    int field_23C;                // +0x23C

    int Get_52CB50();
    int Get_52CB60();
    int Diff_531B00();
    int Get_531F00(int index);
    static bool __stdcall M_535E70(int id);
    char Check_535E90(int a2);
    unsigned char IsOther_535EC0();
    int Tick_537D50();
    int Pop_537D70();
    float M_537D90();
    void M_530AC0();
    void M_530FA0();
    void M_531050();
    void M_531120();

    float Sub_48E2D0();
};
