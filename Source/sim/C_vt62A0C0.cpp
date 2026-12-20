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

// 0x584C90 — C_vt62A0C0 constructor: 37-entry type table.
MATCH_FUNC(0x584C90)
C_vt62A0C0_584C90::C_vt62A0C0_584C90(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x25;
    types_160 = new int[0x25];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 7;
        types_160[2] = 8;
        types_160[3] = 9;
        types_160[4] = 0xa;
        types_160[5] = 0xf;
        types_160[6] = 0x11;
        types_160[7] = 0x12;
        types_160[8] = 0x20;
        types_160[9] = 0x21;
        types_160[10] = 0x1b;
        types_160[11] = 0x31;
        types_160[12] = 0x27;
        types_160[13] = 0x34;
        types_160[14] = 0x3a;
        types_160[15] = 0;
        types_160[16] = 4;
        types_160[17] = 0x1a;
        types_160[18] = 0x18;
        types_160[19] = 6;
        types_160[20] = 0x23;
        types_160[21] = 0x19;
        types_160[22] = 0xc;
        types_160[23] = 0x17;
        types_160[24] = 0x24;
        types_160[25] = 0x1c;
        types_160[26] = 0x16;
        types_160[27] = 0x2c;
        types_160[28] = 0x2e;
        types_160[29] = 0x2d;
        types_160[30] = 0x2f;
        types_160[31] = 0x32;
        types_160[32] = 0x34;
        types_160[33] = 0x37;
        types_160[34] = 0x38;
        types_160[35] = 0x39;
        types_160[36] = 0x13;
    }
    f169 = 0;
}
#endif


// 0x584EF0 — slot 9: unit classes this expert handles (7-10, 0xF, 0x20).
MATCH_FUNC(0x584EF0)
int C_vt62A0C0::Handles_584EF0(int cls)
{
    if (cls == 7 || cls == 9 || cls == 0xa || cls == 0xf || cls == 8 || cls == 0x20)
        return 1;
    return 0;
}

// 0x584F20 — slot 22: order object id; classes 9/0xA/0xF through slot 24,
// the rest through the base 0x4157E0.
struct Type584F20 { char pad_00[0x16]; short f16; };
struct Obj584F20 {
    char pad_00[8];
    Type584F20* type_8;           // +0x08
    char pad_0c[0x38 - 0xc];
    float x_38, y_3c, z_40;       // +0x38
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct Unit584F20 {
    char pad_00[0xc];
    C_vt622368* info_c;           // +0x0C
    int M_537DE0(int id, int a2);
};
MATCH_FUNC(0x584F20)
int C_vt62A0C0::Order_584F20(int id, int a2)
{
#ifndef MATCHED_NATIVE
    Obj584F20* o = ((Obj584F20*)unit_04->info_c->world_8c->GetObject_5EA420(id));
    if (!o)
        return 0;
    int c = o->type_8->f16;
    if (c == 9 || c == 0xa || c == 0xf)
        return slot_24(id, a2);
    return Base_4157E0(id, a2);
#else
    return 0;
#endif
}

MATCH_FUNC(0x584F80)
int __stdcall C_vt62A0C0::M_584F80(char* p)
{
    if (p == 0)
        return 0;
    char* o = *(char**)(p + 8);
    short id = *(short*)(o + 0x16);
    if (id == 1 || id == 0x2a)
        return 0;
    return 1;
}

// 0x584FB0 — slot 10: unit types this expert handles (0x2C1, 0x2C5, 0x2C9).
MATCH_FUNC(0x584FB0)
int C_vt62A0C0::HandlesType_584FB0(int type)
{
    if (type == 0x2c1 || type == 0x2c5 || type == 0x2c9)
        return 1;
    return 0;
}

// 0x584FE0 — slot 47: group of a unit class, -1 if none.
MATCH_FUNC(0x584FE0)
int C_vt62A0C0::Group_584FE0(int cls)
{
    switch (cls) {
    case 7:
        return 1;
    case 0x20:
        return 4;
    case 8:
        return 3;
    case 0xf:
        return 0;
    case 5: case 0x1f: case 0x21:
        return 2;
    }
    return -1;
}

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
    C_vt62D238* world_8c;       // +0x8C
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
    C_vt621200* type_8;          // +0x08
    T585060Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float Dist_52B460(C_vt627094* o);
};
extern "C" int __cdecl rand_5FCA45();
#define U_585060 ((T585060Unit*)unit_04)
WIP_FUNC(0x585060)
int C_vt62A0C0::Notify_585060(S585060Note* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x200: {
        if (!U_585060->owner_c->F_48F970())
            goto dflt;
        short id = U_585060->type_8->id_10;
        if (id != 0x7a && id != 0xd8)
            goto dflt;
        if (task_30 != 0x265)
            break;
        C_vt627094* o = U_585060->owner_c->world_8c->GetObject_5EA420(target_34);
        if (!o || o->object_state_48 > 2)
            goto dflt;
        float r = U_585060->V_128();
        float gap = r - U_585060->Dist_52B460(o);
        if (gap < 1.0f)
            goto dflt;
        float dx = o->world_x_38 - U_585060->x_38;
        float dy = o->world_y_3c - U_585060->y_3c;
        V_10(U_585060->id_4, 0x2c9, target_34, -1, f3c, f40, f44, f48, 0, 1, f2c);
        for (int i = 0; i < num_a0; i++) {
            if (At(i) != target_34) {
                C_vt627094* q = U_585060->owner_c->world_8c->GetObject_5EA420(At(i));
                if (q) {
                    dx += q->world_x_38 - U_585060->x_38;
                    dy += q->world_y_3c - U_585060->y_3c;
                }
            }
        }
        float len = (float)sqrt(dy * dy + dx * dx);
        float ax = -(dx / len * gap);
        float nx = ax + U_585060->x_38;
        float ay = -(dy / len * gap);
        float ny = ay + U_585060->y_3c;
        if (V_9C(nx, ny, U_585060->z_40, 0, 1) == 1)
            return 3;
        break;
    }
    case 0x20f:
        if (U_585060->owner_c->f16c4 > rand_5FCA45() * 100 / 0x7fff)
            goto ret2;
    case 0x1f4: {
        F_413580(n);
        if (n->p2_10 <= 0) {
            U_585060->owner_c->Notify_11C(U_585060->id_4, U_585060->id_4, 0x209, n->caller_0, 0, 0);
            F_419700(t);
            return 4;
        }
        C_vt627094* a = Lookup_419790(n->caller_0);
        C_vt627094* b = Lookup_419790(target_34);
        if (!a)
            goto ret2;
        if (U_585060->owner_c->F_48F970())
            V_20(U_585060->x_38, U_585060->y_3c, 1);
        U_585060->owner_c->Notify_11C(U_585060->id_4, U_585060->id_4, 0x201, n->caller_0, 0, 0);
        if (U_585060->owner_c->F_48F970() == 1)
            goto ret2;
        if (!Contains(n->caller_0) && !U_585060->owner_c->F_48F970() && target_34 != n->caller_0)
            F_417250(n->caller_0);
        AddUnique(n->caller_0);
        U_585060->V_108(1);
        float w = U_585060->V_110();
        int c = (unsigned char)U_585060->V_150();
        if ((order_28 == 0x2c6 || order_28 == 0x2cd) && w > 0.0f)
            break;
        if (order_28 == 0x2bc)
            break;
        if (order_28 == 0x2c9 && c == 0xc && b && b->master_08->cls_16 == 0xa
            && !((T585060Owner*)a->owner_0c)->id_9c)
            break;
        if (order_28 == 0x2ce)
            break;
        if (order_28 == 0x2c9 && c == 0xf)
            break;
        if (!((T585060Owner*)a->owner_0c)->id_9c) {
            if (order_28 != -1 && a->id_04 != target_34) {
                V_10(U_585060->id_4, order_28, target_34, -1, f3c, f40, f44, f48, 0, 0, f2c);
                order_28 = 0x2bc;
                f2c = 0x64;
                V_58(n->caller_0, 1);
                f168 = 1;
                return 3;
            }
            V_58(n->caller_0, 1);
            return 3;
        }
        if (task_30 != 0x262 || w == 0.0f) {
            V_10(U_585060->id_4, order_28, target_34, -1, f3c, f40, f44, f48, 0, 0, f2c);
            slot_21(1);
            V_E8(1);
        }
        return 3;
    }
    case 0x1f9:
    case 0x1fa:
        if (task_30 != n->p1_c)
            goto ret2;
        goto done;
    case 0x1fb:
    case 0x1fc:
    case 0x202: {
        int id, r;
        if (task_30 == 0x258)
            goto dflt;
        if (task_30 == 0x265) {
            id = f38;
            if (id == -1) {
                id = f5c;
                if (id == -1) {
                    id = n->p2_10;
                    if (id == -1)
                        goto done;
                }
            }
            r = V_BC(id);
            if (r != -1) {
                if (r == 0)
                    r = V_40(0, n->p3_14, 2, 0);
                else
                    r = V_40(r, n->p3_14, -1, 0);
            } else if (id == 0x31)
                r = V_3C(id, -1, -1, -1, 1, 0);
            else
                r = V_3C(id, -1, -1, -1, -1, 0);
            if (r == -1)
                goto none;
            if (slot_24(r, 1) == 1)
                return 3;
            goto drop;
        }
        if (task_30 == 0x278) {
            r = V_3C(0x3a, -1, 2, -1, -1, 0);
            if (r == -1)
                goto none;
            if (V_E4(r, 1) == 1)
                return 3;
            goto drop;
        }
        if (task_30 == 0x261) {
            id = f38;
            if (id == -1) {
                id = f5c;
                if (id == -1) {
                    id = n->p2_10;
                    if (id == -1) {
                    done:
                        F_416D20();
                        slot_21(1);
                        V_1C(n);
                    ret2:
                        return 2;
                    }
                }
            }
            r = V_BC(id);
            if (r != -1)
                r = V_40(r, n->p3_14, -1, 0);
            else if (n->p2_10 != 0x31)
                r = V_3C(id, -1, -1, -1, -1, 0);
            else
                r = V_3C(id, -1, -1, 0x32, 1, 0);
            if (r != -1) {
                if (V_64(r, 1) == 1)
                    return 3;
            drop:
                F_416D20();
                slot_21(1);
                V_1C(n);
            } else {
            none:
                if (U_585060->owner_c->F_48F970() == 1) {
                again:
                    F_416D20();
                    slot_21(1);
                    V_1C(n);
                }
            }
        tail:
            if (n->type_8 == 0x202)
                break;
            if (task_30 == 0x278)
                return 2;
            goto final;
        }
        if (task_30 == 0x25a) {
            int ids[5];
            int d[5];
            ids[0] = V_3C(3, 3, 0, -1, -1, &d[0]);
            ids[1] = V_3C(0x1b, 3, 0, -1, -1, &d[1]);
            ids[2] = V_3C(0x27, 3, 0, -1, -1, &d[2]);
            ids[3] = V_3C(0x34, 3, 0, -1, -1, &d[3]);
            ids[4] = V_3C(0x31, 3, 0, -1, -1, &d[4]);
            int best = -1;
            int bd = 9999;
            for (int k = 0; k < 5; k++) {
                if (ids[k] != -1 && d[k] < bd) {
                    best = ids[k];
                    bd = d[k];
                }
            }
            if (best != -1 && U_585060->V_1BC(best, 0.1f, 0, -1, -1, 0) == 1) {
                if (V_74(best, 1) == 1)
                    return 3;
            } else {
                C_vt627094* o = Lookup_419790(target_34);
                if (o && U_585060->Dist_52B460(o) > 4.0f)
                    V_8C(f3c, f40, f44, 1.0f, 1, 0);
            }
            if (U_585060->owner_c->F_48F970())
                U_585060->Notify_170(U_585060->id_4, U_585060->id_4, 0x1fa, 0x25a, 0, 0);
            goto tail;
        }
        if (task_30 == 0x25d) {
            int x, y;
            if (V_44(&x, &y, 1) == 1) {
                F_4156B0(x, y);
                if (V_7C(x, y, 1))
                    return 3;
            }
            goto again;
        }
        goto tail;
    final:
        F_416D20();
        slot_21(1);
        V_1C(n);
        break;
    }
    default:
        goto dflt;
    }
    return 2;
dflt:
    return Notify_417A40(n, t);
}
#undef U_585060
#endif

MATCH_FUNC(0x589AE0)
int C_vt62A0C0::M_589AE0(int unused)
{
    (void)unused;
    return 5;
}

void __cdecl sub_4BE980(int fd, char* buf, int n);

// 0x4C-byte record (ctor 0x589AF0, load 0x589B70): sim/S589AF0.hpp.
#include "sim/S589AF0.hpp"

extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x589AF0 — record constructor: kind 1, id, everything else cleared (-1 ids).
MATCH_FUNC(0x589AF0)
S589AF0* S589AF0::Init_589AF0(short id)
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
// 0x4C-byte entry next to C_vt62A0C0 (ctor 0x589AF0), not that class.
MATCH_FUNC(0x589B70)
void S589AF0::Load_589B70(int fd, void** tab_a, void** tab_b)
{
    short id;
    sub_4BE980(fd, (char*)&taskId_02, 2);
    sub_4BE980(fd, (char*)&isDefault_04, 1);
    sub_4BE980(fd, (char*)&id_06, 2);
    sub_4BE980(fd, (char*)&class_08, 2);
    sub_4BE980(fd, (char*)&type_0a, 2);
    sub_4BE980(fd, (char*)&terrain_0e, 2);
    sub_4BE980(fd, (char*)&resIn_14, 2);
    sub_4BE980(fd, (char*)&resMult_16, 2);
    sub_4BE980(fd, (char*)&resOut_18, 2);
    sub_4BE980(fd, (char*)&resUnused_1a, 2);
    sub_4BE980(fd, (char*)&workValue1_1c, 4);
    sub_4BE980(fd, (char*)&workValue2_20, 4);
    sub_4BE980(fd, (char*)&workRange_24, 4);
    sub_4BE980(fd, (char*)&autoSearch_28, 1);
    sub_4BE980(fd, (char*)&searchWait_2c, 4);
    sub_4BE980(fd, (char*)&weak_0c, 1);
    sub_4BE980(fd, (char*)&combatLevel_0d, 1);
    sub_4BE980(fd, (char*)&gatherType_30, 2);
    sub_4BE980(fd, (char*)&workFlag2_32, 2);
    sub_4BE980(fd, (char*)&kind_10, 1);
    sub_4BE980(fd, (char*)&live_11, 1);
    sub_4BE980(fd, (char*)&pickForBuild_12, 1);
    sub_4BE980(fd, (char*)&id, 2);
    moveGfx_34 = (id == -1) ? 0 : (C_cluster_525610*)tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    procGfx_38 = (id == -1) ? 0 : (C_cluster_525610*)tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    workGfx_3c = (id == -1) ? 0 : (C_cluster_525610*)tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    carryGfx_40 = (id == -1) ? 0 : (C_cluster_525610*)tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    gatherSnd_44 = (id == -1) ? 0 : (C_cluster_51FB60*)tab_b[id];
    sub_4BE980(fd, (char*)&id, 2);
    depositSnd_48 = (id == -1) ? 0 : (C_cluster_51FB60*)tab_b[id];
}

// 0x589D90 — text form of 0x589B70: one fscanf line ("%hd ... %f ...", 28
// fields; byte fields go through short temps), then the six ids resolved.
MATCH_FUNC(0x589D90)
void S589AF0::LoadText_589D90(void* f, void** tab_a, void** tab_b)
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
    moveGfx_34 = (i0 == -1) ? 0 : (C_cluster_525610*)tab_a[i0];
    procGfx_38 = (i1 == -1) ? 0 : (C_cluster_525610*)tab_a[i1];
    workGfx_3c = (i2 == -1) ? 0 : (C_cluster_525610*)tab_a[i2];
    carryGfx_40 = (i3 == -1) ? 0 : (C_cluster_525610*)tab_a[i3];
    gatherSnd_44 = (i4 == -1) ? 0 : (C_cluster_51FB60*)tab_b[i4];
    depositSnd_48 = (i5 == -1) ? 0 : (C_cluster_51FB60*)tab_b[i5];
}

// 0x589F20 — write the record (0x4BEBD0) field by field in load order, then
// the six refs as ids (+0x72 on the first four, +0x0C on the last two; -1 = null).
MATCH_FUNC(0x589F20)
void S589AF0::Save_589F20(int fd)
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
    id = (moveGfx_34 == 0) ? -1 : *(short*)((char*)moveGfx_34 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (procGfx_38 == 0) ? -1 : *(short*)((char*)procGfx_38 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (workGfx_3c == 0) ? -1 : *(short*)((char*)workGfx_3c + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (carryGfx_40 == 0) ? -1 : *(short*)((char*)carryGfx_40 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (gatherSnd_44 == 0) ? -1 : *(short*)((char*)gatherSnd_44 + 0xc);
    sub_4BEBD0(fd, &id, 2);
    id = (depositSnd_48 == 0) ? -1 : *(short*)((char*)depositSnd_48 + 0xc);
    sub_4BEBD0(fd, &id, 2);
}

// 0x585BB0 — slot 57: take over object id (unless the 0x278 task is already
// set and a2 is 0): when the unit accepts it (0x537DE0), switch to task 0x278
// and record the object's class and position (or -1 / origin if it is gone).
MATCH_FUNC(0x585BB0)
int C_vt62A0C0::Take_585BB0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    if ((a2 != 0 || task_30 != 0x278) && unit_04->M_537DE0(id, a2) == 1) {
        Obj584F20* o = ((Obj584F20*)unit_04->info_c->world_8c->GetObject_5EA420(id));
        SetTask_412BF0(0x278);
        if (!o)
            Note_416DA0(id, -1, 0.0f, 0.0f, 0.0f);
        else
            Note_416DA0(id, o->type_8->f16, o->x_38, o->y_3c, o->z_40);
        return 1;
    }
#endif
    return 0;
}

// 0x585C50 — slot 58: with no task yet (or a forced a), board the nearest
// transport within 10 (class 0x6D, then 0x34) that has room: unit +0x180 =
// 0x2D and order it in (+0x308); otherwise the base 0x416610.
#ifndef MATCHED_NATIVE
class C_vt61CE24;
class T585C50Objs {
public:
    C_vt61CE24* Find_49A920(int type, float x, float y, int a, int b, void* self);
    C_vt61CE24* Find_49AAD0(int type, float x, float y, int a, int b, void* self);
};
struct T585C50Owner {
    char pad_00[0x78];
    T585C50Objs* objs_78;         // +0x78
    char pad_7c[0x9c - 0x7c];
    int id_9c;                    // +0x9C
    int M_48F970();
};
struct T585C50Type { char pad_00[0x30]; unsigned char cap_30; };
struct T585C50Load { int f0; int count_4; };
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this call needs the +0x308 order slot and the transport fields.
#include "app/C_vt61CE24.hpp"   // folded: T585C50Unit
#endif
MATCH_FUNC(0x585C50)
int C_vt62A0C0::Board_585C50(int a)
{
#ifndef MATCHED_NATIVE
    if (((T585C50Owner*)((C_vt61CE24*)unit_04)->owner_0c)->M_48F970()) {
        if ((f169 == 2 || f169 == 3) && ((T585C50Owner*)((C_vt61CE24*)unit_04)->owner_0c)->id_9c != 0)
            return 0;
        if (a == 0 && task_30 != -1)
            return 0;
        float best = 10.0f;
        C_vt61CE24* pick = 0;
        C_vt61CE24* o = ((T585C50Owner*)((C_vt61CE24*)unit_04)->owner_0c)->objs_78->Find_49A920(
            0x6d, ((C_vt61CE24*)unit_04)->world_x_38, ((C_vt61CE24*)unit_04)->world_y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->world_x_38 - ((C_vt61CE24*)unit_04)->world_x_38;
            float dy = o->world_y_3c - ((C_vt61CE24*)unit_04)->world_y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < 10.0f) {
                best = d;
                pick = o;
            }
        }
        o = ((T585C50Owner*)((C_vt61CE24*)unit_04)->owner_0c)->objs_78->Find_49AAD0(
            0x34, ((C_vt61CE24*)unit_04)->world_x_38, ((C_vt61CE24*)unit_04)->world_y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->world_x_38 - ((C_vt61CE24*)unit_04)->world_x_38;
            float dy = o->world_y_3c - ((C_vt61CE24*)unit_04)->world_y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < best)
                pick = o;
        }
        int load = (pick && pick->objects_24) ? ((T585C50Load*)pick->objects_24)->count_4 : 0;
        if (pick && ((T585C50Type*)pick->master_08)->cap_30 > load) {
            ((C_vt627844*)unit_04)->field_180 = 0x2d;
            ((C_vt61CE24*)unit_04)->Order_408370(pick, pick->world_x_38, pick->world_y_3c, pick->world_z_40, 1, 3);
            return 1;
        }
    }
#endif
    return Flee_416610(a, -1);
}

MATCH_FUNC(0x585DC0)
int C_vt62A0C0::M_585DC0()
{
    if (this->order_28 == 0x2bc &&
        this->target_34 == -1)
        slot_21(0);
    return 9;
}
