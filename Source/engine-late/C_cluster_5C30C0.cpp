#include "C_cluster_5C30C0.hpp"

MATCH_FUNC(0x5D0370)
C_cluster_5C30C0* C_cluster_5C30C0::Init_5D0370(ScorePlayer5C30C0* owner)
{
    owner_C = owner;
    vtbl_0 = 0x62cbac;
    field_8 = 0;
    field_4 = 0;
    field_14 = 0;
    field_10 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = -1;
    return this;
}

MATCH_FUNC(0x5D07A0)
void C_cluster_5C30C0::Update_5D07A0(ScoreItem5C30C0* it)
{
    switch (it->type) {
    case 0: UpdateAttr_5D19D0(it); return;
    case 1: UpdateCat1_5D1AC0(it); return;
    case 2: UpdateCat2_5D1B90(it); return;
    case 3: UpdateCat3_5D1C80(it); return;
    case 4: UpdateMost_5D1D70(it); return;
    case 5: UpdateRatio_5D1E60(it); return;
    case 6: UpdateDiff_5D1A30(it); return;
    case 7: return;
    }
}

MATCH_FUNC(0x5D19D0)
void C_cluster_5C30C0::UpdateAttr_5D19D0(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int v = (int)owner_C->attributes[it->attr];
        int n;
        it->best = (float)v;
        if (it->divisor == 0 || (n = v / it->divisor) < 0)
            n = 0;
        int s = it->points * n;
        if (s != it->value) {
            field_1C += s - it->value;
            it->value = s;
        }
    }
}

MATCH_FUNC(0x5D1A30)
void C_cluster_5C30C0::UpdateDiff_5D1A30(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int a = (int)owner_C->attributes[it->attr];
        it->best = (float)a;
        int b = (int)owner_C->attributes[it->attr2];
        int n;
        it->best2 = (float)b;
        if (it->divisor == 0 || (n = (a - b) / it->divisor) < 0)
            n = 0;
        int s = it->points * n;
        if (s != it->value) {
            field_1C += s - it->value;
            it->value = s;
        }
    }
}

// WIP: only diff is the register for the hoisted attr*4 offset in the loop
// (original reloads it into edx before the fild, ours into eax after);
// tried p/q/attrs locals, continue, short i, explicit byte offset, operand orders.
WIP_FUNC(0x5D1D70)
void C_cluster_5C30C0::UpdateMost_5D1D70(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int a = it->attr;
        int v = (int)owner_C->attributes[a];
        float f = (float)v;
        if (f > it->best)
            it->best = f;
        ScorePlayer5C30C0** players = owner_C->world->players;
        for (int i = 1; i < owner_C->world->num_players; i++) {
            if (i != owner_C->id) {
                float* q = &players[i]->attributes[a];
                if ((float)it->divisor <= *q)
                    it->divisor = (int)*q;
            }
        }
        int s;
        if ((float)it->divisor <= it->best)
            s = it->points;
        else if (v == it->divisor)
            s = it->value;
        else
            s = 0;
        if (s != it->value) {
            field_1C += s - it->value;
            it->value = s;
        }
    }
}

MATCH_FUNC(0x5D1E60)
void C_cluster_5C30C0::UpdateRatio_5D1E60(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        float f = (float)(int)owner_C->attributes[it->attr];
        if (f > it->best)
            it->best = f;
        int s = (int)(it->best / (float)it->divisor) * it->points;
        if (s != it->value) {
            field_1C += s - it->value;
            it->value = s;
        }
    }
}
