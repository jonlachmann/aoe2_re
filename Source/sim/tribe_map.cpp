// tribe_map.cpp: TU265 of the original link order (0x599220-0x59B830), medium confidence; name: inferred: core vt:0x62B308 TRIBE_Map.
// Classes: vt:0x62B308; TRIBE_Map
// Assembled by Scripts/tu_move.py from Source/engine-late/C_vt62D238.cpp, Source/sim/C_vt62B308.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62B308.cpp
#include "C_vt62B308.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt6213C0.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "ui/C_cluster_4ACA10.hpp"

#ifndef MATCHED_NATIVE
// 0x599220 — constructor: map base (0x47B730 with fd/remap, no tiles),
// vtable 0x62B308, optional 0x599820 world object, clear the four +0x916C
// slots and the 256 +0x9180 transition entries, then register the 20
// terrain-edge transitions (0x599DD0).
class C_vt62B308_Base {
public:
    C_vt62B308_Base(int fd, int* remap, char loadTiles);   // 0x47B730
    C_vt62B308_Base(int a1, int a2, int a3, int a4, int a5, int a6, int a7);   // 0x47B840
    ~C_vt62B308_Base();
    virtual void vslot_00();
    char pad_04[0x916c - 4];
};
class C_vt62B308_599220 : public C_vt62B308_Base {
public:
    C_vt62B308_599220(int fd, int* remap, char world);
    virtual void vslot_00();
    void Vt_599820(int a1);
    void SetEntry_599DD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, float a9, float a10);
    int f916c[4];                 // +0x916C
    char pad_917c[4];
    T599220Entry tab_9180[0x100]; // +0x9180
};
#endif

// Scalar deleting destructor wrappers.

// 0x599570 — constructor (8 args): map base 0x47B840 without a2, then
// vtable 0x62B308.
#ifndef MATCHED_NATIVE
class C_vt62B308_599570 : public C_vt62B308_Base {
public:
    C_vt62B308_599570(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
    virtual void vslot_00();
};
#endif

#ifndef MATCHED_NATIVE
// 0x5995D0 — generate a random map from script name.rms: world mode 3 while
// running, seed from the game (+0x48, -1 = rand()) recorded at +0x50 and
// logged, base map setup 0x47C210 (w/h default to +0x08/+0x0C), then the
// 0x2F98C-byte RMS generator (0x4CBD40, string id by map style 9..24) runs
// with the player count optionally overridden.
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: T5995D0World
struct T5995D0Game { char pad_00[0x48]; int seed_48; int pad_4c; int seed_50; };
class T5995D0Rms {
public:
    T5995D0Rms(char* name, int id);   // 0x4CBD40
    virtual ~T5995D0Rms();
    virtual void Run_04();
    char pad_04[0x2f98c - 4];
};
class T5995D0Self {
public:
    void New_47C210(int a1, RGE_Game_World* w, int a3, int width, int height);
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8ee8 - 0x10];
    RGE_Game_World* world_8ee8;     // +0x8EE8
};
extern int g_debug_log_669558;
#include "globals.hpp"
extern int __cdecl sprintf_5FCE14(char* buf, const char* fmt, ...);
typedef int (__cdecl* FnSpr5995D0)(char* buf, const char* fmt, char* a);
#endif

// 0x5998F0 — draw the clamped a3-wide box around (a1,a2); the lit path uses
// a2 as the tile id, the unlit path uses a4.
#include "types/sim/T59ABF0.h"

// 0x599A80 — the widened counterpart of 5999F0: base 0x47ED40 with all six
// arguments, then grow both point pairs by the low byte of a6 plus a5, clear
// the grown rect (0x59B020) and redraw it through 0x59B0E0.
class T47ED40 {
public:
    void ElevLine_47ED40(int x0, int y0, int x1, int y1, int a5, unsigned char a6);
    void Dry_59B020(int x0, int y0, int x1, int y1);
};

// 0x599B40 — paint a line from (x0, y0) to (x1, y1) through slot +0x24 one
// tile step at a time, tracking the touched rect; then (outside world mode 3)
// mark the grown rect on the local player's +0xC0 refresh list, settle it
// (0x47E0D0 with 8, then 0), dry it (0x59B020) and redraw it (0x59B0E0).
#include <math.h>

// 0x599FD0 — find the +0x9180 entry whose stored pair (a5,a6) or (a7,a8)
// matches the item's (word at [ptr+8]+0x10, byte at item+0x35) and return that
// entry's +0x9190 tuple by value; all zero when no item or no hit. The four
// distinct zero registers of the original are the enregistered fields of the
// zeroed return struct.
struct S599FD0Inner {
    char pad_0[0x10];
    short word_10;
};
struct S599FD0Item {
    virtual void D_00(int flags);  // slot 0 deleting destructor
    char pad_4[0x8 - 0x4];
    S599FD0Inner* ptr_8;
    char pad_C[0x29];
    unsigned char field_35;
    char pad_36[0x38 - 0x36];
    float f_38;
    float f_3c;
};

// 0x59A0C0 — look up the +0x9180 record for rect, compute the two float
// positions x*3 + f20 / y*3 + f24, choose the (a5,a6)/(a7,a8) pair (a7 when
// random picks it), place it through player 0's +0xA4 slot, enqueue the 3x3
// footprint cells on the current player's +0xC0 vector, stamp the returned
// object's +0x35 byte and clear the footprint. 0 when out of range. The rect
// is the LAST argument (callers sub esp,0x10 + copy before pushing y, x).
// WIP (383/383 bytes): only the inner-loop start `b = v2 - 1` differs: the
// original recomputes it from [esp+0x1c] each outer pass (lea esi,[edx-1]),
// VC6 here hoists it into a spill slot (and rotates two scratch registers
// after). Tried for/do-while/countdown/`v2 + d` inner loops, a = v1 + c local,
// array/struct v1/v2, dead writes to v2. w8: do-while outer, `v2 + d`/`v2 + k - 1`
// inner loops (48), `b < v2 + 2` bound (35), address-taken v2 via a pointer local
// (VC6 still hoists): no change. The original keeps v1/v2 in frame slots and
// recomputes v2-1 per pass, as if LICM did not run on this loop.
struct S59A0PlayerVT {
#define S59AVT4(n) virtual void p##n##0(); virtual void p##n##1(); virtual void p##n##2(); virtual void p##n##3();
    S59AVT4(0) S59AVT4(4) S59AVT4(8) S59AVT4(12) S59AVT4(16)
    S59AVT4(20) S59AVT4(24) S59AVT4(28) S59AVT4(32) S59AVT4(36)
#undef S59AVT4
    virtual void p400();
    virtual int V41(int id, float a, float b, int c, int d);  // +0xA4
};

// 0x59A9B0 — re-seat the tile pair when it changed; validates the +8/+0xC
// bounds, snaps a partial neighbour back to its old tile when the modulo
// remainder is out of range, then drives the 0x59A3D0/0x59A3B0 slot pair.
// WIP: logic/offsets/callees decode; 400 vs 434 bytes. The gap is epilogue
// duplication: the original keeps a separate `pop edi/esi/ebp; mov al,1; pop
// ebx; ret` epilogue at 0x45 (inherited-true), 0xf0 (unchanged), 0x12a
// (oldx==-1) and 0x1a0 (tail), while ours cross-jumps the inherited-true,
// unchanged and final success exits into one shared 0x187 epilogue (~11 bytes
// x3). Tried explicit returns vs goto fail; VC6 keeps ours' merge.
class T59A9Vt {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15(int a1, int a2);   // slot +0x3C

    char M_59A9B0(int a1, int a2, int a3, int a4);
};

// 0x59AC20 — shore pass over the clamped rect: a terrain-2 tile with no
// water (0x59ABF0) among its 8 neighbours becomes `terrain`; a non-water
// tile with water among them becomes terrain 2 (0x481AA0).
#include "types/sim/T59AC20Map.h"
#define T59AC20(yy, xx) (map->rows[yy][xx].terrain)
#undef T59AC20

// 0x59AF30 — true when none of the 8 neighbours of (x, y) has its +0x04 byte
// set (the tile rows are contiguous, so the rows above/below are -/+width).
struct T59AF30Tile {        // 0x1C bytes (M6213Tile)
    char pad_00[4];
    char f04;               // +0x04
    char pad_05[0x1c - 5];
};

// 0x59B0E0 — paint terrain into the grown rect until stable: each pass grows
// the rect by one, then (pass 0) a land tile with water on two opposite sides,
// or (pass 1) one whose water neighbours touch only diagonally, is filled:
// itself when `terrain` is water (and the tile is free, 0x59AF30), else each
// water neighbour. Finally the shore pass (0x59AC20) and the redraw 0x481BA0.
// WIP (1600 vs 1602): logic, flags and every test/branch match. Remaining is
// register choice only: the prologue takes the width in ecx (ours eax), the
// x loop keeps x1 in eax and reloads the tile pointer at the loop top behind
// a `jmp` (ours keeps x1 in ebx), and (short)(wd + 1) is `lea eax,[edx+1]`
// (ours inc edx). Tried definition orders, function-scope t/flags, permuter.
// W8: the pass-0 arm comes first in the original layout (`xor al,al; test
// pass; jne`), now written that way; the jcc targets still shift by the 2-byte
// size gap, so the line count went 146 -> 154 with only the register picks
// above left. Tried o_nw computed before wd: no change.
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 24 (baseline), no drop.
// Tried split o_nw/o_n/o_ne declarations then assignments (24), offsets short -> int (28), split wd declaration/assignment (24);
// guided_search 24 -> 24.
class T481BA0 {
public:
    void Paint_481BA0(int a1, int a2, int x0, int y0, int x1, int y1, int a7, int a8, int a9);
};

// 0x59B730 — clamp the rect to the map and forward it with a5 to slot +0x44.
struct S59B730VT {
#define S59BVT4(n) virtual void p##n##0(); virtual void p##n##1(); virtual void p##n##2(); virtual void p##n##3();
    S59BVT4(0) S59BVT4(4) S59BVT4(8) S59BVT4(12)
#undef S59BVT4
    virtual void p160();
    virtual void V44(int x0, int y0, int x1, int y1, int a5);  // +0x44
};

// 0x59B780 — for every object of kind `kind` on the tiles of the rect, call
// its slot +0x70.
#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: S59B780Type
struct S59B780Obj {
#define S59BVT4(n) virtual void p##n##0(); virtual void p##n##1(); virtual void p##n##2(); virtual void p##n##3();
    S59BVT4(0) S59BVT4(4) S59BVT4(8) S59BVT4(12) S59BVT4(16) S59BVT4(20) S59BVT4(24)
#undef S59BVT4
    virtual void V70();     // +0x70
    char pad_04[4];
    RGE_Master_Static_Object* type_8;    // +0x08
};
struct S59B780Tile {        // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;  // +0x0D
    char pad_0e[6];
    S59B780Obj** objs_14;   // +0x14
    char pad_18[4];
};
#endif

// 0x599820 — build the 0x5720-byte C_vt4CA000 object (ctor 4CA000 with a1) and
// store it at +0x8EE4.
#ifndef MATCHED_NATIVE
class TNew599820 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599820(int a1);
};

// 0x599880 — build the 0x5720-byte C_vt4C9FA0 object (ctor 4C9FA0 with the
// arguments pushed a1,a4,a3,a2) and store it at +0x8EE4.
class TNew599880 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599880(int p2, int p3, int p4, int p1);
};
#endif
#undef T59AC20

// ---- from Source/engine-late/C_vt62D238.cpp
#include "engine-late/C_vt62D238.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "game/T43A410.hpp"   // sim (+0x68) setter 0x43A410

struct TWorldTileObj;
#include "engine-late/T5E5CF0Map.hpp"

#include "game/C_global_66451C.hpp"   // folded: T5E5CF0Path

#include "types/game/C_cluster_43D450.h"   // folded: T5E5CF0Sim

#include "types/ui/C_global_66DB7C.h"
#include "gfx/C_cluster_45DAB0.hpp"
#include "types/game/C_global_772278.h"
#include "ui/C_cluster_4ACA10.hpp"   // folded: T5E5CF0ObjAC

#include "app/C_vt61CE24.hpp"   // Vector3

#include "ui/C_vt622368.hpp"   // folded: T5E5CF0Player, T5E9990Player

#include "gfx/C_cluster_45DF20.hpp"   // folded: Cfg524F30, Cfg52C240, T5E5CF0Cfg, S45DDB0, C_cluster_45F8A0

#include "types/ui/C_cluster_4A5CE0.h"
#include "ui/C_cluster_49F630.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

typedef void (__cdecl* TWorldLogFn)(int log, const char* fmt, int v);

#include "sim/C_cluster_525610.hpp"   // the sprite record (0x78)
#include "ui/C_cluster_51FB60.hpp"   // the sound record (0x10)
#include "game/C_vt61E15C.hpp"   // the colour table (0x38)

// Base-world sub-objects the load slots create (sizes from operator new).
#include "engine-late/TWorldEntry.hpp"

#include "ui/C_vt6213C0.hpp"   // folded: T5E48C0Map, T5E7330Map
#include "engine-late/C_visgrid.hpp"
#include "sim/C_cluster_524360.hpp"
#include "types/game/C_cluster_43D450.h"   // folded: T5E48C0Sim
#include "types/gfx/PList_4A7900.h"
#include "types/game/C_cluster_42E2F0.h"

// 0x5E4E80 — slot +0xE4: load the saved game `name` (mode 5: the scenario
// test file, 3/4: with a leading time stamp): reset the load globals, shut
// the world down (slot +0xCC), check "VER 9.3" and the save version, load
// through slot +0xE0, pick the next free "Auto-save" name, and for mode 3
// open the recorded game for playback.

// 0x5E5450 — slot +0xE8: start a new game from a setup block: shut down,
// seed the RNG (the sim's path seed in a multiplayer game, else the game's
// fixed seed or rand()), size the map, create gaia and the players, ally
// team mates (and, when any team exists, the "random team" players), reset
// the clocks, then load the scenario (slot +0x80), slot +0x7C (setup +0x2A8
// set) or generate a map (slot +0x6C, then the players get the default AI
// file names), and pick the next free "Auto-save" name. Logs the RNG state
// between steps.
#ifndef MATCHED_NATIVE
#include "types/ui/C_cluster_4AD450.h"
#endif

// 0x5E6A70 — slot +0x70: save the world state: clocks, speed, RNG seed
// (a fresh rand() reseeded after), turn/player state, the map (0x480180),
// the time when a2, +0x70, the 0x274C marker, players (slots +0x84/+0x88,
// then +0x8C), +0x6C (slot +0x0C), per-player game settings and names,
// the sim object, the paths and the effects (data version 11.5).
// (Loop-scoped v/state/len/b put len and v in the dead param homes.)
#include <string.h>
#include "game/C_global_66451C.hpp"

// 0x5E7330 — slot +0x100: write the scenario body: version "1.18", the game
// settings (0x41CCC0), +0x80, +0x6C (slot +0x0C), the map (0x47D7E0), the
// players' first blocks (slot +0x60), then per player the objects of its
// +0x78 and +0x7C lists (type 0x19 and placed type-0x50 ones skipped):
// position, id, master id, +0x48, hit points, the master's attribute and
// the +0x20 link, then the players' second blocks (slot +0x68).
#include "ui/C_vt621200.hpp"   // folded: S599Type, T5E7330Master, TWorldTileMaster

#include "ui/S4CGetBulk.hpp"

#include "ui/S4CGetBulk.hpp"

#include "engine-late/rge_game_world_tribe_map_shared.hpp"   // TWorldTileObj, TWorldTile

#include "sim/C_vt62B308.hpp"
// 0x599E60 — first object on the (a1,a2) cell whose type id is in the
// 0x108..0x111 range; 0 when the cell is out of bounds or empty.
struct S599Obj {
    char pad_00[4];
    int id_4;
    RGE_Master_Static_Object* type_8;                         // +0x08
};

// 0x5EA3A0 — +0x194 cached on first use (-1 = unset) from the game object's
// +0x9BE (0x4219E0). Moved from C_view.cpp (world method: field +0x194 is
// reset to -1 by 0x5E4660).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x5EA510 — vtable slot +0x114: register object `o` under its id (+0x04).
// Ids >= 0 go to +0xAC[id] (mirrored to g_object_table_772274), negative ids to
// +0xB8[-id]; each table grows to max(2*cap, 1.1*id) via new/copy/
// zero-fill/delete. Replacing an existing id-slot with +0x8C set clears it and
// calls the old object's 0x527430. Returns 0 only when the allocation fails.
#include "sim/C_vt627094.hpp"   // folded: TWorldSlotObj

// 0x5EA9D0 — rebuild the players' alliance masks: each player is its own
// ally; "ally with all" players (+0x150) pair with every player both sides
// are neutral to; attribute 183 nonzero allies everyone; then players reached
// through a mutual ally go into +0x128 / +0x12C. Finally refresh the game's
// +0x2C and +0x30 objects (slot +0x20 with 2).
#include "ui/C_vt622368.hpp"

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599220)
C_vt62B308_599220::C_vt62B308_599220(int fd, int* remap, char world)
    : C_vt62B308_Base(fd, remap, 0)
{
    if (world)
        Vt_599820(fd);
    f916c[0] = -1;
    f916c[1] = -1;
    f916c[2] = -1;
    f916c[3] = -1;
    for (int i = 0; i < 0x100; i++) {
        tab_9180[i].f20 = 0;
        tab_9180[i].f24 = 0;
        tab_9180[i].dir[0] = 0;
        tab_9180[i].dir[1] = 0;
        tab_9180[i].dir[2] = 0;
        tab_9180[i].dir[3] = 0;
        tab_9180[i].tile[0] = -1;
        tab_9180[i].tile[1] = -1;
        tab_9180[i].tile[2] = -1;
        tab_9180[i].tile[3] = -1;
    }
    SetEntry_599DD0(1, 0, 0, 0, 0x108, 0x10, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 1, 0, 0, 0x108, 0x12, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 0, 1, 0, 0x108, 0x11, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 0, 0, 1, 0x108, 0x13, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(-1, 0, 0, 0, 0x10a, 0x14, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, -1, 0, 0, 0x109, 0x16, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 0, -1, 0, 0x10a, 0x15, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 0, 0, -1, 0x109, 0x17, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(-1, 1, 0, 0, 0x10e, 0, -1, -1, 1.5f, 2.0f);
    SetEntry_599DD0(0, -1, -1, 0, 0x110, 9, -1, -1, 1.0f, 2.0f);
    SetEntry_599DD0(0, 0, 1, -1, 0x10c, 6, -1, -1, 1.0f, 1.5f);
    SetEntry_599DD0(1, 0, 0, 1, 0x108, 3, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(1, -1, 0, 0, 0x10b, 0xc, -1, -1, 2.0f, 1.5f);
    SetEntry_599DD0(0, 1, 1, 0, 0x108, 0xf, -1, -1, 1.5f, 1.5f);
    SetEntry_599DD0(0, 0, -1, 1, 0x10d, 0xe, -1, -1, 1.5f, 1.0f);
    SetEntry_599DD0(-1, 0, 0, -1, 0x10f, 0xd, -1, -1, 2.0f, 1.0f);
    SetEntry_599DD0(1, 0, 1, 0, 0x108, 4, 0x108, 5, 1.5f, 1.5f);
    SetEntry_599DD0(0, 1, 0, 1, 0x108, 1, 0x108, 2, 1.5f, 1.5f);
    SetEntry_599DD0(-1, 0, -1, 0, 0x10a, 0xb, 0x10a, 0xa, 1.5f, 1.5f);
    SetEntry_599DD0(0, -1, 0, -1, 0x109, 8, 0x109, 7, 1.5f, 1.5f);
}
#endif

MATCH_FUNC(0x599550)
TRIBE_Map* TRIBE_Map::D_599550(int flags)
{
    Init_5995B0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599570)
C_vt62B308_599570::C_vt62B308_599570(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
    : C_vt62B308_Base(a1, a3, a4, a5, a6, a7, a8)
{
}
#endif

MATCH_FUNC(0x5995B0)
void TRIBE_Map::Init_5995B0()
{
    *(int*)((char*)this) = 0x62b308;
    Dtor_47BC70();
}

MATCH_FUNC(0x5995C0)
void TRIBE_Map::InitOffsets_5995C0()
{
    InitOffsets_47BED0();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5995D0)
void TRIBE_Map::Generate_5995D0(int w, int h, char* name, int players)
{
    T5995D0Self* self = (T5995D0Self*)this;
    char mode;
    char buf[260];
    mode = self->world_8ee8->game_state_29;
    self->world_8ee8->game_state_29 = 3;
    int seed = g_game_6645c4->seed_48;
    if (seed == -1)
        seed = rand_5FCA45();
    g_game_6645c4->seed_50 = seed;
    sub_4378C0(g_debug_log_669558, "Random Map Seed = %d", seed);
    if (w < 0)
        w = self->w_08;
    if (h < 0)
        h = self->h_0c;
    srand_5FCA3B(seed);
    self->New_47C210(0, self->world_8ee8, 0, w, h);
    srand_5FCA3B(seed);
    ((FnSpr5995D0)sprintf_5FCE14)(buf, "%s.rms", name);
    g_game_6645c4->M_5BAEE0(name);
    int id = -1;
    switch (g_game_6645c4->Get_5BAEA0()) {
    case 9: id = 0xd3b9; break;
    case 10: id = 0xd3ba; break;
    case 11: id = 0xd3bb; break;
    case 12: id = 0xd3bc; break;
    case 13: id = 0xd3bd; break;
    case 14: id = 0xd3be; break;
    case 15: id = 0xd3bf; break;
    case 16: id = 0xd3c0; break;
    case 17: id = 0xd3c1; break;
    case 18: id = 0xd3c2; break;
    case 19: id = 0xd3c3; break;
    case 20: id = 0xd3c4; break;
    case 21: id = 0xd3c5; break;
    case 22: id = 0xd3c9; break;
    case 24: id = 0xd3c8; break;
    case 23: id = 0xd3ca; break;
    }
    T5995D0Rms* r = new T5995D0Rms(buf, id);
    int old = self->world_8ee8->player_count_48;
    if (players > 0)
        self->world_8ee8->player_count_48 = (short)players;
    r->Run_04();
    if (players > 0)
        self->world_8ee8->player_count_48 = (short)old;
    if (r)
        delete r;
    sub_4378C0(g_debug_log_669558, "After Random Map Generation random number is %d", rand_5FCA45());
    self->world_8ee8->game_state_29 = mode;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599820)
void TRIBE_Map::Vt_599820(int a1)
{
    this->zone_8ee4 = (TGenVt47FD50*)new TNew599820(a1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599880)
void TRIBE_Map::Vt_599880(int p1, int p2, int p3, int p4)
{
    this->zone_8ee4 = (TGenVt47FD50*)new TNew599880(p2, p3, p4, p1);
}
#endif

MATCH_FUNC(0x5998F0)
bool TRIBE_Map::M_5998F0(int a1, int a2, int a3, int a4)
{
    int x0 = a1 - a3;
    int x1 = a1 + a3;
    int y0 = a2 - a3;
    int y1 = a3 + a2;

    if (x0 < 0)
        x0 = 0;
    if (x1 >= this->width)
        x1 = this->width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= this->height)
        y1 = this->height - 1;

    if (((T59ABF0*)this)->M_59ABF0(a4))
    {
        for (int yy = y0; yy <= y1; yy++)
        {
            for (int xx = x0; xx <= x1; xx++)
            {
                if (Free_59AF30(xx, yy))
                    SetTerrain_481AA0(world_8ee8, xx, yy, a4, 0, 0);
            }
        }
    }
    else
    {
        for (int yy = y0; yy <= y1; yy++)
        {
            for (int xx = x0; xx <= x1; xx++)
                SetTerrain_481AA0(world_8ee8, xx, yy, a4, 0, 0);
        }
    }
    return true;
}

// 0x5999F0 — clamp helper call, then normalise the two diagonal point pairs
// around the radius a5 and forward to the 0x59B0E0 drawer (this in ecx).
MATCH_FUNC(0x5999F0)
bool TRIBE_Map::Line_5999F0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    Line_47EB50(a1, a2, a3, a4, a5, a6);

    if (a1 < a3)
    {
        a1 -= a5;
        a3 += a5;
    }
    else
    {
        int t = a1;
        a3 -= a5;
        a1 = a3;
        a3 = t + a5;
    }

    if (a2 < a4)
    {
        a2 -= a5;
        a4 += a5;
    }
    else
    {
        int t = a2;
        a4 -= a5;
        a2 = a4;
        a4 = t + a5;
    }

    Paint_59B0E0(a1 - 2, a2 - 2, a3 + 2, a4 + 2, 1, a6);
    return true;
}

MATCH_FUNC(0x599A80)
bool TRIBE_Map::ElevLine_599A80(int a1, int a2, int a3, int a4, int a5, unsigned char a6)
{
    ((T47ED40*)this)->ElevLine_47ED40(a1, a2, a3, a4, a5, a6);

    if (a1 < a3)
    {
        a1 -= a6 + a5;
        a3 += a6 + a5;
    }
    else
    {
        int t = a1;
        a1 = a3 - a6 - a5;
        a3 = a6 + t + a5;
    }

    if (a2 < a4)
    {
        a2 -= a6 + a5;
        a4 += a6 + a5;
    }
    else
    {
        int t = a2;
        a2 = a4 - a6 - a5;
        a4 = a6 + t + a5;
    }

    a1 -= 2;
    a2 -= 2;
    a3 += 2;
    a4 += 2;
    Dry_59B020(a1, a2, a3, a4);
    Paint_59B0E0(a1, a2, a3, a4, 1, 0);
    return true;
}

MATCH_FUNC(0x599B40)
bool TRIBE_Map::Road_599B40(int x0, int y0, int x1, int y1)
{
    RGE_Map* m = this;
    int minx = x0;
    int miny = y0;
    int maxx = x0;
    int maxy = y0;
    void* player = m->world_8ee8->players_4c[m->world_8ee8->curr_player_94];
    if (x0 < 0)
        x0 = 0;
    if (x1 >= m->width)
        x1 = m->width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= m->height)
        y1 = m->height - 1;
    double dx = x1 - x0;
    double dy = y1 - y0;
    int n = (int)sqrt(dy * dy + dx * dx);
    dx = dx / n;
    dy = dy / n;
    double fx = x0;
    double fy = y0;
    this->Paste_024(x0, y0, &minx, &miny, &maxx, &maxy);
    for (int k = 0; k < n; k++) {
        fx += dx;
        fy += dy;
        this->Paste_024((int)fx, (int)fy, &minx, &miny, &maxx, &maxy);
    }
    if (x1 != fx || y1 != fy)
        this->Paste_024(x1, y1, &minx, &miny, &maxx, &maxy);
    minx--;
    miny--;
    maxx++;
    maxy++;
    if (minx < 0)
        minx = 0;
    if (miny < 0)
        miny = 0;
    if (maxx >= m->width)
        maxx = m->width - 1;
    if (maxy >= m->height)
        maxy = m->height - 1;
    if (m->world_8ee8->game_state_29 != 3) {
        for (int j = miny; j <= maxy; j++)
            for (int i = minx; i <= maxx; i++)
                ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(i, j);
    }
    m->Settle_47E0D0(minx, miny, maxx, maxy, 8);
    m->Settle_47E0D0(minx, miny, maxx, maxy, 0);
    Dry_59B020(minx, miny, maxx, maxy);
    Paint_59B0E0(minx, miny, maxx, maxy, 1, 0);
    return true;
}

// 0x599DD0 — compute the +0x9180 table entry index from (a1..a4), then store
// a5..a8, the float a9 at +0x91A0, a10 at +0x91A4, and a1..a4 at +0x9190..9C.
MATCH_FUNC(0x599DD0)
void TRIBE_Map::SetEntry_599DD0(int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, int a8, float a9, int a10)
{
    int i = a2 + a1 * 4;
    i = a3 + i * 4;
    i = a4 + i * 4 + 0x55;

    int j = i * 5;
    int* p = (int*)((char*)this + j * 8);

    *(int*)((char*)p + 0x9180) = a5;
    *(int*)((char*)p + 0x9184) = a6;
    *(int*)((char*)p + 0x9188) = a7;
    *(int*)((char*)p + 0x918c) = a8;
    *(float*)((char*)this + (i * 5 + 0x1234) * 8) = a9;
    *(int*)((char*)p + 0x91a4) = a10;
    int* q = (int*)((char*)p + 0x9190);
    q[0] = a1;
    q[1] = a2;
    q[2] = a3;
    q[3] = a4;
}

#pragma function(strcmp)
// WIP (25 diff lines, was 195): tiles indexed as c0[row] / rr[col1][row];
// only the prologue registers differ: the original keeps col in esi and row1
// in eax (spilled to [esp+0x10]), ours row1 in esi and col in eax, which also
// moves the rr[col] load ahead of the row*28 multiply. Tried decl order,
// no c0/rr locals (worse), permute.py (no gain).
// W7-8: ralog: ours zeroes i (esi) before the c0 = rr[col] load, so col
// interferes with i and takes eax; check/def order variants and a pad scan
// 0..63 change nothing.
// W8: one loop counter per loop (i/j/k/m): no change.
WIP_FUNC(0x599E60)
S599FD0Item* TRIBE_Map::FindTileObj_599E60(int a1, int a2)
{
    int row = a1 * 3 + 1;
    int col = a2 * 3 + 1;
    int row1 = row + 1;
    if (row1 > width)
        return 0;
    int col1 = col + 1;
    if (col1 > height)
        return 0;
    TWorldTile** rr = (TWorldTile**)rows;
    TWorldTile* c0 = rr[col];
    int i;
    for (i = 0; i < c0[row].count_d; i++) {
        short id = ((S599Obj**)c0[row].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return (S599FD0Item*)c0[row].objs_14[i];
    }
    for (i = 0; i < rr[col1][row].count_d; i++) {
        short id = ((S599Obj**)rr[col1][row].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return (S599FD0Item*)rr[col1][row].objs_14[i];
    }
    for (i = 0; i < c0[row1].count_d; i++) {
        short id = ((S599Obj**)c0[row1].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return (S599FD0Item*)c0[row1].objs_14[i];
    }
    for (i = 0; i < rr[col1][row1].count_d; i++) {
        short id = ((S599Obj**)rr[col1][row1].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return (S599FD0Item*)rr[col1][row1].objs_14[i];
    }
    return 0;
}

#pragma intrinsic(strcmp)
MATCH_FUNC(0x599FD0)
TRect TRIBE_Map::ItemRect_599FD0(S599FD0Item* item)
{
    TRect r;
    r.left = 0;
    r.top = 0;
    r.right = 0;
    r.bottom = 0;
    if (item == 0)
        return r;

    int key = item->field_35;
    int w = item->ptr_8->word_10;
    int* p = (int*)((char*)this + 0x9184);
    int i;
    for (i = 0; i < 0x100; i++, p += 10)
    {
        if (p[-1] == w && p[0] == key)
            return *(TRect*)((char*)this + i * 40 + 0x9190);
        if (p[1] == w && p[2] == key)
            return *(TRect*)((char*)this + i * 40 + 0x9190);
    }
    return r;
}

// 0x59A080 — whether the connection rect (four -1/0/1 sides, passed by
// value) has a tile record: the +0x9180 record (0x28 bytes) at index
// base-4 digits (f0..f3) + 0x55 has a non-negative first field.
MATCH_FUNC(0x59A080)
bool TRIBE_Map::M_59A080(TRect r)
{
    int i = r.left * 4 + r.top;
    i = r.right + i * 4;
    i = r.bottom + i * 4 + 0x55;
    int v = *(int*)((char*)this + i * 40 + 0x9180);
    return v >= 0;
}

// W11: a goto-built outer loop (`outer: b = v2 - 1; ...; if (++c < 2) goto outer;`):
// no change (20). Recommend park.
// 2026-12-21 (wave 6, 20 -> 18): no v2 local, `b = (int)f2 - 1` in the loop (greedy unname sweep).
WIP_FUNC(0x59A0C0)
int TRIBE_Map::M_59A0C0(int ax, int ay, TRect r)
{
    int i = r.left * 4 + r.top;
    i = r.right + i * 4;
    i = r.bottom + i * 4 + 0x55;

    float f1 = (float)(ax * 3) + *(float*)((char*)this + (i * 5 + 0x1234) * 8);
    int j = i * 5;
    int* p = (int*)((char*)this + j * 8);
    float f2 = (float)(ay * 3) + *(float*)((char*)p + 0x91a4);

    int x;
    int y;
    if (*(int*)((char*)p + 0x9188) > -1 && rand_5FCA45() * 2 > 0x7fff)
    {
        x = *(int*)((char*)p + 0x9188);
        y = *(int*)((char*)p + 0x918c);
    }
    else
    {
        x = *(int*)((char*)p + 0x9180);
        y = *(int*)((char*)p + 0x9184);
    }
    if (x >= 0)
    {
#define W59A0 ((TRIBE_World*)world_8ee8)
    int obj = ((S59A0PlayerVT*)W59A0->players_4c[0])->V41(x, f1, f2, 0, 0);
    int c = -1;
    int v1 = (int)f1;
    int b;
    for (; c < 2; c++)
    {
        b = (int)f2 - 1;
        for (int n = 3; n != 0; n--)
        {
            ((S4AF060Vec*)((char*)W59A0->players_4c[W59A0->curr_player_94] + 0xc0))->Add_4AEF90(v1 + c, b);
            b++;
        }
    }

    if (obj != 0)
        *(unsigned char*)((char*)obj + 0x35) = (unsigned char)y;
    W59A0->ClearFootprint_5C9E10(0, x, f1, f2, 1);
#undef W59A0
    return obj;
    }
    return 0;
}

// 0x59A240 — move-to step for direction dir (0 east,1 west,2 south,3 north):
// bump/guard the cell coordinate against width/height, find the tile object at
// (x,y), assign its +0x9190 tuple (599FD0 returns it by value) to rect, add a
// 3x3 footprint around the object's float +0x38/+0x3c position to the current
// player's +0xC0 vector, destroy the object through its slot 0, zero
// rect[opposite-dir] and rebuild the footprint through 59A0C0(x, y, rect).
MATCH_FUNC(0x59A240)
void TRIBE_Map::Step_59A240(int x, int y, int dir)
{
    switch (dir)
    {
    case 0:
        if (++x >= this->width)
            return;
        break;
    case 1:
        if (x <= 0)
            return;
        --x;
        break;
    case 2:
        if (y <= 0)
            return;
        --y;
        break;
    case 3:
        if (++y >= this->height)
            return;
        break;
    default:
        break;
    }

    S599FD0Item* found = FindTileObj_599E60(x, y);
    TRect rect;
    rect = ItemRect_599FD0(found);
    if (found == 0)
        return;

    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            TRIBE_World* world = (TRIBE_World*)this->world_8ee8;
            S59A0PlayerVT* player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];
            ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(
                (int)found->f_38 + i, (int)found->f_3c + j);
        }
    }

    found->D_00(1);
    int k = Opposite_59A3B0(dir);
    ((int*)&rect)[k] = 0;
    M_59A0C0(x, y, rect);
}

// 0x59A3B0 — return the opposite direction (dir + 2 modulo 4).
MATCH_FUNC(0x59A3B0)
int TRIBE_Map::Opposite_59A3B0(int dir)
{
    int d = dir + 2;
    if (d >= 4)
        d -= 4;
    return d;
}

// 0x59A3D0 — set side dir of the connection piece at (x, y) to val (0 =
// choose 1 then -1) and re-seat it: drop the old piece's footprint, step the
// neighbours that no longer connect (all but keep when keep >= 0, else keep
// at most a two-sided pair), try the pair with the new side and step out
// whatever does not fit, then rebuild the piece. Returns the side value used.
MATCH_FUNC(0x59A3D0)
int TRIBE_Map::M_59A3D0(int x, int y, int dir, int val, int keep)
{
    S599FD0Item* found = FindTileObj_599E60(x, y);
    TRect rect;
    rect = ItemRect_599FD0(found);
    int idxA = -1;
    int idxB = -1;
    int valA = 0;
    int valB = 0;
    int cur = ((int*)&rect)[dir];
    if (cur != 0)
    {
        if (val == 0)
            return cur;
        if (val == cur)
            return val;
    }
    if (found != 0)
    {
        for (int i = -1; i < 2; i++)
        {
            for (int j = -1; j < 2; j++)
            {
                TRIBE_World* world = (TRIBE_World*)this->world_8ee8;
                S59A0PlayerVT* player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];
                ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(
                    (int)found->f_38 + i, (int)found->f_3c + j);
            }
        }
        found->D_00(1);
    }
    int k;
    if (keep != dir && keep >= 0)
    {
        for (k = 0; k < 4; k++)
        {
            if (k != keep)
            {
                Step_59A240(x, y, k);
                ((int*)&rect)[k] = 0;
            }
        }
    }
    else
    {
        int n = 0;
        for (k = 0; k < 4; k++)
        {
            if (((int*)&rect)[k] != 0 && k != dir)
                n++;
        }
        if (n == 2)
        {
            for (k = 0; k < 4; k++)
            {
                int v = ((int*)&rect)[k];
                if (v != 0 && k != dir)
                {
                    if (idxA < 0)
                    {
                        idxA = k;
                        valA = v;
                    }
                    else
                    {
                        idxB = k;
                        valB = v;
                    }
                    ((int*)&rect)[k] = 0;
                }
            }
        }
    }
    int ret;
    if (val != 0)
    {
        ret = val;
        ((int*)&rect)[dir] = ret;
        if (idxA > -1)
        {
            ((int*)&rect)[idxA] = valA;
            if (!M_59A080(rect))
            {
                ((int*)&rect)[idxA] = 0;
                Step_59A240(x, y, idxA);
            }
        }
        if (idxB > -1)
        {
            ((int*)&rect)[idxB] = valB;
            if (!M_59A080(rect))
            {
                ((int*)&rect)[idxB] = 0;
                Step_59A240(x, y, idxB);
            }
        }
        if (!M_59A080(rect))
        {
            for (k = 0; k < 4; k++)
            {
                if (k != dir && ((int*)&rect)[k] != 0)
                {
                    Step_59A240(x, y, k);
                    ((int*)&rect)[k] = 0;
                }
            }
        }
    }
    else
    {
        ret = 1;
        ((int*)&rect)[dir] = 1;
        if (idxA > -1)
        {
            ((int*)&rect)[idxA] = valA;
            if (M_59A080(rect))
                goto stepB;
            ((int*)&rect)[idxA] = 0;
        }
        if (idxB > -1)
        {
            ((int*)&rect)[idxB] = valB;
            if (!M_59A080(rect))
                ((int*)&rect)[idxB] = 0;
            else
            {
                valB = 0;
                goto stepA;
            }
        }
        if (M_59A080(rect))
            goto stepA;
        ((int*)&rect)[dir] = -1;
        ret = -1;
        if (idxA > -1)
        {
            ((int*)&rect)[idxA] = valA;
            if (M_59A080(rect))
                goto stepB;
            ((int*)&rect)[idxA] = 0;
        }
        if (idxB > -1)
        {
            ((int*)&rect)[idxB] = valB;
            if (!M_59A080(rect))
                ((int*)&rect)[idxB] = 0;
            else
            {
                valB = 0;
                goto stepA;
            }
        }
        if (!M_59A080(rect))
        {
            for (k = 0; k < 4; k++)
            {
                if (k != dir && ((int*)&rect)[k] != 0)
                {
                    Step_59A240(x, y, k);
                    ((int*)&rect)[k] = 0;
                }
            }
        }
    stepA:
        if (valA)
            Step_59A240(x, y, idxA);
    stepB:
        if (valB)
            Step_59A240(x, y, idxB);
    }
    M_59A0C0(x, y, rect);
    return ret;
}

// 0x59A8C0 — look up the item at (x, y), run the 59A240 neighbour pass for
// every set direction of its +0x9180 tuple, enqueue its 3x3 footprint on the
// current player's +0xC0 vector and delete it.
MATCH_FUNC(0x59A8C0)
void TRIBE_Map::RemoveItem_59A8C0(int x, int y)
{
    S599FD0Item* found = FindTileObj_599E60(x, y);
    TRect rect = ItemRect_599FD0(found);
    if (found == 0)
        return;
    rect = ItemRect_599FD0(found);
    for (int k = 0; k < 4; k++)
    {
        if (((int*)&rect)[k])
            Step_59A240(x, y, k);
    }
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            TRIBE_World* world = (TRIBE_World*)this->world_8ee8;
            S59A0PlayerVT* player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];
            ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(
                (int)found->f_38 + i, (int)found->f_3c + j);
        }
    }
    found->D_00(1);
}

// 0x59A9B0 — move the 3x3 cell cursor (+0x916C..+0x917C) to the cell of
// (a1,a2) unless the inherited test accepts it; snaps along one axis when the
// point stays inside the old cell's band, then redraws the old and new cell
// edges (0x59A3D0). The early fails are one `||` test (VC6 moves its return-0
// block to the end); the "unchanged" test re-reads +0x916C so the qx = oldx
// arm is not jump-threaded past it.
MATCH_FUNC(0x59A9B0)
char TRIBE_Map::M_59A9B0(int a1, int a2, int a3, int a4)
{
    int qx = a1 / 3;
    int qy = a2 / 3;
    if (M_47EED0(a1, a2, a3, a4))
        return 1;
    int oldx = this->cellX_916c;
    int oldy;
    int rx;
    int ry;
    int mode;
    int t1;
    int t2;
    this->cellQx_9174 = qx;
    this->cellQy_9178 = qy;
    if ((oldx == qx && this->cellY_9170 == qy) ||
        qx * 3 + 2 >= this->width ||
        qy * 3 + 2 >= this->height || qx < 0 || qy < 0)
        return 0;
    if (oldx != -1)
    {
        oldy = this->cellY_9170;
        if (oldy != -1)
        {
            rx = a1 - oldx * 3;
            ry = a2 - oldy * 3;
            if (rx >= 3 || rx <= -1)
                qy = oldy;
            else
            {
                if (ry < 3)
                {
                    if (ry > -1)
                        return 0;
                }
                qx = oldx;
            }
        }
    }
    if (qx == this->cellX_916c && qy == this->cellY_9170)
        return 1;
    if ((unsigned char)a4 != 0)
    {
        ((T59A9Vt*)this)->Vt_15(qx, qy);
        return 1;
    }
    if (oldx == -1)
    {
        this->cellX_916c = qx;
        this->cellY_9170 = qy;
        this->cellT_917c = oldx;
        return 1;
    }
    if (oldx < qx)
        mode = 0;
    else if (oldx > qx)
        mode = 2;
    else
    {
        oldy = this->cellY_9170;
        mode = 1;
        if (oldy >= qy)
            mode = 3;
    }
    t1 = M_59A3D0(oldx, this->cellY_9170, mode, 0,
                   this->cellT_917c);
    t2 = Opposite_59A3B0(mode);   // 0x59A3B0 (own method; S59A3B0 in free_sim is its folded twin)
    this->cellT_917c = t2;
    this->cellX_916c = qx;
    this->cellY_9170 = qy;
    M_59A3D0(qx, qy, t2, t1, -1);
    return 1;

}

// 0x59AB70 — refresh the +0x916C..+0x917C cell record when the divided
// (a1,a2) cell differs, then forward the six bounds to the inherited line
// drawer and report success.
MATCH_FUNC(0x59AB70)
bool TRIBE_Map::Line_59AB70(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (this->cellQx_9174 != a1 / 3 ||
        this->cellQy_9178 != a2 / 3)
    {
        this->cellX_916c = -1;
        this->cellY_9170 = -1;
        this->cellQx_9174 = -1;
        this->cellQy_9178 = -1;
        this->cellT_917c = -1;
    }
    Line_47EEE0(a1, a2, a3, a4, a5, a6);
    return 1;
}

MATCH_FUNC(0x59ABF0)
char __stdcall sub_59ABF0(char a1)
{
    if (a1 == 1)
        return a1;
    if (a1 == 22)
        return 1;
    if (a1 == 4)
        return 1;
    if (a1 == 23)
        return 1;
    char result = (a1 == 26);
    return result;
}

#define T59AC20(yy, xx) (map->rows[yy][xx].terrain)
MATCH_FUNC(0x59AC20)
void TRIBE_Map::Shore_59AC20(int x0, int y0, int x1, int y1, int terrain)
{
    RGE_Map* map = this;
    T59AC20Map* w = (T59AC20Map*)this;
    int hmax = map->height - 1;
    int wmax = map->width - 1;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->width)
        x1 = wmax;
    if (y1 >= map->height)
        y1 = hmax;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            char wet;
            if (T59AC20(y, x) == 2) {
                wet = 0;
                if ((y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x)))
                    || (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x))))
                    wet = 1;
                if (x > 0) {
                    if (w->IsWater_59ABF0(T59AC20(y, x - 1))
                        || (y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x - 1)))
                        || (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x - 1))))
                        wet = 1;
                }
                if (x < wmax) {
                    if (w->IsWater_59ABF0(T59AC20(y, x + 1)))
                        continue;
                    if (y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x + 1)))
                        continue;
                    if (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x + 1)))
                        continue;
                }
                if (wet == 1)
                    continue;
                SetTerrain_481AA0(map->world_8ee8, x, y, terrain, 0, 0);
            } else {
                if (w->IsWater_59ABF0(T59AC20(y, x)))
                    continue;
                wet = 0;
                if ((y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x)))
                    || (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x))))
                    wet = 1;
                if (x > 0) {
                    if (w->IsWater_59ABF0(T59AC20(y, x - 1))
                        || (y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x - 1)))
                        || (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x - 1))))
                        wet = 1;
                }
                if (x < wmax) {
                    if (w->IsWater_59ABF0(T59AC20(y, x + 1))
                        || (y > 0 && w->IsWater_59ABF0(T59AC20(y - 1, x + 1)))
                        || (y < hmax && w->IsWater_59ABF0(T59AC20(y + 1, x + 1))))
                        goto shore;
                }
                if (wet != 1)
                    continue;
            shore:
                SetTerrain_481AA0(map->world_8ee8, x, y, 2, 0, 0);
            }
        }
    }
}

MATCH_FUNC(0x59AF30)
bool TRIBE_Map::Free_59AF30(int x, int y)
{
    RGE_Map* map = this;
    T59AF30Tile* t = ((T59AF30Tile**)map->rows)[y] + x;
    if (x > 0 && t[-1].f04)
        return false;
    int w = map->width;
    int wmax = w - 1;
    if (x < wmax && t[1].f04)
        return false;
    if (y > 0) {
        if (t[-w].f04)
            return false;
        if (x > 0 && t[-w - 1].f04)
            return false;
        if (x < wmax && t[1 - w].f04)
            return false;
    }
    if (y < map->height - 1) {
        if (t[w].f04)
            return false;
        if (x > 0 && t[w - 1].f04)
            return false;
        if (x < wmax && t[w + 1].f04)
            return false;
    }
    return true;
}

// 0x59B020 — over the clamped rect, turn every water tile (0x59ABF0) whose
// neighbours are not all free (0x59AF30) into terrain 0 (0x481AA0).
MATCH_FUNC(0x59B020)
void TRIBE_Map::Dry_59B020(int x0, int y0, int x1, int y1)
{
    RGE_Map* map = this;
    T59AC20Map* w = (T59AC20Map*)this;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->width)
        x1 = map->width - 1;
    if (y1 >= map->height)
        y1 = map->height - 1;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (w->IsWater_59ABF0(map->rows[y][x].terrain) && !Free_59AF30(x, y))
                SetTerrain_481AA0(map->world_8ee8, x, y, 0, 0, 0);
        }
    }
}

// 2026-12-21 (wave 5, 24 -> 10): the two south-diagonal offsets as `short o_sw = wd - 1; short o_se =
// wd + 1;` next to o_nw/o_n/o_ne (C2 still computes them at their uses, but the prologue now takes
// the width in ecx and the se offset is `lea eax,[edx+1]`). Left: x1 in ebx through the x loop (the original
// reloads it into eax at the latch and copies it to ebx after the loop), so the loop top differs.
// 2026-12-21 (wave 6, 10 -> 9): the x loop steps `t++, x++` (t first). Left: the latch reloads t into edx
// and x1 into eax (copied to ebx after the loop), ours t eax / x1 ebx; `row[x]` / `&rows[y][x]` per
// iteration: 382 / 419, `x1 >= x`: 11.
// 2026-12-22 wave 8 (9 -> 6): the x-loop body under `if (!IsWater(cur)) {..}` instead of `if (IsWater(cur))
// continue;` (the latch reload of t into eax and the x1 copy to ebx are now the original's). Left: the sw
// `bad` test keeps n/e in edx/ecx for its last term (original compares their stack homes each time);
// `!n && !e`, `!(e || n)`: no change.
// 2026-12-22 wave 9 (6): ralog: n and e are split pieces with negative priority (-64, edx; ecx) in the sw
// test, still coloured (a free register); the original reads their stack homes. ifswap/armswap/contwrap/
// sinkinc/xshape over the body: none.
WIP_FUNC(0x59B0E0)
void TRIBE_Map::Paint_59B0E0(int x0, int y0, int x1, int y1, int a5, int terrain)
{
#ifndef MATCHED_NATIVE
    RGE_Map* map = this;
    T59AC20Map* w = (T59AC20Map*)this;
    short wd = (short)map->width;
    short o_nw = -1 - wd;
    short o_n = -wd;
    short o_ne = 1 - wd;
    short o_sw = wd - 1;
    short o_se = wd + 1;
    char changed;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->width)
        x1 = map->width - 1;
    if (y1 >= map->height)
        y1 = map->height - 1;
    do {
        changed = 0;
        if (x0 > 0)
            x0--;
        if (y0 > 0)
            y0--;
        if (x1 < map->width - 1)
            x1++;
        if (y1 < map->height - 1)
            y1++;
        for (int pass = 0; pass < 2; pass++) {
            for (int y = y0; y <= y1; y++) {
                M6213Tile* t = &map->rows[y][x0];
                for (int x = x0; x <= x1; t++, x++) {
                    char cur = t->terrain;
                    if (!w->IsWater_59ABF0(cur)) {
                        short nw = 0, n = 0, ne = 0, e = 0, se = 0, s = 0, sw = 0, wt = 0;
                        if (y > 0 && w->IsWater_59ABF0(t[o_n].terrain))
                            n = 1;
                        if (y < map->height - 1 && w->IsWater_59ABF0(t[wd].terrain))
                            s = 1;
                        if (x > 0 && w->IsWater_59ABF0(t[-1].terrain))
                            wt = 1;
                        if (x < map->width - 1 && w->IsWater_59ABF0(t[1].terrain))
                            e = 1;
                        if (y > 0) {
                            if (x > 0 && w->IsWater_59ABF0(t[o_nw].terrain))
                                nw = 1;
                            if (x < map->width - 1 && w->IsWater_59ABF0(t[o_ne].terrain))
                                ne = 1;
                        }
                        if (y < map->height - 1) {
                            if (x > 0 && w->IsWater_59ABF0(t[o_sw].terrain))
                                sw = 1;
                            if (x < map->width - 1 && w->IsWater_59ABF0(t[o_se].terrain))
                                se = 1;
                        }
                        char bad = 0;
                        if (pass == 0) {
                            if (!((n && s) || (e && wt)))
                                continue;
                        } else {
                            if (nw && ((ne && !n) || (e && !ne) || (sw && !wt) || (s && !sw) || (se && !s && !e)))
                                bad = 1;
                            if (ne && !bad && ((nw && !n) || (wt && !nw) || (se && !e) || (s && !se) || (sw && !wt && !s)))
                                bad = 1;
                            if (se && !bad && ((ne && !e) || (n && !ne) || (sw && !s) || (wt && !sw) || (nw && !wt && !n)))
                                bad = 1;
                            if (sw && !bad && ((nw && !wt) || (n && !nw) || (se && !s) || (e && !se) || (ne && !e && !n)))
                                bad = 1;
                            if (!bad)
                                continue;
                        }
                        if (w->IsWater_59ABF0((char)terrain)) {
                            if (!Free_59AF30(x, y))
                                continue;
                            SetTerrain_481AA0(map->world_8ee8, x, y, terrain, 0, 0);
                        } else {
                            if (nw)
                                SetTerrain_481AA0(map->world_8ee8, x - 1, y - 1, terrain, 0, 0);
                            if (n)
                                SetTerrain_481AA0(map->world_8ee8, x, y - 1, terrain, 0, 0);
                            if (ne)
                                SetTerrain_481AA0(map->world_8ee8, x + 1, y - 1, terrain, 0, 0);
                            if (e)
                                SetTerrain_481AA0(map->world_8ee8, x + 1, y, terrain, 0, 0);
                            if (se)
                                SetTerrain_481AA0(map->world_8ee8, x + 1, y + 1, terrain, 0, 0);
                            if (s)
                                SetTerrain_481AA0(map->world_8ee8, x, y + 1, terrain, 0, 0);
                            if (sw)
                                SetTerrain_481AA0(map->world_8ee8, x - 1, y + 1, terrain, 0, 0);
                            if (wt)
                                SetTerrain_481AA0(map->world_8ee8, x - 1, y, terrain, 0, 0);
                        }
                        changed = 1;
                    }
                }
            }
        }
    } while (changed);
    Shore_59AC20(x0, y0, x1, y1, terrain);
    ((T481BA0*)this)->Paint_481BA0(0, 0, x0, y0, x1, y1, 0, 0, 0);
#endif
}

MATCH_FUNC(0x59B730)
bool TRIBE_Map::M_59B730(int x0, int y0, int x1, int y1, int a5)
{
    RGE_Map* map = this;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->width)
        x1 = map->width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->height)
        y1 = map->height - 1;
    ((S59B730VT*)this)->V44(x0, y0, x1, y1, a5);
    return true;
}

MATCH_FUNC(0x59B780)
bool TRIBE_Map::KillType_59B780(int x0, int y0, int x1, int y1, char kind)
{
#ifndef MATCHED_NATIVE
    int n = 0;
    for (int x = x0; x <= x1; x++) {
        for (int y = y0; y <= y1; y++) {
            S59B780Tile* t = &((S59B780Tile**)this->rows)[y][x];
            for (int i = 0; i < t->count_d; i++) {
                S59B780Obj* o = t->objs_14[i];
                if (o->type_8->type == kind)
                    o->V70();
                n++;
            }
        }
    }
#endif
    return true;
}
