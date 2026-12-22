// tu_591BC0.cpp: TU258 of the original link order (0x591BC0-0x595A90), low confidence; name: placeholder.
// Classes: nv:0x594060 nv:0x5942E0 nv:0x593D30 nv:0x595540 nv:0x595560 nv:0x595580
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_591BC0.cpp, Source/sim/C_cluster_593D30.cpp, Source/sim/C_cluster_594060.cpp, Source/sim/C_cluster_5942E0.cpp, Source/sim/C_cluster_595540.cpp, Source/sim/C_cluster_595560.cpp, Source/sim/free_sim.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_cluster_591BC0.cpp
#include "C_cluster_591BC0.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_5942E0.hpp"

extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);

extern float g_save_version_6611fc;                                      // data file version
void __cdecl sub_4BE980(int fd, void* p, int n);           // read

void __cdecl sub_4BEBD0(int fd, void* p, int n);           // write

// ---- from Source/sim/C_cluster_5942E0.cpp
#include "C_cluster_5942E0.hpp"
#include <string.h>

// 0x592960 — destructor body: free every row's id lists, then the four
// tables.

struct T5940C0Civ {
    char pad_00[0x18];
    short count_18;               // +0x18
    char pad_1a[2];
    int* avail_1c;                // +0x1C
};
#include "engine-late/C_vt62D238.hpp"   // folded: T5940C0World
#include "sim/C_vt62C1E0.hpp"   // folded: T596FC0Game, T5940C0App, T593D50Game
struct T5940C0Proto {
    char pad_00[0x5a];
    unsigned char b_5a;           // +0x5A
};
#include "types/sim/T59C600Tech.h"
struct T5940C0Player {
    char pad_00[0x74];
    T5940C0Proto** masters_74;    // +0x74
    char pad_78[0x155 - 0x78];
    unsigned char civ_155;        // +0x155
    char pad_156[0x102c - 0x156];
    T59C600Tech* tech_102c;       // +0x102C
};
class Cv_5940C0 : public C_cluster_5942E0 {
public:
    int Apply_5940C0(T5940C0Player* p);
};

// 0x5940C0 — seed the tree states from player p: 0x88 rows (units) by civ
// availability and the master +0x5A flag, 0x7C rows (buildings) and 0x84 rows
// (techs) by the tech-tree status 0x5903AB (2 -> 4, 3 -> 5); then 0x5942E0.
// WIP (544 vs 540): loop 1 keeps p in edi and spills i (original keeps p in
// its arg slot, i in ebp, row offset in edi); the original re-reads r->+0x14
// as a word for the 0x5903AB arg (ours reuses cx) and copies id with
// mov dx,ax in loop 3. Tried: inline civ getter, per-loop counters, no row
// pointer, permute.py --climb 6 (no gain). The header's void Apply_5940C0 decl is
// left alone (it returns 1, or 0 for a null player).
// W10: ralog: p is a split param piece (prio -22) that still takes edi; loop-1 i
// web 3/3 is split/spilled. `*(short*)&r->f14` is CSE'd back to cx (no change).
// logic-check 2026-12-16: imms 0/1 = codegen: +8 is our sub esp,8 frame (original push ecx)
// blk-near 2026-12-18: 18 tries + guided_search baseline --force no gain (blk 54);
// scoped/unique counters, decl scope/order, pl alias, nested if, early continues,
// while, pointer loops (69-75), hoisting t (76) all dropped.
// 2026-12-21 (wave 5) MATCH: the building loop reads the player's tech object through an inline
// accessor (accessor sweep: 54 -> 7) and the tech loop passes `(short)r->field_0` (a re-read the
// front end CSEs with id: the original's `mov dx,ax` copy for the short argument, 7 -> 0).
static inline T59C600Tech* Tech_5940C0(T5940C0Player* p) { return p->tech_102c; }

static inline int Back_595060(C_cluster_5942E0* c, S595420* r, S595380Rec* row, S5953D0Rec* t, int& k)
{
    for (k = 0; k < 10; k++) {
        if (r->reqKind_4c[k] == 2) {
            int id = r->reqId_24[k];
            S595420* q = c->Find_595420(id);
            if (q && c->M_5954C0(q) == row->field_0 && q->f10 == t->field_0)
                return 1;
        }
    }
    return 0;
}
static inline int Back_595060(C_cluster_5942E0* c, S595470Rec* r, S595380Rec* row, S5953D0Rec* t, int& k)
{
    for (k = 0; k < 10; k++) {
        if (r->reqKind_54[k] == 3) {
            int id = r->reqId_2c[k];
            S595470Rec* q = c->Find_595470(id);
            if (q && c->M_595500((S5953D0Rec*)q) == row->field_0 && q->fc == t->field_0)
                return 1;
        }
    }
    return 0;
}

// ---- from Source/sim/C_cluster_593D30.cpp
// C_cluster_593D30 — bodies moved here by owner evidence: the two call sites
// at 0x59CB8D and 0x59DA7E set ecx from [scene+0x16C0] and push the scene as
// the argument, so both bodies are members of this object.
#include "C_cluster_593D30.hpp"
#include "sim/C_cluster_5942E0.hpp"
#include "sim/C_cluster_58F260.hpp"

struct T593D50Entry {             // 0x0C-byte effect record
    unsigned char kind_0;         // +0x00
    char pad_1;
    short w2;                     // +0x02
    short w4;                     // +0x04
    short pad_6;
    float f8;                     // +0x08
};
struct T593D50Effect {
    char pad_00[0x24];
    short count_24;               // +0x24
    char pad_26[2];
    T593D50Entry* recs_28;        // +0x28
};
class T593D50Effects { public: T593D50Effect* M_462B20(short id); };
struct T593D50Civ { char pad_00[0x2a]; short effect_2a; };
struct T593D50World {
    char pad_00[0x50];
    short civCount_50;            // +0x50
    char pad_52[2];
    T593D50Civ** civs_54;         // +0x54
    T593D50Effects* effects_58;   // +0x58
    char pad_5c[0x1f4 - 0x5c];
    C_cluster_58F260* techs_1f4;  // +0x1F4
};

// 0x593D50 — apply civ civ's tech-tree effects to this (the 0x16C0 tree
// object, really a C_cluster_5942E0): effect commands 2 (enable unit/building
// with mode w4) and 0x66 (granted tech: mark it, then its own effect's 2/3
// commands), then every other civ's unique techs (record +0x12 > 0) as
// unavailable; refresh (0x5942E0); civ 3 also gets techs 0x75/0x1E7.
// The second pass tests b, the w4 of the last command-2 seen (original).
// Left: body logic and most layout match; the civ search keeps
// i in a register only in the original (ours spills it / merges both early
// return-0 epilogues and pushes ebp at entry instead of after the effect
// check), effect pointer in ebp (original spills it to +0x20), and the inner
// command-2 arms (original evaluates w4 == 1 then makes one call).
// W9: the first M_462B20 arg is int-typed in the original (`movsx eax,[eax+0x2a]`;
// ours `mov cx`): an `int eid` local gives the movsx but 153 overall. Tried ci set
// inside the loop (coalesced, no change), an inline FindCiv returning -1 (170),
// using i after the loop (no change).
// W11-2 (140 now): orig keeps the !e `return 0` inline and points the civ-loop guard
// at it (loop exit has its own return). Explicit guard + do/while civ search: 175.
// WIP: 89 instructions differ (was 96; permute: reordered i/k declarations, field pointers fp1/fp2, named temp for r->w4; cleaned tmp1).
// 2026-12-21 (wave 5, 93 -> 82): the tech loop reads the records through a `trecs` pointer taken before
// the loop (the original's +0x44 pointer IV starts from one `recs_0` load ahead of the loop) and the
// effect lookup / effect entries through plain chains (no fp1/fp2 slot pointers). Left: civ search
// registers (orig w ecx, i eax; ours w eax, i edx and i spilled); M_462B20 taking int gives the
// original's movsx push but 85. The first effect lookup through an inline accessor (`Fx_593D50(w)`,
// accessor sweep): 82 -> 70.
// 2026-12-21 (wave 6, 70 -> 52): the civ search as a top-exit endless `for` with its own `return 0`
// (loopx.py), and the effect entries read as `e2->recs_28[j].f` at each use (no r2 local, greedy unname).
// Left: civ search registers (orig w ecx / i eax, no i spill) and the zero-trip guard jumping to the
// `!e` return; `int eid` / an int M_462B20 parameter for the movsx push: 54..77. `short b = 0` after the
// effect lookup (declmove.py): 52 -> 51. One function-scope `int j` for the two effect-entry loops
// (scopehoist.py): 40; b's position then no longer matters (back at the top, stored first like the original).
// Left: the civ search (orig w ecx / i eax unspilled, ours w eax / i edx spilled to [esp+0x10]).
// 2026-12-22 wave 7 (40 -> 31): both effect-entry `case 2` arms take the id into an `int a` local first and
// make the call in each arm of an if/else (the first one with identical arms: the original keeps the dead
// `cmp w4,1` of that cross-jumped pair). Left: the civ search as above (i/ci coalesced into one home; ci
// assigned in the loop, after it, from civ, or civs[ci]: 31..51) and the frame slots that follow from it.
static inline T593D50Effects* Fx_593D50(T593D50World* w) { return w->effects_58; }

// ---- from Source/sim/C_cluster_594060.cpp
#include "C_cluster_594060.hpp"

// ---- from Source/sim/C_cluster_595540.cpp
#include "C_cluster_595540.hpp"

// ---- from Source/sim/C_cluster_595560.cpp
#include "C_cluster_595560.hpp"

// ---- from Source/sim/free_sim.cpp
// free_sim — sim-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_vt621F6C.hpp"    // panel base Hook_4A1CD0
#include "C_cluster_520720.hpp"
#include <math.h>

#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_vt622368.hpp"

// Batch 21: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with declared fields at the
// same byte offsets. A catalog size that disagrees with the decompiled body is
// called out in the comment for that function.

#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "sim/C_vt62C1E0.hpp"

// 0x59A3B0 (opposite direction) is TRIBE_Map::Opposite_59A3B0 in sim/C_vt62B308.cpp.

#include "sim/C_539A60.hpp"

// 0x591BC0 — load constructor body: clear, then read from fd (0x592AF0)
// when it is valid.
MATCH_FUNC(0x591BC0)
TRIBE_Tech_Tree::TRIBE_Tech_Tree(int fd, int a2)
{
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_24 = -1;
    f_28 = 0;
    f_20 = a2;
    if (fd >= 0)
        Load_592AF0(fd);
}

// 0x591C10 — copy constructor body: clear, then deep-copy src's four record
// arrays and every per-record int list (calloc + memcpy each).
MATCH_FUNC(0x591C10)
TRIBE_Tech_Tree* TRIBE_Tech_Tree::Copy_591C10(TRIBE_Tech_Tree* src, int a2)
{
    int i;
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_24 = -1;
    f_28 = 0;
    f_20 = a2;
    if (src) {
        n_00 = src->n_00;
        n_08 = src->n_08;
        n_10 = src->n_10;
        n_18 = src->n_18;
        f_24 = src->f_24;
        f_28 = src->f_28;
        r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
        r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
        r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
        r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
        memcpy(r0_04, src->r0_04, n_00 * sizeof(T591BC0Rec0));
        for (i = 0; i < n_00; i++) {
            if (r0_04[i].n_0c > 0) {
                r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                memcpy(r0_04[i].p_10, src->r0_04[i].p_10, r0_04[i].n_0c * 4);
            }
            if (r0_04[i].n_14 > 0) {
                r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                memcpy(r0_04[i].p_18, src->r0_04[i].p_18, r0_04[i].n_14 * 4);
            }
            if (r0_04[i].n_1c > 0) {
                r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                memcpy(r0_04[i].p_20, src->r0_04[i].p_20, r0_04[i].n_1c * 4);
            }
        }
        memcpy(r1_0c, src->r1_0c, n_08 * sizeof(T591BC0Rec1));
        for (i = 0; i < n_08; i++) {
            if (r1_0c[i].n_10 > 0) {
                r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                memcpy(r1_0c[i].p_14, src->r1_0c[i].p_14, r1_0c[i].n_10 * 4);
            }
            if (r1_0c[i].n_18 > 0) {
                r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                memcpy(r1_0c[i].p_1c, src->r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
            }
            if (r1_0c[i].n_20 > 0) {
                r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                memcpy(r1_0c[i].p_24, src->r1_0c[i].p_24, r1_0c[i].n_20 * 4);
            }
        }
        memcpy(r2_14, src->r2_14, n_10 * sizeof(T591BC0Rec2));
        for (i = 0; i < n_10; i++) {
            if (r2_14[i].n_18 > 0) {
                r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                memcpy(r2_14[i].p_1c, src->r2_14[i].p_1c, r2_14[i].n_18 * 4);
            }
        }
        memcpy(r3_1c, src->r3_1c, n_18 * sizeof(T591BC0Rec3));
        for (i = 0; i < n_18; i++) {
            if (r3_1c[i].n_10 > 0) {
                r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                memcpy(r3_1c[i].p_14, src->r3_1c[i].p_14, r3_1c[i].n_10 * 4);
            }
            if (r3_1c[i].n_18 > 0) {
                r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                memcpy(r3_1c[i].p_1c, src->r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
            }
            if (r3_1c[i].n_20 > 0) {
                r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                memcpy(r3_1c[i].p_24, src->r3_1c[i].p_24, r3_1c[i].n_20 * 4);
            }
        }
    }
    return this;
}

// 0x592110 — text load: clear, then read the four record arrays and their
// id lists / requirement pairs from a whitespace-separated text file; every
// record read gets 2 at +4/+8. Then lays the tree out (0x594060).
MATCH_FUNC(0x592110)
TRIBE_Tech_Tree* TRIBE_Tech_Tree::LoadText_592110(char* name)
{
    void* f;
    int ok;
    int i;
    int k;
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_28 = 0;
    f_20 = 0;
    ok = 1;
    f_24 = -1;
    f = fopen_5FCE01(name, "r");
    if (f) {
        if (fscanf_5FE1FC(f, "%d %d %d %d", &n_00, &n_08, &n_10, &n_18) != -1) {
            r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
            r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
            r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
            r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
            for (i = 0; i < n_00; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d", &r0_04[i].f_00, &r0_04[i].n_0c,
                                  &r0_04[i].n_14, &r0_04[i].n_1c) == -1) {
                    ok = 0;
                    break;
                }
                if (r0_04[i].n_0c > 0) {
                    r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                    for (k = 0; k < r0_04[i].n_0c; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_10[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r0_04[i].n_14 > 0) {
                    r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                    for (k = 0; k < r0_04[i].n_14; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_18[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r0_04[i].n_1c > 0) {
                    r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                    for (k = 0; k < r0_04[i].n_1c; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_20[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r0_04[i].n_24) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r0_04[i].n_24; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r0_04[i].a_28[k], &r0_04[i].a_50[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r0_04[i].i_04 = 2;
            }
            for (i = 0; i < n_08 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r1_0c[i].f_00, &r1_0c[i].f_04,
                                  &r1_0c[i].n_10, &r1_0c[i].n_18, &r1_0c[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                if (r1_0c[i].n_10 > 0) {
                    r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                    for (k = 0; k < r1_0c[i].n_10; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_14[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r1_0c[i].n_18 > 0) {
                    r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                    for (k = 0; k < r1_0c[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r1_0c[i].n_20 > 0) {
                    r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                    for (k = 0; k < r1_0c[i].n_20; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_24[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r1_0c[i].n_28) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r1_0c[i].n_28; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r1_0c[i].a_2c[k], &r1_0c[i].a_54[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r1_0c[i].i_08 = 2;
            }
            for (i = 0; i < n_10 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r2_14[i].f_00, &r2_14[i].f_04,
                                  &r2_14[i].f_10, &r2_14[i].f_14, &r2_14[i].n_18) == -1) {
                    ok = 0;
                    break;
                }
                if (r2_14[i].n_18 > 0) {
                    r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                    for (k = 0; k < r2_14[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r2_14[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r2_14[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r2_14[i].n_20; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r2_14[i].a_24[k], &r2_14[i].a_4c[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r2_14[i].i_08 = 2;
            }
            for (i = 0; i < n_18 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r3_1c[i].f_00, &r3_1c[i].f_0c,
                                  &r3_1c[i].n_10, &r3_1c[i].n_18, &r3_1c[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                if (r3_1c[i].n_10 > 0) {
                    r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                    for (k = 0; k < r3_1c[i].n_10; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_14[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r3_1c[i].n_18 > 0) {
                    r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                    for (k = 0; k < r3_1c[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r3_1c[i].n_20 > 0) {
                    r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                    for (k = 0; k < r3_1c[i].n_20; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_24[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r3_1c[i].n_28) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r3_1c[i].n_28; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r3_1c[i].a_2c[k], &r3_1c[i].a_54[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r3_1c[i].i_04 = 2;
            }
        }
        fclose_5FCD00(f);
    }
    ((C_cluster_5942E0*)this)->Layout_594060();
    return this;
}

MATCH_FUNC(0x592960)
void C_cluster_5942E0::Free_592960()
{
    int i;
    if (arr_4) {
        for (i = 0; i < count_0; i++) {
            if (arr_4[i].list_10)
                free_5F90B0(arr_4[i].list_10);
            if (arr_4[i].list_18)
                free_5F90B0(arr_4[i].list_18);
            if (arr_4[i].list_20)
                free_5F90B0(arr_4[i].list_20);
        }
        free_5F90B0(arr_4);
    }
    if (arr_c) {
        for (i = 0; i < count_8; i++) {
            if (arr_c[i].list_14)
                free_5F90B0(arr_c[i].list_14);
            if (arr_c[i].list_1c)
                free_5F90B0(arr_c[i].list_1c);
            if (arr_c[i].list_24)
                free_5F90B0(arr_c[i].list_24);
        }
        free_5F90B0(arr_c);
    }
    if (arr_14) {
        for (i = 0; i < count_10; i++) {
            if (arr_14[i].list_1c)
                free_5F90B0(arr_14[i].list_1c);
        }
        free_5F90B0(arr_14);
    }
    if (arr_1c) {
        for (i = 0; i < count_18; i++) {
            if (arr_1c[i].list_14)
                free_5F90B0(arr_1c[i].list_14);
            if (arr_1c[i].list_1c)
                free_5F90B0(arr_1c[i].list_1c);
            if (arr_1c[i].list_24)
                free_5F90B0(arr_1c[i].list_24);
        }
        free_5F90B0(arr_1c);
    }
}

// 0x592AF0 — read the four record arrays from fd (versioned): before 10.84
// every record's three int lists have a fixed length, later each is counted.
MATCH_FUNC(0x592AF0)
void TRIBE_Tech_Tree::Load_592AF0(int fd)
{
    int i;
    int sz;
    int cnt;
    sub_4BE980(fd, &n_00, 1);
    sub_4BE980(fd, &n_08, 1);
    sub_4BE980(fd, &n_10, 1);
    sub_4BE980(fd, &n_18, 1);
    if (g_save_version_6611fc >= 9.39f)
        sub_4BE980(fd, &f_28, 4);
    sz = 0;
    cnt = 10;
    if (g_save_version_6611fc < 10.38f) {
        sz = 0x28;
        cnt = 3;
    } else if (g_save_version_6611fc < 10.84f) {
        sz = 0x64;
    }
    r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
    for (i = 0; i < n_00; i++) {
        sub_4BE980(fd, &r0_04[i].f_00, 4);
        sub_4BE980(fd, &r0_04[i].c_04, 1);
        if (g_save_version_6611fc >= 10.84f) {
            sub_4BE980(fd, &r0_04[i].n_0c, 1);
            if (r0_04[i].n_0c > 0) {
                r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                sub_4BE980(fd, r0_04[i].p_10, r0_04[i].n_0c * 4);
            }
            sub_4BE980(fd, &r0_04[i].n_14, 1);
            if (r0_04[i].n_14 > 0) {
                r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                sub_4BE980(fd, r0_04[i].p_18, r0_04[i].n_14 * 4);
            }
            sub_4BE980(fd, &r0_04[i].n_1c, 1);
            if (r0_04[i].n_1c > 0) {
                r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                sub_4BE980(fd, r0_04[i].p_20, r0_04[i].n_1c * 4);
            }
        } else {
            r0_04[i].p_10 = (int*)calloc_5F8FF0(sz, 4);
            r0_04[i].p_18 = (int*)calloc_5F8FF0(sz, 4);
            r0_04[i].p_20 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r0_04[i].n_0c, 1);
            sub_4BE980(fd, r0_04[i].p_10, sz * 4);
            sub_4BE980(fd, &r0_04[i].n_14, 1);
            sub_4BE980(fd, r0_04[i].p_18, sz * 4);
            sub_4BE980(fd, &r0_04[i].n_1c, 1);
            sub_4BE980(fd, r0_04[i].p_20, sz * 4);
        }
        sub_4BE980(fd, r0_04[i].blk_24, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BE980(fd, &r0_04[i].c_78, 1);
            sub_4BE980(fd, r0_04[i].a_79, cnt);
            sub_4BE980(fd, r0_04[i].a_83, cnt);
            sub_4BE980(fd, &r0_04[i].c_8d, 1);
        }
        if (g_save_version_6611fc >= 9.51f)
            sub_4BE980(fd, &r0_04[i].f_08, 4);
    }
    r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
    for (i = 0; i < n_08; i++) {
        sub_4BE980(fd, &r1_0c[i].f_00, 4);
        sub_4BE980(fd, &r1_0c[i].c_08, 1);
        if (g_save_version_6611fc >= 10.84f) {
            sub_4BE980(fd, &r1_0c[i].n_10, 1);
            if (r1_0c[i].n_10 > 0) {
                r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                sub_4BE980(fd, r1_0c[i].p_14, r1_0c[i].n_10 * 4);
            }
            sub_4BE980(fd, &r1_0c[i].n_18, 1);
            if (r1_0c[i].n_18 > 0) {
                r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                sub_4BE980(fd, r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
            }
            sub_4BE980(fd, &r1_0c[i].n_20, 1);
            if (r1_0c[i].n_20 > 0) {
                r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                sub_4BE980(fd, r1_0c[i].p_24, r1_0c[i].n_20 * 4);
            }
        } else {
            r1_0c[i].p_14 = (int*)calloc_5F8FF0(sz, 4);
            r1_0c[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
            r1_0c[i].p_24 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r1_0c[i].n_10, 1);
            sub_4BE980(fd, r1_0c[i].p_14, sz * 4);
            sub_4BE980(fd, &r1_0c[i].n_18, 1);
            sub_4BE980(fd, r1_0c[i].p_1c, sz * 4);
            sub_4BE980(fd, &r1_0c[i].n_20, 1);
            sub_4BE980(fd, r1_0c[i].p_24, sz * 4);
        }
        sub_4BE980(fd, r1_0c[i].blk_28, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BE980(fd, &r1_0c[i].c_7c, 1);
            sub_4BE980(fd, r1_0c[i].a_7d, 5);
        }
        if (g_save_version_6611fc >= 9.42f)
            sub_4BE980(fd, r1_0c[i].a_82, 5);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BE980(fd, &r1_0c[i].f_0c, 4);
        if (g_save_version_6611fc >= 9.91f)
            sub_4BE980(fd, &r1_0c[i].f_04, 4);
    }
    r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
    for (i = 0; i < n_10; i++) {
        sub_4BE980(fd, &r2_14[i].f_00, 4);
        sub_4BE980(fd, &r2_14[i].c_08, 1);
        sub_4BE980(fd, &r2_14[i].f_10, 4);
        sub_4BE980(fd, r2_14[i].blk_20, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BE980(fd, &r2_14[i].f_74, 4);
            if (g_save_version_6611fc >= 10.84f) {
                sub_4BE980(fd, &r2_14[i].n_18, 1);
                if (r2_14[i].n_18 > 0) {
                    r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                    sub_4BE980(fd, r2_14[i].p_1c, r2_14[i].n_18 * 4);
                }
            } else {
                r2_14[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
                sub_4BE980(fd, &r2_14[i].n_18, 1);
                sub_4BE980(fd, r2_14[i].p_1c, sz * 4);
            }
        }
        if (g_save_version_6611fc >= 9.46f)
            sub_4BE980(fd, &r2_14[i].f_78, 4);
        if (g_save_version_6611fc >= 9.5f)
            sub_4BE980(fd, &r2_14[i].f_14, 4);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BE980(fd, &r2_14[i].f_0c, 4);
        if (g_save_version_6611fc >= 9.91f)
            sub_4BE980(fd, &r2_14[i].f_04, 4);
    }
    r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
    for (i = 0; i < n_18; i++) {
        sub_4BE980(fd, &r3_1c[i].f_00, 4);
        sub_4BE980(fd, &r3_1c[i].c_04, 1);
        sub_4BE980(fd, &r3_1c[i].f_0c, 4);
        if (g_save_version_6611fc >= 10.84f) {
            sub_4BE980(fd, &r3_1c[i].n_10, 1);
            if (r3_1c[i].n_10 > 0) {
                r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                sub_4BE980(fd, r3_1c[i].p_14, r3_1c[i].n_10 * 4);
            }
            sub_4BE980(fd, &r3_1c[i].n_18, 1);
            if (r3_1c[i].n_18 > 0) {
                r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                sub_4BE980(fd, r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
            }
            sub_4BE980(fd, &r3_1c[i].n_20, 1);
            if (r3_1c[i].n_20 > 0) {
                r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                sub_4BE980(fd, r3_1c[i].p_24, r3_1c[i].n_20 * 4);
            }
        } else {
            r3_1c[i].p_14 = (int*)calloc_5F8FF0(sz, 4);
            r3_1c[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
            r3_1c[i].p_24 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r3_1c[i].n_10, 1);
            sub_4BE980(fd, r3_1c[i].p_14, sz * 4);
            sub_4BE980(fd, &r3_1c[i].n_18, 1);
            sub_4BE980(fd, r3_1c[i].p_1c, sz * 4);
            sub_4BE980(fd, &r3_1c[i].n_20, 1);
            sub_4BE980(fd, r3_1c[i].p_24, sz * 4);
        }
        sub_4BE980(fd, r3_1c[i].blk_28, 0x54);
        if (g_save_version_6611fc >= 9.39f)
            sub_4BE980(fd, &r3_1c[i].f_7c, 4);
        if (g_save_version_6611fc >= 9.46f)
            sub_4BE980(fd, &r3_1c[i].f_80, 4);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BE980(fd, &r3_1c[i].f_08, 4);
    }
}

// 0x593590 — write the four record arrays (the counted-list layout of
// 0x592AF0's >= 10.84 path); the version-gated fields follow g_save_version_6611fc.
MATCH_FUNC(0x593590)
void TRIBE_Tech_Tree::Save_593590(int fd)
{
    int i;
    sub_4BEBD0(fd, &n_00, 1);
    sub_4BEBD0(fd, &n_08, 1);
    sub_4BEBD0(fd, &n_10, 1);
    sub_4BEBD0(fd, &n_18, 1);
    sub_4BEBD0(fd, &f_28, 4);
    for (i = 0; i < n_00; i++) {
        sub_4BEBD0(fd, &r0_04[i].f_00, 4);
        sub_4BEBD0(fd, &r0_04[i].c_04, 1);
        sub_4BEBD0(fd, &r0_04[i].n_0c, 1);
        if (r0_04[i].n_0c > 0)
            sub_4BEBD0(fd, r0_04[i].p_10, r0_04[i].n_0c * 4);
        sub_4BEBD0(fd, &r0_04[i].n_14, 1);
        if (r0_04[i].n_14 > 0)
            sub_4BEBD0(fd, r0_04[i].p_18, r0_04[i].n_14 * 4);
        sub_4BEBD0(fd, &r0_04[i].n_1c, 1);
        if (r0_04[i].n_1c > 0)
            sub_4BEBD0(fd, r0_04[i].p_20, r0_04[i].n_1c * 4);
        sub_4BEBD0(fd, r0_04[i].blk_24, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r0_04[i].c_78, 1);
            sub_4BEBD0(fd, r0_04[i].a_79, 10);
            sub_4BEBD0(fd, r0_04[i].a_83, 10);
            sub_4BEBD0(fd, &r0_04[i].c_8d, 1);
        }
        if (g_save_version_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r0_04[i].f_08, 4);
    }
    for (i = 0; i < n_08; i++) {
        sub_4BEBD0(fd, &r1_0c[i].f_00, 4);
        sub_4BEBD0(fd, &r1_0c[i].c_08, 1);
        sub_4BEBD0(fd, &r1_0c[i].n_10, 1);
        if (r1_0c[i].n_10 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_14, r1_0c[i].n_10 * 4);
        sub_4BEBD0(fd, &r1_0c[i].n_18, 1);
        if (r1_0c[i].n_18 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
        sub_4BEBD0(fd, &r1_0c[i].n_20, 1);
        if (r1_0c[i].n_20 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_24, r1_0c[i].n_20 * 4);
        sub_4BEBD0(fd, r1_0c[i].blk_28, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r1_0c[i].c_7c, 1);
            sub_4BEBD0(fd, r1_0c[i].a_7d, 5);
        }
        if (g_save_version_6611fc >= 9.42f)
            sub_4BEBD0(fd, r1_0c[i].a_82, 5);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r1_0c[i].f_0c, 4);
        if (g_save_version_6611fc >= 9.91f)
            sub_4BEBD0(fd, &r1_0c[i].f_04, 4);
    }
    for (i = 0; i < n_10; i++) {
        sub_4BEBD0(fd, &r2_14[i].f_00, 4);
        sub_4BEBD0(fd, &r2_14[i].c_08, 1);
        sub_4BEBD0(fd, &r2_14[i].f_10, 4);
        sub_4BEBD0(fd, r2_14[i].blk_20, 0x54);
        if (g_save_version_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r2_14[i].f_74, 4);
            sub_4BEBD0(fd, &r2_14[i].n_18, 1);
            if (r2_14[i].n_18 > 0)
                sub_4BEBD0(fd, r2_14[i].p_1c, r2_14[i].n_18 * 4);
        }
        if (g_save_version_6611fc >= 9.46f)
            sub_4BEBD0(fd, &r2_14[i].f_78, 4);
        if (g_save_version_6611fc >= 9.5f)
            sub_4BEBD0(fd, &r2_14[i].f_14, 4);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r2_14[i].f_0c, 4);
        if (g_save_version_6611fc >= 9.91f)
            sub_4BEBD0(fd, &r2_14[i].f_04, 4);
    }
    for (i = 0; i < n_18; i++) {
        sub_4BEBD0(fd, &r3_1c[i].f_00, 4);
        sub_4BEBD0(fd, &r3_1c[i].c_04, 1);
        sub_4BEBD0(fd, &r3_1c[i].f_0c, 4);
        sub_4BEBD0(fd, &r3_1c[i].n_10, 1);
        if (r3_1c[i].n_10 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_14, r3_1c[i].n_10 * 4);
        sub_4BEBD0(fd, &r3_1c[i].n_18, 1);
        if (r3_1c[i].n_18 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
        sub_4BEBD0(fd, &r3_1c[i].n_20, 1);
        if (r3_1c[i].n_20 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_24, r3_1c[i].n_20 * 4);
        sub_4BEBD0(fd, r3_1c[i].blk_28, 0x54);
        if (g_save_version_6611fc >= 9.39f)
            sub_4BEBD0(fd, &r3_1c[i].f_7c, 4);
        if (g_save_version_6611fc >= 9.46f)
            sub_4BEBD0(fd, &r3_1c[i].f_80, 4);
        if (g_save_version_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r3_1c[i].f_08, 4);
    }
}

// 0x593BD0 — store a value into the row of table k (1..4, selected by the low
// byte of a1) whose first dword equals the id; 1 on a hit, 0 otherwise. The
// original also gates the stored value to 1..5.
MATCH_FUNC(0x593BD0)
int C_cluster_5942E0::Set_593BD0(int k, int id, int value)
{
    int res = 0;
    int i;
    if (value < 1 || value > 5)
        return 0;
    switch ((unsigned char)k)
    {
    case 1:
        for (i = 0; i < count_0; i++)
        {
            if (id == arr_4[i].field_0)
            {
                arr_4[i].f4 = value;
                res = 1;
                break;
            }
        }
        break;
    case 2:
        for (i = 0; i < count_8; i++)
        {
            if (id == arr_c[i].field_0)
            {
                arr_c[i].f8 = value;
                res = 1;
                break;
            }
        }
        break;
    case 3:
        for (i = 0; i < count_10; i++)
        {
            if (id == arr_14[i].field_0)
            {
                arr_14[i].f8 = value;
                res = 1;
                break;
            }
        }
        break;
    case 4:
        for (i = 0; i < count_18; i++)
        {
            if (id == arr_1c[i].field_0)
            {
                arr_1c[i].f4 = value;
                res = 1;
                break;
            }
        }
        break;
    }
    return res;
}

// 0x593D30 — relay the argument's +0x155 byte to 593D50 (a member call on
// this) and return its result; a null argument returns 0. The original
// returns the (null) argument register there rather than a constant, which
// is what gives its inline `ret 4` on the null path (a `return 0` adds a
// xor and shares one ret).
MATCH_FUNC(0x593D30)
int C_cluster_593D30::ApplyCiv_593D30(TRIBE_Player* a1)
{
    if (!a1)
        return (int)a1;
    return ApplyCivTree_593D50(a1->civ_155);
}

WIP_FUNC(0x593D50)
int C_cluster_593D30::ApplyCivTree_593D50(int civ)
{
    C_cluster_5942E0* t = (C_cluster_5942E0*)this;
    T593D50World* w = ((T593D50World*)g_game_6645c4->world_41C);
    int i;
    int k;
    int j;
    short b = 0;
    for (i = 0; ; i++) {
        if (i >= w->civCount_50)
            return 0;
        if (i == civ)
            goto found;
    }
found:
    int ci = i;
    T593D50Effect* e = Fx_593D50(w)->M_462B20(w->civs_54[i]->effect_2a);
    if (!e)
        return 0;
    T593D50Entry* recs = e->recs_28;
    for (k = 0; k < e->count_24; k++) {
        T593D50Entry* r = &recs[k];
        switch (r->kind_0) {
        case 2: {
            short a = r->w2;
            b = r->w4;
            if (t->Find_5953D0(a)) {
                if (b == 1)
                    t->Set_593BD0(2, a, 2);
                else
                    t->Set_593BD0(2, a, 3);
            }
            if (t->Find_595420(a)) {
                if (b == 1)
                    t->Set_593BD0(3, a, 2);
                else
                    t->Set_593BD0(3, a, 3);
            }
            break;
        }
        case 0x66: {
            int id = (int)r->f8;
            if (id == -1)
                break;
            if (t->Set_593BD0(4, id, 3))
                break;
            C_cluster_58F260_Rec tr = ((T593D50World*)g_game_6645c4->world_41C)->techs_1f4->recs_0[id];
            T593D50Effect* e2 = ((T593D50World*)g_game_6645c4->world_41C)->effects_58->M_462B20(tr.id_28);
            if (!e2)
                break;
            for (j = 0; j < e2->count_24; j++) {
                switch (e2->recs_28[j].kind_0) {
                case 2:
                    {
                        int a = e2->recs_28[j].w2;
                        if (e2->recs_28[j].w4 == 1)
                            t->Set_593BD0(3, a, 3);
                        else
                            t->Set_593BD0(3, a, 3);
                    }
                    break;
                case 3: {
                    short s = e2->recs_28[j].w4;
                    if (t->Find_595420(s))
                        t->Set_593BD0(3, s, 3);
                    break;
                }
                }
            }
            break;
        }
        }
    }
    C_cluster_58F260_Rec* trecs = ((T593D50World*)g_game_6645c4->world_41C)->techs_1f4->recs_0;
    for (int m = 0; m < ((T593D50World*)g_game_6645c4->world_41C)->techs_1f4->count_4; m++) {
        C_cluster_58F260_Rec tr = trecs[m];
        if (tr.w12 > 0 && tr.w12 != ci) {
            T593D50Effect* e2 = ((T593D50World*)g_game_6645c4->world_41C)->effects_58->M_462B20(tr.id_28);
            if (e2) {
                for (j = 0; j < e2->count_24; j++) {
                    switch (e2->recs_28[j].kind_0) {
                    case 2: {
                        int a = e2->recs_28[j].w2;
                        if (b == 1)
                            t->Set_593BD0(3, a, 2);
                        else
                            t->Set_593BD0(3, a, 3);
                        break;
                    }
                    case 3: {
                        short s = e2->recs_28[j].w4;
                        if (t->Find_595420(s))
                            t->Set_593BD0(3, s, 3);
                        break;
                    }
                    }
                }
            }
        }
    }
    t->Update_5942E0();
    if (civ == 3) {
        t->Set_593BD0(2, 0x75, 3);
        t->Set_593BD0(2, 0x1e7, 3);
    }
    return 1;
}

// 0x594060 — lay out the tech tree: for every 0x90 row run the 0x84, 0x7C,
// flag and 0x88 link passes. Returns 1.
MATCH_FUNC(0x594060)
int C_cluster_5942E0::Layout_594060()
{
    for (int i = 0; i < count_0; i++)
    {
        S595380Rec* row = &arr_4[i];
        Links_594790(row);
        Links_594A60(row);
        SetFlag_594E70((int)row);
        Links_594E90(row);
    }
    return 1;
}

MATCH_FUNC(0x5940C0)
int Cv_5940C0::Apply_5940C0(T5940C0Player* p)
{
    int i;
    if (!p)
        return 0;
    for (i = 0; i < count_8; i++) {
        S5953D0Rec* r = &arr_c[i];
        int id = r->field_0;
        if (id >= 0) {
            T5940C0Civ* civ = ((T5940C0Civ**)g_game_6645c4->world_41C->entries_54)[p->civ_155];
            if (id < civ->count_18 && civ->avail_1c[id]) {
                if (id == 0x6d) {
                    r->f8 = 5;
                } else if (p->masters_74[id] && p->masters_74[id]->b_5a == 1) {
                    switch (r->f8) {
                    case 2: r->f8 = 5; break;
                    case 3: r->f8 = 3; break;
                    default: r->f8 = 5; break;
                    }
                } else {
                    switch (r->f8) {
                    case 2: r->f8 = 2; break;
                    case 3: r->f8 = 3; break;
                    default: r->f8 = 2; break;
                    }
                }
            }
        }
    }
    for (i = 0; i < count_10; i++) {
        S595420* r = &arr_14[i];
        int id = r->field_0;
        if (id >= 0) {
            T5940C0Civ* civ = ((T5940C0Civ**)g_game_6645c4->world_41C->entries_54)[p->civ_155];
            if (id < civ->count_18 && civ->avail_1c[id]) {
                if (r->f14 >= 0) {
                    short s = Tech_5940C0(p)->M_5903AB((short)r->f14);
                    if (s == 2)
                        r->f8 = 4;
                    else if (s == 3)
                        r->f8 = 5;
                } else if (p->masters_74[id] && p->masters_74[id]->b_5a == 1 && r->f8 == 2) {
                    S5953D0Rec* q = Find_5953D0(r->f10);
                    if (q && q->f8 == 5)
                        r->f8 = 5;
                }
            }
        }
    }
    T59C600Tech* t = p->tech_102c;
    for (i = 0; i < count_18; i++) {
        S595470Rec* r = &arr_1c[i];
        int id = r->field_0;
        if (id >= 0 && id < t->count_04) {
            short s = t->M_5903AB((short)r->field_0);
            if (s == 2)
                r->f4 = 4;
            else if (s == 3)
                r->f4 = 5;
        }
    }
    Update_5942E0();
    return 1;
}

// 0x5942E0 — propagate availability: every 0x88 / 0x7C / 0x84 record one
// of whose requirements (kind 0..3 = table, id) is already in state 3
// becomes state 3 itself (+0x08, or +0x04 for the last table). Returns 1.
MATCH_FUNC(0x5942E0)
int C_cluster_5942E0::Update_5942E0()
{
    int i, j;
    for (i = 0; i < count_8; i++) {
        S5953D0Rec* r = &arr_c[i];
        if (!r)
            continue;
        for (j = 0; j < r->nReq_28; j++) {
            switch (r->reqKind_54[j]) {
            case 0: {
                S595380Rec* p = Find_595380(r->reqId_2c[j]);
                if (p && p->f4 == 3) {
                    r->f8 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 1: {
                S5953D0Rec* p = Find_5953D0(r->reqId_2c[j]);
                if (p && p->f8 == 3) {
                    r->f8 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 2: {
                S595420* p = Find_595420(r->reqId_2c[j]);
                if (p && p->f8 == 3) {
                    r->f8 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 3: {
                S595470Rec* p = Find_595470(r->reqId_2c[j]);
                if (p && p->f4 == 3) {
                    r->f8 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            }
        }
    }
    for (i = 0; i < count_10; i++) {
        S595420* r = &arr_14[i];
        if (!r)
            continue;
        for (j = 0; j < r->nReq_20; j++) {
            switch (r->reqKind_4c[j]) {
            case 0: {
                S595380Rec* p = Find_595380(r->reqId_24[j]);
                if (p && p->f4 == 3) {
                    r->f8 = 3;
                    j = r->nReq_20;
                }
                break;
            }
            case 1: {
                S5953D0Rec* p = Find_5953D0(r->reqId_24[j]);
                if (p && p->f8 == 3) {
                    r->f8 = 3;
                    j = r->nReq_20;
                }
                break;
            }
            case 2: {
                S595420* p = Find_595420(r->reqId_24[j]);
                if (p && p->f8 == 3) {
                    r->f8 = 3;
                    j = r->nReq_20;
                }
                break;
            }
            case 3: {
                S595470Rec* p = Find_595470(r->reqId_24[j]);
                if (p && p->f4 == 3) {
                    r->f8 = 3;
                    j = r->nReq_20;
                }
                break;
            }
            }
        }
    }
    for (i = 0; i < count_18; i++) {
        S595470Rec* r = &arr_1c[i];
        if (!r)
            continue;
        for (j = 0; j < r->nReq_28; j++) {
            switch (r->reqKind_54[j]) {
            case 0: {
                S595380Rec* p = Find_595380(r->reqId_2c[j]);
                if (p && p->f4 == 3) {
                    r->f4 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 1: {
                S5953D0Rec* p = Find_5953D0(r->reqId_2c[j]);
                if (p && p->f8 == 3) {
                    r->f4 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 2: {
                S595420* p = Find_595420(r->reqId_2c[j]);
                if (p && p->f8 == 3) {
                    r->f4 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            case 3: {
                S595470Rec* p = Find_595470(r->reqId_2c[j]);
                if (p && p->f4 == 3) {
                    r->f4 = 3;
                    j = r->nReq_28;
                }
                break;
            }
            }
        }
    }
    return 1;
}

#pragma intrinsic(memset)
// 0x5945E0 — clear the per-row link/depth state of all four tables.
MATCH_FUNC(0x5945E0)
void C_cluster_5942E0::Clear_5945E0()
{
    int i;
    for (i = 0; i < count_0; i++) {
        S595380Rec* r = &arr_4[i];
        r->b78 = 0;
        memset(r->b79, 0, 10);
        memset(r->b83, 0, 10);
        r->b8d = 0;
    }
    for (i = 0; i < count_8; i++) {
        S5953D0Rec* r = &arr_c[i];
        r->b7c = 0;
        memset(r->b7d, 0, 5);
        memset(r->b82, 0, 5);
    }
    for (i = 0; i < count_10; i++) {
        S595420* r = &arr_14[i];
        r->f74 = 0;
        r->f78 = 0;
    }
    for (i = 0; i < count_18; i++) {
        S595470Rec* r = &arr_1c[i];
        r->f7c = 0;
        r->f80 = 0;
    }
}

#pragma function(memset)
// 0x5946C0 — set every row's state (v in 1..6) except rows already in
// state keep.
MATCH_FUNC(0x5946C0)
void C_cluster_5942E0::SetAll_5946C0(int v, int keep)
{
    int i;
    if (v < 1 || v > 6)
        return;
    for (i = 0; i < count_0; i++) {
        S595380Rec* r = &arr_4[i];
        if (r->f4 != keep)
            r->f4 = v;
    }
    for (i = 0; i < count_8; i++) {
        S5953D0Rec* r = &arr_c[i];
        if (r->f8 != keep)
            r->f8 = v;
    }
    for (i = 0; i < count_10; i++) {
        S595420* r = &arr_14[i];
        if (r->f8 != keep)
            r->f8 = v;
    }
    for (i = 0; i < count_18; i++) {
        S595470Rec* r = &arr_1c[i];
        if (r->f4 != keep)
            r->f4 = v;
    }
}

// 0x594790 — 0x84-table links of a 0x90 row: every root child gets depth 4
// and a chain (0x594930), then every child is linked under the row (0x594820).
MATCH_FUNC(0x594790)
int C_cluster_5942E0::Links_594790(S595380Rec* row)
{
    if (row == 0)
        return 0;
    int i;
    for (i = 0; i < row->count_1c; i++)
    {
        int id = row->list_20[i];
        S595470Rec* r = Find_595470(id);
        if (r)
        {
            r->f8 = 4;
            Root_594930(r);
        }
    }
    for (i = 0; i < row->count_1c; i++)
    {
        int id = row->list_20[i];
        S595470Rec* r = Find_595470(id);
        if (r)
            Link_594820(r, row);
    }
    return 1;
}

// 0x594820 — link a 0x84 record under row: 0 when one of its kind-3
// requirements belongs to the same row with the same key and +0x0C; else mark
// it (+0x80 = 1) and propagate depth 1 to its same-+0x0C children (0x594970).
MATCH_FUNC(0x594820)
int C_cluster_5942E0::Link_594820(S595470Rec* r, S595380Rec* row)
{
    if (r == 0)
        return 0;
    if (r->f80 >= 1)
        return 1;
    for (int i = 0; i < r->nReq_28; i++)
    {
        if (r->reqKind_54[i] == 3)
        {
            S595470Rec* q = Find_595470(r->reqId_2c[i]);
            if (q && M_595500((S5953D0Rec*)q) == row->field_0)
            {
                if (Count_595560(q) == Count_595560(r) && q->fc == r->fc)
                    return 0;
            }
        }
    }
    r->f80 = 1;
    if (r->count_20)
    {
        for (int j = 0; j < r->count_20; j++)
        {
            int id = r->list_24[j];
            S595470Rec* q = Find_595470(id);
            if (q && q->fc == r->fc)
                Mark_594970(q, row->field_0, 1);
        }
    }
    return 1;
}

// 0x594930 — start a chain at an unplaced 0x84 record with the next depth.
MATCH_FUNC(0x594930)
int C_cluster_5942E0::Root_594930(S595470Rec* r)
{
    int result = (int)r;
    if (!r)
        return result;
    if (r->f7c > 0)
        return 0;
    Chain_594A10(r, n_28 + 1);
    n_28++;
    return 1;
}

// 0x594970 — recursive depth mark of a 0x84 record whose key matches.
MATCH_FUNC(0x594970)
int C_cluster_5942E0::Mark_594970(S595470Rec* r, int key, int depth)
{
    if (r == 0)
        return 0;
    if (r->f80 >= 1)
        return 0;
    if (M_595500((S5953D0Rec*)r) != key)
        return 0;
    int d = depth + 1;
    r->f80 = d;
    if (r->count_20 <= 0)
        return 1;
    for (int i = 0; i < r->count_20; i++)
    {
        int id = r->list_24[i];
        S595470Rec* q = Find_595470(id);
        if (q)
            Mark_594970(q, key, d);
    }
    return 1;
}

// 0x594A10 — give an unplaced 0x84 record the chain depth and follow its
// single child.
MATCH_FUNC(0x594A10)
int C_cluster_5942E0::Chain_594A10(S595470Rec* r, int depth)
{
    int result = (int)r;
    if (!r)
        return result;
    if (r->f7c > 0)
        return 0;
    r->f7c = depth;
    if (r->count_20 == 1)
    {
        int id = r->list_24[0];
        S595470Rec* c = Find_595470(id);
        Chain_594A10(c, depth);
    }
    return 1;
}

// 0x594A60 — 0x7C-table links of a 0x90 row (kind 3 when +0x14 >= 0, else 2).
MATCH_FUNC(0x594A60)
int C_cluster_5942E0::Links_594A60(S595380Rec* row)
{
    if (row == 0)
        return 0;
    int i;
    for (i = 0; i < row->count_14; i++)
    {
        int id = row->list_18[i];
        S595420* r = Find_595420(id);
        if (r)
        {
            if (r->f14 >= 0)
                r->fc = 3;
            else
                r->fc = 2;
            Root_594C00(r);
        }
    }
    for (i = 0; i < row->count_14; i++)
    {
        int id = row->list_18[i];
        S595420* r = Find_595420(id);
        if (r)
            Link_594B00(r, row);
    }
    return 1;
}

// 0x594B00 — 0x7C counterpart of 0x594820 (kind-2 requirements, +0x10 key).
MATCH_FUNC(0x594B00)
int C_cluster_5942E0::Link_594B00(S595420* r, S595380Rec* row)
{
    if (r == 0)
        return 0;
    if (r->f78 >= 1)
        return 1;
    for (int i = 0; i < r->nReq_20; i++)
    {
        if (r->reqKind_4c[i] == 2)
        {
            S595420* q = Find_595420(r->reqId_24[i]);
            if (q && M_5954C0(q) == row->field_0)
            {
                if (Count_595540(q) == Count_595540(r) && q->f10 == r->f10)
                    return 0;
            }
        }
    }
    r->f78 = 1;
    if (r->count_18)
    {
        for (int j = 0; j < r->count_18; j++)
        {
            int id = r->list_1c[j];
            S595420* q = Find_595420(id);
            if (q->f10 == r->f10)
                Mark_594C40(q, row->field_0, 1);
        }
    }
    return 1;
}

// 0x594C00 — 0x7C counterpart of 0x594930.
MATCH_FUNC(0x594C00)
int C_cluster_5942E0::Root_594C00(S595420* r)
{
    int result = (int)r;
    if (!r)
        return result;
    if (r->f74 > 0)
        return 0;
    Chain_594CD0(r, n_28 + 1);
    n_28++;
    return 1;
}

// 0x594C40 — 0x7C counterpart of 0x594970; the original walks on with the
// found child itself (its loop tests the child's count).
// WIP: only the count==0 exit differs: the original jumps to the shared
// loop-exit epilogue, ours (early push ebp needs the two returns) gets its own.
// One-return forms push ebp late; tried while/for/goto/else variants, and a
// function-scope `int d;` assigned late (still late push).
// W7-8: also tried a one-return form, a byte-offset walk, early `count <= 0`
// return with do/for loops, pad scan 0..19: no change.
// W10: one-return + CSE `depth + 1` merges the exit but pushes ebp late (19);
// `++depth` param form: 50; d defined before the guards: 38. Needs entry ebp push
// with one shared return-1 block.
// close-0: the prologue pass runs before cross-jumping (0x5C3660), so the
// original = two return-1 blocks (two exits keep ebp at entry) whose tails
// merge after `pop edi`; ours never offers the outer one as a jump candidate
// (it falls into the exit). goto-fail tail, wrapping if, result variable: no.
// 2026-12-22 wave 7 (5): early `!count` return, top-exit for, if/else return, `int i` hoisted: 5..6.
WIP_FUNC(0x594C40)
int C_cluster_5942E0::Mark_594C40(S595420* r, int key, int depth)
{
    if (r == 0)
        return 0;
    if (r->f78 >= 1)
        return 0;
    if (M_5954C0(r) != key)
        return 0;
    int d = depth + 1;
    r->f78 = d;
    if (r->count_18 > 0)
    {
        int i = 0;
        do
        {
            int id = r->list_1c[i];
            r = Find_595420(id);
            if (r)
                Mark_594C40(r, key, d);
            i++;
        } while (r->count_18);
        return 1;
    }
    return 1;
}

// 0x594CD0 — 0x7C counterpart of 0x594A10.
MATCH_FUNC(0x594CD0)
int C_cluster_5942E0::Chain_594CD0(S595420* r, int depth)
{
    int result = (int)r;
    if (!r)
        return result;
    if (r->f74 > 0)
        return 0;
    r->f74 = depth;
    if (r->count_18 == 1)
    {
        int id = r->list_1c[0];
        S595420* c = Find_595420(id);
        Chain_594CD0(c, depth);
    }
    return 1;
}

// 0x594D20 — per 0x90 row j, count the 0x7C and 0x84 children of t that
// belong to it into t->b7d[j].
MATCH_FUNC(0x594D20)
int C_cluster_5942E0::Count_594D20(S5953D0Rec* t)
{
    if (t == 0)
        return 0;
    for (int j = 0; j < count_0; j++)
    {
        S595380Rec* row = &arr_4[j];
        int a = 0;
        int b = 0;
        int i;
        for (i = 0; i < t->count_18; i++)
        {
            int id = t->list_1c[i];
            S595420* q = Find_595420(id);
            if (q && M_5954C0(q) == row->field_0)
                a++;
        }
        for (i = 0; i < t->count_20; i++)
        {
            int id = t->list_24[i];
            S595470Rec* q = Find_595470(id);
            if (q && M_595500((S5953D0Rec*)q) == row->field_0)
                b++;
        }
        t->b7d[j] = a + b;
    }
    return 1;
}

// 0x594E10 — column of a 0x88 record: 6 for id 0x52, 6/7 (civ 11) for id
// 0x2D, else the largest of its five +0x82 bytes.
MATCH_FUNC(0x594E10)
int C_cluster_5942E0::Column_594E10(S5953D0Rec* rec)
{
    int best = 0;
    if (rec == 0)
        return -1;
    if (rec->field_0 == 0x52)
        return 6;
    if (rec->field_0 == 0x2d)
        return (civ_24 == 11) + 6;
    for (int i = 0; i < 5; i++)
    {
        if (rec->b82[i] > best)
            best = rec->b82[i];
    }
    return best;
}

// 0x594E70 — set [object+8] and report success; null passes through.
MATCH_FUNC(0x594E70)
int C_cluster_594060::SetFlag_594E70(int object)
{
    int result = object;
    if (!object)
        return result;
    *(int*)(object + 8) = 1;
    return 1;
}

// 0x594E90 — 0x88-table links of a 0x90 row: kind 6 for records without
// prerequisites/children, else 5; count (0x594D20), link (0x594F20), place.
MATCH_FUNC(0x594E90)
int C_cluster_5942E0::Links_594E90(S595380Rec* row)
{
    if (row == 0)
        return 0;
    for (int i = 0; i < row->count_c; i++)
    {
        int id = row->list_10[i];
        S5953D0Rec* t = Find_5953D0(id);
        if (t)
        {
            if (t->count_18 > 0 || t->count_20 > 0 || t->count_10 > 0)
                t->fc = 5;
            else
                t->fc = 6;
            Count_594D20(t);
            Link_594F20(t, row);
            Place_595060(t);
        }
    }
    return 1;
}

// 0x594F20 — link a 0x88 record under row unless one of its kind-1
// requirements already belongs to it; then mark its prerequisites.
MATCH_FUNC(0x594F20)
int C_cluster_5942E0::Link_594F20(S5953D0Rec* t, S595380Rec* row)
{
    if (t == 0)
        return 0;
    if (t->b7c < 1)
    {
        for (int i = 0; i < t->nReq_28; i++)
        {
            if (t->reqKind_54[i] == 1)
            {
                S5953D0Rec* q = Find_5953D0(t->reqId_2c[i]);
                if (q && M_595500(q) == row->field_0)
                    return 0;
            }
        }
        t->b7c = 1;
        if (t->count_10)
        {
            for (int j = 0; j < t->count_10; j++)
            {
                int id = t->list_14[j];
                S5953D0Rec* q = Find_5953D0(id);
                Mark_594FC0(q, row->field_0, 1);
            }
        }
    }
    return 1;
}

// 0x594FC0 — recursive depth mark of a 0x88 record whose key matches.
MATCH_FUNC(0x594FC0)
int C_cluster_5942E0::Mark_594FC0(S5953D0Rec* t, int key, int depth)
{
    if (t == 0)
        return 0;
    if (t->b7c >= 1)
        return 0;
    if (M_595500(t) != key)
        return 0;
    t->b7c = (unsigned char)(depth + 1);
    if (t->count_10 <= 0)
        return 1;
    for (int i = 0; i < t->count_10; i++)
    {
        int id = t->list_14[i];
        S5953D0Rec* q = Find_5953D0(id);
        if (q)
            Mark_594FC0(q, key, depth + 1);
    }
    return 1;
}

// 0x595060 — per 0x90 row, count the 0x88 record's 0x7C / 0x84 children of
// that row with no same-row kind-2 / kind-3 parent pointing back at t
// (+0x82[row] = total), then widen the +0x82 span between each child's key
// and its first child's key.
// WIP: layout/frame match; scratch-register choice differs (orig reuses eax for
// t->list_1c[i], ours loads into ecx; later eax/ecx/edx rotations follow). Back_595060 helpers
// with a shared k fixed the loop exit threading and slots; permute.py: nothing.
// W10: ralog -l: the element load is an rr pick (ecx after the eax base); orig reuses eax.
// `int id = t->list_xx[i];` locals in all four loops: 123 (roles flip).
// blk-near 2026-12-18: 3 tries + guided_search improved base (30 -> 30), kept improvement, no drop.
// Tried pointer-arith first element read (39), scoped int* list local for first loop (81),
// local int id = t->list_1c[i] only in first counting loop (39 -> 30 blk, 30 instr).
// WIP: 30 instructions differ, blk 30 (was 39 instr/blk 39; blk-near: local id only in first counting loop fixed eax reuse).
// 2026-12-21 (wave 2): MATCH with `int id = ...;` before every Find_ call (both Back_595060
// helpers and all four loops): a scripted 2^5 cross product; the helper locals alone are 13,
// the loops alone up to 123, all five 0 (the 2026-12-20 "split nested calls" lever, applied jointly).
MATCH_FUNC(0x595060)
int C_cluster_5942E0::Place_595060(S5953D0Rec* t)
{
    int i;
    int j;
    int k;
    int b;
    int a;
    S595380Rec* row;
    if (!t)
        return 0;
    for (j = 0; j < count_0; j++) {
        row = &arr_4[j];
        a = 0;
        b = 0;
        for (i = 0; i < t->count_18; i++) {
            int id = t->list_1c[i];
            S595420* r = Find_595420(id);
            if (!r || M_5954C0(r) != row->field_0)
                continue;
            if (!Back_595060(this, r, row, t, k))
                b++;
        }
        for (i = 0; i < t->count_20; i++) {
            int id = t->list_24[i];
            S595470Rec* r = Find_595470(id);
            if (!r || M_595500((S5953D0Rec*)r) != row->field_0)
                continue;
            if (!Back_595060(this, r, row, t, k))
                a++;
        }
        t->b82[j] = b + a;
    }
    for (j = 0; j < count_0; j++) {
        row = &arr_4[j];
        for (i = 0; i < t->count_18; i++) {
            int id = t->list_1c[i];
            S595420* r = Find_595420(id);
            if (!r)
                continue;
            int key = M_5954C0(r);
            if (M_5954C0(r) == row->field_0) {
                S595420* q = Find_595420(M_5955E0(r));
                if (q) {
                    int e = M_5954C0(q);
                    for (int c = key + 1; c < e; c++)
                        t->b82[c - 1]++;
                }
            }
        }
        for (i = 0; i < t->count_20; i++) {
            int id = t->list_24[i];
            S595470Rec* r = Find_595470(id);
            if (!r)
                continue;
            int key = M_595500((S5953D0Rec*)r);
            if (M_595500((S5953D0Rec*)r) == row->field_0) {
                S595470Rec* q = Find_595470(M_5955C0(r));
                if (q) {
                    int e = M_595500((S5953D0Rec*)q);
                    for (int c = key + 1; c < e; c++)
                        t->b82[c - 1]++;
                }
            }
        }
    }
    return 1;
}

// 0x595380 — scan the 0x90-stride table at +0x04 (count byte +0x00) for the
// entry whose first dword equals a1; return that entry or 0.
MATCH_FUNC(0x595380)
S595380Rec* C_cluster_5942E0::Find_595380(int a1)
{
    S595380Rec* res = 0;
    for (int i = 0; i < count_0; i++)
    {
        if (arr_4[i].field_0 == a1)
        {
            res = &arr_4[i];
            break;
        }
    }
    return res;
}

// 0x5953D0 — scan the 0x88-stride table at +0x0C (count byte +0x08) for the
// entry whose first dword equals a1; return that entry or 0.
MATCH_FUNC(0x5953D0)
S5953D0Rec* C_cluster_5942E0::Find_5953D0(int a1)
{
    S5953D0Rec* res = 0;
    for (int i = 0; i < count_8; i++)
    {
        if (arr_c[i].field_0 == a1)
        {
            res = &arr_c[i];
            break;
        }
    }
    return res;
}

// 0x595420 — scan the 0x7C-stride table at +0x14 (count byte +0x10) for the
// entry whose first dword equals a1; return that entry or 0.
MATCH_FUNC(0x595420)
S595420* C_cluster_5942E0::Find_595420(int a1)
{
    S595420* res = 0;
    for (int i = 0; i < count_10; i++)
    {
        if (arr_14[i].field_0 == a1)
        {
            res = &arr_14[i];
            break;
        }
    }
    return res;
}

// 0x595470 — scan the 0x84-stride table at +0x1C (count byte +0x18) for the
// entry whose first dword equals a1; return that entry or 0.
MATCH_FUNC(0x595470)
S595470Rec* C_cluster_5942E0::Find_595470(int a1)
{
    S595470Rec* res = 0;
    for (int i = 0; i < count_18; i++)
    {
        if (arr_1c[i].field_0 == a1)
        {
            res = &arr_1c[i];
            break;
        }
    }
    return res;
}

// 0x5954C0 — key of a 0x7C record: the id of its first kind-0 requirement,
// -1 when none.
MATCH_FUNC(0x5954C0)
int C_cluster_5942E0::M_5954C0(S595420* rec)
{
    if (rec)
    {
        int n = rec->nReq_20;
        for (int i = 0; i < n; i++)
        {
            if (rec->reqKind_4c[i] == 0)
                return rec->reqId_24[i];
        }
    }
    return -1;
}

// 0x595500 — key of a 0x88 (or 0x84) record: the id of its first kind-0
// requirement, -1 when none.
MATCH_FUNC(0x595500)
int C_cluster_5942E0::M_595500(S5953D0Rec* rec)
{
    if (rec)
    {
        int n = rec->nReq_28;
        for (int i = 0; i < n; i++)
        {
            if (rec->reqKind_54[i] == 0)
                return rec->reqId_2c[i];
        }
    }
    return -1;
}

MATCH_FUNC(0x595540)
int C_cluster_595540::Count_595540(S595540Node* p)
{
    if (p == 0)
        return -1;
    return p->field_10;
}

MATCH_FUNC(0x595560)
int C_cluster_595560::Count_595560(S595540Node* p)
{
    if (p == 0)
        return -1;
    return p->field_C;
}

// 0x595580 — id of the first kind-1 requirement of a 0x88 record, -1 when
// none (or no record).
MATCH_FUNC(0x595580)
int C_cluster_5942E0::M_595580(S5953D0Rec* rec)
{
    int res = -1;
    if (rec == 0)
        return -1;
    int i = 0;
    int n = rec->nReq_28;
    for (; i < n; i++)
    {
        if (rec->reqKind_54[i] == 1)
        {
            res = rec->reqId_2c[i];
            break;
        }
    }
    return res;
}

MATCH_FUNC(0x5955C0)
int __stdcall sub_5955C0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 32) > 0)
        result = **(int**)(a1 + 36);
    return result;
}

MATCH_FUNC(0x5955E0)
int __stdcall sub_5955E0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 24) > 0)
        result = **(int**)(a1 + 28);
    return result;
}

// 0x595600 — list (kind, id) of a 0x7C row's requirements that resolve to
// another row: kind 1 = 0x88 row other than this row's +0x10, kinds 2/3 =
// 0x7C/0x84 rows whose key (0x595540/0x595560) differs from this row's.
// Returns 1 when any was listed.
MATCH_FUNC(0x595600)
int C_cluster_5942E0::Deps_595600(T595600Out* out, S595420* t)
{
    int any = 0;
    int n = 0;
    out->count_0 = 0;
    for (int k = 0; k < 10; k++) {
        out->kind_2c[n] = -1;
        out->id_4[n] = -1;
    }
    if (!t)
        return 0;
    int self = Count_595540(t);
    for (int i = 0; i < t->nReq_20 && i < 10; i++) {
        switch (t->reqKind_4c[i]) {
        case 3: {
            S595470Rec* r = Find_595470(t->reqId_24[i]);
            if (r) {
                int v = Count_595560(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 3;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        case 2: {
            S595420* r = Find_595420(t->reqId_24[i]);
            if (r) {
                int v = Count_595540(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 2;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        case 1: {
            S5953D0Rec* r = Find_5953D0(t->reqId_24[i]);
            if (r && r->field_0 != t->f10) {
                out->kind_2c[n] = 1;
                out->id_4[n] = r->field_0;
                n++;
                out->count_0 = n;
                any = 1;
            }
            break;
        }
        }
    }
    return any;
}

// 0x595780 — as 0x595600 for a 0x84 row (kind 1 skips this row's +0x0C).
MATCH_FUNC(0x595780)
int C_cluster_5942E0::Deps_595780(T595600Out* out, S595470Rec* t)
{
    int any = 0;
    int n = 0;
    out->count_0 = 0;
    if (!t)
        return 0;
    int self = Count_595560(t);
    for (int i = 0; i < t->nReq_28 && i < 10; i++) {
        switch (t->reqKind_54[i]) {
        case 3: {
            S595470Rec* r = Find_595470(t->reqId_2c[i]);
            if (r) {
                int v = Count_595560(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 3;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        case 2: {
            S595420* r = Find_595420(t->reqId_2c[i]);
            if (r) {
                int v = Count_595540(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 2;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        case 1: {
            S5953D0Rec* r = Find_5953D0(t->reqId_2c[i]);
            if (r && r->field_0 != t->fc) {
                out->kind_2c[n] = 1;
                out->id_4[n] = r->field_0;
                n++;
                out->count_0 = n;
                any = 1;
            }
            break;
        }
        }
    }
    return any;
}

// 0x5958F0 — as 0x595600 for a 0x88 row (kinds 2/3 only, key 0x595580).
MATCH_FUNC(0x5958F0)
int C_cluster_5942E0::Deps_5958F0(T595600Out* out, S5953D0Rec* t)
{
    int any = 0;
    int n = 0;
    out->count_0 = 0;
    if (!t)
        return 0;
    int self = M_595580(t);
    for (int i = 0; i < t->nReq_28 && i < 10; i++) {
        switch (t->reqKind_54[i]) {
        case 3: {
            S595470Rec* r = Find_595470(t->reqId_2c[i]);
            if (r) {
                int v = Count_595560(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 3;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        case 2: {
            S595420* r = Find_595420(t->reqId_2c[i]);
            if (r) {
                int v = Count_595540(r);
                if (v >= 0 && v != self) {
                    out->kind_2c[n] = 2;
                    out->id_4[n] = r->field_0;
                    n++;
                    out->count_0 = n;
                    any = 1;
                }
            }
            break;
        }
        }
    }
    return any;
}

// 0x595A20 — count the 0x84 rows and the placed (+0x14 >= 0) 0x7C rows in
// state 2, 4 or 5.
MATCH_FUNC(0x595A20)
int C_cluster_5942E0::Count_595A20()
{
    int n = 0;
    int i;
    for (i = 0; i < count_18; i++) {
        S595470Rec* r = &arr_1c[i];
        if (r && (r->f4 == 2 || r->f4 == 4 || r->f4 == 5))
            n++;
    }
    for (i = 0; i < count_10; i++) {
        S595420* r = &arr_14[i];
        if (r && r->f14 >= 0 && (r->f8 == 2 || r->f8 == 4 || r->f8 == 5))
            n++;
    }
    return n;
}
