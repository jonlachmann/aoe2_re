// C_vt62B750 — vtable class 0x62B750 (skeleton: Source/skeleton/sim/C_vt62B750_62B750.h).
// Partial reconstructed layout: the clear loop covers the dword tail beginning
// at 0x1C40. The rest of this large class remains in the evidence skeleton.
#pragma once

#include "Function.hpp"
#include "C_vt62B5A0.hpp"

// Player-derived (the 0x5A46A0 override ends in the player's 0x4AC440):
// C_vt62B5A0 owns +0x00..+0x1C08, this class adds the +0x1C34 list/timing tail.
class C_vt62D238;
struct S622368Ent;
class T62B750List;

class C_vt62B750 : public C_vt62B5A0 {
public:
    char pad_1C08[0x1C34 - 0x1C08];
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

    int* ClearTail_5A46C0();
    void Update_5A46A0();                                  // 0x5A46A0
    void Added_5A46E0(S622368Ent* e, int a2, int a3);      // 0x5A46E0
    void Removed_5A4750(S622368Ent* e, int a2, int a3, int a4); // 0x5A4750
    C_vt62B750* D_5A4330(int flags);   // 0x5A4330 scalar deleting dtor
};
