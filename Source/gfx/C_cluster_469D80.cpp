#include "C_cluster_469D80.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "app/C_vt61CE24.hpp"

#pragma intrinsic(memset)
MATCH_FUNC(0x469C60)
C_cluster_469D80* C_cluster_469D80::Init_469C60()
{
    field_8 = -1;
    count_C = 0;
    field_10 = 0;
    arr_14 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = 0;
    self_0 = this;
    self_4 = this;
    memset(arr_28, 0, sizeof(arr_28));
    memset(arr_F0, 0, sizeof(arr_F0));
    return this;
}
#pragma function(memset)

// 0x469CB0 — free the id array and zero the counters.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x469CB0)
void C_cluster_469D80::Clear_469CB0()
{
    if (arr_14) {
        sub_5F90B0(arr_14);
        arr_14 = 0;
    }
    count_C = 0;
    field_10 = 0;
    field_24 = 0;
}

// 0x469CE0 — append a unit id (growing the array, 0x46A100), keep the
// largest doubled unit speed (0x465860) at +0x20, then 0x46A190.
struct S465770Unit;
extern float __cdecl sub_465860(S465770Unit* u);
MATCH_FUNC(0x469CE0)
int C_cluster_469D80::Add_469CE0(int id)
{
    C_vt61CE24* u = g_6645c4->field_41c->GetObject_5EA420(id);
    if (!u)
        return 0;
    if (count_C >= field_10 || field_10 == 0) {
        if (field_10 == 0 && !Grow_46A100(10))
            return 0;
        if (!Grow_46A100(field_10 * 2))
            return 0;
    }
    float r = sub_465860((S465770Unit*)u);
    r += r;
    if (r > *(float*)&field_20)
        *(float*)&field_20 = r;
    arr_14[count_C] = id;
    count_C++;
    M_46A190();
    return 1;
}

// 0x469D80 — drop a unit id (0x469DE0), shift the tail down, refresh 0x46A190.
MATCH_FUNC(0x469D80)
int C_cluster_469D80::Remove_469D80(int unused, int id)
{
    int i = M_469DE0(id);
    if (i == -1)
        return 0;
    while (i < count_C - 1) {
        arr_14[i] = arr_14[i + 1];
        i++;
    }
    arr_14[i] = -1;
    count_C--;
    M_46A190();
    return 1;
}

MATCH_FUNC(0x469DE0)
int C_cluster_469D80::M_469DE0(int v)
{
    int n = count_C;
    int i = 0;
    while (i < n) {
        if (arr_14[i] == v)
            return i;
        i++;
    }
    return -1;
}

static inline C_vt62D238* World() { return g_6645c4->field_41c; }

// 0x469E10 — does any member reach target (distance - pad within range or
// within the target's +0x128 radius)?
MATCH_FUNC(0x469E10)
int C_cluster_469D80::InRange_469E10(C_vt61CE24* target, float range, float pad)
{
    if (count_C <= 0 || !target)
        return 0;
    for (int i = 0; i < count_C; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(arr_14[i]);
        if (u) {
            float d = u->Dist_52B460(target) - pad;
            if (d <= range || target->F_474800() >= d)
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
    *(float*)&field_1C = 0.0f;
    float best = 0.0f;
    for (int i = 0; i < count_C; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(arr_14[i]);
        if (u && u->F_474800() > *(float*)&field_1C)
            *(float*)&field_1C = u->F_474800();
        float s = sub_465860((S465770Unit*)u);
        if (i == 0 || best < s)
            best = s;
    }
    *(float*)&field_20 = best + best;
}

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x469F30)
void C_cluster_469D80::Save_469F30(int fd)
{
    sub_4BEBD0(fd, &field_8, 4);
    sub_4BEBD0(fd, &count_C, 4);
    for (int i = 0; i < count_C; i++)
        sub_4BEBD0(fd, &arr_14[i], 4);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &field_1C, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, arr_28, 200);
    sub_4BEBD0(fd, arr_F0, 200);
}

extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;                     // data file version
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
            sub_4BE980(fd, &arr_14[i], 4);
    }
    sub_4BE980(fd, &field_18, 4);
    if (g_6611fc >= 10.71f)
        sub_4BE980(fd, &field_1C, 4);
    else
        field_1C = 0;
    if (g_6611fc >= 10.75f) {
        sub_4BE980(fd, &field_20, 4);
        sub_4BE980(fd, &field_24, 4);
        sub_4BE980(fd, arr_28, 200);
        sub_4BE980(fd, arr_F0, 200);
    } else {
        *(float*)&field_20 = 0.5f;
        field_24 = 0;
        memset(arr_28, 0, sizeof(arr_28));
        memset(arr_F0, 0, sizeof(arr_F0));
    }
}

#pragma function(memset)
extern void* __cdecl sub_5F8F60(int n);    // operator new
MATCH_FUNC(0x46A100)
int C_cluster_469D80::Grow_46A100(int n)
{
    if (n <= 0 || field_10 >= n)
        return 0;
    int* p = (int*)sub_5F8F60(n * 4);
    if (!p)
        return 0;
    int i = 0;
    if (arr_14) {
        for (; i < count_C; i++)
            p[i] = arr_14[i];
        sub_5F90B0(arr_14);
    }
    for (; i < field_10; i++)
        p[i] = -1;
    arr_14 = p;
    field_10 = n;
    return 1;
}

// 0x46A190 — tally member unit types (+8 proto, +0x10 short) into the
// shared 0x66CDA0 types / 0x66CE68 counts tables, then copy them in.
extern int g_66CDA0[50];
extern int g_66CE68[50];
struct T46A190Proto {
    char pad_00[0x10];
    short type_10;
};
#pragma intrinsic(memset, memcpy)
MATCH_FUNC(0x46A190)
void C_cluster_469D80::M_46A190()
{
    memset(g_66CE68, 0, sizeof(g_66CE68));
    int n = 0;
    for (int i = 0; i < count_C; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(arr_14[i]);
        if (u) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_66CDA0[j] == ((T46A190Proto*)u->field_08)->type_10)
                    break;
            }
            if (j >= n) {
                g_66CDA0[n] = ((T46A190Proto*)u->field_08)->type_10;
                g_66CE68[n] = 1;
                n++;
                if (n > 50)
                    break;
            } else {
                g_66CE68[j]++;
            }
        }
    }
    memcpy(arr_28, g_66CDA0, sizeof(arr_28));
    memcpy(arr_F0, g_66CE68, sizeof(arr_F0));
    field_24 = n;
}
#pragma function(memset, memcpy)
