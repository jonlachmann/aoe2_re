#include "sim/C_cluster_5502B0.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
#include "app/C_vt61D328.hpp"   // the build-list module this list views (0x40B3B0)


// 0x5502B0 — a unit was created: report it to the AI info/list objects and,
// unless `flag`, bind it to the first free node of its type.
MATCH_FUNC(0x5502B0)
int T5502B0List::UnitCreated_5502B0(T5502B0Unit* u, int flag)
{
#ifndef MATCHED_NATIVE
    if (((T5502B0Info*)ai_5c0->info_1658)->M_5605B0(u))
        ((T6296A0List*)ai_5c0->list_1030)->UnitPlaced_5513B0(u, 1);
    if (!flag) {
        for (T5502B0Node* n = sentinel_f0.next_6c; n != &sentinel_f0 && n; n = n->next_6c) {
            if (n->Type_48F970() == u->type_8->id_10 && !n->M_40A330()) {
                n->SetUnit_5BFB20(u->id_4);
                n->SetInt_40A3A0(0);
                n->SetInt_40A3B0(1);
                n->Inc_40A410();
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
int T5502B0List::BindUnit_550380(T5502B0Unit* u, int key)
{
#ifndef MATCHED_NATIVE
    int done = 0;
    T5502B0Node* n = sentinel_f0.next_6c;
    while (n != &sentinel_f0 && n && !done) {
        if (((key != -1 && n->Id_47DA00() == key) || (key == -1 && n->Type_48F970() == u->type_8->id_10)) && !n->M_40A330()) {
            n->SetInt_40A3A0(0);
            n->SetInt_40A3B0(1);
            n->SetUnit_5BFB20(u->id_4);
            n->Inc_40A410();
            if (n->Type_48F970() == 0x114)
                ai_5c0->f4e18 = 1;
            strncpy_5FCB40(name_2a9, n->Name_40A0D0(), 0x3f);
            id_5ac = n->Id_47DA00();
            count_f24--;
            counts_5c4[n->Type_48F970()]--;
            int r = ai_5c0->M_410F20(n->Key_47D9F0());
            for (int i = 1; i < g_game_6645c4->world_41C->player_count_48; i++) {
                if (i != ai_5c0->diplo_f0->id_9c) {
                    T5502B0Player* p = (T5502B0Player*)g_game_6645c4->world_41C->players_4c[i];
                    if (p->Active_48F970() && ai_5c0->diplo_f0->Ally_1c(i) && p->Ally_1c(ai_5c0->diplo_f0->id_9c))
                        ((T5502B0Info*)(p->ai_1068 + 0x1658))->NoteObject_55FF90(r, 1);
                }
            }
            ((T5502B0Stats*)ai_5c0->stats_40e4)->Dropsite_582B90(r);
            ((BuildAIModule*)this)->Remove_40B3B0((N40B3B0*)n);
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
int T5502B0List::RemoveNode_550560(int key)
{
#ifndef MATCHED_NATIVE
    int done = 0;
    T5502B0Node* n = sentinel_f0.next_6c;
    while (n != &sentinel_f0 && n && !done) {
        if (n->Key_47D9F0() == key) {
            if (!n->M_40A330()) {
                n->SetInt_40A3A0(0);
                n->SetInt_40A3B0(0);
                n->SetUnit_5BFB20(-1);
                n->SetInt_40A3C0(0);
            }
            if (n->Type_48F970() == 0x114)
                ai_5c0->f4e18 = 0;
            ((BuildAIModule*)this)->Remove_40B3B0((N40B3B0*)n);
            done = 1;
        } else
            n = n->next_6c;
    }
#endif
    return 1;
}

// 0x550600 — a build order was placed/answered (kind -1..10): mark the
// placement area in the AI stats (around the node at (x, y), or a 4x4 box),
// update the +0x1030 list and reset the node with id `id`.
#ifndef MATCHED_NATIVE
class T550600List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual void M_4C(float x, float y, int a);       // +0x4C
    virtual void s14(); virtual void s15();
    virtual void M_58(float x, float y, int a);       // +0x58
    T5502B0Node* Find_40C8E0(float x, float y);
};
struct T550600Ai { char pad_00[0x1030]; T550600List list_1030; };
#endif
// WIP: register allocation only. VC6 gives edi to `key` (4 uses) and spills
// `build`; the original keeps build in edi and reads key from its arg slot.
// Also the +0x58 vcall loads the vptr via ecx (original: [eax+0x1030]).
// Tried: build==1 compare, mark=build, decl order, member-object/cast forms.
// W8: ralog shows build/mark are not register candidates at all here (key's split
// piece gets edi); a7 reused as mark, `== build` compare: no change.
// W9 (154): ralog: build is an "only edi" candidate (prio 12, w 6) that loses
// edi to key's split piece (prio 12, tie 35), so it spills. `== build` is
// constant-propagated (still cmp eax,1); build init before the a7 call drops
// its prio to 1. Reusing the dead a3 param as build gives the orig's 4-byte
// frame (push ecx) and 132, but build is still spilled (to a3's slot).
// 2026-12-21 wave 5 (88 -> 50): the original keeps mark in the dead a7 arg slot ([esp+0x28]) and has
// only `c` in its frame: build is the unused a3 param and mark aliases a7 (frame and slots now match).
// Left: build still loses edi to key's split piece (both prio 12); prioscan on this base: best 35 (key
// 12 -> 26 with a temp and a param forced), no match; MoveBeside arg locals 50+.
// 2026-12-23 wave 10 (50): build = 0 after mark / after c, mark = build in case 8, case-8 store order: 50; a fresh
// `int bld` local 88. dropinit's 28 drops case default's `mark = 1` (tool regex spans `default:\n`): rejected.
WIP_FUNC(0x550600)
int T5502B0List::M_550600(int kind, int key, int build, float x, float y, int id, int a7)
{
#ifndef MATCHED_NATIVE
    if (a7 != -1)
        ai_5c0->M_56BC40(a7);
    build = 0;
    int& mark = a7;   // the original keeps mark in the dead a7 arg slot
    mark = 0;
    char c = 2;
    switch (kind) {
    case -1:
        mark = 1;
        c = 0;
        break;
    case 1: break;
    case 2: break;
    case 3: break;
    case 4: break;
    case 5: break;
    case 6: break;
    case 7: break;
    case 8:
        build = 1;
        mark = 1;
        break;
    case 10: break;
    default:
        mark = 1;
        break;
    }
    if (ai_5c0->M_410F20(key) && build == 1) {
        if (ai_5c0->M_56BC60(key) == 1) {
            T5502B0Node* o = ((T550600List*)ai_5c0->list_1030)->Find_40C8E0(x, y);
            if (o)
                ((T5502B0Stats*)ai_5c0->stats_40e4)->MoveBeside_5754B0(key,
                    o->X_40A0E0() - o->X_40A110() * 0.5f, o->Y_40A0F0() - o->Y_40A120() * 0.5f,
                    o->X_40A110() * 0.5f + o->X_40A0E0(), o->Y_40A120() * 0.5f + o->Y_40A0F0());
            else
                ((T5502B0Stats*)ai_5c0->stats_40e4)->MoveBeside_5754B0(key, x - 2.0f, y - 2.0f, x + 2.0f, y + 2.0f);
        } else {
            ((T550600Ai*)ai_5c0)->list_1030.M_58(x, y, 10);
        }
    }
    ((T550600Ai*)ai_5c0)->list_1030.M_4C(x, y, mark);
    T5502B0Node* n = Find_40B480(id);
    if (n) {
        n->SetInt_40A3A0(0);
        ((T5502B0Info*)ai_5c0->info_1658)->Update_5652C0(n->Type_48F970(), (int)x, (int)y, c);
        if (n->Type_48F970() == 0x114)
            ai_5c0->f4e14 = 0;
    }
#endif
    return 1;
}

// 0x550870 — queue one build of a building type (kind 0x50) unless one is
// already pending.
MATCH_FUNC(0x550870)
int T5502B0List::Add_550870(int type, int arg)
{
#ifndef MATCHED_NATIVE
    if (ai_5c0->diplo_f0->types_74[type]->type != 0x50)
        return 0;
    if (counts_5c4[type] > 0)
        return 0;
    count_f24++;
    counts_5c4[type]++;
    return Add_40B1A0(ai_5c0->diplo_f0, type, 0, -1, 1, arg);
#else
    return 0;
#endif
}

// 0x5508F0 — the per-type count at +0x5C4 (rule-engine context 0x741F64
// callers 0x5538CB / 0x553BAB).
MATCH_FUNC(0x5508F0)
int T5502B0List::Get_5508F0(int index)
{
    return *(int*)((char*)this + 0x5c4 + index * 4);
}
