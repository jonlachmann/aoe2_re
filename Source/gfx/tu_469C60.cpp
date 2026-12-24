#include "ptrint.h"
#include "C_cluster_469D80.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "app/C_vt61CE24.hpp"

#pragma intrinsic(memset)
MATCH_FUNC(0x469C60)
C_cluster_469D80* C_cluster_469D80::Init_469C60()
{
    field_8 = -1;
    count_C = 0;
    capacity_10 = 0;
    ids_14 = 0;
    field_18 = 0;
    radius_1c = 0;
    speed_20 = 0;
    type_count_24 = 0;
    self_0 = this;
    self_4 = this;
    memset(types_28, 0, sizeof(types_28));
    memset(type_counts_f0, 0, sizeof(type_counts_f0));
    return this;
}

#pragma function(memset)
// 0x469CB0 — free the id array and zero the counters.
MATCH_FUNC(0x469CB0)
void C_cluster_469D80::Clear_469CB0()
{
    if (ids_14) {
        free_5F90B0(ids_14);
        ids_14 = 0;
    }
    count_C = 0;
    capacity_10 = 0;
    type_count_24 = 0;
}

// 0x469CE0 — append a unit id (growing the array, 0x46A100), keep the
// largest doubled unit speed (0x465860) at +0x20, then 0x46A190.
struct S465770Unit;
extern float __cdecl sub_465860(S465770Unit* u);
MATCH_FUNC(0x469CE0)
int C_cluster_469D80::Add_469CE0(int id)
{
    RGE_Action_Object* u = g_game_6645c4->world_41C->GetObject_5EA420(id);
    if (!u)
        return 0;
    if (count_C >= capacity_10 || capacity_10 == 0) {
        if (capacity_10 == 0 && !Grow_46A100(10))
            return 0;
        if (!Grow_46A100(capacity_10 * 2))
            return 0;
    }
    REGFLOAT r = sub_465860((S465770Unit*)u);
    r += r;
    if (r > speed_20)
        speed_20 = r;
    ids_14[count_C] = id;
    count_C++;
    CountTypes_46A190();
    return 1;
}

// 0x469D80 — drop a unit id (0x469DE0), shift the tail down, refresh 0x46A190.
MATCH_FUNC(0x469D80)
int C_cluster_469D80::Remove_469D80(PTRINT unused, int id)
{
    int i = IndexOf_469DE0(id);
    if (i == -1)
        return 0;
    while (i < count_C - 1) {
        ids_14[i] = ids_14[i + 1];
        i++;
    }
    ids_14[i] = -1;
    count_C--;
    CountTypes_46A190();
    return 1;
}

MATCH_FUNC(0x469DE0)
int C_cluster_469D80::IndexOf_469DE0(int v)
{
    int n = count_C;
    int i = 0;
    while (i < n) {
        if (ids_14[i] == v)
            return i;
        i++;
    }
    return -1;
}

static inline RGE_Game_World* World() { return g_game_6645c4->world_41C; }

// 0x469E10 — does any member reach target (distance - pad within range or
// within the target's +0x128 radius)?
MATCH_FUNC(0x469E10)
int C_cluster_469D80::InRange_469E10(RGE_Action_Object* target, float range, float pad)
{
    if (count_C <= 0 || !target)
        return 0;
    for (int i = 0; i < count_C; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_14[i]);
        if (u) {
            float d = u->Dist_52B460(target) - pad;
            if (d <= range || target->GetMaxRange_128() >= d)
                return 1;
        }
    }
    return 0;
}

// 0x469E90 — largest member +0x128 radius at +0x1C, doubled largest
// 0x465860 speed at +0x20.
MATCH_FUNC(0x469E90)
void C_cluster_469D80::Update_469E90()
{
    if (count_C <= 0)
        return;
    radius_1c = 0.0f;
    float best = 0.0f;
    for (int i = 0; i < count_C; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_14[i]);
        if (u && u->GetMaxRange_128() > radius_1c)
            radius_1c = u->GetMaxRange_128();
        float s = sub_465860((S465770Unit*)u);
        if (i == 0 || best < s)
            best = s;
    }
    speed_20 = best + best;
}

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x469F30)
void C_cluster_469D80::Save_469F30(int fd)
{
    sub_4BEBD0(fd, &field_8, 4);
    sub_4BEBD0(fd, &count_C, 4);
    for (int i = 0; i < count_C; i++)
        sub_4BEBD0(fd, &ids_14[i], 4);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &radius_1c, 4);
    sub_4BEBD0(fd, &speed_20, 4);
    sub_4BEBD0(fd, &type_count_24, 4);
    sub_4BEBD0(fd, types_28, 200);
    sub_4BEBD0(fd, type_counts_f0, 200);
}

extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_save_version_6611fc;                     // data file version
#pragma intrinsic(memset)
MATCH_FUNC(0x469FE0)
void C_cluster_469D80::Load_469FE0(int fd)
{
    sub_4BE980(fd, &field_8, 4);
    sub_4BE980(fd, &count_C, 4);
    if (count_C > 0) {
        if (!Grow_46A100(count_C))
            return;
        for (int i = 0; i < count_C; i++)
            sub_4BE980(fd, &ids_14[i], 4);
    }
    sub_4BE980(fd, &field_18, 4);
    if (g_save_version_6611fc >= 10.71f)
        sub_4BE980(fd, &radius_1c, 4);
    else
        radius_1c = 0;
    if (g_save_version_6611fc >= 10.75f) {
        sub_4BE980(fd, &speed_20, 4);
        sub_4BE980(fd, &type_count_24, 4);
        sub_4BE980(fd, types_28, 200);
        sub_4BE980(fd, type_counts_f0, 200);
    } else {
        speed_20 = 0.5f;
        type_count_24 = 0;
        memset(types_28, 0, sizeof(types_28));
        memset(type_counts_f0, 0, sizeof(type_counts_f0));
    }
}

#pragma function(memset)
MATCH_FUNC(0x46A100)
int C_cluster_469D80::Grow_46A100(int n)
{
    if (n <= 0 || capacity_10 >= n)
        return 0;
    int* p = (int*)new_5F8F60(n * 4);
    if (!p)
        return 0;
    int i = 0;
    if (ids_14) {
        for (; i < count_C; i++)
            p[i] = ids_14[i];
        free_5F90B0(ids_14);
    }
    for (; i < capacity_10; i++)
        p[i] = -1;
    ids_14 = p;
    capacity_10 = n;
    return 1;
}

// 0x46A190 — tally member unit types (+8 proto, +0x10 short) into the
// shared 0x66CDA0 types / 0x66CE68 counts tables, then copy them in.
extern int g_count_types_66CDA0[50];
extern int g_count_type_counts_66CE68[50];
#include "ui/C_vt621200.hpp"   // folded: T46A190Proto
#pragma intrinsic(memset)
MATCH_FUNC(0x46A190)
void C_cluster_469D80::CountTypes_46A190()
{
    memset(g_count_type_counts_66CE68, 0, sizeof(g_count_type_counts_66CE68));
    int n = 0;
    for (int i = 0; i < count_C; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_14[i]);
        if (u) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_count_types_66CDA0[j] == u->master_08->id_10)
                    break;
            }
            if (j >= n) {
                g_count_types_66CDA0[n] = u->master_08->id_10;
                g_count_type_counts_66CE68[n] = 1;
                n++;
                if (n > 50)
                    break;
            } else {
                g_count_type_counts_66CE68[j]++;
            }
        }
    }
    memcpy(types_28, g_count_types_66CDA0, sizeof(types_28));
    memcpy(type_counts_f0, g_count_type_counts_66CE68, sizeof(type_counts_f0));
    type_count_24 = n;
}
