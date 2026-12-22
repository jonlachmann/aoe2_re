// tribe_victory_conditions.cpp: TU282 of the original link order (0x5C3090-0x5C3170), low confidence; name: inferred: core vt:0x62C5A4 TRIBE_Victory_Conditions.
// Classes: vt:0x62C5A4
// Assembled by Scripts/tu_move.py from Source/engine-late/C_cluster_5C30C0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/engine-late/C_cluster_5C30C0.cpp
#include "C_cluster_5C30C0.hpp"

// 0x5C30C0 — construct via helper then install vtable 0x62C5A4.
extern char g_vt_62C5A4;
class Tc5D0370 {
public:
    void Init_5D0370(int a1);
};
// 0x5C3090 — 4-arg ctor: base 0x5CFFB0 then vtable 0x62C5A4.
class Tc5CFFB0 {
public:
    void Load_5CFFB0(int a1, int a2, int a3, int a4);
};

// 0x5C30E0..0x5C3140 — TRIBE_Victory_Conditions (the tribe score object): node type 100
// = "research a tech" (+0x20 tech id, met once the owner's tech tree +0x102C
// reports state 3); other types go to the base switch 0x5D0820.
#include "types/sim/T59C600Tech.h"
// TRIBE_Victory_Conditions is declared in C_cluster_5C30C0.hpp.

// 0x5D0700 — refresh every live item (+0x14 list, vslot 0) and node (+0x04
// list, vslot 1; kinds 1 and 3 are skipped), then settle +0x10 (0x5D0620).
#ifndef MATCHED_NATIVE
class V5D0700 {
public:
    virtual void Item(ScoreItem5C30C0* it);
    virtual void Node(ScoreNode5C30C0* n);
};
#endif

// 0x5D08E0..0x5D1170 — victory-condition handlers dispatched by the vslot-1
// switch 0x5D0820 on the node type; each settles node->kind_2e.

// 0x5D15A0 — debug text of a condition node (sprintf into a 200-byte
// buffer, returned as a fresh heap copy through 0x499C40).
#include <stdio.h>


MATCH_FUNC(0x5C3090)
RGE_Victory_Conditions* RGE_Victory_Conditions::Init_5C3090(int a1, int a2, int a3, int a4)
{
    ((Tc5CFFB0*)this)->Load_5CFFB0(a1, a2, a3, a4);
    *(void**)this = &g_vt_62C5A4;
    return this;
}

MATCH_FUNC(0x5C30C0)
RGE_Victory_Conditions* RGE_Victory_Conditions::Init_5C30C0(int a1)
{
    ((Tc5D0370*)this)->Init_5D0370(a1);
    *(void**)this = &g_vt_62C5A4;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C30E0)
void TRIBE_Victory_Conditions::Check_5C30E0(ScoreNode5C30C0* n)
{
    if (n->type != 100)
        Check_5D0820(n);
    else
        Tech_5C3100(n);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C3100)
void TRIBE_Victory_Conditions::Tech_5C3100(ScoreNode5C30C0* n)
{
    if (owner_C && !n->kind_2e) {
        if ((*(T59C600Tech**)((char*)owner_C + 0x102c))->M_5903AB((short)n->amount_20) == 3)
            n->kind_2e = 2;
    }
}
#endif

MATCH_FUNC(0x5C3140)
bool TRIBE_Victory_Conditions::AddTech_5C3140(unsigned char group, int tech)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 100;
        n->amount_20 = tech;
        return true;
    }
    return false;
}
