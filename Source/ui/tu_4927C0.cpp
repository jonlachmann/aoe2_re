// tu_4927C0.cpp: TU110 of the original link order (0x4927C0-0x497DA0), low confidence; name: placeholder.
// Classes: nv:0x493860 nv:0x493C50 nv:0x43A0A0 nv:0x492EC0 nv:0x493710 nv:0x494680
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_493710.cpp, Source/ui/C_cluster_494560.cpp, Source/ui/C_cluster_49B030.cpp, Source/ui/Path_496480.cpp, Source/ui/S497D80.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4927C0, 0x4927D0.

// ---- from Source/ui/C_cluster_493710.cpp
// C_cluster_493710 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class + Pt2/Box

// Segment/segment intersection 0x492890 (cdecl); a segment is a point pair.
struct S492890Seg { Pt2_496480 a; Pt2_496480 b; };
struct S492890Pt { float x, y; };
extern char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out);

#ifndef MATCHED_NATIVE
// 0x4929C0 — obstacle polygon ctor (new'd 0x2C bytes by 0x495A40): 16
// points + 16 values, 8 boxes; counts the live obstacles in g_66e800.
extern int g_66e800;

// 0x492A30 — obstacle polygon dtor: free the boxes, points and values; the
// last live obstacle also frees the shared g_66e804 scratch buffer.
extern Pt2_496480* g_66e804;
extern int g_66e808;
#endif // MATCHED_NATIVE

// 0x492F80 — add n points to the polygon and rebuild it as their convex hull
// (gift wrapping on a pseudo-angle, starting from the max-y/max-x point);
// points within 1e-7 of an existing vertex are dropped. Scratch buffer
// g_66e804 (capacity g_66e808) is shared by all obstacles.
// WIP: logic and frame shape match; register allocation differs: the
// original keeps the running count in ebp and never caches g_66e804 (reloads
// it at every use), the end pointer spilled to p's slot; ours caches
// g_66e804 in ebp and spills the count, which shifts every later block.
// Tried: separate m vs reusing n, decl order, volatile buffer + locals.
extern Pt2_496480* g_66e804;
extern int g_66e808;
static inline float Angle_492F80(float dy, float dx)
{
    float ax = dx;
    *(int*)&ax &= 0x7fffffff;
    float ay = dy;
    *(int*)&ay &= 0x7fffffff;
    float t = ay + ax;
    float a;
    if (t == 0.0f)
        a = 0.0f;
    else
        a = dy / t;
    if (*(int*)&dx & 0x80000000)
        a = 2.0f - a;
    else if (*(int*)&dy & 0x80000000)
        a = a + 4.0f;
    return a * 90.0f;
}
#pragma intrinsic(memcpy)
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: permute.py (bestD before bestA, bestAng == a2) 304 -> 292 diff
// lines. Root: VC6 enregisters g_66e804 in ebp across the dedup loop and
// spills the count; orig keeps the count in ebp and reloads the global after
// each int store. A fresh count local instead of reusing n changes nothing.
// W3-H: the two dedup appends through a volatile view of g_66e804 (GV_492F80)
// stop the global's register range: count in ebp like the orig, 292 -> 259.
// Left: orig frame 0x28 (ours 0x24; ours re-spills n to its param home after
// the loop), the start scan re-runs `fld r->y; fcomp start.y` for `>` (ours
// reuses the flags), and the later loops' scheduling.
#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)

#undef GV_492F80
#pragma intrinsic(memcpy)

// ---- from Source/ui/C_cluster_49B030.cpp
// RGE_Object_Manager / C_cluster_49C1D0 — the obstruction manager ("ob manager",
// log c:\aoeobmanager.txt gated on the LOGOBMANAGER command-line switch): a
// per-tile occupancy word grid (+0x18/+0x1C) plus a hierarchical cell quadtree
// (+0x8C..+0x1B8) of 12-byte cells, with the pick/collect methods
// 0x49C760..0x49E8D0 (formerly on the local S49D460 view). Ctor 0x49AFB0,
// dtor 0x49B030.
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_cluster_49B030.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"            // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"    // game world (world_time_10)
#include "C_cluster_49F3A0.hpp"          // authoritative TObPool / TObPoolNode
#include "C_cluster_494560.hpp"          // TPtList_4A6E60 arrays at +0xC0/+0xC4
#include "ui/Obs_496480.hpp"             // authoritative obstacle-polygon class
#include <string.h>
#pragma intrinsic(memset)

extern void __cdecl sub_5F90B0(void* p);                    // operator delete / free

extern char g_66E840;                     // obmanager logging enabled
extern float g_66E810;
extern float g_66E814;
extern float g_66E818;
extern float g_66E81C;
extern float g_66E820;
extern float g_66E824;
extern float g_66E828;
extern float g_66E82C;
extern float g_66E830;
extern float g_66E834;
extern float g_66E838;
extern float g_66E83C;
extern unsigned char g_653360[];          // terrain -> obstruction class

// Node pool: authoritative TObPool / TObPoolNode live in ui/C_cluster_49F3A0.hpp
// and its .cpp (ctor 0x49F250, dtor 0x49F2A0, alloc 0x49F410, free 0x49F480).

// 0xD8-byte helper owned at +0x1B8 (ctor 0x494320(owner), dtor 0x494390).
// 0x494570 clears the obstacle-pointer array and scratch allocations; the
// +0xC0/+0xC4 arrays are TPtList_4A6E60 objects deleted via 0x5FCEE8 (0x34).
// 0x34-byte TPtList array element wrapper: the real destructor lets the
// compiler emit the 0x5FCEE8 delete[] iterator call seen in 0x494570.
class TPtListC0 : public TPtList_4A6E60 { public: ~TPtListC0(); };
class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    void M_494570();
    void Clear_494680();
    void* owner_00;                       // +0x00
    void* field_04;                       // +0x04
    int count_08;                         // +0x08
    Obs_496480** array_0c;                // +0x0C
    char pad_10[0x88 - 0x10];
    unsigned char byte_88;                // +0x88
    char pad_89[0x8c - 0x89];
    int field_8c;                         // +0x8C
    int field_90;                         // +0x90
    void* field_94;                       // +0x94
    void* field_98;                       // +0x98
    char pad_9c[0xa4 - 0x9c];
    void* field_a4;                       // +0xA4
    void* field_a8;                       // +0xA8
    void* field_ac;                       // +0xAC
    char pad_b0[0xc0 - 0xb0];
    TPtListC0* array_c0;                  // +0xC0
    TPtListC0* array_c4;                  // +0xC4
    char pad_c8[0xd8 - 0xc8];
};

struct TObTile {                          // 28-byte map tile record
    char pad_00[5];
    unsigned char terrain_05;             // +0x05
    char pad_06[0x1C - 6];
};
#include "ui/C_vt6213C0.hpp"   // folded: TObMap, TObProjMap

struct TObUnit;
struct TObNode {                          // pooled obstruction node
    int shape_0;                          // +0x00 2 = box, 3 = ...
    unsigned char cls_4;                  // +0x04 obstruction class
    unsigned char f5;                     // +0x05
    unsigned char f6;                     // +0x06
    unsigned char kind_07;                // +0x07
    TObUnit* unit_8;                      // +0x08
    TObNode* next_C;                      // +0x0C marked-tile list
    int cell_10;                          // +0x10 cell index
    int idx_14;                           // +0x14 slot in the cell
    int id_18;                            // +0x18
    unsigned char c1C;                    // +0x1C index into v_20: min y
    unsigned char c1D;                    // +0x1D max y
    unsigned char c1E;                    // +0x1E max x
    unsigned char c1F;                    // +0x1F min x
    union {
        struct {
            float x0_20;                  // +0x20
            float y0_24;                  // +0x24
            float x1_28;                  // +0x28
            float y1_2C;                  // +0x2C
        };
        float v_20[4];
    };
    float fx0_30;                         // +0x30 footprint
    float fy0_34;                         // +0x34
    float fx1_38;                         // +0x38
    float fy1_3C;                         // +0x3C
};
struct TObCell {                          // 12 bytes
    TObNode** items_0;
    int count_4;
    int cap_8;
};

// The unit's filter hook (vtable slot +0x2E0), seen through a slot-only view.
#define OB_V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
#include "sim/C_vt627094.hpp"   // folded: TObFilterVt
#undef OB_V4

struct TObPoint {
    float x, y;
};
struct TObHit {                           // 16 bytes
    TObNode* node_0;
    int id_4;
    TObPoint pt_8;
};

#include "ui/C_vt621200.hpp"   // folded: T627094Unit, TObType
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct TObUnit {
    char pad_00[4];
    int id_4;                             // +0x04
    RGE_Master_Static_Object* type_8;                      // +0x08
    RGE_Player* owner_C;                    // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                           // +0x38
    float y_3C;                           // +0x3C
    char pad_40[0x50 - 0x40];
    TObNode* node_50;                     // +0x50
    TObNode* node_54;                     // +0x54 second node chain (0x49C1D0)
};

#ifndef MATCHED_NATIVE
// 0x494320 / 0x494390 / 0x494400 — the 0xD8-byte path-finder helper
// (TObHelper, = Path_496480_Sys) constructor, destructor and reset. The
// members with ctors/dtors are spelled out so VC6 emits the same EH states:
// the two 0xC-byte S497D80 records at +0x64 (vector iterators 0x5FCE66 /
// 0x5FCEE8) and the inline 0xC-byte node vector at +0x7C. One view class per
// ctor/dtor (suffix naming), sharing TOBHELPER_FIELDS. The reset clears the
// counters, ignore list, hit list and bounds (-1 at +0xB0..+0xBC), the two
// open-list sentinel links, sets the iteration cap through the folded
// +0x10 setter 0x43A0A0 and allocates the two TPtList[4] arrays at
// +0xC0/+0xC4 (default-ctor closure 0x494560, dtor 0x4A6ED0).
class TObRec64 {                  // S497D80: ctor 0x497D80, dtor 0x497D90
public:
    TObRec64();
    ~TObRec64();
    void* p_00;
    int f_04;
    int f_08;
};
class TObVecP7C {                 // inline-constructed 0xC-byte vector at +0x7C
public:
    void* p_00;
    int f_04;
    int f_08;
    TObVecP7C() : p_00(0), f_04(0), f_08(0) {}
    ~TObVecP7C() { if (p_00) sub_5F90B0(p_00); }
};
class TPtListArrC0 : public TPtList_4A6E60 {
public:
    TPtListArrC0(int a1 = -1) : TPtList_4A6E60(a1) {}
    ~TPtListArrC0();
};
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
class TObHelperData {
public:
    TOBHELPER_FIELDS
    void Init_494400();
    void SetInt_43A0A0(int v);
};
class TObHelper_494320 {
public:
    TOBHELPER_FIELDS
    TObHelper_494320(void* owner);
    void Init_494400();
};
class TObHelper_494390 {
public:
    TOBHELPER_FIELDS
    ~TObHelper_494390();
    void Init_494400();
    void M_494570();
};

#endif

// NOTE: 0x494680 is already matched as Path_496480_Sys::Clear_494680 in
// ui/Path_496480.cpp; this 0xD8 helper view is the same object layout, so no
// duplicate body/marker is defined here. It is called from M_494570 below.

// 2-D point passed by value to the segment helpers below.
struct S49D460Pt {
    float x, y;
    S49D460Pt() {}
    S49D460Pt(float ax, float ay) { x = ax; y = ay; }
};

// Sedgewick ccw: +1 counter-clockwise, -1 clockwise, collinear cases by
// projection. The same body exists as an inline copy (CcwInline) that VC6
// expanded at the first two sites of Hit_49D7E0.
#define S49D460_CCW_BODY \
{ \
    float dx1 = p1.x - p0.x; \
    float dy1 = p1.y - p0.y; \
    float dx2 = p2.x - p0.x; \
    float dy2 = p2.y - p0.y; \
    if (dx1 * dy2 > dy1 * dx2) \
        return 1; \
    if (dx1 * dy2 < dy1 * dx2) \
        return -1; \
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f) \
        return -1; \
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2) \
        return 1; \
    return 0; \
}

// 0x49EAE0 — debug-draw a node's shape: kind 2/3 = box (4 projected corners,
// one kind-1 quad), kind 5 = circle (an 8-point kind-6 octagon below 0.125
// radius, else two 7-point kind-7 half outlines). 0 for other kinds or when
// the draw list is full. Single-exit source (ret = 0; break) keeps ret in bl;
// one shared d (0.7071r, then 0.5r) gives the original's frame slots.
struct TObDrawNode {
    char pad_00[0x2D];
    unsigned char n_2D;                   // +0x2D last point index
    char pad_2E[2];
    short px_30[8];                       // +0x30
    short py_40[8];                       // +0x40
};
class TObDrawList {
public:
    TObDrawNode* Add_5DC8F0(int kind, int key, int a3, int a4, int a5, int a6, int a7, int a8,
                            int a9, int a10, int layer, int color, int id);
};
extern TObDrawList* g_7407b0;

// 0x49F150 — append a screen line (16-byte record) and its colour to debug
// line list `list` (+0x28 / +0x48 / +0x68, 1023 max).
struct TObLine { int x0, y0, x1, y1; };

// 0x49F1C0 — project a world-space segment through the map (0x47D410) and
// queue it on the global obstruction manager's line list.
#include "ui/C_vt6213C0.hpp"
extern RGE_Object_Manager* g_object_manager_66db74;

#undef OB_V4
#undef TOBHELPER_FIELDS
#undef S49D460_CCW_BODY
#pragma function(memset)

// ---- from Source/ui/C_cluster_494560.cpp
// C_cluster_494560 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61CE24.hpp"   // Vector3
#include "ui/C_cluster_494560.hpp"

// 0x494560 — call the -1 setup helper.
extern void __stdcall sub_4A6E60(int a1);

// 0x4A6E60.. — a growable array of 12-byte (x, y, z) float points that is
// also the head of a ring (+0/+4 point at itself when empty). The static
// instance is built by 0x494560. Ctor named by class suffix for match.py.
extern unsigned int g_6221bc;
extern unsigned int g_6221c0;
extern unsigned int g_6221c4;
extern float g_61d998;

// 0x4A6F50 — insert p at index 0, growing (first to grow_24, then doubling)
// when full. 0 when an allocation fails.

extern float g_6611fc;

// ---- from Source/ui/Path_496480.cpp
// Path_496480 — path finder system (Path_496480_Sys, 0x494680..0x497D60 and
// Find_496480), moved out of free_ui.cpp. Layout in ui/Path_496480.hpp.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern float g_61c584;

// Guest-only TU: the bodies use guest pointers and the 0x6645C4 world.
#ifndef MATCHED_NATIVE
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#include "ui/Path_496480.hpp"

// 0x494A80 — set up the "ignore" list (+0x8C/+0x94): with `on` the n unit
// ids, plus the key of each 1x1 tile-centred unit's tile whose flag row has
// a bit outside `mask` (low byte).
extern "C" double __cdecl fmod(double, double);
extern "C" double __cdecl floor(double);

static inline void SetPt3_496100(Vector3* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

static inline void SetPt3_497C80(Vector3* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

// 0x495A40 — take the next obstacle slot (reusing a parked one, else a new
// 0x2C-byte polygon); its index goes to *idx.
struct ObsNew_495A40 : Obs_496480 {
#ifdef MATCHED_NATIVE
    ObsNew_495A40() { Init_4929C0(); }
#else
    ObsNew_495A40();    // 0x4929C0
#endif
};

static inline float Abs_495AD0(float v)
{
    *(int*)&v &= 0x7fffffff;
    return v;
}

// 0x497620 — trace around obstacle o from p: a search on open/closed list 1
// whose nodes step along the four axis directions (0x621DE8) to the next
// box (Ray_493860) or polygon edge (PolyRay_493C50). With a goal g it stops
// at the target / goal (or a clear line to g) and builds the best chain into
// paths[0] (0 = reached, 1 = best effort, 2 = nothing); without one every
// edge exit becomes its own path in paths[] (up to max, deduped by end point,
// side per path in arr[]) and it returns 4/5 (5: p was inside a box). A
// start inside a box seeds the 16 dirs of 0x653270 at 2r. 6 = bad args,
// 3 = boxed in; *ok is set once any ray leaves the boxes. Note: after an
// edge exit the remaining directions continue from the new chain node (the
// original reuses `node`).
static inline void SetCost_497620(Path_496480* q, float c)
{
    q->cost = c;
}
extern Pt2_496480 g_653270[16];
extern Pt2_496480 g_621de8[4];

inline float D2P_496480(Vector3* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->z - g->y;
    return dx * dx + dy * dy;
}
inline float D2N_496480(Node_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->y - g->y;
    return dx * dx + dy * dy;
}
// 0x496480 — path search from (sx,sy) to (gx,gy) for a unit of the given
// radius: seed the open list, expand around start/goal obstacles, then pop
// nodes until one reaches the goal (or the target object within range),
// growing the search bounds (+0xB0..+0xBC) at most twice, and build the path.
// Owner class unknown (callers: 0x48D9B4); guest-only body.
// WIP: control flow and every call/argument match; remaining diff is register
// allocation (original keeps `radius` in ebp across the outer loop, ours keeps
// p12 there), which in turn shifts the stack-slot layout, plus the x87
// operand order of the two squared-distance compares in the finish block.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 427 instructions differ (was 451; permute: decl reorders iter/expansions and flag/goalIdx, swapped Prep/bdx, comm swap radius+b0, temps tmp1/tmp2 h_14, paren remove nHits cond; cleaned tmp2; kept tmp1 for gain). Left: register/scheduling differences.
// 2026-12-21 wave 4 (399 -> 379): node->y through an inline accessor in the Line_49BF00 call (accx.py;
// node->x there 381, both 407; adding the vertex_20 accessor at the goalIdx Find: 373 but flat 414).
// 2026-12-21 wave 5: took that vertex_20 accessor (379 -> 373).
static inline float NY496480(Node_496480* p) { return p->y; }
static inline int NV496480(Node_496480* p) { return p->vertex_20; }
// 2026-12-21 wave 6 (373 -> 361): accgreedy: n->x at the bounds test, node->x at the goal
// distance, vertex_20 at the goalObs Find and na->g_18 at the open-list compare through
// accessors (364); slotcombo: the map Set_49C2F0 call through a slot pointer (361); the Trace
// out local `unused` at function scope (widen.py: 359).
static inline float NX496480(Node_496480* p) { return p->x; }
static inline float NG496480(Node_496480* p) { return p->g_18; }
#endif // MATCHED_NATIVE

#pragma intrinsic(sqrt)

// ---- from Source/ui/S497D80.cpp
// S497D80 — the 0xC-byte helper record construct/destruct pair used by the
// obstruction-manager TObWorld member array at +0x64.
#include "S497D80.hpp"

extern void __cdecl sub_5F90B0v(void* p);      // operator delete / free


// 0x492890 — cdecl segment/segment intersection: a and b are {x0,y0,x1,y1}
// segments; on a crossing (both parameters within [-1e-7, 1+1e-7]) writes the
// point on a to *out and returns 1. The degenerate test compares the raw
// |den| bit pattern (as an unsigned) against 1e-7f, so only den == 0 fails it.
// b12: VC6 sinks `na` below the den test here (original computes it before,
// leaving only na on x87); bits-local, if/else nesting, nb precompute don't
// stop it. `na = inv * na` after tb gets closest (63 lines).
// WIP: same arithmetic and order; the original keeps adx/ady/oy/ox in memory
// (frame 0x14) and only bdy/bdx/na on the x87 stack, ours enregisters
// oy/ox/ady (frame 0xc) and evaluates na after the den test.
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H: `volatile` on adx and oy (stand-in for whatever kept them in memory)
// puts adx/ady/oy/ox in memory, na before the den test, frame 0x14: 91 -> 25
// diff lines. Left: the volatile oy load is a scheduling barrier, so the
// `[esp+0x10] = 0` (fild hi dword) and den `and 0x7fffffff` sink below it
// (orig: at entry / before `fstp ox`). (void)&x, reference helpers, all-inline
// expressions and a bits local don't keep the vars in memory; permute: no gain.
// W5-04: adx/ady/oy/ox written out at each use (CSE temps go to stack slots, as in
// gta2_re) keeps adx in memory but sinks na and stores bdx (95 lines); na = inv * na: 88.
// W8: the original's memory homes are a's/b's dead param slots (adx at a, den
// at b) plus 3 frame dwords; struct locals (ad.x/ad.y, o.x/o.y) get enregistered
// on x87 too (82 instrs). Park (only a volatile stand-in comes close).
// 2026-12-21 wave 4: only oy's volatile matters (adx plain: 10); `#pragma optimize("p", on)` (/Op) instead: 53-61.
WIP_FUNC(0x492890)
char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out)
{
    float bdy = b->b.y - b->a.y;
    volatile float adx = a->b.x - a->a.x;
    float ady = a->b.y - a->a.y;
    float bdx = b->b.x - b->a.x;
    float den = adx * bdy - bdx * ady;
    volatile float oy = a->a.y - b->a.y;
    float ox = a->a.x - b->a.x;
    float na = oy * bdx - ox * bdy;
    if ((*(unsigned long*)&den & 0x7fffffff) < 1e-7f)
        return 0;
    float inv = 1.0f / den;
    float ta = inv * na;
    float tb = (oy * adx - ox * ady) * inv;
    if (ta < -1e-7f || ta > 1.0000001f || tb < -1e-7f || tb > 1.0000001f)
        return 0;
    out->x = adx * ta + a->a.x;
    out->y = (a->b.y - a->a.y) * ta + a->a.y;
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4929C0)
Obs_496480* Obs_496480::Init_4929C0()
{
    count = 0;
    cap = 0x10;
    pts = (Pt2_496480*)operator new(0x80);
    vals = (int*)operator new(cap * 4);
    hi.y = 0;
    hi.x = 0;
    lo.y = 0;
    lo.x = 0;
    nBoxes = 0;
    capBoxes = 8;
    boxes = (Box_4954F0*)operator new(0xa0);
    g_66e800++;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x492A30)
void Obs_496480::Dtor_492A30()
{
    if (boxes)
        operator delete(boxes);
    if (pts)
        operator delete(pts);
    if (vals)
        operator delete(vals);
    if (--g_66e800 == 0) {
        if (g_66e804) {
            operator delete(g_66e804);
            g_66e804 = 0;
        }
        g_66e808 = 0;
    }
}
#endif

// 0x492AA0 — reset to the axis box lo..hi: four corner points, no boxes.
MATCH_FUNC(0x492AA0)
char Obs_496480::SetBox_492AA0(Pt2_496480* a, Pt2_496480* b)
{
    count = 0;
    nBoxes = 0;
    lo = *a;
    hi = *b;
    Reserve_4937C0(4);
    pts[0].x = hi.x;
    pts[0].y = hi.y;
    pts[1].x = hi.x;
    pts[1].y = lo.y;
    pts[2].x = lo.x;
    pts[2].y = lo.y;
    pts[3].x = lo.x;
    pts[3].y = hi.y;
    return 1;
}

// 0x492B30 — classify the box plo..phi against the polygon: 3 all four corners
// inside, 2 some, 1 an edge crossing or a polygon point inside the box, 0
// none; in[0..3] = 1 for each corner outside.
MATCH_FUNC(0x492B30)
int Obs_496480::Classify_492B30(Pt2_496480* plo, Pt2_496480* phi, unsigned char* in)
{
    if (in == 0)
        return 0;
    float lx = plo->x;
    float ly = plo->y;
    float hx = phi->x;
    float hy = phi->y;
    if (lx > hi.x)
        return 0;
    if (ly > hi.y)
        return 0;
    if (hx < lo.x)
        return 0;
    if (hy < lo.y)
        return 0;
    int n = 0;
    *(int*)in = 0x01010101;
    if (Contains_4934B0(lx, ly)) {
        n = 1;
        in[0] = 0;
    }
    if (Contains_4934B0(hx, ly)) {
        n++;
        in[1] = 0;
    }
    if (Contains_4934B0(hx, hy)) {
        n++;
        in[2] = 0;
    }
    if (Contains_4934B0(lx, hy)) {
        n++;
        in[3] = 0;
    }
    if (n == 4)
        return 3;
    if (n > 0)
        return 2;
    Pt2_496480 a;
    Pt2_496480 b;
    Pt2_496480 out;
    int e;
    for (int i = 0; i < count; i++) {
        if (pts[i].x >= lx && pts[i].x <= hx && pts[i].y >= ly && pts[i].y <= hy)
            goto hit;
    }
    a.x = lx;
    a.y = ly;
    b.x = hx;
    b.y = ly;
    if (Cross_493580(1, &a, &b, &out, &e)) {
hit:
        return 1;
    }
    a.x = hx;
    a.y = hy;
    if (Cross_493580(1, &a, &b, &out, &e))
        return 1;
    b.x = lx;
    b.y = hy;
    if (Cross_493580(1, &a, &b, &out, &e))
        return 1;
    a.x = lx;
    a.y = ly;
    return Cross_493580(1, &a, &b, &out, &e) != 0;
}

// 0x492DC0 — do two polygons overlap (bounds, vertices inside, edge crossings)?
MATCH_FUNC(0x492DC0)
bool Obs_496480::Overlaps_492DC0(Obs_496480* o)
{
    if (o->lo.x > hi.x || o->lo.y > hi.y || o->hi.x < lo.x || o->hi.y < lo.y)
        return 0;
    int i;
    for (i = 0; i < o->count; i++)
        if (Contains_4934B0(o->pts[i].x, o->pts[i].y))
            return 1;
    for (i = 0; i < count; i++)
        if (o->Contains_4934B0(pts[i].x, pts[i].y))
            return 1;
    for (int j = count - 1, k = 0; k < count - 1; j = k++) {
        Pt2_496480 p;
        int e;
        if (o->Cross_493580(1, &pts[k], &pts[j], &p, &e))
            return 1;
    }
    return 0;
}

// 0x492EC0 — append box b (with f == 1 a box with the same id rejects it).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x492EC0)
char Obs_496480::AddBox_492EC0(Box_4954F0* b, char f)
{
    if (f == 1 && boxes) {
        for (int i = 0; i < nBoxes; i++)
            if (boxes[i].id == b->id)
                return 0;
    }
    if (nBoxes >= capBoxes) {
        capBoxes += 16;
        Box_4954F0* nb = (Box_4954F0*)operator new(capBoxes * sizeof(Box_4954F0));
        if (boxes) {
            memcpy(nb, boxes, nBoxes * sizeof(Box_4954F0));
            operator delete(boxes);
        }
        boxes = nb;
    }
    boxes[nBoxes] = *b;
    nBoxes++;
    return 1;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
// WIP: 130 instructions differ (was 165; permute: swapped count++/bestD init, pre/post ++d, comm swaps sizeof/c and carry/a, swapped bestD/bestA, comm swap bestAng==a2, temp tmp1=360-bestA; kept tmp1 because inlining loses gain). Left: register/scheduling differences.
// WIP: 122 instructions differ (was 130; permute: split reassigned cur loop into cur_s1 for gain; removed neutral tmp2 temp and restored a2 compound op). Left: register/scheduling differences.
// 2026-12-21 wave 4: without the volatile 129: slot pointer `(*pg)[n]` reloads after the stores but keeps the
// global in ebp across the loop (129); struct copy, inline setters, an inline Find() of the dedup loop,
// abs through an inline helper: 129-137. The original never promotes g_66e804 in the dedup loop.
// 2026-12-21 wave 5: `last = n - 1` before the hi updates (statement permutation): 117 -> 113. Int-punned
// appends (`*(int*)&g_66e804[n].x = *(int*)&q->x`, or through int*) instead of the volatile view: 129.
WIP_FUNC(0x492F80)
void Obs_496480::AddPts_492F80(Pt2_496480* p, int n)
{
    int total = count + n;
    if (g_66e808 < total) {
        int c = total + 16;
        if (g_66e804)
            operator delete(g_66e804);
        g_66e804 = (Pt2_496480*)operator new(c * sizeof(Pt2_496480));
        g_66e808 = c;
    }
    memcpy(g_66e804, pts, count * sizeof(Pt2_496480));
    Pt2_496480* end = &p[n - 1];
    n = count;
    for (Pt2_496480* q = p; q <= end; q++) {
        int i;
        for (i = 0; i < count; i++) {
            float dx = q->x - g_66e804[i].x;
            *(int*)&dx &= 0x7fffffff;
            if (dx < 1e-7f) {
                float dy = q->y - g_66e804[i].y;
                *(int*)&dy &= 0x7fffffff;
                if (dy < 1e-7f)
                    break;
            }
        }
        if (i == count) {
            GV_492F80[n].x = q->x;
            GV_492F80[n].y = q->y;
            n++;
        }
    }
    if (n > cap) {
        if (pts)
            operator delete(pts);
        if (vals)
            operator delete(vals);
        int c = n + 16;
        pts = (Pt2_496480*)operator new(sizeof(Pt2_496480) * c);
        vals = (int*)operator new(c * 4);
        cap = c;
    }
    Pt2_496480 start = g_66e804[0];
    int cur = 0;
    int i = 0;
    int cur_s1 = cur;
    for (Pt2_496480* r = g_66e804; r <= &g_66e804[n - 1]; r++, i++) {
        if (r->y >= start.y && (r->y > start.y || r->x > start.x)) {
            start = *r;
            cur_s1 = i;
        }
    }
    cur = cur_s1;
    float carry = 0.0f;
    lo.x = hi.x = g_66e804[cur].x;
    float bestA = 0.0f;
    lo.y = hi.y = g_66e804[cur].y;
    count = 0;
    Pt2_496480* d = pts;
    for (;;) {
        *d = g_66e804[cur];
        lo.x = lo.x < d->x ? lo.x : d->x;
        lo.y = d->y > lo.y ? lo.y : d->y;
        int last = n - 1;
        hi.x = hi.x > d->x ? hi.x : d->x;
        hi.y = d->y < hi.y ? hi.y : d->y;
        float bestD = -1.0f;
        if (cur < last)
            g_66e804[cur] = g_66e804[n - 1];
        if (last == 0)
            return;
        count++;
        float bestAng = -1.0f;
        int best = -1;
        for (int k = 0; k < last; k++) {
            float a = Angle_492F80(g_66e804[k].y - d->y, g_66e804[k].x - d->x);
            float a2 = carry + a;
            if (a2 > 360.0f)
                a2 -= 360.0f;
            if (a2 < bestAng)
                continue;
            if (a2 > bestAng) {
                bestAng = a2;
                float ex = d->x - g_66e804[k].x;
                float ey = d->y - g_66e804[k].y;
                best = k;
                bestD = ey * ey + ex * ex;
                bestA = a;
            } else {
                float ex = d->x - g_66e804[k].x;
                float ey = d->y - g_66e804[k].y;
                float dd = ey * ey + ex * ex;
                if (dd > bestD) {
                    best = k;
                    bestA = a;
                    bestD = dd;
                }
            }
        }
        if (best < 0)
            return;
        if (count > 1) {
            float a2 = Angle_492F80(start.y - d->y, start.x - d->x) + carry;
            if (a2 > 360.0f)
                a2 -= 360.0f;
            if (a2 > bestAng)
                return;
            if (a2 == bestAng) {
                float ex = d->x - start.x;
                float ey = d->y - start.y;
                if (ey * ey + ex * ex > bestD)
                    return;
            }
        }
        float tmp1 = 360.0f - bestA;
        carry = tmp1;
        n = last;
        ++d;
        cur = best;
    }
}
#pragma function(memcpy)
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493460 — merge o into this: its boxes (deduplicated), then its points.
MATCH_FUNC(0x493460)
char Obs_496480::Merge_493460(Obs_496480* o)
{
    for (int i = 0; i < o->nBoxes; i++)
        AddBox_492EC0(&o->boxes[i], 1);
    AddPts_492F80(o->pts, o->count);
    return 1;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x4934B0 — point in polygon (even-odd crossing test).
MATCH_FUNC(0x4934B0)
bool Obs_496480::Contains_4934B0(float x, float y)
{
    bool in = false;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        float xi = pts[i].x;
        float yi = pts[i].y;
        float xj = pts[j].x;
        float yj = pts[j].y;
        if (((yi <= y && y < yj) || (yj <= y && y < yi)) && x < (xj - xi) * (y - yi) / (yj - yi) + xi)
            in = !in;
    }
    return in;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493580 — nearest crossing of segment a..b with the polygon edges: the
// point to *out, the edge to *edge (wrapping count to 0). Without `ends` a hit
// at a itself (within 1e-7) is ignored.
MATCH_FUNC(0x493580)
bool Obs_496480::Cross_493580(char ends, Pt2_496480* a, Pt2_496480* b, Pt2_496480* out, int* edge)
{
    *edge = -1;
    float best = 1e11f;
    S492890Seg s;
    s.a = *a;
    s.b = *b;
    for (int i = 1; i <= count; i++) {
        S492890Seg t;
        t.a = pts[i - 1];
        if (i == count)
            t.b = pts[0];
        else
            t.b = pts[i];
        Pt2_496480 p;
        if (!SegIsect_492890(&s, &t, (S492890Pt*)&p))
            continue;
        if (!ends) {
            float dx = p.x - a->x;
            *(int*)&dx &= 0x7fffffff;
            if (dx < 1e-7f) {
                float dy = p.y - a->y;
                *(int*)&dy &= 0x7fffffff;
                if (dy < 1e-7f)
                    continue;
            }
        }
        float dx = p.x - a->x;
        float dy = p.y - a->y;
        float d = dx * dx + dy * dy;
        if (*edge < 0) {
            best = d;
            *edge = i;
            *out = p;
        } else if (d < best) {
            best = d;
            *edge = i;
            *out = p;
        }
    }
    if (*edge == count)
        *edge = 0;
    return *edge >= 0;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493710 — insert point p with value v at index `at` (0 = append).
MATCH_FUNC(0x493710)
void Obs_496480::Insert_493710(Pt2_496480* p, int at, int v)
{
    Reserve_4937C0(count + 1);
    if (at == 0)
        at = count - 1;
    for (int i = count - 1; i > at; i--) {
        pts[i] = pts[i - 1];
        vals[i] = vals[i - 1];
    }
    pts[at] = *p;
    vals[at] = v;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493780 — set every per-point value to -1.
MATCH_FUNC(0x493780)
void Obs_496480::Reset_493780()
{
    for (int i = 0; i < count; ++i)
        vals[i] = -1;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x4937A0 — per-point value of point a2 (-1 when out of range).
MATCH_FUNC(0x4937A0)
int Obs_496480::Find_4937A0(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return -1;
    else
        return vals[a2];
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x4937C0 — set the point count to n, growing both arrays by 16 if needed.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4937C0)
void Obs_496480::Reserve_4937C0(int n)
{
    count = n;
    if (n > cap) {
        cap += 16;
        Pt2_496480* np = (Pt2_496480*)operator new(cap * sizeof(Pt2_496480));
        int* nv = (int*)operator new(cap * 4);
        if (pts) {
            memcpy(np, pts, count * sizeof(Pt2_496480));
            operator delete(pts);
        }
        pts = np;
        if (vals) {
            memcpy(nv, vals, count * 4);
            operator delete(vals);
        }
        vals = nv;
    }
}
#pragma function(memcpy)
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493860 — ray from p in direction dir (0 -y, 1 +y, 2 -x, 3 +x) to the
// nearest box edge.
MATCH_FUNC(0x493860)
char Obs_496480::Ray_493860(Pt2_496480* p, int dir, int skip, Pt2_496480* out, int* hit, int* side)
{
    switch (dir) {
    case 0:
        return RayDown_493910(p, skip, out, hit, side);
    case 1:
        return RayUp_4939E0(p, skip, out, hit, side);
    case 2:
        return RayLeft_493AB0(p, skip, out, hit, side);
    case 3:
        return RayRight_493B80(p, skip, out, hit, side);
    }
    return 0;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493910 — ray toward -y: nearest box edge below p (box `skip` only when
// strictly past it); the edge to out->y, box/side to *hit/*side.
MATCH_FUNC(0x493910)
char Obs_496480::RayDown_493910(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->x = p->x;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->x < b->x0 || p->x > b->x1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->y > b->y1 : p->y >= b->y1) {
            edge = b->y1;
            s = 0;
        } else if (p->y > b->y0) {
            edge = b->y0;
            s = 2;
        } else
            continue;
        float d = p->y - edge;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->y = edge;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x4939E0 — ray toward +y.
MATCH_FUNC(0x4939E0)
char Obs_496480::RayUp_4939E0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->x = p->x;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->x < b->x0 || p->x > b->x1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->y < b->y0 : p->y <= b->y0) {
            edge = b->y0;
            s = 2;
        } else if (p->y < b->y1) {
            edge = b->y1;
            s = 0;
        } else
            continue;
        float d = edge - p->y;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->y = edge;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493AB0 — ray toward -x.
MATCH_FUNC(0x493AB0)
char Obs_496480::RayLeft_493AB0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->y = p->y;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->y < b->y0 || p->y > b->y1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->x > b->x1 : p->x >= b->x1) {
            edge = b->x1;
            s = 1;
        } else if (p->x > b->x0) {
            edge = b->x0;
            s = 3;
        } else
            continue;
        float d = p->x - edge;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->x = edge;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493B80 — ray toward +x.
MATCH_FUNC(0x493B80)
char Obs_496480::RayRight_493B80(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->y = p->y;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->y < b->y0 || p->y > b->y1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->x < b->x0 : p->x <= b->x0) {
            edge = b->x0;
            s = 3;
        } else if (p->x < b->x1) {
            edge = b->x1;
            s = 1;
        } else
            continue;
        float d = edge - p->x;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->x = edge;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493C50 — ray from p in direction dir (0 -y, 1 +y, 2 -x, 3 +x) to the
// nearest polygon edge.
MATCH_FUNC(0x493C50)
char Obs_496480::PolyRay_493C50(Pt2_496480* p, int dir, Pt2_496480* out, int* edge)
{
    char r = 0;
    switch (dir) {
    case 0:
        r = PolyDown_493CD0(p, out, edge);
        break;
    case 1:
        r = PolyUp_493E60(p, out, edge);
        break;
    case 2:
        r = PolyLeft_493FE0(p, out, edge);
        break;
    case 3:
        r = PolyRight_494150(p, out, edge);
        break;
    }
    return r;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493CD0 — polygon ray toward -y: the nearest edge at or below p within its
// x span (a horizontal edge clamps to p); point to out->y, edge to *edge.
MATCH_FUNC(0x493CD0)
char Obs_496480::PolyDown_493CD0(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    out->x = p->x;
    char found = 0;
    float best = 3.4028235e38f;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x || p->x > x1)
            continue;
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y)
            continue;
        float dx = b->x - a->x;
        float y;
        if ((float)(*(unsigned int*)&dx & 0x7fffffff) < 1e-7f) {
            y = p->y >= y1 ? y1 : p->y;
        } else {
            y = (p->x - a->x) / dx * (b->y - a->y) + a->y;
            if (y > p->y)
                continue;
        }
        float d = p->y - y;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->y = y;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493E60 — polygon ray toward +y.
MATCH_FUNC(0x493E60)
char Obs_496480::PolyUp_493E60(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    out->x = p->x;
    char found = 0;
    float best = 3.4028235e38f;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x || p->x > x1)
            continue;
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y1 < p->y)
            continue;
        float dx = b->x - a->x;
        float y;
        if ((float)(*(unsigned int*)&dx & 0x7fffffff) < 1e-7f) {
            y = p->y > y0 ? p->y : y0;
        } else {
            y = (p->x - a->x) / dx * (b->y - a->y) + a->y;
            if (y < p->y)
                continue;
        }
        float d = y - p->y;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->y = y;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x493FE0 — polygon ray toward -x (note: seeds out->x, not out->y).
MATCH_FUNC(0x493FE0)
char Obs_496480::PolyLeft_493FE0(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    char found = 0;
    float best = 3.4028235e38f;
    out->x = p->x;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y || p->y > y1)
            continue;
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x)
            continue;
        float dy = b->y - a->y;
        float x;
        if ((float)(*(unsigned int*)&dy & 0x7fffffff) < 1e-7f) {
            x = p->x >= x1 ? x1 : p->x;
        } else {
            x = (p->y - a->y) / dy * (b->x - a->x) + a->x;
            if (x > p->x)
                continue;
        }
        float d = p->x - x;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->x = x;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x494150 — polygon ray toward +x.
MATCH_FUNC(0x494150)
char Obs_496480::PolyRight_494150(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    char found = 0;
    float best = 3.4028235e38f;
    out->y = p->y;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y || p->y > y1)
            continue;
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x1 < p->x)
            continue;
        float dy = b->y - a->y;
        float x;
        if ((float)(*(unsigned int*)&dy & 0x7fffffff) < 1e-7f) {
            x = p->x > x0 ? p->x : x0;
        } else {
            x = (p->y - a->y) / dy * (b->x - a->x) + a->x;
            if (x < p->x)
                continue;
        }
        float d = x - p->x;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->x = x;
        }
    }
    return found;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
#pragma function(memcpy)
// 0x4942C0 — is p strictly inside any of the axis boxes?
MATCH_FUNC(0x4942C0)
char Obs_496480::InBox_4942C0(Pt2_496480* p)
{
    for (int i = 0; i < nBoxes; i++) {
        if (p->x > boxes[i].x0 && p->x < boxes[i].x1 && p->y > boxes[i].y0 && p->y < boxes[i].y1)
            return 1;
    }
    return 0;
}
#undef GV_492F80
#pragma intrinsic(memcpy)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x494320)
TObHelper_494320::TObHelper_494320(void* owner)
{
    Init_494400();
    owner_00 = owner;
}
#endif
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x494390)
TObHelper_494390::~TObHelper_494390()
{
    M_494570();
    Init_494400();
}
#endif
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x494400)
void TObHelperData::Init_494400()
{
    f_04 = 0;
    f_08 = 0;
    f_0c = 0;
    f_a4 = 0;
    f_a8 = 0;
    f_ac = 0;
    f_9c = 0;
    f_a0 = 0;
    f_98 = 0;
    f_88 = 0;
    f_8c = 0;
    f_90 = 0;
    f_94 = 0;
    f_b0 = -1;
    f_b4 = -1;
    f_b8 = -1;
    f_bc = -1;
    f_cc = 0;
    f_c8 = 0;
    f_d4 = 0;
    f_d0 = 0;
    f_1c = 0;
    f_24 = 0;
    f_20 = 0;
    f_44 = 0;
    f_4c = 0;
    f_48 = 0;
    SetInt_43A0A0(0x40);
    c0 = new TPtListArrC0[4];
    c4 = new TPtListArrC0[4];
}
#endif
#undef TOBHELPER_FIELDS
#pragma function(memset)

MATCH_FUNC(0x494560)
void __cdecl sub_494560()
{
    sub_4A6E60(-1);
}

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49AFB0 — constructor: filter -2, clear the scratch buffer pointers, reset,
// and open c:\aoeobmanager.txt when LOGOBMANAGER is on the command line.
// 0x494570 — release the obstacle polygons and scratch buffers: free every
// +0x0C obstacle, the pointer array, +0xAC/+0x98, delete[] the two TPtList
// arrays (zeroed inside their guards), free +0x94 and clear the ignore list
// inside its guard, then reset through 0x494680. Matched once the zeroing
// stores moved inside the guards and ~TPtListC0 stayed undefined in the TU.
MATCH_FUNC(0x494570)
void TObHelper::M_494570()
{
    int i = 0;
    while (i < count_08) {
        Obs_496480* p = array_0c[i];
        if (p) {
            p->Dtor_492A30();
            sub_5F90B0(p);
        }
        i++;
    }
    field_04 = 0;
    count_08 = 0;
    if (array_0c)
        sub_5F90B0(array_0c);
    array_0c = 0;
    if (field_ac)
        sub_5F90B0(field_ac);
    if (field_98)
        sub_5F90B0(field_98);
    if (array_c0) {
        delete[] array_c0;
        array_c0 = 0;
    }
    if (array_c4) {
        delete[] array_c4;
        array_c4 = 0;
    }
    if (field_94) {
        sub_5F90B0(field_94);
        field_94 = 0;
        byte_88 = 0;
        field_8c = 0;
        field_90 = 0;
    }
    Clear_494680();
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
// 0x494680 — release both searches' nodes to the pool, then delete every
// pooled node and empty the pool.
MATCH_FUNC(0x494680)
void Path_496480_Sys::Clear_494680()
{
    Prep_494750(0);
    Prep_494750(1);
    for (int i = 0; i < pool.count; i++)
        operator delete(pool.data[i]);
    pool.SetCount(0);
}
#endif

#ifndef MATCHED_NATIVE
// 0x494750 — return search a's nodes to the pool: the open list, then the
// closed array (appended with one inline memcpy = rep movsd), and empty both.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494750)
void Path_496480_Sys::Prep_494750(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = pool.count;
        pool.SetCount(c + 1);
        pool.data[c] = n;
    }
    open[a].lnext = 0;
    int k = closed[a].count;
    if (k) {
        int c = pool.count;
        pool.SetCount(c + k);
        memcpy(&pool.data[c], closed[a].data, k * 4);
        closed[a].SetCount(0);
    }
}
#pragma function(memcpy)
#endif
#pragma intrinsic(memcpy)

#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494970 — move open list a onto closed list a, then clear every closed
// node's obstacle/vertex tags.
MATCH_FUNC(0x494970)
void Path_496480_Sys::Step_494970(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = closed[a].count;
        closed[a].SetCount(c + 1);
        closed[a].data[c] = n;
    }
    open[a].lnext = 0;
    for (int i = 0; i < closed[a].count; i++) {
        closed[a].data[i]->obstacle_1c = -1;
        closed[a].data[i]->vertex_20 = -1;
    }
}
#endif
#pragma intrinsic(memcpy)

#pragma function(memcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(fmod)
MATCH_FUNC(0x494A80)
void Path_496480_Sys::Ignore_494A80(char on, int* ids, int n, int mask)
{
    if (ids == 0)
        on = 0;
    if (n <= 0)
        on = 0;
    ignore_on_88 = on;
    mask ^= 0xff;
    ignore_count_8c = 0;
    if (on) {
        for (int i = 0; i < n; i++)
            AddIgnore_494BF0(ids[i]);
        for (int j = 0; j < n; j++) {
            RGE_Static_Object* u = g_app_6645c4->World()->GetObject_5EA420(ids[j]);
            if (u && u->master_08 && u->master_08->radius_x_34 == 0.5f && u->master_08->radius_y_38 == 0.5f) {
                if ((float)fmod(u->world_x_38, 1.0) == g_61c588 && (float)fmod(u->world_y_3c, 1.0) == g_61c588) {
                    int x = (int)floor(u->world_x_38);
                    int y = (int)floor(u->world_y_3c);
                    if (map->rows[y][x] & mask)
                        AddIgnore_494BF0(((x | 0xfffc0000) << 8) | y);
                }
            }
        }
    }
}
#pragma function(fmod)
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494BF0 — append id to the ignore list (grows by 16).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494BF0)
void Path_496480_Sys::AddIgnore_494BF0(int id)
{
    if (ignore_count_8c == ignore_cap_90) {
        ignore_cap_90 += 16;
        int* nb = (int*)operator new(ignore_cap_90 * 4);
        if (ignore_ids_94) {
            memcpy(nb, ignore_ids_94, ignore_count_8c * 4);
            operator delete(ignore_ids_94);
        }
        ignore_ids_94 = nb;
    }
    ignore_ids_94[ignore_count_8c] = id;
    ignore_count_8c++;
}
#pragma function(memcpy)
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494C80 — grow the obstacle table to at least n (by 16 minimum), zeroed.
#pragma intrinsic(memset, memcpy)
MATCH_FUNC(0x494C80)
void Path_496480_Sys::ReserveObs_494C80(int n)
{
    if (n > capObs) {
        if (n <= capObs + 16)
            n = capObs + 16;
        Obs_496480** nb = (Obs_496480**)operator new(n * 4);
        memset(nb, 0, n * 4);
        if (obs) {
            if (nObs > 0)
                memcpy(nb, obs, nObs * 4);
            operator delete(obs);
        }
        obs = nb;
        capObs = n;
    }
}
#pragma function(memset, memcpy)
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)
#pragma function(memset)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494D00 — size the hit list for n entries (0 frees it).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494D00)
void Path_496480_Sys::Clear_494D00(int n)
{
    if (n == 0) {
        nHits = 0;
        maxHits = 0;
        if (hits)
            operator delete(hits);
        hits = 0;
        return;
    }
    if (n > maxHits) {
        Hit_496480** nb = (Hit_496480**)operator new(n * 4);
        if (hits) {
            if (nHits > 0)
                memcpy(nb, hits, nHits * 4);
            operator delete(hits);
        }
        hits = nb;
        maxHits = n;
    }
}
#pragma function(memcpy)
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494DA0 — set the search bounds (+0xC8..+0xD4) to the map rectangle
// inset by r; returns the map pointer (eax left over).
MATCH_FUNC(0x494DA0)
int Path_496480_Sys::Radius_494DA0(float r)
{
    lo_c8 = r;
    Map_496480* m = map;
    float v = (float)m->w;
    lo_cc = r;
    hi_d0 = v - r;
    float v2 = (float)m->h;
    hi_d4 = v2 - r;
    return (int)m;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494DE0 — is (x,y) inside the search bounds (+0xC8..+0xD4)?
MATCH_FUNC(0x494DE0)
bool Path_496480_Sys::Check_494DE0(float x, float y)
{
    if (x < lo_c8)
        return 0;
    if (x > hi_d0)
        return 0;
    if (y < lo_cc)
        return 0;
    if (y > hi_d4)
        return 0;
    return 1;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x494E40 — build the obstacles inside the search bounds (+0xB0..+0xBC,
// clamped to the map): each row's runs of blocked tiles become one box
// (grown by r) whose tiles are then blocked into that obstacle; every free
// tile still gets its units blocked; then the 2-tile ring around (0x495100).
MATCH_FUNC(0x494E40)
void Path_496480_Sys::Prep_494E40(int mask, float r, int p10, int p11, int p12)
{
    mask ^= 0xff;
    b0 = b0 < 0 ? 0 : b0;
    nObs = 0;
    b4 = b4 < 0 ? 0 : b4;
    int w = g_app_6645c4->World()->map_34->width - 1;
    b8 = w < b8 ? w : b8;
    int h = g_app_6645c4->World()->map_34->height - 1;
    bc = h < bc ? h : bc;
    for (int y = b4; y <= bc; y++) {
        int run = -1;
        int x;
        for (x = b0; x <= b8; x++) {
            int f = map->rows[y][x];
            if ((mask & f) == 0 && ((f & 0x4000) == 0 || (f & 0x3f00) == 0x500)) {
                if (run >= 0) {
                    Pt2_496480 hi;
                    Pt2_496480 lo;
                    lo.x = run - r;
                    lo.y = y - r;
                    hi.x = x + r;
                    hi.y = (y + 1) + r;
                    int k = FindObs_495880(&lo.x, &hi.x);
                    for (int i = run; i < x; i++)
                        Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
                    run = -1;
                }
                Block_4954F0(x, y, b0, b4, b8, bc, r, mask, 0, p10, (int*)p11, p12);
            } else if (run < 0)
                run = x;
        }
        if (run >= 0) {
            Pt2_496480 hi;
            Pt2_496480 lo;
            lo.x = run - r;
            lo.y = y - r;
            hi.x = x + r;
            hi.y = (y + 1) + r;
            int k = FindObs_495880(&lo.x, &hi.x);
            for (int i = run; i < x; i++)
                Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
        }
    }
    Ring_495100(r);
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495100 — block the units on the tiles of the 2-tile ring around the
// search bounds (class-6 tiles only, see 0x4956A0).
MATCH_FUNC(0x495100)
void Path_496480_Sys::Ring_495100(float r)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    RGE_Map* m = g_app_6645c4->World()->map_34;
    if (m->width - 1 < x1)
        x1 = m->width - 1;
    if (m->height - 1 < y1)
        y1 = m->height - 1;
    int x;
    int y;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x < b0; x++)
            BlockIf_4956A0(x, y, r);
        for (x = b8 + 1; x <= x1; x++)
            BlockIf_4956A0(x, y, r);
    }
    for (y = y0; y < b4; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
    for (y = bc + 1; y <= y1; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495260 — grow the search bounds by 2 tiles (clamped to the map) when the
// grown area is at most 100 tiles: block the tiles of the new margin, store
// the new bounds, then block the ring around them (0x495100). The x loop
// variables are separate locals (one per y-loop scope): fixes the stack slots.
MATCH_FUNC(0x495260)
char Path_496480_Sys::Grow_495260(int unused, int mask, float r, int p10, int p11, int p12)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    RGE_Map* m = g_app_6645c4->World()->map_34;
    if (m->width - 1 < x1)
        x1 = m->width - 1;
    if (m->height - 1 < y1)
        y1 = m->height - 1;
    if ((y1 - y0) * (x1 - x0) > 100)
        return 0;
    mask ^= 0xff;
    int y;
    for (y = y0; y <= y1; y++) {
        int x;
        for (x = x0; x < b0; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
        for (x = b8 + 1; x <= x1; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    }
    for (y = y0; y < b4; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    for (y = bc + 1; y <= y1; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    b0 = x0;
    b8 = x1;
    b4 = y0;
    bc = y1;
    Ring_495100(r);
    return 1;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x4954F0 — block tile (x,y) for a unit of half-size r: if the tile's flag
// row matches `mask` and its key isn't already in the +0x94 list, add the
// tile rect (grown by r) to obstacle `*idx` (or the one 0x495880 picks), then
// block the tile's units, plus those of its linked tile when that lies
// outside [x0..x1]x[y0..y1].
MATCH_FUNC(0x4954F0)
void Path_496480_Sys::Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt)
{
    if (map->rows[y][x] & mask) {
        int key = ((x | 0xfffc0000) << 8) | y;
        int i;
        for (i = 0; i < ignore_count_8c; i++)
            if (ignore_ids_94[i] == key)
                break;
        if (i == ignore_count_8c) {
            Box_4954F0 b;
            b.x0 = x - r;
            b.y0 = y - r;
            b.x1 = (x + 1) + r;
            b.y1 = (y + 1) + r;
            b.id = key;
            int k;
            if (idx == 0)
                k = FindObs_495880(&b.x0, &b.x1);
            else
                k = *idx;
            obs[k]->AddBox_492EC0(&b, 1);
        }
    }
    Tile_4954F0* t = &((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[y][x];
    BlockTile_495700(t, r, idx, a9, list, cnt);
    if (t->fb & 0x60) {
        int ox, oy;
        RGE_Game_World* w = g_app_6645c4->world;
        if (w->map_34->Root_47CC40(x, y, &ox, &oy)) {
            if (ox < x0 || ox > x1 || oy < y0 || oy > y1)
                BlockTile_495700(&((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[oy][ox], r, idx, a9, list, cnt);
        }
    }
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x4956A0 — block the units of tile (x,y) when its flag row says class 6
// ((flags & 0x3F00) == 0x600).
MATCH_FUNC(0x4956A0)
void Path_496480_Sys::BlockIf_4956A0(int x, int y, float r)
{
    if ((map->rows[y][x] & 0x3f00) == 0x600)
        BlockTile_495700(&((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[y][x], r, 0, -1, 0, 0);
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495700 — add every solid unit on tile `t` (footprint grown by r) as an
// obstacle box, unless vcall +0x2E0 rejects it or its id is already blocked
// (+0x94 list) and not forced via `list`.
MATCH_FUNC(0x495700)
void Path_496480_Sys::BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt)
{
    if (t->count == 0)
        return;
    for (int n = 0; n < t->count; n++) {
        RGE_Static_Object* u = t->units[n];
        if (u->master_08->height_3c > g_61c584) {
            if (u->Slot_2E0(a9) == 0) {
                int i;
                for (i = 0; i < ignore_count_8c; i++)
                    if (u->id_04 == ignore_ids_94[i])
                        break;
                int j;
                for (j = 0; j < cnt; j++)
                    if (u->id_04 == list[j])
                        break;
                if ((i >= ignore_count_8c && u->Moving_48F7F0() == 0) || j < cnt) {
                    Box_4954F0 b;
                    b.id = u->id_04;
                    float rx = u->master_08->radius_x_34;
                    float ry = u->master_08->radius_y_38;
                    b.x0 = u->world_x_38 - rx - r;
                    b.y0 = u->world_y_3c - ry - r;
                    b.x1 = rx + u->world_x_38 + r;
                    b.y1 = ry + u->world_y_3c + r;
                    int k;
                    if (idx != 0 && u->master_08->radius_x_34 <= g_61c588 && u->master_08->radius_y_38 <= g_61c588)
                        k = *idx;
                    else
                        k = FindObs_495880(&b.x0, &b.x1);
                    obs[k]->AddBox_492EC0(&b, 1);
                }
            }
        }
    }
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495880 — the obstacle for the box lo..hi: the first one it overlaps
// (partly: its outside corners are added; edge-only: all four) grows to
// cover it and then swallows every other obstacle it now overlaps (they are
// parked past nObs for reuse); a box inside one changes nothing; else a new
// obstacle is made from the box. Returns the obstacle index.
// WIP (W5-05, 62 -> 32 diff lines): the r == 0 arm written as the explicit
// latch (`if (++i >= nObs) break; continue;` in a while) fixes the loop
// layout, `goto done` to the shared return fixes the found = i / eax shape,
// and a named `o = NewObs(...)` fixes the NEW call order. Left: the merge
// do-while's exit is `jne top; jmp done` in ours, so dupB copies the 14-byte
// return there; the original has `je done; jmp top` (no copy). Tried
// for(;;)+if-goto, goto-again (both polarities), two returns, the hit block
// after NEW in source (moved up): all identical or worse. W10: an explicit
// `return found;` after the merge loop: worse (33).
// W12: for(;;)/while(1) with `if (j == nObs) break/goto done` and do/while(1)+goto: byte-identical.
WIP_FUNC(0x495880)
int Path_496480_Sys::FindObs_495880(float* plo, float* phi)
{
    Pt2_496480* lo = (Pt2_496480*)plo;
    Pt2_496480* hi = (Pt2_496480*)phi;
    Obs_496480* m = 0;
    int found = -1;
    int i = 0;
    while (i < nObs) {
        unsigned char in[4];
        int r = obs[i]->Classify_492B30(lo, hi, in);
        Pt2_496480 q[4];
        if (r == 1) {
            m = obs[i];
            q[0].x = lo->x;
            q[0].y = lo->y;
            q[1].x = hi->x;
            q[1].y = lo->y;
            q[2].x = hi->x;
            q[2].y = hi->y;
            q[3].x = lo->x;
            q[3].y = hi->y;
            m->AddPts_492F80(q, 4);
        } else if (r == 2) {
            m = obs[i];
            int k = 0;
            for (int c = 0; c < 4; c++) {
                if (in[c]) {
                    switch (c) {
                    case 0:
                        q[k].x = lo->x;
                        q[k].y = lo->y;
                        break;
                    case 1:
                        q[k].x = hi->x;
                        q[k].y = lo->y;
                        break;
                    case 2:
                        q[k].x = hi->x;
                        q[k].y = hi->y;
                        break;
                    case 3:
                        q[k].x = lo->x;
                        q[k].y = hi->y;
                        break;
                    }
                    k++;
                }
            }
            m->AddPts_492F80(q, k);
        } else if (r == 0) {
            if (++i >= nObs)
                break;
            continue;
        }
        found = i;
        if (m) {
            int j;
            do {
                for (j = 0; j < nObs; j++) {
                    Obs_496480* o = obs[j];
                    if (o != m && o && o->Overlaps_492DC0(m)) {
                        m->Merge_493460(o);
                        obs[j] = obs[nObs - 1];
                        obs[nObs - 1] = o;
                        int last = nObs - 1;
                        if (found == last)
                            found = j;
                        nObs = last;
                        j = -1;
                        break;
                    }
                }
            } while (j != nObs);
        }
        goto done;
    }
    {
        Obs_496480* o = NewObs_495A40(&found);
        o->SetBox_492AA0(lo, hi);
    }
done:
    return found;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x495A40)
Obs_496480* Path_496480_Sys::NewObs_495A40(int* idx)
{
    ReserveObs_494C80(nObs + 1);
    *idx = nObs;
    if (obs[*idx] == 0)
        obs[*idx] = new ObsNew_495A40;
    nObs++;
    return obs[*idx];
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495AD0 — add a search node at p (parent, goal give g/h costs). With b set
// it goes into open list `a` (sorted by g+h), else onto closed list `a`.
// A node at the same point (d) or same obstacle vertex (!d) that is already
// at least as cheap rejects it (returns 0); a dearer open one is replaced.
// WIP: one diff left: in the !d closed-list scan the original loads `vert`
// (ebp) before `obs` (ebx); ours loads obs first. b12 tried: while/reverse/
// pointer loops, cached count, nested ifs, operand order, `int v = vert` /
// `int o = obsI` copies -- swapping the compares swaps the registers too.
// Bucket RA-CS (docs/wip_analysis.md): only the hoisting order of the two
// w2: obsI == m->f1c / vert == m->f20 flips, nested if, `int vv = vert`: no change.
// loop-invariant args differs. Scripts/permute.py: no exact form.
// W3-H: the two loads are the split-piece reloads at the closed loop's
// preheader (sched window: data, obsI, vert at equal prio, IL order). ralog
// colours obsI web 1/2 (prio -2) before vert (-8); orig needs vert first
// (equal prio would do: vert's tie 49 > 48). Nested ifs/continue/re-indexed
// m: no change. W10: SymPad scan 0..63 flat. (match.py counts the 4 masked
// `fcomp [g_61d998]` lines as diffs: capstone prints the zero disp as "[0]".)
WIP_FUNC(0x495AD0)
Node_496480* Path_496480_Sys::Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* goal, int obsI, int vert, int c, char d)
{
    float g;
    float h;
    if (parent != 0) {
        float dx = parent->x - p->x;
        float dy = parent->y - p->y;
        g = (float)sqrt(dx * dx + dy * dy) + parent->g_18;
    } else
        g = 0.0f;
    if (goal != 0) {
        float dx = p->x - goal->x;
        float dy = p->y - goal->y;
        h = (float)sqrt(dx * dx + dy * dy);
    } else
        h = 0.0f;

    Node_496480* after = 0;
    Node_496480* n;
    if (d) {
        if (b) {
            float f = h + g;
            for (n = open[a].lnext; n != 0; n = n->lnext) {
                if (Abs_495AD0(p->x - n->x) < g_61d998 && Abs_495AD0(p->y - n->y) < g_61d998) {
                    if (n->g_18 <= g)
                        return 0;
                    Remove_495F80(a, n);
                    break;
                }
                if (after == 0 && n->g_18 + n->h_14 > f)
                    after = n->lprev;
            }
            if (n == 0) {
                int last = closed[a].count - 1;
                if (last >= 0) {
                    Node_496480** e = &closed[a].data[last];
                    for (Node_496480** it = closed[a].data; it != e; it++) {
                        Node_496480* m = *it;
                        if (Abs_495AD0(p->x - m->x) < g_61d998 && Abs_495AD0(p->y - m->y) < g_61d998 && m->g_18 <= g)
                            return 0;
                    }
                }
            }
        }
    } else if (b && obsI >= 0 && vert >= 0) {
        float f = h + g;
        for (n = open[a].lnext; n != 0; n = n->lnext) {
            if (n->obstacle_1c == obsI && n->vertex_20 == vert) {
                if (n->g_18 <= g)
                    return 0;
                Remove_495F80(a, n);
                break;
            }
            if (after == 0 && n->g_18 + n->h_14 > f)
                after = n->lprev;
        }
        if (n == 0) {
            for (int i = 0; i < closed[a].count; i++) {
                Node_496480* m = closed[a].data[i];
                if (m->obstacle_1c == obsI && m->vertex_20 == vert && m->g_18 <= g)
                    return 0;
            }
        }
    }

    Node_496480* node;
    if (pool.count > 0) {
        node = pool.data[pool.count - 1];
        pool.SetCount(pool.count - 1);
    } else
        node = (Node_496480*)operator new(0x28);
    if (node == 0)
        return 0;
    node->h_14 = h;
    node->g_18 = g;
    node->next = parent;
    *(Pt2_496480*)node = *p;
    node->obstacle_1c = obsI;
    node->vertex_20 = vert;
    node->f24 = c;
    node->lnext = 0;
    node->lprev = 0;
    if (b) {
        if (after == 0) {
            float f = node->g_18 + node->h_14;
            after = &open[a];
            while (after->lnext != 0 && after->lnext->g_18 + after->lnext->h_14 < f)
                after = after->lnext;
        }
        node->lnext = after->lnext;
        after->lnext = node;
        node->lprev = after;
        if (node->lnext != 0)
            node->lnext->lprev = node;
        return node;
    }
    int k = closed[a].count;
    closed[a].SetCount(closed[a].count + 1);
    closed[a].data[k] = node;
    return node;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x495F80 — unlink n from the open list and push it on closed list a.
MATCH_FUNC(0x495F80)
void Path_496480_Sys::Remove_495F80(int a, Node_496480* n)
{
    Node_496480* prev = n->lprev;
    prev->lnext = n->lnext;
    if (n->lnext)
        n->lnext->lprev = prev;
    int c = closed[a].count;
    closed[a].SetCount(c + 1);
    closed[a].data[c] = n;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x496040 — nearest crossing of the segment n..g with any obstacle: the hit
// point goes to *out, the obstacle/edge to *obs/*vert. `out` is cached in a
// register, so VC6 reuses its dead argument slot for the `edge` local (that
// is why &edge looked like &pt; the old reconstruction wrote *g, not *out).
MATCH_FUNC(0x496040)
bool Path_496480_Sys::Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* out, int* obs, int* vert)
{
    float best = 3.4028235e38f;
    bool found = 0;
    for (int i = 0; i < nObs; i++) {
        Pt2_496480 p;
        int edge;
        if (!this->obs[i]->Cross_493580(a, (Pt2_496480*)n, g, &p, &edge))
            continue;
        float dx = p.x - n->x;
        float dy = p.y - n->y;
        found = 1;
        float d = dx * dx + dy * dy;
        if (d < best) {
            *out = p;
            *obs = i;
            best = d;
            *vert = edge;
        }
    }
    return found;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x496100 — try a straight path s..g: clear (or only blocked by the target
// `id`) appends s, g. Else, if a single box is in the way, try the two
// detours past its centre (perpendicular, half-size + r, times sqrt 2):
// s..via and via..g both clear appends s, via, g. Returns 1 on success.
MATCH_FUNC(0x496100)
bool Path_496480_Sys::Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12)
{
    map->Line_49BF00(s->x, s->y, g->x, g->y, p7);
    map->Scan_49CF60(s->x, s->y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
    if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
        Vector3 q;
        SetPt3_496100(&q, s->x, 0.0f, s->y);
        path->Append_4A6FF0(&q);
        SetPt3_496100(&q, g->x, 0.0f, g->y);
        path->Append_4A6FF0(&q);
        return 1;
    }
    int which = -1;
    if (nHits == 1)
        which = 0;
    if (nHits == 2 && id == -1) {
        if (hits[0]->id == -1)
            which = 1;
        else if (hits[1]->id == -1)
            which = 0;
    }
    if (which >= 0) {
        Hit_496480* h = hits[which];
        float x0 = h->v[h->idx[0]];
        float x1 = h->v[h->idx[2]];
        Pt2_496480 c;
        c.x = (x1 + x0) * 0.5f;
        c.y = (h->v[h->idx[3]] + h->v[h->idx[1]]) * 0.5f;
        float dx = s->x - g->x;
        float dy = s->y - g->y;
        float inv = 1.0f / (float)sqrt(dy * dy + dx * dx);
        Pt2_496480 t;
        float ny = dx * inv;
        float nx = -(inv * dy);
        float d = ((x1 - x0) * 0.5f + r) * 1.4142135f;
        for (int i = 0; i < 2; i++) {
            if (i == 0) {
                t.x = d * nx + c.x;
                t.y = d * ny + c.y;
            } else {
                t.x = c.x - d * nx;
                t.y = c.y - d * ny;
            }
            if (!Check_494DE0(t.x, t.y))
                continue;
            map->Line_49BF00(s->x, s->y, t.x, t.y, p7);
            map->Scan_49CF60(s->x, s->y, t.x, t.y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits != 0)
                continue;
            map->Line_49BF00(t.x, t.y, g->x, g->y, p7);
            map->Scan_49CF60(t.x, t.y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
                Vector3 q;
                SetPt3_496100(&q, s->x, 0.0f, s->y);
                path->Append_4A6FF0(&q);
                q.x = t.x;
                q.y = 0.0f;
                q.z = t.y;
                path->Append_4A6FF0(&q);
                SetPt3_496100(&q, g->x, 0.0f, g->y);
                path->Append_4A6FF0(&q);
                return 1;
            }
        }
    }
    return 0;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
WIP_FUNC(0x496480)
int Path_496480_Sys::Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                                 Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode)
{
    Map_496480** pp_map = &map;
    int unused;
    if (!keepBounds) {
        b0 = -1;
        b4 = -1;
        b8 = -1;
        bc = -1;
    }
    if (!path)
        return 4;
    Radius_494DA0(radius);
    if (!Check_494DE0(sx, sy))
        return 4;
    if (!Check_494DE0(gx, gy))
        return 4;

    Pt2_496480 start;
    Pt2_496480 goal;
    start.x = sx;
    start.y = sy;
    goal.x = gx;
    goal.y = gy;

    Obj_496480* target;
    float distSq;
    if (targetId >= 0)
        target = ((Obj_496480*)g_game_6645c4->world_41C->GetObject_5EA420(targetId));
    else
        target = 0;
    if (target) {
        float d = target->Dist_52B510(start.x, start.y, 0);
        distSq = d * d;
    } else {
        float dx = start.x - goal.x;
        float dy = start.y - goal.y;
        distSq = dx * dx + dy * dy;
    }
    float r = radius + range;
    if (distSq <= r * r)
        return 0;

    Clear_494D00(0x100);
    if (radius > g_61c584)
        (*pp_map)->Set_49C2F0(1, g_621e08 * radius);
    else
        map->Set_49C2F0(0, 0.0f);
    map->Reset_49BCC0();
    map->Set_49C270(ignore_on_88, ignore_ids_94, ignore_count_8c);

    if (mode == 0 || mode == 1) {
        if (Direct_496100(&start, &goal, p7, targetId, radius, path, p10, p11, p12)) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 1;
        }
        if (mode == 1)
            return 3;
    }

    int iter = 0;
    int expansions = 0;
    if (!keepBounds || b0 == -1) {
        if (start.x < goal.x) {
            b0 = (int)start.x;
            b8 = (int)goal.x;
        } else {
            b0 = (int)goal.x;
            b8 = (int)start.x;
        }
        if (start.y < goal.y) {
            b4 = (int)start.y;
            bc = (int)goal.y;
        } else {
            b4 = (int)goal.y;
            bc = (int)start.y;
        }
        b0 -= 2;
        b8 += 2;
        b4 -= 2;
        bc += 2;
        if (b0 < 0)
            b0 = 0;
        if (b8 >= map->w)
            b8 = map->w - 1;
        if (b4 < 0)
            b4 = 0;
        if (bc >= map->h)
            bc = map->h - 1;
        keepBounds = 0;
    }

    if (!target) {
        map->Scan_49CF60(goal.x, goal.y, 0.0f, 0.0f, 0x20, &nHits, hits, maxHits, p10, p11, p12);
        int n = nHits;
        for (int i = 0; i < n; i++) {
            if (hits[i]->obj) {
                target = hits[i]->obj;
                break;
            }
        }
    }

    float bdx = start.x - goal.x;
    Prep_494750(0);
    float bdy = start.y - goal.y;
    Node_496480* best = 0;
    char flag1a = 0;
    int goalIdx = -1;
    char found = 0;
    char flag19 = 0;
    float bestDist = (float)sqrt(bdx * bdx + bdy * bdy);

    Node_496480* node;

    while (1) { if (iter >= maxIter) break; if (expansions > 1) break;


        Step_494970(0);
        if (!keepBounds && expansions == 0)
            Prep_494E40(p7, radius, p10, p11, p12);
        Node_496480* startNode = Add_495AD0(0, 1, 0, &start, &goal, -1, -1, -1, 0);
        if (!startNode) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 4;
        }
        int startObs = FindObs(&start);
        int goalObs = FindObs(&goal);
        int i;
        flag19 = 0;
        char ok = 1;
        if (startObs >= 0) {
            if (startObs == goalObs) {
                path->count = 0;
                int res = Trace_497620(obs[startObs], &start, &goal, target, radius, range, p7, 0x40, 0, p10,
                                       path, 0, 1, &unused, p11, p12, &ok);
                if (res == 0) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    if (!target || targetId > 0)
                        return 1;
                    return 2;
                }
                if (res == 3 || !ok) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    return 3;
                }
                if (res == 1)
                    flag19 = 1;
            }
            int cnt = 0;
            char ok2;
            Reset_497D40();
            Trace_497620(obs[startObs], &start, 0, 0, radius, range, p7, 0x40, 1, p10, c0, 0, 4, &cnt, p11, p12, &ok2);
            if (cnt < 1) {
                map->Reset_49BCC0();
                map->Set_49C2F0(0, 0.0f);
                return 3;
            }
            Remove_495F80(0, startNode);
            for (int k = 0; k < cnt; k++) {
                int n = c0[k].count;
                if (n >= 2) {
                    Node_496480* nd = startNode;
                    Pt2_496480 tmp;
                    int j;
                    for (j = 1; j < n - 1; j++) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        nd = Add_495AD0(0, 0, nd, &tmp, &goal, startObs, -1, -1, 0);
                        if (!nd)
                            break;
                    }
                    if (nd) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        Add_495AD0(0, 1, nd, &tmp, &goal, startObs, -1, -1, 0);
                    }
                }
            }
        }

        flag1a = 0;
        if (goalObs >= 0) {
            Reset_497D60();
            obs[goalObs]->Reset_493780();
            int arr[4];
            float dist[4];
            int order[4];
            int cnt2 = 0;
            char ok3;
            if (Trace_497620(obs[goalObs], &goal, 0, 0, radius, range, p7, 0x40, 0, p10, c4, arr, 4, &cnt2, p11, p12, &ok3) == 5)
                flag1a = 1;
            for (i = 0; i < cnt2; i++)
                order[i] = i;
            for (i = 0; i < cnt2; i++) {
                int v = arr[i];
                if (v == 0)
                    v = obs[goalObs]->count;
                v--;
                float ex = c4[i].pts[c4[i].count - 1].x - obs[goalObs]->pts[v].x;
                float ey = c4[i].pts[c4[i].count - 1].z - obs[goalObs]->pts[v].y;
                dist[i] = ex * ex + ey * ey;
            }
            for (i = 0; i < cnt2; i++) {
                for (int j = i + 1; j < cnt2; j++) {
                    if (arr[i] > arr[j] || (arr[i] == arr[j] && dist[i] > dist[j])) {
                        int t = arr[i];
                        arr[i] = arr[j];
                        arr[j] = t;
                        float f = dist[i];
                        dist[i] = dist[j];
                        dist[j] = f;
                        int o = order[i];
                        order[i] = order[j];
                        order[j] = o;
                    }
                }
            }
            int off = 0;
            for (i = 0; i < cnt2; i++) {
                int o = order[i];
                Pt2_496480 gp;
                gp.x = c4[o].pts[c4[o].count - 1].x;
                gp.y = c4[o].pts[c4[o].count - 1].z;
                obs[goalObs]->Insert_493710(&gp, off + arr[i], o);
                if (arr[i] != 0)
                    off++;
            }
        }

        while (1) { if (iter >= maxIter) break;


            iter++;
            node = head;
            if (!node)
                goto done;
            Node_496480* n;
            for (n = node; n; n = n->next) {
                if (NX496480(n) < radius || map->w - radius < n->x || n->y < radius || map->h - radius < n->y) {
                    Remove_495F80(0, node);
                    break;
                }
            }
            if (n)
                continue;
            if (radius + b0 > node->x || (b8 + 1) - radius < node->x || b4 + radius > node->y || (bc + 1) - radius < node->y) {
                if (!Expand_495260(2, p7, radius, p10, p11, p12))
                    goto done;
                expansions++;
                break;
            }
            Remove_495F80(0, node);
            if (target) {
                if (target->Dist_52B510(node->x, node->y, 0) - radius <= g_621dd0 + range) {
                    if (target && targetId >= 0)
                        found = 1;
                    goto finish;
                }
            } else {
                float ex = NX496480(node) - goal.x;
                float ey = node->y - goal.y;
                if (ex * ex + ey * ey <= (radius + range) * (radius + range) + g_621dd0) {
                    found = 1;
                    goto finish;
                }
            }
            if (node->h_14 < bestDist) {
                best = node;
                float tmp1 = node->h_14;
                bestDist = tmp1;
            }
            int hitObs = -1;
            Pt2_496480 pt;
            int hitVert;
            char hasSub = node->vertex_20 >= 0;
            if (!Walk_496040(!hasSub, node, &goal, &pt, &hitObs, &hitVert)) {
                map->Line_49BF00(node->x, NY496480(node), goal.x, goal.y, p7);
                if (!map->Clear_49C310(node->x, node->y, goal.x, goal.y, 0x40, p10, p11, p12)) {
                    node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
                if (goalObs >= 0 && goalObs == node->obstacle_1c && hasSub && obs[goalObs]->Find_4937A0(NV496480(node)) >= 0) {
                    goalIdx = obs[goalObs]->Find_4937A0(NV496480(node));
                    if (goalIdx < 0)
                        node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
            }
            if (hitObs < 0)
                continue;
            if (hitObs == node->obstacle_1c && node->vertex_20 >= 0)
                continue;
            {
                Node_496480* nd = Add_495AD0(0, 0, node, &pt, &goal, hitObs, -1, -1, 0);
                if (nd->h_14 < bestDist) {
                    best = nd;
                    float tmp2 = nd->h_14;
                    bestDist = tmp2;
                }
                int cnt = obs[hitObs]->count;
                int half = cnt / 2;
                int a = hitVert - 1;
                if (a < 0)
                    a = cnt - 1;
                int b = hitVert;
                Node_496480* na = nd;
                Node_496480* nb = nd;
                for (int k = half; k > 0; k--) {
                    if (na)
                        na = Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    if (nb)
                        nb = Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                    if (--a < 0)
                        a = cnt - 1;
                    if (++b >= cnt)
                        b = 0;
                }
                if (cnt % 2 == 1) {
                    if (na && (!nb || NG496480(na) < nb->g_18))
                        Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    else if (nb)
                        Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                }
            }
        }
    }
done:
    node = best;
finish:
    int result = 3;
    if (node || flag19) {
        if (found || !flag19 || (node && D2P_496480(&path->pts[path->count - 1], &goal) > D2N_496480(node, &goal))) {
            path->count = 0;
            Build_497C80(path, node, p7, p10, p11, p12);
            if (found) {
                result = 1;
                if (goalIdx < 0)
                    goto cleanup;
                Path_496480* gpath = &c4[goalIdx];
                for (int i = gpath->count - 2; i >= 0; i--)
                    path->Append_4A6FF0(&gpath->pts[i]);
                if (!flag1a)
                    goto cleanup;
                int j = path->count - 1;
                map->Line_49BF00(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, p7);
                map->Scan_49CF60(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, 0x40,
                                 &nHits, hits, maxHits, p10, p11, p12);
                if (!(nHits > 1 || nHits == 1 && hits[0]->id != targetId))
                    goto cleanup;
                path->Truncate_4A7060(j);
            }
        }
        result = 2;
        {
            Vector3* last = &path->pts[path->count - 1];
            float t = last->x - start.x;
            *(int*)&t &= 0x7fffffff;
            if (t < g_61d998) {
                t = last->z - start.y;
                *(int*)&t &= 0x7fffffff;
                if (t < g_61d998) {
                    path->count = 0;
                    result = 3;
                }
            }
            if (D2P_496480(last, &goal) >= (sx - gx) * (sx - gx) + (sy - gy) * (sy - gy)) {
                path->count = 0;
                result = 3;
            }
        }
    }
cleanup:
    map->Reset_49BCC0();
    map->Set_49C2F0(0, 0.0f);
    return result;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x497620)
int Path_496480_Sys::Trace_497620(Obs_496480* o, Pt2_496480* p, Pt2_496480* g, Obj_496480* t, float r, float range, int p7, int flags, int a, int p10, Path_496480* paths, int* arr, int max, int* cnt, int p11, int p12, char* ok)
{
    *cnt = 0;
    *ok = 0;
    if (o == 0 || p == 0 || paths == 0)
        return 6;
    int iter = 0;
    Node_496480* found = 0;
    Prep_494750(1);
    Node_496480* best = 0;
    float bestDist;
    if (g != 0) {
        float dx = p->x - g->x;
        float dy = p->y - g->y;
        bestDist = (float)sqrt(dx * dx + dy * dy);
    } else
        bestDist = 0.0f;
    Node_496480* node = Add_495AD0(1, 1, 0, p, g, -1, -1, -1, 0);
    if (node == 0)
        return 6;
    char inBox = o->InBox_4942C0(p);
    if (inBox) {
        Remove_495F80(1, node);
        char any = 0;
        for (int k = 0; k < 16; k++) {
            Pt2_496480 q;
            q.x = r * g_653270[k].x * 2.0f + p->x;
            q.y = r * g_653270[k].y * 2.0f + p->y;
            if (!o->InBox_4942C0(&q)) {
                Add_495AD0(1, 1, node, &q, g, -1, -1, -1, 0);
                any = 1;
            }
        }
        if (!any)
            return 3;
    }
    while (1) {
        if (iter >= flags)
            break;
        if (*cnt >= max)
            break;
        iter++;
        node = open[1].lnext;
        if (node == 0)
            break;
        Remove_495F80(1, node);
        if (node->x < r || map->w - r < node->x || node->y < r || map->h - r < node->y)
            continue;
        if (b0 + r > node->x)
            break;
        float nx = node->x;
        if (nx > (b8 + 1) - r)
            break;
        if (b4 + r > node->y)
            break;
        float ny = node->y;
        if (ny > (bc + 1) - r)
            break;
        if (t != 0) {
            float dd = t->Dist_52B510(nx, ny, 0) - r;
            if (dd <= g_621dd0 + range) {
                found = node;
                break;
            }
        } else if (g != 0) {
            float dx = node->x - g->x;
            float dy = node->y - g->y;
            float rr = r + range;
            if (dx * dx + dy * dy <= rr * rr + g_621dd0) {
                found = node;
                break;
            }
        }
        if (g != 0) {
            if (node->h_14 < bestDist) {
                best = node;
                bestDist = node->h_14;
            }
            map->Line_49BF00(node->x, node->y, g->x, g->y, p7);
            if (!map->Clear_49C310(node->x, node->y, g->x, g->y, 0x40, p10, p11, p12)) {
                found = Add_495AD0(1, 0, node, g, g, -1, -1, 1, 0);
                break;
            }
        }
        for (int i = 0; i < 4; i++) {
            if (node->f24 == i) continue;
            if (node->f24 == 0 && i == 1) continue;
            if (node->f24 == 1 && i == 0) continue;
            if (node->f24 == 2 && i == 3) continue;
            if (node->f24 == 3 && i == 2) continue;
            if (node->vertex_20 == 0 && i == 0) continue;
            if (node->vertex_20 == 1 && i == 2) continue;
            if (node->vertex_20 == 2 && i == 1) continue;
            if (node->vertex_20 == 3 && i == 3) continue;
            Pt2_496480 out;
            int hit;
            int side;
            if (!o->Ray_493860((Pt2_496480*)node, i, node->obstacle_1c, &out, &hit, &side)) {
                *ok = 1;
                if (!o->PolyRay_493C50((Pt2_496480*)node, i, &out, &side))
                    continue;
                if (g != 0) {
                    Add_495AD0(1, 1, node, &out, g, -1, side, i, 1);
                    continue;
                }
                if (*cnt >= max)
                    continue;
                if ((char)a) {
                    out.x += g_621de8[i].x * 0.001f;
                    out.y += g_621de8[i].y * 0.001f;
                }
                node = Add_495AD0(1, 0, node, &out, 0, -1, -1, -1, 0);
                int n = *cnt;
                int j;
                for (j = 0; j < n; j++) {
                    Vector3* last = &paths[j].pts[paths[j].count - 1];
                    if (Abs_495AD0(node->x - last->x) < 0.01f && Abs_495AD0(node->y - last->z) < 0.01f) {
                        if (paths[j].cost < node->g_18)
                            goto next;
                        break;
                    }
                }
                if (j == n)
                    *cnt = n + 1;
                else
                    paths[j].count = 0;
                Build_497C80(&paths[j], node, p7, p10, p11, p12);
                SetCost_497620(&paths[j], node->g_18);
                if (arr != 0)
                    arr[j] = side;
            } else {
                Add_495AD0(1, 1, node, &out, g, hit, side, i, 1);
                continue;
            }
        next:;
        }
    }
    if (g != 0) {
        if (found != 0)
            best = found;
        if (best != 0) {
            Build_497C80(paths, best, p7, p10, p11, p12);
            return found == 0;
        }
    } else if (*cnt > 0)
        return (inBox != 0) + 4;
    return 2;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x497C80 — smooth the node chain (drop a middle node whenever the line past
// it is clear) and append the remaining points to the path.
MATCH_FUNC(0x497C80)
void Path_496480_Sys::Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12)
{
    Node_496480* m = n;
    while (m) {
        if (m->next == 0 || m->next->next == 0)
            break;
        map->Line_49BF00(m->x, m->y, m->next->next->x, m->next->next->y, p7);
        if (!map->Clear_49C310(m->x, m->y, m->next->next->x, m->next->next->y, 0x40, p10, p11, p12))
            m->next = m->next->next;
        else
            m = m->next;
    }
    for (m = n; m; m = m->next) {
        Vector3 q;
        SetPt3_497C80(&q, m->x, 0.0f, m->y);   // path points are (x, 0, y)
        path->Append_4A6F50(&q);
    }
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x497D40 — clear the four path slots' +0x0C count word (stride 0x34).
MATCH_FUNC(0x497D40)
void Path_496480_Sys::Reset_497D40()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c0 + off + 0xc) = 0;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

#pragma function(fmod)
#pragma function(memcpy)
#ifndef MATCHED_NATIVE
// 0x497D60 — the same clear over the c4 path slots.
MATCH_FUNC(0x497D60)
void Path_496480_Sys::Reset_497D60()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c4 + off + 0xc) = 0;
}
#endif
#pragma intrinsic(fmod)
#pragma intrinsic(memcpy)

MATCH_FUNC(0x497D80)
S497D80* S497D80::Reset_497D80()
{
    p_00 = 0;
    f_04 = 0;
    f_08 = 0;
    return this;
}

MATCH_FUNC(0x497D90)
void S497D80::M_497D90()
{
    if (p_00)
        sub_5F90B0v(p_00);
}
