#include "C_vt62A0C0.hpp"
#include "sim/C_vt627844.hpp"   // downcasts of folded views
#include "C_cluster_411D20.hpp"
#include <math.h>

#ifndef MATCHED_NATIVE
class C_vt62A0C0_584C90 : public C_cluster_411D20 {
public:
    C_vt62A0C0_584C90(int a, int b);
    virtual void vslot_00();
};

#endif

// 0x584F20 — slot 22: order object id; classes 9/0xA/0xF through slot 24,
// the rest through the base 0x4157E0.
#include "ui/C_vt621200.hpp"   // folded: Type584F20, T585C50Type
#include "sim/C_vt627094.hpp"   // folded: Obj584F20
#include "engine-late/C_vt62D238.hpp"   // folded: T585060World, Tbl584F20
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627428.hpp"   // folded: Unit584F20, T62AAE0Obj, Vt533FF0, T62AAE0XGObj

// 0x585060 — slot 53 (notify). 0x200 (transport types 0x7A/0xD8 on task
// 0x265, player active): step away from the target, averaged with every
// tracked id (slot +0x9C). 0x20F (random against the player's +0x16C4):
// record the attacker and answer the attack by order / task. 0x1F9/0x1FA:
// the task finished. 0x1FB/0x1FC/0x202: retry the 0x265 / 0x278 / 0x261 /
// 0x25A / 0x25D task or drop it. The rest go to the base handler 0x417A40.
// WIP: full size, layout identical; only scratch-register rotation left (vptr loads
// eax<->edx): 0x278 branch V_3C (orig edx), the shared done block (V_54 orig eax,
// V_1C orig edx) and the 0x261 V_BC (orig eax). Tried switch(task_30) (jump table),
// duplicated drop/none tails (no merge), permute.py 5x48 (no gain).
// W8 ralog -l: picks L341..L338 match; the original needs one extra eax pick
// between the 0x265 slot_24 test and the 0x278 V_3C, and again before `done`.
// A duplicated drop tail in the 0x265 arm merges but shifts nothing (3 picks);
// a duplicated none tail doesn't merge.
#ifndef MATCHED_NATIVE
struct S585060Note { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T585060Owner;
#include "sim/C_vt627094.hpp"   // folded: T585060Obj
class T585060Owner {
public:
#define S585060(n) virtual void s##n();
#define S585060x8(n) S585060(n##0) S585060(n##1) S585060(n##2) S585060(n##3) S585060(n##4) \
    S585060(n##5) S585060(n##6) S585060(n##7)
    S585060x8(a) S585060x8(b) S585060x8(c) S585060x8(d) S585060x8(e) S585060x8(f) S585060x8(g)
    S585060x8(h) S585060(i0) S585060(i1) S585060(i2) S585060(i3) S585060(i4) S585060(i5)
    S585060(i6)
    virtual void Notify_11C(int a, int b, int type, int c, int d, int e);   // +0x11C
    char pad_04[0x8c - 4];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0x16c4 - 0xa0];
    unsigned char f16c4;          // +0x16C4
    int F_48F970();
};
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this body needs its +0x108..+0x1BC slots.
class T585060Unit {
public:
    S585060x8(m) S585060x8(n) S585060x8(o) S585060x8(p) S585060x8(q) S585060x8(r) S585060x8(s)
    S585060x8(t) S585060(u0) S585060(u1)
    virtual void V_108(int f);    // +0x108
    S585060(u3)
    virtual float V_110();        // +0x110
    S585060(u5) S585060(u6) S585060(u7) S585060(v0) S585060(v1)
    virtual float V_128();        // +0x128
    S585060(v7) S585060x8(w)
    virtual char V_150();         // +0x150
    S585060(y0) S585060(y1) S585060(y2) S585060(y3) S585060(y4) S585060(y5) S585060(y6)
    virtual void Notify_170(int a, int b, int type, int c, int d, int e);   // +0x170
    S585060x8(z) S585060x8(A) S585060(B0) S585060(B1)
    virtual int V_1BC(int id, float r, int a, int b, int c, int d);   // +0x1BC
#undef S585060x8
#undef S585060
    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;          // +0x08
    T585060Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float Dist_52B460(RGE_Static_Object* o);
};
extern "C" int __cdecl rand_5FCA45();
#define U_585060 ((T585060Unit*)unit_04)
#undef U_585060
#endif

MATCH_FUNC(0x589AE0)
int TribeCivilianUnitAIModule::M_589AE0(int unused)
{
    (void)unused;
    return 5;
}

void __cdecl sub_4BE980(int fd, void* buf, int n);

// 0x4C-byte record (ctor 0x589AF0, load 0x589B70): sim/S589AF0.hpp.
#include "sim/S589AF0.hpp"

extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x589AF0 — record constructor: kind 1, id, everything else cleared (-1 ids).
MATCH_FUNC(0x589AF0)
RGE_Task* RGE_Task::Init_589AF0(short id)
{
    taskId_02 = id;
    kind_00 = 1;
    isDefault_04 = 0;
    id_06 = 0;
    class_08 = 0;
    type_0a = 0;
    terrain_0e = -1;
    resIn_14 = -1;
    resMult_16 = -1;
    resOut_18 = -1;
    resUnused_1a = -1;
    workValue1_1c = 0;
    workValue2_20 = 0;
    workRange_24 = 0;
    autoSearch_28 = 0;
    searchWait_2c = 0;
    weak_0c = 0;
    combatLevel_0d = 0;
    gatherType_30 = 0;
    workFlag2_32 = 0;
    kind_10 = 0;
    live_11 = 0;
    pickForBuild_12 = 0;
    moveGfx_34 = 0;
    procGfx_38 = 0;
    workGfx_3c = 0;
    carryGfx_40 = 0;
    gatherSnd_44 = 0;
    depositSnd_48 = 0;
    return this;
}

// 0x589B70 — read the record from the cached file fd field by field (0x4BE980),
// then six short ids resolved through tab_a (+0x34..+0x40) and tab_b
// (+0x44, +0x48); id -1 gives null. The record has no vtable: it is the
// 0x4C-byte entry next to TribeCivilianUnitAIModule (ctor 0x589AF0), not that class.
MATCH_FUNC(0x589B70)
void RGE_Task::Load_589B70(int fd, void** tab_a, void** tab_b)
{
    short id;
    sub_4BE980(fd, &taskId_02, 2);
    sub_4BE980(fd, &isDefault_04, 1);
    sub_4BE980(fd, &id_06, 2);
    sub_4BE980(fd, &class_08, 2);
    sub_4BE980(fd, &type_0a, 2);
    sub_4BE980(fd, &terrain_0e, 2);
    sub_4BE980(fd, &resIn_14, 2);
    sub_4BE980(fd, &resMult_16, 2);
    sub_4BE980(fd, &resOut_18, 2);
    sub_4BE980(fd, &resUnused_1a, 2);
    sub_4BE980(fd, &workValue1_1c, 4);
    sub_4BE980(fd, &workValue2_20, 4);
    sub_4BE980(fd, &workRange_24, 4);
    sub_4BE980(fd, &autoSearch_28, 1);
    sub_4BE980(fd, &searchWait_2c, 4);
    sub_4BE980(fd, &weak_0c, 1);
    sub_4BE980(fd, &combatLevel_0d, 1);
    sub_4BE980(fd, &gatherType_30, 2);
    sub_4BE980(fd, &workFlag2_32, 2);
    sub_4BE980(fd, &kind_10, 1);
    sub_4BE980(fd, &live_11, 1);
    sub_4BE980(fd, &pickForBuild_12, 1);
    sub_4BE980(fd, &id, 2);
    moveGfx_34 = (id == -1) ? 0 : (RGE_Sprite*)tab_a[id];
    sub_4BE980(fd, &id, 2);
    procGfx_38 = (id == -1) ? 0 : (RGE_Sprite*)tab_a[id];
    sub_4BE980(fd, &id, 2);
    workGfx_3c = (id == -1) ? 0 : (RGE_Sprite*)tab_a[id];
    sub_4BE980(fd, &id, 2);
    carryGfx_40 = (id == -1) ? 0 : (RGE_Sprite*)tab_a[id];
    sub_4BE980(fd, &id, 2);
    gatherSnd_44 = (id == -1) ? 0 : (RGE_Sound*)tab_b[id];
    sub_4BE980(fd, &id, 2);
    depositSnd_48 = (id == -1) ? 0 : (RGE_Sound*)tab_b[id];
}

// 0x589D90 — text form of 0x589B70: one fscanf line ("%hd ... %f ...", 28
// fields; byte fields go through short temps), then the six ids resolved.
MATCH_FUNC(0x589D90)
void RGE_Task::LoadText_589D90(void* f, void** tab_a, void** tab_b)
{
    short b04, b0c, b0d, b28, b10, b11, b12;
    short i0, i1, i2, i3, i4, i5;
    fscanf_5FE1FC(f, "%hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %f %f %f %hd %f %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd",
        &taskId_02, &b04, &id_06, &class_08,
        &type_0a, &terrain_0e, &resIn_14, &resMult_16, &resOut_18, &resUnused_1a,
        &workValue1_1c, &workValue2_20, &workRange_24, &b28, &searchWait_2c, &b0c, &b0d,
        &gatherType_30, &workFlag2_32, &b10, &b11, &b12,
        &i0, &i1, &i2, &i3, &i4, &i5);
    isDefault_04 = (char)b04;
    weak_0c = (char)b0c;
    combatLevel_0d = (char)b0d;
    autoSearch_28 = (char)b28;
    kind_10 = (char)b10;
    live_11 = (char)b11;
    pickForBuild_12 = (char)b12;
    moveGfx_34 = (i0 == -1) ? 0 : (RGE_Sprite*)tab_a[i0];
    procGfx_38 = (i1 == -1) ? 0 : (RGE_Sprite*)tab_a[i1];
    workGfx_3c = (i2 == -1) ? 0 : (RGE_Sprite*)tab_a[i2];
    carryGfx_40 = (i3 == -1) ? 0 : (RGE_Sprite*)tab_a[i3];
    gatherSnd_44 = (i4 == -1) ? 0 : (RGE_Sound*)tab_b[i4];
    depositSnd_48 = (i5 == -1) ? 0 : (RGE_Sound*)tab_b[i5];
}

// 0x589F20 — write the record (0x4BEBD0) field by field in load order, then
// the six refs as ids (+0x72 on the first four, +0x0C on the last two; -1 = null).
MATCH_FUNC(0x589F20)
void RGE_Task::Save_589F20(int fd)
{
    short id;
    sub_4BEBD0(fd, &kind_00, 2);
    sub_4BEBD0(fd, &taskId_02, 2);
    sub_4BEBD0(fd, &isDefault_04, 1);
    sub_4BEBD0(fd, &id_06, 2);
    sub_4BEBD0(fd, &class_08, 2);
    sub_4BEBD0(fd, &type_0a, 2);
    sub_4BEBD0(fd, &terrain_0e, 2);
    sub_4BEBD0(fd, &resIn_14, 2);
    sub_4BEBD0(fd, &resMult_16, 2);
    sub_4BEBD0(fd, &resOut_18, 2);
    sub_4BEBD0(fd, &resUnused_1a, 2);
    sub_4BEBD0(fd, &workValue1_1c, 4);
    sub_4BEBD0(fd, &workValue2_20, 4);
    sub_4BEBD0(fd, &workRange_24, 4);
    sub_4BEBD0(fd, &autoSearch_28, 1);
    sub_4BEBD0(fd, &searchWait_2c, 4);
    sub_4BEBD0(fd, &weak_0c, 1);
    sub_4BEBD0(fd, &combatLevel_0d, 1);
    sub_4BEBD0(fd, &gatherType_30, 2);
    sub_4BEBD0(fd, &workFlag2_32, 2);
    sub_4BEBD0(fd, &kind_10, 1);
    sub_4BEBD0(fd, &live_11, 1);
    sub_4BEBD0(fd, &pickForBuild_12, 1);
    id = (moveGfx_34 == 0) ? -1 : moveGfx_34->field_72;
    sub_4BEBD0(fd, &id, 2);
    id = (procGfx_38 == 0) ? -1 : procGfx_38->field_72;
    sub_4BEBD0(fd, &id, 2);
    id = (workGfx_3c == 0) ? -1 : workGfx_3c->field_72;
    sub_4BEBD0(fd, &id, 2);
    id = (carryGfx_40 == 0) ? -1 : carryGfx_40->field_72;
    sub_4BEBD0(fd, &id, 2);
    id = (gatherSnd_44 == 0) ? -1 : *(short*)((char*)gatherSnd_44 + 0xc);
    sub_4BEBD0(fd, &id, 2);
    id = (depositSnd_48 == 0) ? -1 : *(short*)((char*)depositSnd_48 + 0xc);
    sub_4BEBD0(fd, &id, 2);
}

// 0x585C50 — slot 58: with no task yet (or a forced a), board the nearest
// transport within 10 (class 0x6D, then 0x34) that has room: unit +0x180 =
// 0x2D and order it in (+0x308); otherwise the base 0x416610.
#ifndef MATCHED_NATIVE
class RGE_Action_Object;
class T585C50Objs {
public:
    RGE_Action_Object* Find_49A920(int type, float x, float y, int a, int b, void* self);
    RGE_Action_Object* Find_49AAD0(int type, float x, float y, int a, int b, void* self);
};
struct T585C50Load { int f0; int count_4; };
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this call needs the +0x308 order slot and the transport fields.
#include "app/C_vt61CE24.hpp"   // folded: T585C50Unit
#endif
