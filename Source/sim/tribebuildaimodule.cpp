#include "ptrint.h"
#include "C_vt6295D8.hpp"
#include "crt/crt_callees.hpp"
#include "sim/S54SetBulk.hpp"
#include "vtable.h"

// Scalar deleting destructor wrappers.

// 0x54FE70 — vtable +0x3C save: base 0x40AB40, then the 600-int table at
// +0x5C4 and the two words after it. Always 1.
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);

// 0x54FDB0 — load ctor (a1, file): base 0x40A5E0, vptr 0x6295D8, then read
// the 600-int table at +0x5C4 and the two words after it.
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(PTRINT file, void* buf, int len);
// Base: the build-AI module load ctor 0x40A5E0 (T_40A5E0, app/C_vt61D328.hpp,
// sizeof 0x5C0). T_40A5E0 is not polymorphic, so the derived vptr is stored
// explicitly as the first statement.
#include "app/C_vt61D328.hpp"
class C_vt6295D8_54FDB0 : public T_40A5E0 {
public:
    int f5c0;                     // +0x5C0
    int tbl_5c4[0x258];           // +0x5C4
    int f24;                      // +0xF24
    int f28;                      // +0xF28
    C_vt6295D8_54FDB0(int a1, int file);
};
#endif

// 0x54FED0 — next build-list node to build (stage `want`, rule-engine sn
// 0x73 caps how many pending nodes are looked at): skip done/blocked nodes,
// resolve stage 5/6 markers, retry timers (+0x3E0) and hold counters
// (sn 0x72); a node of stage `want` that the AI can afford (0x5A01F0 cost
// into a 0x411840 list, 0x56C560) and place (list +0x1030 0x5509A0) is
// copied into +0x3AA/+0x4AB/+0x5AC and handed to 0x40B370.
// T5502B0List (sim/C_cluster_5502B0.hpp) is this class: the original
// compiled it in this TU (shared EH epilogue only after 0x54FDB0).
// WIP: 1 diff: the -1 constant register (ebx: AddCost arg + EH state) is
// loaded at the `Type() != -1` compare in the original (`or ebx,-1; cmp
// eax,ebx`, plus `or ebx,-1` on the skip path); ours compares an immediate
// and loads ebx before AddCost. Tried a named/top-level -1 local, == / !=
// spellings, folded conditions (W5-11: one combined && condition, `-1 !=`).
// W8: ralog: our #-1 web starts at the AddCost line only; the original has
// two defs (before the compare and on the skip path). A `none` local set to
// -1 in both places is constant-propagated away (no change). Park.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_5502B0.hpp"
class T54FED0Cost {
public:
    T54FED0Cost(int n);           // 0x411840
    ~T54FED0Cost();               // 0x4118B0
    char pad_00[0x70];
};
class T54FED0Node : public T5502B0Node {
public:
    int M_40A320();
    int M_40A350();
    int M_40A400();
    int M_40A430();
    int M_40A140();
    int M_40A340();
    char M_40A460();
    void Countdown_40A3E0();
    void SetInt_40A180(int v);
    void Inc_40A3D0();
};
class T54FED0Stats {
public:
    int Get_579640(int i);
    void SetSn_579660(int i, int v);
    void EndAttackDelay_580680(int v);
};
class T54FED0Ctx {
public:
    int Check_5A02C0(int type);
    void AddCost_5A01F0(int type, int a2, T54FED0Cost* out, int a4);
};
class T54FED0Res { public: int CanAfford_56C560(T54FED0Cost* cost); };
struct T54FED0Ai {
    char pad_00[0x1030];
    T6296A0List list_1030;        // +0x1030
    char pad_1030[0x3720 - 0x1030 - sizeof(T6296A0List)];
    T54FED0Res res_3720;          // +0x3720
    char pad_3721[0x40e4 - 0x3721];
    T54FED0Stats stats_40e4;      // +0x40E4
    char pad_40e5[0x5278 - 0x40e5];
    T54FED0Ctx* ctx_5278;         // +0x5278
};
class C_cluster_5502B0_54FED0 : public T5502B0List {
public:
    void MoveToFront_40B370(T5502B0Node* n);
    T5502B0Node* Next_54FED0(int want);
};
#endif


// 0x54FD40 — ctor: base 0x40A480, vptr 0x6295D8, zero the 600-int table at
// +0x5C4 and the words around it.
MATCH_FUNC(0x54FD40)
TribeBuildAIModule* TribeBuildAIModule::Ctor_54FD40(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    ((BuildAIModule*)this)->Ctor_40A480(a1, a2);
    this->f_5c0 = 0;
    *(int*)this = 0x6295d8;
    for (int i = 0; i < 0x258; i++)
        ((&this->tbl_5c4[0]))[i] = 0;
    this->f24 = 0;
    this->f28 = 0;
#endif
    return this;
}

MATCH_FUNC(0x54FD90)
TribeBuildAIModule* TribeBuildAIModule::D_54FD90(int flags)
{
    Init_54FE50();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54FDB0)
C_vt6295D8_54FDB0::C_vt6295D8_54FDB0(int a1, int file)
    : T_40A5E0(a1, file)
{
    vtbl_00 = (void*)0x6295d8;
    f5c0 = 0;
    for (int i = 0; i < 0x258; i++)
        sub_4BE980(file, &tbl_5c4[i], 4);
    sub_4BE980(file, &f24, 4);
    sub_4BE980(file, &f28, 4);
}
#endif

MATCH_FUNC(0x54FE50)
void TribeBuildAIModule::Init_54FE50()
{
    SET_VTABLE(this, 6295D8);
    ((T40AAA0*)this)->Init_40AAA0();
}

MATCH_FUNC(0x54FE60)
void S54SetBulk::SetInt_54FE60(PTRINT v)
{
    *(int*)((char*)this + 0x5c0) = v;
}

MATCH_FUNC(0x54FE70)
int TribeBuildAIModule::Save_54FE70(int file)
{
    Save_40AB40(file);
    for (int i = 0; i < 0x258; i++)
        sub_4BEBD0(file, &tbl_5c4[i], 4);
    sub_4BEBD0(file, &f24, 4);
    sub_4BEBD0(file, &f28, 4);
    return 1;
}

#ifndef MATCHED_NATIVE
// 2026-12-23 wave 11: MATCH (7 -> 0): the CanAfford and list checks are two ifs, each with its own `next; continue`
// (the merged copy gives the #-1 constant its register across the `Type != -1` compare).
MATCH_FUNC(0x54FED0)
T5502B0Node* C_cluster_5502B0_54FED0::Next_54FED0(int want)
{
    int n = 0;
    T54FED0Node* node = (T54FED0Node*)sentinel_f0.next_6c;
    while (n <= ((T54FED0Ai*)ai_5c0)->stats_40e4.Get_579640(0x73) && node != &sentinel_f0 && node) {
        if (node->M_40A330() || node->M_40A320()) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if (node->M_40A310() == 5 && n == 0) {
            ((T54FED0Ai*)ai_5c0)->stats_40e4.EndAttackDelay_580680(1);
            node->SetInt_40A3A0(0);
            node->SetInt_40A3B0(1);
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if (node->M_40A310() == 6) {
            if (n < 1) {
                ((T54FED0Ai*)ai_5c0)->stats_40e4.SetSn_579660(node->Type_48F970() + 0x9c, node->M_40A350());
                node->SetInt_40A3A0(0);
                node->SetInt_40A3B0(1);
            }
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if (node->M_40A430() != -1 && node->M_40A400() > node->M_40A430()) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if ((node->M_40A140() == 1 && node->M_40A340() > 0) || node->M_40A460()) {
            node->Countdown_40A3E0();
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if (node->M_40A140() == 1 && node->M_40A340() <= 0) {
            node->SetInt_40A180(0);
            if (node->M_40A310() == 0
                && (node->Type_48F970() == 0x232 || node->Type_48F970() == 0x248 || node->Type_48F970() == 0x44))
                node->SetInt_40A3C0(((T54FED0Ai*)ai_5c0)->stats_40e4.Get_579640(0x72) - 1);
        }
        n++;
        if (want != node->M_40A310()) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        node->Inc_40A3D0();
        int k = node->M_40A340();
        if (k > ((T54FED0Ai*)ai_5c0)->stats_40e4.Get_579640(0x72) && !node->M_40A140()
            && !node->M_40A460()) {
            if (node->Type_48F970() != -1 || node->M_40A310()) {
                node->SetInt_40A180(1);
                if (node->M_40A310() == 0
                    && (node->Type_48F970() == 0x232 || node->Type_48F970() == 0x248 || node->Type_48F970() == 0x44))
                    node->SetInt_40A3C0(((T54FED0Ai*)ai_5c0)->stats_40e4.Get_579640(0x72) * 6);
                else
                    node->SetInt_40A3C0(((T54FED0Ai*)ai_5c0)->stats_40e4.Get_579640(0x72));
                node = (T54FED0Node*)node->next_6c;
                continue;
            }
        }
        if (!((T54FED0Ai*)ai_5c0)->ctx_5278->Check_5A02C0(node->Type_48F970())) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        T54FED0Cost cost(4);
        ((T54FED0Ai*)ai_5c0)->ctx_5278->AddCost_5A01F0(node->Type_48F970(), -1, &cost, 1);
        if (!((T54FED0Ai*)ai_5c0)->res_3720.CanAfford_56C560(&cost)) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        if (!((T54FED0Ai*)ai_5c0)->list_1030.M_5509A0(node)) {
            node = (T54FED0Node*)node->next_6c;
            continue;
        }
        strncpy_5FCB40((char*)this + 0x3aa, node->Name_40A0D0(), 0x3f);
        id_5ac = node->Id_47DA00();
        strncpy_5FCB40((char*)this + 0x4ab, node->next_6c->Name_40A0D0(), 0x3f);
        id_5ac = node->Id_47DA00();
        MoveToFront_40B370(node);
        return node;
    }
    return 0;
}
#endif
