// rge_animated_object.cpp: TU036 of the original link order (0x419FA0-0x41A420), low confidence; name: inferred: core vt:0x61DA40 RGE_Animated_Object.
// Classes: vt:0x61DA40
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_41A150.cpp, Source/app/C_vt61CE24.cpp, Source/app/C_vt61DA40.cpp, Source/app/free_app.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61DA40.cpp
#include "app/C_vt61CE24.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt61DA40.hpp"

extern float g_61dd2c;

#ifndef MATCHED_NATIVE
// 0x419FA0 — constructor: base 0x526890(a1..a5, 0), then this class's vtable
// (0x61DA40); a6 != 0 also runs the 0x41A210 setup with a1..a5. A real C++
// ctor (EH state 0 after the base); the base dtor is non-virtual so no
// deleting-dtor COMDAT shares the _419FA0 suffix.
class B419FA0 {
public:
    B419FA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B419FA0();
    virtual void V0();
};
class T_419FA0 : public B419FA0 {
public:
    T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_41A210(int a1, int a2, int a3, int a4, int a5);
};
#endif

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
#include "app/T_41A160.hpp"
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
#include "app/C_vt61DA40.hpp"   // folded: C_vt61DA40_InitUnit
#include "sim/C_vt627094.hpp"   // folded: C_vt61DA40_Init
#undef V41A210_S8

#ifndef MATCHED_NATIVE
// 0x41A280 — load: base 0x526FD0(fd, a2), object kind 0x14, then +0xA4.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
#endif

// 0x41A2C0 — slot +0x24 update override: base update 0x529640, then the
// state 3/4 transitions and the random retarget between owner ids +0x18/+0x1C.
// Helper view of the object with its vtable (the RGE_Animated_Object shape has none).
class C_vt61DA40_UpdTgt {
public:
    virtual void V_00(); virtual void V_04();
    virtual void Set_08(float a, float b);
    virtual void V_0C(); virtual void V_10(); virtual void V_14();
    virtual unsigned char Test_18(int id);
    virtual void V_1C(); virtual void V_20(); virtual void V_24();
    virtual unsigned char Test_28(int id);
};
struct C_vt61DA40_UpdOwner {
    char pad_00[0x18];
    int id_18;
    int id_1c;
    int field_20;
};
struct C_vt61DA40_UpdInner { char pad_00[0xa8]; float field_a8; };   // +0xA8 passed as dt to slot +0x08 (0x41A890 Update(float dt, float speed))
struct C_vt61DA40_UpdOuter { char pad_00[0x8c]; C_vt61DA40_UpdInner* field_8c; };

class C_vt61DA40_Upd {
public:
    virtual void V_00(); virtual void V_04(); virtual void V_08(); virtual void V_0C();
    virtual void V_10(); virtual void V_14(); virtual void V_18(); virtual void V_1C();
    virtual void V_20(); virtual void V_24(); virtual void V_28(); virtual void V_2C();
    virtual void V_30(); virtual void V_34(); virtual void V_38(); virtual void V_3C();
    virtual void Target_40(int id);
    virtual void V_44(); virtual void V_48(); virtual void V_4C(); virtual void V_50();
    virtual void V_54(); virtual void V_58(); virtual void V_5C(); virtual void V_60();
    virtual void SetState_64(int s);
};

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
#include "app/C_cluster_41A150.hpp"
#endif

#undef V41A210_S8

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "C_vt61D704.hpp"
#include "C_vt61D6C8.hpp"
#include "C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;

#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int HasActionType_4060B0(int a1);
};

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

extern float g_6611fc;

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World
struct T408A00Owner {
    char pad_00[0x8c];
    RGE_Game_World* world_8c;
};

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
extern double g_621d30;
extern float g_62117c;

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;

// 0x48CC70 — vtable +0x2F0: turn toward a unit / point. True when already
// facing it (delta within [c5a4, c588]). With no turn rate (type +0xD0) snap
// to it; else turn one facing step per rate interval of world time.
// Remaining diff (x87 scheduling only): snap path, the original stores +0xB8
// after the < 0 compare (fcom; fst) with no fxch; step path, it computes the
// step once before the d < 0 branch (fsubr/fadd [+0xB8]) and hoists the
// fld +0xB8 shared by the wrap arms. Tried: a double step local, a float
// temp for the snap value, field = field + c / c + field forms.
// W6-3: `double d` fixes the snap-path fxch and the step block shape but turns
// every d compare into `fcom qword` (original: dword), so d is a float the
// original keeps on the x87 stack; (c / n) * d order, float-global compares
// and a double step local before the branch did not close it either.
// W8 (float d): (c/n)*d, a separate d2 for the second Diff, a ternary
// `angle = d < 0 ? angle - c/n : angle + c/n` keep the fxch and the per-arm
// step; float/double step locals spill d to memory. Park.
struct T48CC70Gfx { char pad_00[0x60]; short field_60; };
struct T48CC70Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
extern float g_61c588;
extern float g_61c5a4;
extern float g_61e158;

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
extern float g_620b10;

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_0c)

#undef UNIT
#undef OWNER

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_object_manager_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map {
public:
    int Mark_49BCA0(RGE_Action_Object* u, char v);
    int Color_49C070(void* p);                          // 0x48D580
    void Set_49C270(unsigned char a, int* b, int c);    // 0x48D580
    void Set_49C2F0(unsigned char on, float v);         // 0x48D580
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     void** hits, int max, int p9, int p10, int p11);
    char pad_00[8];
    int w_08;                     // +0x08 map width
    int h_0c;                     // +0x0C map height
    char pad_10[0x1c - 0x10];
    unsigned int** rows_1c;       // +0x1C per-tile visibility bits
    char pad_20[0x1b8 - 0x20];
    class T48D8D0Obst* obst_1b8;  // +0x1B8 (0x48D8D0)
};
extern T48D550Map* g_object_manager_66db74;

// 0x48D580 — vtable +0x134: can this unit stand at (x, y)? The tile must be
// on the map and visible to the owner; then scan the obstruction map with
// the unit's radius (type +0x34), ignoring the unit itself.
// Remaining diff: the original loads the colour index (type +0x6E) before the
// owner chain +0x0C->+0x8C->+0x60; ours loads the chain first. Tried: a local
// int/short index, *(i + tab), an inline Get(i) on the table holder, an inline
// index getter on the type.
// Sweep 2: caching the player (`pl`) gives the original's registers (index in
// edx, chain in eax; 28 -> 24 diff lines) but VC6 then interleaves the two
// load chains; idx-first locals, inline Get on the owner, idx[tab], byte-
// offset forms and a cached type local do not separate them.
// W8 sched.sh: table chain prio 72 > index chain 70 (one load longer), so any
// source shape with the same IL loads the chain first; inline TabAt(idx, owner)
// is worse. Recommend park.
struct T48D580Owner { char pad_00[0x8c]; RGE_Game_World* f8c; };
extern int g_66dfd4;
extern int g_66e3f4;
extern void* g_66e380[];

// 0x48D680 — vtable +0x130: 0x48D580 with a caller-supplied ignore list
// (ids, n), else just the unit's owner.
// Remaining diff: same as 0x48D580 (the original loads the colour index
// before the owner chain); the rest matches.
// W8: not retried (scheduler priority, see 0x48D580). Park with 0x48D580.
extern int g_66dfcc;
#endif

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48DC00Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// Point list (TPtList_4A6E60, 0x34 bytes) used as path output.
class T48D8D0Pts {
public:
    T48D8D0Pts(int id);           // 0x4A6E60
    ~T48D8D0Pts();                // 0x4A6ED0
    void Len_4A70C0();            // 0x4A70C0 computes +0x18
    Vector3 GetAt_4A6EE0(int i);
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[0x18 - 0x10];
    float len_18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
};
class T48D8D0Obst {
public:
    void Set_494A80(int a1, int* ids, int n, int c);
    int Find_496480(float x0, float y0, float r, float x1, float y1, int id, float a2, int c,
                    T48D8D0Pts* pts, int z0, int a10, int z1, int z2, int one);
};
#include "ui/C_vt622368.hpp"   // folded: T48D8D0Owner
extern int g_66dfc0;

struct T48DA30Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
class T4A83B0Finder {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Action_Object* u, int a6, int a7,
                              int a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
extern T4A83B0Finder g_66FA50;

extern int g_73e28c;
extern int g_73e290;
extern int g_73e294;

#endif

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48E120Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.

struct T48E9F0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
struct T48EAE0Flags {
    unsigned int v;
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(int a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
class T48F990Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r, int target,
                              float* len, int a9, int a10, T48EAE0Pts* path, char a12);
};
extern T48F990Finder g_66fa50;
extern unsigned int g_6219b0;
extern int g_64d4dc;
extern int g_64d4e0;
extern int g_64d4e4;
extern float g_653268;
extern int g_66e3fc;
extern int g_66dfe4[128];
extern int g_66dbc0[256];
extern Vector3 g_66f630;
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((RGE_Game_World*)owner_0c->world_8c)
#define CLS48(o) (((RGE_Master_Static_Object*)(o)->master_08)->cls_16)
static inline RGE_Game_World* W48() { return g_game_6645c4->world_41C; }
#undef P48
#undef OW48
#undef CLS48
#endif

// Distance from the unit to a point (0x52B510) and the map size behind the
// owner (+0x0C -> +0x8C world -> +0x34 map).
struct T4926B0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

#include "sim/C_vt627844.hpp"

#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites

class TRIBE_Combat_Object;

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

// ---- from Source/app/C_cluster_41A150.cpp
#include "C_cluster_41A150.hpp"

// ---- from Source/app/free_app.cpp
// free_app — app-region free functions migrated from Source/simple.
// Sections keep their per-file order so shared class declarations stay ahead
// of every body in the same file. Preambles are carried only when the file's
// first marker lives in another module.
#include "app/C_vt61DA40.hpp"
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61DF78.hpp"   // basegame object at 0x6645C4

// Batch 18: verified leaf helpers promoted into readable classes.
// Each body starts from Source/autopilot/auto_*.c and is checked byte-for-byte
// against the reference executable with Scripts/match.py.

// Batch 19: verified leaf helpers written manually as class methods.
// Each body is a direct translation of Source/autopilot/auto_*.c, keeping the
// decompiler's arithmetic, operand order and control flow, with `self[N]`
// replaced by declared fields at the same byte offsets.

// 0x41A3E0 — thiscall forwarder to 0x52A7A0 with one stacked argument.
class T52A7A0 {
public:
    void SetType_52A7A0(int a1);
};

// 0x41A3B0 — helper call then three-argument call on the subobject at +0xa4.
#include "sim/C_vt627094.hpp"
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

#pragma intrinsic(memset, strcpy)

#include "app/S4116E0_4116E0.hpp"

#pragma function(memset, strcpy)

#pragma function(memset)
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x419FA0)
T_419FA0::T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B419FA0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_41A210(a1, a2, a3, a4, a5);
}
#endif

MATCH_FUNC(0x41A030)
void RGE_Animated_Object::M_41A030(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}

MATCH_FUNC(0x41A040)
int __stdcall RGE_Animated_Object::M_41A040(int a1, int a2, int a3, int a4, int* out)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    *out = 0;
    return -1;
}

MATCH_FUNC(0x41A050)
bool RGE_Animated_Object::M_41A050(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return false;
}

MATCH_FUNC(0x41A060)
int RGE_Animated_Object::Get_41A060(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return ((int)this->field_08);
}

MATCH_FUNC(0x41A070)
int RGE_Animated_Object::M_41A070(int a, int b, int c, int d, int e, int f, int g,
                         int h, int i)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g;
    (void)h; (void)i;
    return 0;
}

MATCH_FUNC(0x41A080)
int RGE_Animated_Object::M_41A080(int a, int b, int c, int d, int e, int f, int g,
                         int h, int i, int j, int k, int l)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g;
    (void)h; (void)i; (void)j; (void)k; (void)l;
    return 0;
}

MATCH_FUNC(0x41A090)
float RGE_Animated_Object::Get_41A090(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return g_61dd2c;
}

MATCH_FUNC(0x41A0A0)
float RGE_Action_Object::Get_41A0A0(float a, float b, float c, float d)
{
    (void)a; (void)b; (void)c; (void)d;
    return g_61c584;
}

MATCH_FUNC(0x41A0B0)
int RGE_Animated_Object::M_41A0B0()
{
    return 0x7fffffff;
}

MATCH_FUNC(0x41A0C0)
int RGE_Animated_Object::M_41A0C0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return -1;
}

MATCH_FUNC(0x41A0D0)
S41A0D0Triple RGE_Animated_Object::M_41A0D0(int a2, int a3)
{
    (void)a2;
    (void)a3;
    S41A0D0Triple t(0.0f, 0.0f, 0.0f);
    return t;
}

MATCH_FUNC(0x41A110)
S41A0D0Triple RGE_Animated_Object::M_41A110()
{
    S41A0D0Triple t(0.0f, 0.0f, 0.0f);
    return t;
}

MATCH_FUNC(0x41A150)
void C_cluster_41A150::M_41A150()
{
    ((T526980*)this)->Init_526980();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41A160)
T_41A160::T_41A160(int fd, int a2, int a3)
    : B41A160(fd, a2, 0)
{
    if (a3)
        Load_41A280(fd, a2);
}
#endif

#ifndef MATCHED_NATIVE
// 0x41A1D0 — copy-ctor style init: base 0x526B00(a1..a5), clear +0xA4, then
// 0x52C190(0).
MATCH_FUNC(0x41A1D0)
void RGE_Animated_Object::Init_41A1D0(int a1, int a2, int a3, int a4, int a5)
{
    Reinit_526B00(a1, a2, a3, a4, a5);
    field_a4 = 0;
    SetSleep_52C190(0);
}
#endif

MATCH_FUNC(0x41A210)
int RGE_Animated_Object::Init_41A210(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
    Init_526E10(a1, a2, a3, a4, a5);
    field_4e = 0x14;
    field_a4 = 0;
    SetSleep_52C190(0);
    if (!field_18) {
        field_18 = (C_vt61DA40_UpdTgt*)((RGE_Static_Object*)this)->NewSprite_238();
        field_10 = 0;
        ((RGE_Static_Object*)this)->SetGraphic_52A380(((int)((RGE_Animated_Object*)field_08)->field_18));
    }
#endif
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41A280)
int RGE_Animated_Object::Load_41A280(int fd, int a2)
{
    Load_526FD0(fd, a2);
    field_4e = 0x14;
    sub_4BE980(fd, &field_a4, 4);
    return 1;
}
#endif

MATCH_FUNC(0x41A2C0)
unsigned char RGE_Animated_Object::Update_41A2C0()
{
#ifndef MATCHED_NATIVE
    unsigned char r = Update_529640();
    switch (state_48) {
    case 4:
        if (!field_18->Test_18((int)field_10)) {
            state_48 = 5;
            field_a4 = 0;
        }
        break;
    case 3:
        if (field_08->field_20 == 0)
            ((C_vt61DA40_Upd*)this)->SetState_64(5);
        else
            ((C_vt61DA40_Upd*)this)->SetState_64(4);
        break;
    }
    field_18->Set_08(((C_vt61DA40_UpdOuter*)field_0c)->field_8c->field_a8, field_a4);
    if (field_08->id_1c) {
        if ((int)field_10 == field_08->id_18) {
            if (field_18->Test_28((int)field_10) && rand_5FCA45() > 0x3fff) {
                ((C_vt61DA40_Upd*)this)->Target_40(field_08->id_1c);
                return r;
            }
        } else if ((int)field_10 == field_08->id_1c) {
            if (field_18->Test_28((int)field_10) && rand_5FCA45() > 0x3fff)
                ((C_vt61DA40_Upd*)this)->Target_40(field_08->id_18);
        }
    }
    return r;
#else
    return 0;
#endif
}

MATCH_FUNC(0x41A3B0)
void RGE_Animated_Object::Save_41A3B0(int a1)
{
    ((RGE_Static_Object*)this)->Save_529B90(a1);
    sub_4BEBD0(a1, (char*)this + 0xa4, 4);
}

MATCH_FUNC(0x41A3E0)
void RGE_Animated_Object::SetType_41A3E0(int a1)
{
    ((T52A7A0*)this)->SetType_52A7A0(a1);
}

// 0x41A3F0 — vtable +0xCC: forward to the base slot body 0x52B400.
MATCH_FUNC(0x41A3F0)
void RGE_Animated_Object::AddWorker_41A3F0(int a, int b, int c)
{
#ifndef MATCHED_NATIVE
    AddWorker_52B400(a, b, c);
#endif
}

MATCH_FUNC(0x41A410)
char RGE_Action_Object::Dec_41A410(RGE_Static_Object* worker)
{
    (void)worker;
    unsigned char result = this->worker_num_4f;
    if (result > 0) {
        result = --result;
        this->worker_num_4f = result;
    }
    return (char)result;
}
