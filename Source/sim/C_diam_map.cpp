#include "C_diam_map.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "game/C_vt61E8A0.hpp"
#include "ui/C_vt622368.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "sim/C_vt62C7CC.hpp"
#include "sim/C_cluster_524360.hpp"
#include "game/C_global_66451C.hpp"
#include "gfx/C_diam_map_rge.hpp"
extern int g_740680;

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

// 0x5C3260 — add a map ping for an object (attack/flare signal): optionally
// re-target the command issuer, refresh the active ping if it is the same
// object, else write the next slot of the 5-entry ring (+0x18D).

// 0x5C3660 — jump the view to the current ping and step back through the ring.
// The jump block is written once per arm (VC6 cross-jumps the copies into one):
// two edi-using blocks with no common single-exit region keep `push edi` in the
// prologue, where one shared block got it shrink-wrapped.

#ifndef MATCHED_NATIVE
extern unsigned char g_65DD04;    // minimap palette bytes
extern unsigned char g_65DD05;
extern unsigned char g_65DD06;
extern unsigned char g_65DD15;
extern unsigned char g_65DD16;
extern unsigned char g_65DD17;
extern unsigned char g_65DD18;
extern unsigned char g_65DD19;
#endif

#ifndef MATCHED_NATIVE
extern int* g_77227C[];           // per-row visibility bitmasks [y][x]
#endif

// 0x5C42D0 — draw one map tile (x, y) into the minimap: pick the terrain colour
// by elevation shape (or the passed colour), let a kind-4 object on any of the
// 3x3 neighbours override it, then plot count_14 x lines_14c pixels. direct != 0
// plots at the screen origin (+0x0C/+0x10) into area_20 with color_15c instead.
// Bucket RA-SPILL (docs/wip_analysis.md). With `tx > -1` the original reloads
// ty (`mov edx,[esp+0x3c]`) at the top of the inner tx loop (entered via jmp)
// and again after it; ours reloads once in the latch. permute.py --types found
// that `tx >= 0` (same test for a short) gives exactly that loop layout and
// spill; the only remaining difference is the test itself: the original has
// `cmp bp,-1 / jle`, `>= 0` gives `test bp,bp / jl`. Changing either the tx or
// the ty test to `>= 0` fixes the layout; every `> -1` spelling tried
// (-1 < tx, !(tx <= -1), (int)/(short) casts, split ifs, continue) does not.
// W8: with `tx > -1`, a SymPad scan (0..64 enumerators before the function)
// gives 98 everywhere: not the C1 symbol counter. Park.
// blk-near 2026-12-17: 4 tries + guided_search, best blk 2 (baseline), no drop.
// Left: tx test `cmp bp,-1 / jle` vs `test bp,bp / jl`; tx >= 0 gives the layout/spill
// but the test; tx > -1 gives the test but reloads ty once in the latch (blk 2 diff).
// close-0: ralog `> -1` vs `>= 0`: the >= 0 form only raises priorities (ty 75 -> 80,
// rows[ty] temp 96 -> 112, py 123 -> 126; more ranges referenced in the test block);
// forcing ty to 78..130 with the what-if tree does not reproduce the layout.
// close-wave 2026-12-18: with tx > -1 the miss is reload placement only (ours reloads ty in the
// inner latch before the back edge; orig splits the edge: reload at the loop top, entry jmps past it,
// plus a second reload on the exit). No change (7) from: rows[ty] + tx, map_100->rows_8e8c[ty][tx]
// (CSE'd), nested ifs, tx/ty declared outside the loops, n = obj_count local, `k = count` for break.
// 0x5C41F0 — draw an X marker (two diagonals) at map tile (x, y).

// Vtable view of C_diam_map for the plot slot used by 0x5C4880.
class DmSelfVt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc();
    virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc();
    virtual void v100();
    virtual void Plot_104(short x, short y, int color, int size, DmObj* obj);
};
#include "sim/S5CGetBulk.hpp"
#include "sim/S5CSetBulk.hpp"

// 0x5C4B20 / 0x5C4B90 — mouse down on the map: in game modes 4..7 try the
// map click (0x5C4C00, 1 = left / 0 = right), else the base handler.

extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x5DE830)
C_diam_map* C_diam_map::D_5DE830(int flags)
{
    Init_5C3200();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
