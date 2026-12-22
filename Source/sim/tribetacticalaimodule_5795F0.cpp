// tribetacticalaimodule_5795F0.cpp: TU237 of the original link order (0x5795F0-0x580B60), low confidence; name: inferred: 55 of 63 functions are TribeTacticalAIModule; TU236 holds more of the class.
// Classes: nv:0x57E250 nv:0x580060 nv:0x580920
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_580060.cpp, Source/sim/C_cluster_580920.cpp, Source/sim/C_vt629C5C.cpp, Source/sim/C_vt62B5A0.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x580B20, 0x580B30.

// ---- from Source/sim/C_vt629C5C.cpp
// TribeTacticalAIModule — tactical AI module (vtable 0x629C5C). Methods in address order;
// the unit-group class itself lives in sim/C_vt629C38.cpp.
#include "Function.hpp"
#include "matched_mem.h"
#include <math.h>
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"

extern unsigned int g_629bb8[32];   // 0x629BB8 single-bit masks
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

extern void __cdecl sub_5F90B0(void* p);
// 0x571760 — default constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): empty id lists, the group ring and +0xF30 node
// sentinels, zeroed state, -1 strategic numbers and records. One-function
// ctor view with the 0x571B70 layout.
// WIP (full size): the original's unwind map has 18 states (base, 11 lists,
// group, +C98..+CC8, +1054): a dead call in the list ctor reproduces them and
// their scheduler-window markers (W5-11: 31 -> 19 diff lines; ea0..ea8 now in
// place). Left: `or ecx,-1; lea edx,[ebx+0xF30]` one store before +0xD08
// (orig after), the strcpy setup before the node's +0x00 store (orig after
// +0x118), and at the end ours pops edi early and puts +0x1058/+0x1068 before
// the +0x104C/+0x1050 edx stores (sched: edx stores lack the ebp->pop edge).
#ifndef MATCHED_NATIVE
#include <string.h>
extern char g_659c64[];
#endif

// 0x571B70 — load constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): builds the id lists, the group ring sentinel
// (+0xA1C) and the +0xF30 node sentinel, then reads the saved state from fd,
// gated on the data file version g_6611fc. One-function ctor view (match.py
// needs the address in the class name); offsets as in TribeTacticalAIModule.
// WIP (39 bytes, all in the member-init prologue): the original hoists
// `or ecx,-1; lea edx,[ebx+0xF30]` right after the +0xD08 store (ours after
// +0xD30 / +0xD34), and schedules the inline strcpy setup (`mov edi,0x659C64;
// xor eax,eax`) after the node's +0x118 store (ours before its +0x00 store).
// Tried: node ctor statement orders (15), SetName helper, structs with inline
// ctors over +0xD08/+0xD30/+0xEA0/+0xEAC/+0xD30..+0xF2C (only +0xF20 helped).
// (close2) alias log (c2.py raw alog): +0xD08..+0xD34 sit at the boundary of
// this's 31 tracked locations (bit 31 = chained). Taking one later this-store
// off the list (a pointer local for +0x1090) fixes +0xD30, two (+0x1090 and
// +0x1094) fix +0xD0C but move `or ecx,-1` above +0xD08 (pos_1078 through an
// inline Zero() takes three off). The original seems to want +0xD08 chained
// and +0xD0C not, which no count gives here; the node strcpy setup is unchanged.
#ifndef MATCHED_NATIVE
#include <string.h>
extern float g_6611fc;
void __cdecl sub_4BE980(int fd, void* buf, int n);
#endif

// 0x573360 — destructor of the tactical AI module: disband every group
// (0x57FD30), free the +0xF30 nodes (0x582100); the member lists free
// themselves (inline dtor; past the inline budget VC6 calls the out-of-line
// copy 0x40B4C0), the group sentinel via 0x56FAF0, the base via 0x411A30.
// One-function dtor view (match.py needs the address in the class name).

// 0x573CC0 — every 10 s: drop dead entries from +0x1054 and flag +0x1074
// when one is near a 0x6D target; then update every group.
// The world getter is an inline call (fixes the GetObject_5EA420 load order).
static inline RGE_Game_World* W573CC0() { return g_game_6645c4->world_41C; }

// 0x574CA0 — per-tick AI state machine (step +0xD0C, 20 states) run under a
// time slice; same object as S576120 below (0x576120 is state 2). Caller
// 0x573C78 (vt 0x629C5C class). Inline vector At(k - 1) with k = i + 1
// reproduces the original i/i+1 induction pair; the ternary grow shape and
// At returning by value are what make the global register split match.
// WIP: 1983/1983 bytes, one SIB byte off: inline At's data[i] read gives
// [edx+ecx] where the original has [ecx+edx] (0x574F98, case 11 loop).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

#include "app/C_vt61D5A8.hpp"   // folded: S574CA0Game, T410BA0
#include "ui/C_vt621200.hpp"   // folded: T575660Type, S574CA0Type

// 0x573F60 — save the module state to fd (mirror of the 0x571B70 load ctor).
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

static inline void SetGroupTile(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}

static inline void SetGroupDest(T629C5CGroup* g, int obj, int b, float x, float y, float z)
{
    g->f_fc = obj;
    g->f100 = b;
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}

// 0x576120 — owner unknown (called only from 0x574CA0; same object as the
// TribeTacticalAIModule getters: +0xF8/+0x108 int arrays, +0xA14/+0xA18, +0xEA0 cursor).
// Catalog size 1579 is short: the body runs to 0x5767E1 (1729 bytes).
// WIP (fd: grow ternary + k=i+1/At(k-1) fixed the Contains ebp/edx swap). Remaining:
// (1) at +0x16C the original pushes ebx (id) for Add_580A20 after mov ecx,edi,
// ours pushes ecx (oid) before it; (2) at +0x390 the original builds k=i+1 in
// eax, spills it to [esp+0x10] and reloads ecx from there after result++; ours
// keeps it in ecx (4 bytes shorter, so everything after shifts).
void* __cdecl S576120_new_5F8F60(int);
void __cdecl S576120_delete_5F90B0(void*);

#include "sim/C_cluster_55FA40.hpp"   // C_cluster_55FA40::Find_568DA0 (the +0x1658 object)

// 0x577200 — task 0x0D: load the members into the paired transport's first
// unit (0x57DAC0, splitting the group when it is full); once all are aboard
// send the transport to a landing site near the target (0x565E30) and start
// task 0x0F (group task 0x0E, transport task 0x0A).
// g->f_fc is read into a local (`int fc`) before the Land_565E30 args; fail block via goto.
static inline void Abort_577200(T629C5CGroup* g)
{
    g->f_fc = -1;
    g->f100 = -1;
    g->f138 = 0;
    g->sub_f8 = 1;
    g->f44 = 0;
}

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt
// local view kept: slots +0x1BC/+0x1C0 (RGE_Action_Object::Path_48D820/48D790) are declared with int
// parameters; these calls pass a float range / a by-value tile point.
class T57C830Path {
public:
#define S57C830(n) virtual void s##n();
#define S57C830x8(n) S57C830(n##0) S57C830(n##1) S57C830(n##2) S57C830(n##3) S57C830(n##4) \
    S57C830(n##5) S57C830(n##6) S57C830(n##7)
    S57C830x8(0) S57C830x8(1) S57C830x8(2) S57C830x8(3) S57C830x8(4) S57C830x8(5) S57C830x8(6)
    S57C830x8(7) S57C830x8(8) S57C830x8(9) S57C830x8(a) S57C830x8(b) S57C830x8(c)
    S57C830(d0) S57C830(d1) S57C830(d2) S57C830(d3) S57C830(d4) S57C830(d5) S57C830(d6)
#undef S57C830x8
#undef S57C830
    virtual int Path_1BC(int id, float r, int a, int b, int c, int d);              // +0x1BC
    virtual int Path_1C0(Point3i p, float r, int a, int b, int c, int d, int e);   // +0x1C0
};
int __cdecl sub_4A7CC0(RGE_Action_Object* a, RGE_Action_Object* b, Vector3 pa, Vector3 pb, float range,
                       int c, int d, int e, int f, int g, int h);
#endif
static inline void SetGroupTarget_5774F0(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}

static inline int Targets_5774F0(T629C5CUnit* o, int id)
{
    return o->Get_52BDA0()->Target_412C00() == id;
}

#ifndef MATCHED_NATIVE
// Local views for 0x577890: the target's unit type (+0x08) and RGE_Action_Object slot +0xFC
// (declared void M_407B50 in the owner header; here it returns the stance byte).
struct T577890Type { char pad_00[4]; unsigned char class_4; char pad_05[0x6d - 5]; char f6d; };
class T577890Slot {
public:
#define S577890(n) virtual void s##n();
#define S577890x8(n) S577890(n##0) S577890(n##1) S577890(n##2) S577890(n##3) S577890(n##4) \
    S577890(n##5) S577890(n##6) S577890(n##7)
    S577890x8(0) S577890x8(1) S577890x8(2) S577890x8(3) S577890x8(4) S577890x8(5) S577890x8(6)
    S577890(70) S577890(71) S577890(72) S577890(73) S577890(74) S577890(75) S577890(76)
#undef S577890x8
#undef S577890
    virtual char Stance_FC(int owner);                                              // +0xFC
};
// The diplomacy test as an inline call (direct: eax/ecx rotation for player/info differs).
static inline int Ally577890(C_vt629C5C_Owner* p, RGE_Action_Object* o)
{
    return p->info_f0->Rel_1c(o->owner_0c->player_id);
}
static inline float Hp577890(RGE_Action_Object* o) { return o->hp_30; }
static inline T577890Type* Type577890(RGE_Action_Object* o) { return (T577890Type*)o->master_08; }
#endif

// Local view of a Get_410F20 result for the class tests of 0x577A90/0x577B30.
#include "types/game/M401930.h"
#include "sim/C_vt627094.hpp"   // folded: T406830, T52AF30Sub, T5409A0Obj, Tg403250, A405710, T52AF50Self, T577A90Obj, T57CCA0Obj
static inline RGE_Game_World* W577A90() { return g_game_6645c4->world_41C; }
static inline RGE_Action_Object* Obj577A90(int id) { return W577A90()->GetObject_5EA420(id); }

// 0x577A90 — task 0x13: a member of class 0x2B moves the group to task
// 0x14; otherwise disband once the +0xFC target is gone or has no +0x20.
static inline int Has2B_577B30(TribeTacticalAIModule* ai, T629C5CGroup* g)
{
    for (int i = 0; i < g->count_f0; i++) {
        RGE_Static_Object* o = ai->player_f4->Get_410F20(g->units_50[i]);
        if (o && o->master_08->cls_16 == 0x2b)
            return 1;
    }
    return 0;
}

// Local views for the candidate scans (0x577D20/0x577E20).
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T577D20Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    int Owner_52BDA0();
};

#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
// The tile is taken from three by-value copies of the centre (x, then z, then y: sic).
static inline void Set577F10(C_vt629C38_Flags* f, int bit) { f->bits |= g_629bb8[bit]; }
static inline Vector3 Centre_577F10(T629C5CGroup* g) { return *(Vector3*)&g->f194; }

static inline void Wait5782D0(T629C5CGroup* g, unsigned int t) { g->sub_f8 = 1; g->time_130 = t; }
static inline void WaitB5782D0(T629C5CGroup* g, unsigned int t) { g->time_130 = t; g->sub_f8 = 1; }

// 0x578600 — point an idle 0x6D/0x6A group at the nearest recorded enemy
// (0x563200) its first unit can reach (0x4A7CC0) and start task 9.
int __cdecl sub_4A7CC0(RGE_Action_Object* a, RGE_Action_Object* b, Vector3 pa, Vector3 pb, float range,
                       int c, int d, int e, int f, int g, int h);

// 0x5787C0 — group task driver. Pass 1: idle (task 0/1) attack groups that
// are full, gathered (0x571540) and flagged start their attack task (0x69 ->
// 8, 0x6A -> 9, 0x68 -> 1); the others regroup (task 7). Pass 2: busy groups
// that have no target yet pick one (0x69: up to 5 candidates from 0x55EB60
// the leader can reach; 0x6A: nearest recorded enemy site it can path to);
// task 6 groups re-check their target; tasks 8/9 drop a lost or captured
// (0x581510) target and 9 re-aims at a closer site.
// WIP: full size, all blocks and calls in place (norm diff ~240 of 600 lines,
// mostly register/slot choice). Open: (1) pass 1 lays the 0x69/0x6A/0x68
// state block before the regroup (task 7) call, the original after it (no
// if/else/goto/inline-helper spelling changed it); (2) the original keeps
// 9 in ebp for pass 1 and per-block zero registers in pass 2 (found = ebp,
// xor ebx/ebp before the NthUnit(0) pushes) where ours registers 1 (ebx) and
// -1 (ebp) for the whole pass; (3) after `g->sub_f8 = 6` the original
// reloads sub_f8 for the 0x570BF0 call (ours pushes 6; a volatile read
// reproduces it, so something in the original defeats store forwarding);
// (4) frame 0x68 vs 0x70 (two dword slots missing).
extern unsigned int g_629cf8;   // 0x629CF8 group-ready flag mask
// logic-check 2026-12-16: imms 1/0 = codegen: frame size (0x70 vs ours 0x68)
// 2026-12-21 wave 3 (158 -> 122): the Pick_55EB60 a/b out-params are floats (header said int*).
// 2026-12-21 wave 3 (122 -> 98): (3) fixed: `g->sub_f8 = 6` through an inline setter; C2 then reloads sub_f8
// for the 0x570BF0 call like the original (the store and the load no longer share a base expression).
// Pass-1 tail shapes (continue/if-ok/switch) unchanged at 98.
// 2026-12-21 wave 6 (98 -> 96): the task-8 target id named before the Get_410F20 call (argloc sweep).
static inline void SetSub_5787C0(T629C5CGroup* h, int v) { h->sub_f8 = v; }
static inline int AcG5787C0_10(TacticalAIGroup* p) { return p->f_fc; }
static inline C_vt629C5C_Owner* AcG5787C0_31(TribeTacticalAIModule* p) { return p->player_f4; }

// Local views for 0x57B7B0.
class T57B7B0Action { public: int Id_412BD0(); };
class T57B7B0Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    char pad_0c[0x40 - 0x0c];
    float z_40;                   // +0x40
    float f44;                    // +0x44
    T57B7B0Action* Owner_52BDA0();
    float Dist_52B510(float x, float y, float z);
};

static inline int ContainsRef(T629C5CList& l, const int& v)
{
    for (int k = 0; k < l.count && k < l.cap; k++)
        if (l.data[k] == v)
            return 1;
    return 0;
}

// 0x579070 — prune the unit lists: idle +0xF8 units (speed 0, hp > 0, not
// busy, state <= 2) not yet in +0xCC8 get a site through 0x566C80 (notify
// slot +0x40 and remember them in +0xCC8) or order 0x64; those whose
// action 0x2BC lost its target get order 0x64 too. Dead or action-less
// units leave +0xF8/+0x118/+0x138 (0x575C20). Groups 0x68 in task 10 reset
// when their partner group is gone, else promote the partner from 0xE to
// 0xD once its leader holds units.
#include "sim/C_vt627094.hpp"   // folded: T579070F, T579070U
#include "ui/T49AD80List.hpp"

// 0x579600 — take a unit off its task: forget it and order it idle (0x64).
extern "C" void __cdecl sub_411630(void* self, const char* fmt, ...);
typedef void (__cdecl *FnLog579600)(void* self, const char* fmt, int id);

// 0x579640 — 239-entry bounded dword table.
#include "sim/S579640.hpp"

// 0x579AF0 — notification handler: site flags (0x6C..0x6E, 0x72/0x73), dropsite
// recheck (0x68), retarget a building's attacker (0x88) and the big "unit id was
// attacked by other" case 0x201: remember the victim, update diplomacy toward
// the attacker's player, send the nearest defence group or, failing that, every
// candidate in +0xCB8 that can reach the attacker (time-boxed by world +0x24).
// Notes: the accessors are macros (inline helpers exhaust VC6's inline budget here
// and the list AddUnique/Grow stop inlining); case 0x88 written before 0x201 in
// source (body order puts it after) fixes its register rotation.
#ifndef MATCHED_NATIVE
// local view kept: unit-AI (+0x6C) vtable slots +0x4C/+0xC0 are not modelled in a header.
class T579AF0Act {
public:
#define S579AF0(n) virtual void s##n();
    S579AF0(00) S579AF0(01) S579AF0(02) S579AF0(03) S579AF0(04) S579AF0(05) S579AF0(06)
    S579AF0(07) S579AF0(08) S579AF0(09) S579AF0(0a) S579AF0(0b) S579AF0(0c) S579AF0(0d)
    S579AF0(0e) S579AF0(0f) S579AF0(10) S579AF0(11) S579AF0(12)
    virtual int Can_4C(RGE_Action_Object* t);                                   // +0x4C
    S579AF0(14) S579AF0(15) S579AF0(16) S579AF0(17) S579AF0(18) S579AF0(19) S579AF0(1a)
    S579AF0(1b) S579AF0(1c) S579AF0(1d) S579AF0(1e) S579AF0(1f) S579AF0(20) S579AF0(21)
    S579AF0(22) S579AF0(23) S579AF0(24) S579AF0(25) S579AF0(26) S579AF0(27) S579AF0(28)
    S579AF0(29) S579AF0(2a) S579AF0(2b) S579AF0(2c) S579AF0(2d) S579AF0(2e) S579AF0(2f)
#undef S579AF0
    virtual int M_C0(int id, int a);                                     // +0xC0
};
#define Own579AF0(o) ((C_vt629C5C_World*)(o)->owner_int_0c)
#define Type579AF0(o) ((RGE_Master_Static_Object*)(o)->master_08)
#define Act579AF0(o) (((T629C5CUnit*)(o))->Get_52BDA0())
#endif
#undef Own579AF0
#undef Type579AF0
#undef Act579AF0

// 0x57BA60 — is unit id's current action of the given kind?
struct T57BA60Retask { char pad_00[0x8c]; C_vt629C5C_Clock* objects_8c; };

// Same object as S576120 / S574CA0 (Update_576120 calls Step_57BAC0 and
// Try_57C0D0 on its this). Kept as its own struct so the shared S576120 layout is
// not disturbed. ents[] at +0x564 is a table of (unit id, slot 0..3, ...);
// counts/want at +0xCE8/+0xCF8 are per-slot current and target totals.
struct S57BAC0Ord {
    int Kind_5BF820();
    int Val_412C00();
    int Order_412BD0();
    int Get_5BFA50();
};
#define S57BAC0_V4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
struct S57BAC0Obj {
    S57BAC0_V4(0) S57BAC0_V4(1) S57BAC0_V4(2) S57BAC0_V4(3) S57BAC0_V4(4) S57BAC0_V4(5) S57BAC0_V4(6)
    S57BAC0_V4(7) S57BAC0_V4(8) S57BAC0_V4(9) S57BAC0_V4(10) S57BAC0_V4(11) S57BAC0_V4(12)
    virtual void V13a(); virtual void V13b();
    virtual S57BAC0Obj* Target_d8();
    int f4;                 // +4
    RGE_Master_Static_Object* type_8;    // +8
    char pad_0c[0x44 - 0xc];
    float f44;              // +44
    S57BAC0Ord* Order_52BDA0();
    unsigned char Side_52BEA0();
};
#undef S57BAC0_V4
struct S57BAC0Game { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct S57BAC0Player { char pad_00[0xf0]; S57BAC0Game* game_f0; S57BAC0Obj* Get_410F20(int id); };
struct S57BAC0Pt { int x; int y; };
struct S57BAC0Node {
    char pad_00[0x38];
    S57BAC0Node* next;      // +38
    char pad_3c[4];
    int f40;                // +40
    char pad_44[4];
    int type_48;            // +48
    char pad_4c[0xf8 - 0x4c];
    int owner_f8;           // +F8
    char pad_fc[0x114 - 0xfc];
    float x_114;            // +114
    float y_118;            // +118
    char pad_11c[0x128 - 0x11c];
    int f128;               // +128
    int Id_570AA0(int a);
};
struct S57BAC0Ent { int id; int slot; int f8; int fc; int val; int f14; };
struct S57BAC0Arr {
    int* data; int count; int limit; int cap;
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
};
struct S57BAC0Quad {
    int v[4];
    void Clear() { for (int k = 0; k < 4; k++) v[k] = 0; }
    int Sum() { int s = 0; for (int i = 0; i < 4; i++) s += v[i]; return s; }
};

class S57BAC0 {
public:
    char pad_00[0xf4];
    S57BAC0Player* player_f4;     // +F4
    char pad_f8[0x37c - 0xf8];
    int b37c, b380, b384, b388;   // +37C
    char pad_38c[0x418 - 0x38c];
    int a418, a41c, a420, a424;   // +418
    char pad_428[0x564 - 0x428];
    S57BAC0Ent ents[(0xa14 - 0x564) / 0x18]; // +564
    int a14;                      // +A14
    int a18;                      // +A18
    S57BAC0Node head;             // +A1C
    char pad_b48[0xcc8 - 0xb48];
    S57BAC0Arr known;             // +CC8
    int order[4];                 // +CD8
    S57BAC0Quad counts;                // +CE8
    S57BAC0Quad want;             // +CF8
    char pad_d08[0xec8 - 0xd08];
    int ec8;                      // +EC8
    void Step_57BAC0();
    int Try_57C0D0(int id, unsigned long t0);
    int Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried);
    S57BAC0Node* Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side);
    char Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0);
};

// 0x57BF70 — re-send an idle, damaged unit not yet in +0xCC8 (0x57D2A0);
// 1 when it is already busy gathering/building/repairing.
static inline int Busy_57BF70(T629C5CUnit* o)
{
    if (o->Get_52BDA0()->Id_5BF820() == 0x258 || o->Get_52BDA0()->Id_5BF820() == 0x265
        || o->Get_52BDA0()->Id_5BF820() == 0x25a || o->Get_52BDA0()->Id_5BF820() == 0x26a
        || o->Get_52BDA0()->Id_5BF820() == 0x25d)
        return 1;
    return 0;
}

// 0x57C4D0 — place the next build-list node: take one (0x54FED0) if none is
// given, find its spot (0x550C70), pick a builder (nearest when id = -1)
// and, if it can path there (0x4A8010), mark the node started, make the
// builder busy (+0xCC8) and hand the order to the retasker (vtable +0x158).
class T57C4D0Retask {
public:
#define S57C4D0(n) virtual void s##n();
    S57C4D0(00) S57C4D0(01) S57C4D0(02) S57C4D0(03) S57C4D0(04) S57C4D0(05) S57C4D0(06) S57C4D0(07)
    S57C4D0(08) S57C4D0(09) S57C4D0(0a) S57C4D0(0b) S57C4D0(0c) S57C4D0(0d) S57C4D0(0e) S57C4D0(0f)
    S57C4D0(10) S57C4D0(11) S57C4D0(12) S57C4D0(13) S57C4D0(14) S57C4D0(15) S57C4D0(16) S57C4D0(17)
    S57C4D0(18) S57C4D0(19) S57C4D0(1a) S57C4D0(1b) S57C4D0(1c) S57C4D0(1d) S57C4D0(1e) S57C4D0(1f)
    S57C4D0(20) S57C4D0(21) S57C4D0(22) S57C4D0(23) S57C4D0(24) S57C4D0(25) S57C4D0(26) S57C4D0(27)
    S57C4D0(28) S57C4D0(29) S57C4D0(2a) S57C4D0(2b) S57C4D0(2c) S57C4D0(2d) S57C4D0(2e) S57C4D0(2f)
    S57C4D0(30) S57C4D0(31) S57C4D0(32) S57C4D0(33) S57C4D0(34) S57C4D0(35) S57C4D0(36) S57C4D0(37)
    S57C4D0(38) S57C4D0(39) S57C4D0(3a) S57C4D0(3b) S57C4D0(3c) S57C4D0(3d) S57C4D0(3e) S57C4D0(3f)
    S57C4D0(40) S57C4D0(41) S57C4D0(42) S57C4D0(43) S57C4D0(44) S57C4D0(45) S57C4D0(46) S57C4D0(47)
    S57C4D0(48) S57C4D0(49) S57C4D0(4a) S57C4D0(4b) S57C4D0(4c) S57C4D0(4d) S57C4D0(4e) S57C4D0(4f)
    S57C4D0(50) S57C4D0(51) S57C4D0(52) S57C4D0(53) S57C4D0(54) S57C4D0(55)
    virtual void Build_158(int id, int type, float x, float y, int node);   // +0x158
    S57C4D0(57) S57C4D0(58) S57C4D0(59) S57C4D0(5a) S57C4D0(5b) S57C4D0(5c) S57C4D0(5d)
    S57C4D0(5e) S57C4D0(5f) S57C4D0(60) S57C4D0(61)
#undef S57C4D0
    virtual void Assign_188(int id, int b, int c, float x, float y);       // +0x188
};
int __cdecl sub_4A8010(RGE_Action_Object* o, float x, float y, float tx, float ty, float range,
                       int a, int b, int c, char flag);
extern "C" double __cdecl sub_5FF348(double v);   // floor

#ifndef MATCHED_NATIVE
// Local views for 0x57CCA0: the chosen resource object and the retasker's +0x188 slot.
class T57CCA0Retask {
public:
#define S57CCA0(n) virtual void s##n();
#define S57CCA0x8(n) S57CCA0(n##0) S57CCA0(n##1) S57CCA0(n##2) S57CCA0(n##3) S57CCA0(n##4) \
    S57CCA0(n##5) S57CCA0(n##6) S57CCA0(n##7)
    S57CCA0x8(0) S57CCA0x8(1) S57CCA0x8(2) S57CCA0x8(3) S57CCA0x8(4) S57CCA0x8(5)
    S57CCA0x8(6) S57CCA0x8(7) S57CCA0x8(8) S57CCA0x8(9) S57CCA0x8(a) S57CCA0x8(b)
    S57CCA0(c0) S57CCA0(c1)
#undef S57CCA0x8
#undef S57CCA0
    virtual void Gather_188(int id, int target, int owner, float a, float b);          // +0x188
};
#endif

// 0x57D850 — order the unit to (x, y) (0x57BED0) or to attack target
// (order 0x2BC), marking the a/b waypoints (16-byte x/y records) first.
// WIP (parked): only the inlined +0xCC8 Grow differs. Target-local GrowT with
// `int cap32 = l.cap + 32; nc = (cap32 > n) ? cap32 : n;` gets nc=ebx/p=edi and
// only 2 diff: the lea [ecx+0x20] is hoisted before cmp eax,ecx/jl (orig computes
// it after the branch). Moving cap32 into the else branch (block-scoped or
// assigned after the branch) keeps the lea after the branch but swaps roles or
// adds ecx/mov ebx (16 diff, +16 bytes). Tried earlier: p-first decl, split/merged
// helper, store order, cond flips, waypoint loop forms, manual inline, NewCap/Max
// helper, goto/||, inverted test. Shared helper priority forcing (_nc$/_p$) fixes
// target but breaks ~10 TU neighbors.
// prio scan 2026-12-17 (docs/prio_scan.md): nc must fall below the loop piece of p
// (31 -> 23); comparing cap + 32 itself instead of re-reading nc does it (as in
// the matched 0x440A20): 10 -> 3. Left: the original computes cap+32 in the dying
// ecx and copies it (`add ecx,20; cmp; mov ebx,ecx`), ours `lea ebx`; c/ternary/
// += spellings all coalesce the same way.
// 2026-12-21: the line above reads the diff backwards (left = original): the ORIGINAL is
// `lea ebx,[ecx+0x20]; cmp ebx,eax; jg; mov ebx,eax` and ours (this form) the add ecx/mov ebx copy.
// `else { nc = l.cap + 32; if (nc <= n) nc = n; }` gives the original's shape with only nc/p swapped
// (edi/ebx, blk 10): prio nc 31 vs p 23 (prio.sh: loop body block N=3, p +12 / nc -6). The add/copy
// form is kept for its lower number (3). 0x56E5E0 is the real add/copy case.
struct T57D850Pt { float x; float y; int f8; int fc; };
#ifndef MATCHED_NATIVE
static inline void Grow_57D850(T629C5CList& l, int n)
{
    int nc;
    if (n < l.cap)
        nc = n;
    else if (l.cap + 32 > n)
        nc = l.cap + 32;
    else
        nc = n;
    int* p = (int*)S576120_new_5F8F60(nc * 4);
    if (!p) return;
    for (int j = 0; j < l.cap && j < nc; j++) p[j] = l.data[j];
    S576120_delete_5F90B0(l.data);
    l.data = p;
    l.cap = nc;
}
static inline void AddU_57D850(T629C5CList& l, int v)
{
    if (l.Contains(v)) return;
    if (l.count > l.cap - 1) Grow_57D850(l, l.count + 1);
    l.data[l.count] = v;
    l.count++;
}
#endif

// 0x57DE40 — rebuild the group set: disband empty groups, make a 0x6D
// group per unit in +0xCB8, then grow/shrink the 0x65 groups to
// ceil(candidates / sn[43]) (max sn[42]) and the 0x64 groups to
// ceil(rest / sn[16]) (max sn[36]; size sn[16] + rand % (sn[98] + 1),
// max sn[26]). A busy 0x64 group (flags & g_629d04) stops the shrink.
// Matched with the 0x57E780 shapes: Add copies its argument into a local
// before the Contains call (scratch rotation), the target copy goes through
// an inline float setter (fld/fstp for y/z), each ceil is an inline helper
// whose int parameter gives the spilled fild temp (and the
// count - want*sn subtraction the original recomputes), and the disbanded id
// is read into a local.
#ifndef MATCHED_NATIVE
extern "C" int __cdecl rand_5FCA45();
extern unsigned int g_629d04;
struct T57DE40List : T629C5CList {
    T57DE40List() { data = 0; count = 0; limit = 0; cap = 0; }
    ~T57DE40List() { if (data) sub_5F90B0(data); }
    int Add(int v)
    {
        int t = v;
        if (Contains_567FC0(t) == 1)
            return 0;
        if (count > cap - 1)
            Resize_440A20(count + 1);
        data[count] = t;
        count++;
        return 1;
    }
};
#endif
static inline void SetGroupTarget_57E780(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}
static inline int CeilDiv3_57E780(int a, int u, const int& b)
{
    return (int)ceil((double)(a - u) / b);
}
static inline int CeilDiv_57E780(int a, const int& b)
{
    return (int)ceil((double)a / b);
}

// Unit-grouping helper object at 0x665660 (0x43EC00/0x43EC20/0x43F460).
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac;
extern unsigned int g_629d04;

// Group deletion goes through the group's virtual deleting destructor (slot 0).
class T57FCD0Del { public: virtual void Delete(int flags); };

static inline void SetGroupTarget(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}

#undef Own579AF0
#undef Type579AF0
#undef Act579AF0
#undef S57BAC0_V4

// ---- from Source/sim/C_cluster_580060.cpp
// C_cluster_580060 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include <stdlib.h>
#include "C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"

typedef void (__cdecl *Log0Fn_629C5C)(void*, const char*);

// 0x580180 — nonzero test on the helper result.
extern int __stdcall sub_5800B0(int a1);

// The influence grid (C_vt620BF8) painted by 0x580290.
class T580290Map {
public:
    int FillRect_473710(int x1, int y1, int x2, int y2, unsigned char value);
    int Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount);
};
// 0x580290 — paint map: for each group with a target (+0x114 != -1) fill the
// half-radius (0x564E80 of +0xF4) square with 0xFF and decay the full-radius
// square by 10; then the same for each unit of list +0x128 (point fill,
// radius 0x564E80(1) decay). Corners clamp through 0x564E20.
// Remaining diff (54 lines, scheduling only): the original stores each _ftol
// result at once and loads `this` before the lea of the clamp argument; VC6
// holds the first corner word in eax across the second fld/fsub here. The
// block-scoped b/a order fixed the frame slots (a=+0x24 in loop 1, b=+0x1C in
// loop 2). Tried struct points, an inline Set(float,float), aggregate init,
// per-half blocks (worse), a cached sites pointer; permute.py --climb 8: none.
// W8-6 (sched.sh): window 5 is FULL (81 nodes); the orig order (corner stores
// before the next fld/fadd, the player_f4 load before the a[1] store) looks like
// alias edges between the corner stores and pointer loads that ours lacks.
// Tried: inline Clamp(this, p) helper (48), `(g->y_118)` parens on the first a[1]
// (45, kept; no change at the first pair), `int* p0 = &a[0]` store (48), one int pt[4] (72).
// W9-9: 45 -> 37. Function-scope corner arrays give the original's alias
// order (each ftol result stored before the next g-> load) in both loops;
// a struct {lo[2]; hi[2]} q fixes their slots (hi = +0x24, first-filled in
// loop 1; lo = +0x1C, first-filled in loop 2). Two separate arrays sort by
// creation and come out swapped. Left: loop 1's Clamp argument setup is
// A/B-swapped (orig: f4 load before the a[1] store on the 1st/3rd Clamp,
// lea first on the 2nd/4th; ours the reverse; loop 2 matches). Tried: no
// parens (40), function-scope h (37), permute --climb 5 (no gain).
// 2026-12-21 (wave 5) MATCH: the group's f_f4 read through an inline accessor at the Radius call
// (accessor sweep, 37 -> 5), one function-scope `float h` for both loops (the two h symbols shifted the
// inlined AtG's symbol id: SIB order of the list load, 5 -> 4) and the permuter's `(g->y_118)` parens on
// the first hi[1] undone (they added an f32 no-op node: Decay's argument loads, 4 -> 0).
static inline int GroupF4_580290(T629C5CGroup* g) { return g->count_f4; }

// 0x5806B0 — find a free tile for unit id near the first 0x6D object: rings
// of radius 10/15/20, 8 directions each; in-map, not marked in the site grid
// (+0x1658), same terrain class as the unit (0x52BDB0 == 0x52BEA0); the
// closest to the object wins and is marked (0x55EB20). Without one, fall
// back to 0x565B80. xy gets the tile.
// Remaining diff: case 5 (y += r) is its own block in the original
// (lea ecx,[eax+ebp]) while VC6 cross-jumps it into case 6's tail here
// (tried r + xy[1], (int)m->y_3c + r, case orders 0,2,1,.. and 0..7);
// stack slots differ (u at [esp+0x18] / bx,by at 0x1C/0x20 in the
// original; ours 0x20 / 0x18,0x1C) with the 0x55EAD0 argument loads.
// `c == u->Sound_52BDB0(..)` (left operand first) fixed the cmp operand order.
// Also tried: bx/by declared before u, by before bx, case 5 moved after
// case 1 (-2 lines, not kept). permute.py --types: only short bx/by (wrong).
// W5: jump table 0x580900 = 0,1->mid of 2 (`sub eax,ebp; mov [esi+4],eax`),
// 2,3,4,5,6,7: case 1 is cross-jumped into case 2's tail in the original too;
// only case 5 keeps `lea ecx,[eax+ebp]`. Tried xy[1] = xy[1] + r, a temp,
// dummy x stores: no change.
// W8-6: cases that only touch xy[1] use the forwarded ftol value in eax; orig
// case 5 computes it into ecx (lea). A `y` local for the pre-switch store
// forwards y into every case (133). Not fixed.
// Bucket LAYOUT (docs/wip_analysis.md).
// 2026-12-21 (wave 6, 26 -> 25): `by` declared/initialised before `bx` (declmove.py). Case 5 spellings
// (`*(xy + 1) +=`, `r + xy[1]`, a py pointer, `-= -r`): 26..30.
// 2026-12-21 (wave 6, 25 -> 24): the IsSet test reads player_f4 through an inline accessor (accgreedy.py;
// the other six sites alone: 25..28).
static inline C_vt629C5C_Owner* PlayerF4_5806B0(TribeTacticalAIModule* t) { return t->player_f4; }

// A player of the world (the AI's info +0xF0 is one): slot +0x1C ally test,
// +0x4C message.
#include "ui/C_vt622368.hpp"   // folded: T580BF0Player

// 0x581340 — form new groups (type 100 from 0x57E4E0's candidates at sn[227]%,
// type 102 from 0x57F0E0's at sn[228]%): split list +0xCB8 with the grouping
// helper (0x43F460, radius sn[230]) and fill one numbered group per split.
#include "game/C_cluster_43EB70.hpp"
extern int g_6670ac_581340;
extern unsigned int g_629d04_581340;

// 0x5815E0 — respond to an attack on unit `id` by `target`: collect nearby
// defenders (candidate list +0x118, then list +0xF8), estimate the fight with
// world +0x1E4 (0x440760) and either send everyone at the attacker or (mode 1)
// counter-attack, sending ranged/class-4 units to the nearest type-0x6D site.
static inline RGE_Game_World* W5815E0() { return g_game_6645c4->world_41C; }

// 0x582160 — tracked record i is idle (+0x04 0/-1), its unit's action target
// is not a dead (state 2) class-0x30 object, the unit is not in list +0xCC8,
// and it is within 10 tiles of target.
#include "ui/C_vt621200.hpp"   // folded: T582160Type, T582250Type

// 0x582250 — time-sliced retargeting pass (start, budget; 0 = out of time):
// phase 2 walks the unit groups (+0xA1C) of type 0x64 near the town center
// (0x6D) and moves each to the site map's (+0x1658) better target; phase 1
// retargets ungrouped candidates (+0x118); phase 3 the +0xF8 units when
// nothing was retargeted. +0x1084 phase, +0x1088 resume index.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0

static inline void SetTarget_582250(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}
// Matched by an `id` local for the GetObject_5EA420(g->f_fc) argument (fixes
// the eax/ecx/edx rotation) and reading the phase-1/3 loop bounds through an
// inline count helper: through a pointer VC6 no longer hoists the count load
// above the idx_1088 store.
static inline int Cnt_582250(T629C5CList* l) { return l->count; }

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627094.hpp"   // folded: T582730Obj

// Garrison building view for 0x5836B0: type hit points (+0x2A) and capacity
// (+0x30), garrison list (+0x24), hit points (+0x30), slot +0x128 range.
#include "types/game/T5836B0Units.h"

// 0x583930 — for each of the player's buildings (+0x1990) that is alive
// (state <= 2), holds units (+0x24 list) and is not busy (slot +0x104):
// when no live enemy (+0x36D8) it can see (slot +0xFC; 0x80 only for types
// with +0x6D) is within its range (slot +0x128, below 1 the type's +0x2C),
// order the player's own garrisoned units (not class 0x3B, +0x180 <= 0) out
// through the world's +0x68 commander (0x58E5E0).
// Matched by reading each list id into a local before the world lookup
// (the original evaluates the id first; fixed registers and frame slots too).
#ifndef MATCHED_NATIVE
class T583930Obj;
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
class T583930Obj {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4(); virtual void m_D8(); virtual void m_DC();
    virtual void m_E0(); virtual void m_E4(); virtual void m_E8(); virtual void m_EC(); virtual void m_F0(); virtual void m_F4(); virtual void m_F8();
    virtual char Sees_FC(void* info);       // +0xFC
    virtual void m_100();
    virtual char Busy_104();                // +0x104
    virtual void m_108(); virtual void m_10C(); virtual void m_110(); virtual void m_114(); virtual void m_118(); virtual void m_11C(); virtual void m_120(); virtual void m_124();
    virtual float Range_128();              // +0x128
    float Dist_52B460(T583930Obj* o);
    int id_04;                    // +0x04
    RGE_Master_Static_Object* type_08;         // +0x08
    RGE_Player* owner_0c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T49AD80List* units_24;       // +0x24
    char pad_28[0x48 - 0x28];
    unsigned char state_48;       // +0x48
    char pad_49[0x180 - 0x49];
    int f180;                     // +0x180
};
#endif

// 0x583DD0 — at most every 3 s: scatter list +0x148 (8 tiles) away from a
// class-0x2D object id, list +0x118 (4 tiles) from anything else.
// Matched by re-reading the class field in each select (a shared `c` local
// let VC6 thread the second `c == 0x2d` test into the first) and reading the
// 3/4/8 ranges from their rdata globals.
extern float g_629d80;    // 3.0f
extern float g_629d84;    // 4.0f
extern float g_629d88;    // 8.0f

// ---- from Source/sim/C_vt62B5A0.cpp
#include "C_vt62B5A0.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "engine-late/C_objlists.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"

class TGlobal66DB74 { public: void Add_49B660(TB5Obj* o); void Remove_49BBB0(TB5Obj* o); };
extern TGlobal66DB74* g_object_manager_66db74;
extern float g_61d990;          // 0.0f
extern float g_61c584;          // x87 scale threshold
extern double g_61c690;         // tech-tree output clamp threshold

#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

// 0x580B20 — the dword at +0x3F8 (argument unused).
#include "ui/C_cluster_4ED280.hpp"

#ifndef MATCHED_NATIVE
// 0x59BC60 — tribe player load constructor: base player load ctor 0x4A9FD0,
// then the tribe fields read from fd gated by the data version g_6611fc,
// a new tech tree (0x5900E6), resource tracker (0x538660), tech-link object
// (0x591BC0), the AI (0x56AC30, computer players only) and two object sets.
// Local views kept: the EH load ctor needs a polymorphic base view with a
// ctor/dtor, and every new'd member needs a C++ ctor for its EH state.
// WIP: structure, EH states and every read/store match. Remaining: after the
// 9.13 per-player loop (ebx = loop pointer) ours re-zeroes ebx (`xor ebx,ebx`,
// +2 bytes) and stores the +0x1BAE/+0x1BC2 clears from ebx; the original
// clears them with fresh `xor ecx,ecx` / `xor eax,eax`. That shifts the rest
// (scratch-register rotation in the reads that follow; the final +0xA8 load
// is scheduled earlier). Tried: block-scoped loop index, float / inline-helper
// clears, memset forms.
#include "sim/C_cluster_591BC0.hpp"
extern char g_75fc58;
#endif

// 0x59CE70 — TRIBE_Player save: the base player save (0x4AC4E0), then the
// player fields, tech tree, resource tracker, the nine per-player
// diplomacy/message slots (text as a length byte + bytes), the claimed
// slots, the counters and the tech-link object (0x593590), and, for a
// computer player, whether an AI follows plus the AI itself (slot +0x3C).
// Sections are separated by the marker byte at 0x65CA24.
#include "ui/C_vt622368.hpp"
extern char g_65ca24;              // save section marker
#define P59CE70(o) ((char*)this + (o))
#undef P59CE70

#include "ui/C_scr_game.hpp"   // folded: T59D370Main
class T59D370Chat { public: void AddLine_422A80(int a1, char* text, int player, int a4); };
class T59D370Mouse { public: void Poll_48B5B0(); };
extern T59D370Chat* g_chat_log_664524;
extern T59D370Mouse* g_mouse_pointer_66db7c;

// 0x59DAC0 — base 0x4AB660, then map every other player's diplomacy
// 0x59D890 — load: the base player load 0x4AB2C0, the version-dependent
// stock attributes, then a new tech tree (read from fd up to version 1.03,
// else built fresh and the civ bonuses / tech links / scenario tech state
// applied), refreshed through 0x591290.
#include "sim/C_cluster_593D30.hpp"
#include "sim/C_vt62AF98.hpp"

// 0x59DB40 — load the player's objects: the master table (count, pointers,
// then each present master through 0x59DF30), the +0x88 / +0x164 helpers,
// the three object lists (+0x78/+0x7C/+0x80, sized by gaia or not) and the
// +0x1C00 set of finished buildings with a +0x1FA link. Files from version
// 10.55 carry a marker byte (g_75fc58) between the sections.
extern char g_75fc58;
#define B5_MARK(fd) if (g_6611fc >= 10.55f) sub_4BE980(fd, &g_75fc58, 1)
#undef B5_MARK

#include "engine-late/C_vt62D238.hpp"   // folded: T59DF30World, T5A02F0World, T5A2800World

class T59E910Proto {
public:
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[3];
    int name_08;                  // +0x08
    char pad_0c[0x54 - 0x0c];
    short w_54;                   // +0x54
    char pad_56[0x5a - 0x56];
    unsigned char b_5a;           // +0x5A
    unsigned char b_5b;           // +0x5B
    char pad_5c[0x180 - 0x5c];
    short w_180;                  // +0x180
    int Get_40A430();
    int Get_47ADA0();
};
#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])

// ---- command senders 0x59EF10..0x59F250: queue a world command (+0x8C +0x68).
// Local views: the player's selection getter (vtable +0xA8) and the command
// object's slot +0x18.

// 0x59ED30 — queue master object id (0x58DA50) for the selection; 0xC7 uses
// selection kind 0x15, the rest kind 4 plus the slot +0x30 hook of type 0xD4
// (leader type +0x10C == 2) or 0x76.

// 0x59F2A0 — repair command: our / allied / gaia damaged buildings (type
// 0x50), or mutually allied damaged objects of the repairable classes, with
// +0x48 < 3; the selection leader's slot +0xC8 result gets slot +0x30(this),
// then command 0x58E330.

extern char g_662be0[];

#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
#include "ui/C_vt6213C0.hpp"   // folded: T5A02F0Map
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710

// 0x5A0640 — AI debug status line `line` (1..6) into the matching +0x106C
// buffer: selected AI group / target / formation, gatherer split and counts,
// the 40 goal values, doctrine and rule timing. Without an AI of its own the
// player reports the world's current computer player instead.
// WIP (full size, 2160 vs 2153; lines 0 and 2..6 match): in line 1 the original
// keeps the selected group (+0x41D4) test value in edi and the view (eax) live,
// re-loading [eax+0x41D4] for NthUnit_570AA0 and re-testing edi before the
// strcpy arm; VC6 here reuses the test value (eax) for the call, which shifts
// the text/last registers (ebx/edi swapped) and the eax/ecx/edx rotation of the
// rest of line 1. Tried: named g (threads the 2nd test), volatile read, nested
// ifs, test through the +0x40E4 sub-object path, SP3 compiler: no change.
// Batch 48: a volatile read in the NthUnit_570AA0 call only (the tests stay
// plain) gives the orig's edi test value + reload (diff 242 -> 66 lines). Left:
// text/last ebx/edi swapped in the first arm, `fg = 0` stored before `push 0`
// (orig after), and the id/units/type/task slots (orig ebp = task, [0x14] type,
// [0x18] id, [0x1c] units); 48 orders of those statements and of `fg = 0`: best
// 47 vs 48 lines, no fix.
// W11: nested `if (g==0) { if (cp != -1) {...} }` without volatile: 229.
// The volatile can't stay in a MATCH body anyway; park candidate.
#include "sim/C_vt629C38.hpp"
#include "sim/C_vt629AB0.hpp"

#ifndef MATCHED_NATIVE
typedef void (__cdecl *FnLog5A0EE0)(void* m, char* s);
#endif

// 0x5A13A0 — set up the AI of this player (only with a +0x1068 AI view):
// load the city plan (+0x1030 slot +0x40), reset the +0x1658 build lists,
// load the rule set (+0x3818, 0x56F350) from the lobby name, the scenario
// per-player name, "RandomGameSpecialized" or "RandomGame", set diplomacy
// stances (+0x1348) toward every player, the difficulty (+0x1498) and an
// optional scenario AI file. The RNG state is preserved around it.
#include "sim/C_vt6299CC.hpp"
typedef void (__cdecl* FnLog5A13A0_2)(void* m, const char* fmt);
typedef void (__cdecl* FnLog5A13A0_3)(void* m, const char* fmt, char* a);
typedef void (__cdecl* FnLog5A13A0_3i)(void* m, const char* fmt, int a);
typedef int (__cdecl* FnSpr5A13A0_3)(char* buf, const char* fmt, char* a);
typedef int (__cdecl* FnSpr5A13A0_4)(char* buf, const char* fmt, char* a, char* b);

typedef int (__cdecl* Fn5A1FC0P2)(void* f, const char* fmt);
typedef int (__cdecl* Fn5A1FC0P3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5A1FC0P3s)(void* f, const char* fmt, char* a);
typedef int (__cdecl* Fn5A1FC0P7)(void* f, const char* fmt, int a, int b, int c, int d, int e);

// 0x5A2640: rebuild the +0x248 selection-flag mask from the 40 selected units
// (+0x1A8, +0x24C non-null count); g_75FC54/g_75FC50 count/remember class-0x12 units.
extern int g_75FC50;
extern int g_75FC54;
extern int g_65ca20;              // class flag table size
extern int g_65c930[];            // per-class flag bits

#ifndef MATCHED_NATIVE

struct T5A2800Entry {             // 0x2C bytes
    int id_00;
    int s04, s08, s0C, s10, s14, s18, s1C, s20, s24, s28;
};

struct T5A2800Opts {
    char pad_00[0x8E0];
    short w_8E0;                  // +0x8E0
};

struct T5A2800App {
    char pad_00[0x24];
    T5A2800Opts* opts_24;         // +0x24
    char pad_28[0x1DC - 0x28];
    int mode_1DC;                 // +0x1DC
    char pad_1E0[0x11C0 - 0x1E0];
    T5A2800Entry* alt_11C0;       // +0x11C0
    int altCount_11C4;            // +0x11C4
    T5A2800Entry* list_11C8;      // +0x11C8
    int listCount_11CC;           // +0x11CC
    char pad_11D0[0x1C90 - 0x11D0];
    int f_1C90;                   // +0x1C90
};

extern T5A2800App* g_app5A2800_6645C4;
extern int g_75FC50;
extern int g_75FC54;

#endif

extern unsigned char g_664544;

// 0x5A4840 — diplomacy message from player: when seq matches the slot,
// fill the slot (sender, ticks, game time, stance changes, text), bump the
// sequence and copy it into the sender's slot of player; a = 0 answers it at
// once (flag 2, local sound + screen refresh), else 0x5A4A60 with code 3.
#include "ui/C_scr_game.hpp"

#include <math.h>

// 0x5A5340 — upgrade an object to its +0x1FA type (slot +0x5C); live
// objects (+0x3C > 0) then refresh (slot +0x74) the up to 25 objects 0x531D80
// lists and stamp +0x114 with the world time.
extern int g_75fbec[25];

#undef P59CE70
#undef B5_MARK
#undef P59E910

// ---- from Source/sim/C_cluster_580920.cpp
// C_cluster_580920 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include "sim/C_vt629C5C.hpp"

MATCH_FUNC(0x5795F0)
int TribeTacticalAIModule::Get_5795F0()
{
    return this->list_148.count;
}

MATCH_FUNC(0x579600)
void TribeTacticalAIModule::Detask_579600(int id)
{
    if (id == -1) {
        ((FnLog579600)sub_411630)(this, "ERROR DETASKING Unit #%d!", id);
        return;
    }
    Forget_57DD40(id);
    Order_57BE80(id, 100);
}

MATCH_FUNC(0x579640)
int S579640::Get_579640(int a2)
{
    if (a2 < 0 || a2 >= 0xEF)
        return -1;
    return this->values[a2];
}

// 0x579660 — set strategic number i (0..238) to v. Positive counts/timers
// of the listed numbers are scaled (or raised) by the world difficulty;
// percentages are clamped to 0..100 and a few numbers to their maxima.
MATCH_FUNC(0x579660)
void TribeTacticalAIModule::SetSn_579660(int i, int v)
{
    if (i < 0 || i >= 0xef)
        return;
    Sn(i) = v;
    if (v > 0
        && (i == 0x10 || i == 0x1a || i == 0x3b || i == 0x3c || i == 0x24 || i == 0x3a
            || i == 0x68 || i == 0x13 || i == 0x14 || i == 0xe3 || i == 0xe4)
        && Sn(0xe5) != 1) {
        float fa = 1.0f;          // 0x24, 0x3A
        float fb = 1.0f;          // 0x10, 0x1A, 0x3B, 0x3C
        float fc = 1.0f;          // 0x13, 0x14
        int add = 0;              // 0x68
        float fd = 1.0f;          // 0xE3, 0xE4
        switch (player_f4->info_f0->clock_8c->Difficulty_5EA3A0()) {
        case 1:
            if (g_game_6645c4->Get928_421760() == 1) {
                fb = 0.8f;
                fa = 0.8f;
                fc = 0.8f;
            }
            break;
        case 2:
            fb = 0.75f;
            fa = 0.6f;
            fc = 0.6f;
            add = g_game_6645c4->Get928_421760() == 1 ? 600 : 240;
            fd = 0.75f;
            break;
        case 3:
            fb = 0.5f;
            fa = 0.4f;
            fc = 0.4f;
            add = g_game_6645c4->Get928_421760() == 1 ? 1200 : 900;
            fd = 0.5f;
            break;
        case 4:
            fb = 0.25f;
            fa = 0.2f;
            fc = 0.2f;
            add = g_game_6645c4->Get928_421760() == 1 ? 1800 : 1260;
            fd = 0.25f;
            break;
        }
        switch (i) {
        case 0x24: case 0x3a:
            Sn(i) = (int)((float)Sn(i) * fa);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x10: case 0x1a: case 0x3b: case 0x3c:
            Sn(i) = (int)((float)Sn(i) * fb);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x13: case 0x14:
            Sn(i) = (int)((float)Sn(i) * fc);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x68:
            Sn(i) += add;
            break;
        case 0xe3: case 0xe4:
            Sn(i) = (int)((float)Sn(i) * fd);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        }
    }
    if (i == 0x56 || i == 0x57)
        player_f4->sites_1658.Check_567C90();
    if (i == 0x75 || i == 0x78 || i == 0x77 || i == 0x76 || i == 0x9c || i == 0x9d || i == 0x9e
        || i == 0x9f) {
        if (Sn(i) < 0)
            Sn(i) = 0;
        else if (Sn(i) > 100)
            Sn(i) = 100;
    }
    if (i == 0x14) {
        if (Sn(0x14) > 50)
            Sn(0x14) = 50;
    } else if (i == 0x69) {
        player_f4->sites_1658.SetInt_565B70(v);
    } else {
        if ((i == 0x2b || i == 0x2c) && Sn(i) > 0)
            Sn(i) = 1;
        if (i == 0xe6) {
            if (Sn(0xe6) > 30)
                Sn(0xe6) = 30;
        } else if (i == 0xcc) {
            if (Sn(0xcc) > 8)
                Sn(0xcc) = 8;
        }
    }
}

#ifndef MATCHED_NATIVE
#define Own579AF0(o) ((C_vt629C5C_World*)(o)->owner_int_0c)
#endif
#ifndef MATCHED_NATIVE
#define Type579AF0(o) ((RGE_Master_Static_Object*)(o)->master_08)
#endif
#ifndef MATCHED_NATIVE
#define Act579AF0(o) (((T629C5CUnit*)(o))->Get_52BDA0())
#endif
MATCH_FUNC(0x579AF0)
void TribeTacticalAIModule::Notify_579AF0(int id, int a2, int kind, int other, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    RGE_Action_Object* o = player_f4->retask_5278->objects_8c->GetObject_5EA420(id);
    if (kind != 0x72 && kind != 0x73 && kind != 0x6d && kind != 0x6e && kind != 0x6c
        && kind != 0x88 && kind != 0x68 && !o)
        return;
    unsigned int t0 = timeGetTime();
    switch (kind) {
    case 0x6d:
        player_f4->sites_1658.Set_567790(id, 1);
        return;
    case 0x6e:
        player_f4->sites_1658.Set_567790(id, 0);
        return;
    case 0x6c:
        player_f4->sites_1658.NoteObject_55FF90(W577A90()->GetObject_5EA420(other), 0);
        return;
    case 0x68:
        Scatter_583DD0(other);
        return;
    case 0x72:
        player_f4->sites_1658.Set_567770(id, 1);
        return;
    case 0x88: {
        RGE_Action_Object* b = player_f4->info_f0->clock_8c->GetObject_5EA420(other);
        if (b && Own579AF0(b)->id_9c == player_f4->info_f0->id_9c && Act579AF0(b)) {
            RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(Act579AF0(b)->Target_412C00());
            if (t)
                player_f4->info_f0->clock_8c->cmd_68->Send106_58E080(t);
        }
        return;
    }
    case 0x201: {
        RGE_Action_Object* att = player_f4->retask_5278->objects_8c->GetObject_5EA420(other);
        RGE_Action_Object* victim = player_f4->retask_5278->objects_8c->GetObject_5EA420(id);
        if (!att)
            return;
        if (Own579AF0(att)->id_9c == player_f4->info_f0->id_9c)
            return;
        if (Type579AF0(att)->type_04 == 0x3c)
            return;
        if (!victim)
            return;
        int vid = victim->id_04;
        if (list_1064.Contains(vid))
            return;
        list_1064.AddUnique(vid);
        list_1054.AddUnique(victim->id_04);
        T629C5CGroup* g = FindGroup_5800B0(victim->id_04);
        if (Sn(231) && g && (g->type_48 == 0x64 || g->type_48 == 0x66) && g->sub_f8 == 2)
            return;
        if (g && (g->type_48 == 0x65 || g->type_48 == 0x67))
            return;
        if (Own579AF0(att)->id_9c) {
            if ((list_f8.Contains(id) && !list_108.Contains(id))
                || (Act579AF0(victim) && Act579AF0(victim)->Id_412BD0() != 0x2c1)) {
                if (player_f4->info_f0->clock_8c->Difficulty_5EA3A0() == 3)
                    Sn(104) -= 2;
                else if (player_f4->info_f0->clock_8c->Difficulty_5EA3A0() == 4)
                    Sn(104)--;
                else
                    ((TribeTacticalAIModule*)((char*)player_f4 + 0x40e4))->M_580680(3);
            }
        }
        fefc[Own579AF0(att)->id_9c]++;
        if (!Own579AF0(att)->M_48F970() && Own579AF0(att)->id_9c) {
            if (player_f4->info_f0->Rel_1c(Own579AF0(att)->id_9c) == 1
                && fefc[Own579AF0(att)->id_9c] >= Sn(221) && Sn(215) == 1) {
                player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 1);
                player_f4->diplo_1348.Set_40CE70(Own579AF0(att)->id_9c, 0, 0x64);
                player_f4->diplo_1348.Nop_408050(Own579AF0(att)->id_9c, 3);
                player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 0);
            } else {
                player_f4->diplo_1348.Add_40CD50(Own579AF0(att)->id_9c, 2, Sn(178));
                player_f4->diplo_1348.Add_40CD50(Own579AF0(att)->id_9c, 0, Sn(178));
            }
        } else if (player_f4->info_f0->Rel_1c(Own579AF0(att)->id_9c) == 1
                   && player_f4->info_f0->clock_8c->players_4c[Own579AF0(att)->id_9c]->Rel_18(
                          player_f4->info_f0->id_9c) == 1) {
            player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 1);
            player_f4->diplo_1348.Set_40CE70(Own579AF0(att)->id_9c, 0, 0x64);
            player_f4->diplo_1348.Nop_408050(Own579AF0(att)->id_9c, 3);
            player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 0);
        }
        if (Own579AF0(att)->id_9c) {
            C_vt629C5C_Owner* pl = player_f4;
            pl->sites_1658.AddTile_565470(0, (int)victim->world_x_38, (int)victim->world_y_alias_3c,
                                          (unsigned char)Own579AF0(att)->id_9c,
                                          (unsigned char)pl->info_f0->id_9c, 0, 0,
                                          pl->info_f0->clock_8c->time_10, -1);
        }
        if (Type579AF0(victim)->cls_16 == 4) {
            M_5815E0(victim->id_04, att->id_04);
            if (Type579AF0(att)->id_10 == 0x30)
                return;
        }
        if (Type579AF0(victim)->cls_16 == 0x15) {
            Order_57BE80(victim->id_04, 0x64);
            player_f4->sites_1658.Hit_5677B0(victim->id_04, att->id_04);
        }
        int pt[2];
        pt[0] = (int)att->world_x_38;
        pt[1] = (int)att->world_y_alias_3c;
        T629C5CGroup* d;
        if (player_f4->sites_1658.IsType_560620(att) == 1) {
            d = Nearest_57FF60(0x66, Sn(20), pt);
        } else {
            d = Nearest_57FF60(0x64, Sn(20), pt);
            if (!d)
                d = Nearest_57FF60(0x66, Sn(20), pt);
        }
        if (d) {
            RGE_Action_Object* u = player_f4->info_f0->clock_8c->GetObject_5EA420(d->NthUnit_570AA0(0));
            if (u) {
                Point3i p;
                p.x = (int)att->world_x_38;
                p.y = (int)att->world_y_alias_3c;
                p.z = (int)att->world_z_40;
                if (u->Path_48D790(p, u->F_474800(), att->id_04, 0, -1, -1, 0) == 1) {
                    d->f_fc = other;
                    d->f100 = Type579AF0(att)->id_10;
                    SetGroupTile(d, att->world_x_38, att->world_y_alias_3c, att->world_z_40);
                    d->sub_f8 = 2;
                    d->Task_570BF0(this, player_f4, 2, 0);
                    return;
                }
            }
        }
        RGE_Static_Object* tc = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
        float dist = 3.402823466e+38f;
        if (tc)
            dist = tc->Dist_52B460(victim);
        int close;
        if (dist < f2d0 + 4)
            close = f1074 = 1;
        else
            close = 0;
        int cnt;
        if (f1074) {
            if (!close)
                return;
            goto all;
        }
        if (close || Type579AF0(victim)->cls_16 == 0x1b || Type579AF0(victim)->cls_16 == 0x27
            || Type579AF0(victim)->cls_16 == 3)
            goto all;
        {
            int n;
            if (player_f4->sites_1658.IsType_560620(att) == 1)
                n = Collect_57ABE0(Sn(20), -1, 1);
            else {
                n = Collect_57ABE0(Sn(20), -1, 1);
                n += Collect_57A910(Sn(20), -1, 0, 1);
            }
            cnt = Sn(19) * n / 100;
        }
        goto send;
    all:
        {
            int a = Collect_57ABE0(0x64, -1, 1);
            int b = Collect_57A910(0x64, -1, 0, 1);
            cnt = a + b;
        }
        Garrison_5836B0(victim, att);
        if (tc)
            AllyMessage_580BF0(Own579AF0(att)->id_9c, (int)tc->world_x_38, (int)tc->world_y_3c);
        else
            AllyMessage_580BF0(Own579AF0(att)->id_9c, (int)victim->world_x_38, (int)victim->world_y_alias_3c);
    send:
        int sent = 0;
        for (int k = 0; k < list_cb8.count; k++) {
            if (sent >= cnt)
                return;
            if (k > 1 && timeGetTime() - t0
                > (unsigned int)(player_f4->retask_5278->objects_8c->f24 * 10.0f))
                return;
            RGE_Action_Object* u = player_f4->retask_5278->objects_8c->GetObject_5EA420(list_cb8.AtG(k));
            if (!u || !Act579AF0(u))
                continue;
            if (!((T579AF0Act*)Act579AF0(u))->Can_4C(att))
                continue;
            RGE_Action_Object* tgt = player_f4->info_f0->clock_8c->GetObject_5EA420(Act579AF0(u)->Target_412C00());
            if (Act579AF0(u)->Id_5BF820() == 0x258 && Act579AF0(u)->M_5BFA50() >= 0x64 && tgt
                && Type579AF0(tgt)->cls_16 != 0x1b)
                continue;
            if (Act579AF0(u)->Id_412BD0() != -1
                && (Act579AF0(u)->Id_412BD0() != 0x2bc || Act579AF0(u)->M_5BFA50() >= 0x64))
                continue;
            if ((int)victim->Dist_52B460(u) > Sn(20) && !close)
                continue;
            if (Type579AF0(u)->cls_16 == 0x12
                && (!Act579AF0(u) || !((T579AF0Act*)Act579AF0(u))->M_C0(att->id_04, 0)))
                continue;
            if (sub_4A7CC0(u, att, u->Position_407CB0(), att->Position_407CB0(), u->F_474800(), 0, -1,
                           -1, 0, 0, 0)) {
                Order_57D850(u->id_04, att->world_x_38, att->world_y_alias_3c, att->id_04,
                             Own579AF0(att)->id_9c, 0, 0, -1, 0, 0x64);
                sent++;
            }
        }
        return;
    }
    case 0x73:
        player_f4->sites_1658.Set_567770(id, 0);
        return;
    }
#endif
}
#undef Own579AF0
#undef Type579AF0
#undef Act579AF0

// 0x57A910 — collect the +0x118 candidates (live, not in +0xCC8) whose
// action value (0x5BFA50) is below / above / equal to v (by the sign of cmp)
// into +0xCB8 (cleared first when reset == 1); idle units, and with chk
// gatherers of a dead or wall target, always qualify. Returns the count.
MATCH_FUNC(0x57A910)
int TribeTacticalAIModule::Collect_57A910(int v, int cmp, int reset, int chk)
{
    int n = 0;
    if (reset == 1)
        list_cb8.Clear();
    for (int i = 0; i < list_118.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_118.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_118.At(i)))
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        }
    }
    return n;
}

// 0x57ABE0 — as 0x57A910 into a cleared +0xCB8, over the +0x148 units and
// then the +0x118 candidates of classes 0x12 / 0x0D / 0x36.
MATCH_FUNC(0x57ABE0)
int TribeTacticalAIModule::Collect_57ABE0(int v, int cmp, int chk)
{
    int n = 0;
    list_cb8.Clear();
    int i;
    for (i = 0; i < list_148.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_148.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_148.At(i)))
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        }
    }
    for (i = 0; i < list_118.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_118.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_118.At(i)))
            continue;
        short c = o->master_08->cls_16;
        if (c != 0x12 && c != 0xd && c != 0x36)
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        }
    }
    return n;
}

// 0x57B190 — pick a +0xF8 unit (not in +0xCC8) that 0x581510 accepts: first
// one neither busy (0x580AF0) nor in +0x108, otherwise filtered by mode (0
// any, 1 skip busy, 3 skip +0x108, else both). -1 if none.
MATCH_FUNC(0x57B190)
int TribeTacticalAIModule::Pick_57B190(int mode)
{
    int i;
    for (i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.At(i)))
            continue;
        RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !((T629C5CUnit*)o)->Get_52BDA0())
            continue;
        if (IsTracked_580AF0(list_f8.At(i)))
            continue;
        if (ContainsRef(list_108, list_f8.At(i)))
            continue;
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    for (i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.At(i)))
            continue;
        RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !((T629C5CUnit*)o)->Get_52BDA0())
            continue;
        if (mode != 0) {
            if (mode != 3 && IsTracked_580AF0(list_f8.At(i)))
                continue;
            if (mode != 1 && ContainsRef(list_108, list_f8.At(i)))
                continue;
        }
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    return -1;
}

// 0x57B420 — pick a +0xF8 unit (not in +0xCC8): the first idle one that is
// neither busy (0x580AF0) nor in +0x108; otherwise, filtered by mode (0 any,
// 1 skip busy, 3 skip +0x108, else both), the one nearest to pt (flag 1:
// strictly nearer wins, 0: ties go to the later unit). -1 if none.
// Matched by testing +0xCC8 through a list pointer local (`c`): the first
// loop's Contains then takes cc8.data in edx and f8.data in ebp.
MATCH_FUNC(0x57B420)
int TribeTacticalAIModule::PickNear_57B420(int mode, int* pt, int flag)
{
    T629C5CList* c = &list_cc8;
    int best = -1;
    float bestD = 0.0f;
    int i;
    for (i = 0; i < list_f8.count; i++) {
        if (c->Contains(list_f8.At(i)))
            continue;
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (IsTracked_580AF0(list_f8.At(i)))
            continue;
        if (list_108.Contains(list_f8.At(i)))
            continue;
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    for (i = 0; i < list_f8.count; i++) {
        if (c->Contains(list_f8.At(i)))
            continue;
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (mode != 0) {
            if (mode != 3 && IsTracked_580AF0(list_f8.At(i)))
                continue;
            if (mode != 1 && list_108.Contains(list_f8.AtG(i)))
                continue;
        }
        if (M_581510(o->id_04) != 1)
            continue;
        float d = o->Dist_52B510((float)pt[0], (float)pt[1], o->world_z_40);
        if (best == -1) {
            bestD = d;
            best = o->id_04;
        } else if ((flag == 1 && bestD > d) || (flag == 0 && bestD < d)) {
            bestD = d;
            best = o->id_04;
        }
    }
    return best;
}

// 0x57B7B0 — the +0xF8 unit (not yet in +0xCC8) nearest to pt that is idle
// enough and not busy with actions 0x2BC/0x2BE/0x2CD/0x2CE; -1 if none.
MATCH_FUNC(0x57B7B0)
int TribeTacticalAIModule::Nearest_57B7B0(int* pt)
{
#ifndef MATCHED_NATIVE
    int best = -1;
    float bestD = 0.0f;
    for (int i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.AtG(i)))
            continue;
        T57B7B0Obj* o = (T57B7B0Obj*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!o || !o->Owner_52BDA0())
            continue;
        short t = o->type_8->id_10;
        if (t == 0x103 || t == 0xd6)
            continue;
        if (o->f44 > 7.0f)
            continue;
        if (o->Owner_52BDA0()->Id_412BD0() == 0x2be || o->Owner_52BDA0()->Id_412BD0() == 0x2ce
            || o->Owner_52BDA0()->Id_412BD0() == 0x2bc || o->Owner_52BDA0()->Id_412BD0() == 0x2cd)
            continue;
        float d = o->Dist_52B510((float)pt[0], (float)pt[1], o->z_40);
        if (best == -1) {
            best = o->id_4;
            bestD = d;
        } else if (bestD > d) {
            best = o->id_4;
            bestD = d;
        }
    }
    return best;
#else
    return -1;
#endif
}

MATCH_FUNC(0x57BA60)
int TribeTacticalAIModule::HasAction_57BA60(int id, int kind)
{
    T629C5CUnit* o = (T629C5CUnit*)((T57BA60Retask*)(T629C5CRetask*)player_f4->retask_5278)->objects_8c->GetObject_5EA420(id);
    if (o && o->Get_52BDA0() && o->Get_52BDA0()->Id_5BF820() == kind)
        return 1;
    return 0;
}

MATCH_FUNC(0x57BAC0)
void S57BAC0::Step_57BAC0()
{
    int i;
    int total = 0;
    counts.Clear();
    for (i = 0; i < a14; i++) {
        S57BAC0Obj* o = player_f4->Get_410F20(ents[i].id);
        if (o && o->Order_52BDA0()) {
            int kind = o->Order_52BDA0()->Kind_5BF820();
            int slot = ents[i].slot;
            ents[i].val = o->Order_52BDA0()->Val_412C00();
            if (kind == 0x261 && (o->type_8->id_10 == 0x103 || o->type_8->id_10 == 0xd6) && slot != 0) {
                int id = o->f4;
                if (!known.Contains(id))
                    ents[i].slot = 0;
            }
            if (o->type_8->id_10 == 0x76 || o->type_8->id_10 == 0xd4) {
                S57BAC0Obj* t = o->Target_d8();
                if (t && t->type_8->id_10 == 0x32 && slot != 0)
                    ents[i].slot = 0;
            }
            if (slot >= 0 && slot <= 3) {
                total++;
                if (kind == 0x261 || kind == 0x265 || known.ContainsRef(ents[i].id))
                    counts.v[slot]++;
            }
        }
    }
    int* w = want.v;
    want.Clear();
    ec8 = 0;
    float ft = (float)total;
    int p2 = (a420 + b384);
    want.v[2] = (int)((float)p2 * ft * 0.01f + 0.5f);
    int p3 = (a424 + b380);
    want.v[3] = (int)((float)p3 * ft * 0.01f + 0.5f);
    int p1 = (a41c + b388);
    want.v[1] = (int)((float)p1 * ft * 0.01f + 0.5f);
    int p0 = (a418 + b37c);
    *w = (int)((float)p0 * ft * 0.01f + 0.5f);
    want.Sum();
    int rem = a18 - want.Sum();
    if (rem > 0) {
        float fr = (float)rem;
        want.v[2] += (int)((float)p2 * fr * 0.01f + 0.5f);
        want.v[3] += (int)((float)p3 * fr * 0.01f + 0.5f);
        want.v[1] += (int)((float)p1 * fr * 0.01f + 0.5f);
        *w += (int)((float)p0 * fr * 0.01f + 0.5f);
    }
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 4; i++) {
        for (int j = i; j < 4; j++) {
            if (want.v[order[i]] < want.v[order[j]]) {
                int t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

// 0x57BE80 — queue order 0x2C2 for one unit.
MATCH_FUNC(0x57BE80)
int TribeTacticalAIModule::Order_57BE80(int id, int target)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c2, -1, -1, -1.0f, -1.0f, -1.0f, -1.0f, 1, 0, target);
    return 1;
}

// 0x57BED0 — queue order 0x2C6 (move to x,y) for one unit.
MATCH_FUNC(0x57BED0)
int TribeTacticalAIModule::Order_57BED0(int id, float x, float y, float range, int flag)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c6, -1, -1, x, y, 1.0f, range, 1, 0, flag);
    return 1;
}

// 0x57BF20 — queue order 0x2D4 (move to a point) for one unit.
MATCH_FUNC(0x57BF20)
int TribeTacticalAIModule::Order_57BF20(int id, int target, float x, float y, float z, float range, int arg)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2d4, target, -1, x, y, z, range, 1, 0, arg);
    return 1;
}

MATCH_FUNC(0x57BF70)
int TribeTacticalAIModule::Hit_57BF70(int id, int flag)
{
    if (list_cc8.Contains(id))
        return 0;
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o || !o->Get_52BDA0())
        return 0;
    if (Busy_57BF70(o))
        return 1;
    if (o->attribute_amount_held_44 > 0.0f)
        return 0;
    if (o->Get_52BDA0()->Id_412BD0() == 0x2c6 && o->Get_52BDA0()->M_5BFA50() == 100)
        return 0;
    if (o->Get_52BDA0()->Id_412BD0() == 0x2be)
        return 0;
    if (o->Get_52BDA0()->HasOrderType_417220(0x2c1) == 1)
        return 0;
    return Mark_57D2A0(id, flag) != 0;
}

MATCH_FUNC(0x57C0D0)
int S57BAC0::Try_57C0D0(int id, unsigned long t0)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int tried[4];
    int score[4];
    int idx[4];
    int i;
    int k;
    int r;
    int n;
    int j;
    tried[0] = 0;
    tried[1] = 0;
    tried[2] = 0;
    tried[3] = 0;
    for (i = 0; i < a14; i++)
        if (ents[i].id == id)
            break;
    if (i >= a14)
        return 0;
    S57BAC0Obj* o = ((S57BAC0Obj*)player_f4->game_f0->world_8c->GetObject_5EA420(id));
    ents[i].f14 = timeGetTime();
    if (!o || !o->Order_52BDA0())
        return 0;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x258)
        return 1;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x25a || o->Order_52BDA0()->Kind_5BF820() == 0x26a)
        goto done;
    if (o->f44 > 0.0f) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
        goto done;
    }
    if ((o->Order_52BDA0()->Order_412BD0() == 0x2c6 && o->Order_52BDA0()->Get_5BFA50() == 100)
        || o->Order_52BDA0()->Order_412BD0() == 0x2be)
        return 1;
    if (ents[i].slot != -1 && counts.v[ents[i].slot] <= want.v[ents[i].slot]) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
    }
    if (ents[i].f8 > ents[i].fc) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            return 1;
        tried[ents[i].slot] = 1;
        r = Assign_57CCA0(ents[i].id, ents[i].slot, 0, t0, 0);
        if (r == 1)
            return r;
        ents[i].slot = -1;
        ents[i].f8 = -1;
        ents[i].fc = -1;
    }
    r = 0;
    for (k = 0; k < 4; k++) {
        idx[k] = k;
        if (want.v[k] <= 0)
            score[k] = -100;
        else
            score[k] = (want.v[k] - counts.v[k]) * 100 / want.v[k];
    }
    for (n = 0; n < 3; n++) {
        for (j = 0; j < 3; j++) {
            if (score[j] < score[j + 1]) {
                int t = score[j];
                score[j] = score[j + 1];
                score[j + 1] = t;
                t = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = t;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        int s = idx[k];
        if (tried[s] == 1)
            continue;
        if (counts.v[s] >= want.v[s])
            continue;
        if (ents[i].slot == s) {
            if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
                goto done;
        }
        tried[s] = 1;
        r = Assign_57CCA0(ents[i].id, s, 0, t0, 0);
        if (r == 1)
            goto done;
    }
    if (r != 0)
        goto done;
    if (ents[i].slot != -1) {
        if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
            return 1;
    }
    Assign_57CCA0(ents[i].id, -1, 1, t0, tried);
done:
    return 1;
#endif
}

MATCH_FUNC(0x57C4D0)
int TribeTacticalAIModule::Build_57C4D0(int id, T629C5CNode* node, T629C5CNode* n, unsigned int t)
{
#ifndef MATCHED_NATIVE
    if (!node) {
        node = player_f4->build_104.Next_54FED0(0);
        if (!node)
            return 0;
    }
    if (!n) {
        n = player_f4->build_1030.Place_550C70(node, id, fd38, t, 0);
        if (!n)
            return 0;
    }
    if (id == -1) {
        int pt[2];
        pt[0] = (int)n->X_40A0E0();
        pt[1] = (int)n->Y_40A0F0();
        id = Nearest_57B7B0(pt);
    }
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (o && o->Get_52BDA0()) {
        char flag = 1;
        if (n->Type_48F970() == 0x2d)
            flag = 0;
        if (!sub_4A8010(o, o->world_x_38, o->world_y_alias_3c, n->X_40A0E0(), n->Y_40A0F0(),
                        (float)sub_5FF348(n->Range_40A110() * 0.5f), 0, -1, -1, flag)) {
            player_f4->sites_1658.Fail_565100(n->Type_48F970(), (int)n->X_40A0E0(), (int)n->Y_40A0F0(), 2);
            if (n)
                n->Delete_00(1);
            return 0;
        }
        node->SetInt_40A3A0(1);
        node->SetInt_40A3B0(0);
        list_108.RemoveValue(id);
        list_cc8.AddUnique(id);
        if (n->Type_48F970() == 0x114)
            fd30 = 1;
        ((T57C4D0Retask*)player_f4->retask_5278)
            ->Build_158(id, n->Type_48F970(), n->X_40A0E0(), n->Y_40A0F0(), node->Id_47DA00());
        if (n)
            n->Delete_00(1);
        return 1;
    }
    if (n)
        n->Delete_00(1);
#endif
    return 0;
}

// 0x57C830 — if unit id can reach t (tile path +0x1C0 when t is null, else
// 0x4A7CC0), list it in +0xCC8 and queue order 0x2BE on t; 0 while it is
// busy with action 0x258 or gathering (0x265) from a dying object.
MATCH_FUNC(0x57C830)
int TribeTacticalAIModule::Order_57C830(int id, T629C5CUnit* t)
{
#ifndef MATCHED_NATIVE
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return 0;
    Point3i p;
    p.x = (int)t->world_x_38;
    p.y = (int)t->world_y_alias_3c;
    p.z = (int)t->world_z_40;
    if (!t) {
        if (!((T57C830Path*)o)->Path_1C0(p, 1.0f, -1, 0, -1, -1, 0))
            return 0;
    } else if (!sub_4A7CC0(o, t, o->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0)) {
        if (t->master_08->id_10 != 0x114 && t->master_08->cls_16 != 0x1b)
            Retaskable_580B60(t->id_04);
        return 0;
    }
    list_cc8.AddUnique(id);
    float dd = t->Dist_52B460(o);
    int pct = Percent_57DE20(dd);
    if (o->Get_52BDA0()) {
        if (o->Get_52BDA0()->Id_5BF820() == 0x258)
            return 0;
        if (o->Get_52BDA0()->Id_5BF820() == 0x265) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (q && q->state_48 == 2)
                return 0;
        }
    }
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2be, t->id_04, w->id_9c, t->world_x_38, t->world_y_alias_3c, t->world_z_40,
                1.0f, 1, 1, pct);
#endif
    return 1;
}

// 0x57CB10 — if unit id can path to t (+0x1BC), list it in +0xCC8 and queue
// order 0x2CE on t with its distance percentage.
MATCH_FUNC(0x57CB10)
int TribeTacticalAIModule::Order_57CB10(int id, T629C5CUnit* t)
{
#ifndef MATCHED_NATIVE
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return 0;
    if (!o->Path_48D820(t->id_04, 1.0f /* 1.0f */, 0, -1, -1, 0))
        return 0;
    list_cc8.AddUnique(id);
    float dd = t->Dist_52B460(o);
    int pct = Percent_57DE20(dd);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2ce, t->id_04, w->id_9c, t->world_x_38, t->world_y_alias_3c, t->world_z_40,
                1.0f, 1, 0, pct);
#endif
    return 1;
}

// 0x57CCA0 — send gatherer id to a resource of kind slot (-1: the first of the
// +0xCD8 order not yet tried that it can reach; else up to 5 picks from
// 0x55EB60, skipping unreachable ones). Records it (+0x564), counts it in
// +0xCE8, lists it in +0xCC8 and hands the order to the retasker (+0x188).
// WIP (1504 of 1536 bytes): the original keeps a separate `xor eax,eax` epilogue at each
// `return 0` (5 copies); ours cross-jumps them into one block (SP5 tail merge; the goto
// fail_N label trick made it worse). Also the frame slots differ (orig a@0x18, b@0x14 stored
// as immediates, c@0x20, n / order pointer @0x10, k / rec @0x1C). The sn reads are raw array
// indexing: Sn() calls count as inliner sites and push T629C5CList::Grow out of line.
// W13: swap a/b decl (64), flip !u to u==0 (64); guided baseline no gain.
// 2026-12-21 wave 3 (64 -> 58): a/b are floats (0x55EB60's x/y out-params are float*, mangled PAM; the
// original stores their 0 as immediates, not from the zero register). Left: the per-return epilogue copies
// (all-returns-as-goto-fail variants: 2^7 scripted, best 62 before this fix), the tried-loop entry layout.
WIP_FUNC(0x57CCA0)
int TribeTacticalAIModule::Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried)
{
#ifndef MATCHED_NATIVE
    RGE_Action_Object* u = (RGE_Action_Object*)player_f4->Get_410F20(id);
    if (!u)
        return 0;
    T629C5CRec* rec = FindRec_580920(id);
    if (rec && rec->f8 > rec->fc)
        slot = rec->f4;
    int target = -1;
    float a = 0;
    float b = 0;
    int n = 0;
    int c;
    int ex[5];
    RGE_Action_Object* t;
    if (slot == -1) {
        for (int k = 0; k < 4; k++) {
            slot = fcd8[k];
            if (tried && tried[slot] == 1)
                continue;
            c = -1;
            target = player_f4->sites_1658.Pick_55EB60(slot, u, &a, &b, &c, ex, 0);
            t = (RGE_Action_Object*)player_f4->Get_410F20(target);
            if (target == -1 || !t)
                continue;
            if (sub_4A7CC0(u, t, u->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0) == 1)
                break;
            if (slot == 0)
                player_f4->sites_1658.Mark_567020(slot, target, 2);
            else
                player_f4->sites_1658.Mark_567020(slot, target, 5);
            target = -1;
        }
        if (target == -1)
            return 0;
    } else {
        int* p = ex;
        for (; n < 5; n++) {
            c = -1;
            target = player_f4->sites_1658.Pick_55EB60(slot, u, &a, &b, &c, ex, n);
            t = (RGE_Action_Object*)player_f4->Get_410F20(target);
            if (target == -1 || !t)
                return 0;
            if (sub_4A7CC0(u, t, u->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0)) {
                if (target < 0)
                    return 0;
                goto found;
            }
            if (slot == 0)
                player_f4->sites_1658.Mark_567020(slot, target, 2);
            else
                player_f4->sites_1658.Mark_567020(slot, target, 0xf);
            *p++ = target;
        }
        return 0;
    }
found:
    RGE_Static_Object* o = player_f4->Get_410F20(target);
    if (!o)
        return 0;
    list_108.RemoveValue(id);
    rec = AddRec_580950(id);
    if (!rec)
        return 0;
    fce8[slot]++;
    list_cc8.AddUnique(id);
    rec->f4 = slot;
    int v = Rate_580B20(slot);
    if (a3 == 1)
        v = 10;
    else {
        if (((&this->f_1a8))[203] == 1) {
            short k = o->master_08->id_10;
            if (k == 0x32)
                v = 0x32;
            else if (k == 0x3b || slot == 0)
                v = (int)o->attribute_amount_held_44;
            else if (slot == 1)
                v = 0x4b;
            else if (slot == 3)
                v = 0x32;
            else if (slot == 2)
                v = 0x32;
        } else if (v < ((&this->f_1a8))[148])
            v = ((&this->f_1a8))[148];
        else if (v > ((&this->f_1a8))[149])
            v = ((&this->f_1a8))[149];
        if (fec8 == 1)
            v = 0x14;
    }
    rec->f8 = v;
    rec->fc = 0;
    ((T57CCA0Retask*)player_f4->retask_5278)->Gather_188(id, target, o->owner_0c->player_id, a, b);
    if (o->master_08->id_10 == 0x30)
        Send_580E70(id, ((&this->f_1a8))[204] - 1, target);
    if (o->master_08->id_10 == 0x32)
        ((T629C5CList*)((char*)player_f4 + 0x1748))->AddUnique(o->id_04);
#endif
    return 1;
}

// 0x57D2A0 — remember the unit and send it to its located tile (or nowhere).
MATCH_FUNC(0x57D2A0)
int TribeTacticalAIModule::Mark_57D2A0(int id, int flag)
{
    list_cc8.AddUnique(id);
    int xy[2];
    if (Locate_5806B0(id, xy) == 1)
        return Send_57D520(id, (float)xy[0], (float)xy[1], flag);
    else
        return Send_57D520(id, -1.0f, -1.0f, flag);
}

// 0x57D3D0 — as 0x57D2A0 with a fallback point; flag = unit already in +0xF8.
MATCH_FUNC(0x57D3D0)
void TribeTacticalAIModule::Mark_57D3D0(int id, float x, float y)
{
    list_cc8.AddUnique(id);
    int found = 0;
    for (int k = 0; k < list_f8.count && k < list_f8.cap; k++) {
        if (list_f8.data[k] == id) {
            found = 1;
            break;
        }
    }
    int xy[2];
    if (Locate_5806B0(id, xy) == 1)
        Send_57D520(id, (float)xy[0], (float)xy[1], found);
    else
        Send_57D520(id, x, y, found);
}

// 0x57D520 — remember the unit (and, with flag 1, list it in +0x108 and drop
// its tracked record), then queue order 0x2C1 to (x, y).
MATCH_FUNC(0x57D520)
int TribeTacticalAIModule::Send_57D520(int id, float x, float y, int flag)
{
    list_cc8.AddUnique(id);
    if (flag == 1) {
        if (!list_108.Contains(id))
            list_108.AddUnique(id);
        RemoveRec_580A20(id);
    }
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c1, -1, -1, x, y, -1.0f, 1.0f, 1, 0, 1);
    return 1;
}

// 0x57D730 — list the unit in +0xCC8 and hand it to the retask object
// (+0x188) with (b, x, y).
MATCH_FUNC(0x57D730)
int TribeTacticalAIModule::Assign_57D730(int id, int b, float x, float y)
{
    RGE_Static_Object* o = player_f4->Get_410F20(id);
    if (id == -1 || !o)
        return 0;
    list_cc8.AddUnique(id);
    ((T57C4D0Retask*)(T629C5CRetask*)player_f4->retask_5278)->Assign_188(id, b, 0, x, y);
    return 1;
}

// 2026-12-21 wave 3: ralog: the cap+32 temp has own ecx-2 / ebx-1 here but only ebx-1 in the matched
// 0x57DAC0 (same header AddUnique gives blk 3 here); 16 Grow spellings scripted (best 3), arm/percent forms no change.
WIP_FUNC(0x57D850)
int TribeTacticalAIModule::Order_57D850(int id, float x, float y, int target, int owner, int a, int b,
                             int c, int d, int e)
{
#ifndef MATCHED_NATIVE
    if (id != -1) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
        if (o && o->Get_52BDA0()) {
            T57D850Pt* p = (T57D850Pt*)a;
            if (p && b > 0) {
                for (int i = 0; i < b; i++, p++)
                    Mark_580640(id, (char)(int)p->x, (char)(int)p->y);
            }
            if (target != -1) {
                T629C5CUnit* t = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(target);
                if (!t)
                    goto fail;
                RGE_Static_Object* busy = o->ActionTarget_408A90();
                int act = 0;
                if (o->Get_52BDA0())
                    act = o->Get_52BDA0()->Id_412BD0();
                if ((!busy || !d) && act != 0x2db) {
                    player_f4->info_f0->Order_30(player_f4->info_f0->id_9c, id, 0x2bc, t->id_04, t->owner_0c->player_id, t->world_x_38,
                                t->world_y_alias_3c, 1.0f, o->F_474800(), 1, 0, e);
                }
            } else {
                float dd = o->Dist_52B510(x, y, 1.0f);
                Order_57BED0(id, x, y, 1.0f, Percent_57DE20(dd));
            }
            AddU_57D850(list_cc8, id);
            return 1;
        }
    }
fail:
#endif
    return 0;
}

// 0x57DAC0 — list the unit in +0xCC8 and queue order 0x2CD on target.
MATCH_FUNC(0x57DAC0)
int TribeTacticalAIModule::Order_57DAC0(int id, int target)
{
    if (id == -1)
        return 0;
    list_cc8.AddUnique(id);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2cd, target, w->id_9c, -1.0f, -1.0f, -1.0f, 1.0f, 1, 0, 100);
    return 1;
}

// 0x57DBE0 — list the unit in +0xCC8 and queue order 0x2CA to (x, y) with
// its distance percentage (0x57DE20).
MATCH_FUNC(0x57DBE0)
int TribeTacticalAIModule::Order_57DBE0(int id, float x, float y)
{
    RGE_Static_Object* o = player_f4->Get_410F20(id);
    if (id == -1 || !o)
        return 0;
    float dd = o->Dist_52B510(x, y, 1.0f);
    int pct = Percent_57DE20(dd);
    list_cc8.AddUnique(id);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2ca, -1, w->id_9c, x, y, 1.0f, 1.0f, 1, 0, pct);
    return 1;
}

// 0x57DD40 — forget a unit: drop it from +0x108 and its tracked record; a
// unit busy with action 0x261/0x265 also leaves its kind count (+0xCE8).
MATCH_FUNC(0x57DD40)
void TribeTacticalAIModule::Forget_57DD40(int id)
{
    list_108.RemoveValue(id);
    RemoveRec_580A20(id);
    T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (o && o->Get_52BDA0()
        && (o->Get_52BDA0()->Id_5BF820() == 0x261 || o->Get_52BDA0()->Id_5BF820() == 0x265)) {
        T629C5CRec* r = FindRec_580920(id);
        if (r)
            fce8[r->f4]--;
    }
}

// 0x57DE20 — sn[34] / d, capped at 99.
MATCH_FUNC(0x57DE20)
int TribeTacticalAIModule::Percent_57DE20(float d)
{
    int r = (int)(f230 / d);
    if (r > 99)
        r = 99;
    return r;
}

MATCH_FUNC(0x57DE40)
void TribeTacticalAIModule::Regroup_57DE40()
{
#ifndef MATCHED_NATIVE
    T57DE40List empty;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->count_f0 == 0)
            empty.Add(g->id_40);
    }
    int i;
    for (i = 0; i < empty.count; i++)
        Disband_57FCD0(empty.At(i));
    int n64 = CountGroups_5800F0(0x64, -1);
    int n65 = CountGroups_5800F0(0x65, -1);
    CountGroups_5800F0(0x6d, -1);
    Collect_57F7A0();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(0);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x6d;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    int want64 = 0;
    int want65 = CeilDiv_57E780(list_118.count, Sn(43));
    if (want65 > Sn(42))
        want65 = Sn(42);
    if (list_118.count - want65 * Sn(43) > 0) {
        want64 = CeilDiv3_57E780(list_118.count, want65 * Sn(43), Sn(16));
        if (want64 > Sn(36))
            want64 = Sn(36);
    }
    for (; n65 < want65; n65++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x65;
        g->count_f4 = Sn(43);
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
    }
    while (n65 > want65) {
        g = Find_57FDA0(-1, 0x65, 0, -1);
        if (!g) {
            g = Find_57FDA0(-1, 0x65, 1, -1);
            if (!g)
                break;
        }
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n65--;
    }
    for (; n64 < want64; n64++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        int size = rand_5FCA45() % (Sn(98) + 1) + Sn(16);
        if (size > Sn(26))
            size = Sn(26);
        g->type_48 = 0x64;
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
        g->count_f4 = size;
    }
    while (n64 > want64) {
        g = Find_57FDA0(-1, 0x64, -1, -1);
        if (!g)
            break;
        if ((g->flags_1a0.bits & g_629d04) > 0u)
            break;
        Disband_57FCD0(g->id_40);
        n64--;
    }
#endif
}

// 0x57E250 — refill the gather groups (0x65 first, then 0x64) up to their
// wanted size from the free candidates.
MATCH_FUNC(0x57E250)
void TribeTacticalAIModule::Assign_57E250()
{
#ifndef MATCHED_NATIVE
    Collect_57E4E0();
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x64 || g->type_48 == 0x65) && (g->sub_f8 == 0 || g->sub_f8 == 1))
            Gather_580240(g);
    }
    for (int pass = 0; pass <= 1; pass++) {
        for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
            if (pass == 0) {
                if (g->type_48 != 0x65)
                    continue;
            } else if (pass == 1) {
                if (g->type_48 != 0x64)
                    continue;
            }
            if (g->count_f0 >= g->count_f4)
                continue;
            if ((g->flags_1a0.bits & g_629d04) > 0u) {
                g->count_f4 = g->count_f0;
                continue;
            }
            if (g->f44 == 1)
                continue;
            Collect_57E4E0();
            if (g->type_48 == 0x65 && g->count_f4 == 1) {
                for (int k = 0; k < list_cb8.count; k++) {
                    T577D20Obj* o = (T577D20Obj*)player_f4->Get_410F20(list_cb8.At(k));
                    if (o && (o->type_8->id_10 == 0x1c0 || o->type_8->id_10 == 0x222)) {
                        g->AddUnit_570790(o->id_4);
                        list_cb8.RemoveValue(o->id_4);
                        break;
                    }
                }
                if (g->count_f0 > 0)
                    continue;
            }
            g_6670ac = 0;
            if (g->type_48 == 0x65)
                g_665660.Cluster_43F460((S440A20*)&list_cb8, g->count_f4, (float)Sn(230), 1, this);
            else
                g_665660.Cluster_43F460((S440A20*)&list_cb8, g->count_f4, (float)Sn(230), 0, this);
            int* ids = g_665660.Ids_43EC20(0);
            int cnt = g_665660.Count_43EC00(0);
            if (ids && cnt > 0) {
                for (int k = 0; k < cnt && k < g->count_f4; k++)
                    g->AddUnit_570790(ids[k]);
                g->count_f4 = g->count_f0;
            }
        }
    }
#endif
}

// 0x57E4E0 — rebuild +0xCB8 from the +0x118 candidates that exist, are not
// class 0x2B (nor 0x12 past age 2) and are in no group; returns the count.
// The world comes from the inline W573CC0() getter (fixes the load order).
MATCH_FUNC(0x57E4E0)
int TribeTacticalAIModule::Collect_57E4E0()
{
#ifndef MATCHED_NATIVE
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_118.count; i++) {
        T577D20Obj* o = (T577D20Obj*)W573CC0()->GetObject_5EA420(list_118.AtG(i));
        if (!o || o->type_8->cls_16 == 0x2b)
            continue;
        if (g_game_6645c4->Get9BE_4219E0() > 2 && o->type_8->cls_16 == 0x12)
            continue;
        if (FindGroup_5800B0(list_118.AtG(i)))
            continue;
        list_cb8.AddUniqueR(list_118.AtG(i));
        n++;
    }
    return n;
#else
    return 0;
#endif
}

// 0x57E780 — rebuild the 0x66..0x6A groups: disband empty 0x66/0x67 groups,
// make a 0x69 group per free +0x158 unit, a 0x6A group per free +0x168 unit
// and a 0x68 group (size sn[66] + 1) per free +0x178 unit, then grow/shrink
// the 0x66 groups to ceil(+0x148 count / sn[59]) (max sn[58]; a busy group
// stops the shrink) and the 0x67 groups to ceil(rest / sn[62]) (max sn[61]).
// The original reads +0xCB8 at the index the disband loop left behind (i),
// not at 0. 1634 bytes: 0x57EB00 is an interior block (the 0x68 pass).
// The per/per2/gid/n locals steer the scratch-register round robin.
MATCH_FUNC(0x57E780)
void TribeTacticalAIModule::Regroup_57E780()
{
#ifndef MATCHED_NATIVE
    T57DE40List empty;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if ((g->type_48 == 0x66 || g->type_48 == 0x67) && g->count_f0 == 0)
            empty.Add(g->id_40);
    }
    int i;
    for (i = 0; i < empty.count; i++)
        Disband_57FCD0(empty.At(i));
    int n66 = CountGroups_5800F0(0x66, -1);
    int n67 = CountGroups_5800F0(0x67, -1);
    CountGroups_5800F0(0x69, -1);
    CountGroups_5800F0(0x6a, -1);
    CountGroups_5800F0(0x68, -1);
    Collect_57F320();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x69;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    Collect_57F560();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x6a;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    Collect_57F9E0();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x68;
            int n = Sn(66) + 1;
            g->count_f4 = n;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    int want67 = 0;
    int want66 = CeilDiv_57E780(list_148.count, Sn(59));
    if (want66 > Sn(58))
        want66 = Sn(58);
    if (list_148.count - want66 * Sn(59) > 0) {
        want67 = CeilDiv3_57E780(list_148.count, want66 * Sn(59), Sn(62));
        if (want67 > Sn(61))
            want67 = Sn(61);
    }
    for (; n66 < want66; n66++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x66;
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
        int per = Sn(59);
        g->count_f4 = per;
    }
    while (n66 > want66) {
        g = Find_57FDA0(-1, 0x66, 0, -1);
        if (!g) {
            g = Find_57FDA0(-1, 0x66, 1, -1);
            if (!g)
                break;
        }
        if ((g->flags_1a0.bits & g_629d04) > 0u)
            break;
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n66--;
    }
    for (; n67 < want67; n67++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x67;
        int per2 = Sn(62);
        g->count_f4 = per2;
    }
    while (n67 > want67) {
        g = Find_57FDA0(-1, 0x67, -1, -1);
        if (!g)
            break;
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n67--;
    }
#endif
}

// 0x57EDF0 — refill the 0x66..0x68 groups up to their wanted size from the
// free +0x148 units (0x57F0E0): all of them when they fit, else the nearest
// to the group's target one at a time.
MATCH_FUNC(0x57EDF0)
void TribeTacticalAIModule::Fill_57EDF0()
{
    Collect_57F0E0();
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x66 || g->type_48 == 0x67) && (g->sub_f8 == 0 || g->sub_f8 == 1))
            Gather_580240(g);
    }
    for (int type = 0x66; type <= 0x68; type++) {
        for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
            if (g->type_48 != type || g->count_f0 >= g->count_f4)
                continue;
            if ((g->flags_1a0.bits & g_629d04) > 0u) {
                g->count_f4 = g->count_f0;
                continue;
            }
            int n = Collect_57F0E0();
            if (n <= g->count_f4 - g->count_f0) {
                for (int i = 0; i < list_cb8.count; i++)
                    g->AddUnit_570790(list_cb8.At(i));
                continue;
            }
            while (g->count_f0 < g->count_f4) {
                int best = -1;
                float bestd = 3.4028235e38f;
                for (int i = 0; i < list_cb8.count; i++) {
                    RGE_Static_Object* o = player_f4->Get_410F20(list_cb8.At(i));
                    if (!o)
                        continue;
                    float d = o->Dist_52B510(g->x_114, g->y_118, g->z_11c);
                    if (d < bestd) {
                        best = list_cb8.AtG(i);
                        bestd = d;
                    }
                }
                if (best == -1)
                    break;
                g->AddUnit_570790(best);
                list_cb8.RemoveValue(best);
            }
        }
    }
}

// 0x57F0E0 — rebuild +0xCB8 from the +0x148 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F0E0)
int TribeTacticalAIModule::Collect_57F0E0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_148.count; i++) {
        if (!FindGroup_5800B0(list_148.AtG(i))) {
            list_cb8.AddUnique(list_148.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F320 — rebuild +0xCB8 from the +0x158 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F320)
int TribeTacticalAIModule::Collect_57F320()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_158.count; i++) {
        if (!FindGroup_5800B0(list_158.AtG(i))) {
            list_cb8.AddUnique(list_158.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F560 — rebuild +0xCB8 from the +0x168 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F560)
int TribeTacticalAIModule::Collect_57F560()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_168.count; i++) {
        if (!FindGroup_5800B0(list_168.AtG(i))) {
            list_cb8.AddUnique(list_168.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F7A0 — rebuild +0xCB8 from the +0x198 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F7A0)
int TribeTacticalAIModule::Collect_57F7A0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_198.count; i++) {
        if (!FindGroup_5800B0(list_198.AtG(i))) {
            list_cb8.AddUnique(list_198.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F9E0 — rebuild +0xCB8 from the +0x178 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F9E0)
int TribeTacticalAIModule::Collect_57F9E0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_178.count; i++) {
        if (!FindGroup_5800B0(list_178.AtG(i))) {
            list_cb8.AddUnique(list_178.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57FC20 — allocate a group and append it to the list; numbered groups get
// the next id.
MATCH_FUNC(0x57FC20)
T629C5CGroup* TribeTacticalAIModule::NewGroup_57FC20(int numbered)
{
#ifndef MATCHED_NATIVE
    T629C5CGroup* g = new T629C5CGroup;
    if (!g)
        return 0;
    g->next_38 = &groups_a1c;
    T629C5CGroup* tail = groups_a1c.prev_3c;
    g->prev_3c = tail;
    tail->next_38 = g;
    groups_a1c.prev_3c = g;
    if (numbered == 1) {
        int id = next_group_id_c74;
        next_group_id_c74 = id + 1;
        g->id_40 = id;
        group_count_c78++;
    }
    return g;
#else
    return 0;
#endif
}

// 0x57FCD0 — unlink and delete the group with this id.
MATCH_FUNC(0x57FCD0)
int TribeTacticalAIModule::Disband_57FCD0(int id)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->id_40 == id) {
            g->prev_3c->next_38 = g->next_38;
            g->next_38->prev_3c = g->prev_3c;
            if (g)
                ((T57FCD0Del*)g)->Delete(1);
            group_count_c78--;
            return 1;
        }
    }
#endif
    return 0;
}

// 0x57FD30 — unlink and delete every group of a type (-1 = all).
MATCH_FUNC(0x57FD30)
int TribeTacticalAIModule::DisbandType_57FD30(int type)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->type_48 == type || type == -1) {
            g->prev_3c->next_38 = g->next_38;
            g->next_38->prev_3c = g->prev_3c;
            T629C5CGroup* p = g->prev_3c;
            ((T57FCD0Del*)g)->Delete(1);
            group_count_c78--;
            g = p;
        }
    }
#endif
    return 1;
}

// 0x57FDA0 — first group matching id/type/task/subtask (-1 = any).
MATCH_FUNC(0x57FDA0)
T629C5CGroup* TribeTacticalAIModule::Find_57FDA0(int a, int type, int b, int c)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if ((a == -1 || g->id_40 == a) && (type == -1 || g->type_48 == type)
            && (b == -1 || g->sub_f8 == b) && (c == -1 || g->f_fc == c))
            return g;
    }
#endif
    return 0;
}

MATCH_FUNC(0x57FE10)
S57BAC0Node* S57BAC0::Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side)
{
    S57BAC0Node* best = 0;
    int bestd = -1;
    for (S57BAC0Node* n = head.next; n != &head; n = n->next) {
        if (!n)
            break;
        if (type != -1 && n->type_48 != type)
            continue;
        if (owner != -1 && n->owner_f8 != owner)
            continue;
        if (type == 0x68) {
            int ok = 1;
            for (S57BAC0Node* m = head.next; m != &head && m && ok; m = m->next)
                if (m->f128 == n->f40)
                    ok = 0;
            if (!ok)
                continue;
        }
        if (side != -1) {
            S57BAC0Obj* o = player_f4->Get_410F20(n->Id_570AA0(0));
            if (!o)
                continue;
            if (o->Side_52BEA0() != side)
                continue;
        }
        int dy = pt->y - (int)n->y_118;
        int dx = pt->x - (int)n->x_114;
        int d = (int)sqrt((double)(dx * dx + dy * dy));
        if ((d < maxd && bestd == -1) || maxd == -1 || d < bestd) {
            best = n;
            bestd = d;
        }
    }
    return best;
}

MATCH_FUNC(0x57FF60)
T629C5CGroup* TribeTacticalAIModule::Nearest_57FF60(int type, int maxd, int* pt)
{
    T629C5CGroup* best = 0;
    int bestd = -1;
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (type != -1 && g->type_48 != type)
            continue;
        if (g->count_f4 > g->count_f0)
            continue;
        if (!g->Check_571540(this, player_f4))
            continue;
        if (!((g_629cf8 & g->flags_1a0.bits) > 0u))
            continue;
        int dy = pt[1] - (int)g->y_118;
        int dx = pt[0] - (int)g->x_114;
        int d = (int)sqrt((double)(dx * dx + dy * dy));
        if ((d < maxd && bestd == -1) || d < bestd) {
            best = g;
            bestd = d;
        }
    }
#endif
    return best;
}

// TribeTacticalAIModule (AI +0x40E4 object) unit-group methods.
MATCH_FUNC(0x580060)
int TribeTacticalAIModule::RemoveUnit_580060(int unit)
{
    T629C5CGroup* g = FindGroup_5800B0(unit);
    if (!g)
        return 0;
    int r = g->Remove_5707E0(unit);
    if (g->count_f0 == 0)
        Disband_57FCD0(g->id_40);
    return r;
}

MATCH_FUNC(0x5800B0)
T629C5CGroup* TribeTacticalAIModule::FindGroup_5800B0(int unit)
{
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->Has_570A70(unit) == 1)
            return g;
    }
    return 0;
}

MATCH_FUNC(0x5800F0)
int TribeTacticalAIModule::CountGroups_5800F0(int type, int sub)
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((type == -1 || g->type_48 == type) && (sub == -1 || g->sub_f8 == sub))
            n++;
    }
    return n;
}

MATCH_FUNC(0x580140)
int TribeTacticalAIModule::SumGroupUnits_580140(int type)
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (type == -1 || g->type_48 == type)
            n += g->count_f0;
    }
    return n;
}

MATCH_FUNC(0x580180)
int __stdcall sub_580180(int a1)
{
    return sub_5800B0(a1) != 0;
}

// 0x5801A0 — site count (+0x1658, 0x55F0E0) for the first id of list +0xC98.
MATCH_FUNC(0x5801A0)
int TribeTacticalAIModule::SiteCount_5801A0()
{
    return player_f4->sites_1658.Count_55F0E0(-1, list_c98.AtG(0));
}

// 0x580240 — move the group target onto its first live unit's position.
MATCH_FUNC(0x580240)
int TribeTacticalAIModule::Gather_580240(T629C5CGroup* g)
{
    RGE_Static_Object* o = player_f4->Get_410F20(g->NthUnit_570AA0(0));
    if (!o)
        return 0;
    SetGroupTarget(g, o->world_x_38, o->world_y_3c, o->world_z_40);
    return 1;
}

MATCH_FUNC(0x580290)
void TribeTacticalAIModule::Paint_580290(C_vt620BF8* map)
{
    T629C5CGroup* g;
    float h;
    struct { int lo[2]; int hi[2]; } q;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->x_114 == -1.0f)
            continue;
        int r = player_f4->sites_1658.Radius_564E80(GroupF4_580290(g));
        h = (float)(r / 2);
        q.hi[0] = (int)(g->x_114 - h);
        q.hi[1] = (int)(g->y_118 - h);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        q.lo[0] = (int)(h + g->x_114);
        q.lo[1] = (int)(h + g->y_118);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        ((T580290Map*)map)->FillRect_473710(q.hi[0], q.hi[1], q.lo[0], q.lo[1], 0xff);
        h = (float)r;
        q.hi[0] = (int)(g->x_114 - h);
        q.hi[1] = (int)(g->y_118 - h);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        q.lo[0] = (int)(h + g->x_114);
        q.lo[1] = (int)(h + g->y_118);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        ((T580290Map*)map)->Decay_4739A0(q.hi[0], q.hi[1], q.lo[0], q.lo[1], 10);
    }
    for (int i = 0; i < list_128.count; i++) {
        RGE_Static_Object* o = player_f4->Get_410F20(list_128.AtG(i));
        if (!o)
            continue;
        q.lo[0] = (int)o->world_x_38;
        q.lo[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.lo);
        q.hi[0] = (int)o->world_x_38;
        q.hi[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.hi);
        ((T580290Map*)map)->FillRect_473710(q.lo[0], q.lo[1], q.hi[0], q.hi[1], 0xff);
        h = (float)player_f4->sites_1658.Radius_564E80(1);
        q.lo[0] = (int)(o->world_x_38 - h);
        q.lo[1] = (int)(o->world_y_3c - h);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        q.hi[0] = (int)(h + o->world_x_38);
        q.hi[1] = (int)(h + o->world_y_3c);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        ((T580290Map*)map)->Decay_4739A0(q.lo[0], q.lo[1], q.hi[0], q.hi[1], 10);
    }
}

// 0x580640 — mark tile (x, y) for id through the info object's slot +0x44
// (3-byte tile record built in the dead x parameter's home).
MATCH_FUNC(0x580640)
void TribeTacticalAIModule::Mark_580640(int id, char x, char y)
{
    struct { char x, y, flag; } t;
    t.x = x;
    t.y = y;
    t.flag = 1;
    player_f4->info_f0->Mark_44(id, &t, 1);
}

MATCH_FUNC(0x580680)
void TribeTacticalAIModule::M_580680(int id)
{
    if (fd08 != 1) {
        if (f3c0 == 0 || f3c0 == id)
            fd08 = 1;
    }
}

WIP_FUNC(0x5806B0)
int TribeTacticalAIModule::Locate_5806B0(int id, int* xy)
{
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u)
        return 0;
    char c = u->Sound_52BEA0();
    RGE_Static_Object* m = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    int by = -1;
    int bx = -1;
    float best = -1.0f;
    if (m) {
        for (int r = 10; r < 25; r += 5) {
            for (int d = 0; d < 8; d++) {
                xy[0] = (int)m->world_x_38;
                xy[1] = (int)m->world_y_3c;
                switch (d) {
                case 0:
                    xy[0] -= r;
                    xy[1] -= r;
                    break;
                case 1:
                    xy[1] -= r;
                    break;
                case 2:
                    xy[0] += r;
                    xy[1] -= r;
                    break;
                case 3:
                    xy[0] += r;
                    break;
                case 4:
                    xy[0] += r;
                    xy[1] += r;
                    break;
                case 5:
                    xy[1] += r;
                    break;
                case 6:
                    xy[0] -= r;
                    xy[1] += r;
                    break;
                case 7:
                    xy[0] -= r;
                    break;
                }
                if (xy[0] >= 0 && xy[1] >= 0 && xy[0] < player_f4->sites_1658.Width_55F910()
                    && xy[1] < player_f4->sites_1658.Height_55F940()
                    && PlayerF4_5806B0(this)->sites_1658.IsSet_55EAD0(xy[0], xy[1]) != 1
                    && c == u->Sound_52BDB0(xy[0], xy[1])) {
                    float dist = m->Dist_52B510((float)xy[0], (float)xy[1], m->world_z_40);
                    if (best == -1.0f || dist < best) {
                        best = dist;
                        bx = xy[0];
                        by = xy[1];
                    }
                }
            }
        }
        if (best != -1.0f) {
            xy[0] = bx;
            xy[1] = by;
            player_f4->sites_1658.Clear_55EB20(bx, by);
            return 1;
        }
    }
    return player_f4->sites_1658.Place_565B80(id, xy) != 0;
}

// 0x580920 — scan the +0x564 table of 0x18-byte strategic-number records for
// the id at +0x00; 0x32 entries; return the record pointer or null.
MATCH_FUNC(0x580920)
TB5Rec40E4* TB5View40E4::FindSN_580920(int id)
{
    for (int i = 0; i < 0x32; ++i) {
        if (rec_564[i].id_00 == id)
            return &rec_564[i];
    }
    return 0;
}

MATCH_FUNC(0x580950)
T629C5CRec* TribeTacticalAIModule::AddRec_580950(int id)
{
    if (id == -1) {
        ((Log0Fn_629C5C)sub_411630)(this, "ERROR adding gatherer id -1.");
        return 0;
    }
    int freeIdx = -1;
    int i;
    for (i = 0; i < 50; i++) {
        if (recs_564[i].id == -1 && freeIdx == -1)
            freeIdx = i;
        else if (recs_564[i].id == id)
            return &recs_564[i];
    }
    if (freeIdx == -1)
        return 0;
    recs_564[freeIdx].id = id;
    recs_564[freeIdx].f10 = -1;
    recs_564[freeIdx].time_14 = 0;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (u && u->ActionTarget_408A90())
        recs_564[freeIdx].time_14 = timeGetTime();
    recCount_a14++;
    return &recs_564[freeIdx];
}

MATCH_FUNC(0x580A20)
int TribeTacticalAIModule::RemoveRec_580A20(int id)
{
    if (id == -1) {
        ((Log0Fn_629C5C)sub_411630)(this, "ERROR removing gatherer id -1.");
        return 0;
    }
    int i;
    for (i = 0; i < 50; i++) {
        if (recs_564[i].id == id) {
            recs_564[i].id = -1;
            recs_564[i].f4 = -1;
            recs_564[i].f8 = -1;
            recs_564[i].fc = -1;
            recs_564[i].f10 = -1;
            recCount_a14--;
            for (; i < 49; i++) {
                if (recs_564[i + 1].id == -1)
                    break;
                recs_564[i].id = recs_564[i + 1].id;
                recs_564[i].f4 = recs_564[i + 1].f4;
                recs_564[i].f8 = recs_564[i + 1].f8;
                recs_564[i].fc = recs_564[i + 1].fc;
                recs_564[i].f10 = recs_564[i + 1].f10;
                recs_564[i + 1].id = -1;
                recs_564[i + 1].f4 = -1;
                recs_564[i + 1].f8 = -1;
                recs_564[i + 1].fc = -1;
                recs_564[i + 1].f10 = -1;
            }
            return 1;
        }
    }
    return 0;
}

// 0x580AF0 — 1 when a2 is one of the 50 tracked records' ids (+0x564,
// stride 0x18).
MATCH_FUNC(0x580AF0)
int TribeTacticalAIModule::IsTracked_580AF0(int a2)
{
    int result = 0;
    int* p = (int*)((char*)this + 0x564);
    while (result < 50) {
        if (*p == a2)
            return 1;
        ++result;
        p += 6;
    }
    return 0;
}
