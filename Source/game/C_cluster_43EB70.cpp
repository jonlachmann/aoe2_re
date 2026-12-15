#include "C_cluster_43EB70.hpp"

// 0x43EB30..0x43EB60 — static construction of the 0x665660 instance: 0x43EB30
// runs the ctor (0x43EB40 -> 0x43EB70) and registers the atexit thunk 0x43EB60.
int __cdecl sub_43EB40();
void __cdecl sub_43EB50();

// 0x43EB30 — call 0x43EB40 and tail-jump to 0x43EB50.
MATCH_FUNC(0x43EB30)
void __cdecl sub_43EB30()
{
    sub_43EB40();
    sub_43EB50();
}

// 0x43EB40 — forward through the global object at 0x665660.
extern char g_665660;
MATCH_FUNC(0x43EB40)
int __cdecl sub_43EB40()
{
    return ((T43EB70*)&g_665660)->Other_43EB70();
}

// 0x43EB50 — register the thunk at 0x43EB60 with the CRT callback helper.
extern void sub_43EB60();
extern void __cdecl sub_5FD62D(void* fn);
MATCH_FUNC(0x43EB50)
void __cdecl sub_43EB50()
{
    sub_5FD62D((void*)&sub_43EB60);
}

// 0x43EB70 — clear the object through its init helper and return itself.
MATCH_FUNC(0x43EB70)
int T43EB70::Other_43EB70()
{
    Other_43EB90();
    return (int)this;
}

MATCH_FUNC(0x43EB80)
void T43EB70::Other_43EB80()
{
    Other_43EB90();
}

MATCH_FUNC(0x43EB90)
void T43EB70::Other_43EB90()
{
    field_00 = -1;
    unitCount_04 = 0;
    groupCount_A8 = 0;
    field_1A4C = 0;
}

MATCH_FUNC(0x43EB60)
void sub_43EB60()
{
    ((T43EB70*)0x665660)->Other_43EB80();
}

// 0x43EBB0 — unit i of the list, -1 outside 0..count.
MATCH_FUNC(0x43EBB0)
int T43EB70::Unit_43EBB0(int i)
{
    if (i < 0 || i >= unitCount_04)
        return -1;
    else
        return units_08[i];
}

// 0x43EBD0 — append a unit while the list has room (0x28); 1 on success.
MATCH_FUNC(0x43EBD0)
int T43EB70::Add_43EBD0(int v)
{
    if (unitCount_04 >= 0x28)
        return 0;
    units_08[unitCount_04] = v;
    unitCount_04++;
    return 1;
}

// 0x43EC00 — size of group g, 0 outside 0..count.
MATCH_FUNC(0x43EC00)
int T43EB70::Count_43EC00(int g)
{
    if (g < 0 || g >= groupCount_A8)
        return 0;
    else
        return counts_AC[g];
}

// 0x43EC20 — id row of group g, 0 outside 0..count.
MATCH_FUNC(0x43EC20)
int* T43EB70::Ids_43EC20(int g)
{
    if (g < 0 || g >= groupCount_A8)
        return 0;
    else
        return ids_14C[g];
}

// 0x43EC50 — append a group row of n (<= 40) ids while there is room; 1 on
// success.
MATCH_FUNC(0x43EC50)
int T43EB70::AddGroup_43EC50(int* ids, int n)
{
    if (groupCount_A8 >= 0x28 || n > 0x28)
        return 0;
    for (int i = 0; i < n; i++)
        ids_14C[groupCount_A8][i] = *ids++;
    counts_AC[groupCount_A8] = n;
    groupCount_A8++;
    return 1;
}

// 0x43ECC0 — build the unit groups of an order: drop dead ids, take whole
// formations (group +0xF4 == 1) or the members a group knows, add special
// classes and units in range of the target/point singly, then repeatedly take
// the unit with the most close neighbours (same height when the player's
// +0x3C flag is set) together with those neighbours.
#include "sim/C_vt62C1E0.hpp"
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_vt622368.hpp"
#include "gfx/C_vt620A64.hpp"
extern float g_651144;
static inline C_vt62D238* W43ECC0() { return g_6645c4->world_41C; }
MATCH_FUNC(0x43ECC0)
void T43EB70::Build_43ECC0(int* ids, int n, void* target, float x, float y, int a6)
{
    int list[40];
    int group[40];
    int i, j;
    C_vt61CE24* obj;
    C_vt622368* player;

    Other_43EB90();
    if (!ids || n <= 0)
        return;
    obj = W43ECC0()->GetObject_5EA420(ids[0]);
    if (!obj)
        return;
    player = (C_vt622368*)obj->owner_int_0c;
    if (!player)
        return;
    field_00 = player->player_id;

    for (int k = 0; k < n; k++) {
        if (!W43ECC0()->GetObject_5EA420(ids[k]))
            list[k] = -1;
        else
            list[k] = ids[k];
    }

    for (i = 0; i < n; i++) {
        int id = list[i];
        if (id == -1)
            continue;
        int gid = W43ECC0()->GetObject_5EA420(id)->group_id_78;
        if (gid == -1)
            continue;
        C_vt620A64* grp = (C_vt620A64*)W43ECC0()->FindEffect_5EB0F0(gid);
        if (!grp)
            continue;
        if (grp->pending_F4 == 1) {
            AddGroup_43EC50(grp->ids_D8, grp->count_D0);
            for (j = 0; j < n; j++) {
                if (list[j] == -1)
                    continue;
                C_vt61CE24* o = W43ECC0()->GetObject_5EA420(list[j]);
                if (!o)
                    continue;
                int gid2 = o->group_id_78;
                C_vt620A64* g = (C_vt620A64*)W43ECC0()->FindEffect_5EB0F0(gid2);
                if (!g)
                    continue;
                if (g->id_C4 == grp->id_C4)
                    list[j] = -1;
            }
        } else {
            int cnt = 1;
            group[0] = id;
            list[i] = -1;
            for (j = 0; j < n; j++) {
                int id2 = list[j];
                if (id2 != -1 && grp->Has_46C0C0(id2)) {
                    group[cnt] = id2;
                    cnt++;
                    list[j] = -1;
                }
            }
            if (cnt > 1)
                AddGroup_43EC50(group, cnt);
            else
                Add_43EBD0(group[0]);
        }
    }

    if (!player->field_34) {
        for (i = 0; i < n; i++)
            if (list[i] != -1)
                Add_43EBD0(list[i]);
        return;
    }

    for (i = 0; i < n; i++) {
        if (list[i] == -1)
            continue;
        obj = W43ECC0()->GetObject_5EA420(list[i]);
        S622368Obj* m = (S622368Obj*)obj->master_08;
        short c = m->s16;
        if (c != 4 && c != 0x3a && c != 0x15 && c != 2 && c != 0x14 && c != 0x16 && c != 0x35 && c != 0x36) {
            if (a6)
                continue;
            float r = (float)player->field_2c;
            if (r < m->r_2C)
                r = m->r_2C;
            if (target) {
                if (obj->Dist_52B460(target) > r)
                    continue;
            } else {
                if (x == -1.0f)
                    continue;
                if (obj->Dist_52B510(x, y, obj->CopyE4_407CB0().y) > r)
                    continue;
            }
        }
        if (Add_43EBD0(obj->id_04) == 1)
            list[i] = -1;
    }

    int left = 0;
    for (i = 0; i < n; i++)
        if (list[i] != -1)
            left++;
    while (left > 0) {
        int best = 0;
        int bestIdx = -1;
        int bestId = -1;
        for (i = 0; i < n; i++) {
            if (list[i] == -1)
                continue;
            C_vt61CE24* a = W43ECC0()->GetObject_5EA420(list[i]);
            int cnt = 1;
            for (j = 0; j < n; j++) {
                if (list[j] == -1 || list[j] == a->id_04)
                    continue;
                C_vt61CE24* b = W43ECC0()->GetObject_5EA420(list[j]);
                short ca = ((S622368Obj*)a->master_08)->s16;
                if ((ca == 4 || ca == 0x3a) && ((S622368Obj*)b->master_08)->s16 != 4 && ((S622368Obj*)b->master_08)->s16 != 0x3a)
                    continue;
                if (ca != 4 && ca != 0x3a) {
                    short cb = ((S622368Obj*)b->master_08)->s16;
                    if (cb == 4 || cb == 0x3a)
                        continue;
                }
                if (player->field_3c == 1) {
                    float ha = a->Get_48E2D0();
                    if ((float)fabs(ha - b->Get_48E2D0()) > g_651144)
                        continue;
                }
                Vector3 d;
                d = a->CopyE4_407CB0() - b->CopyE4_407CB0();
                double v = d.z;
                v = (float)sqrt(d.x * d.x + v * v);
                if (v <= player->field_38)
                    cnt++;
            }
            if (cnt > best) {
                bestIdx = i;
                bestId = a->id_04;
                best = cnt;
            }
        }
        if (bestId == -1)
            return;
        int cnt = 1;
        group[0] = bestId;
        list[bestIdx] = -1;
        C_vt61CE24* a = W43ECC0()->GetObject_5EA420(bestId);
        for (j = 0; j < n; j++) {
            if (list[j] == -1 || list[j] == bestId)
                continue;
            C_vt61CE24* b = W43ECC0()->GetObject_5EA420(list[j]);
            short ca = ((S622368Obj*)a->master_08)->s16;
            if ((ca == 4 || ca == 0x3a) && ((S622368Obj*)b->master_08)->s16 != 4 && ((S622368Obj*)b->master_08)->s16 != 0x3a)
                continue;
            if (ca != 4 && ca != 0x3a) {
                short cb = ((S622368Obj*)b->master_08)->s16;
                if (cb == 4 || cb == 0x3a)
                    continue;
            }
            if (player->field_3c == 1) {
                float ha = a->Get_48E2D0();
                if ((float)fabs(ha - b->Get_48E2D0()) > g_651144)
                    continue;
            }
            Vector3 d;
            d = a->CopyE4_407CB0() - b->CopyE4_407CB0();
            double v = d.z;
            v = (float)sqrt(d.x * d.x + v * v);
            if (v <= player->field_38) {
                list[j] = -1;
                group[cnt] = b->id_04;
                cnt++;
            }
        }
        if (cnt > 1) {
            AddGroup_43EC50(group, cnt);
            left -= cnt;
        } else {
            Add_43EBD0(bestId);
            left--;
        }
    }
}

// 0x43F460 — group a growable id list by proximity: drop dead ids (and, with
// `usable` == 1, ids the AI's 0x5812A0 rejects), then repeatedly take the unit
// with the most neighbours within `radius` on its own map zone together with
// the neighbours sharing that zone, until no more than count - `keep` remain.
#include "sim/C_vt629C5C.hpp"
class S440A20 {                   // growable pointer array (0x440A20 grows it)
public:
    void** data_00;               // +0x00
    int count_04;                 // +0x04
    int pad_08;
    int cap_0c;                   // +0x0C
    int Grow_440A20(int n);
    int At(int i)
    {
        if (i > cap_0c - 1)
            Grow_440A20(i + 1);
        return (int)data_00[i];
    }
};
static inline float Z43F460(const Vector3& v) { return v.z; }
MATCH_FUNC(0x43F460)
void T43EB70::Cluster_43F460(S440A20* units, int keep, float radius, char usable, C_vt629C5C* ai)
{
    int list[40];
    int group[40];
    int i, j;
    C_vt61CE24* a;
    C_vt61CE24* b;
    Other_43EB90();
    if (units->count_04 <= 0)
        return;
    if (units->cap_0c - 1 < 0)
        units->Grow_440A20(1);
    a = W43ECC0()->GetObject_5EA420((int)units->data_00[0]);
    if (!a)
        return;
    C_vt622368* player = (C_vt622368*)a->owner_int_0c;
    if (!player)
        return;
    field_00 = player->player_id;
    int left = 0;
    for (i = 0; i < units->count_04; i++) {
        if (i >= 40)
            break;
        if (i > units->cap_0c - 1)
            units->Grow_440A20(i + 1);
        a = W43ECC0()->GetObject_5EA420((int)units->data_00[i]);
        if (!a)
            list[i] = -1;
        else if (usable == 1 && !ai->Usable_5812A0(a))
            list[i] = -1;
        else {
            list[i] = units->At(i);
            left++;
        }
    }
    while (left > 0) {
        int bestIdx = -1;
        int bestId = -1;
        int bestZone = -1;
        int best = 0;
        for (i = 0; i < units->count_04; i++) {
            if (i >= 40)
                break;
            if (list[i] == -1)
                continue;
            a = W43ECC0()->GetObject_5EA420(list[i]);
            int cnt = 1;
            for (j = 0; j < units->count_04; j++) {
                if (j >= 40)
                    break;
                if (list[j] == -1 || list[j] == a->id_04)
                    continue;
                b = W43ECC0()->GetObject_5EA420(list[j]);
                Vector3 d;
                d = a->CopyE4_407CB0() - b->CopyE4_407CB0();
                if ((float)sqrt(Z43F460(d) * Z43F460(d) + d.x * d.x) <= radius
                    && a->Sound_52BDB0((int)b->world_x_38, (int)b->world_y_3c) == a->Sound_52BEA0())
                    cnt++;
            }
            if (cnt > best) {
                bestIdx = i;
                bestId = a->id_04;
                best = cnt;
                bestZone = (unsigned char)a->Sound_52BEA0();
            }
        }
        if (bestId == -1)
            return;
        int cnt = 1;
        group[0] = bestId;
        list[bestIdx] = -1;
        a = W43ECC0()->GetObject_5EA420(bestId);
        for (i = 0; i < units->count_04; i++) {
            if (i >= 40)
                break;
            if (list[i] == -1 || list[i] == bestId)
                continue;
            b = W43ECC0()->GetObject_5EA420(list[i]);
            Vector3 d;
            d = a->CopyE4_407CB0() - b->CopyE4_407CB0();
            if ((float)sqrt(Z43F460(d) * Z43F460(d) + d.x * d.x) <= radius
                && (unsigned char)b->Sound_52BEA0() == bestZone) {
                list[i] = -1;
                group[cnt] = b->id_04;
                cnt++;
            }
        }
        AddGroup_43EC50(group, cnt);
        left -= cnt;
        if (left <= units->count_04 - keep)
            break;
    }
}
