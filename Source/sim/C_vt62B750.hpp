// C_vt62B750 — vtable class 0x62B750 (skeleton: Source/skeleton/sim/C_vt62B750_62B750.h).
// Partial reconstructed layout: the clear loop covers the dword tail beginning
// at 0x1C40. The rest of this large class remains in the evidence skeleton.
#pragma once

#include "Function.hpp"

// Player-derived (the 0x5A46A0 override ends in the player's 0x4AC440).
class C_vt62D238;
struct S622368Ent;
class T62B750List;

class C_vt62B750 {
public:
    char pad_00[0x8C];
    C_vt62D238* world_8c;         // +0x8C game world (player +0x8C)
    char pad_90[0x1C34 - 0x90];
    float time_1C34;              // +0x1C34 accumulated world seconds (0x5A46A0)
    char pad_1C38[0x1C40 - 0x1C38];
    int field_1C40;
    int field_1C44;
    int field_1C48;
    int field_1C4C;
    int field_1C50;
    int field_1C54;
    int field_1C58;
    T62B750List* list_1C5C;       // +0x1C5C list of type-0x7E objects (0x5A46E0)

    void M_5A0F60(S622368Ent* e, int a2, int a3);          // 0x5A0F60
    void M_5A1020(S622368Ent* e, int a2, int a3, int a4);  // 0x5A1020
    int* ClearTail_5A46C0();
    void Update_5A46A0();                                  // 0x5A46A0
    void Added_5A46E0(S622368Ent* e, int a2, int a3);      // 0x5A46E0
    void Removed_5A4750(S622368Ent* e, int a2, int a3, int a4); // 0x5A4750
};
