// C_cluster_593D30 — bodies moved here by owner evidence: the two call sites
// at 0x59CB8D and 0x59DA7E set ecx from [scene+0x16C0] and push the scene as
// the argument, so both bodies are members of this object.
#include "C_cluster_593D30.hpp"
#include "sim/C_cluster_5942E0.hpp"
#include "sim/C_cluster_58F260.hpp"

// 0x593D30 — relay the argument's +0x155 byte to 593D50 (a member call on
// this) and return its result; a null argument returns 0. The original
// returns the (null) argument register there rather than a constant, which
// is what gives its inline `ret 4` on the null path (a `return 0` adds a
// xor and shares one ret).
MATCH_FUNC(0x593D30)
int C_cluster_593D30::ApplyCiv_593D30(TRIBE_Player* a1)
{
    if (!a1)
        return (int)a1;
    return ApplyCivTree_593D50(a1->b155);
}

struct T593D50Entry {             // 0x0C-byte effect record
    unsigned char kind_0;         // +0x00
    char pad_1;
    short w2;                     // +0x02
    short w4;                     // +0x04
    short pad_6;
    float f8;                     // +0x08
};
struct T593D50Effect {
    char pad_00[0x24];
    short count_24;               // +0x24
    char pad_26[2];
    T593D50Entry* recs_28;        // +0x28
};
class T593D50Effects { public: T593D50Effect* M_462B20(short id); };
struct T593D50Civ { char pad_00[0x2a]; short effect_2a; };
struct T593D50World {
    char pad_00[0x50];
    short civCount_50;            // +0x50
    char pad_52[2];
    T593D50Civ** civs_54;         // +0x54
    T593D50Effects* effects_58;   // +0x58
    char pad_5c[0x1f4 - 0x5c];
    C_cluster_58F260* techs_1f4;  // +0x1F4
};
struct T593D50Game { char pad_00[0x41c]; T593D50World* world_41c; };
extern T593D50Game* g_6645c4_593D50;

// 0x593D50 — apply civ civ's tech-tree effects to this (the 0x16C0 tree
// object, really a C_cluster_5942E0): effect commands 2 (enable unit/building
// with mode w4) and 0x66 (granted tech: mark it, then its own effect's 2/3
// commands), then every other civ's unique techs (record +0x12 > 0) as
// unavailable; refresh (0x5942E0); civ 3 also gets techs 0x75/0x1E7.
// The second pass tests b, the w4 of the last command-2 seen (original).
// Left: body logic and most layout match; the civ search keeps
// i in a register only in the original (ours spills it / merges both early
// return-0 epilogues and pushes ebp at entry instead of after the effect
// check), effect pointer in ebp (original spills it to +0x20), and the inner
// command-2 arms (original evaluates w4 == 1 then makes one call).
// W9: the first M_462B20 arg is int-typed in the original (`movsx eax,[eax+0x2a]`;
// ours `mov cx`): an `int eid` local gives the movsx but 153 overall. Tried ci set
// inside the loop (coalesced, no change), an inline FindCiv returning -1 (170),
// using i after the loop (no change).
// W11-2 (140 now): orig keeps the !e `return 0` inline and points the civ-loop guard
// at it (loop exit has its own return). Explicit guard + do/while civ search: 175.
// WIP: 89 instructions differ (was 96; permute: reordered i/k declarations, field pointers fp1/fp2, named temp for r->w4; cleaned tmp1).
// 2026-12-21 (wave 5, 93 -> 82): the tech loop reads the records through a `trecs` pointer taken before
// the loop (the original's +0x44 pointer IV starts from one `recs_0` load ahead of the loop) and the
// effect lookup / effect entries through plain chains (no fp1/fp2 slot pointers). Left: civ search
// registers (orig w ecx, i eax; ours w eax, i edx and i spilled); M_462B20 taking int gives the
// original's movsx push but 85. The first effect lookup through an inline accessor (`Fx_593D50(w)`,
// accessor sweep): 82 -> 70.
// 2026-12-21 (wave 6, 70 -> 52): the civ search as a top-exit endless `for` with its own `return 0`
// (loopx.py), and the effect entries read as `e2->recs_28[j].f` at each use (no r2 local, greedy unname).
// Left: civ search registers (orig w ecx / i eax, no i spill) and the zero-trip guard jumping to the
// `!e` return; `int eid` / an int M_462B20 parameter for the movsx push: 54..77. `short b = 0` after the
// effect lookup (declmove.py): 52 -> 51. One function-scope `int j` for the two effect-entry loops
// (scopehoist.py): 40; b's position then no longer matters (back at the top, stored first like the original).
// Left: the civ search (orig w ecx / i eax unspilled, ours w eax / i edx spilled to [esp+0x10]).
static inline T593D50Effects* Fx_593D50(T593D50World* w) { return w->effects_58; }
WIP_FUNC(0x593D50)
int C_cluster_593D30::ApplyCivTree_593D50(int civ)
{
    C_cluster_5942E0* t = (C_cluster_5942E0*)this;
    T593D50World* w = g_6645c4_593D50->world_41c;
    int i;
    int k;
    int j;
    short b = 0;
    for (i = 0; ; i++) {
        if (i >= w->civCount_50)
            return 0;
        if (i == civ)
            goto found;
    }
found:
    int ci = i;
    T593D50Effect* e = Fx_593D50(w)->M_462B20(w->civs_54[i]->effect_2a);
    if (!e)
        return 0;
    T593D50Entry* recs = e->recs_28;
    for (k = 0; k < e->count_24; k++) {
        T593D50Entry* r = &recs[k];
        switch (r->kind_0) {
        case 2: {
            short a = r->w2;
            b = r->w4;
            if (t->Find_5953D0(a)) {
                if (b == 1)
                    t->Set_593BD0(2, a, 2);
                else
                    t->Set_593BD0(2, a, 3);
            }
            if (t->Find_595420(a)) {
                if (b == 1)
                    t->Set_593BD0(3, a, 2);
                else
                    t->Set_593BD0(3, a, 3);
            }
            break;
        }
        case 0x66: {
            int id = (int)r->f8;
            if (id == -1)
                break;
            if (t->Set_593BD0(4, id, 3))
                break;
            C_cluster_58F260_Rec tr = g_6645c4_593D50->world_41c->techs_1f4->recs_0[id];
            T593D50Effect* e2 = g_6645c4_593D50->world_41c->effects_58->M_462B20(tr.id_28);
            if (!e2)
                break;
            for (j = 0; j < e2->count_24; j++) {
                switch (e2->recs_28[j].kind_0) {
                case 2:
                    {
                        short v = 3;
                        if (e2->recs_28[j].w4 == 1)
                            v = 3;
                        t->Set_593BD0(3, e2->recs_28[j].w2, v);
                    }
                    break;
                case 3: {
                    short s = e2->recs_28[j].w4;
                    if (t->Find_595420(s))
                        t->Set_593BD0(3, s, 3);
                    break;
                }
                }
            }
            break;
        }
        }
    }
    C_cluster_58F260_Rec* trecs = g_6645c4_593D50->world_41c->techs_1f4->recs_0;
    for (int m = 0; m < g_6645c4_593D50->world_41c->techs_1f4->count_4; m++) {
        C_cluster_58F260_Rec tr = trecs[m];
        if (tr.w12 > 0 && tr.w12 != ci) {
            T593D50Effect* e2 = g_6645c4_593D50->world_41c->effects_58->M_462B20(tr.id_28);
            if (e2) {
                for (j = 0; j < e2->count_24; j++) {
                    switch (e2->recs_28[j].kind_0) {
                    case 2:
                        if (b == 1)
                            t->Set_593BD0(3, e2->recs_28[j].w2, 2);
                        else
                            t->Set_593BD0(3, e2->recs_28[j].w2, 3);
                        break;
                    case 3: {
                        short s = e2->recs_28[j].w4;
                        if (t->Find_595420(s))
                            t->Set_593BD0(3, s, 3);
                        break;
                    }
                    }
                }
            }
        }
    }
    t->Update_5942E0();
    if (civ == 3) {
        t->Set_593BD0(2, 0x75, 3);
        t->Set_593BD0(2, 0x1e7, 3);
    }
    return 1;
}
