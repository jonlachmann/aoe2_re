// C_cluster_49A240 — vtable 0x621ECC (ui region). Destructor 0x49A240 writes
// the literal vtable then clears the owned object array and frees it.
#pragma once

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"

// Master object fields the unit collectors test (0x49AC80 / 0x49AEB0).
struct TCollectMaster {
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short type_16;                // +0x16
    char pad_18[0x94 - 0x18];
    unsigned char cls_94;         // +0x94
};

#ifndef MATCHED_NATIVE
class C_cluster_49A240 {
public:
    virtual ~C_cluster_49A240();
    void** items_04;              // +0x04 owned object pointers
    int count_08;                 // +0x08
    char pad_0c[0x14 - 0x0c];
    unsigned char flag_14;        // +0x14 clearing/in-use flag

    void Clear_49AC40();
    int Collect_49AC80(int id, int type, int player, int x0, int y0, int x1, int y1, int cls,
                       C_vt61CE24** out);
    void D_49A240();
};
#endif
