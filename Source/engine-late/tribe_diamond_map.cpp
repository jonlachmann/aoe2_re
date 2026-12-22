// tribe_diamond_map.cpp: TU292 of the original link order (0x5DE810-0x5DEF00), low confidence; name: inferred: core vt:0x62CEE8 TRIBE_Diamond_Map.
// Classes: vt:0x62CEE8; (tribe) diam_map subclass (minimap)
// Assembled by Scripts/tu_move.py from Source/engine-late/C_vt62CEE8.cpp, Source/sim/C_diam_map.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/engine-late/C_vt62CEE8.cpp
// TRIBE_Diamond_Map — the diam_map-derived minimap with vtable 0x62CEE8 (between the
// RGE diam_map 0x61E9CC and the game minimap 0x62C634, sim/C_diam_map.cpp,
// whose ctor 0x5C3170 calls 0x5DE810 as its base init). Ctor body 0x5DE810,
// deleting dtor 0x5DE830, slot 12 draw 0x5DED00 (inherited by 0x62C634).
#include "sim/C_diam_map.hpp"
#include "Function.hpp"
#include "C_vt62CEE8.hpp"
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x5DE830 — scalar deleting destructor: dtor body 0x5C3200, then free.
extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers

// 0x62CEE8 minimap input slots 28..45 (mouse down/move/up over the diamond).
#ifndef MATCHED_NATIVE
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
class V62CEE8_Player {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10)
    virtual void v44();
    virtual unsigned char Cmd_B4(int a, float x, float y);        // +0xB4
    virtual unsigned char Cmd_B8(int a, float x, float y);        // +0xB8
    virtual unsigned char Cmd_BC(int a, float x, float y);        // +0xBC
    V4(12) virtual void v52(); virtual void v53(); virtual void v54();
    virtual void Goto_DC(float x, float y, float z);              // +0xDC
    void SelectClear_4AD800();
};
#undef V4
static inline ProgInfo* Cfg62CEE8() { return g_game_6645c4->progInfo_24; }

#endif

#ifndef MATCHED_NATIVE
extern int g_6542c0;

#endif

// ---- from Source/sim/C_diam_map.cpp
#include "sim/C_diam_map.hpp"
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


// 0x5DE810 — constructor body of the 0x62CEE8 minimap (between the RGE
// diam_map 0x61E9CC and the game minimap 0x62C634): RGE init 0x443970,
// install vtable 0x62CEE8, clear +0xC4.
MATCH_FUNC(0x5DE810)
TRIBE_Diamond_Map* TRIBE_Diamond_Map::Init_5DE810()
{
    Init_443970();
    *(int*)this = 0x62cee8;   // vptr
    field_c4 = 0;
    return this;
}

MATCH_FUNC(0x5DE830)
C_diam_map* C_diam_map::D_5DE830(int flags)
{
    Init_5C3200();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x5DE850 — slot 28 mouse down: only over a map tile, then the panel base.
MATCH_FUNC(0x5DE850)
int TRIBE_Diamond_Map::Slot28_5DE850(int button, int x, int y, int ctrl, int shift)
{
    short col, row;
    V62CEE8_Tile* tile;
    if (!Pick_445560(x, y, &col, &row, &tile))
        return 0;
    return MouseDown_4A16C0(button, x, y, ctrl, shift);
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DE8A0 — slot 37: in game modes 4..7, 0x4456A0 at the point when cfg
// +0x8E0 == 2 outside the 0x6D/0x6F/0x82..0x88 screens, else capture the mouse.
MATCH_FUNC(0x5DE8A0)
int TRIBE_Diamond_Map::Slot37_5DE8A0(int x, int y, int c, int d)
{
    if (!g_game_6645c4->Hook_41F660(0)) {
        int mode = g_game_6645c4->gameMode_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            int st = g_game_6645c4->field_1DC;
            if (st != 0x6f && st != 0x6d && st != 0x82 && st != 0x83 && st != 0x84
                && st != 0x85 && st != 0x86 && st != 0x87 && st != 0x88
                && Cfg62CEE8()->mode_8e0 == 2) {
                Press_4456A0(x, y);
                return 1;
            }
            if (mode == 4 || mode == 6 || mode == 7)
                CaptureMouse_4A1C70();
            return 1;
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DE970 — slots 39/44: release a held drag when blocked, else drag (0x445750).
MATCH_FUNC(0x5DE970)
int TRIBE_Diamond_Map::Slot39_5DE970(int x, int y, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (g_game_6645c4->Hook_41F660(0)) {
            if (f_158)
                Release_4457F0();
            else
                Hook_4A1CD0();
            return 0;
        }
        if (f_158) {
            Drag_445750(x, y);
            return 1;
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DE9E0 — slot 40: end a drag, else act on the picked tile by game
// screen (0: slot 67 unless cfg +0x8E0 == 2, 4: slot 68, 5: slot 69).
MATCH_FUNC(0x5DE9E0)
int TRIBE_Diamond_Map::Slot40_5DE9E0(int x, int y, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (f_158) {
            Release_4457F0();
            return 1;
        }
        Hook_4A1CD0();
        short col, row;
        V62CEE8_Tile* tile;
        if (!g_game_6645c4->Hook_41F660(0) && g_game_6645c4->gameMode_1D8 != 5
            && Pick_445560(x, y, &col, &row, &tile)) {
            switch (g_game_6645c4->field_1DC) {
            case 5:
                Slot69(x, y);
                return 1;
            case 4:
                Slot68(x, y);
                return 1;
            case 0:
                if (Cfg62CEE8()->mode_8e0 != 2 && Slot67(x, y))
                    return 1;
                break;
            }
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DEB00 — slot 42: 0x4456A0 at the point unless cfg +0x8E0 == 2, where
// game modes 4/6/7 capture the mouse instead.
MATCH_FUNC(0x5DEB00)
int TRIBE_Diamond_Map::Slot42_5DEB00(int x, int y, int c, int d)
{
    if (!g_game_6645c4->Hook_41F660(0)) {
        int mode = g_game_6645c4->gameMode_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            if (Cfg62CEE8()->mode_8e0 == 2) {
                if (mode == 4 || mode == 6 || mode == 7)
                    CaptureMouse_4A1C70();
            } else {
                Press_4456A0(x, y);
            }
            return 1;
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DEB80 — slot 45: end a drag; with +0xF0 in 1..2 and cfg +0x8E0 == 2 on
// screen 0 either slot 67 (d == 0) or player +0xDC at the picked tile centre;
// otherwise game slot 4 (screen != 0) or player 0x4AD800.
MATCH_FUNC(0x5DEB80)
int TRIBE_Diamond_Map::Slot45_5DEB80(int x, int y, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (f_158) {
            Release_4457F0();
            return 1;
        }
        Hook_4A1CD0();
        if (g_game_6645c4->Hook_41F660(0))
            return 0;
        if (b_f0 == 1 || b_f0 == 2) {
            if (Cfg62CEE8()->mode_8e0 == 2) {
                if (!g_game_6645c4->field_1DC && g_game_6645c4->gameMode_1D8 != 5) {
                    if (!d) {
                        if (Slot67(x, y))
                            return 1;
                    } else {
                        short col, row;
                        V62CEE8_Tile* tile;
                        if (Pick_445560(x, y, &col, &row, &tile))
                            player_fc->Goto_DC((float)col + 0.5f, (float)row + 0.5f, 1.0f);
                        return 1;
                    }
                }
            } else if (g_game_6645c4->gameMode_1D8 != 7) {
                if (g_game_6645c4->field_1DC) {
                    g_game_6645c4->slot_004(0, 0);
                    return 0;
                }
                player_fc->SelectClear_4AD800();
            }
        }
    }
    return 0;
}
#endif

// 0x5DED00 — game minimap (vtable 0x62C634) slot 12: diam_map::draw 0x444370
// timed into app stat 7.
MATCH_FUNC(0x5DED00)
void C_diam_map::Draw_5DED00()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    Draw_444370();
    g_game_6645c4->Add_41C800(7, timeGetTime() - t0);
#endif
}

#ifndef MATCHED_NATIVE
// 0x5DED30 — slot 67: player command +0xBC at the centre of the picked tile.
MATCH_FUNC(0x5DED30)
int TRIBE_Diamond_Map::Slot67_5DED30(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_BC(r, (float)col + 0.5f, (float)row + 0.5f);
    return r;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DEDC0 — slot 68: player command +0xB4 at the picked tile, then game slot 4.
MATCH_FUNC(0x5DEDC0)
int TRIBE_Diamond_Map::Slot68_5DEDC0(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_B4(r, (float)col + 0.5f, (float)row + 0.5f);
    g_game_6645c4->slot_004(0, 0);
    return r;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5DEE60 — slot 69: player command +0xB8 at the picked tile, then game slot 4.
MATCH_FUNC(0x5DEE60)
int TRIBE_Diamond_Map::Slot69_5DEE60(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_B8(r, (float)col + 0.5f, (float)row + 0.5f);
    g_game_6645c4->slot_004(0, 0);
    return r;
}
#endif
