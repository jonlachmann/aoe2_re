// diplomacyaimodule.cpp: TU020 of the original link order (0x40CA70-0x40D370), low confidence; name: inferred: core vt:0x61D460 DiplomacyAIModule.
// Classes: vt:0x61D460
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/app/C_vt61D460.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D460.cpp
// DiplomacyAIModule — "Diplomacy AI" module (0x40CA70..0x40D320).
#include "C_vt61D460.hpp"

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// 0x40CAF0 — load ctor: AI module base (name, 0x3EB, player), then the ten
// +0xF4 / +0x11C / +0x144 entries from the save file.
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class B40CAF0 {
public:
    B40CAF0(char* name, int id, int player, int a4);   // 0x411450
    ~B40CAF0();                                        // 0x4114F0
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class T_40CAF0 : public B40CAF0 {
public:
    void* player_f0;              // +0xF0
    int field_f4[10];             // +0xF4
    int field_11c[10];            // +0x11C
    unsigned char field_144[10];  // +0x144
    T_40CAF0(int player, int fd);
};
#endif

// 0x40CC70 — slot +0x3C: write the ten +0xF4 / +0x11C / +0x144 entries.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);

// 0x40D320 — player record p (1..count-1) answers its slot +0x1C for this
// player's number.
#include "ui/C_vt622368.hpp"   // folded: V40D320Rec

#undef COUNT_61D460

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

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.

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

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CA70)
DiplomacyAIModule* DiplomacyAIModule::Init_40CA70(int a1, int a2)
{
    this->Init_411450((char*)0x64d2ec, 0x3eb, a2, a1);
    this->vtbl_00 = (void*)0x61d460;
    this->player_f0 = 0;
    for (int i = 0; i <= 9; i++)
    {
        this->field_f4[i] = 0x31;
        this->field_11c[i] = 0x31;
        this->field_144[i] = 1;
    }
    return this;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CAD0)
DiplomacyAIModule* DiplomacyAIModule::D_40CAD0(int flags)
{
    Dtor_40CBA0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40CAF0)
T_40CAF0::T_40CAF0(int player, int fd) : B40CAF0((char*)0x64d2ec, 0x3eb, player, 0)
{
    this->player_f0 = 0;
    this->vtbl_00 = (void*)0x61d460;
    for (int i = 0; i < 10; i++) {
        sub_4BE980(fd, &this->field_f4[i], 4);
        sub_4BE980(fd, &this->field_11c[i], 4);
        sub_4BE980(fd, &this->field_144[i], 1);
    }
}
#endif
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40CBA0 — destructor body: vtable 0x61D460, drop the player, then the AI
// module base destructor 0x4114F0.
MATCH_FUNC(0x40CBA0)
void DiplomacyAIModule::Dtor_40CBA0()
{
    this->vtbl_00 = (void*)0x61d460;
    this->player_f0 = 0;
    Dtor_4114F0();
}
#undef COUNT_61D460

MATCH_FUNC(0x40CBC0)
void S40SetBulk::SetInt_40CBC0(int v)
{
    *(int*)((char*)this + 0xf0) = v;
}

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40CBD0 — for every other player: start (kind 0) or end (kind 2) the
// relation when the 0x40D2D0 / 0x40D320 tests disagree.
MATCH_FUNC(0x40CBD0)
int DiplomacyAIModule::M_40CBD0(int a1)
{
    for (int i = 1; i < COUNT_61D460; i++) {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (M_40D2D0(i) && !M_40D320(i))
            Add_40CD50(i, 0, 1);
        if (!M_40D2D0(i) && M_40D320(i))
            Add_40CD50(i, 2, 1);
    }
    return 1;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CC70)
int DiplomacyAIModule::Save_40CC70(int fd)
{
    for (int i = 0; i < 10; i++) {
        sub_4BEBD0(fd, &this->field_f4[i], 4);
        sub_4BEBD0(fd, &this->field_11c[i], 4);
        sub_4BEBD0(fd, &this->field_144[i], 1);
    }
    return 1;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CCC0)
int DiplomacyAIModule::Get_40CCC0(int p, int kind)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2:
            return this->field_11c[p];
        case 1:
        {
            int d1 = 0x31 - this->field_f4[p];
            if (d1 < 0)
                d1 = -d1;
            int d2 = 0x31 - this->field_11c[p];
            if (d2 < 0)
                d2 = -d2;
            int r = 100 - d2 - d1;
            if (r < 0)
                r = 0;
            return r;
        }
        case 0:
            return this->field_f4[p];
        }
    }
    return -1;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40CD50 — 0x40CE70 with v added to the current entry.
MATCH_FUNC(0x40CD50)
void DiplomacyAIModule::Add_40CD50(int p, int kind, int d)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2: {
            int v = this->field_11c[p] += d;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 100)
                    this->field_11c[p] = 100;
            }
            else
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 0x30)
                    this->field_11c[p] = 0x30;
            }
            break;
        }
        case 0: {
            int v = this->field_f4[p] += d;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_f4[p] = 0;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            else
            {
                if (v < 0x32)
                    this->field_f4[p] = 0x32;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            break;
        }
        }
    }
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CE70)
void DiplomacyAIModule::Set_40CE70(int p, int kind, int v)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2:
            this->field_11c[p] = v;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 100)
                    this->field_11c[p] = 100;
            }
            else
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 0x30)
                    this->field_11c[p] = 0x30;
            }
            break;
        case 0:
            this->field_f4[p] = v;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_f4[p] = 0;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            else
            {
                if (v < 0x32)
                    this->field_f4[p] = 0x32;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            break;
        }
    }
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40CF70)
int DiplomacyAIModule::M_40CF70(int p)
{
    if (p > 0 && p < COUNT_61D460 && this->field_144[p] == 1)
        return 1;
    return 0;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40CFB0 — set the +0x144 per-player flag when the player index is in
// range (callers pass the module at AI +0x1348). Kept on its raw view.
MATCH_FUNC(0x40CFB0)
int DiplomacyAIModule::Set_40CFB0(int index, unsigned char value)
{
    int result = index;
    if (index > 0 && index < this->player_f0->world_f0->scen_8c->count_48)
        this->field_144[index] = value;
    return result;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40CFE0 — 0x40D030 with the player's +0x48 values 0x7C, 0x80, 0xBC, 0xC3.
// Natural repeated `this->player_f0` reads: VC6 CSEs the pointer into esi, spills
// the dead copy into the pushed ecx slot and alternates the vptr loads edx/eax
// exactly like the original. A cached `p` local dropped the spill (80 vs 77).
MATCH_FUNC(0x40CFE0)
int DiplomacyAIModule::M_40CFE0()
{
    return M_40D030(this->player_f0->V_48(0x7c), this->player_f0->V_48(0x80),
                    this->player_f0->V_48(0xbc), this->player_f0->V_48(0xc3));
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40D030)
int DiplomacyAIModule::M_40D030(int a1, int a2, int a3, int a4)
{
    int bestIdx = -1;
    int bestVal = -1;
    for (int i = 1; i < COUNT_61D460; i++)
    {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (this->player_f0->world_f0->scen_8c->players_4c[i]->field_a2 == 2)
            continue;
        if (a1 > 0 && a2 == i && M_40D2D0(i))
            continue;
        if (M_40D2D0(i) == 1)
            continue;
        if (M_40D280(i) == 1)
            continue;
        if (!this->player_f0->V_58(i))
            continue;
        int v = this->player_f0->world_f0->scen_8c->players_4c[i]->field_84->Get_4A2060();
        int s = this->field_f4[i];
        if (a4 > 1)
        {
            if (a3 == 1)
                s += v / a4;
            else
                s -= v / a4;
        }
        if (s > bestVal)
        {
            bestIdx = i;
            bestVal = s;
        }
    }
    return bestIdx;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40D160)
int DiplomacyAIModule::M_40D160(int a1, int a2)
{
    int bestIdx = -1;
    int bestVal = -1;
    for (int i = 1; i < COUNT_61D460; i++)
    {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (this->player_f0->world_f0->scen_8c->players_4c[i]->field_a2 == 2)
            continue;
        if (a1 > 0 && a2 == i && M_40D230(i))
            continue;
        if (this->field_11c[i] > bestVal)
        {
            bestIdx = i;
            bestVal = this->field_11c[i];
        }
    }
    return bestIdx;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
// 0x40D230 — player p (1..count, not this player) has stance 3 in +0xD4.
MATCH_FUNC(0x40D230)
int DiplomacyAIModule::M_40D230(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p <= w->scen_8c->count_48 && p != w->field_9c && w->field_d4[p] == 3)
            return 1;
    }
    return 0;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40D280)
int DiplomacyAIModule::M_40D280(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p <= w->scen_8c->count_48 && p != w->field_9c && w->field_d4[p] == 1)
            return 1;
    }
    return 0;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40D2D0)
int DiplomacyAIModule::M_40D2D0(int p)
{
    W61D460* w = this->player_f0->world_f0;
    if (p == w->field_9c)
        return 1;
    if (p > 0 && p <= w->scen_8c->count_48 && w->field_d4[p] == 0)
        return 1;
    return 0;
}
#undef COUNT_61D460

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)
MATCH_FUNC(0x40D320)
int DiplomacyAIModule::M_40D320(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p < w->scen_8c->count_48)
        {
            RGE_Player* r = (RGE_Player*)w->scen_8c->players_4c[p];
            if (r && r->IsSelf_4AAEE0(w->field_9c))
                return 1;
        }
    }
    return 0;
}
#undef COUNT_61D460
