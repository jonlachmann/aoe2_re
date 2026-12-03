#include "C_cluster_5C30C0.hpp"

MATCH_FUNC(0x5D0370)
C_cluster_5C30C0* C_cluster_5C30C0::Init_5D0370(ScorePlayer5C30C0* owner)
{
    owner_C = owner;
    vtbl_0 = 0x62cbac;
    field_8 = 0;
    head_4 = 0;
    field_14 = 0;
    field_10 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = -1;
    return this;
}

// 0x5D0620 — group the +0x04 nodes by +0x2C and settle +0x10: 1 when every
// group holds a kind-1 node, 2 when a group without one has kind-2 nodes and
// all its nodes are kind 2 or 3 (the kind-3 count runs across groups).
// WIP: one branch differs: the original's unmarked-node search loops back
// with `n = next; if (!n) goto done; jmp <mark test>` (4 bytes longer); ours
// jumps back to the loop's top `n` test. Tried for+break+if(!n) (adds a found-
// path check and drops the dead inner guard), &&-condition search, rotated
// while/for(;;)/goto loops (rotate the outer loop), deref before the check.
WIP_FUNC(0x5D0620)
void C_cluster_5C30C0::Check_5D0620()
{
    int k3 = 0;
    int groups = 0;
    int settled = 0;
    if (head_4 == 0)
        return;
    field_10 = 0;
    ScoreNode5C30C0* n = head_4;
    do {
        n->mark_2f = 0;
        n = n->next_30;
    } while (n);
    for (;;) {
        for (n = head_4; n; n = n->next_30)
            if (!n->mark_2f)
                goto found;
        goto done;
    found:
        unsigned int grp = n->group_2c;
        groups++;
        if (n == 0)
            break;
        int cnt = 0;
        int k2 = 0;
        int has1 = 0;
        do {
            if (n->group_2c == grp) {
                cnt++;
                n->mark_2f = 1;
                switch (n->kind_2e) {
                case 1: has1 = 1; break;
                case 2: k2++; break;
                case 3: k3++; break;
                }
            }
            n = n->next_30;
        } while (n);
        if (has1 == 1) {
            settled++;
            continue;
        }
        if (k2 > 0 && cnt == k2 + k3) {
            field_10 = 2;
            break;
        }
    }
done:
    if (groups == settled)
        field_10 = 1;
}

// 0x5D0700 — refresh every live item (+0x14 list, vslot 0) and node (+0x04
// list, vslot 1; kinds 1 and 3 are skipped), then settle +0x10 (0x5D0620).
#ifndef MATCHED_NATIVE
class V5D0700 {
public:
    virtual void Item(ScoreItem5C30C0* it);
    virtual void Node(ScoreNode5C30C0* n);
};
#endif
MATCH_FUNC(0x5D0700)
unsigned char C_cluster_5C30C0::Refresh_5D0700()
{
#ifndef MATCHED_NATIVE
    ScoreItem5C30C0* it;
    for (it = (ScoreItem5C30C0*)field_14; it; it = it->next_24)
        if (it->disabled != 3 && it->disabled != 1)
            ((V5D0700*)this)->Item(it);
    ScoreNode5C30C0* n;
    for (n = head_4; n; n = n->next_30)
        if (n->kind_2e != 3 && n->kind_2e != 1)
            ((V5D0700*)this)->Node(n);
    Check_5D0620();
#endif
    return field_10;
}

// 0x5D0760 — run 0x5D1540 on every list node that references attribute attr.
MATCH_FUNC(0x5D0760)
void C_cluster_5C30C0::Notify_5D0760(int attr)
{
    ScoreNode5C30C0* n = head_4;
    while (n) {
        ScoreNode5C30C0* next = n->next_30;
        if (n->attr_24 == attr || n->attr_28 == attr)
            Update_5D1540(n);
        n = next;
    }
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
