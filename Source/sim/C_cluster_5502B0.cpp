#include "sim/C_cluster_5502B0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"

extern "C" char* __cdecl sub_5FCB40(char* dst, const char* src, int n);   // strncpy

// 0x5502B0 — a unit was created: report it to the AI info/list objects and,
// unless `flag`, bind it to the first free node of its type.
MATCH_FUNC(0x5502B0)
int T5502B0List::M_5502B0(T5502B0Unit* u, int flag)
{
#ifndef MATCHED_NATIVE
    if (((T5502B0Info*)ai_5c0->info_1658)->M_5605B0(u))
        ((T6296A0List*)ai_5c0->list_1030)->M_5513B0(u, 1);
    if (!flag) {
        for (T5502B0Node* n = sentinel_f0.next_6c; n != &sentinel_f0 && n; n = n->next_6c) {
            if (n->Type_48F970() == u->type_8->id_10 && !n->M_40A330()) {
                n->SetUnit_5BFB20(u->id_4);
                n->M_40A3A0(0);
                n->M_40A3B0(1);
                n->M_40A410();
                if (n->Type_48F970() == 0x114)
                    ai_5c0->f4e18 = 1;
                return 1;
            }
        }
    }
#endif
    return 0;
}

// 0x550380 — bind the unit to the node with id `key` (or, for -1, the first
// node of its type): mark it done, record its name/id, drop the per-type
// count and tell the allied AI players (0x55FF90) and the stats (0x582B90).
MATCH_FUNC(0x550380)
int T5502B0List::M_550380(T5502B0Unit* u, int key)
{
#ifndef MATCHED_NATIVE
    int done = 0;
    T5502B0Node* n = sentinel_f0.next_6c;
    while (n != &sentinel_f0 && n && !done) {
        if (((key != -1 && n->Id_47DA00() == key) || (key == -1 && n->Type_48F970() == u->type_8->id_10)) && !n->M_40A330()) {
            n->M_40A3A0(0);
            n->M_40A3B0(1);
            n->SetUnit_5BFB20(u->id_4);
            n->M_40A410();
            if (n->Type_48F970() == 0x114)
                ai_5c0->f4e18 = 1;
            sub_5FCB40(name_2a9, n->Name_40A0D0(), 0x3f);
            id_5ac = n->Id_47DA00();
            count_f24--;
            counts_5c4[n->Type_48F970()]--;
            int r = ai_5c0->M_410F20(n->Key_47D9F0());
            for (int i = 1; i < g_6645c4->field_41c->player_count_48; i++) {
                if (i != ai_5c0->diplo_f0->id_9c) {
                    T5502B0Player* p = (T5502B0Player*)g_6645c4->field_41c->players_4c[i];
                    if (p->Active_48F970() && ai_5c0->diplo_f0->Ally_1c(i) && p->Ally_1c(ai_5c0->diplo_f0->id_9c))
                        ((T5502B0Info*)(p->ai_1068 + 0x1658))->M_55FF90(r, 1);
                }
            }
            ((T5502B0Stats*)ai_5c0->stats_40e4)->M_582B90(r);
            Remove_40B3B0(n);
            done = 1;
        } else
            n = n->next_6c;
    }
#endif
    return 1;
}

// 0x550560 — remove the node with key `key` (resetting it first if it was
// still pending).
MATCH_FUNC(0x550560)
int T5502B0List::M_550560(int key)
{
#ifndef MATCHED_NATIVE
    int done = 0;
    T5502B0Node* n = sentinel_f0.next_6c;
    while (n != &sentinel_f0 && n && !done) {
        if (n->Key_47D9F0() == key) {
            if (!n->M_40A330()) {
                n->M_40A3A0(0);
                n->M_40A3B0(0);
                n->SetUnit_5BFB20(-1);
                n->M_40A3C0(0);
            }
            if (n->Type_48F970() == 0x114)
                ai_5c0->f4e18 = 0;
            Remove_40B3B0(n);
            done = 1;
        } else
            n = n->next_6c;
    }
#endif
    return 1;
}
