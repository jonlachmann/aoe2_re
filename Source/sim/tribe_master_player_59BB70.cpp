// tribe_master_player_59BB70.cpp: TU267 of the original link order (0x59BB70-0x59BC60), medium confidence; name: inferred: 1 of 2 functions are TRIBE_Master_Player; TU266 holds more of the class.
// Classes: vt:0x62B4E8
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62B450.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62B450.cpp
#include "ptrint.h"
#include "C_vt62B4E8.hpp"
#include "C_vt62B450.hpp"

// 0x59BB70 is the constructor of the next class in .rdata (vtable 0x62B4E8,
// right after 0x62B450): kept with this TU (formerly sim/free_sim.cpp).
// 0x59BB70 — two-argument constructor wrapper installing vtable 0x62B4E8.
extern char g_vt_62B4E8;
class Tc49A160 {
public:
    void Ctor_49A160(int a1, int a2);
};

// 0x59BB90 — vtable 0x62B4E8 factory override (void: the ctors register the
// new objects themselves): type 0x46 builds a 0x1AC
// object (ctor 532DE0), 0x50 a 0x258 object (ctor 52CD90), anything else goes
// to the base 0x49A3A0.
#ifndef MATCHED_NATIVE
class TMk532DE0 { public: TMk532DE0(int, PTRINT, int); char p_[0x1ac]; };
class TMk52CD90 { public: TMk52CD90(int, PTRINT, int); char p_[0x258]; };
#endif

MATCH_FUNC(0x59BB70)
TRIBE_Master_Player* TRIBE_Master_Player::Init_59BB70(int a1, int a2)
{
    ((Tc49A160*)this)->Ctor_49A160(a1, a2);
    *(void**)this = &g_vt_62B4E8;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x59BB90)
void C_vt62B4E8::Make_59BB90(unsigned char type, int a2, PTRINT a3)
{
    switch (type) {
    case 0x46:
        new TMk532DE0(a2, a3, 1);
        break;
    case 0x50:
        new TMk52CD90(a2, a3, 1);
        break;
    default:
        LoadItem_49A3A0(type, a2, a3);
        break;
    }
}
#endif
