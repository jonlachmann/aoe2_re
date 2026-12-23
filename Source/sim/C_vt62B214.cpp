#include "ptrint.h"
#include "C_vt62B214.hpp"

extern int __stdcall sub_58A5C0(TlTask62B214* t);   // base task lookup delegate

// The skeleton's own free factory for this class: allocate 0xC and run the
// base init 0x58A130 (vtable 0x62AA3C, +4/+8 cleared), then store the derived
// literal vtable 0x62B214. No caller in the catalog, no `this` read => free
// function; kept in the owning class TU, before 5C2370 in address order.
#include "sim/C_vt62AA3C.hpp"   // S58A130
#include "vtable.h"
class TBase598360 {
public:
    PTRINT vtbl_0;
    PTRINT field_4;
    unsigned short field_8;
    TBase598360() { ((S58A130*)this)->Init_58A130(); }
    ~TBase598360();
};
TBase598360::~TBase598360() {}
class TNew598360 : public TBase598360 {
public:
    TNew598360() { SET_VTABLE(this, 62B214); }
};
MATCH_FUNC(0x598360)
C_vt62B214* Create_598360()
{
    return (C_vt62B214*)new TNew598360();
}

// Remaining diff is register allocation (~85% of lines equal): the original
// caches this/action/actor/target in esi/di/ebp/ebx at entry and reloads the
// params from their slots later; ours picks other regs per region.
// W11 structure check (code 0xC5E orig vs 0xC36 ours; the rest of the obj size
// is the byte switch table): (1) the first task loop ends `jge post; jmp top`
// with the found block before the post-loop code in the original: an explicit
// latch (`for (i = 0; i < count; ) {... next0: if (++i >= count) break; }`,
// continues as `goto next0`) reproduces it, the 0 store as an immediate and 24
// of the 40 missing bytes, but the diff count rises 518 -> 541 (registers), so
// it is not applied. (2) the original keeps two redundant null tests that ours
// drops: `actor != 0` before the 0x32 block (orig 0x595, all preds know actor
// != 0) and `target != 0` before the 0x252 block (orig 0xBC3; the 0xD block's
// target == 0 edge jumps to it, ours threads it to the Find_58A3C0 tail).
// Dead `&actor` / `&target` takes: dropped, no change.
// WIP: 235 instructions differ (was 268; permute: duplicated merged case bodies for 15/16/18/45/46/50, comm swaps f1c4!=0, owner==actor->owner and f35==4, paren remove v1c condition and paren restore outer; cleaned pads and case label formatting; restored outer paren). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/4 = codegen: all four are our switch table bytes disassembled past the original's body end
// 2026-12-21 (wave 5, 183 -> 177): the permuter's duplicated cls cases merged back (46/50/56 into the
// bits & 2 list, 18/43 into one: 177); merging the s cases 0/15/16/17 costs 21. Left: the original keeps
// actor in ebp and action in di with no zero register (test ebx,ebx); ours has #0 in edi, action in bp.
// The first test's last actor->owner read through an inline accessor (greedy accessor search): 177 -> 175.
static inline TlPlayer62B214* Owner_5C2370(TlUnit62B214* u) { return u->owner; }
