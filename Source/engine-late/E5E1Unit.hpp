// E5E1Unit.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

// 0x5E1470 — order at (x, y) (base of the main view thunk 0x5C7E30): with
// 0x6542C0 and a selection, the object under the point (slot +0x130, or the
// last clicked one 0x65E578 within 20 px / 300 ms) gets the order: through
// the selection's range checks (min +0x158 -> message 0xBFB, a ranged unit's
// target past +0x134 with zero slot +0x118 -> the 0x59E910 / 0x5C56B0 path,
// else 0xBFC), then 0x59F400 (slot +0x130 confirm) or player slot +0xBC, and
// the object (or its +0x1C4 owner) flashes. Without an object and `a3`: the
// all-0x95==3 selection path, else a move order (+0xB4, marker 0xB91).
// WIP (1520 vs 1498 B, flow and frame match): (1) the original keeps x/y in
// ebx/edi from the first slot +0x130 call through the 0x65E578 retry (and
// reloads them for the move pick); ours reads the arg slots (px/py copies are
// propagated away); (2) block layout: the original puts the 0xBFB block before
// the 0xBFC block, which owns the shared slot +0x44 call; ours the reverse
// (tried goto labels in both orders, if/else, break; the kept copy follows
// the layout). Then a few branch offsets.
// W9 (153): ralog: x/y are param ranges with prio -96 (live across the whole
// selection loop), so they never get registers; the orig's ebx/edi pieces only
// cover Find_130..retry and the !o tail (reload at 0x5E189F). Not attempted further.
class E5E1Unit {
public:
#define E5E1V(n) virtual void z##n##a(); virtual void z##n##b(); virtual void z##n##c(); \
    virtual void z##n##d();
    E5E1V(0) E5E1V(1) E5E1V(2) E5E1V(3) E5E1V(4) E5E1V(5) E5E1V(6) E5E1V(7) E5E1V(8)
    E5E1V(9) E5E1V(10) E5E1V(11) E5E1V(12)
    virtual void z13a();
    virtual char Ok_d4();                                       // +0xD4
    virtual void z13c(); virtual void z13d();
    E5E1V(14) E5E1V(15) E5E1V(16)
    virtual void z17a(); virtual void z17b();
    virtual float Range_118();                                  // +0x118
#undef E5E1V
    PTRINT M_52BDA0();                                             // 0x52BDA0
    float Dist_52B460(E5E2Obj* t);                              // 0x52B460
};
