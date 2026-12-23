// TRIBE_Gaia — vtable class 0x62B750 (skeleton: Source/skeleton/sim/C_vt62B750_62B750.h).
// Partial reconstructed layout: the clear loop covers the dword tail beginning
// at 0x1C40. The rest of this large class remains in the evidence skeleton.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt62B5A0.hpp"

// Player-derived (the 0x5A46A0 override ends in the player's 0x4AC440):
// TRIBE_Player owns +0x00..+0x1C34, this class adds the +0x1C34 list/timing tail.
class RGE_Game_World;
struct S622368Ent;
class T62B750List;
struct R5A4350 {
    T62B750List* list_0;          // +0x00
    float one_4;                  // +0x04
    int zero_8;                   // +0x08
    int lim_c;                    // +0x0C
};

// engine: TRIBE_Gaia (player type 2)
// vtable 0x62B750 (was C_vt62B750)
class TRIBE_Gaia : public TRIBE_Player {
public:
    float time_1C34;              // +0x1C34 accumulated world seconds (0x5A46A0)
    int field_1C38;               // +0x1C38
    R5A4350 recs_1C3C[5];         // +0x1C3C object lists; [2] holds the type-0x7E objects (0x5A46E0)
    unsigned char f_1c8c;  // +0x1C8C aka b_1C8C
    char pad_1C8D[0x3];
    int field_1C90;               // +0x1C90
    int field_1C94;               // +0x1C94
    int field_1C98;               // +0x1C98
    int field_1C9C;               // +0x1C9C
    float arr_1CA0[9];            // +0x1CA0
    float arr_1CC4[9];            // +0x1CC4
    int field_1CE8;               // +0x1CE8
    char buf_1CEC[0x28];          // +0x1CEC
    int field_1D14;               // +0x1D14
    int field_1D18;               // +0x1D18
    char buf_1D1C[0xc8];          // +0x1D1C
    char pad_1DE4[0x1EAC - 0x1DE4];
    int field_1EAC;               // +0x1EAC
    char buf_1EB0[0x28];          // +0x1EB0

    void Save_5A4530(int fd);                              // 0x5A4530
    int* ClearTail_5A46C0();
    void Update_5A46A0();                                  // 0x5A46A0
    PTRINT Added_5A46E0(S622368Ent* e, int a2, int a3);      // 0x5A46E0
    void Removed_5A4750(S622368Ent* e, int a2, int a3, PTRINT a4); // 0x5A4750
    TRIBE_Gaia* D_5A4330(int flags);   // 0x5A4330 scalar deleting dtor
};
