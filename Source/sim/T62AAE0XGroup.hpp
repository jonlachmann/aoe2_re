// T62AAE0XGroup.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

// 0x58C420 — command 117 (unit order: 1 work, 2 move, 3 ?, 4 stance, 6
// garrison-ish): kind 6 needs at least one listed unit with 0x52C040 == 0;
// kind 5 with a target groups the units (0x665660) like 0x43B200 and orders
// each unit with slot +0x308; then every live unit (state 2) gets the
// per-kind action.
class T62AAE0XGroup {
public:
    VD10(a) VD10(b) VD10(c) virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual int Reset_94(int a);                     // +0x94
    char pad_04[PAD(0xc4 - 0x4, 216)];
    int id_c4;                    // +0xC4
    int field_c8;                 // +0xC8
    int count_d0_pad;             // +0xCC
    int count_d0;                 // +0xD0
    char pad_d4[PAD(0xe0 - 0xd4, 24)];
    int stamp_e0;                 // +0xE0
    void Add_46BCE0(int id, PTRINT a2);
    void Refresh_46CE10(int a);
    void GoNearest_46D390();
    void Order_46E6D0(int order, T62AAE0XObj* target, float x, float y, int a);
    void Link_46B1B0(int* ids, int n);
    void Remove_46BE70(int id);
};
