// Unit AI (vtable 0x61D890), second TU: methods written while
// app/C_vt61D890.cpp was owned by another agent. Local views only (U413*),
// same layout as S413AI there; merge into that TU once it is free (re-verify
// with match.py after the move: VC6 carries per-TU state).
#include "Function.hpp"
#include "ui/C_cluster_494560.hpp"   // TPtList_4A6E60
#include "sim/C_vt62C1E0.hpp"        // game object g_6645c4 (+0x41C world)
#include <string.h>

extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);
extern int g_77224C[5];
struct U413Rec { int id; unsigned char val_4; unsigned char kind_5; char pad_6[2]; };
extern U413Rec* g_772260[5];
extern unsigned int g_61D804;

struct U413Note { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
class U413Grp { public: void F_46FA60(int id, int a, int caller, int b, int c); };
class U413Obj;
class U413World { public: U413Obj* Get_5EA420(int id); U413Grp* Get_5EB0F0(int id); };
class U413Player { public: char pad_00[0x8c]; U413World* world_8c; char pad_90[0xc]; int id_9c; };
class U413Master { public: char pad_00[0x16]; short type_16; };
class U413Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114(); virtual void u_118(); virtual void u_11C();
    virtual void u_120(); virtual void u_124(); virtual void u_128(); virtual void u_12C(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C();
    virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C();
    virtual void u_160(); virtual void u_164(); virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178();
    virtual int V_17C(float x, float y, float z, int a, int b, int c);   // +0x17C
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C();
    virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC(); virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC();
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8();
    virtual void V_1EC(float x, float y, float z);   // +0x1EC
    virtual void V_1F0();                            // +0x1F0
    virtual void u_1F4(); virtual void u_1F8();
    virtual TPtList_4A6E60* V_1FC(int* out);         // +0x1FC

    int id_04;                       // +0x04
    U413Master* master_08;           // +0x08
    U413Player* owner_0c;            // +0x0c
    char pad_10[0x28];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[0x78 - 0x49];
    int group_78;                    // +0x78
};
struct U413Ent { int a; int t; };
class U413AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14();
    virtual void m_18(); virtual void m_1C();
    virtual void V_20(float x, float y, int f);   // +0x20
    virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual void m_3C(); virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual int V_50(int type);   // +0x50

    void F_413580(U413Note* n);
    void F_417040(int player, int* ids, int* count, int max);
    int F_419200(int a, int t);
    int F_419820();
    int F_419850();
    int F_419960();
    void F_419980();

    U413Obj* unit_04;                // +0x04
    char pad_08[0x28 - 0x08];
    int order_28;                    // +0x28
    char pad_2c[4];
    int field_30;                    // +0x30
    char pad_34[0x140 - 0x34];
    int field_140;                   // +0x140
    char pad_144[0x180 - 0x144];
    TPtList_4A6E60* path_180;        // +0x180
    int field_184;                   // +0x184
    char pad_188[0x194 - 0x188];
    int nent_194;                    // +0x194
    int cap_198;                     // +0x198
    U413Ent* ent_19c;                // +0x19c
};

// 0x413580 — forward attack/convert notes (types 500 / 527) to the unit's group.
MATCH_FUNC(0x413580)
void U413AI::F_413580(U413Note* n)
{
    int g = unit_04->group_78;
    if (g == -1)
        return;
    U413Grp* grp = unit_04->owner_0c->world_8c->Get_5EB0F0(g);
    if (grp == 0)
        return;
    switch (n->type_8) {
    case 500:
    case 527:
        grp->F_46FA60(unit_04->id_04, 0, n->caller_0, 0, 0);
    }
}

// 0x414310 / 0x4145D0 — the unit AI's static target scorer (0x662C70, used
// only by 0x413810): Add() records one candidate (up to 128) and the min/max
// ranges, Score() turns them into weighted scores (10 / 75 / 10 + 5 bonus).
class T662AI;
class T662Player { public: int F_48F970(); };
class T662Obj;
class T662World { public: T662Obj* Get_5EA420(int id); };
struct T662Master { char pad_00[0x16]; short type_16; };
class T662Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();                 // +0x118
    virtual float V_11C();                 // +0x11C
    virtual float V_120(T662Obj* from);    // +0x120
    virtual float V_124();                 // +0x124
    virtual float V_128();                 // +0x128

    T662AI* AI_52BDA0();
    T662Player* Owner() { return owner_0c; }
    int id_04;                       // +0x04
    T662Master* master_08;           // +0x08
    T662Player* owner_0c;            // +0x0C
    char pad_10[0x30 - 0x10];
    float f_30;                      // +0x30
};
class T662AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual int V_C0(int id, int f);       // +0xC0
    int Target_412C00();
};
extern const float g_61D880;   // 5.0
extern const float g_61D884;   // 10.0
extern const float g_61D888;   // 75.0
extern const float g_61D88C;   // 10.0
struct T662Rec {
    int id_0;                    // +0x00
    unsigned char flag_4;        // +0x04
    char pad_5[3];
    float a_8;                   // +0x08
    float dist_c;                // +0x0C
    int idx_10;                  // +0x10
    float s1_14;                 // +0x14
    float s2_18;                 // +0x18
    float s3_1c;                 // +0x1C
    float s4_20;                 // +0x20
    float total_24;              // +0x24
};
class T662C70 {
public:
    float minD_00, maxD_04;      // +0x00
    float minA_08, maxA_0c;      // +0x08
    float minD2_10, maxD2_14;    // +0x10
    float minA2_18, maxA2_1c;    // +0x18
    int n_20, n_24, n_28, n_2c;  // +0x20
    int hits_30[12];             // +0x30
    float best_60;               // +0x60
    int bestId_64;               // +0x64
    T662Rec recs_68[0x80];       // +0x68
    int count_1468;              // +0x1468
    int sorted_146c[0x80];       // +0x146C ranked record indices

    void Add_414310(T662Obj* src, T662Obj* tgt, float dist, int idx);
    void Score_4145D0(float* w);
    void Sort_414720(T662Obj* u, char flagged);
};
// 0x414310 — record one candidate target of src at distance dist.
MATCH_FUNC(0x414310)
void T662C70::Add_414310(T662Obj* src, T662Obj* tgt, float dist, int idx)
{
    if (src == 0 || src->AI_52BDA0() == 0 || tgt == 0 || tgt->AI_52BDA0() == 0)
        return;
    if (count_1468 >= 0x80)
        return;
    recs_68[count_1468].id_0 = tgt->id_04;
    recs_68[count_1468].dist_c = dist;
    if (idx != -1)
        hits_30[idx]++;
    if (tgt->id_04 != src->AI_52BDA0()->Target_412C00())
        n_20++;
    if (tgt->V_118() > 0.0f) {
        recs_68[count_1468].flag_4 = 1;
        if (dist < best_60) {
            best_60 = dist;
            bestId_64 = tgt->id_04;
        }
        n_24++;
    } else
        recs_68[count_1468].flag_4 = 0;
    if (tgt->V_124() > 0.0f || tgt->AI_52BDA0()->V_C0(src->id_04, 1) == 1)
        n_28++;
    if (src->V_128() >= dist)
        n_2c++;
    if (dist < minD_00)
        minD_00 = dist;
    if (dist > maxD_04)
        maxD_04 = dist;
    float r = tgt->V_120(src);
    if (r <= 0.0000001f) {
        if (src->AI_52BDA0()->V_C0(tgt->id_04, 0) == 1)
            recs_68[count_1468].a_8 = 5.0f;
        else
            recs_68[count_1468].a_8 = 3.4028235e38f;
    } else
        recs_68[count_1468].a_8 = tgt->f_30 / r / src->V_11C();
    if (recs_68[count_1468].a_8 < minA_08)
        minA_08 = recs_68[count_1468].a_8;
    if (recs_68[count_1468].a_8 > maxA_0c)
        maxA_0c = recs_68[count_1468].a_8;
    if (src->AI_52BDA0()->Target_412C00() == tgt->id_04)
        recs_68[count_1468].s4_20 = g_61D880;
    else
        recs_68[count_1468].s4_20 = 0.0f;
    if (tgt->V_118() > 0.0f) {
        if (dist < minD2_10)
            minD2_10 = dist;
        if (dist > maxD2_14)
            maxD2_14 = dist;
        if (recs_68[count_1468].a_8 < minA2_18)
            minA2_18 = recs_68[count_1468].a_8;
        if (recs_68[count_1468].a_8 > maxA2_1c)
            maxA2_1c = recs_68[count_1468].a_8;
    }
    count_1468++;
}

// 0x4145D0 — score every record against the ranges (w = per-class weights).
MATCH_FUNC(0x4145D0)
void T662C70::Score_4145D0(float* w)
{
    float dA = maxA_0c - minA_08;
    float dD = maxD_04 - minD_00;
    float dA2 = maxA2_1c - minA2_18;
    float dD2 = maxD2_14 - minD2_10;
    for (int i = 0; i < count_1468; i++) {
        if (recs_68[i].flag_4 == 1) {
            if (dA2 < 0.0000001f)
                recs_68[i].s1_14 = g_61D884;
            else
                recs_68[i].s1_14 = g_61D884 - (recs_68[i].a_8 - minA2_18) / dA2 * g_61D884;
            if (dD2 < 0.0000001f)
                recs_68[i].s2_18 = g_61D888;
            else
                recs_68[i].s2_18 = g_61D888 - (recs_68[i].dist_c - minD2_10) / dD2 * g_61D888;
        } else {
            if (dA < 0.0000001f)
                recs_68[i].s1_14 = g_61D884;
            else
                recs_68[i].s1_14 = g_61D884 - (recs_68[i].a_8 - minA_08) / dA * g_61D884;
            if (dD < 0.0000001f)
                recs_68[i].s2_18 = g_61D888;
            else
                recs_68[i].s2_18 = g_61D888 - (recs_68[i].dist_c - minD_00) / dD * g_61D888;
        }
        if (recs_68[i].idx_10 != -1)
            recs_68[i].s3_1c = g_61D88C * w[recs_68[i].idx_10];
        else
            recs_68[i].s3_1c = 0.0f;
        recs_68[i].total_24 = recs_68[i].s4_20 + recs_68[i].s1_14 + recs_68[i].s3_1c + recs_68[i].s2_18;
    }
}

// 0x414720 — rank the scored records into sorted_146c (best total first,
// used flags in the 128-byte table 0x662BF0): flagged ones first when
// `flagged`, then (for players whose +4 is 1) live ones, then non-type-0x31,
// then type-0x31 targets, then the flagged ones last when not `flagged`.
// WIP: second ranking loop (V_128 test) swaps esi/edi (i vs record pointer)
// and the following loops' scratch registers rotate from it; everything
// else matches (n-before-memset order from permute.py).
extern unsigned char g_662BF0[0x80];
#pragma intrinsic(memset)
WIP_FUNC(0x414720)
void T662C70::Sort_414720(T662Obj* u, char flagged)
{
    int n = 0;
    memset(g_662BF0, 0, sizeof(g_662BF0));
    if (flagged == 1) {
        for (; n < n_24; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || !recs_68[i].flag_4)
                    continue;
                if (bv < recs_68[i].total_24 || best == -1) {
                    bv = recs_68[i].total_24;
                    best = i;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
    if (u->Owner()->F_48F970() == 1) {
        for (; n < count_1468; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                    continue;
                T662Obj* o = ((T662World*)g_6645c4->field_41c)->Get_5EA420(recs_68[i].id_0);
                if (o->V_128() < 0.0000001f)
                    continue;
                if (recs_68[i].total_24 > bv || best == -1) {
                    best = i;
                    bv = recs_68[i].total_24;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
    for (; n < count_1468; n++) {
        int best = -1;
        float bv = 0.0f;
        for (int i = 0; i < count_1468; i++) {
            if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                continue;
            T662Obj* o = ((T662World*)g_6645c4->field_41c)->Get_5EA420(recs_68[i].id_0);
            if (o->master_08->type_16 == 0x31)
                continue;
            if (recs_68[i].total_24 > bv || best == -1) {
                best = i;
                bv = recs_68[i].total_24;
            }
        }
        if (best == -1)
            break;
        sorted_146c[n] = best;
        g_662BF0[best] = 1;
    }
    for (; n < count_1468; n++) {
        int best = -1;
        float bv = 0.0f;
        for (int i = 0; i < count_1468; i++) {
            if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                continue;
            T662Obj* o = ((T662World*)g_6645c4->field_41c)->Get_5EA420(recs_68[i].id_0);
            if (o->master_08->type_16 != 0x31)
                continue;
            if (recs_68[i].total_24 > bv || best == -1) {
                best = i;
                bv = recs_68[i].total_24;
            }
        }
        if (best == -1)
            break;
        sorted_146c[n] = best;
        g_662BF0[best] = 1;
    }
    if (flagged == 0) {
        for (; n < n_24; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || !recs_68[i].flag_4)
                    continue;
                if (bv < recs_68[i].total_24 || best == -1) {
                    bv = recs_68[i].total_24;
                    best = i;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
}
#pragma function(memset)

// 0x417040 — collect up to `max` candidate target ids into ids[*count..]:
// player 0 = the gaia list (row 0, type 10 only), else rows 4..2 filtered by
// owner (-1 = any; row 3 also by V_50(type)), skipping ids already listed.
MATCH_FUNC(0x417040)
void U413AI::F_417040(int player, int* ids, int* count, int max)
{
    U413World* w = unit_04->owner_0c->world_8c;
    if (ids == 0 || *count >= max)
        return;
    int start = *count;
    V_20(unit_04->x_38, unit_04->y_3c, 1);
    if (player == 0) {
        for (int i = 0; i < g_77224C[0]; i++) {
            U413Obj* o = w->Get_5EA420(g_772260[0][i].id);
            if (o == 0 || o->state_48 > 2 || o->master_08->type_16 != 10)
                continue;
            if (start > 0) {
                int j;
                for (j = 0; j < *count; j++)
                    if (ids[j] == g_772260[0][i].id)
                        break;
                if (j < *count)
                    continue;
            }
            ids[*count] = g_772260[0][i].id;
            if (++*count >= max)
                return;
        }
        return;
    }
    for (int k = 4; k > 1; k--) {
        for (int i = 0; i < g_77224C[k]; i++) {
            U413Obj* o = w->Get_5EA420(g_772260[k][i].id);
            if (o == 0 || o->state_48 > 2)
                continue;
            if (player != -1 && o->owner_0c->id_9c != player)
                continue;
            if (k == 3 && !V_50(o->master_08->type_16))
                continue;
            if (start > 0) {
                int j;
                for (j = 0; j < *count; j++)
                    if (ids[j] == g_772260[k][i].id)
                        break;
                if (j < *count)
                    continue;
            }
            ids[*count] = g_772260[k][i].id;
            if (++*count >= max)
                return;
        }
    }
}

// 0x419200 — append (a, t) to the +0x19C pair list, doubling it (min 10)
// when full; new slots past the old count are filled with (-1, 0).
MATCH_FUNC(0x419200)
int U413AI::F_419200(int a, int t)
{
    if (nent_194 >= cap_198 || cap_198 == 0) {
        int nc = cap_198 * 2;
        if (nc <= 0)
            nc = 10;
        U413Ent* p = (U413Ent*)sub_5F8F60(nc * 8);
        if (p == 0)
            return 0;
        int i = 0;
        if (ent_19c != 0) {
            for (; i < nent_194; i++)
                p[i] = ent_19c[i];
            sub_5F90B0(ent_19c);
        }
        for (; i < cap_198; i++) {
            p[i].a = -1;
            p[i].t = 0;
        }
        ent_19c = p;
        cap_198 = nc;
    }
    ent_19c[nent_194].a = a;
    ent_19c[nent_194].t = t;
    nent_194++;
    return 1;
}

// 0x419820 — fetch the unit's current path list (+0x180, index into +0x184).
MATCH_FUNC(0x419820)
int U413AI::F_419820()
{
    path_180 = unit_04->V_1FC(&field_184);
    return path_180 != 0;
}

// 0x419850 — replay the stored path: every point as a waypoint (V_1EC),
// then move to the last one (V_17C) and set the order (0x2C7 / 0x263).
// WIP: the original recomputes n - 1 for each of the three GetAt(n - 1)
// calls (lea, lea, dec in place); VC6 here CSEs it into one register.
// Tried int/unsigned n, n + -1, --n in the x arg (hoisted), count re-reads.
WIP_FUNC(0x419850)
int U413AI::F_419850()
{
    if (path_180 == 0)
        return 0;
    unit_04->V_1F0();
    for (int i = 0; i < path_180->count_0c; i++)
        unit_04->V_1EC(path_180->GetAt_4A6EE0(i).x, path_180->GetAt_4A6EE0(i).z,
                       path_180->GetAt_4A6EE0(i).y);
    int n = path_180->count_0c;
    unit_04->V_17C(path_180->GetAt_4A6EE0(n - 1).x, path_180->GetAt_4A6EE0(n - 1).z,
                   path_180->GetAt_4A6EE0(n - 1).y, 0, 1, 0);
    order_28 = 0x2c7;
    field_30 = 0x263;
    field_140 = 0;
    return 1;
}

// 0x419960 — whether the path list carries any of the 0x61D804 flag bits.
MATCH_FUNC(0x419960)
int U413AI::F_419960()
{
    if (path_180 != 0 && (g_61D804 & path_180->flags_20.v) > 0)
        return 1;
    return 0;
}

// 0x419980 — free the path list and clear its index.
MATCH_FUNC(0x419980)
void U413AI::F_419980()
{
    TPtList_4A6E60* p = path_180;
    if (p != 0) {
        p->M_4A6ED0();
        sub_5F90B0(p);
        path_180 = 0;
    }
    field_184 = 0;
}
