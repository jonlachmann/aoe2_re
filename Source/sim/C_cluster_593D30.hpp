// C_cluster_593D30 — sim-region object-identity cluster (no vtable). The
// methods are thiscall on the object at +0x16C0 of the caller scene; 593D30
// relays a flag from the argument object into 593D50.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Argument object shape (the caller's scene object): byte at +0x155.
#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

class C_cluster_593D30 {
public:
    PTRINT ApplyCiv_593D30(TRIBE_Player* a1);
    int ApplyCivTree_593D50(int a1);             // returns 1
};
