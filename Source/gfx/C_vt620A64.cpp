#include "ui/C_vt6218FC.hpp"
#include "C_vt620A64.hpp"

// 0x46AAD0 — test bit `bit` (0..31) of +0xAC via the 0x620958 mask table.
extern unsigned int g_620958[32];

// 0x46AB00 — set (on == 1) or clear bit `bit` (0..31) of +0xAC via the
// 0x620958 mask table.
extern unsigned int g_620958[32];

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td46ab90 {
public:
    void Other_46ab90();
};

class TUGOrder;
extern int __cdecl rand_5FCA45();

// --- 0x470DA0..0x4727D0: unit-group order helpers (batch 25) ---
#include "gfx/C_cluster_465B10.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
static inline RGE_Game_World* World() { return g_game_6645c4->world_41C; }
extern void* __cdecl sub_5F8F60(int n);

struct TUGVec {
    float x, y, z;
    TUGVec() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void Zero() { x = 0; y = 0; z = 0; }
};
struct TUGRec {
    int id_00;
    int field_04;
    int field_08;
    TUGVec a_0c;
    Vector3 b_18;
    TUGVec c_24;
    TUGRec() { Reset(); }
    void Reset()
    {
        id_00 = 0;
        field_04 = -1;
        field_08 = -1;
        a_0c.x = 0.0f; a_0c.y = 0.0f; a_0c.z = 0.0f;
        b_18.x = 0.0f; b_18.y = 0.0f; b_18.z = 0.0f;
        c_24.x = 0.0f; c_24.y = 0.0f; c_24.z = 0.0f;
    }
};

#ifndef MATCHED_NATIVE
// 0x46AB90 — destructor body: release every member still linked to the
// group (+0x78), stopping the ones that may rejoin and, for a whole-world
// group with an order, re-sending them at the order target (slot +0xA0);
// free the id / record / formation / +0x330 arrays, clear the event list
// (0x4727D0), then the +0x340 / +0x174 / +0x130 member dtors and the
// 0x488350 base dtor.
// local view: an EH dtor needs real member / base dtors.
// W8: the member test reads +0x78 through an inline getter (fixes eax/ecx for
// the compare), and the ids_D8 free after the loop goes through an `ids` local.
class B46AB90_488350 {
public:
    virtual void vslot_00();
    ~B46AB90_488350();            // 0x488350
    char pad_04[0x130 - 4];
};
struct M46AB90_4695B0 {
    ~M46AB90_4695B0();            // 0x4695B0 formation path list
    char pad_00[0x44];
};
struct M46AB90_46A280 {
    ~M46AB90_46A280();            // 0x46A280 per-rank groups
    char pad_00[0x1bc];
};
struct M46AB90_43F8C0 {
    ~M46AB90_43F8C0();            // 0x43F8C0 saved formation list
    char pad_00[0xc];
};
struct TUGEff46AB90 { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
class C_vt620A64_46AB90 : public B46AB90_488350 {
public:
    M46AB90_4695B0 path_130;      // +0x130
    M46AB90_46A280 ranks_174;     // +0x174
    char pad_330[0x340 - 0x330];
    M46AB90_43F8C0 saved_340;     // +0x340
    ~C_vt620A64_46AB90();
};
static inline int Grp46AB90(RGE_Action_Object* u) { return u->group_id_78; }
#endif

// 0x46AED0 — pick the group stance (+0xCC) as the most common member AI
// +0x169 mode (0..3, ties to the lower one), then store `stance` in every
// member's AI +0x190 vote; with a1 == 1 also push the picked stance (0x4174A0).
struct TUGAI169 {
    char pad_00[0x169];
    unsigned char mode_169;       // +0x169
};

// 0x46B270 — per-tick group update (slot +0xA8): steer and turn the group,
// re-lay the formation when members change, run the current order, then
// drive each member to its formation slot and age the per-unit records.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49B030.hpp"
#include "ui/C_cluster_46BF90.hpp"
#include <math.h>
extern RGE_Object_Manager* g_object_manager_66db74;
extern int g_66db5c;
extern int g_64d4d8;
extern unsigned char g_65e3c7;
extern unsigned char g_65e3c8;
extern int g_652bb8;
extern int g_66e3f4;
extern float g_620b10;
void Scan_48BAF0(RGE_Action_Object* obj, const Vector3& p0, const Vector3& p1, int* list, int count,
                 char draw, float scale);
static inline float Z46B270(const Vector3& v) { return v.z; }
// WIP: 284 instructions differ (was 330; permute: comm swap dir*3.0f, temps tmp1/tmp2 e.x and tmp3 second line, swapped SaveValues/flags bit clear, parens around field_39C, split reassigned i into i_s1; cleaned dead i_s1 init/restore and Step/pending parens; kept temps and field_39C paren for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0x54/0x50 = codegen: frame size; calls 1x5/1x4 = codegen: the permuter's float temps tmp1/tmp2 push e.x via push ecx + fstp [esp] instead of a dword push (same 6 DrawLine args, value-preserving); the fabs/angle test is the same compare with swapped operands
// guided search 2026-12-17: blk 274 -> 208 via arm 1 of the if at L565: copy 1 tail stmt(s) (L654) + goto
// 2026-12-21 wave 6 (208 -> 196): `int z` (the Layout out-parameter) declared at function scope
// (block-scope hoist sweep); the permuter's i_s1/tmp1/tmp2 are still gains (203..229 without).
// 2026-12-21 wave 6 (196 -> 170): ids_D8 in the Scan_48BAF0 arguments and the recs_DC store's base read
// through inline accessors (accgreedy, two sites).
static inline int* Ids46B270(RGE_Unit_Group* p) { return p->ids_D8; }
static inline TUGRec* Recs46B270(RGE_Unit_Group* p) { return p->recs_DC; }
#endif

#include "app/S48F970Get.hpp"   // T48F970: the folded 0x48F970 getter

// 0x46BC20 — with the debug group id matching (or -1), a live layout count,
// a formation object and mode not 3: zero list 3 (0x49F240), re-stack the
// group (0x468560), then draw a local copy of the heading +0x10 (Vector3)
// shifted by +0x04/+0xC as list 3, colour 0xFE (0x49F1C0).
// The x/z shift goes through an inline helper taking the copy by reference:
// that keeps pos x/z re-read for the draw call (a plain `p.x += pos_04[0]`
// CSEs them into stack temps).
#ifndef MATCHED_NATIVE
static inline void AddXZ46BC20(Vector3& p, const float* a) { p.x += a[0]; p.z += a[2]; }
#endif

// 0x46BCE0 — add member id (rank group arg a2): skip unknown / unranked
// units and existing members, grow the arrays (10 first, then doubling),
// move the unit out of its old group (+0x78, 0x46BE70), append it with a
// clean record, add it to the rank groups (0x46A300), track the largest
// doubled speed at +0x118 and raise mask bit 1 of +0xFC.
extern float __cdecl sub_465860(void* u);
extern int __cdecl sub_465770(void* unit, void* target);

extern unsigned int g_62096c;

// 0x46C130 — 0 when a member's master type is not one of 4, 0x3A, 0x15, 2,
// 0x14, 0x16, 0x35.
#include "ui/C_vt621200.hpp"   // folded: TUGMasterIds, TUGFoot, TUGMasterCls, TUGMasterSize, TUGMasterType

// 0x46C1B0 — nearest member to `pos` with 0x465770 rank `rank` (-1 any) vs
// the target (+0x34C), master +0x10 class `cls` (-1 any), not in `excl`.
extern int __cdecl sub_465770(void* unit, void* target);

class T5BF820 { public: int Id_5BF820(); };

// 0x46C770 — may member `id` act on `targetId` (-1 none) under the stance:
// its formation slot point must lie within 2.5 / 5 / 15 of the target edge
// (or of the unit) for stances 2 / 1 / 0.
// WIP: this/t swap esi<->edi; the no-target arm's return-0 blocks are shared, the original
// keeps them inline and cross-jumps only the 15.0 test (flat/goto shapes and permute tried).
// W8 (71 -> 67): an `st` stance local in the no-target arm inlines its return-0 blocks as in
// the original, but VC6 then keeps d on the x87 stack (orig: fstp to the id home, fld per
// test) and the t-arm's 15.0 test is no longer cross-jumped. Arms swapped, nested ifs,
// else-if chain, d at function scope, a copy local: no fix. W9: a switch on the
// stance in the no-target arm gives a sub/dec chain (orig: cmp edi,2 / cmp edi,1 /
// test edi), 69. W11: an inline Far(d, stance) helper for the no-target arm,
// 63; d still stays on the x87 stack (orig: fstp [id home], fld per test, and the
// t-arm's 15.0 test cross-jumps into it). (float)(d*1.0), const float&, else-if
// nesting: no fld.
static inline int Far_46C770(float d, int st)
{
    if (st == 2 && d > 2.5f)
        return 1;
    if (st == 1 && d > 5.0f)
        return 1;
    if (st == 0 && d > 15.0f)
        return 1;
    return 0;
}

#ifndef MATCHED_NATIVE
// 0x46C980 — pick the formation type (stance if given, else the active
// stance, else the current type when pending, else 2/1 from the distance to
// the end of the current path against the player's near/far ranges; 0 when
// all members are movable) and rebuild the layout (+0xF0, previous kept in
// +0xEC) when the type changes or a stance is forced.
struct TUGPath46C980 {
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[4];
    Vector3* pts_14;              // +0x14
};
struct TUGA8_46C980 {
    char pad_00[0x10];
    TUGPath46C980* path_10;       // +0x10
    int M_4A69F0();
};
static inline float Z46C980(const Vector3& v) { return v.z; }
struct TUGPlayer46C980 { char pad_00[0x2c]; int near_2c; int far_30; };
extern Vector3 g_66f630;
extern unsigned int g_620960;
#endif

// 0x46CE10 — recompute the group statistics. Members that are gone, have no
// AI, are dead (hp < 1) or belong to another player leave the group (0x46BE70;
// a found unit is stopped). Each live member adds its target candidates
// (0x417040 into +0x3B8/+0x480); unless `force` or the owner's +0x04 is 0 it
// leaves the group when it is more than 20 (x/z) from its formation slot.
// The rest sum into the centre (+0x100) and the radius / speed / range
// extremes (+0x110..+0x12C, 0x465860, unit slots +0x118 / +0x128; the
// positive-range minimum is kept twice, +0x120 and +0x128), the selected flag
// (+0x398) and the per-member idle timers (+0x3A0, reset in action 600).
// Then the speed (slot +0x2C, /1.2 with flag 9), the idle timer +0x39C, the
// ranged flag +0x368 (re-attack the order-9 target when it drops), the rank
// groups (0x46A570) and the vote (0x46B080).
#include "app/C_vt61D890.hpp"
static inline void Div46CE10(Vector3& v, float d) { v.x /= d; v.y /= d; v.z /= d; }
extern float g_6209e4;   // 1.2f
static inline void Add46CE10(Vector3& s, const Vector3& v) { float a = v.x; s.x += a; float b = v.y; s.y += b; float c = v.z; s.z += c; }

// 0x46D390 — head for the member nearest (x/z) to the goal +0x100 (or the
// goal itself when there is none): clear the path, set it through slot
// +0x08, re-aim (0x46D500) and flag 0x620980.
extern unsigned int g_620980;

// 0x46D500 — face the group along the members' mean +0xF0 direction
// (slot +0x2C8), normalized, with up (0, 1, 0), through slot +0x18.
// The sum is constructed before n = 0 (its zeros stay immediates) and the
// direction is added straight from the returned temporary (inline Add).
static inline void Add46D500(TUGVec& s, const Vector3& v) { s.x += v.x; s.y += v.y; s.z += v.z; }

// 0x46D7B0 — head for a member ahead of the group: the point k along the
// heading +0x10 from +0x04; members within half the largest member size
// (+0x118) of the centre (mean position, or +0x04 when slot +0x94 says no)
// across the heading's main axis are collected in g_66ccd8, the one nearest
// to the point wins (else the overall nearest); a lone stance-8 leader
// that can stand at the centre (unit slot +0x130) just goes there.
extern int g_66ccd8[];

extern unsigned int g_620960;
extern unsigned int g_62096c;
class T416E90 { public: void M_416E90(int ms); };
// Unit view for the float-returning slot +0x118 (RGE_Action_Object declares double).
#include "sim/C_vt627094.hpp"   // folded: T472970Unit, TUGNear_46FE80, TUnitSpeed

struct TUGMaster {
    char pad_00[0x34];
    int field_34;
    char pad_38[0x6e - 0x38];
    short field_6e;
};
class TUGPath {
public:
    char pad_00[0x08];
    int field_08;
    int count_0c;
    char pad_10[0x18 - 0x10];
    float dist_18;
    int ComputeLength_4A70C0();
    void SetIndex_4A7270(int* ids, int n);
};
extern int __cdecl sub_4A7720(const Vector3& from, Vector3* to, int a3, int a4, int target,
                              int* ids, int nids, int a8, int a9, TWorldPath* path, int a11,
                              int a12, int a13);
extern int g_66c9b8[2];

// Inline point zero: its boundary sets the original's store schedule
// (0x46E1B0, 0x46E620).
struct TUGPoint {
    float x, y, z;
    void Zero() { x = 0; y = 0; z = 0; }
    void Set(const Vector3& v) { x = v.x; y = v.y; z = v.z; }
};

#ifndef MATCHED_NATIVE
// 0x46DEF0 — move the group to (x, z): drop the target; all movable ->
// 0x46FE80; else (speed +0xB0 > 0) build a world path (0x5EACE0) through
// +0x04, the +0x330 waypoints and (x, +0x10C, z), flag it direct (bit 0 of
// +0x20 when a5, bit 1 unless within 5 of the goal), queue it on the +0xA8
// order list (0x4A6AC0) and start order 1, picking a formation stance.
struct TUGPath46DEF0 {
    char pad_00[0x18];
    float dist_18;                // +0x18
    char pad_1c[0x20 - 0x1c];
    unsigned int flags_20;        // +0x20
    int Append_4A6FF0(void* p);
    int ComputeLength_4A70C0();
};
struct TUGA8_46DEF0 {
    char pad_00[0xc];
    int kind_0c;                  // +0x0C
    void Reset_4A6990();
    void Add_4A6AC0(TUGPath46DEF0* p, float r, int target);
};
#include "ui/C_vt622368.hpp"   // folded: TUGPlayer46DEF0
extern unsigned int g_620978;
struct TUGGoal46DEF0 {
    float x, y, z;
    TUGGoal46DEF0(float a, float b, float c) { x = a; y = b; z = c; }
};
static inline float Dist46DEF0(TUGPath46DEF0* p) { return p->dist_18; }
static inline float Z46DEF0(const Vector3& v) { return v.z; }

#endif

// 0x46E1B0 — drop the target, reset the per-unit state and append the
// waypoint (x, +0x10C, z) to the +0x330 list (growing it 5, then x2).
struct TUGWay {
    float x;
    int y;
    float z;
};

// 0x46E2D0 — attack target (resolved through 0x472420) from (x, z): a world
// group re-targeting the same object does nothing; otherwise drop the old
// target, lay the path (0x46DEF0, own range when not a world group) and on
// success record the target, its position, range and footprint radius
// (order 9).
// The position + range go through an inline setter on a view of the +0x34C
// order record (lea of the point, as the original); the mask clear goes
// through a pointer so the +0xFC load stays after the radius.
#include "ui/C_cluster_46E2D0.hpp"
extern unsigned int g_620964;
extern unsigned int g_620968;
struct TUGRec46E2D0 {
    int target_00;                // +0x34C
    int kind_04;                  // +0x350
    Vector3 pos_08;               // +0x354
    float range_14;               // +0x360
    void Set(const Vector3& v, float r) { pos_08 = v; range_14 = r; }
};

// 0x46E470 — drop the target and reset the members; with more than one rank
// queue four re-lay events (0x2712, pi/4) one second apart, else turn by pi
// (0x48A010), raise mask 0x62095C, restamp and flip the formation's +0x1C.
static inline Vector3* ZeroP_46E470(Vector3& p) { p.x = 0; p.y = 0; p.z = 0; return &p; }

// 0x46E6D0 — take a new order: drop the target, reset the per-unit state,
// lay out via 0x46DEF0, then aim at the target (its position, range + 2
// and its master's footprint radius) or at the point (x, z) with range.
// +0x34C target block (S46A650 layout).
struct TUGTarget {
    int target_00;
    int field_04;
    Vector3 pos_08;
    float range_14;
    float field_18;
    void Reset()
    {
        field_04 = -1;
        target_00 = -1;
        pos_08.x = 0;
        pos_08.y = 0;
        pos_08.z = 0;
        range_14 = 0;
        field_18 = 0;
    }
};

struct TUG4887C0 {
    char pad_00[0x20];
    unsigned flags_20;            // +0x20
};

#include <stddef.h>
// local view kept: the node's inline ctor (with a zeroing position member
// ctor) must be a real C++ ctor so VC6 keeps its duplicate stores.
struct TUGPos_46FC10 {
    int a, b, c;
    TUGPos_46FC10() { a = 0; b = 0; c = 0; }
    void Zero() { a = 0; b = 0; c = 0; }
};
struct TUGNodeNew_46FC10 {
    int type_00;
    int field_04;
    int arg_08;
    TUGPos_46FC10 pos_0c;
    unsigned time_18;
    TUGNode* next_1c;
    TUGNode* prev_20;
    TUGNodeNew_46FC10()
    {
        type_00 = field_04 = -1;
        arg_08 = 0;
        pos_0c.Zero();
        time_18 = 0;
        next_1c = (TUGNode*)this;
        prev_20 = (TUGNode*)this;
    }
    static void* operator new(size_t size) { return sub_5F8F60((int)size); }
};

// 0x46ECF0 — vtable slot +0xA4: load the group from a save file. Versioned by
// the data-file version g_6611fc; files older than 9.73 go through 0x46F530.
#include "ui/C_cluster_489C60.hpp"
#include "host/matched_pe_aliases.hpp"
extern float g_6611fc;
extern int g_669554;
void __cdecl sub_4BE980(int fd, void* buf, int n);
// 0x46E8B0 — vtable slot +0xA0: save the group (the 0x46ECF0 layout at the
// newest version). The responder list is guarded by the +0xE8 count, as in
// the original.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// Unit slot +0x1BC (RGE_Action_Object::Path_48D820) with its range passed as float.
// local view kept: the owner declares that slot with int parameters.
#include "sim/C_vt627094.hpp"   // folded: TUGPathVt

// 0x46FCC0 — order ids by repeatedly taking the one nearest (x/z plane) to
// the group position +0x04: the work copy is 0x66CB48 (-1 = taken), the
// result 0x66D9CC with its count in 0x66D9C8.
extern int g_66cb48[];
extern int g_66d9c8;
extern int g_66d9cc[];

#ifndef MATCHED_NATIVE
// 0x46FE80 — order the whole group (order, target t or point (x, z), range
// flag): record the target / point, path the nearest member (+0xB8) there
// (the unit-class pathfinder 0x483F00, else the 0x66FA50 tile search) into a
// local point list, then copy that path (minus its first point for the
// others) into a fresh world path per member, hand it over (slot +0x254) and
// re-send the member at the target (slot +0xA0).
#include "ui/C_cluster_494560.hpp"
#include "ui/C_cluster_483790.hpp"
class TPtList_4A6ED0 : public TPtList_4A6E60 {
public:
    TPtList_4A6ED0(int a) : TPtList_4A6E60(a) {}
    ~TPtList_4A6ED0();            // 0x4A6ED0
};
class TUGObj74_46FE80 {
public:
    C_cluster_483790* Find_487370(void* type);
};
class TUGFind_46FE80 {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r,
                              int target, float* len, int a9, int a10,
                              TPtList_4A6E60* path, char a12);
};
extern TUGFind_46FE80 g_66fa50;
class TUGUnit_46FE80 {
public:
    virtual void s000();
    virtual void s001();
    virtual void s002();
    virtual void s003();
    virtual void s004();
    virtual void s005();
    virtual void s006();
    virtual void s007();
    virtual void s008();
    virtual void s009();
    virtual void s010();
    virtual void s011();
    virtual void s012();
    virtual void s013();
    virtual void s014();
    virtual void s015();
    virtual void s016();
    virtual void s017();
    virtual void s018();
    virtual void s019();
    virtual void s020();
    virtual void s021();
    virtual void s022();
    virtual void s023();
    virtual void s024();
    virtual void s025();
    virtual void s026();
    virtual void s027();
    virtual void s028();
    virtual void s029();
    virtual void s030();
    virtual void s031();
    virtual void s032();
    virtual void s033();
    virtual void s034();
    virtual void s035();
    virtual void s036();
    virtual void s037();
    virtual void s038();
    virtual void s039();
    virtual void s040();
    virtual void s041();
    virtual void s042();
    virtual void s043();
    virtual void s044();
    virtual void s045();
    virtual void s046();
    virtual void s047();
    virtual void s048();
    virtual void s049();
    virtual void s050();
    virtual void s051();
    virtual void s052();
    virtual void s053();
    virtual void s054();
    virtual void s055();
    virtual void s056();
    virtual void s057();
    virtual void s058();
    virtual void s059();
    virtual void s060();
    virtual void s061();
    virtual void s062();
    virtual void s063();
    virtual void s064();
    virtual void s065();
    virtual void s066();
    virtual void s067();
    virtual void s068();
    virtual void s069();
    virtual void s070();
    virtual void s071();
    virtual void s072();
    virtual void s073();
    virtual void s074();
    virtual void s075();
    virtual void s076();
    virtual void s077();
    virtual void s078();
    virtual void s079();
    virtual void s080();
    virtual void s081();
    virtual void s082();
    virtual void s083();
    virtual void s084();
    virtual void s085();
    virtual void s086();
    virtual void s087();
    virtual void s088();
    virtual void s089();
    virtual void s090();
    virtual void s091();
    virtual void s092();
    virtual void s093();
    virtual void s094();
    virtual void s095();
    virtual void s096();
    virtual void s097();
    virtual void s098();
    virtual void s099();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual int SetPending_254(TWorldPath* p, int target, float r, int mode);   // +0x254
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
extern unsigned int g_620970;
// The +0x34C order record (S46A650 layout) with its inline reset.
struct TUGOrd46FE80 {
    int target_00;                // +0x34C
    int kind_04;                  // +0x350
    TUGPoint pos_08;              // +0x354
    float range_14;               // +0x360
    float radius_18;              // +0x364
    void Reset()
    {
        kind_04 = -1;
        target_00 = -1;
        pos_08.Zero();
        range_14 = 0;
        radius_18 = 0;
    }
};
static inline void Assign46FE80(Vector3& d, const Vector3& s) { d = s; }
static inline TUGOrd46FE80* Ord46FE80(RGE_Unit_Group* g) { return (TUGOrd46FE80*)&g->target_34C; }
static inline RGE_Static_Object* NB46FE80(RGE_Unit_Group* g) { return (RGE_Static_Object*)g->nearest_B8; }
static inline float Hyp46FE80(float a, float b) { return (float)sqrt(a * a + b * b); }
#endif

#ifndef MATCHED_NATIVE
// 0x4701F0 — steer member id (record i) to its formation slot s: settle it
// when it is on the point, drop units that can't join (0x46C4B0 == 0), path
// it there (0x4A7720 to the point, then up to 4 steps further along the
// heading, then the group position, then the 0x66FA50 tile search) and hand
// the path to the unit; with no pathing (g_66e3f4 <= 0) turn and step it
// directly (0x489DD0) and set its speed by the remaining distance.
extern int g_66d650;
extern int g_66d654[];
extern char g_66FA50;
extern float g_6209e8;   // 3.0f (a literal divisor becomes a multiply)
extern float g_6209ec;   // 5.0f (the literal compare schedules differently)
class TUGFind_4701F0 {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r,
                              int target, float* len, int a9, int a10,
                              TWorldPath* path, char a12);
};
class TUGList_4701F0 {
public:
    char pad_00[0x08];
    int field_08;                 // +0x08
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
#endif

#include "ui/C_cluster_4A6990.hpp"   // folded: T48E5C0Node, TUGA8
#include "game/T5E2CF0Obj1E4.hpp"   // world +0x1E4 formation planner
struct TUGEffect { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
class TUGMaster2 { public: char pad_00[0x6d]; char byte_6d; };
class TUnitFC {
public:
    virtual void q00();
    virtual void q01();
    virtual void q02();
    virtual void q03();
    virtual void q04();
    virtual void q05();
    virtual void q06();
    virtual void q07();
    virtual void q08();
    virtual void q09();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual char M_fc(int a);
};
extern float g_6209d8;
extern unsigned int g_620964;
extern unsigned int g_620968;
extern int g_66d4c0[];

// 0x4712D0 — per-tick attack step (slot +0xA8 caller 0x46B270, `done` set when
// finished). Target: object +0x34C (+0x350 == 1) or group +0x34C (== 2). With
// the target gone, clear the slot kinds (candidates left) or walk to +0x354,
// re-adopt the stance and stop. The distance is to the object (minus half
// +0x118) or the group's picked member / centre, -2 unless ranged (+0x368).
// The first rank group decides (0x46A520, 0x469E10) whether the group is in
// place (slot +0x80, flag 0x620964); a far target is chased (0x46E2D0), a
// moved one (> 0.1 from +0x354) is re-walked (0x46DEF0) unless the lead can
// attack it (unit slot +0xFC). Flag 0x620968 re-plans the formation
// (world +0x1E4 planner 0x43FAC0 / 0x4400F0). In place, members whose AI
// accepts the target (AI slot +0x4C) and stand at their slot (<= 1 or within
// range) attack it (unit slots +0x258, +0xA0).
// WIP (1984 vs 1976 B, ~126 diff lines, logic and calls complete): (1) the
// lost-target tails cross-jump the other way (orig: walk arm after the
// return, `jmp` back into the clear arm's tail; ours: clear arm jumps into
// the walk arm's tail) - no if/else, goto or duplicated-tail spelling flips
// it; (2) the 0x469E10 radius argument is reloaded with fld/fstp only via the
// `(float)(r * 1.0)` stand-in (plain / Radius() / inline getter CSE it into a
// spill); (3) `test` operand order on the 0x620964 checks (flags vs global;
// both spellings canonicalise the same) and eax/ecx picks in the
// `flags |= 0x620964` arms. The three-arm in-place block, indexed slot loop
// and `int id = e->ids_D8[0]` fixed the t/e register roles. permute: no gain.
// W9 (119 -> 108): a `lost:` label on the clear arm's tail with `goto lost` from
// the walk arm (layout now clear / walk / tail; orig clear / tail / walk-jmp-back);
// `if (count <= 0) goto walk` with walk after the tail gets inverted by VC6 (123).
// A dead early `unsigned gm = g_620964;` does not flip the `test` operand order.
// Walk arm first with its own full tail (`if (count <= 0) {...return 0;}`): no merge, 203.
// W11 (108 -> 106): the 0x469E10 radius arg as a parenthesised member `(rk->radius_1c)`
// instead of the `* 1.0` stand-in (same lever closed 0x470EA0's slips).
// WIP: 70 instructions differ (was 74; permute: parenthesised dist subtraction expression; rejected inline_temp reading range_360 after Reset_471BE0 cleared it). Left: remaining register/scheduling differences.
// WIP: 48 instructions differ, blk 46 (was 49 instr/blk 47; blk-near: swapped t/e declaration order). Left: register/scheduling differences.
// blk-near 2026-12-18: 1 try + guided_search improved base (46 -> 46), kept improvement, no drop.
// Tried swap t and e declaration order (47 -> 46 blk, 48 instr); guided_search improved base 46 -> 46.
// 2026-12-20 (46 -> 28): LOGIC FIX: the walk arm reads range_360 before Reset_471BE0 (which zeroes it;
// the original loads +0x360 first and pushes the saved copy), so `float r = range_360;` first. With it the
// `lost:` goto form went to 63; a plain `if (count <= 0) {walk} else {clear}` + one tail gives 29 (p before r: 28; e = 0 after the t
// test, px/pz locals: no gain). Left: the
// original lays out clear / tail / walk-jmp-back (ours walk first: `jg clear`); `count > 0` first (63),
// full tails in both arms (49), goto walk (30). Then the e store/copy order after FindEffect, the
// test/or operand order on the 0x620964 flags, and rr picks.
// 2026-12-21 (wave 4, 28): `e = 0` after the t test, goto-walk (C2 still puts walk first, `jg clear`),
// full tails per arm (clear first: 43, the clear copy jumps forward into walk's; walk first 47).
// 2026-12-21 wave 5 (28 -> 20): the FindEffect argument through an inline target_34C accessor (accx
// sweep; the GetObject site, or both, 34-35).
static inline int Target4712D0(RGE_Unit_Group* p) { return p->target_34C; }

// 0x472970 — collect the members whose master type is class 13 with id
// 0x23/0x1A6/0x224 into g_66d4c0 (count g_66d4bc); unless the first one's
// rank group state (+0x174, 0x46A4B0) vetoes it, run 0x46BE70 then
// 0x46BCE0(id, a) on each.
#include "ui/C_vt621200.hpp"   // native (the include above is guest-only)
extern int g_66d4bc;

// Views of the +0xA8 order list moved to the authoritative ui/TUGOrder.hpp.
#include "ui/TUGOrder.hpp"

// 0x4885E0 — set the two radii (+0x94/+0x98) and the derived +0x9C
// (2pi / (2pi * a / b)); 0 when either is zero.
MATCH_FUNC(0x4885E0)
int RGE_Unit_Group::SetRadii_4885E0(float a, float b)
{
    if (a == 0.0f || b == 0.0f)
        return 0;
    field_94 = a;
    field_98 = b;
    field_9C = 6.2831855f / (a * 6.2831855f / b);
    return 1;
}

// 0x488640 — +0xA0 = v, +0xA4 = 2pi / v (FLT_MAX when v is zero).
MATCH_FUNC(0x488640)
void RGE_Unit_Group::SetPeriod_488640(float v)
{
    period_A0 = v;
    if (v == 0.0f) {
        rate_A4 = 3.402823466e+38F;
        return;
    }
    rate_A4 = 6.2831855f / v;
}

// 0x488680 — slot +0x78: 1 while the +0x64 vector has a non-zero length.
MATCH_FUNC(0x488680)
int RGE_Unit_Group::Done_488680()
{
    if ((&field_64)->Magnitude() > 0.0f)
        return 1;
    return 0;
}

MATCH_FUNC(0x4886C0)
int RGE_Unit_Group::M_4886C0()
{
    char* p = (char*)orders_A8;
    if (!p)
        return 0;
    int v = *(int*)(p + 0x1c);
    if (v != 1 && v != 2)
        return 0;
    return 1;
}

MATCH_FUNC(0x4886F0)
void RGE_Unit_Group::M_4886F0()
{
    Vat_28(0);
    Vat_4c(0);
}

// 0x488710 — slot +0x7C, then reset the head of the +0xA8 order list.
MATCH_FUNC(0x488710)
void RGE_Unit_Group::ResetOrder_488710()
{
    slot_31();
    if (orders_A8)
        orders_A8->Reset_4A6990();
}

// 0x488730 — drop finished orders off the front of the +0xA8 list up to the
// first kind-2 (or last) entry; a kind-2 head is re-armed (+0x18 = 1,
// +0x1C = 2, +0x2C = 10), any other head is reset (0x4A6990).
// The early-out tests read the +0xA8 field, not the local: VC6 then keeps
// the loop-entry null test and the 2 stays an immediate in the loop.
MATCH_FUNC(0x488730)
void RGE_Unit_Group::PopOrders_488730()
{
    if (!orders_A8 || !((TUGOrder*)orders_A8)->next_04)
        return;
    TUGOrder* p = (TUGOrder*)orders_A8;
    TUGOrder* n;
    for (; p; p = n) {
        if (p->kind_0c == 2 || !p->next_04)
            break;
        n = p->next_04;
        p->next_04 = 0;
        delete p;
    }
    orders_A8 = (C_cluster_4A6990*)p;
    if (!p)
        return;
    if (p->kind_0c == 2) {
        orders_A8->step_18 = 1;
        orders_A8->state_1c = 2;
        orders_A8->field_2c = 10;
    } else {
        p->Reset_4A6990();
    }
}

// 0x4887C0 — the current order's path: +0x10, else looked up by id +0x14.
MATCH_FUNC(0x4887C0)
TUG4887C0* RGE_Unit_Group::CurPath_4887C0()
{
    if (orders_A8) {
        TUGOrderEnt* e = ((TUGOrder*)orders_A8)->Cur_4A6A30();
        if (e) {
            if (e->path_10)
                return (TUG4887C0*)e->path_10;
            if (e->path_id_14 != -1)
                return (TUG4887C0*)World()->FindPath_5EACB0(e->path_id_14);
        }
    }
    return 0;
}

// 0x488800 — the current order's path is finished: its step reached the last
// node (path from +0x10, else looked up by id +0x14 in the world).
MATCH_FUNC(0x488800)
int RGE_Unit_Group::PathDone_488800()
{
    if (!orders_A8)
        return 0;
    TUGOrderEnt* e = ((TUGOrder*)orders_A8)->Cur_4A6A30();
    if (!e)
        return 0;
    TWorldPath* path = e->path_10;
    if (!path) {
        path = World()->FindPath_5EACB0(e->path_id_14);
        if (!path)
            return 0;
    }
    return e->step_18 >= ((TUGPathEnt*)path)->count_0c - 1;
}

// 0x488850 — per-tick motion: 0x488930, integrate the +0x6C rate by +0x78,
// rotate by the three rates (+0x6C 0x489EF0, +0x64 0x489FB0, +0x68 0x489F50)
// scaled by the frame time, then copy the 0x30-byte +0x34 block onto +0x04.
struct TUG30 { int v[12]; };
MATCH_FUNC(0x488850)
int RGE_Unit_Group::Tick_488850(int a, int b)
{
    M_488930(a, b);
    field_64.z = (float)((C_cluster_489C60*)this)->MultiplyAdd_489EE0(field_64.z, field_70.z,
                                            World()->DeltaSec_5EB2F0(), (int)pos_04);
    ((C_cluster_489C60*)this)->Move_489EF0(World()->DeltaSec_5EB2F0() * field_64.z);
    ((C_cluster_489C60*)this)->Move_489FB0(World()->DeltaSec_5EB2F0() * field_64.x);
    ((C_cluster_489C60*)this)->Move_489F50(World()->DeltaSec_5EB2F0() * field_64.y);
    *(TUG30*)pos_04 = *(TUG30*)&pos_34;
    return 1;
}

// 0x488900 — slot +0x98(0, 0); when slot +0x94(1) reports 1, +0x98(1, 0).
MATCH_FUNC(0x488900)
void RGE_Unit_Group::M_488900()
{
    Set_98(0, 0);
    if (Check_94(1) == 1)
        Set_98(1, 0);
}

#ifndef MATCHED_NATIVE
// 0x488930 — per-tick path following of the +0xA8 order list (Tick_488850):
// count down the order's wait timer; then (at most 20 passes) take the order's
// path (+0x10, else by id), advance its step and update the state: 4/5 at the
// end of the path pops to the next order (link kind 1/2/3); 2 replans the
// leg to the current waypoint (quadtree 0x483F00, short-range 0x4A7720, a
// straight line when the way is clear, else the 0x66FA50 tile search) into a
// new order node pushed in front. Then steer one step towards the waypoint:
// scan the line for blocking units (0x48BAF0) and turn the heading.
extern unsigned int g_62187c;     // order category bit 0 (1)
extern unsigned int g_621880;     // order category bit 1 (2)
extern unsigned int g_621884;     // order category bit 2 (4)
extern int g_64d4dc;              // use the short-range planner 0x4A7720
extern int g_64d4e0;              // use the quadtree planner 0x483F00
extern int g_64d4e4;              // use the tile search 0x4A83B0
extern int g_66e3fc;              // exclusion list count (0x48BD20)
extern int g_66dfe4[128];         // exclusion list
extern double g_61c590;           // |d| epsilon (1e-7f)
struct THit_488930 { char pad_00[8]; RGE_Action_Object* obj_08; };
extern THit_488930* g_66e380[];   // scan hits (count g_66e3f4)
void Clear_48BD10();
unsigned char __cdecl AddExclude_48BD20(RGE_Action_Object* u);
void Smooth_48BD90(RGE_Action_Object* obj, TPtList_4A6E60* path);
extern int __cdecl sub_4A7720(const Vector3& from, Vector3* to, float r, float range, int target,
                              int* ids, int nids, int a8, int a9, TPtList_4A6E60* path, int* a11,
                              int a12, int a13);
class TUGPath_488930 : public TPtList_4A6E60 {
public:
    Vector3 At_4A6EE0(int i);
    int PushFrontV_4A6F50(const Vector3& p);
    int AppendV_4A6FF0(const Vector3& p);
};
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
struct TUGGroup_488930 { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
static inline float Z488930(const Vector3& v) { return v.z; }
static inline float Mag488930(const Vector3& v) { double y = v.y; double z = v.z; return (float)sqrt(v.x * v.x + (z * z + y * y)); }
#define ORD ((TUGOrder*)orders_A8)
#define POS (*(Vector3*)pos_04)
// WIP: 4880 vs 4910 B, logic and call sequence complete. Normalized diff 485 lines, 351 ignoring
// [esp+X] offsets, ~80 ignoring registers too. Open: (1) frame 0x1a4 vs 0x1bc and a different slot
// order (orig: r/ok 10, pf/res/blocked 14, dist/dist2 18, last/xx 1c, no 20, target 24, player 2c,
// quad 30, d2 34, h 40, tr 4c, zz 50, iter 54, tdist 58, d 5c, d5 68, d3 74, n 80, next 84, self 90,
// self2 98, dir a0, temps from ac); (2) the timer's own `slot_31(); return 0;` copy fixes the loop
// top's rr picks but stays inline (the orig cross-jumps it into the shared tail at the end); zero
// const in ebp (orig, shared with `no` after new) vs edi (ours: the World temp of
// FindPath(PathId()) takes ebp, and `if (!no)` compares with the zero reg, orig `test`); (3) exits:
// orig keeps the Retry(1) fail copy (vptr in eax) apart from the shared Fail/Reset/slot_31/return 0
// tail (edx), ours merges them (3 calls fewer), and the AddPath/Retry(0) vs ok==1 exits swap eax/edx;
// (4) the zz temp of the d3 compare is copied with mov (orig) vs fld/fstp (ours, Z488930 accessor).
// Tried: goto-shared exits (put the early returns at the end like the orig), turn tail after the
// loop (epilogue placement), World() local for the 4A7720 call pair (head merge), ids local in the
// exclusion loop, double locals for d6, sqrt(x*x + z*z) operand order for h; permute.py (no gain).
// WIP: 343 instructions differ (was 466; permute: field ptr fp1=&ORD->kind_0c, decl reorder self2/grp, temp tmp1 d6, compound expand h.z/=m, swapped orders_A8/path, comm swap 4==field_1c, swapped nx field/ORD next, ++blocked; cleaned pads; kept fp1 and tmp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 133/131 = codegen: per-callee counts match except one Fail_4A6B70 + one Reset_4A6990 the original keeps in its separate Retry(1) fail copy (item 3 above: ours merges it into the shared tail); imms 0x1bc/0x1c8 vs 0x1a8/0x1b4 = codegen: frame size (item 1)
// 2026-12-18 slot wave (333, unchanged): orig frame 0x1bc vs ours 0x1a8 (orig is 0x14 bigger). Orig slots,
// listing offsets: r/ok -452, pf/res/blocked -448, dist/dist2 -444, last/k/xx -440, hitTarget -436, target
// -432, ids/turn -428, player -424, quad -420, d2/d6 -416(12), h -404(12), tr -392, zz -388, iter -384,
// tdist -380, d -376(12), d5 -364(12), d3 + d6's operator- temp -352(12), n -340, next -336(12), self -324,
// self2 -316, dir -308(12). Ours shares d with h and d5 with tmp1, keeps hitTarget with pf/res. Findings:
// fp1 is not in the orig (it reloads ORD->kind_0c) but removing it costs registers 98 -> 197; the orig builds
// h after the Turn call's `push 1` (an inline `Vector3* Flat(Vector3& h, const Vector3& d)` argument
// reproduces that, 333 -> 340); `float zz = d2.z;` (orig copies d2.z with mov into its own slot) makes VC6
// CSE the whole sqrt with dist2; dist via a by-value MagV(POS - At()) inline gives the same frame ($T joins h).
// 2026-12-21 (333 -> 295): the nearest member's group id read through an inline accessor
// at all three FindEffect sites (scripted accessor sweep; single sites 301..331).
static inline int NearGroup488930(RGE_Unit_Group* t) { return t->nearest_B8->group_id_78; }
// 2026-12-21 wave 5 (295 -> 287): `nx->field_1c = 2;` before `ORD->next_04 = 0;` (statement swap sweep).
// 2026-12-21 wave 6 (287 -> 254): `Vector3 h;` declared at function scope (block-scope hoist sweep, 278)
// and the permuter's `tmp1` copy for d6 dropped (254; the hoisted tmp1 also gave 254): h and d no
// longer share a frame slot. Dropping fp1 is still worse (408).
// 2026-12-21 wave 6 (254 -> 248): `self2 = nearest_B8->id_04` read before the FindEffect call, as the
// original does (it stores the id to [esp+0x98] before the push). Swap-sweep hits that reverse the
// original's call order (Inc/field_B4, fail_ret0's Reset/slot_31: 247/249) rejected.
// 2026-12-21 wave 6 (248 -> 224): path->count_0c (two sites) and path->flags_20 (two sites) read through inline
// accessors (accgreedy).
static inline int PathCount488930(TUGPath_488930* p) { return p->count_0c; }
static inline TFlags20 PathFlags488930(TUGPath_488930* p) { return p->flags_20; }
WIP_FUNC(0x488930)
int RGE_Unit_Group::M_488930(int a, int b)
{
    Vector3 h;
    TUGOrder* o = ORD;
    if (!o)
        goto ret0;
    if (o->timer_28 > 0.0f) {
        ORD->timer_28 = o->timer_28 - World()->DeltaSec_5EB2F0();
        if (ORD->timer_28 > 0.0f) {
            slot_31();              // own copy: its rr pick lines up the loop's registers
            return 0;
        }
        ORD->timer_28 = 0;
    }
    int iter;
    iter = 0;
    TUGPath_488930* path;
    Vector3 dir;
    while (1) {
        if (++iter > 20)
            goto ret0;
        path = (TUGPath_488930*)ORD->path_10;
        if (!path) {
            path = (TUGPath_488930*)World()->FindPath_5EACB0(ORD->path_id_14);
            if (!path)
                goto ret0;
            ORD->path_10 = path;
        }
        float tdist = 3.402823466e+38F;
        RGE_Action_Object* target = 0;
        if (ORD->target_24 > -1) {
            target = World()->GetObject_5EA420(ORD->target_24);
            if (target)
                tdist = target->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]);
        }
        int last = (ORD->flags_30 & g_621884) > 0;
        if ((g_62187c & ORD->flags_30) > 0) {
            if ((g_621880 & ORD->flags_30) > 0) {
                if (PathCount488930(path) > ORD->field_18)
                    SetGoal_08(path->At_4A6EE0(ORD->field_18));
                ORD->SetCategory_4A6B90(1, 0);
            }
            ORD->SetCategory_4A6B90(0, 0);
            ORD->field_18++;
            if (!((g_62187c & path->flags_20.v) > 0)) {
                Vector3 d;
                d = POS - path->At_4A6EE0(ORD->field_18 - 1);
                float dist = d.Magnitude();
                float r;
                if (target) {
                    TUGOrder* o2 = ORD;
                    r = target->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]) - o2->range_20 - 0.1f;
                    if ((g_621884 & o2->flags_30) > 0) {
                        r = 0;
                        o2->SetCategory_4A6B90(2, 0);
                    }
                } else {
                    r = dist - ORD->range_20 - 0.1f;
                }
                if (ORD->field_18 >= path->count_0c) {
                    if (r < 1e-7f)
                        ORD->field_1c = 4;
                    else if (!target && r < 1.0f && ORD->kind_0c != 0)
                        ORD->field_1c = 4;
                    else if (dist < 1e-7f)
                        ORD->field_1c = 4;
                    else {
                        ORD->field_18--;
                        ORD->field_1c = 2;
                    }
                } else if (ORD->kind_0c > 0)
                    ORD->field_1c = 2;
            } else {
                ORD->field_18 = path->M_4A7140(ORD->field_18 - 1, 1);
                ORD->field_1c = 2;
            }
        }
        if (4 == ORD->field_1c || ORD->field_1c == 5) {
            Reached_8C(&path->At_4A6EE0(PathCount488930(path) - 1));
            TUGOrder* nx = ORD->next_04;
            if (!nx)
                goto reset_ret1;
            if (ORD->link_08 == 1 || last == 1) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->SetCategory_4A6B90(0, 1);
                continue;
            }
            if (ORD->link_08 == 2) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->field_1c = 2;
                TPtList_4A6E60* p = ORD->path_10;
                if (p && (g_62187c & p->flags_20.v) > 0)
                    ORD->field_18 = p->M_4A7140(ORD->field_18, 1);
                continue;
            }
            if (ORD->link_08 == 3) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->field_1c = 2;
                continue;
            }
        }
        if (ORD->field_1c == 2) {
            int* fp1 = &ORD->kind_0c;
            RGE_Player* player = nearest_B8->owner_0c;
            if (a == 1 && !player->M_4AB200(field_B4)) {
                slot_31();
                field_B4++;
                return 0;
            }
            player->Inc_4AB240();
            field_B4 = 0;
            TPtList_4A6E60* lp = ORD->LastPath_4A6A10();
            if (!lp)
                lp = (TPtList_4A6E60*)World()->FindPath_5EACB0(ORD->PathId_4A69F0());
            if (!lp || !((g_62187c & lp->flags_20.v) > 0)) {
                if (ORD->Retry_4A6A90(1) <= 0) {
                    ORD->Fail_4A6B70();
                    ORD->Reset_4A6990();
                    slot_31();
                    return 0;
                }
            }
            TUGOrder* no = new TUGOrder;
            if (!no)
                goto fail_ret0;
            TUGPath_488930* np = (TUGPath_488930*)World()->AddPath_5EACE0();
            if (!np) {
                delete no;
                ORD->Fail_4A6B70();
                ORD->Reset_4A6990();
                slot_31();
                return 0;
            }
            int ok = 0;
            int quad = 0;
            Vector3 d2;
            d2 = path->At_4A6EE0(ORD->field_18) - POS;
            float dist2 = (float)sqrt(d2.x * d2.x + d2.z * d2.z);
            if ((*fp1) == 2 && g_64d4e0 == 1 && dist2 > 5.0f) {
                C_cluster_483790* pf = ((TUGObj74_46FE80*)World()->obj_74)->Find_487370(nearest_B8->master_08);
                if (pf) {
                    float tr = 0;
                    if (ORD->target_24 != -1) {
                        RGE_Action_Object* t = World()->GetObject_5EA420(ORD->target_24);
                        if (t)
                            tr = t->master_08->radius_x_34;
                    }
                    int res = (unsigned char)pf->FindPath_483F00((C_cluster_483790_Path*)np, pos_04[0], pos_04[2],
                                                                 path->At_4A6EE0(ORD->field_18).x,
                                                                 path->At_4A6EE0(ORD->field_18).z,
                                                                 tr + nearest_B8->master_08->radius_x_34,
                                                                 ORD->range_20, (int)nearest_B8->owner_0c, 0, 0);
                    if (res != 3 && res != 4 && res != 0) {
                        quad = 1;
                        ok = 1;
                        Smooth_48BD90(nearest_B8, np);
                    }
                } else {
                    np->PushFrontV_4A6F50(POS);
                    np->AppendV_4A6FF0(path->At_4A6EE0(ORD->field_18));
                    quad = 1;
                    ok = 1;
                }
                np->ComputeLength_4A70C0();
                np->field_1c = World()->world_time_10;
                if (ok && np->count_0c > 2)
                    goto have;
            }
            if (g_64d4dc == 1 && dist2 <= 10.0f) {
                quad = 0;
                np->count_0c = 0;
                int self = nearest_B8->id_04;
                TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
                int res;
                RGE_Game_World* w = World();
                if (grp) {
                    int n = grp->count_d0;
                    int* ids = grp->ids_d8;
                    res = sub_4A7720(POS, &path->At_4A6EE0(ORD->field_18), nearest_B8->master_08->radius_x_34,
                                     ORD->range_20, ORD->target_24, ids, n, 0, 0, np,
                                     w->tbl_60[nearest_B8->master_08->terrain_table_6E], 0,
                                     player->player_id);
                } else {
                    res = sub_4A7720(POS, &path->At_4A6EE0(ORD->field_18), nearest_B8->master_08->radius_x_34,
                                     ORD->range_20, ORD->target_24, &self, 1, 0, 0, np,
                                     w->tbl_60[nearest_B8->master_08->terrain_table_6E], 0,
                                     player->player_id);
                }

                np->ComputeLength_4A70C0();
                np->field_1c = player->world_8c->world_time_10;
                if (res != 3 && res != 4 && np->length_18 > 1e-7f) {
                    ok = 1;
                    goto check;
                }
            }
        have:
            if (!ok) {
                if (dist2 < 1.0f || tdist < 1.0f) {
                    int self2 = nearest_B8->id_04;
                    TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
                    if (grp) {
                        int n = grp->count_d0;
                        int* ids = grp->ids_d8;
                        Scan_48BAF0(nearest_B8, POS, path->At_4A6EE0(ORD->field_18), ids, n, 1, 1.0f);
                    } else
                        Scan_48BAF0(nearest_B8, POS, path->At_4A6EE0(ORD->field_18), &self2, 1, 1, 1.0f);
                    if (g_66e3f4 == 0) {
                        np->count_0c = 0;
                        np->PushFrontV_4A6F50(POS);
                        np->AppendV_4A6FF0(path->At_4A6EE0(ORD->field_18));
                        np->field_1c = World()->world_time_10;
                        np->ComputeLength_4A70C0();
                        ok = 1;
                        goto check;
                    }
                }
                goto tile;
            }
        check:
            if (np->count_0c >= 2 && np->length_18 >= 0.01f)
                goto done;
        tile:
            if (g_64d4e4 == 1) {
                np->count_0c = 0;
                ok = g_66fa50.Find_4A83B0((int)pos_04[0], (int)pos_04[2],
                                          (int)path->At_4A6EE0(ORD->field_18).x,
                                          (int)path->At_4A6EE0(ORD->field_18).z, nearest_B8,
                                          ORD->range_20, ORD->target_24, 0, -1, -1, np, 0);
                np->field_1c = player->world_8c->world_time_10;
                np->ComputeLength_4A70C0();
                if (np->length_18 < 1e-7f)
                    ok = 0;
                else {
                    Vector3 d3;
                    d3 = path->At_4A6EE0(ORD->field_18) - np->At_4A6EE0(np->count_0c - 1);
                    if ((float)sqrt(d3.x * d3.x + (Z488930(d3) * Z488930(d3))) > (float)sqrt(Z488930(d2) * Z488930(d2) + d2.x * d2.x)) {
                        np->count_0c = 0;
                        np->length_18 = 0;
                    }
                }
            }
        done:
            if (np->count_0c <= 1) {
                delete no;
                World()->RemovePath_5EAD90((TWorldPath*)np);
                if (ok == 1) {
                    if (!((g_62187c & PathFlags488930(path).v) > 0)) {
                        slot_31();
                        ORD->Reset_4A6990();
                        return 1;
                    }
                    ORD->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (ORD->field_18 < path->count_0c - 1) {
                    ORD->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (ORD->Retry_4A6A90(0) > 0) {
                    slot_31();
                    return 0;
                }
                if ((g_62187c & path->flags_20.v) > 0) {
                    ORD->timer_28 = 0.5f;
                    return 0;
                }
                if ((*fp1) >= 2 || ORD->HasMoreSteps_4A6A50() != 1)
                    goto fail_ret0;
                ORD->field_1c = 5;
                continue;
            }
            ORD->field_1c = 0;
            ORD->field_2c = 10;
            if ((*fp1) == 2 && quad == 1) {
                no->SetPath_4A6AC0(np, ORD->range_20, ORD->target_24);
                if (ok == 1)
                    no->Link_4A6B50(ORD, 1);
                else
                    no->Link_4A6B50(ORD, 2);
                no->kind_0c = 1;
                no->range_20 = ORD->range_20;
                no->target_24 = ORD->target_24;
                orders_A8 = (C_cluster_4A6990*)no;
                path = np;
                if (g_64d4dc == 1 || g_64d4e4 == 1)
                    continue;
            } else {
                no->SetPathOnly_4A6B10(np);
                if (ok == 1)
                    no->Link_4A6B50(ORD, 1);
                else
                    no->Link_4A6B50(ORD, 2);
                no->kind_0c = 0;
                no->range_20 = ORD->range_20;
                no->target_24 = ORD->target_24;
                path = np;
                orders_A8 = (C_cluster_4A6990*)no;
            }
        }
        Vector3 d5;
        d5 = POS - path->At_4A6EE0(ORD->field_18);
        if ((float)sqrt(d5.x * d5.x + (Z488930(d5) * Z488930(d5))) < 1e-7f) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
            continue;
        }
        ((C_cluster_489C60*)this)->Dir_489CD0(&POS, &path->At_4A6EE0(ORD->field_18), &dir);
        Vector3 next;
        next = ((C_cluster_489C60*)this)->Advance_489C60(&POS, &dir, World()->DeltaSec_5EB2F0());
        int side = ((C_cluster_489C60*)this)->Side_489DD0(&path->At_4A6EE0(ORD->field_18), &POS, &next, b);
        if (side == 2) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
            continue;
        }
        if (side == 1) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
        }
        Clear_48BD10();
        AddExclude_48BD20(nearest_B8);
        TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
        if (grp) {
            int* ids = grp->ids_d8;
            for (int i = 0; i < grp->count_d0; i++)
                AddExclude_48BD20(World()->GetObject_5EA420(ids[i]));
        }
        Scan_48BAF0(nearest_B8, POS, next, g_66dfe4, g_66e3fc, 0, 1.0f);
        if (g_66e3f4 > 0) {
            int hitTarget = 0;
            int blocked = 0;
            for (int k = 0; k < g_66e3f4; k++) {
                if (g_66e380[k]->obj_08) {
                    RGE_Action_Object* u = World()->GetObject_5EA420(g_66e380[k]->obj_08->id_04);
                    if (u && path->FindIndex_4A7240(u->id_04) != 1) {
                        TPtList_4A6E60* lp = ORD->LastPath_4A6A10();
                        if (!lp || lp->FindIndex_4A7240(u->id_04) != 1) {
                            if (ORD->target_24 >= 0 && u->id_04 == ORD->target_24)
                                hitTarget = 1;
                            unsigned t = path->field_1c;
                            if (t < (unsigned)u->MoveTime_407CF0())
                                ++blocked;
                        }
                    }
                }
            }
            if (g_66e3f4 == 1 && hitTarget == 1) {
                ORD->SetCategory_4A6B90(0, 1);
                ORD->SetCategory_4A6B90(2, 1);
                continue;
            }
            if (blocked > 0) {
                TUGOrder* nx = ORD->next_04;
                if (!nx)
                    goto reset_ret1;
                nx->field_1c = 2;
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                continue;
            }
        }
        if (target) {
            RGE_Action_Object* t = World()->GetObject_5EA420(ORD->target_24);
            TUGOrder* o3 = ORD;
            if (fabs(t->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]) - o3->range_20) < g_61c590) {
                o3->SetCategory_4A6B90(0, 1);

                continue;
            }
        } else if (!((g_62187c & PathFlags488930(path).v) > 0) && ORD->range_20 > 0.1f) {
            TUGPath_488930* lp = (TUGPath_488930*)ORD->LastPath_4A6A10();
            if (lp) {
                Vector3 d6;
                d6 = POS - lp->At_4A6EE0(lp->count_0c - 1);
                if (Mag488930(d6) - ORD->range_20 < 1e-7f) {
                    ORD->Reset_4A6990();
                    slot_31();
                    return 1;
                }
            }
        }
        break;
    }
    {
        h = dir_10;
        h.y = 0.0f;
        float m = (float)sqrt(h.x * h.x + h.z * h.z);
        h.x /= m;
        h.y /= m;
        h.z = h.z / m;

        float turn = ((C_cluster_489C60*)this)->Turn_489D40(&h, &dir, World()->DeltaSec_5EB2F0(), 1);
        Rotate_48A010(*(int*)&turn);
        Vat_28(*(int*)&path_z_B0);
        return 1;
    }
fail_ret0:
    ORD->Fail_4A6B70();
    ORD->Reset_4A6990();
    slot_31();
ret0:
    return 0;
reset_ret1:
    ORD->Reset_4A6990();
    slot_31();
    return 1;
}
#undef ORD
#undef POS
#endif
