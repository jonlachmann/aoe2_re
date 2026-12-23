// rge_map.cpp: TU101 of the original link order (0x47B730-0x4834F0), low confidence; name: inferred: core vt:0x6213C0 RGE_Map.
// Classes: vt:0x6213C0 nv:0x4824B0 nv:0x480C20 nv:0x47C210 nv:0x47C850 nv:0x482F10; RGE_Map
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_47DA00.cpp, Source/ui/C_cluster_480C20.cpp, Source/ui/C_vt6213C0.cpp, Source/ui/S47D9F0.cpp, Source/ui/S47FE40.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x47FE40.

// ---- from Source/ui/C_vt6213C0.cpp
#include "C_vt6213C0.hpp"
#include "crt/crt_callees.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "matched_mem.h"
#include "ui/S47GetBulk.hpp"
#include <math.h>

// 0x47F770 — report two fields of a member object when present.

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

extern void __cdecl sub_4BE980(int fd, void* buf, int n);
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x47B730 — load constructor: read the 0x9158-byte map block from fd, then
// reset the runtime pointers (+0x8E8C rows etc.), take the world from the
// game object, clear the obstruction map global, load the terrain and border
// shapes (ids remapped through remap), the tiles when loadTiles, and clear
// the four 17-entry tables at +0x9048.

#include "ui/C_vt6213C0.hpp"

#ifndef MATCHED_NATIVE
// 0x47B840 — constructor: tile geometry from (w, h, elev), the 19 per-direction
// offset triples, cleared terrain/border records, then the terrain and border
// tables loaded by name (ids remapped through remap); runtime pointers reset.
#define S8(o) (*(short*)((char*)this + (o)))
#define I8(o) (*(int*)((char*)this + (o)))
#undef S8
#undef I8
#endif

#ifndef MATCHED_NATIVE
// 0x47BC70 — destructor body (called by the scalar deleting dtor 0x47B820):
// release the +0x8EEC object, the zone map, the shape cache (0x483010), the
// tile objects and blocks, the terrain/border shapes, the +0x8EF0/+0x8EF4
// objects, the extent tables, the obstruction map (+0x8EE0), the copied
// block (+0x8EF8) and the object-list pools (0x482410).
#include "engine-late/C_zonemap.hpp"
#include "types/engine-late/C_cluster_5DE730.h"
#include "engine-late/C_occgrid.hpp"
#include "ui/C_cluster_49B030.hpp"
class TZone_47BC70 { public: virtual void Delete(int flags); };

#endif

// 0x47BED0 — default tile geometry (+0x8EAE..+0x8EB6) and the 19 per-direction
// offset triples (0x4813D0).
#define S8(o) (*(short*)((char*)this + (o)))
#undef S8

// 0x47C120 / 0x47C180 — build the 0x5720-byte zone map (+0x8EE4) by loading
// it from fd (ctor 0x4C0F90) or from four arguments (ctor 0x4C0AE0).
// local view kept: address-named ctor view (real C++ ctors give the EH frame).
class TZoneNew_47C120 {
public:
    TZoneNew_47C120(int fd);                            // 0x4C0F90
    TZoneNew_47C120(int a1, int a2, int a3, int a4);    // 0x4C0AE0
    void Save_4C1240(int fd);                           // 0x4C1240
    char pad_00[0x5720];
};

// 0x47C1F0/0x47C200 — map flag bytes +0x8ECD/+0x8ECE (local setter view).

// 0x47C990 — stamp an object footprint [x0..x1]x[y0..y1] (clamped) rooted
// at (x, y): the root tile gets kind 0x40 and the extent index from
// 0x47CDF0, every other tile kind 0x20 with its (dy, dx) step back towards
// the root packed through the 0x653108 / 0x6530C0 tables. False when the
// root lies outside the rectangle or the rectangle misses the map.
#ifndef MATCHED_NATIVE
extern int g_link_delta_6530c0[16];
extern signed char g_link_nibble_653108[];
#endif

// 0x47CC40 — follow the tile links (+0x0B kind 0x20, steps from +0x0C via
// the 0x6530C0 table) from (x, y) back to the owning tile; true with its
// position, false off the map. A bad link breaks into the debugger.

// 0x47CCF0 — like 0x47CC40, but return the footprint rectangle of the
// object rooted at the found tile (extent table +0x8ED8); false off the map
// or on a tile without one.

// 0x47D220 — save the footprint extents: counts, the extent table and each
// extent's edge-tile pair list (count + pairs).
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);

// 0x47D410 — tile-space point (x, y) to screen: clamp into the map, take
// the tile and the in-tile fraction, interpolate the height offset from the
// tile's slope shape (+0x04, 17 kinds; `flag` marks the shapes that raise
// the far corner), then project like 0x482270 onto the tile's screen origin
// (+0x00/+0x02); rel subtracts the view scroll. Reading t->elev twice (not
// one float local) keeps the original's spilled elevation and early z.
extern int g_scroll_x_77221c;
extern int g_scroll_y_772220;

// 0x47D8B0 — load what 0x47D7E0 saved: resize (0x47C270), read the tile
// bytes, then re-derive the elevation shading (0x4817A0) and repaint
// (0x481BA0) the whole map.
#include "ui/C_vt6213C0.hpp"

// 0x47E0D0 — settle the elevation inside [x0..x1]x[y0..y1]: repeatedly grow
// it by two, remove pinches (0x47DD60), raise/level tiles whose higher
// diagonal neighbours are not joined along an edge, until neither that nor
// a smoothing pass (0x47DA10) changes anything; then refresh the area.
// WIP: 6 instructions differ (was 8; permute: dead pad-local groups at
// function/row-loop/if(f) kept for gain; two neutral paren removals omitted).
// Left: the `changed = 0` store matches with a single store at the loop top
// (a second one after the += 2 moved it behind the param spills); the
// `this` reload before the row loop (ours before edi, original after), and
// the se test / sw store use inc/dec edx where the original builds the index
// with lea eax,[edx+-1] (w stays in edx). Tried (short)(1 + w), permute.
#ifndef MATCHED_NATIVE
// W5-04: short dl/dr locals, (short)(w + -1), -ul/-ur: no change (lea vs inc stays).
// blk-near 2026-12-18: 4 tries + cached guided_search (no improvement), best blk 6 (baseline), no drop.
// Tried pointer form (t + (short)(w+1))->elev (6), outer row loop as while (6), inner tile loop as while (6),
// nested if splitting x < width - 1 from elev test (6).
// close-wave 2026-12-18: pickdiff -l: the w+1 temp of the se test and the w-1 temp of the sw store
// take a copy hint (`pref edx`, the dying w load) in ours; the orig's lea eax means no hint there.
// Spellings of the index all normalise (1 + w, w + (short)1, (int)/(unsigned) casts, w - -1, 1u: 6);
// e < t[..].elev 8; (unsigned short)(w + 1) gives the lea eax (blk 5) but zero-extends: not taken.
// 2026-12-21 wave 4: the pads act on C2's heap layout (cross-jump join/pred order in jumps.sh), not on
// the symbol count: any 3 dead `int padN = 0` anywhere give 6, fewer 8; enum SymPad 0..30, renames of
// any length, blank lines, real named locals (b = e, row, dl/dr), flag-init forms: no effect.
// 2026-12-21 wave 5: pads removed; dl/dr named next to ul/up/ur (as the matched 0x47DD60): 4. Left: the
// reload order of the spilled y0 (edi) and this (ebx) at the row-loop head and before the final call.
// Then the width read of the first x1 clamp through an inline accessor fixes the row-loop head (4 -> 2;
// accx/sitegreedy: every other width/height/elev site neutral or worse). Left: the reload order before the
// Smooth call (orig x0 esi, x1 edi, this ebx, y0 ebp; ours y0 second).
// 2026-12-22 wave 7: sched.sh puts the four reloads in one window at equal priority (20) in IL order
// x0, y0, x1, this (symbol order); the original's x0, x1, this, y0 is our ralog colour order, so its
// reloads look like split pieces made in colour order. SymPad 0..70 flat; whatif forcing of any of
// the four ranges (even at its own priority) gives 200+; y declared at function scope, `int y = y0;`
// before the loop, `!= 0` spellings of the do-while test, the 11 sweep tools: no change (2).
static inline int Wd47E0D0(RGE_Map* p) { return p->width; }

#endif

#ifndef MATCHED_NATIVE
// 0x47F7A0 — rotate the copied block (+0x8EF8) by 90 degrees (cw or ccw):
// object positions and angles, then the terrain/elevation bytes into fresh
// buffers; w and h swap.
#define COPY_8EF8 field_9150
#undef COPY_8EF8

// 0x47F9F0 — mirror the copied block (+0x8EF8) in place: horiz flips x
// (object x and angle pi - a), else y (object y and angle -a); then swap the
// terrain/elevation bytes column- or row-wise.
#define COPY_8EF8 ((M6213Copy*)self->field_9150)
static inline char Flip47F9F0(RGE_Map* self, M6213Copy* c, char horiz)
{
    int w1 = c->w - 1;
    int h1 = c->h - 1;
    int hw = c->w / 2;
    int hh = c->h / 2;
    int i;
    for (i = 0; i < c->nObj; i++) {
        if (horiz) {
            COPY_8EF8->objs[i].x = (float)COPY_8EF8->w - COPY_8EF8->objs[i].x;
            COPY_8EF8->objs[i].angle = 3.1415927f - COPY_8EF8->objs[i].angle;
            if (COPY_8EF8->objs[i].angle < 0.0f)
                COPY_8EF8->objs[i].angle += 6.2831855f;
        } else {
            COPY_8EF8->objs[i].y = (float)COPY_8EF8->h - COPY_8EF8->objs[i].y;
            COPY_8EF8->objs[i].angle = -COPY_8EF8->objs[i].angle;
            if (COPY_8EF8->objs[i].angle < 0.0f)
                COPY_8EF8->objs[i].angle += 6.2831855f;
        }
        c = COPY_8EF8;
    }
    if (horiz) {
        for (int r = 0; r <= h1; r++) {
            int a = COPY_8EF8->w * r;
            int b = a + w1;
            for (int j = 0; j < hw; j++) {
                unsigned char t = COPY_8EF8->terrain[a];
                COPY_8EF8->terrain[a] = COPY_8EF8->terrain[b];
                COPY_8EF8->terrain[b] = t;
                t = COPY_8EF8->elev[a];
                COPY_8EF8->elev[a] = COPY_8EF8->elev[b];
                COPY_8EF8->elev[b] = t;
                a++;
                b--;
            }
        }
        return 1;
    }
    for (int r = 0; r < hh; r++) {
        int a = COPY_8EF8->w * r;
        int b = COPY_8EF8->w * (h1 - r);
        for (int j = 0; j <= w1; j++) {
            unsigned char t = COPY_8EF8->terrain[a];
            COPY_8EF8->terrain[a] = COPY_8EF8->terrain[b];
            COPY_8EF8->terrain[b] = t;
            t = COPY_8EF8->elev[a];
            COPY_8EF8->elev[a] = COPY_8EF8->elev[b];
            COPY_8EF8->elev[b] = t;
            a++;
            b++;
        }
    }
    return 1;
}
#undef COPY_8EF8

#endif

#include "ui/C_vt6213C0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "globals.hpp"

#ifndef MATCHED_NATIVE
// 0x4C5540 generator object (0x2F98C bytes) built by 0x47FC30.
// local view kept: its owner class (vtable at the 0x4C5540 ctor) has no header yet.
class TGen47FC30 {
public:
    TGen47FC30(int a1, int a2);   // 0x4C5540
    virtual ~TGen47FC30();
    virtual void Run_04();
    char pad_04[0x2f98c - 4];
};

// Guest vtable of the +0x8EE4 land generator (RGE_RMM_Database_Module has no C++ vptr).
// local view kept: RGE_RMM_Database_Module's slots are not modelled as virtuals.
class TGenVt47FD50 {
public:
    virtual void s00();
    virtual void Run_04();
    virtual void s08();
    virtual void s0c();
    virtual void s10();
    virtual void s14();
    virtual void Setup_18(RGE_Map* map, void* world, int a3, int a4, int a5);
    virtual void Finish_1c();
};

#endif

// 0x47FE40 (load the map) lives in ui/S47FE40.cpp: it starts its own TU.

#ifndef MATCHED_NATIVE
// Guest vtable 0x6213C0 view (the class itself has no C++ vptr).

#endif

#ifndef MATCHED_NATIVE
// 0x47F030 (slot +0x24) — paste the copied block (+0x8EF8) centred on
// (x, y): terrain and elevation bytes per tile, clear the object lists of
// the covered tiles (the column test uses the height, as the original), then
// recreate the block's objects through their owners (player slot +0x5C).
// Grows the caller's rect to the pasted area.
class M6213CopyPlayer {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16();
    virtual void Make_5c(float x, float y, float z, short id, int state, float angle);   // +0x5C
};
struct M6213CopyWorld {
    char pad_00[0x4c];
    M6213CopyPlayer** players;  // +0x4C
    void Make(int i, float x, float y, M6213CopyObj* o) { players[i]->Make_5c(x, y, 0.0f, o->id, 2, o->angle); }
};
#define COPY_8EF8 field_9150
#undef COPY_8EF8

#endif

#ifndef MATCHED_NATIVE
// 0x47F260 (slot +0x28) — clip the end points to the map, step along the
// line in unit increments and apply the slot +0x24 brush (0x47F030) at every
// step and the exact end point while it grows the touched rect, then settle
// (0x47E0D0) that rect.

#endif

#ifndef MATCHED_NATIVE
// 0x47F3F0 — copy the tile rect [x0..x1]x[y0..y1] (corners sorted and
// clipped) into a fresh copied block (+0x8EF8): the objects of every tile
// (type id, owner index, position relative to (x0, y0), angle for type class
// > 30), then the terrain and elevation bytes row by row.
#define COPY_8EF8 field_9150
#define TLIST(y, x) ((M6213List*)&rows[y][x])
#undef TLIST
#undef COPY_8EF8

#endif

extern float g_save_version_6611fc;

// 0x4802A0 — save the whole map block (0x9158 bytes) with each enabled
// terrain's / border's sound pointer (+0x24) replaced by its id (+0x0C) or -1,
// then the zone map (+0x8EE4).
struct M6213Sound { char pad_00[0xc]; short id_0c; };
#ifndef MATCHED_NATIVE
struct M6213Raw { int d[0x9158 / 4]; };
#endif

extern void __cdecl sub_499BC0(char** dst, char* a, char* b);

// 0x480430 — read the terrain table (text: a row count, then per row the
// terrain index, two names, ids, colours, frame counts and flags, 19 frame
// runs and the per-terrain pairs) into the terrain records; every record is
// disabled first. fclose runs even when fopen failed (original).
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);    // fscanf
typedef int (__cdecl* M6213Scan1)(void* f, char* fmt, short* a);
extern char __cdecl sub_499BA0(unsigned char* a1);
typedef int (__cdecl* M6213Scan2)(void* f, char* fmt, short* a, short* b);
typedef int (__cdecl* M6213Scan23)(void* f, char* fmt, short*, char*, char*, int*, int*, int*,
                                   short*, short*, short*, short*, short*, short*, short*,
                                   float*, float*, short*, short*, short*, short*, short*,
                                   short*, short*, short*);

// 0x480820 — the same for the 16 border records (19 x 12 frame runs).
typedef int (__cdecl* M6213Scan16)(void* f, char* fmt, short*, char*, char*, int*, short*, short*,
                                   short*, short*, short*, short*, short*, float*, float*,
                                   short*, short*, short*);

// 0x480AD0 — read the terrain object table (text: a count, then lines of
// terrain, object id, density, placement) into the enabled terrain records
// (at most 30 each). fclose runs even when fopen failed (original).
typedef int (__cdecl* M6213Scan4)(void* f, char* fmt, short* a, short* b, short* c, short* d);

extern int g_explored_mask_77220c;

// Object-list block pool (size classes at +0x8F24, class table at +0x8F00).
// The pool helpers ignore `this`; callers still pass the map in ecx.
#ifndef MATCHED_NATIVE

// sub_4829B0 (VA 0x4829B0) - stdcall: pushes node's +0x18 onto b's front,
// stores b as the new +0x18 head, and increments +0x28.
struct S4829B0 {
    char pad_00[0x18];
    void* field_18;
    char pad_1C[0x28 - 0x1C];
    int field_28;
};

// sub_4829D0 (VA 0x4829D0) - stdcall: clears the four dwords at
// p+0x34..+0x40.
struct S4829D0 {
    char pad_00[0x34];
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
};

#endif

// 0x482D90 — size the shape cache by physical memory: up to 34 MB preload
// the 17 shapes (+0x9114, ids at res+0x39C), otherwise allocate a zeroed
// cache of 400 / 1200 / 2500 entries (over 34 / 40 / 64 MB).
// W5-04: no `cap` local -- the else-arm stores 400 again (VC6 merges the two
// stores); a ternary copied into a local took a copy-hint pick and shifted the
// scratch-register round robin of both later arms.
#include "crt/win32_imports.hpp"
struct M6213MemStatus {
    unsigned long dwLength;
    unsigned long dwMemoryLoad;
    unsigned long dwTotalPhys;
    unsigned long dwAvailPhys;
    unsigned long dwTotalPageFile;
    unsigned long dwAvailPageFile;
    unsigned long dwTotalVirtual;
    unsigned long dwAvailVirtual;
};
class M6213Shape {
public:
    M6213Shape(int res);        // 0x51E9E0 (TShape resource ctor)
    char body_[0x1c];
};

// Shape cache (+0x9034..+0x9158): per kind (17) a list of nodes (head
// +0x9048, tail +0x908C) whose object holds a loaded shape, and a free list
// (+0x90D0) whose nodes keep a spare shape in their first word.
struct M6213CObj {
    short x;                    // +0x00
    short y;                    // +0x02
    unsigned char kind;         // +0x04 shape slot 0..16
    char pad_05[0xb];
    TShape* shape;        // +0x10
};
struct M6213CNode {
    M6213CObj* p;                    // +0x00 M6213CObj* (in use) / spare shape (free list)
    M6213CNode* next;           // +0x04
};
// The +0x9034 object (view): scroll origin and the shape resource ids.
class M6213View {
public:
    char pad_00[0xf8];
    int x_f8;                   // +0xF8
    int y_fc;                   // +0xFC
    char pad_100[0x39c - 0x100];
    int res_39c[17];            // +0x39C
    int W_5C07A0();
    int H_5C05A0();
};

// 0x483080 — give object o a shape of its kind: the preloaded one, a spare
// from the free list, a new one while the cache has room, else steal one
// from an off-screen object (own kind first, then a spare of another kind,
// then any other kind's off-screen object, shrinking the window each round).
// WIP: register roles: the original keeps o in esi only in the top half
// (reloaded from its arg slot below), the null constant in ebx there and
// x0 in ebx through the search loops, and reloads +0x9034 twice for the
// window; ours keeps o in ebx throughout and x0..y1 on the stack. Tried
// break/goto exits, the view load order, permute.

// 0x483470 — release object o's cached shape: move its node from the kind's
// in-use list to the free list (the node keeps the shape). int 3 when the
// node is missing.

#undef S8
#undef I8
#undef COPY_8EF8
#undef TLIST

// ---- from Source/ui/C_cluster_480C20.cpp
// C_cluster_480C20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt6213C0.hpp"
#include "matched_mem.h"

// 0x480C20 — map: clear a tile's own units (optionally only the unit types of
// terrain `only`, keeping master ids in [keepMin, keepMax]) and then spawn the
// tile terrain's units (density /1000 per placement, centralize 0 = random
// offset, 1 = tile centre). Terrain array (0x1A0 each) at map +0x8C.
// WIP: register allocation. Original keeps y in ebp through the spawn loop and
// re-converts (int)x/(int)y per use; ours CSEs the tile-index conversions into
// stack temps, which also merges the two RemoveObj call sites into one tail
// and moves every later stack slot.
extern bool ClipRect_5CFA40(short* x0, short* y0, short* x1, short* y1, int minx, int miny,
                            int maxx, int maxy);
class RGE_Static_Object;
class S480C20Player;

class S480C20Master {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Create_1c(S480C20Player* pl, float x, float y, int z);
    virtual void v20();
    virtual char CheckPlacement_24(S480C20Player* pl, float x, float y, int* out_id,
                                   char a4, char a5, int a6, char a7, char a8, char a9,
                                   RGE_Static_Object* skip, int a11);
    char pad_04[0x10 - 4];
    short id;                   // +0x10
};

#include "sim/C_vt627094.hpp"   // folded: S480C20Obj

class S480C20Player {
public:
    char pad_00[0x74];
    S480C20Master** masters;    // +0x74
};

#include "ui/C_vt6213C0.hpp"

struct S481AA0Sub {             // player +0xC0
    void Touch_4AEF90(int x, int y);
};

struct S481AA0Player {
    char pad_00[0xc0];
    S481AA0Sub fc0;             // +0xC0
};

#include "engine-late/C_vt62D238.hpp"   // folded: DmWorld, PWorld_4A7720, S481AA0World, S574CA0World, World52F510, World5677B0, World569DD0, World_9710, T580BF0World, World_55CD10

// The map (same object as RGE_Map: tile rows at +0x8E8C).

// 0x47C210 — new map: resize to w x h (0x47C270), then paint all of it with
// terrain `terr` for player `pl`, bracketed by the world's clock reset and
// player init.
#include "engine-late/C_vt62D238.hpp"

// 0x47C270 — resize the map to w x h: clear the players' visibility maps and
// free the tile objects / blocks / pools, allocate the tile block, shade map
// and row tables, set every elevation to 1, project the tiles, then rebuild
// the +0x8EEC/+0x8EF0/+0x8EF4 helpers, the obstruction map and the pools.
#include "ui/C_cluster_49A240.hpp"   // folded: T49AC40Map, T622368L_49A240
#include "ui/C_vt622368.hpp"   // folded: T47C270Player
class T47C270Tobj { public: void Dtor_51EAE0(); };
class T5EC440 {
public:
    T5EC440(void* map);         // 0x5EC440
    void Dtor_5EC460();
    char pad[0xc];
};
class T5DE630 {
public:
    T5DE630(int w, int h);      // 0x5DE630
    void Dtor_5DE730();
    char pad[0xc];
};
class T5DCC40 {
public:
    T5DCC40(int n, int m);      // 0x5DCC40
    void Dtor_5DCD10();
    char pad[0x24];
};
class T49AFB0 {
public:
    T49AFB0();                  // 0x49AFB0
    ~T49AFB0();                 // 0x49B030 (non-virtual: `delete` = dtor + free)
    void Dtor_49B030();
    void Init_49B1D0(void* world);
    char pad[0x210];
};
struct S47C270Map {
    int vt_00;
    M6213Tile* tiles;         // +0x04
    int width;                  // +0x08
    int height;                 // +0x0C
    int pixW;                   // +0x10
    int pixH;                   // +0x14
    char pad_18[0x8e8c - 0x18];
    M6213Tile** rows;         // +0x8E8C
    int f8e90;                  // +0x8E90
    int f8e94;                  // +0x8E94
    float fw;                   // +0x8E98
    float fh;                   // +0x8E9C
    float fw1;                  // +0x8EA0
    float fh1;                  // +0x8EA4
    char pad_8ea8[0x8eae - 0x8ea8];
    short tileW;                // +0x8EAE
    short tileH;                // +0x8EB0
    char pad_8eb2[0x8ec4 - 0x8eb2];
    unsigned char* shade;       // +0x8EC4
    unsigned char** shadeRows;  // +0x8EC8
    char pad_8ecc[0x8ee0 - 0x8ecc];
    T49AFB0* obst;              // +0x8EE0
    char pad_8ee4[4];
    RGE_Game_World* world;        // +0x8EE8
    T5EC440* s8eec;             // +0x8EEC
    T5DE630* s8ef0;             // +0x8EF0
    T5DCC40* s8ef4;             // +0x8EF4
};
#include "types/ui/C_cluster_482F10.h"
#ifndef MATCHED_NATIVE
// WIP: 60 diff lines, all in the last two delete blocks + EH tail: the original
// caches +0x8EF4/+0x8EE0 in edi (like the first two); caching them here (or all
// four, or via a shared local/inline helper) flips the allocator: const -1 takes
// ebx instead of ebp, const 1 is not registered (ebx in the original, push/pop
// scoped to the first half) and h stays in ebp, moving the float/new temp slot
// from [esp+0x14] to h's home (71-136 lines). Tried all 81 cached/uncached/
// helper/shared-local combinations and permute.py --climb 8.
// W8-5 (45 -> 40): fw1/fh1 add the rdata 1.0f global (alias keeps the second
// fadd after the width store) and width = w moves before fh1 (hill-climb).
// Left: the delete blocks above (caching both again: 56), and the shade alloc
// loads height before width (swapping the operands changes nothing).
extern float g_flt_1_61c598;            // 1.0f
// WIP: 38 instructions differ (was 40; permute: field pointer f10p = &t->f10 for the zero store). Left: delete-block cached pointers and shade alloc load order.
// 2026-12-21 wave 3: both last deletes cached (`T* p = m->s8ef4/obst`): 28 (orig shape for the
// deletes, but #-1 -8 takes ebx over #1 -9: #1 is live through the rows/elev/Refresh blocks and
// needs +2, or #-1 -1). Cross of cached x {h*w, w*h} x {Refresh locals, RefreshAll} x {elev store
// forms} x {row-offset local, rows[height] local} x {s8ef0 new local}: 15..63, none below 15.
// 2026-12-21 wave 6 (15 -> 5): accgreedy: the first tile loop's height and the obst free
// argument through inline accessors (15 -> 10); then s8ef4 cached as the first two deletes
// (7) and the shade size as `this->width * m->height` (the original loads height first: 5).
// Left: the obst delete block (orig caches it in edi; caching it here: 26, the #1/#-1 and h
// colours flip as in wave 3).
static inline int MapH47C270(S47C270Map* p) { return p->height; }
// 2026-12-22 wave 7: MATCH: the obst block is a plain `if (m->obst) delete m->obst;` with a non-virtual
// ~T49AFB0 (VC6 keeps the pointer in edi for the dtor and operator delete), then the shade size is
// `m->width * m->height` again.
#endif

// 0x481410 — pixel offset (px, py) inside a tile -> fractional tile coords
// (*outX, *outY), corrected for the tile's slope shape (+4, see 0x481DA0).
// Tile pixel size at +0x8EAE/+0x8EB0. The slope tests compare against the raw
// py, not the normalized y (original behaviour).
struct S481410Tile {
    unsigned char pad_00[4];
    unsigned char shape;        // +0x04
};

// 0x481DA0 — map tile slope shape from the 8 neighbours' elevation: 0 = flat,
// 5..8 / 0xd..0x10 = one or two raised edges, 1..4 / 9..12 = raised corner.
// Map object: width +8, height +0xc, tile rows +0x8E8C (0x1C-byte tiles).
struct S481DA0Tile {            // 0x1C bytes
    unsigned char pad_00[6];
    unsigned char elev;         // +0x06
    unsigned char pad_07[0x1c - 7];
};

// ---- from Source/ui/S47D9F0.cpp
#include "ui/S47D9F0.hpp"

// ---- from Source/ui/C_cluster_47DA00.cpp
#include "C_cluster_47DA00.hpp"

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47B730)
RGE_Map* RGE_Map::Load_47B730(int fd, int* remap, char loadTiles)
{
    *(int*)this = 0x6213c0;
    this->sub_8eec = 0;
    sub_4BE980(fd, this, 0x9158);
    this->world_8ee8 = g_game_6645c4->world_41C;
    this->tiles_04 = 0;
    *(int*)((char*)this + 0x8ec4) = 0;
    rows = 0;
    this->field_9150 = 0;
    this->shadeRows = 0;
    *(int*)((char*)this + 0x8ee0) = 0;
    g_object_manager_66db74 = 0;
    this->poolsInit_8efc = 0;
    cls_8f00 = 0;
    LoadTerrainShapes_480360(remap);
    LoadBorderShapes_480750(remap);
    this->nExt_8ed0 = 0;
    this->capExt_8ed4 = 0;
    this->ext_8ed8 = 0;
    this->pairs_8edc = 0;
    if (loadTiles)
        Load_47C120(fd);
    this->cache_903c = 0;
    this->cap_9040 = 0;
    this->n_9044 = 0;
    this->preload_9038 = 0;
    int* t = (&this->tab_9048[0]);
    for (int i = 0; i < 0x11; i++) {
        t[0x33] = 0;
        t[0] = 0;
        t[0x11] = 0;
        t[0x22] = 0;
        t++;
    }
    this->res_9034 = 0;
    return this;
}
#endif

MATCH_FUNC(0x47B820)
RGE_Map* RGE_Map::D_47B820(int flags)
{
    (this)->Dtor_47BC70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#define I8(o) (*(int*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
#define S8(o) (*(short*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47B840)
RGE_Map* RGE_Map::Ctor_47B840(char* bordName, char* terrName, int unused, short w, short h, short elev, int* remap)
{
    int i, j;
    *(int*)this = 0x6213c0;
    sub_8eec = 0;
    zone_8ee4 = 0;
    field_9150 = 0;
    world_8ee8 = g_game_6645c4->world_41C;
    S8(0x8eae) = w;
    S8(0x8eb0) = h;
    halfTileX_8eb4 = w / 2;
    halfTileY_8eb2 = h / 2;
    S8(0x8eb6) = elev;
    int e = elev / 2;
    width = 0;
    height = 0;
    I8(0x10) = 0;
    I8(0x14) = 0;
    poolsInit_8efc = 0;
    cls_8f00 = 0;
    I8(0x8e90) = 0;
    I8(0x8e94) = 0;
    I8(0x8e98) = 0;
    I8(0x8e9c) = 0;
    I8(0x8ea0) = 0;
    I8(0x8ea4) = 0;
    SetOff_4813D0(0, S8(0x8eae), S8(0x8eb0), 0);
    SetOff_4813D0(1, S8(0x8eae), S8(0x8eb6), -e);
    SetOff_4813D0(2, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), e);
    SetOff_4813D0(3, S8(0x8eae), S8(0x8eb0), -e);
    SetOff_4813D0(4, S8(0x8eae), S8(0x8eb0), -e);
    SetOff_4813D0(5, S8(0x8eae), S8(0x8eb6), -e);
    SetOff_4813D0(6, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), e);
    SetOff_4813D0(7, S8(0x8eae), S8(0x8eb6), -e);
    SetOff_4813D0(8, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), e);
    SetOff_4813D0(9, S8(0x8eae), S8(0x8eb6), -e);
    SetOff_4813D0(10, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), e);
    SetOff_4813D0(11, S8(0x8eae), S8(0x8eb0), -e);
    SetOff_4813D0(12, S8(0x8eae), S8(0x8eb0), -e);
    SetOff_4813D0(13, S8(0x8eae), S8(0x8eb6), -e);
    SetOff_4813D0(14, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), e);
    SetOff_4813D0(15, S8(0x8eae), S8(0x8eb0), e);
    SetOff_4813D0(16, S8(0x8eae), S8(0x8eb0), e);
    SetOff_4813D0(17, halfTileX_8eb4, S8(0x8eb0), 0);
    SetOff_4813D0(18, halfTileX_8eb4, S8(0x8eb0), 0);
    S8(0x8eb8) = 0;
    S8(0x8eba) = 0;
    nTerr_8ea8 = 0;
    S8(0x8eac) = 0;
    S8(0x8ebc) = 0;
    S8(0x8ebe) = 0;
    S8(0x8ec0) = 0;
    S8(0x8ec2) = 0;
    *((char*)this + 0x8ecc) = 0;
    all_visible_8ecd = 0;
    no_fog_8ece = 1;
    for (i = 0; i < 32; i++) {
        trec[i].nObj_19c = 0;
        trec[i].dim_rows_c2 = 0;
        trec[i].dim_cols_c4 = 0;
        for (j = 0; j < 30; j++) {
            trec[i].objId_106[j] = 0;
            trec[i].objDens_142[j] = 0;
        }
        for (j = 0; j < 32; j++)
            trec[i].borders_c6[j] = 0;
        trec[i].h.shape_20 = 0;
        trec[i].h.sound_24 = 0;
    }
    for (i = 15; i >= 0; i--) {
        brec[i].h.shape_20 = 0;
        brec[i].h.sound_24 = 0;
    }
    LoadTerrains_480430(terrName, remap);
    LoadBorders_480820(bordName, remap);
    nExt_8ed0 = 0;
    capExt_8ed4 = 0;
    ext_8ed8 = 0;
    pairs_8edc = 0;
    tiles_04 = 0;
    I8(0x8ec4) = 0;
    rows = 0;
    I8(0x8ec8) = 0;
    sub_8ef0 = 0;
    I8(0x8ef4) = 0;
    I8(0x8ee0) = 0;
    g_object_manager_66db74 = 0;
    cache_903c = 0;
    cap_9040 = 0;
    n_9044 = 0;
    preload_9038 = 0;
    int* t = tab_9048;
    for (i = 0; i < 0x11; i++) {
        t[0x33] = 0;
        t[0] = 0;
        t[0x11] = 0;
        t[0x22] = 0;
        t++;
    }
    res_9034 = 0;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
// The tile test reads t->f10 and only then loads it into o (`if (t->f10) { o =
// t->f10; ...}`): that keeps &rows[y][x] unfolded and y in ecx.
MATCH_FUNC(0x47BC70)
void RGE_Map::Dtor_47BC70()
{
    TZoneMapList* s = (TZoneMapList*)sub_8eec;
    *(int*)this = 0x6213c0;
    if (s) {
        s->Clear_5EC460();
        free_5F90B0(s);
    }
    if (zone_8ee4)
        ((TZone_47BC70*)zone_8ee4)->Delete(1);
    FreeShapes_483010();
    if (tiles_04) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                M6213Tile* t = &rows[y][x];
                if (t->f10) {
                    TShape* o = (TShape*)t->f10;
                    o->~TShape();
                    free_5F90B0(o);
                }
            }
        }
        free_5F90B0(tiles_04);
    }
    if (*(void**)((char*)this + 0x8ec4))
        free_5F90B0(*(void**)((char*)this + 0x8ec4));
    if (rows)
        free_5F90B0(rows);
    if (this->shadeRows)
        free_5F90B0(this->shadeRows);
    int i;
    for (i = 31; i >= 0; i--) {
        TShape* sh = trec[i].h.shape_20;
        if (sh) {
            sh->~TShape();
            free_5F90B0(sh);
            trec[i].h.shape_20 = 0;
        }
    }
    for (i = 15; i >= 0; i--) {
        TShape* sh = brec[i].h.shape_20;
        if (sh) {
            sh->~TShape();
            free_5F90B0(sh);
            brec[i].h.shape_20 = 0;
        }
    }
    C_cluster_5DE730* s0 = (C_cluster_5DE730*)sub_8ef0;
    if (s0) {
        s0->Dtor_5DE730();
        free_5F90B0(s0);
    }
    OccGrid* s4 = *(OccGrid**)((char*)this + 0x8ef4);
    if (s4) {
        s4->Free_5DCD10();
        free_5F90B0(s4);
    }
    if (nExt_8ed0 > 0 && pairs_8edc) {
        for (i = 0; i < nExt_8ed0; i++)
            free_5F90B0(pairs_8edc[i]);
    }
    if (pairs_8edc)
        free_5F90B0(pairs_8edc);
    if (ext_8ed8)
        free_5F90B0(ext_8ed8);
    RGE_Object_Manager* ob = *(RGE_Object_Manager**)((char*)this + 0x8ee0);
    if (ob) {
        ob->Dtor_49B030();
        free_5F90B0(ob);
        g_object_manager_66db74 = 0;
    }
    if (field_9150) {
        if (field_9150->objs)
            free_5F90B0(field_9150->objs);
        if (field_9150->terrain)
            free_5F90B0(field_9150->terrain);
        if (field_9150->elev)
            free_5F90B0(field_9150->elev);
        free_5F90B0(field_9150);
    }
    FreePools_482410();
}
#endif

#undef S8
#define S8(o) (*(short*)((char*)this + (o)))
MATCH_FUNC(0x47BED0)
void RGE_Map::InitOffsets_47BED0()
{
    S8(0x8eae) = 0x40;
    S8(0x8eb0) = 0x20;
    halfTileX_8eb4 = 0x20;
    halfTileY_8eb2 = 0x10;
    S8(0x8eb6) = 0x10;
    SetOff_4813D0(0, S8(0x8eae), S8(0x8eb0), 0);
    SetOff_4813D0(1, S8(0x8eae), S8(0x8eb6), -8);
    SetOff_4813D0(2, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), 8);
    SetOff_4813D0(3, S8(0x8eae), S8(0x8eb0), -8);
    SetOff_4813D0(4, S8(0x8eae), S8(0x8eb0), -8);
    SetOff_4813D0(5, S8(0x8eae), S8(0x8eb6), -8);
    SetOff_4813D0(6, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), 8);
    SetOff_4813D0(7, S8(0x8eae), S8(0x8eb6), -8);
    SetOff_4813D0(8, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), 8);
    SetOff_4813D0(9, S8(0x8eae), S8(0x8eb6), -8);
    SetOff_4813D0(10, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), 8);
    SetOff_4813D0(11, S8(0x8eae), S8(0x8eb0), -8);
    SetOff_4813D0(12, S8(0x8eae), S8(0x8eb0), -8);
    SetOff_4813D0(13, S8(0x8eae), S8(0x8eb6), -8);
    SetOff_4813D0(14, S8(0x8eae), S8(0x8eb0) + S8(0x8eb6), 8);
    SetOff_4813D0(15, S8(0x8eae), S8(0x8eb0), 8);
    SetOff_4813D0(16, S8(0x8eae), S8(0x8eb0), 8);
    SetOff_4813D0(17, halfTileX_8eb4, S8(0x8eb0), 0);
    SetOff_4813D0(18, halfTileX_8eb4, S8(0x8eb0), 0);
}

MATCH_FUNC(0x47C120)
void RGE_Map::Load_47C120(int fd)
{
    zone_8ee4 = (TGenVt47FD50*)new TZoneNew_47C120(fd);
}

MATCH_FUNC(0x47C180)
void RGE_Map::Make_47C180(int a1, int a2, int a3, int a4)
{
    zone_8ee4 = (TGenVt47FD50*)new TZoneNew_47C120(a2, a3, a4, a1);
}

MATCH_FUNC(0x47C1F0)
void RGE_Map::SetByte_47C1F0(unsigned char v)
{
    this->all_visible_8ecd = v;
}

MATCH_FUNC(0x47C200)
void RGE_Map::SetByte_47C200(unsigned char v)
{
    this->no_fog_8ece = v;
}

MATCH_FUNC(0x47C210)
void RGE_Map::New_47C210(S480C20Player* pl, RGE_Game_World* world, unsigned char terr, int w,
                                  int h)
{
    Resize_47C270(w, h);
    if (world)
        world->Reset_5E3090();
    Paint_481BA0(pl, (int)world, 0, 0, w - 1, h - 1, terr, 1, 0);
    if (world)
        world->PlayersInit_5E4630();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47C270)
void RGE_Map::Resize_47C270(int w, int h)
{
    S47C270Map* m = (S47C270Map*)this;
    int i, y, x;
    if (w > 0 && h > 0) {
        if (m->tiles) {
            if (m->world) {
                int n = m->world->player_count_48;
                for (i = 0; i < n; i++) {
                    if (m->world->players_4c && m->world->players_4c[i]) {
                        ((C_cluster_49A240*)m->world->players_4c[i]->list_78)->Clear_49AC40();
                        ((C_cluster_49A240*)m->world->players_4c[i]->list_7c)->Clear_49AC40();
                        ((C_cluster_49A240*)m->world->players_4c[i]->list_80)->Clear_49AC40();
                    }
                }
            }
            FreeShapes_483010();
            for (y = 0; y < MapH47C270(m); y++) {
                for (x = 0; x < m->width; x++) {
                    M6213Tile* t = &m->rows[y][x];
                    T47C270Tobj* o = (T47C270Tobj*)t->f10;
                    if (o) {
                        int* f10p = &t->f10;
                        o->Dtor_51EAE0();
                        free_5F90B0(o);
                        (*f10p) = 0;
                    }
                }
            }
            free_5F90B0(m->tiles);
            FreePools_482410();
        }
        if (m->shade)
            free_5F90B0(m->shade);
        if (m->rows)
            free_5F90B0(m->rows);
        if (m->shadeRows)
            free_5F90B0(m->shadeRows);
        m->fw = (float)w;
        m->fh = (float)h;
        m->fw1 = m->fw + g_flt_1_61c598;
        m->width = w;
        m->fh1 = m->fh + g_flt_1_61c598;
        m->height = h;
        m->f8e90 = 0;
        m->f8e94 = 0;
        m->pixW = m->tileW * w;
        m->pixH = m->tileH * h;
        m->tiles = (M6213Tile*)calloc_5F8FF0(w * h, 0x1c);
        m->shade = (unsigned char*)calloc_5F8FF0(m->width * m->height, 1);
        m->rows = (M6213Tile**)calloc_5F8FF0(m->height + 1, 4);
        m->shadeRows = (unsigned char**)calloc_5F8FF0(m->height + 1, 4);
        for (y = 0; y < m->height; y++) {
            m->rows[y] = &m->tiles[y * m->width];
            m->shadeRows[y] = m->shade + y * m->width;
        }
        m->rows[m->height] = m->tiles;
        m->shadeRows[m->height] = m->shade;
        for (y = 0; y < m->height; y++)
            for (x = 0; x < m->width; x++)
            {
                M6213Tile* t = &m->rows[y][x];
                t->elev = 1;
            }
        Refresh_47C870(0, 0, m->width - 1, m->height - 1);
        {
            T5EC440* p = m->s8eec;
            if (p) {
                p->Dtor_5EC460();
                free_5F90B0(p);
            }
        }
        m->s8eec = new T5EC440(this);
        {
            T5DE630* p = m->s8ef0;
            if (p) {
                p->Dtor_5DE730();
                free_5F90B0(p);
            }
        }
        m->s8ef0 = new T5DE630(w, h);
        {
            T5DCC40* p = m->s8ef4;
            if (p) {
                p->Dtor_5DCD10();
                free_5F90B0(p);
            }
        }
        m->s8ef4 = new T5DCC40(m->world->player_count_48, 0x40);
        if (m->obst)
            delete m->obst;
        m->obst = new T49AFB0();
        g_object_manager_66db74 = (RGE_Object_Manager*)m->obst;
        m->obst->Init_49B1D0(m->world);
        InitPools_4822E0();
    }
}
#endif

// 0x47C6B0 — initialise every tile to the given terrain/elevation with all
// other fields cleared (+0x08/+0x0E = 0xFF), then reproject the whole map.
MATCH_FUNC(0x47C6B0)
void RGE_Map::Init_47C6B0(unsigned char terrain, unsigned char elev)
{
    for (int y = 0; y < height; y++) {
        M6213Tile* p = rows[y];
        for (int x = 0; x < width; x++) {
            p->shade = 0;
            p->terrain = terrain;
            p->elev = elev;
            p->f00 = 0;
            p->f02 = 0;
            p->f07 = 0;
            p->f08 = 0xff;
            p->f09 = 0;
            p->f0a = 0;
            p->link_0c = 0;
            p->flags = 0;
            p->f0e = 0xff;
            p->f0f = 0;
            p->f10 = 0;
            p++;
        }
    }
    Refresh_47C870(0, 0, width - 1, height - 1);
}

// 0x47C740 — mark every tile in the (normalised, clamped) rectangle dirty
// (+0x07 = 0xCC) and store v at +0x0A; nothing when it misses the map.
MATCH_FUNC(0x47C740)
void RGE_Map::Fill_47C740(int x0, int y0, int x1, int y1, unsigned char v)
{
    int t;
    if (x0 > x1) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x1 < 0 || y1 < 0 || x0 >= width || y0 >= height)
        return;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (int y = y0; y <= y1; y++) {
        M6213Tile* p = &rows[y][x0];
        for (int x = x0; x <= x1; x++) {
            p->f07 = 0xcc;
            p->f0a = v;
            p++;
        }
    }
}

// 0x47C800 — reset every tile's +0x07/+0x09/+0x0A to 0 and +0x08/+0x0E to 0xFF.
MATCH_FUNC(0x47C800)
void RGE_Map::Reset_47C800()
{
    for (int y = 0; y < height; y++) {
        M6213Tile* p = rows[y];
        for (int x = 0; x < width; x++) {
            p->f07 = 0;
            p->f08 = 0xff;
            p->f0e = 0xff;
            p->f09 = 0;
            p->f0a = 0;
            p++;
        }
    }
}

// 0x47C850 — refresh the whole map rectangle by forwarding width-1/height-1.
MATCH_FUNC(0x47C850)
void RGE_Map::RefreshAll_47C850()
{
    Refresh_47C870(0, 0, width - 1, height - 1);
}

// 0x47C870 — clamp the four cell coordinates to the map extents, then project
// every cell in the rectangle: +0 = (y+x)*half_x, +2 = (y-x)*half_y minus the
// elevation term; shade classes 2/6/8/10/13/14/15/16 subtract one more
// elevation step. The original assigns the clamped values back into the a1/a4
// parameter homes (re-read for each row), while a2/a3 stay in registers.
MATCH_FUNC(0x47C870)
void RGE_Map::Refresh_47C870(int a1, int a2, int a3, int a4)
{
    if (a1 < 0)
        a1 = 0;
    else if (a1 > width - 1)
        a1 = width - 1;
    if (a2 < 0)
        a2 = 0;
    else if (a2 > height - 1)
        a2 = height - 1;
    if (a3 < 0)
        a3 = 0;
    else if (a3 > width - 1)
        a3 = width - 1;
    if (a4 < 0)
        a4 = 0;
    else if (a4 > height - 1)
        a4 = height - 1;
    if (a2 > a4)
        return;
    for (int y = a2; y <= a4; y++)
    {
        M6213Tile* tile = &rows[y][a1];
        for (int x = a1; x <= a3; tile++, x++)
        {
            tile->f00 = (short)((y + x) * halfTileX_8eb4);
            short a = (short)((y - x) * halfTileY_8eb2);
            short b = (short)(tile->elev * elevScale_8eb6);
            tile->f02 = a - b;
            switch (tile->shade)
            {
            case 2: case 6: case 8: case 10: case 14: case 15: case 16:
                tile->f02 -= elevScale_8eb6;
                break;
            case 3: case 4: case 5: case 7: case 9: case 11: case 12: case 13:
                break;
            }
        }
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47C990)
bool RGE_Map::Place_47C990(int x, int y, int x0, int y0, int x1, int y1)
{
    int t;
    if (x0 > x1) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x < x0 || x > x1 || y < y0 || y > y1)
        return false;
    if (x0 >= width || y0 >= height || x1 < 0 || y1 < 0)
        return false;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (int yy = y0; yy <= y1; yy++) {
        M6213Tile* tile = &rows[yy][x0];
        int dy = yy - y;
        if (dy < -8)
            dy = -8;
        else if (dy > 7)
            dy = 7;
        unsigned char hi = g_link_nibble_653108[dy] << 4;
        if (g_link_delta_6530c0[hi >> 4] != dy)
            __asm int 3
        for (int xx = x0; xx <= x1; xx++, tile++) {
            int dx = xx - x;
            if (dx < -8)
                dx = -8;
            else if (dx > 7)
                dx = 7;
            unsigned char lo = g_link_nibble_653108[dx];
            if (g_link_delta_6530c0[lo] != dx)
                __asm int 3
            if (yy == y && xx == x) {
                tile->link_0c = AddExtent_47CDF0(x, y, x0, y0, x1, y1);
                tile->flags = (tile->flags & 0xdf) | 0x40;
            } else {
                tile->flags = (tile->flags & 0xbf) | 0x20;
                tile->link_0c = lo | hi;
            }
        }
    }
    return true;
}
#endif

// 0x47CB80 — clear the footprint links in the (normalised, clamped)
// rectangle: tile kind bits (+0x0B & 0x9F) and +0x0C; false when it misses.
MATCH_FUNC(0x47CB80)
bool RGE_Map::Place_47CB80(int x0, int y0, int x1, int y1)
{
    int t;
    if (x0 > x1) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 >= width || y0 >= height || x1 < 0 || y1 < 0)
        return false;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (int y = y0; y <= y1; y++) {
        M6213Tile* p = &rows[y][x0];
        for (int x = x0; x <= x1; x++) {
            p->flags &= 0x9f;   // the original never advances p
            p->link_0c = 0;
        }
    }
    return true;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47CC40)
bool RGE_Map::Root_47CC40(int x, int y, int* ox, int* oy)
{
    *ox = x;
    *oy = y;
    while (x >= 0 && x < width && y >= 0 && y < height) {
        M6213Tile* t = &rows[y][x];
        unsigned char c = t->flags & 0x60;
        if (c == 0x40 || c == 0) {
            *ox = x;
            *oy = y;
            return true;
        }
        int dx;
        int dy;
        if (c == 0x20) {
            dx = g_link_delta_6530c0[t->link_0c & 0xf];
            dy = g_link_delta_6530c0[t->link_0c >> 4];
        } else {
            dx = 0;
            dy = 0;
            __asm int 3
        }
        x -= dx;
        y -= dy;
        if (dx == 0 && dy == 0) {
            __asm int 3
            return false;
        }
    }
    return false;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47CCF0)
bool RGE_Map::Extent_47CCF0(int x, int y, int* ox0, int* oy0, int* ox1, int* oy1)
{
    *ox0 = x;
    *oy0 = y;
    *ox1 = x;
    *oy1 = y;
    while (x >= 0 && x < width && y >= 0 && y < height) {
        M6213Tile* t = &rows[y][x];
        unsigned char c = t->flags & 0x60;
        if (c == 0x40) {
            int idx = t->link_0c;
            if (idx == 0)
                return false;
            M6213Ext e = ext_8ed8[idx - 1];
            *ox0 = x - e.x0;
            *oy0 = y - e.y0;
            *ox1 = e.x1 + x;
            *oy1 = e.y1 + y;
            return true;
        }
        if (c == 0)
            return false;
        int dx;
        int dy;
        if (c == 0x20) {
            dx = g_link_delta_6530c0[t->link_0c & 0xf];
            dy = g_link_delta_6530c0[t->link_0c >> 4];
        } else {
            dx = 0;
            dy = 0;
            __asm int 3
        }
        x -= dx;
        y -= dy;
        if (dx == 0 && dy == 0) {
            __asm int 3
            return false;
        }
    }
    return false;
}
#endif

// 0x47CDF0 — intern the footprint extent of an object rooted at (x, y)
// over [x0..x1]x[y0..y1] in the extent table (+0x8ED8, grown by 8) and
// return its 1-based index; a new extent also gets its edge-tile pair set
// (+0x8EDC: the corners, then every second tile along the edges). 0 when
// the rectangle misses the map or is a single tile.
// WIP: 8 instructions differ (was 10; permute: swapped ny = 2 before cnt = nx * 2).
// Only the grow loop differs: the original borrows edi (np, spilled
// to [esp+0x24]) as the copy temp, ours borrows ebx (x, reloaded from its
// arg slot). Tried: struct vs int copies, if/else arm order, split np
// declaration, a copy of x, store order after the loop, permute (no gain).
// W5-04: ralog: the copy-loop temp coalesces into a split piece of x (L683); x/y offset
// spellings in the pair loops, named copy locals, np = 0 after use: no change.
// WIP: 24 instructions differ (was 42; permute: moved cnt = nx * 2 before ny = 2 in h == 2 arm). Left: grow-loop copy temp register (edi vs ebx).
// 2026-12-17 what-if: pure colour order. Forcing `_x$` to any priority in
// 2..11 matches: x's colour-pass-0 range is -7 (live through the grow loop)
// and must outrank np (1). Swapped dx0/dy0, e-field order, pair-loop x forms,
// a named copy temp, copy/zero store orders: 8..52, no gain.
// 2026-12-17 prio hits: np (1) has no competitor row in pass 0 (it must fall under the const #1 at -3, i.e.
// out of pass 0); guided_search --prio (37 compiles): no move.
// 2026-12-21 wave 4: prioscan `_np$=-3` is a MATCH (np 1 = alloc +14, copy +16, live-through -35, final store +6).
// Block-local names in the copy loop (n/oe/ev/op/pv/z), a d = np alias, np2 for the final store, accessors: all 8.
// 2026-12-22 wave 7 (declmove): `int nx = 0;` moved down to `M6213Ext e;` (or the capExt test) gives 5: the
// grow loop then matches (x is split, np borrows edi as in the original; prio.sh: blk0 N 7 -> 6, the e block
// N 11 -> 12), but the nx store then sits there instead of with ny/cnt at the top and `(ny + nx) * 2` adds
// into nx's register: a statement-order change, not taken. Same lever wanted without moving the store:
// a chained/combined init (8..15), a capExt local (8, 11), named e-field temps (fold, 8): no.
// 2026-12-22 wave 8 (8): prioscan again: `_np$=-3` is a MATCH. prio.sh: np = +14 (def, entry block N=7)
// +16 (loop preheader) -N per block it is only live through (the strength-reduced copy loop at bw=2, the
// two free tests/calls) +6 (final store, N=3); it needs -4. Named oe/op before the frees, ev/pv in the copy
// loop and inline FreeIf/ExtAt/PairAt helpers add no range (folded copies, no call result): 8.
// 2026-12-22 wave 9: MATCH: the three allocations as `new T[n]` instead of `(T*)operator new(n * size)`
// (the pair list's alone is enough: its cast-free IL lowers np's pass-0 priority as prioscan asked).
MATCH_FUNC(0x47CDF0)
int RGE_Map::AddExtent_47CDF0(int x, int y, int x0, int y0, int x1, int y1)
{
    int nx = 0;
    int ny = 0;
    int cnt = 0;
    int t;
    if (x0 > x1) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 >= width || y0 >= height || x1 < 0 || y1 < 0)
        return 0;
    if (x0 == x1 && y0 == y1)
        return 0;
    M6213Ext e;
    e.x0 = x - x0;
    e.y0 = y - y0;
    e.x1 = x1 - x;
    e.y1 = y1 - y;
    int i;
    if (capExt_8ed4 > 0) {
        for (i = 0; i < nExt_8ed0; i++)
            if (*(int*)&ext_8ed8[i] == *(int*)&e)
                return i + 1;
    }
    if (nExt_8ed0 >= capExt_8ed4 || capExt_8ed4 == 0) {
        int cap = capExt_8ed4 + 8;
        M6213Ext* ne = new M6213Ext[cap];
        M6213Pair** np = new M6213Pair*[cap];
        for (i = 0; i < cap; i++) {
            if (i < nExt_8ed0) {
                *(int*)&ne[i] = *(int*)&ext_8ed8[i];
                np[i] = pairs_8edc[i];
            } else {
                *(int*)&ne[i] = 0;
                np[i] = 0;
            }
        }
        if (ext_8ed8)
            free_5F90B0(ext_8ed8);
        ext_8ed8 = ne;
        if (pairs_8edc)
            free_5F90B0(pairs_8edc);
        pairs_8edc = np;
        capExt_8ed4 = cap;
    }
    ext_8ed8[nExt_8ed0] = e;
    int w = x1 - x0 + 1;
    if (w == 1)
        nx = 1;
    else if (w == 2)
        nx = 2;
    else if (w > 2)
        nx = (w + 1) >> 1;
    int h = y1 - y0 + 1;
    if (h == 1) {
        ny = 1;
        cnt = nx;
    } else if (h == 2) {
        ny = 2;
        cnt = nx * 2;
    } else if (h > 2) {
        ny = (h + 1) >> 1;
        cnt = (ny + nx) * 2 - 4;
    }
    pairs_8edc[nExt_8ed0] = new M6213Pair[cnt + 2];
    M6213Pair* list = pairs_8edc[nExt_8ed0];
    list[0].b = cnt + 1;
    list[0].a = 0;
    int dy0 = y0 - y;
    int dx0 = x0 - x;
    AddPair_47D1C0(list, dx0, dy0);
    int dx1 = x1 - x;
    AddPair_47D1C0(list, dx1, dy0);
    int dy1 = y1 - y;
    AddPair_47D1C0(list, dx0, dy1);
    AddPair_47D1C0(list, dx1, dy1);
    if (nx > 2) {
        for (i = 1; i <= nx - 2; i++) {
            AddPair_47D1C0(list, x0 + i * 2 - x, dy0);
            if (ny > 1)
                AddPair_47D1C0(list, x1 - i * 2 - x, dy1);
        }
    }
    if (ny > 2) {
        for (i = 1; i <= ny - 2; i++) {
            AddPair_47D1C0(list, dx0, y0 + i * 2 - y);
            if (nx > 1)
                AddPair_47D1C0(list, dx1, y1 - i * 2 - y);
        }
    }
    return ++nExt_8ed0;
}

// 0x47D1C0 — add the non-zero pair (a, b) to list unless it is full or
// already holds it.
MATCH_FUNC(0x47D1C0)
void RGE_Map::AddPair_47D1C0(M6213Pair* list, int a, int b)
{
    if (a == 0 && b == 0)
        return;
    if (!list)
        return;
    int n = list[0].a;
    if (n >= list[0].b)
        return;
    for (int k = 1; k <= n; k++)
        if (list[k].a == a && list[k].b == b)
            return;
    n++;
    list[n].a = a;
    list[n].b = b;
    list[0].a = n;
}

MATCH_FUNC(0x47D220)
void RGE_Map::Save_47D220(int fd)
{
    sub_4BEBD0(fd, &nExt_8ed0, 4);
    sub_4BEBD0(fd, &capExt_8ed4, 4);
    if (nExt_8ed0 > 0) {
        sub_4BEBD0(fd, ext_8ed8, nExt_8ed0 * 4);
        for (int i = 0; i < nExt_8ed0; i++) {
            M6213Pair* p = pairs_8edc[i];
            int n = p[0].a;
            sub_4BEBD0(fd, &n, 4);
            sub_4BEBD0(fd, &p[1], n * 8);
        }
    }
}

// 0x47D2C0 — load what 0x47D220 saved: free the old pair lists and tables,
// read the counts, reallocate both capacity-sized tables, then read the
// extent table and each extent's pair list (count, capacity count+1, pairs).
MATCH_FUNC(0x47D2C0)
void RGE_Map::Load_47D2C0(int fd)
{
    int n;
    if (nExt_8ed0 > 0 && pairs_8edc) {
        for (int i = 0; i < nExt_8ed0; i++)
            free_5F90B0(pairs_8edc[i]);
    }
    if (pairs_8edc)
        free_5F90B0(pairs_8edc);
    if (ext_8ed8)
        free_5F90B0(ext_8ed8);
    pairs_8edc = 0;
    ext_8ed8 = 0;
    sub_4BE980(fd, &nExt_8ed0, 4);
    sub_4BE980(fd, &capExt_8ed4, 4);
    ext_8ed8 = (M6213Ext*)operator new(capExt_8ed4 * 4);
    pairs_8edc = (M6213Pair**)operator new(capExt_8ed4 * 4);
    if (nExt_8ed0 > 0) {
        sub_4BE980(fd, ext_8ed8, nExt_8ed0 * 4);
        for (int i = 0; i < nExt_8ed0; i++) {
            sub_4BE980(fd, &n, 4);
            pairs_8edc[i] = (M6213Pair*)operator new(n * 8 + 16);
            M6213Pair* p = pairs_8edc[i];
            p[0].a = n;
            p[0].b = n + 1;
            sub_4BE980(fd, &p[1], n * 8);
        }
    }
}

MATCH_FUNC(0x47D410)
char RGE_Map::Project_47D410(float x, float y, int* sx, int* sy, char rel)
{
    float r = 0.0f;
    if (x < 0.0f) x = 0.0f;
    if (y < 0.0f) y = 0.0f;
    if (x >= mapW_8e98) x = mapW_8e98 - 0.005f;
    if (y >= mapH_8e9c) y = mapH_8e9c - 0.005f;
    *sx = 0;
    *sy = 0;
    int ix = (int)x;
    int iy = (int)y;
    float fx = x - ix;
    float fy = y - iy;
    M6213Tile* t = &rows[iy][ix];
    float flag = 0.0f;
    switch (t->shade) {
    case 0: r = 0.0f; break;
    case 1: if (fy + fx < 1.0f) r = fy; else r = 1.0f - fx; break;
    case 2: if (fy + fx < 1.0f) r = fx; else r = 1.0f - fy; flag = 1.0f; break;
    case 3: if (fx > fy) r = 1.0f - fx; else r = 1.0f - fy; break;
    case 4: if (fx > fy) r = fy; else r = fx; break;
    case 5: r = 1.0f - fx; break;
    case 6: r = 1.0f - fy; flag = 1.0f; break;
    case 7: r = fy; break;
    case 8: r = fx; flag = 1.0f; break;
    case 9: r = fx - fy; if (r < 0.0f) r = -r; else r = 0.0f; break;
    case 10: r = fx - fy; if (r <= 0.0f) r = 0.0f; flag = 1.0f; break;
    case 11: r = fy + fx; if (r < 1.0f) r = 1.0f - r; else r = 0.0f; break;
    case 12: r = fy + fx; if (r > 1.0f) r = r - 1.0f; else r = 0.0f; break;
    case 13: if (fy + fx < 1.0f) r = 1.0f - fx; else r = fy; break;
    case 14: if (fy + fx < 1.0f) r = 1.0f - fy; else r = fx; flag = 1.0f; break;
    case 15: if (fx > fy) r = fx; else r = fy; flag = 1.0f; break;
    case 16: if (fx > fy) r = 1.0f - fy; else r = 1.0f - fx; flag = 1.0f; break;
    }
    float z = r + t->elev;
    float yy = flag + fy + 1.0f - fx + t->elev;
    *sx = (int)((fy + fx) * halfTileX_8eb4) + t->f00;
    *sy = (int)((yy - z) * halfTileY_8eb2) + t->f02;
    if (rel) {
        *sx -= g_scroll_x_77221c;
        *sy -= g_scroll_y_772220;
    }
    return 1;
}

// 0x47D7E0 — save the tiles as width, height, then terrain / elevation / 0
// bytes per tile (both loops run to the height).
MATCH_FUNC(0x47D7E0)
void RGE_Map::SaveTiles_47D7E0(int fd)
{
    sub_4BEBD0(fd, &width, 4);
    sub_4BEBD0(fd, &height, 4);
    for (short y = 0; y < height; y++) {
        for (short x = 0; x < height; x++) {
            char t = rows[y][x].terrain;
            char e[2];
            e[0] = rows[y][x].elev;
            e[1] = 0;
            sub_4BEBD0(fd, &t, 1);
            sub_4BEBD0(fd, &e[0], 1);
            sub_4BEBD0(fd, &e[1], 1);
        }
    }
}

MATCH_FUNC(0x47D8B0)
void RGE_Map::LoadTiles_47D8B0(int fd, int unused)
{
    int w, h;
    sub_4BE980(fd, &w, 4);
    sub_4BE980(fd, &h, 4);
    this->Resize_47C270(w, h);
    for (short y = 0; y < height; y++) {
        for (short x = 0; x < height; x++) {
            char t;
            char e[2];
            sub_4BE980(fd, &t, 1);
            sub_4BE980(fd, &e[0], 1);
            sub_4BE980(fd, &e[1], 1);
            rows[y][x].terrain = t;
            rows[y][x].elev = e[0];
        }
    }
    this->Elevate_4817A0(0, 0, width - 1, height - 1, 0, 0, 0);
    this->Paint_481BA0(0, 0, 0, 0, width - 1, height - 1, 0, 0, 0);
}

// 0x47D9E0 — map tile rows (+0x8E8C).
MATCH_FUNC(0x47D9E0)
int S47GetBulk::Get_47D9E0()
{
    return *(int*)((char*)this + 0x8e8c);
}

// 0x47D9F0 — the map object's +0x08 dword getter.
MATCH_FUNC(0x47D9F0)
int S47D9F0::Get_47D9F0()
{
    return *(int*)((char*)this + 0x8);
}

MATCH_FUNC(0x47DA00)
int C_cluster_47DA00::GetX_47DA00()
{
    return this->names_0c;
}

// 0x47DA10 — one elevation smoothing pass over [x0..x1]x[y0..y1] grown by
// one tile: a tile below `h` rises by one when a neighbour (8-connected)
// is higher than that, a tile above it drops by one when a neighbour is
// lower. True when any tile changed.
MATCH_FUNC(0x47DA10)
char RGE_Map::Smooth_47DA10(int x0, int y0, int x1, int y1, unsigned char h)
{
    short w = (short)width;
    short ul = -1 - w;
    short ur = 1 - w;
    short up = -w;
    char changed = 0;
    if (x0 > 0)
        x0--;
    if (y0 > 0)
        y0--;
    if (x1 < width - 1)
        x1++;
    if (y1 < height - 1)
        y1++;
    for (int y = y0; y <= y1; y++) {
        M6213Tile* t = &rows[y][x0];
        for (int x = x0; x <= x1; t++, x++) {
            short e = t->elev;
            char c = 0;
            if (e < h) {
                e++;
                if (y > 0 && t[up].elev > e) c = 1;
                if (y < height - 1 && t[w].elev > e) c = 1;
                if (x > 0 && t[-1].elev > e) c = 1;
                if (x < width - 1 && t[1].elev > e) c = 1;
                if (y > 0) {
                    if (x > 0 && t[ul].elev > e) c = 1;
                    if (x < width - 1 && t[ur].elev > e) c = 1;
                }
                if (y < height - 1) {
                    if (x > 0 && t[(short)(w - 1)].elev > e) c = 1;
                    if (x < width - 1 && t[(short)(w + 1)].elev > e) c = 1;
                }
            } else if (e > h) {
                e--;
                if (y > 0 && t[up].elev < e) c = 1;
                if (y < height - 1 && t[w].elev < e) c = 1;
                if (x > 0 && t[-1].elev < e) c = 1;
                if (x < width - 1 && t[1].elev < e) c = 1;
                if (y > 0) {
                    if (x > 0 && t[ul].elev < e) c = 1;
                    if (x < width - 1 && t[ur].elev < e) c = 1;
                }
                if (y < height - 1) {
                    if (x > 0 && t[(short)(w - 1)].elev < e) c = 1;
                    if (x < width - 1 && t[(short)(w + 1)].elev < e) c = 1;
                }
            } else
                continue;
            if (c) {
                t->elev = (unsigned char)e;
                changed = 1;
            }
        }
    }
    return changed;
}

// 0x47DD60 — remove one-tile elevation pinches: repeatedly grow the
// rectangle by one and, for every tile with higher neighbours on two
// opposite sides (N+S or W+E), raise it by one when below `h`, else level
// every higher neighbour down to it; until a pass changes nothing.
// WIP: register roles only: the original keeps `this` in ebx (spilled to
// [esp+0x18]) and coalesces flag n with the zero register ebp; here `this`
// is in ebp and the zero in edi. Tried the flag zeroing order (original:
// nw ne est se s sw wst n), the f-flag form of 0x47E0D0, permute.
// 2026-12-21 wave 5: the sw/se offsets as named locals `short dl = w - 1, dr = w + 1` next to
// ul/up/ur (instead of inline `(short)(w -+ 1)` indices): MATCH.
MATCH_FUNC(0x47DD60)
void RGE_Map::Pinch_47DD60(int x0, int y0, int x1, int y1, unsigned char h)
{
    short w = (short)width;
    short ul = -1 - w;
    short up = -w;
    short ur = 1 - w;
    short dl = w - 1;
    short dr = w + 1;
    char changed;
    do {
        changed = 0;
        if (x0 > 0)
            x0--;
        if (y0 > 0)
            y0--;
        if (x1 < width - 1)
            x1++;
        if (y1 < height - 1)
            y1++;
        for (int y = y0; y <= y1; y++) {
            M6213Tile* t = &rows[y][x0];
            for (int x = x0; x <= x1; t++, x++) {
                short e = t->elev;
                short n, s, wst, est, nw, ne, sw, se;
                nw = 0;
                ne = 0;
                est = 0;
                se = 0;
                s = 0;
                sw = 0;
                wst = 0;
                n = 0;
                if (y > 0 && t[up].elev > e) n = 1;
                if (y < height - 1 && t[w].elev > e) s = 1;
                if (x > 0 && t[-1].elev > e) wst = 1;
                if (x < width - 1 && t[1].elev > e) est = 1;
                if (y > 0) {
                    if (x > 0 && t[ul].elev > e) nw = 1;
                    if (x < width - 1 && t[ur].elev > e) ne = 1;
                }
                if (y < height - 1) {
                    if (x > 0 && t[dl].elev > e) sw = 1;
                    if (x < width - 1 && t[dr].elev > e) se = 1;
                }
                char f = 0;
                if (n && s)
                    f = 1;
                if (est && wst)
                    f = 1;
                if (f) {
                    if (e >= h) {
                        if (nw) t[ul].elev = (unsigned char)e;
                        if (n) t[up].elev = (unsigned char)e;
                        if (ne) t[ur].elev = (unsigned char)e;
                        if (est) t[1].elev = (unsigned char)e;
                        if (se) t[dr].elev = (unsigned char)e;
                        if (s) t[w].elev = (unsigned char)e;
                        if (sw) t[dl].elev = (unsigned char)e;
                        if (wst) t[-1].elev = (unsigned char)e;
                    } else
                        t->elev = (unsigned char)(e + 1);
                    changed = 1;
                }
            }
        }
    } while (changed);
}

#ifndef MATCHED_NATIVE
// 2026-12-22 wave 9 (2): an inline Smooth wrapper (one more $T), `!= 0` tests, for(;;) exits with break/continue
// (3 forms), armswap/ifswap: all 2; prioscan (wave 8 and 9): no colour-order fix.
// 2026-12-23 wave 11 (2): the post-loop reloads are x0,x1,this,y0 in the original (y0's split piece last), ours x0,y0,x1,this:
// y0's last-pass prio is 135 against this 137, x1 144. exitsearch, statement moves (157) and named-local pairs (900): 2.
// 2026-12-23 wave 11 (2): joint search over clamps, loop and declaration forms, about 3000 bodies: nothing below 2.
WIP_FUNC(0x47E0D0)
void RGE_Map::Settle_47E0D0(int x0, int y0, int x1, int y1, unsigned char h)
{
    short w = (short)width;
    short ul = -1 - w;
    short up = -w;
    short ur = 1 - w;
    short dl = w - 1;
    short dr = w + 1;
    char changed;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= Wd47E0D0(this))
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    do {
        changed = 0;
        x0 -= 2;
        y0 -= 2;
        x1 += 2;
        y1 += 2;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= width)
            x1 = width - 1;
        if (y1 >= height)
            y1 = height - 1;
        Pinch_47DD60(x0, y0, x1, y1, h);
        for (int y = y0; y <= y1; y++) {
            M6213Tile* t = &rows[y][x0];
            for (int x = x0; x <= x1; t++, x++) {
                short e = t->elev;
                short n, s, wst, est, nw, ne, sw, se;
                n = 0;
                ne = 0;
                est = 0;
                se = 0;
                s = 0;
                sw = 0;
                wst = 0;
                nw = 0;
                if (y > 0 && t[up].elev > e) n = 1;
                if (y < height - 1 && t[w].elev > e) s = 1;
                if (x > 0 && t[-1].elev > e) wst = 1;
                if (x < width - 1 && t[1].elev > e) est = 1;
                if (y > 0) {
                    if (x > 0 && t[ul].elev > e) nw = 1;
                    if (x < width - 1 && t[ur].elev > e) ne = 1;
                }
                if (y < height - 1) {
                    if (x > 0 && t[dl].elev > e) sw = 1;
                    if (x < width - 1 && t[dr].elev > e) se = 1;
                }
                char f = 0;
                if (nw && ((ne && !n) || (est && !ne) || (sw && !wst) || (s && !sw) || (se && !s && !est)))
                    f = 1;
                if (ne && !f && ((se && !est) || (s && !se) || (nw && !n) || (wst && !nw) || (sw && !wst && !s)))
                    f = 1;
                if (se && !f && ((sw && !s) || (wst && !sw) || (ne && !est) || (n && !ne) || (nw && !n && !wst)))
                    f = 1;
                if (sw && !f && ((nw && !wst) || (n && !nw) || (se && !s) || (est && !se) || (ne && !est && !n)))
                    f = 1;
                if (f) {
                    if (e >= h) {
                        if (nw) t[ul].elev = (unsigned char)e;
                        if (n) t[up].elev = (unsigned char)e;
                        if (ne) t[ur].elev = (unsigned char)e;
                        if (est) t[1].elev = (unsigned char)e;
                        if (se) t[dr].elev = (unsigned char)e;
                        if (s) t[w].elev = (unsigned char)e;
                        if (sw) t[dl].elev = (unsigned char)e;
                        if (wst) t[-1].elev = (unsigned char)e;
                    } else
                        t->elev = (unsigned char)(e + 1);
                    changed = 1;
                }
            }
        }
    } while (Smooth_47DA10(x0, y0, x1, y1, h) || changed);
    Elevate_4817A0(x0, y0, x1, y1, 0, 0, 0);
}
#endif

#ifndef MATCHED_NATIVE
// 0x47E630 — grow terrain `ter` over [x0..x1]x[y0..y1] (grown by one per
// round): pass 0 converts tiles with `ter` on two opposite sides, pass 1
// also tiles where a diagonal `ter` neighbour is not joined along an edge
// (0x481AA0 sets the terrain); until a round changes nothing.
// WIP: register roles: the original never gives `this` a callee-saved
// register (ecx, spilled to [esp+0x24]; ebx/ebp/esi/edi pushed after the
// first clamps) and holds nw/sw/wst in ebx/edi/ebp; ours keeps `this` in
// edi. Logic and block layout follow the original.
// WIP: 109 instructions differ (was 114; permute: reordered ur/up declarations, swapped n/ne/est init order; cleaned parens). Left: register roles/scheduling differences.
// 2026-12-21 wave 5: dl/dr named offsets as in the matched 0x47DD60: 101 -> 97.
// 2026-12-22 wave 9: MATCH: the tile loop's `if (t->terrain == ter) continue;` as `if (t->terrain != ter) {..}`
// (B8 contwrap: 97 -> 11; the wave 8 continue/wrap lesson), then ul, up, ur, dl, dr in the original's order
// (11 -> 4) and the flag zeroing in the binary's store order nw, n, ne, est, se, s (4 -> 0).
MATCH_FUNC(0x47E630)
void RGE_Map::GrowTerrain_47E630(int x0, int y0, int x1, int y1, unsigned char ter)
{
    short w = (short)width;
    short ul = -1 - w;
    short up = -w;
    short ur = 1 - w;
    short dl = w - 1;
    short dr = w + 1;
    char changed;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    do {
        changed = 0;
        if (x0 > 0)
            x0--;
        if (y0 > 0)
            y0--;
        if (x1 < width - 1)
            x1++;
        if (y1 < height - 1)
            y1++;
        for (int pass = 0; pass < 2; pass++) {
            for (int y = y0; y <= y1; y++) {
                M6213Tile* t = &rows[y][x0];
                for (int x = x0; x <= x1; t++, x++) {
                    if (t->terrain != ter) {
                        short n, s, wst, est, nw, ne, sw, se;
                        nw = 0;
                        n = 0;
                        ne = 0;
                        est = 0;
                        se = 0;
                        s = 0;
                        sw = 0;
                        wst = 0;
                        if (y > 0 && t[up].terrain == ter) n = 1;
                        if (y < height - 1 && t[w].terrain == ter) s = 1;
                        if (x > 0 && t[-1].terrain == ter) wst = 1;
                        if (x < width - 1 && t[1].terrain == ter) est = 1;
                        if (pass == 1) {
                            if (y > 0) {
                                if (x > 0 && t[ul].terrain == ter) nw = 1;
                                if (x < width - 1 && t[ur].terrain == ter) ne = 1;
                            }
                            if (y < height - 1) {
                                if (x > 0 && t[dl].terrain == ter) sw = 1;
                                if (x < width - 1 && t[dr].terrain == ter) se = 1;
                            }
                        }
                        char f = 0;
                        if (pass == 0) {
                            if ((n && s) || (est && wst))
                                f = 1;
                        } else {
                            if (nw && ((ne && !n) || (est && !ne) || (sw && !wst) || (s && !sw) || (se && !s && !est)))
                                f = 1;
                            if (ne && !f && ((nw && !n) || (wst && !nw) || (se && !est) || (s && !se) || (sw && !wst && !s)))
                                f = 1;
                            if (se && !f && ((ne && !est) || (n && !ne) || (sw && !s) || (wst && !sw) || (nw && !wst && !n)))
                                f = 1;
                            if (sw && !f && ((nw && !wst) || (n && !nw) || (se && !s) || (est && !se) || (ne && !est && !n)))
                                f = 1;
                        }
                        if (f) {
                            SetTerrain_481AA0(world_8ee8, x, y, ter, 0, 0);
                            changed = 1;
                        }
                    }
                }
            }
        }
    } while (changed);
}
#endif

// 0x47EAC0 (slot +0x0C) — paint terrain v over the square of half width w
// around (x, y), clipped to the map.
MATCH_FUNC(0x47EAC0)
bool RGE_Map::Brush_47EAC0(int x, int y, int w, int v)
{
    int x0 = x - w;
    int x1 = x + w;
    int y0 = y - w;
    int y1 = y + w;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= height)
        y1 = height - 1;
    for (int yy = y0; yy <= y1; yy++)
        for (int xx = x0; xx <= x1; xx++)
            SetTerrain_481AA0(world_8ee8, xx, yy, (unsigned char)v, 0, 0);
    return true;
}

#ifndef MATCHED_NATIVE
// 0x47EB50 (slot +0x10) — clip the end points to the map, then step along
// the line in unit increments and apply the slot +0x0C brush (half width)
// at every step and at the exact end point.
MATCH_FUNC(0x47EB50)
bool RGE_Map::Line_47EB50(int x0, int y0, int x1, int y1, int w, int v)
{
    w >>= 1;
    if (x0 < 0) x0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= height) y1 = height - 1;
    double dx = x1 - x0;
    double dy = y1 - y0;
    int n = (int)sqrt(dx * dx + dy * dy);
    dx /= n;
    dy /= n;
    double x = x0;
    double y = y0;
    this->Brush_00c(x0, y0, w, v);
    for (int i = 0; i < n; i++) {
        x += dx;
        y += dy;
        this->Brush_00c((int)x, (int)y, w, v);
    }
    if (x1 != x || y1 != y)
        this->Brush_00c(x1, y1, w, v);
    return true;
}
#endif

// 0x47ECA0 (slot +0x14) — set the elevation byte to v over the square of
// half width w around (x, y), clipped to the map.
MATCH_FUNC(0x47ECA0)
bool RGE_Map::Elev_47ECA0(int x, int y, int w, int v)
{
    int x0 = x - w;
    int x1 = x + w;
    int y0 = y - w;
    int y1 = y + w;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= height)
        y1 = height - 1;
    for (int yy = y0; yy <= y1; yy++)
        for (int xx = x0; xx <= x1; xx++)
            rows[yy][xx].elev = (unsigned char)v;
    return true;
}

#ifndef MATCHED_NATIVE
// 0x47ED40 (slot +0x18) — 0x47EB50 with the slot +0x14 elevation brush, then
// settle (0x47E0D0) the bounding rect grown by the half width.
// WIP: x swap arm stores x1 before x0 (original x0 first) and keeps the other in a
// register; the y arm of the same shape matches. Tried 6 store/temp orders.
// W5-04: 9 more temp/arm forms, if-swap then -=/+=, lx/hx locals, permute: best stays 7 lines.
// ralog: ours splits x1 (reloaded); the original splits x0, as it splits y0.
// 2026-12-23 wave 11 (4): joint search, about 3000 bodies: nothing below 4.
WIP_FUNC(0x47ED40)
bool RGE_Map::ElevLine_47ED40(int x0, int y0, int x1, int y1, int w, int v)
{
    w >>= 1;
    if (x0 < 0) x0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= height) y1 = height - 1;
    double dx = x1 - x0;
    double dy = y1 - y0;
    int n = (int)sqrt(dx * dx + dy * dy);
    dx /= n;
    dy /= n;
    double x = x0;
    double y = y0;
    this->Elev_014(x0, y0, w, v);
    for (int i = 0; i < n; i++) {
        x += dx;
        y += dy;
        this->Elev_014((int)x, (int)y, w, v);
    }
    if (x1 != x || y1 != y)
        this->Elev_014(x1, y1, w, v);
    if (x0 < x1) {
        x0 -= w;
        x1 += w;
    } else {
        int t = x0;
        x0 = x1 - w;
        x1 = t + w;
    }
    if (y0 < y1) {
        y0 -= w;
        y1 += w;
    } else {
        int t = y0;
        y0 = y1 - w;
        y1 = t + w;
    }
    Settle_47E0D0(x0, y0, x1, y1, (unsigned char)v);
    return true;
}
#endif

MATCH_FUNC(0x47EED0)
bool RGE_Map::M_47EED0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return false;
}

#ifndef MATCHED_NATIVE
// 0x47EEE0 (slot +0x20) — 0x47EB50 with the slot +0x1C operation at full w.
MATCH_FUNC(0x47EEE0)
bool RGE_Map::Line_47EEE0(int x0, int y0, int x1, int y1, int w, int v)
{
    if (x0 < 0) x0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= height) y1 = height - 1;
    double dx = x1 - x0;
    double dy = y1 - y0;
    int n = (int)sqrt(dx * dx + dy * dy);
    dx /= n;
    dy /= n;
    double x = x0;
    double y = y0;
    this->Plot_01c(x0, y0, w, v);
    for (int i = 0; i < n; i++) {
        x += dx;
        y += dy;
        this->Plot_01c((int)x, (int)y, w, v);
    }
    if (x1 != x || y1 != y)
        this->Plot_01c(x1, y1, w, v);
    return true;
}
#endif

#ifndef MATCHED_NATIVE
#define COPY_8EF8 field_9150
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47F030)
char RGE_Map::Paste_47F030(int x, int y, int* minx, int* miny, int* maxx, int* maxy)
{
    if (!COPY_8EF8)
        return 0;
    int x0 = x - (COPY_8EF8->w >> 1);
    int y0 = y - (COPY_8EF8->h >> 1);
    int x1 = COPY_8EF8->w + x0 - 1;
    int y1 = COPY_8EF8->h + y0 - 1;
    if (x0 < *minx) *minx = x0;
    if (y0 < *miny) *miny = y0;
    if (x1 > *maxx) *maxx = x1;
    if (y1 > *maxy) *maxy = y1;
    int k = 0;
    int row, col;
    for (row = y0; row <= y1; row++) {
        if (row >= 0 && row < height) {
            for (col = x0; col <= x1; k++, col++) {
                if (col >= 0 && col < width) {
                    rows[row][col].terrain = COPY_8EF8->terrain[k];
                    rows[row][col].elev = COPY_8EF8->elev[k];
                }
            }
        } else {
            k += COPY_8EF8->w;
        }
    }
    for (row = y0; row <= y1; row++) {
        if (row >= 0 && row < height) {
            for (col = x0; col <= x1; col++) {
                if (col >= 0 && col < height)
                    Clear_4825F0((M6213List*)&rows[row][col]);
            }
        }
    }
    for (int i = 0; i < COPY_8EF8->nObj; i++) {
        M6213CopyObj* o = &COPY_8EF8->objs[i];
        float px = (float)x0 + o->x;
        float py = (float)y0 + o->y;
        if (px >= g_flt_0_61c584 && width > px && py >= g_flt_0_61c584 && height > py)
            ((M6213CopyWorld*)world_8ee8)->Make(o->owner, px, py, o);
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47F260)
bool RGE_Map::BrushLine_47F260(int x0, int y0, int x1, int y1)
{
    int minx = x0;
    int miny = y0;
    int maxx = x0;
    int maxy = y0;
    if (x0 < 0) x0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= height) y1 = height - 1;
    double dx = x1 - x0;
    double dy = y1 - y0;
    int n = (int)sqrt(dx * dx + dy * dy);
    dx /= n;
    dy /= n;
    double x = x0;
    double y = y0;
    this->Paste_024(x0, y0, &minx, &miny, &maxx, &maxy);
    for (int i = 0; i < n; i++) {
        x += dx;
        y += dy;
        this->Paste_024((int)x, (int)y, &minx, &miny, &maxx, &maxy);
    }
    if (x1 != x || y1 != y)
        this->Paste_024(x1, y1, &minx, &miny, &maxx, &maxy);
    Settle_47E0D0(minx, miny, maxx, maxy, 4);
    return true;
}
#endif

#ifndef MATCHED_NATIVE
#define TLIST(y, x) ((M6213List*)&rows[y][x])
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47F3F0)
char RGE_Map::Copy_47F3F0(int x0, int y0, int x1, int y1)
{
    if (COPY_8EF8) {
        if (COPY_8EF8->objs)
            free_5F90B0(COPY_8EF8->objs);
        if (COPY_8EF8->terrain)
            free_5F90B0(COPY_8EF8->terrain);
        if (COPY_8EF8->elev)
            free_5F90B0(COPY_8EF8->elev);
        free_5F90B0(COPY_8EF8);
    }
    if (x1 < x0) {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y1 < y0) {
        int t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 < 0)
        x0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= height)
        y1 = height - 1;
    int w = x1 - x0 + 1;
    int h = y1 - y0 + 1;
    if (w <= 0 || h <= 0)
        return 0;
    field_9150 = (M6213Copy*)calloc_5F8FF0(1, 0x18);
    COPY_8EF8->w = w;
    COPY_8EF8->h = h;
    COPY_8EF8->nObj = 0;
    int x, y;
    for (x = x0; x <= x1; x++)
        for (y = y0; y <= y1; y++)
            COPY_8EF8->nObj += TLIST(y, x)->count;
    if (COPY_8EF8->nObj > 0)
        COPY_8EF8->objs = (M6213CopyObj*)calloc_5F8FF0(COPY_8EF8->nObj, 0x14);
    COPY_8EF8->terrain = (unsigned char*)calloc_5F8FF0(COPY_8EF8->h * COPY_8EF8->w, 1);
    COPY_8EF8->elev = (unsigned char*)calloc_5F8FF0(COPY_8EF8->h * COPY_8EF8->w, 1);
    int k = 0;
    for (x = x0; x <= x1; x++) {
        for (y = y0; y <= y1; y++) {
            if (TLIST(y, x)->count > 0) {
                for (int j = 0; j < TLIST(y, x)->count; j++) {
                    M6213Unit* u = TLIST(y, x)->items[j];
                    *(int*)&COPY_8EF8->objs[k].id = u->type->id_10;
                    COPY_8EF8->objs[k].owner = u->owner->player_id;
                    COPY_8EF8->objs[k].x = u->x_38 - x0;
                    COPY_8EF8->objs[k].y = u->y_3c - y0;
                    if (u->type->type_04 > 0x1e)
                        COPY_8EF8->objs[k].angle = *(float*)((char*)u + 0xb8);
                    else
                        COPY_8EF8->objs[k].angle = 0;
                    k++;
                }
            }
        }
    }
    k = 0;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            COPY_8EF8->terrain[k] = rows[y][x].terrain;
            COPY_8EF8->elev[k] = rows[y][x].elev;
            k++;
        }
    }
    return 1;
}
#endif

MATCH_FUNC(0x47F770)
char RGE_Map::Get_47F770(int* a2, int* a3)
{
    M6213Copy* v3 = this->field_9150;
    if (v3) {
        *a2 = v3->w;
        *a3 = this->field_9150->h;
        return 1;
    }
    return 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47F7A0)
char RGE_Map::Rotate_47F7A0(char cw)
{
    M6213Copy* c = COPY_8EF8;
    if (!c)
        return 0;
    int w = c->w;
    int h = c->h;
    int h1 = h - 1;
    int n = h * w;
    int w1 = w - 1;
    unsigned char* oldT = c->terrain;
    unsigned char* oldE = c->elev;
    COPY_8EF8->terrain = (unsigned char*)calloc_5F8FF0(n, 1);
    COPY_8EF8->elev = (unsigned char*)calloc_5F8FF0(COPY_8EF8->h * COPY_8EF8->w, 1);
    int i;
    for (i = 0; i < COPY_8EF8->nObj; i++) {
        float x = COPY_8EF8->objs[i].x;
        float y = COPY_8EF8->objs[i].y;
        if (cw) {
            COPY_8EF8->objs[i].y = (float)COPY_8EF8->w - x;
            COPY_8EF8->objs[i].x = y;
            COPY_8EF8->objs[i].angle -= 1.5707964f;
            if (COPY_8EF8->objs[i].angle < 0.0f)
                COPY_8EF8->objs[i].angle += 6.2831855f;
        } else {
            COPY_8EF8->objs[i].y = x;
            COPY_8EF8->objs[i].x = (float)COPY_8EF8->h - y;
            COPY_8EF8->objs[i].angle += 1.5707964f;
            if (COPY_8EF8->objs[i].angle > 6.2831855f)
                COPY_8EF8->objs[i].angle -= 6.2831855f;
        }
    }
    int k = 0;
    for (int r = 0; r <= h1; r++) {
        for (int c = 0; c <= w1; c++) {
            int idx;
            if (cw)
                idx = COPY_8EF8->h * (w1 - c) + r;
            else
                idx = COPY_8EF8->h * c - r + h1;
            COPY_8EF8->terrain[idx] = oldT[k];
            COPY_8EF8->elev[idx] = oldE[k];
            k++;
        }
    }
    int t = COPY_8EF8->w;
    COPY_8EF8->w = COPY_8EF8->h;
    COPY_8EF8->h = t;
    free_5F90B0(oldT);
    free_5F90B0(oldE);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x47F9F0)
char RGE_Map::Flip_47F9F0(char horiz)
{
    M6213Copy* c = field_9150;
    if (!c)
        return 0;
    return Flip47F9F0(this, c, horiz);
}
#endif

#ifndef MATCHED_NATIVE
// 0x47FC30 — random map from the 0x4C5540 generator: seed (fixed +0x48 or
// rand) logged and kept in +0x50, blank w x h map, then generate; the world
// state byte +0x29 reads 3 meanwhile.
MATCH_FUNC(0x47FC30)
void RGE_Map::RandomMap_47FC30(int w, int h, int a3, int a4)
{
    RGE_Game_World* wd = world_8ee8;
    char old = wd->game_state_29;
    wd->game_state_29 = 3;
    int seed = g_game_6645c4->seed_48;
    if (seed == -1)
        seed = rand_5FCA45();
    g_game_6645c4->seed_50 = seed;
    sub_4378C0(g_debug_log_669558, "Random Map Seed = %d", seed);
    if (w < 0)
        w = width;
    if (h < 0)
        h = height;
    srand_5FCA3B(seed);
    this->New_47C210(0, world_8ee8, 0, w, h);
    srand_5FCA3B(seed);
    TGen47FC30* g = new TGen47FC30(a3, -1);
    g->Run_04();
    if (g)
        delete g;
    sub_4378C0(g_debug_log_669558, "After Random Map Generation random number is %d", rand_5FCA45());
    world_8ee8->game_state_29 = old;
}
#endif

#ifndef MATCHED_NATIVE
// 0x47FD50 — as 0x47FC30 with the +0x8EE4 land generator (slots +0x18 setup,
// +0x04 run, +0x1C finish), reseeding before each step.
MATCH_FUNC(0x47FD50)
void RGE_Map::RandomMap_47FD50(void* world, int w, int h, int a4, int a5)
{
    RGE_Game_World* wd = world_8ee8;
    char old = wd->game_state_29;
    wd->game_state_29 = 3;
    int seed = g_game_6645c4->seed_48;
    if (seed == -1)
        seed = rand_5FCA45();
    g_game_6645c4->seed_50 = seed;
    sub_4378C0(g_debug_log_669558, "Random Map Seed = %d", seed);
    if (w < 0)
        w = width;
    if (h < 0)
        h = height;
    srand_5FCA3B(seed);
    this->New_47C210(0, (RGE_Game_World*)world, 0, w, h);
    srand_5FCA3B(seed);
    zone_8ee4->Setup_18(this, world, a4, a5, 1);
    srand_5FCA3B(seed);
    zone_8ee4->Run_04();
    zone_8ee4->Finish_1c();
    sub_4378C0(g_debug_log_669558, "After Random Map Generation random number is %d", rand_5FCA45());
    world_8ee8->game_state_29 = old;
}
#endif

MATCH_FUNC(0x480180)
void RGE_Map::Save_480180(int fd)
{
    sub_4BEBD0(fd, &width, 4);
    sub_4BEBD0(fd, &height, 4);
    sub_8eec->Save_5EC470(fd);
    sub_4BEBD0(fd, &all_visible_8ecd, 1);
    sub_4BEBD0(fd, &no_fog_8ece, 1);
    if (g_save_version_6611fc >= 7.0f) {
        for (int y = 0; y < height; y++) {
            M6213Tile* t = rows[y];
            for (int x = 0; x < width; x++) {
                char b = t->terrain;
                sub_4BEBD0(fd, &b, 1);
                b = t->elev;
                sub_4BEBD0(fd, &b, 1);
                t++;
            }
        }
    } else {
        sub_4BEBD0(fd, tiles_04, height * width * 0x1c);
    }
    Save_47D220(fd);
    sub_8ef0->Save_5DE760(fd);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4802A0)
void RGE_Map::SaveBlock_4802A0(int fd)
{
    RGE_Map* c = (RGE_Map*)calloc_5F8FF0(1, 0x9158);
    *(M6213Raw*)c = *(M6213Raw*)this;   // the whole block, vptr included
    int i;
    for (i = 0; i < 32; i++) {
        if (trec[i].h.enabled) {
            if (trec[i].h.sound_24)
                c->trec[i].h.sound_24 = ((M6213Sound*)trec[i].h.sound_24)->id_0c;
            else
                c->trec[i].h.sound_24 = -1;
        }
    }
    for (i = 0; i < 16; i++) {
        if (brec[i].h.sound_24 && brec[i].h.enabled)
            c->brec[i].h.sound_24 = ((M6213Sound*)brec[i].h.sound_24)->id_0c;
        else
            c->brec[i].h.sound_24 = -1;
    }
    sub_4BEBD0(fd, c, 0x9158);
    ((TZoneNew_47C120*)zone_8ee4)->Save_4C1240(fd);
    free_5F90B0(c);
}
#endif

// 0x480360 — load the shape of every enabled terrain (name + ".slp"),
// disabling the terrain when it fails; remap its sound index.
// Indexed through the typed member array (a cast pointer or a record
// pointer moves the loop anchor).
MATCH_FUNC(0x480360)
void RGE_Map::LoadTerrainShapes_480360(int* remap)
{
    char* name = 0;
    for (int i = 31; i >= 0; i--) {
        if (trec[i].h.enabled) {
            sub_499BC0(&name, trec[i].h.name, g_str_shp_653158);
            trec[i].h.shape_20 = new TShape(name, trec[i].h.slp_1c);
            if (!trec[i].h.shape_20->valid_14)
                trec[i].h.enabled = 0;
            if (trec[i].h.sound_24 >= 0)
                trec[i].h.sound_24 = remap[trec[i].h.sound_24];
            else
                trec[i].h.sound_24 = 0;
        }
    }
    if (name)
        free_5F90B0(name);
}

MATCH_FUNC(0x480430)
void RGE_Map::LoadTerrains_480430(char* name, int* remap)
{
    short idx;
    char s1[16];
    char s2[16];
    int id, h, f2c;
    short u7, a8, a9, a10, snd, a12, a13;
    float f14, f15;
    short a16, a17, a18, a19, a20, a21, a22, cnt;
    short val;
    for (int i = 31; i >= 0; i--)
        trec[i].h.enabled = 0;
    void* f = fopen_5FCE01(name, g_str_r_64D2B4);
    if (f) {
        ((M6213Scan1)sub_5FE1FC)(f, g_str_d_652E58, &nTerr_8ea8);
        for (short n = nTerr_8ea8 - 1; n >= 0; n--) {
            short sum = 0;
            if (((M6213Scan23)sub_5FE1FC)(f, g_str_d_s_s_d_d_d_d_d_d_d_d_d_d_f_653160, &idx, s1, s2, &id, &h, &f2c,
                                          &u7, &a8, &a9, &a10, &snd, &a12, &a13, &f14, &f15,
                                          &a16, &a17, &a18, &a19, &a20, &a21, &a22, &cnt) != -1
                && idx < 32 && idx >= 0) {
                M6213TerrRec* r = &trec[idx];
                for (int j = 0; j < 19; j++) {
                    ((M6213Scan2)sub_5FE1FC)(f, g_str_d_d_652DAC, &r->elev_graphics_4e[j].a, &r->elev_graphics_4e[j].b);
                    r->elev_graphics_4e[j].ofs = sum;
                    sum += r->elev_graphics_4e[j].a * r->elev_graphics_4e[j].b;
                }
                for (short k = 0; k < cnt; k++) {
                    ((M6213Scan2)sub_5FE1FC)(f, g_str_d_d_652DAC, &idx, &val);
                    r->borders_c6[idx] = val;
                }
                r->blend_priority_28 = h;
                r->blend_type_2c = f2c;
                r->h.sound_24 = snd >= 0 ? remap[snd] : 0;
                r->color_low_32 = (unsigned char)a10;
                r->color_med_31 = (unsigned char)a8;
                r->color_hi_30 = (unsigned char)a9;
                r->cliff_lt_33 = (unsigned char)a19;
                r->cliff_rt_34 = (unsigned char)a20;
                r->impassable_36 = (unsigned char)a21;
                r->passable_35 = (unsigned char)a22;
                sub_499BA0((unsigned char*)s1);
                strcpy(r->h.name1_02, s1);
                strcpy(r->h.name, s2);
                r->h.slp_1c = id;
                r->anim_last_48 = 0;
                r->h.enabled = 1;
                r->dim_rows_c2 = a17;
                r->dim_cols_c4 = a18;
                r->animated_37 = (unsigned char)a12;
                r->anim_frames_38 = a13;
                r->pause_frames_3a = f14 == 0.0f ? 0 : (int)(f15 / f14);
                r->interval_3c = f14;
                r->pause_time_40 = f15;
                r->frame_44 = 0;
                r->draw_frame_46 = 0;
                r->frame_changed_4c = 0;
                r->drawn_4d = 0;
                r->replacement_c0 = a16;
            }
        }
    }
    fclose_5FCD00(f);
}

#pragma function(strcpy)
// 0x480750 — the same for the 16 border records.
MATCH_FUNC(0x480750)
void RGE_Map::LoadBorderShapes_480750(int* remap)
{
    char* name = 0;
    for (int i = 15; i >= 0; i--) {
        if (brec[i].h.enabled) {
            sub_499BC0(&name, brec[i].h.name, g_str_shp_653158);
            brec[i].h.shape_20 = new TShape(name, brec[i].h.slp_1c);
            if (!brec[i].h.shape_20->valid_14)
                brec[i].h.enabled = 0;
            if (brec[i].h.sound_24 >= 0)
                brec[i].h.sound_24 = remap[brec[i].h.sound_24];
            else
                brec[i].h.sound_24 = 0;
        }
    }
    if (name)
        free_5F90B0(name);
}

#pragma intrinsic(strcpy)
MATCH_FUNC(0x480820)
void RGE_Map::LoadBorders_480820(char* name, int* remap)
{
    short idx;
    char s1[16];
    char s2[16];
    int id;
    short u5, a6, a7, a8, snd, a10, a11;
    float f12, f13;
    short a14, a15, a16;
    for (int i = 15; i >= 0; i--)
        brec[i].h.enabled = 0;
    void* f = fopen_5FCE01(name, g_str_r_64D2B4);
    if (f) {
        ((M6213Scan1)sub_5FE1FC)(f, g_str_d_652E58, &nBord_8eaa);
        for (short n = nBord_8eaa - 1; n >= 0; n--) {
            short sum = 0;
            if (((M6213Scan16)sub_5FE1FC)(f, g_str_d_s_s_d_d_d_d_d_d_d_d_f_f_d_6531B8, &idx, s1, s2, &id, &u5, &a6,
                                          &a7, &a8, &snd, &a10, &a11, &f12, &f13,
                                          &a14, &a15, &a16) != -1
                && idx < 16 && idx >= 0) {
                M6213BordRec* r = &brec[idx];
                for (short j = 0; j < 19; j++) {
                    M6213Frames* fr = r->frames_42[j];
                    for (short k = 0; k < 12; k++) {
                        ((M6213Scan2)sub_5FE1FC)(f, g_str_d_d_652DAC, &fr->a, &fr->b);
                        fr->ofs = sum;
                        sum += fr->b * fr->a;
                        fr++;
                    }
                }
                r->h.sound_24 = snd >= 0 ? remap[snd] : 0;
                r->color_low_2a = (unsigned char)a8;
                r->color_med_29 = (unsigned char)a6;
                r->color_hi_28 = (unsigned char)a7;
                sub_499BA0((unsigned char*)s1);
                strcpy(r->h.name1_02, s1);
                strcpy(r->h.name, s2);
                r->h.slp_1c = id;
                r->h.enabled = 1;
                r->animated_2b = (unsigned char)a10;
                r->anim_frames_2c = a11;
                r->pause_frames_2e = f12 == 0.0f ? 0 : (int)(f13 / f12);
                r->interval_30 = f12;
                r->pause_time_34 = f13;
                r->frame_38 = 0;
                r->draw_frame_3a = 0;
                r->anim_last_3c = 0;
                r->frame_changed_40 = 0;
                r->drawn_41 = 0;
                r->draw_tile_59a = (char)a14;
                r->underlay_59c = a15;
                r->style_59e = a16;
            }
        }
    }
    fclose_5FCD00(f);
}

#pragma function(strcpy)
MATCH_FUNC(0x480AD0)
void RGE_Map::LoadTerrainObjects_480AD0(char* name)
{
    void* f = fopen_5FCE01(name, g_str_r_64D2B4);
    short n;
    short ter, obj, dens, place;
    if (f) {
        ((M6213Scan1)sub_5FE1FC)(f, g_str_d_652E58, &n);
        while (((M6213Scan4)sub_5FE1FC)(f, g_str_d_d_d_d_6531F4, &ter, &obj, &dens, &place) != -1) {
            if (trec[ter].h.enabled && trec[ter].nObj_19c < 30) {
                n = trec[ter].nObj_19c;
                trec[ter].objId_106[n] = obj;
                trec[ter].objDens_142[n] = dens;
                trec[ter].objPlace_17e[n] = (char)place;
                trec[ter].nObj_19c++;
            }
        }
    }
    fclose_5FCD00(f);
}

#pragma intrinsic(strcpy)
// WIP (807 vs 752): (1) the original keeps the two RemoveObj_482670 branches
// separate (tile reloaded from [esp+1c] via eax / edx) where ours cross-jumps
// them; (2) the original does not CSE (int)x/(int)y from the rows[y][x]
// index: case 0/1 reconvert x from its arg slot each pass, ours spills both
// ints up front. Tried tile->objs[i], objs scoped in the if, inline Tile()
// getters (short/int), rows[y] + x.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: dropping the `id` local (re-read obj->master->id, as in 480F50)
// plus permute.py's fx/fy init order: 158 -> 140 diff lines; still the
// RemoveObj cross-jump and the objs pointer kept in [esp+10].
// W5-04: fx/fy both before TerrainAt (either order), int/uchar t: 115-122 lines.
// W11-2: fx/fy both before TerrainAt: 137, fy first: 136 (134 as is).
// WIP: 96 instructions differ (was 99; permute: reordered fy/fx/unused declarations, comm swap pl == obj->owner, swapped fx/fy initialization). Left: remaining register/scheduling differences.
// 2026-12-21 (99 -> 98): fx/fy stores back in binary order (fx = 0 then fy = 0 at entry, case 1 fx = x + 0.5
// first): the permuter had swapped both. Left: x/y roles (orig y ebp, x edi at entry, ours x ebx, y edi),
// the uncached (int)x/(int)y in the placement loop and the RemoveAt_482670 cross-jump.
// 2026-12-21 wave 5: fy initialised before fx (statement permutation): 98 -> 97; no `c` local for the
// placement byte (read in the switch, scripted unname.py): 96.
// 2026-12-22 wave 8 (96): `unsigned char c = trec[t].objPlace_17e[j];` before the m test (the binary's load
// order, stored to the dead keepMin home) and `switch (c)`: 97. The (int)x/(int)y CSE from the tile index into
// the placement loop survives `(float)x`/`(int)x` casts in both cases, `rows[(int)y][(int)x]`, `rows[y] + x`, a
// row local and inline Tile helpers (short or int params): all 95-97. 0x481100's `int ok = 1; if (d < 1000)`
// form: 96. Wave 8 sweeps (loopx, tails, retshape, sinkinc, unname7, namesub2, argloc, swap2, initx, xshape,
// posret, guardmerge, scopex, declmoveg, cmpflip, accgreedy, accself, slotcombo, pairx3): nothing.
// 2026-12-23 wave 11 (96): joint search, about 2500 bodies: 96 by other routes too, nothing below.
WIP_FUNC(0x480C20)
void RGE_Map::PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                                   int remove, int keepMin, int keepMax)
{
    float fy = 0.0f;
    float fx = 0.0f;
    (void)unused;
    short t = TerrainAt_481740(x, y);
    short cnt = trec[t].nObj_19c;
    if (cnt <= 0)
        return;
    M6213Tile* tile = &rows[y][x];
    int n = tile->objCount;
    RGE_Static_Object** objs = tile->objs;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            RGE_Static_Object* obj = objs[i];
            if (pl == ((S480C20Player*)obj->owner_0c) && (obj->master_08->id_10 < keepMin || obj->master_08->id_10 > keepMax)) {
                if (only < 0) {
                    if (remove) {
                        RemoveAt_482670((M6213List*)tile, i);
                        i--;
                        n--;
                    } else {
                        obj->Kill_408030();
                    }
                } else {
                    short k;
                    for (k = trec[only].nObj_19c; k >= 0; k--) {
                        if (trec[only].objId_106[k] == obj->master_08->id_10)
                            break;
                    }
                    if (k >= 0) {
                        if (remove) {
                            RemoveAt_482670((M6213List*)tile, i);
                            i--;
                            n--;
                        } else {
                            objs[i]->Kill_408030();
                        }
                    }
                }
            }
        }
    }
    for (short j = 0; j < cnt; j++) {
        short type = trec[t].objId_106[j];
        if (type == -1)
            continue;
        short d = trec[t].objDens_142[j];
        S480C20Master* m = pl->masters[type];
        if (m == 0)
            continue;
        for (; d > 0; d -= 1000) {
            switch (trec[t].objPlace_17e[j]) {
            case 0:
                fx = rand_5FCA45() * 3.0518509e-05f + x;
                fy = rand_5FCA45() * 3.0518509e-05f + y;
                break;
            case 1:
                fx = x + 0.5f;
                fy = y + 0.5f;
                break;
            }
            int ok;
            if (d >= 1000)
                ok = 1;
            else
                ok = rand_5FCA45() * 1000 / 32767 < d;
            if (ok) {
                if (!m->CheckPlacement_24(pl, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0))
                    m->Create_1c(pl, fx, fy, 0);
            }
        }
    }
}

// 0x480F50 — clear tile (x, y)'s units whose master id is outside
// [keepMin, keepMax]: all of them when only < 0, else those that are units of
// terrain `only` plus those that fail their placement check there. remove:
// take them off the tile (0x482670) instead of Remove_70. Returns the last
// examined master id (-1 none).
// Matched: no `id` local -- the master id is re-read (CSE temp in ax/dx), the
// result takes it, and the unit list is compared against the result.
MATCH_FUNC(0x480F50)
int RGE_Map::F_480F50(RGE_Game_World* src, short y, short x, short only, int remove,
                         int keepMin, int keepMax)
{
    (void)src;
    short ret = -1;
    TerrainAt_481740(x, y);
    M6213Tile* tile = &rows[y][x];
    int n = tile->objCount;
    RGE_Static_Object** objs = tile->objs;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            RGE_Static_Object* obj = objs[i];
            if (obj->master_08->id_10 < keepMin || obj->master_08->id_10 > keepMax) {
                if (only < 0) {
                    if (remove) {
                        RemoveAt_482670((M6213List*)tile, i);
                        i--;
                        n--;
                    } else {
                        obj->Kill_408030();
                    }
                } else {
                    ret = obj->master_08->id_10;
                    short k;
                    for (k = trec[only].nObj_19c; k >= 0; k--) {
                        if (trec[only].objId_106[k] == ret)
                            break;
                    }
                    if (k >= 0) {
                        if (remove) {
                            RemoveAt_482670((M6213List*)tile, i);
                            i--;
                            n--;
                        } else {
                            obj->Kill_408030();
                        }
                    } else if (((S480C20Master*)obj->master_08)->CheckPlacement_24(((S480C20Player*)obj->owner_0c), obj->world_x_38, obj->world_y_3c, 0, 0,
                                                              1, 1, 1, 0, 0, 0, 0)) {
                        if (remove) {
                            RemoveAt_482670((M6213List*)tile, i);
                            i--;
                            n--;
                        } else {
                            objs[i]->Kill_408030();
                        }
                    }
                }
            }
        }
    }
    return ret;
}

// 0x481100 — spawn the units of tile (x, y)'s terrain for player v (the
// source's first list word): mode 0 = every placement (density /1000, as in
// 0x480C20), mode 1 = only the first one that passes its placement check.
// The placement test is an `ok` flag (setl + test in the original), not a
// `||` condition; with `||` the whole loop's register allocation shifted.
MATCH_FUNC(0x481100)
void RGE_Map::F_481100(int v, RGE_Game_World* src, short y, short x, int r, int mode)
{
    (void)src;
    (void)r;
    int t = TerrainAt_481740(x, y);
    int cnt = trec[t].nObj_19c;
    for (int j = 0; j < cnt; j++) {
        int type = trec[t].objId_106[j];
        if (type == -1)
            continue;
        S480C20Player* pl = (S480C20Player*)v;
        S480C20Master* m = pl->masters[type];
        short d = trec[t].objDens_142[j];
        unsigned char c = trec[t].objPlace_17e[j];
        if (m == 0)
            continue;
        float fx, fy;
        if (mode == 0) {
            for (; d > 0; d -= 1000) {
                if (c) {
                    fx = x + 0.5f;
                    fy = y + 0.5f;
                } else {
                    fx = rand_5FCA45() * 3.0518509e-05f + x;
                    fy = rand_5FCA45() * 3.0518509e-05f + y;
                }
                int ok = 1;
                if (d < 1000)
                    ok = rand_5FCA45() * 1000 / 32767 < d;
                if (ok) {
                    if (!m->CheckPlacement_24((S480C20Player*)v, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0))
                        m->Create_1c((S480C20Player*)v, fx, fy, 0);
                }
            }
        } else if (mode == 1) {
            if (c) {
                fx = x + 0.5f;
                fy = y + 0.5f;
            } else {
                fx = rand_5FCA45() * 3.0518509e-05f + x;
                fy = rand_5FCA45() * 3.0518509e-05f + y;
            }
            if (!m->CheckPlacement_24(pl, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0)) {
                m->Create_1c(pl, fx, fy, 0);
                return;
            }
        }
    }
}

#pragma function(strcpy)
// 0x4813D0 — set offset triple `i` (+0x18, 6-byte records).
MATCH_FUNC(0x4813D0)
void RGE_Map::SetOff_4813D0(unsigned char i, short a, short b, short c)
{
    off_18[i][0] = a;
    off_18[i][1] = b;
    off_18[i][2] = c;
}

#pragma intrinsic(strcpy)
MATCH_FUNC(0x481410)
void RGE_Map::Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY)
{
    double x = (double)px / (double)tileW_8eae;
    double yp = py;
    double y = yp / (double)tileH_8eb0;
    double h = 0.0;
    switch (tile->shape) {
    case 0:
    case 9:
        h = 0.0;
        break;
    case 1:
        if (x > 0.5)
            h = y * 2.0 - (x - 0.5) * 2.0;
        else
            h = y * 2.0 - (0.5 - x) * 2.0;
        break;
    case 2:
        if (x > 0.5)
            h = x * -0.5 - (y - 0.5);
        else
            h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 3:
        if (x * 0.5 < yp)
            h = (1.0 - x) * 0.5 - (y - 0.5);
        else
            h = (1.0 - x) * 2.0 - 1.0 + y * 2.0;
        break;
    case 4:
        if ((1.0 - x) * 0.5 < yp)
            h = x * 0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 5:
        h = 1.0 - x * 2.0 + y * 2.0;
        break;
    case 6:
        h = x * -0.5 - (y - 0.5);
        break;
    case 7:
        h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 8:
        h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 10:
        if (y < 1.0)
            h = -y;
        else
            h = -1.0;
        break;
    case 11:
        if (x > 0.5)
            h = 0.0;
        else
            h = (0.5 - x) * 2.0;
        break;
    case 12:
        if (x > 0.5)
            h = (x - 0.5) * 2.0;
        else
            h = 0.0;
        break;
    case 13:
        if (x > 0.5)
            h = (x - 0.5 + y) * 2.0;
        else
            h = (0.5 - x + y) * 2.0;
        break;
    case 14:
        if (x > 0.5)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * -0.5 - (y - 0.5);
        break;
    case 15:
        if (1.0 - x * 0.5 < yp)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 16:
        if (1.0 - (1.0 - x) * 0.5 < yp)
            h = x * -0.5 - (y - 0.5);
        else
            h = 1.0 - x * 2.0 + y * 2.0;
        break;
    }
    double x2 = x * 2.0;
    float r = (float)((y * 2.0 - 1.0 + x2 + h) * 0.5);
    *outY = r;
    *outX = (float)(x2 - r);
}

// 0x481740 — terrain id of tile (x, y); 0 when above 0x20 or disabled with no alias.
MATCH_FUNC(0x481740)
unsigned char RGE_Map::TerrainAt_481740(short x, short y)
{
    unsigned char t = rows[y][x].terrain;
    if (t <= 0x20) {
        if (trec[t].h.enabled || trec[t].replacement_c0 >= 0)
            return t;
    }
    return 0;
}

// 0x4817A0 — set (apply, delta 0: to h clamped to 0..8) or raise by delta
// (clamped to 0..8) the elevation of the clipped tile rect; then for the rect
// grown by one tile recompute each tile's slope byte (0x481DA0), re-seat its
// objects (slot +0x38) and notify the current player's view; refresh and
// redraw.
// Matched: the clamp bounds are int locals (`int lo = 0; if (h < lo) h = lo;`
// survives the front-end fold of unsigned < 0 as test al,al / jae; `int hi = 8`
// keeps the reload), and x/y are function-scope so every loop shares one
// spill home per counter.
MATCH_FUNC(0x4817A0)
void RGE_Map::Elevate_4817A0(short x0, short y0, short x1, short y1, unsigned char h,
                                short delta, char apply)
{
    short x, y;
    S481AA0Player* pl = 0;
    if (world_8ee8->players_4c)
        pl = ((S481AA0Player**)world_8ee8->players_4c)[world_8ee8->curr_player_94];
    if (!ClipRect_5CFA40(&x0, &y0, &x1, &y1, 0, 0, width - 1, height - 1))
        return;
    if (apply) {
        if (delta != 0) {
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    M6213Tile* tile = &rows[y][x];
                    if (tile->f10)
                        Touch_483470(tile);
                    int v = tile->elev + delta;
                    int c = v;
                    if (c < 0)
                        c = 0;
                    if (v > 8)
                        c = 8;
                    tile->elev = c;
                }
            }
        } else {
            int lo = 0;
            if (h < lo)
                h = lo;
            int hi = 8;
            if (h > hi)
                h = hi;
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    M6213Tile* tile = &rows[y][x];
                    if (tile->f10)
                        Touch_483470(tile);
                    tile->elev = h;
                }
            }
        }
    }
    if (y0 > 0)
        y0--;
    if (y1 < height - 1)
        y1++;
    if (x0 > 0)
        x0--;
    if (x1 < width - 1)
        x1++;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            M6213Tile* tile = &rows[y][x];
            if (tile->f10)
                Touch_483470(tile);
            tile->shade = Slope_481DA0(x, y);
            if (tile->objCount > 0) {
                for (int i = 0; i < tile->objCount; i++) {
                    RGE_Static_Object* o = tile->objs[i];
                    o->SetLocation_48CF00(o->world_x_38, o->world_y_3c, 0);
                }
            }
            if (world_8ee8->game_state_29 != 3 && pl)
                pl->fc0.Touch_4AEF90(x, y);
        }
    }
    Refresh_47C870(x0, y0, x1, y1);
    Fill_47C740(x0, y0, x1, y1, 0);
}

// 0x481AA0 — change tile (x, y) to terrain terr; when the source has a unit
// list, redraw the tile, notify the current player's view and re-place units.
// Neighbour edge flags are refreshed either way.
MATCH_FUNC(0x481AA0)
void RGE_Map::SetTerrain_481AA0(RGE_Game_World* src, short x, short y, unsigned char terr,
                                   int a5, int a6)
{
    int v = (int)*src->players_4c;
    S481AA0Player* pl = ((S481AA0Player**)world_8ee8->players_4c)[world_8ee8->curr_player_94];
    M6213Tile* tile = &rows[y][x];
    short old = tile->terrain;
    if (old != (short)terr) {
        tile->terrain = terr;
        if (tile->f10)
            Touch_483470(tile);
        if (v) {
            Fill_47C740(x, y, x, y, 0);
            if (src->game_state_29 != 3)
                pl->fc0.Touch_4AEF90(x, y);
            int r = F_480F50(src, y, x, old, 1, a5, a6);
            F_481100(v, src, y, x, r, 0);
        }
    }
    Edge_482080(x, y);
}

// 0x481BA0 — paint terrain terr over the clipped tile rect (x0, y0)-(x1, y1)
// (when replace) and re-place each tile's units for player pl (0x480C20,
// clearing those of the old terrain); then refresh the edge flags of the
// rect grown by one tile and redraw it.
// The original keeps the (short)terr copy in the high half of its dword
// stack slot (`mov word ptr [esp+6], cx`); a plain short local is stored as a
// dword at [esp+4]. The two-short struct reproduces the slot.
MATCH_FUNC(0x481BA0)
void RGE_Map::Paint_481BA0(S480C20Player* pl, int a2, short x0, short y0, short x1,
                              short y1, unsigned char terr, char replace, int remove)
{
    struct { short lo; short hi; } tv;
    tv.hi = terr;
    if (tv.hi >= nTerr_8ea8)
        return;
    if (!trec[terr].h.enabled) {
        if (trec[terr].replacement_c0 <= -1)
            return;
        if (trec[trec[terr].replacement_c0].h.enabled != 1)
            return;
    }
    ClipRect_5CFA40(&x0, &y0, &x1, &y1, 0, 0, width - 1, height - 1);
    if (replace || pl) {
        for (short y = y0; y <= y1; y++) {
            M6213Tile* tile = &rows[y][x0];
            for (short x = x0; x <= x1; x++, tile++) {
                short old = tile->terrain;
                if (old != tv.hi && replace)
                    tile->terrain = terr;
                if (pl)
                    PlaceUnits_480C20(pl, a2, y, x, old, remove, -1, -1);
            }
        }
    }
    if (y0 > 0)
        y0--;
    if (y1 < height - 1)
        y1++;
    if (x0 > 0)
        x0--;
    if (x1 < width - 1)
        x1++;
    for (short yy = y0; yy <= y1; yy++) {
        for (short xx = x0; xx <= x1; xx++) {
            M6213Tile* tile = &rows[yy][xx];
            if (tile->f10)
                Touch_483470(tile);
            Edge_482080(xx, yy);
        }
    }
    Fill_47C740(x0, y0, x1, y1, 0);
}

MATCH_FUNC(0x481DA0)
char RGE_Map::Slope_481DA0(short x, short y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return 0;
    short e = (*(S481DA0Tile ***)&rows)[y][x].elev;
    short up = e + 1;
    short down = e - 1;
    short ur, u, r, dl, l, d, ul, dr;
    if (y > 0 && x < width - 1) ur = (*(S481DA0Tile ***)&rows)[y - 1][x + 1].elev; else ur = e;
    if (y > 0) u = (*(S481DA0Tile ***)&rows)[y - 1][x].elev; else u = e;
    if (x < width - 1) r = (*(S481DA0Tile ***)&rows)[y][x + 1].elev; else r = e;
    if (x > 0 && y < height - 1) dl = (*(S481DA0Tile ***)&rows)[y + 1][x - 1].elev; else dl = e;
    if (x > 0) l = (*(S481DA0Tile ***)&rows)[y][x - 1].elev; else l = e;
    if (y < height - 1) d = (*(S481DA0Tile ***)&rows)[y + 1][x].elev; else d = e;
    if (y > 0 && x > 0) ul = (*(S481DA0Tile ***)&rows)[y - 1][x - 1].elev; else ul = e;
    if (y < height - 1 && x < width - 1) dr = (*(S481DA0Tile ***)&rows)[y + 1][x + 1].elev; else dr = e;

    if (u == up && r == up) return 0xe;
    if (l == up && d == up) return 0xd;
    if (u == up && l == up) return 0x10;
    if (r == up && d == up) return 0xf;
    if (u == up) return 6;
    if (r == up) return 8;
    if (l == up) return 5;
    if (d == up) return 7;
    if (ur == up) {
        if (l == down && d == down) return 2;
        return 10;
    }
    if (dl == up) {
        if (u == down && r == down) return 1;
        return 9;
    }
    if (ul == up) {
        if (r == down && d == down) return 3;
        return 11;
    }
    if (dr == up) {
        if (u == down && l == down) return 4;
        return 12;
    }
    return 0;
}

#pragma function(strcpy)
// 0x482080 — set/clear tile bit0 (+0xB) when a neighbour's terrain (after the
// +0x98 alias) is higher; lower neighbours get their own bit0 set.
MATCH_FUNC(0x482080)
void RGE_Map::Edge_482080(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height) return;
    M6213Tile* t = &rows[y][x];
    int tt = t->terrain;
    if (terr[tt].replacement != -1) tt = terr[tt].replacement;
    char higher = 0;
    int h = terr[tt].blend_priority;
    if (t->f10) Touch_483470(t);
    for (int yy = y - 1; yy <= y + 1; yy++) {
        if (higher) break;
        for (int xx = x - 1; xx <= x + 1; xx++) {
            if (yy >= 0 && xx >= 0 && yy < height && xx < width) {
                M6213Tile* n = &rows[yy][xx];
                int nt = n->terrain;
                if (terr[nt].replacement != -1) nt = terr[nt].replacement;
                if (n->f10) Touch_483470(t);    // passes the centre tile (original)
                if (nt != tt) {
                    int nh = terr[nt].blend_priority;
                    if (h < nh) { higher = 1; break; }
                    if (h > nh) n->flags |= 1;
                }
            }
        }
    }
    if (higher) t->flags |= 1;
    else t->flags &= ~1;
}

// 0x482270 — tile (x, y, z) to screen: sx = (x + y) * half-width + ox,
// sy = (y + 1 - x - z) * half-height - half-height + oy.
MATCH_FUNC(0x482270)
void RGE_Map::ToScreen_482270(short* sx, short* sy, float x, float y, float z, int ox, int oy)
{
    *sx = (short)((int)((x + y) * halfTileX_8eb4) + ox);
    *sy = (short)((int)((y + 1.0f - x - z) * halfTileY_8eb2) - halfTileY_8eb2 + oy);
}

#ifndef MATCHED_NATIVE
// 0x4822E0 — build the object-list pools: size-class thresholds 2/4/12/250
// and block growth (map area / 8, / 32, 32, 16), the length -> class table
// (+0x8F00, 251 bytes) and the four pools with their first block.
MATCH_FUNC(0x4822E0)
void RGE_Map::InitPools_4822E0()
{
    int area = height * width;
    thr_8f04[0] = 2;
    thr_8f04[1] = 4;
    grow_8f14[0] = area / 8;
    thr_8f04[2] = 0xc;
    grow_8f14[2] = 0x20;
    grow_8f14[1] = area / 32;
    thr_8f04[3] = 0xfa;
    grow_8f14[3] = 0x10;
    cls_8f00 = (unsigned char*)operator new(0xfb);
    int k;
    int c;
    for (c = 0, k = 0; c <= 0xfa; c++) {
        if (c > thr_8f04[k])
            k++;
        cls_8f00[c] = (unsigned char)k;
    }
    for (int i = 0; i < 4; i++) {
        pools[i].blocks = 0;
        pools[i].counts = 0;
        pools[i].index_0c = i;
        pools[i].cap = 8;
        pools[i].nblocks = 0;
        pools[i].free_18 = 0;
        pools[i].cur = -1;
        pools[i].idx = -1;
        pools[i].total = 0;
        pools[i].avail = 0;
        pools[i].grow = grow_8f14[i];
        pools[i].size_30 = thr_8f04[i];
        Reset_4829D0(&pools[i]);
        Grow_4824B0(&pools[i], 8);
        AddBlock_482570(&pools[i], grow_8f14[i]);
    }
    poolsInit_8efc = 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x482410 — free every pool block, the block/count arrays and the class
// table.
MATCH_FUNC(0x482410)
void RGE_Map::FreePools_482410()
{
    if (poolsInit_8efc == 0)
        return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < pools[i].nblocks; j++)
            if (pools[i].blocks[j])
                free_5F90B0(pools[i].blocks[j]);
        if (pools[i].blocks)
            free_5F90B0(pools[i].blocks);
        if (pools[i].counts)
            free_5F90B0(pools[i].counts);
        pools[i].blocks = 0;
        pools[i].counts = 0;
    }
    free_5F90B0(cls_8f00);
    cls_8f00 = 0;
    poolsInit_8efc = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4824B0 — grow pool p's block/count arrays to n entries (no-op when they
// already hold more), carrying the old entries over.
#pragma intrinsic(memset)
MATCH_FUNC(0x4824B0)
void RGE_Map::Grow_4824B0(M6213Pool* p, int n)
{
    if (n < p->cap)
        return;
    int** nb = (int**)new_5F8F60(n * 4);
    memset(nb, 0, n * 4);
    int* nc = (int*)new_5F8F60(n * 4);
    memset(nc, 0, n * 4);
    if (p->blocks) {
        for (int i = 0; i < p->nblocks; i++) {
            nb[i] = p->blocks[i];
            nc[i] = p->counts[i];
        }
        free_5F90B0(p->blocks);
        free_5F90B0(p->counts);
    }
    p->counts = nc;
    p->blocks = nb;
    p->cap = n;
}
#pragma function(memset)
#endif

#ifndef MATCHED_NATIVE
// 0x482570 — add a block of n cells to pool p.
MATCH_FUNC(0x482570)
void RGE_Map::AddBlock_482570(M6213Pool* p, int n)
{
    if (p->nblocks == p->cap)
        Grow_4824B0(p, p->nblocks + 4);
    int i = p->nblocks;
    p->nblocks = i + 1;
    int sz = p->size_30 * n;
    p->counts[i] = n;
    p->blocks[i] = (int*)new_5F8F60(sz * 4);
    p->allocs_3c++;
    p->total += n;
    p->avail += n;
    if (p->cur == -1) {
        p->cur = i;
        p->idx = 0;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4825F0 — delete every object of a tile's list (busy flag +0x0F set
// meanwhile) and return its cells to the pool.
MATCH_FUNC(0x4825F0)
void RGE_Map::Clear_4825F0(M6213List* list)
{
    int n = list->count;
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n == 0)
        return;
    list->busy_0f = 1;
    for (int i = 0; i < n; i++)
        delete items[i];
    Free_4829B0(&pools[cls], (void**)items);
    list->items = 0;
    list->count = 0;
    list->busy_0f = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x482670 — delete the object at index i of a tile's list; the last one
// fills the hole and the list moves to the next smaller size class when its
// length crosses a class boundary (as 0x482760).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x482670)
void RGE_Map::RemoveAt_482670(M6213List* list, int i)
{
    int n = list->count;
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n > 0 && i < n) {
        list->busy_0f = 1;
        delete items[i];
        n--;
        list->busy_0f = 0;
        if (i < n)
            items[i] = items[n];
        if (n == 0) {
            Free_4829B0(&pools[cls], (void**)items);
            list->count = (unsigned char)n;
            return;
        }
        if (cls_8f00[n] != cls_8f00[n + 1]) {
            M6213Unit** nw = (M6213Unit**)Alloc_482920(cls - 1);
            memcpy(nw, items, n * 4);
            Free_4829B0(&pools[cls], (void**)items);
            list->items = nw;
        }
        list->count = (unsigned char)n;
    }
}
#pragma function(memcpy)
#endif

#ifndef MATCHED_NATIVE
// 0x482760 — remove u from a tile's object list; moves the list to the
// next smaller size class when its length crosses a class boundary.
// One `list->count = n` store shared by the n == 0 and class-change paths: a
// separate store in the n == 0 return took one more round-robin pick, so the
// class table base landed in eax (t+n as `add eax`) instead of edx (the
// original's `lea eax,[edx+ebx]` with the loads folded to [edx+ebx]).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x482760)
void RGE_Map::Remove_482760(M6213List* list, M6213Unit* u)
{
    int n = list->count;
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n > 0) {
        int i;
        for (i = 0; i < n; i++) {
            if (items[i] == u)
                goto found;
        }
        return;
found:
        n--;
        if (i < n)
            items[i] = items[n];
        if (n == 0) {
            Free_4829B0(&pools[cls], (void**)items);
        } else if (cls_8f00[n] != cls_8f00[n + 1]) {
            M6213Unit** nw = (M6213Unit**)Alloc_482920(cls - 1);
            memcpy(nw, items, n * 4);
            Free_4829B0(&pools[cls], (void**)items);
            list->items = nw;
        }
        list->count = (unsigned char)n;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x482860 — append u to a tile's object list (at most 250 entries),
// moving the list to the next size class when needed.
MATCH_FUNC(0x482860)
void RGE_Map::Add_482860(M6213List* list, M6213Unit* u)
{
    int n = list->count;
    if (n == 0) {
        M6213Unit** p = (M6213Unit**)Alloc_482920(0);
        list->items = p;
        p[0] = u;
        list->count = 1;
        return;
    }
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n < 250) {
        if (cls != cls_8f00[n + 1]) {
            M6213Unit** nw = (M6213Unit**)Alloc_482920(cls + 1);
            memcpy(nw, items, n * 4);
            Free_4829B0(&pools[cls], (void**)items);
            list->items = nw;
        }
        list->items[n] = u;
        list->count++;
    }
}
#pragma function(memcpy)
#endif

#ifndef MATCHED_NATIVE
// 0x482920 — take one cell from size class cls: the free list first, else
// carve the current block (adding a block when none is available).
MATCH_FUNC(0x482920)
void** RGE_Map::Alloc_482920(int cls)
{
    M6213Pool* p = &pools[cls];
    if (p->avail == 0)
        AddBlock_482570(p, p->grow);
    void** c = p->free_18;
    if (c) {
        p->free_18 = (void**)*c;
        p->avail--;
        return c;
    }
    c = (void**)&p->blocks[p->cur][p->size_30 * p->idx];
    p->avail--;
    p->idx++;
    if (p->idx == p->counts[p->cur]) {
        p->cur++;
        p->idx = 0;
        if (p->cur == p->nblocks) {
            p->cur = -1;
            if (p->avail > 0)
                __asm int 3
        }
    }
    return c;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4829B0)
extern "C" void __stdcall sub_4829B0(S4829B0* node, void** head)
{
    *head = node->field_18;
    node->field_18 = head;
    node->field_28++;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4829D0)
extern "C" void __stdcall sub_4829D0(S4829D0* p)
{
    p->field_34 = 0;
    p->field_38 = 0;
    p->field_3c = 0;
    p->field_40 = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4829F0 — the object of a tile's list with type +0x10 == id (and owner
// byte +0x48 == owner when checkOwner) nearest to (x, y), restricted to the
// zone of (x, y) when zone is given; the first match when x or y is -1.
MATCH_FUNC(0x4829F0)
M6213Unit* RGE_Map::Nearest_4829F0(M6213List* list, int id, float x, float y, char checkOwner, char owner, M6213Zone* zone)
{
    int z;
    if (x > -1.0f && y > -1.0f && zone)
        z = zone->Sound_52BDB0((int)x, (int)y);
    else
        z = -1;
    M6213Unit* best = 0;
    float bd = -1.0f;
    for (int i = 0; i < list->count; i++) {
        M6213Unit* u = list->items[i];
        if (u->type->id_10 != id)
            continue;
        if (checkOwner && u->f48 != owner)
            continue;
        if (x == -1.0f || y == -1.0f)
            return u;
        if (z > -1 && zone->Sound_52BDB0((int)u->x_38, (int)u->y_3c) != z)
            continue;
        float dx = x - u->x_38;
        float dy = y - u->y_3c;
        float d = dx * dx + dy * dy;
        if (bd == -1.0f || bd > d) {
            bd = d;
            best = u;
        }
    }
    return best;
}
#endif

#ifndef MATCHED_NATIVE
// 0x482B60 — first object of a tile's list whose type id (+0x16) is id
// (this unused).
MATCH_FUNC(0x482B60)
M6213Unit* RGE_Map::Find_482B60(M6213List* list, int id)
{
    for (int i = 0; i < list->count; i++)
        if (list->items[i]->type->cls_16 == id)
            return list->items[i];
    return 0;
}
#endif

// 0x482BB0 — draw one tile's object list (this unused). mode 15 = plain,
// 0 = with highlight surface prep, 0x80 = also draw fogged objects.
MATCH_FUNC(0x482BB0)
void RGE_Map::DrawList_482BB0(M6213List* list, int a2, int a3, int a4, M6213Surf* surf, unsigned char mode)
{
    int saved = 0;
    for (int i = 0; i < list->count; i++) {
        M6213Unit* u = list->items[i];
        if (!u) continue;
        char lit = 0;
        char fog = 0;
        char shade = 0;
        if (mode != 15 && u->type->type_04 >= 0x32 && u->f160) {
            if (u->mask & g_visible_mask_772210) {
                lit = 1;
                shade = 1;
            } else if (g_explored_mask_77220c & u->mask) {
                fog = 1;
                shade = 1;
            }
        }
        if (u->type->cls_16 == 0x22) {
            lit = 1;
            shade = 1;
        }
        RGE_Player* p = u->owner;
        int kind = u->type->fog_visibility_6d;
        if (shade && mode == 0)
            surf->Prep_5DC550(0, 0x28);
        if ((mode == 15 || lit) && kind != 3) {
            if (mode != 15) {
                saved = g_shape_draw_flags_74079c;
                g_shape_draw_flags_74079c = 0;
            }
            u->Draw(a2, a3, a4, (int)p->color_table_158);
            if (mode != 15)
                g_shape_draw_flags_74079c = saved;
        } else {
            if (mode == 0x80 || fog) {
                if (kind == 3) {
                    if (((int*)(((char**)p->world_8c->players_4c)[p->world_8c->curr_player_94] + 0xfc))[p->player_id])
                        u->Draw(a2, a3, a4, u->fac);
                } else if (kind) {
                    u->Draw(a2, a3, a4, (int)p->color_table_158);
                } else if (u->f36) {
                    u->DrawShadow_527AE0(a2, a3, a4);
                }
            }
            if (shade && mode == 0)   // skipped on the lit path (original)
                surf->Prep_5DC550(0, 5);
        }
    }
}

#pragma intrinsic(memset)
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
MATCH_FUNC(0x482D90)
void RGE_Map::InitShapes_482D90(int* res)
{
    M6213MemStatus ms;
    res_9034 = res;
    GlobalMemoryStatus(&ms);
    for (int i = 0; i < 17; i++) {
        tab_9048[i] = 0;
        tab_908c[i] = 0;
        tab_90d0[i] = 0;
    }
    preload_9038 = 0;
    cap_9040 = 400;
    int mb = (ms.dwTotalPhys + 0xdbba0) >> 20;
    if (mb <= 0x22) {
        cap_9040 = 0;
        preload_9038 = 1;
    } else {
        if (mb > 0x28)
            cap_9040 = mb <= 0x40 ? 1200 : 2500;
        else
            cap_9040 = 400;
    }
    n_9044 = 0;
    if (preload_9038) {
        cache_903c = 0;
        for (int k = 0; k < 17; k++)
            shapes_9114[k] = (TShape*)new M6213Shape(res_9034[0xe7 + k]);
    } else {
        cache_903c = (M6213CNode*)operator new(cap_9040 * 8);
        memset(cache_903c, 0, cap_9040 * 8);
        for (int k = 0; k < 17; k++)
            shapes_9114[k] = 0;
    }
}

// 0x482F10 — flush the shape cache: free every spare shape on the free
// lists and every cached object's shape, empty the lists and the cache.
MATCH_FUNC(0x482F10)
void RGE_Map::Flush_482F10()
{
    if (!cache_903c)
        return;
    int k;
    for (k = 0; k < 17; k++) {
        for (M6213CNode* n = (M6213CNode*)tab_90d0[k]; n; n = n->next) {
            TShape* s = (TShape*)n->p;
            if (s) {
                s->Dtor_51EAE0();
                free_5F90B0(s);
            }
            n->p = 0;
        }
    }
    for (int i = 0; i < n_9044; i++) {
        M6213CObj* o = cache_903c[i].p;
        if (o) {
            TShape* s = o->shape;
            if (s) {
                s->Dtor_51EAE0();
                free_5F90B0(s);
            }
            cache_903c[i].p->shape = 0;
        }
    }
    for (k = 0; k < 17; k++) {
        tab_9048[k] = 0;
        tab_908c[k] = 0;
        tab_90d0[k] = 0;
    }
    memset(cache_903c, 0, cap_9040 * 8);
    n_9044 = 0;
}

#pragma function(memset)
// 0x483010 — free the shape cache: flush, release the cache block and the
// 17 preloaded shapes.
MATCH_FUNC(0x483010)
void RGE_Map::FreeShapes_483010()
{
    Flush_482F10();
    if (cache_903c) {
        free_5F90B0(cache_903c);
        cache_903c = 0;
    }
    for (int k = 0; k < 17; k++) {
        TShape* s = shapes_9114[k];
        if (s) {
            s->Dtor_51EAE0();
            free_5F90B0(s);
        }
        shapes_9114[k] = 0;
    }
    cap_9040 = 0;
    n_9044 = 0;
    res_9034 = 0;
}

#ifndef MATCHED_NATIVE
// WIP: 95 instructions differ (was 110; permute: swapped x0/x1/y0/y1 update order; cleaned parens). Left: register/scheduling differences.
// WIP: 63 instructions differ (was 95; permute: moved y0 decl later and reordered loop updates for gain; removed neutral fp1/tmp1 temps, restored n_9044 increment, and cleaned extra parens). Left: register/scheduling differences.
// guided search 2026-12-17: blk 62 -> 56 via L2862: `((M6213CObj*)n->p)` through a block-scoped M6213CObj*
// blk-near 2026-12-18: guided_search baseline --force no gain (blk 56); no structural edit (register/arg-slot RA documented above).
// 2026-12-20 (56 -> 3): window in the original's order (x0, y0, then v), the object's x/y read
// into qx/qy before the four compares (both movsx first), shrink order x0, x1, y0, y1, and a
// plain `n->p->shape = 0` in evict. Left: the original loads +0x9034 twice (eax for x0/y0,
// esi for v); ours CSEs one load into esi (v first/last, a second view local, int-typed
// loads, y0 before x0: same bytes).
// 2026-12-21: inline View(this) / index / `*(T**)&res_9034` spellings for the two +0x9034
// loads: all CSE'd (3).
// 2026-12-21 wave 3: MATCH. x0/y0 read through a slot pointer `M6213View** pv = &res_9034`
// (`(*pv)->x_f8`) and v from res_9034 directly: C2 does not CSE the load through pv with the
// direct member load, so +0x9034 is loaded twice like the original.
MATCH_FUNC(0x483080)
void RGE_Map::CacheShape_483080(M6213CObj* o)
{
    int k = o->kind;
    if (preload_9038) {
        o->shape = shapes_9114[k];
        return;
    }
    M6213CNode* n = (M6213CNode*)tab_90d0[k];
    if (n) {
        tab_90d0[k] = (int)n->next;
        o->shape = (TShape*)n->p;
        n->p = o;
        n->next = 0;
        if (!tab_9048[k]) {
            tab_9048[k] = (int)n;
            tab_908c[k] = (int)n;
        } else {
            ((M6213CNode*)tab_908c[k])->next = n;
            tab_908c[k] = (int)n;
        }
        return;
    }
    if (n_9044 < cap_9040) {
        o->shape = (TShape*)new M6213Shape(((M6213View*)res_9034)->res_39c[k]);
        n = &cache_903c[n_9044];
        n->p = o;
        n->next = 0;
        if (!tab_9048[k])
            tab_9048[k] = (int)n;
        else
            ((M6213CNode*)tab_908c[k])->next = n;
        tab_908c[k] = (int)n;
        n_9044++;
        return;
    }
    M6213View** pv = (M6213View**)&res_9034;
    int x0 = (*pv)->x_f8 - 0xc0;
    int y0 = (*pv)->y_fc - 0x60;
    M6213View* v = (M6213View*)res_9034;
    int x1 = v->W_5C07A0() + v->x_f8 + 0x60;
    int y1 = v->H_5C05A0() + ((M6213View*)res_9034)->y_fc + 0x30;
    for (n = (M6213CNode*)tab_9048[k]; n; n = n->next) {
        int qx = n->p->x;
        int qy = n->p->y;
        if (qx < x0 || qx > x1 || qy < y0 || qy > y1)
            goto steal;
    }
    int i;
    for (i = 0; i < 17; i++) {
        if (i != k && tab_90d0[i])
            goto spare;
    }
    M6213CNode* prev;
    for (;;) {
        for (i = 0; i < 17; i++) {
            if (i == k)
                continue;
            prev = 0;
            for (n = (M6213CNode*)tab_9048[i]; n; prev = n, n = n->next) {
                int qx = n->p->x;
                int qy = n->p->y;
                if (qx < x0 || qx > x1 || qy < y0 || qy > y1)
                    goto evict;
            }
        }
        x0 += 0x60;
        x1 -= 0x60;
        y0 += 0x30;
        y1 -= 0x30;
    }
steal:
    o->shape = n->p->shape;
    n->p->shape = 0;
    n->p = o;
    return;
spare:
    n = (M6213CNode*)tab_90d0[i];
    tab_90d0[i] = (int)n->next;
    delete (TShape*)n->p;
    o->shape = (TShape*)new M6213Shape(((M6213View*)res_9034)->res_39c[k]);
    n->p = o;
    n->next = 0;
    if (!tab_9048[k]) {
        tab_9048[k] = (int)n;
        tab_908c[k] = (int)n;
    } else {
        ((M6213CNode*)tab_908c[k])->next = n;
        tab_908c[k] = (int)n;
    }
    return;
evict:
    delete n->p->shape;
    n->p->shape = 0;
    if (!prev)
        tab_9048[i] = (int)n->next;
    else
        prev->next = n->next;
    if ((M6213CNode*)tab_908c[i] == n)
        tab_908c[i] = (int)prev;
    o->shape = (TShape*)new M6213Shape(((M6213View*)res_9034)->res_39c[k]);
    n->p = o;
    n->next = 0;
    if (!tab_9048[k])
        tab_9048[k] = (int)n;
    else
        ((M6213CNode*)tab_908c[k])->next = n;
    tab_908c[k] = (int)n;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x483470)
void RGE_Map::Touch_483470(M6213Tile* t)
{
    M6213CObj* o = (M6213CObj*)t;
    int k = o->kind;
    if (!o->shape)
        return;
    M6213CNode* prev = 0;
    M6213CNode* n;
    for (n = (M6213CNode*)tab_9048[k]; n; prev = n, n = n->next)
        if (n->p == o)
            break;
    if (!n)
        __asm int 3
    n->p = (M6213CObj*)o->shape;
    o->shape = 0;
    if (!prev)
        tab_9048[k] = (int)n->next;
    else
        prev->next = n->next;
    if ((M6213CNode*)tab_908c[k] == n)
        tab_908c[k] = (int)prev;
    n->next = (M6213CNode*)tab_90d0[k];
    tab_90d0[k] = (int)n;
}
#endif
