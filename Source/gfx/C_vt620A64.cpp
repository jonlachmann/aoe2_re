#include "ui/C_vt6218FC.hpp"
#include "C_vt620A64.hpp"

MATCH_FUNC(0x46A900)
C_vt620A64* C_vt620A64::Ref_46A900()
{
    return (C_vt620A64*)((char*)this + 4);
}

// 0x46A910 — set the +0x34 and +0x04 positions.
MATCH_FUNC(0x46A910)
void C_vt620A64::SetPos_46A910(Three46 v)
{
    pos_34 = v;
    *(Three46*)pos_04 = pos_34;
}

MATCH_FUNC(0x46A940)
C_vt620A64* C_vt620A64::Ref_46A940()
{
    return (C_vt620A64*)((char*)this + 0x10);
}

MATCH_FUNC(0x46A950)
C_vt620A64* C_vt620A64::Ref_46A950()
{
    return (C_vt620A64*)((char*)this + 0x1c);
}

MATCH_FUNC(0x46A960)
C_vt620A64* C_vt620A64::Ref_46A960()
{
    return (C_vt620A64*)((char*)this + 0x28);
}

MATCH_FUNC(0x46A970)
C_vt620A64* C_vt620A64::Ref_46A970()
{
    return (C_vt620A64*)((char*)this + 0x64);
}

MATCH_FUNC(0x46A980)
void C_vt620A64::Copy_46A980(Three46* src)
{
    field_64 = *src;
}

MATCH_FUNC(0x46A9A0)
float C_vt620A64::Get_46A9A0()
{
    return *(float*)((char*)this + 0x6c);
}

MATCH_FUNC(0x46A9B0)
void C_vt620A64::SetInt_46A9B0(int v)
{
    *(int*)((char*)this + 0x6c) = v;
}

MATCH_FUNC(0x46A9C0)
void C_vt620A64::SetInt_46A9C0(int v)
{
    *(int*)((char*)this + 0xb0) = v;
}

MATCH_FUNC(0x46A9D0)
float C_vt620A64::Get_46A9D0()
{
    return *(float*)((char*)this + 0x68);
}

MATCH_FUNC(0x46A9E0)
void C_vt620A64::SetInt_46A9E0(int v)
{
    *(int*)((char*)this + 0x68) = v;
}

MATCH_FUNC(0x46A9F0)
float C_vt620A64::Get_46A9F0()
{
    return *(float*)((char*)this + 0x64);
}

MATCH_FUNC(0x46AA00)
void C_vt620A64::SetInt_46AA00(int v)
{
    *(int*)((char*)this + 0x64) = v;
}

MATCH_FUNC(0x46AA10)
C_vt620A64* C_vt620A64::Ref_46AA10()
{
    return (C_vt620A64*)((char*)this + 0x70);
}

MATCH_FUNC(0x46AA20)
void C_vt620A64::Copy_46AA20(Three46* src)
{
    field_70 = *src;
}

MATCH_FUNC(0x46AA40)
float C_vt620A64::Get_46AA40()
{
    return *(float*)((char*)this + 0x78);
}

MATCH_FUNC(0x46AA50)
void C_vt620A64::SetInt_46AA50(int v)
{
    *(int*)((char*)this + 0x78) = v;
}

MATCH_FUNC(0x46AA60)
float C_vt620A64::Get_46AA60()
{
    return *(float*)((char*)this + 0x74);
}

MATCH_FUNC(0x46AA70)
void C_vt620A64::SetInt_46AA70(int v)
{
    *(int*)((char*)this + 0x74) = v;
}

MATCH_FUNC(0x46AA80)
float C_vt620A64::Get_46AA80()
{
    return *(float*)((char*)this + 0x70);
}

MATCH_FUNC(0x46AA90)
void C_vt620A64::SetInt_46AA90(int v)
{
    *(int*)((char*)this + 0x70) = v;
}

MATCH_FUNC(0x46AAA0)
float C_vt620A64::Get_46AAA0()
{
    return *(float*)((char*)this + 0x94);
}

MATCH_FUNC(0x46AAB0)
float C_vt620A64::Get_46AAB0()
{
    return *(float*)((char*)this + 0x98);
}

MATCH_FUNC(0x46AAC0)
float C_vt620A64::Get_46AAC0()
{
    return *(float*)((char*)this + 0x9c);
}

// 0x46AAD0 — test bit `bit` (0..31) of +0xAC via the 0x620958 mask table.
extern unsigned int g_620958[32];
MATCH_FUNC(0x46AAD0)
int C_vt620A64::Check_46AAD0(int bit)
{
    if (bit >= 0 && bit < 32 && (mask_AC & g_620958[bit]) > 0)
        return 1;
    return 0;
}

// 0x46AB00 — set (on == 1) or clear bit `bit` (0..31) of +0xAC via the
// 0x620958 mask table.
extern unsigned int g_620958[32];
MATCH_FUNC(0x46AB00)
void C_vt620A64::SetBit_46AB00(int bit, int on)
{
    if (on == 1) {
        if (bit >= 0 && bit < 32)
            mask_AC |= g_620958[bit];
    } else {
        if (bit >= 0 && bit < 32)
            mask_AC &= ~g_620958[bit];
    }
}

MATCH_FUNC(0x46AB60)
void C_vt620A64::SetInt_46AB60(int v)
{
    *(int*)((char*)this + 0xac) = v;
}

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td46ab90 {
public:
    void Other_46ab90();
};
MATCH_FUNC(0x46AB70)
C_vt620A64* C_vt620A64::D_46AB70(int flags)
{
    ((Td46ab90*)this)->Other_46ab90();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}



class TUGOrder;
extern int __cdecl rand_5FCA45();

// --- 0x470DA0..0x4727D0: unit-group order helpers (batch 25) ---
#include "gfx/C_cluster_465B10.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
static inline C_vt62D238* World() { return g_6645c4->world_41C; }
extern void* __cdecl sub_5F8F60(int n);

struct TUGVec {
    float x, y, z;
    TUGVec() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void Zero() { x = 0; y = 0; z = 0; }
};
struct TUGRec {
    int id_00;
    int field_04;
    int field_08;
    TUGVec a_0c;
    Vector3 b_18;
    TUGVec c_24;
    TUGRec() { Reset(); }
    void Reset()
    {
        id_00 = 0;
        field_04 = -1;
        field_08 = -1;
        a_0c.x = 0.0f; a_0c.y = 0.0f; a_0c.z = 0.0f;
        b_18.x = 0.0f; b_18.y = 0.0f; b_18.z = 0.0f;
        c_24.x = 0.0f; c_24.y = 0.0f; c_24.z = 0.0f;
    }
};



#ifndef MATCHED_NATIVE
// 0x46AB90 — destructor body: release every member still linked to the
// group (+0x78), stopping the ones that may rejoin and, for a whole-world
// group with an order, re-sending them at the order target (slot +0xA0);
// free the id / record / formation / +0x330 arrays, clear the event list
// (0x4727D0), then the +0x340 / +0x174 / +0x130 member dtors and the
// 0x488350 base dtor.
// local view: an EH dtor needs real member / base dtors.
// WIP: two scratch-register picks differ: the member test loads +0x78 into ecx
// and +0xC4 into eax (original: eax / ecx), and the ids_D8 free after the loop
// uses edx (original eax); the rest is exact. Tried flipping the compare, inline
// compare helpers, id / ids / world locals, permute.py (8 rounds, no gain).
class B46AB90_488350 {
public:
    virtual void vslot_00();
    ~B46AB90_488350();            // 0x488350
    char pad_04[0x130 - 4];
};
struct M46AB90_4695B0 {
    ~M46AB90_4695B0();            // 0x4695B0 formation path list
    char pad_00[0x44];
};
struct M46AB90_46A280 {
    ~M46AB90_46A280();            // 0x46A280 per-rank groups
    char pad_00[0x1bc];
};
struct M46AB90_43F8C0 {
    ~M46AB90_43F8C0();            // 0x43F8C0 saved formation list
    char pad_00[0xc];
};
struct TUGEff46AB90 { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
class C_vt620A64_46AB90 : public B46AB90_488350 {
public:
    M46AB90_4695B0 path_130;      // +0x130
    M46AB90_46A280 ranks_174;     // +0x174
    char pad_330[0x340 - 0x330];
    M46AB90_43F8C0 saved_340;     // +0x340
    ~C_vt620A64_46AB90();
};
WIP_FUNC(0x46AB90)
C_vt620A64_46AB90::~C_vt620A64_46AB90()
{
    C_vt620A64* g = (C_vt620A64*)this;
    C_vt61CE24* t = 0;
    if (g->target_34C != -1) {
        if (g->field_350 == 1)
            t = World()->GetObject_5EA420(g->target_34C);
        else {
            TUGEff46AB90* e = (TUGEff46AB90*)World()->FindEffect_5EB0F0(g->target_34C);
            if (e && e->count_d0 > 0) {
                int* ids = e->ids_d8;
                t = World()->GetObject_5EA420(ids[0]);
            }
        }
    }
    if (g->ids_D8) {
        if (World()) {
            for (int i = 0; i < g->count_D0; i++) {
                C_vt61CE24* u = World()->GetObject_5EA420(g->ids_D8[i]);
                if (u && u->group_id_78 == g->id_C4) {
                    u->group_id_78 = -1;
                    if (u->Moving_48F7F0() == 1 && g->CanJoin_46C4B0(g->ids_D8[i]) == 1) {
                        u->Stop_48F830();
                        u->M_4921F0();
                    }
                    if (g->pending_F4 == 1 && g->order_33C != -1) {
                        u->M_4088A0();
                        u->Stop_48F830();
                        if (t)
                            u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                        else
                            u->M_408060(0, g->pos_354[0], g->pos_354[2], 0);
                    }
                }
            }
        }
        sub_5F90B0(g->ids_D8);
        g->ids_D8 = 0;
    }
    if (g->recs_DC) {
        sub_5F90B0(g->recs_DC);
        g->recs_DC = 0;
    }
    g->count_D0 = 0;
    g->cap_D4 = 0;
    if (g->ids_E4) {
        sub_5F90B0(g->ids_E4);
        g->ids_E4 = 0;
    }
    g->count_E4 = 0;
    C_cluster_465B10* f = g->form_EC;
    if (f) {
        f->Clear_465B50();
        sub_5F90B0(f);
        g->form_EC = 0;
    }
    f = g->form_F0;
    if (f) {
        f->Clear_465B50();
        sub_5F90B0(f);
        g->form_F0 = 0;
    }
    if (g->arr_330) {
        sub_5F90B0(g->arr_330);
        g->arr_330 = 0;
        g->count_334 = 0;
        g->cap_338 = 0;
    }
    g->ClearList_4727D0();
}
#endif

// 0x46AE40 — set the group's world id (+0xC4); 0x5E5CF0 hands out ids.
MATCH_FUNC(0x46AE40)
void C_vt620A64::SetId_46AE40(int v)
{
    id_C4 = v;
}

// 0x46AE50 — set the group stance; a whole world group (+0xF4 == 1) pushes
// it to every member's AI (0x4174A0).
MATCH_FUNC(0x46AE50)
void C_vt620A64::SetStance_46AE50(int v)
{
    stance_CC = v;
    if (pending_F4 == 1) {
        for (int i = 0; i < count_D0; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u && u->AI_52BDA0())
                u->AI_52BDA0()->SetStance_4174A0(v);
        }
    }
}

// 0x46AED0 — pick the group stance (+0xCC) as the most common member AI
// +0x169 mode (0..3, ties to the lower one), then store `stance` in every
// member's AI +0x190 vote; with a1 == 1 also push the picked stance (0x4174A0).
struct TUGAI169 {
    char pad_00[0x169];
    unsigned char mode_169;       // +0x169
};
MATCH_FUNC(0x46AED0)
void C_vt620A64::M_46AED0(int a1, int stance)
{
    int n0 = 0;
    int n1 = 0;
    int n2 = 0;
    int n3 = 0;
    int i;
    C_vt61CE24* u;
    for (i = 0; i < count_D0; i++) {
        u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0()) {
            if (((TUGAI169*)u->AI_52BDA0())->mode_169 == 0)
                n0++;
            else if (((TUGAI169*)u->AI_52BDA0())->mode_169 == 1)
                n1++;
            else if (((TUGAI169*)u->AI_52BDA0())->mode_169 == 2)
                n2++;
            else if (((TUGAI169*)u->AI_52BDA0())->mode_169 == 3)
                n3++;
        }
    }
    if (n0 >= n1 && n0 >= n2 && n0 >= n3)
        stance_CC = 0;
    else if (n1 >= n2 && n1 >= n3)
        stance_CC = 1;
    else if (n2 >= n3)
        stance_CC = 2;
    else
        stance_CC = 3;
    for (i = 0; i < count_D0; i++) {
        u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0()) {
            u->AI_52BDA0()->byte_190 = (unsigned char)stance;
            if (a1 == 1) {
                switch (stance_CC) {
                case 0:
                    u->AI_52BDA0()->SetStance_4174A0(0);
                    break;
                case 1:
                    u->AI_52BDA0()->SetStance_4174A0(1);
                    break;
                case 2:
                    u->AI_52BDA0()->SetStance_4174A0(2);
                    break;
                case 3:
                    u->AI_52BDA0()->SetStance_4174A0(3);
                    break;
                }
            }
        }
    }
}

// 0x46B080 — majority vote over the members' AI +0x190 stance; adopt it
// (0x46C910) unless it is 0..2, else reset (0x46C950) and clear the votes.
MATCH_FUNC(0x46B080)
void C_vt620A64::Vote_46B080()
{
    int counts[9];
    int i;
    for (i = 0; i < 9; i++)
        counts[i] = 0;
    for (i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0()) {
            unsigned char s = u->AI_52BDA0()->byte_190;
            if (s < 9)
                counts[s]++;
        }
    }
    int best = 0;
    for (int k = 1; k < 9; k++) {
        if (counts[k] > counts[best])
            best = k;
    }
    if (best != -1 && best != 0 && best != 2 && best != 1) {
        AdoptStance_46C910(best);
        return;
    }
    ClearStance_46C950();
    for (i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0())
            u->AI_52BDA0()->byte_190 = 0;
    }
}

// 0x46B1B0 — replace the +0xE4 id list with a copy of ids[n].
#pragma intrinsic(memcpy)
MATCH_FUNC(0x46B1B0)
int C_vt620A64::SetIds_46B1B0(int* ids, int n)
{
    if (ids_E4) {
        sub_5F90B0(ids_E4);
        ids_E4 = 0;
    }
    count_E4 = 0;
    ids_E4 = (int*)sub_5F8F60(n * 4);
    if (!ids_E4)
        return 0;
    memcpy(ids_E4, ids, n * 4);
    count_E4 = n;
    return 1;
}
#pragma function(memcpy)

// 0x46B230 — replace id in the +0xE4 list with -1.
MATCH_FUNC(0x46B230)
int C_vt620A64::Drop_46B230(int id)
{
    for (int i = 0; i < count_E4; i++) {
        if (ids_E4[i] == id) {
            ids_E4[i] = -1;
            return 1;
        }
    }
    return 0;
}

// 0x46B270 — per-tick group update (slot +0xA8): steer and turn the group,
// re-lay the formation when members change, run the current order, then
// drive each member to its formation slot and age the per-unit records.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49B030.hpp"
#include "ui/C_cluster_46BF90.hpp"
#include <math.h>
extern C_cluster_49B030* g_66db74;
extern int g_66db5c;
extern int g_64d4d8;
extern unsigned char g_65e3c7;
extern unsigned char g_65e3c8;
extern int g_652bb8;
extern int g_66e3f4;
extern float g_620b10;
void Scan_48BAF0(C_vt61CE24* obj, const Vector3& p0, const Vector3& p1, int* list, int count,
                 char draw, float scale);
WIP_FUNC(0x46B270) // 2336 vs 2330 B, ~450 diff lines, all control flow/calls right: register roles differ (orig: ebx=0, ebp=refill then the record offset i*0x30 of both loops with spill [esp+0x20], form slot k on the stack [esp+0x18]; ours: ebp=0, ebx=&dir_10/refill/k/loop-2 offset, loop-1 offset on the stack, constant 1 in edi), frame 0x50 vs 0x54; also the sqrt squares z first with fld st0 in the orig. Tried k/i/j scoping, nested ifs, permute.py (no gain)
int C_vt620A64::Update_46B270()
{
    if (!ids_D8 || count_D0 < 1)
        return 0;
    if (count_D0 < 2 && pending_F4 == 1)
        pending_F4 = 0;
    if ((g_620958[6] & flags_FC) > 0)
        return 0;
    Nearest_472840();
    if (!nearest_B8)
        return 0;
    if (Check_94(1) == 1 && (g_620958[10] & flags_FC) <= 0 && FormType_46CDF0())
        GoNearest_46D390();
    ranks_174.Prune_46A460();
    Vector3 dir = *(Vector3*)&dir_10;
    if (pending_F4 == 0 && (g_620958[8] & flags_FC) > 0)
        Tick_488850(0, (int)this);
    else
        Tick_488850(1, (int)this);
    if ((g_620958[8] & flags_FC) > 0) {
        if (pending_F4 == 0) {
            if (g_66db5c) {
                g_66db74->Zero_49F240(6);
                Vector3 e;
                e = 3.0f * dir + *(Vector3*)pos_04;
                g_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], e.x, e.z, g_65e3c7, 6);
                e = 5.0f * *(Vector3*)&dir_10 + *(Vector3*)pos_04;
                g_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], e.x, e.z, g_65e3c8, 6);
            }
            if (fabs(((Vector3*)&dir_10)->Angle(dir)) > g_620b10) {
                path_130.Clear_469AB0();
                M_46D7B0(100.0f);
                M_46C980(-1);
                if (form_F0) {
                    form_F0->Reset_4670E0();
                    form_F0->Assign_467310((TFormGroup*)this);
                }
            } else if (Check_94(1) == 1) {
                M_46D7B0(100.0f);
            }
        } else {
            GoAhead_46D640(2.0f);
        }
        PopOrders_488730();
        Tick_488850(1, (int)this);
        if (form_F0) {
            int z = 0;
            form_F0->Layout_4678E0((TFormGroup*)this, &z, 0);
        }
        flags_FC &= ~g_620958[8];
    }
    int oldCount = count_D0;
    M_46CE10(1);
    ((C_cluster_46BF90*)this)->SaveValues_472930();
    if (form_F0)
        form_F0->MinRange_467EB0();
    int refill = 0;
    int relayout = 0;
    if (oldCount != count_D0) {
        if (order_33C == 9 && form_F0 && form_F0->type_00 == 6)
            refill = 1;
        else if (field_39C > 6.0f)
            relayout = 1;
        else
            flags_FC |= g_620958[7];
    }
    if ((g_620958[7] & flags_FC) > 0 && field_39C > 6.0f) {
        relayout = 1;
        flags_FC &= ~g_620958[7];
        flags_FC &= ~g_620958[1];
    }
    if ((g_620958[1] & flags_FC) > 0 && field_39C > 6.0f && IsIdle_46E810(0) == 1) {
        relayout = 1;
        flags_FC &= ~g_620958[1];
    }
    if (order_33C != -1) {
        if (order_33C == 1) {
            if (CheckDone_470DA0(&relayout) == 1)
                return 0;
        } else if (order_33C == 9) {
            if (pending_F4 == 1)
                M_4712D0(&relayout);
            else if (Step_470EA0(&relayout) == 1)
                return 0;
        } else if (Attack_471A90(&relayout) == 1) {
            return 0;
        }
    }
    if (refill == 1 && form_F0)
        form_F0->Refill_4677C0((TFormGroup*)this);
    else if (relayout == 1)
        M_46C980(-1);
    flags_FC &= ~g_620958[9];
    int i;
    C_vt61CE24* u;
    TFormSlot* slots;
    if (form_F0 && (slots = form_F0->slots_0c) != 0 && form_F0->count_04 > 0) {
        for (i = 0; i < count_D0; i++) {
            g_652bb8 = ids_D8[i];
            u = World()->GetObject_5EA420(ids_D8[i]);
            if (!u)
                continue;
            int k = form_F0->Find_465BB0(ids_D8[i]);
            if (k == -1) {
                if (u->M_408C20(1) == 0 && u->M_408B90() != 4 && u->M_408B90() != 5
                    && u->M_408B90() != 11 && u->Moving_48F7F0() == 1)
                    u->Stop_48F830();
                continue;
            }
            if (pending_F4 == 1 && vals_3A0[i] < 5.0f)
                continue;
            if (recs_DC[i].id_00 == 1) {
                Scan_48BAF0(u, u->CopyE4_407CB0(), slots[k].pos_1c, ids_D8, count_D0, 1, 1.0f);
                if (g_66e3f4 <= 0) {
                    u->Halt_48F170();
                } else {
                    recs_DC[i].b_18.x = recs_DC[i].b_18.x - World()->DeltaSec_5EB2F0();
                    if (!(recs_DC[i].b_18.x > 0.0f)) {
                        u->Halt_48F170();
                    } else {
                        if (recs_DC[i].b_18.z > 0.0f)
                            continue;
                        u->Halt_48F170();
                    }
                }
                recs_DC[i].Reset();
            }
            M_4701F0(ids_D8[i], i, &slots[k]);
        }
    }
    g_652bb8 = -1;
    for (i = 0; i < count_D0; i++) {
        if (recs_DC[i].id_00 == 0)
            continue;
        g_652bb8 = ids_D8[i];
        u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        if (recs_DC[i].field_08 == 2) {
            u->Stop_48F830();
            u->M_4921F0();
            recs_DC[i].b_18.x = recs_DC[i].b_18.x - World()->DeltaSec_5EB2F0();
            if (recs_DC[i].b_18.x > 0.0f)
                continue;
            recs_DC[i].Reset();
            u->Halt_48F170();
        } else if (u->slot_169()) {
            recs_DC[i].Reset();
        } else {
            u->UseC8_4921D0();
            Vector3 d;
            d = u->CopyE4_407CB0() - *(Vector3*)&recs_DC[i].c_24;
            recs_DC[i].b_18.z -= (float)sqrt(d.x * d.x + d.z * d.z);
            *(Vector3*)&recs_DC[i].c_24 = u->CopyE4_407CB0();
        }
    }
    g_652bb8 = -1;
    if (event_count_394 > 0)
        FireEvents_46FB80();
    if (IsIdle_46E810(0) != 1 || (timer_36C += World()->world_time_delta_18) > 3000)
        RandTimer_472820();
    DebugDraw_46BC20();
    M_46BB90();
    return count_D0 > 0;
}
#endif

#include "app/S48F970Get.hpp"   // T48F970: the folded 0x48F970 getter
MATCH_FUNC(0x46BB90)
int C_vt620A64::M_46BB90()
{
    return ((T48F970*)g_6645c4->world_41C->players_4c[player_C8])->Other_48F970();
}

#ifndef MATCHED_NATIVE
// 0x46BBB0 — push the current waypoint onto the +0x130 path when slot
// +0x94(0) holds, refresh (0x488900) and raise mask bit 1 of +0xFC once
// slot +0x94(1) stops holding.
MATCH_FUNC(0x46BBB0)
void C_vt620A64::PushPath_46BBB0()
{
    if (Check_94(0) == 1)
        path_130.Push_469870((int)this, (Vector3*)&pos_34, (Vector3*)&vec_40,
                             (Vector3*)&vec_4c, (Vector3*)&vec_58);
    int r = Check_94(1);
    M_488900();
    if (r == 1 && !Check_94(1))
        flags_FC |= g_620958[1];
}
#endif

// 0x46BC20 — with the debug group id matching (or -1), a live layout count,
// a formation object and mode not 3: zero list 3 (0x49F240), re-stack the
// group (0x468560), then draw a local copy of the heading +0x10 (Vector3)
// shifted by +0x04/+0xC as list 3, colour 0xFE (0x49F1C0).
// The x/z shift goes through an inline helper taking the copy by reference:
// that keeps pos x/z re-read for the draw call (a plain `p.x += pos_04[0]`
// CSEs them into stack temps).
#ifndef MATCHED_NATIVE
static inline void AddXZ46BC20(Vector3& p, const float* a) { p.x += a[0]; p.z += a[2]; }
MATCH_FUNC(0x46BC20)
void C_vt620A64::DebugDraw_46BC20()
{
    if (g_64d4d8 != -1 && g_64d4d8 != id_C4)
        return;
    if (!g_66db5c)
        return;
    if (count_D0 <= 0)
        return;
    if (!form_F0)
        return;
    g_66db74->Zero_49F240(3);
    form_F0->M_468560((TFormGroup*)this);
    if (g_66db5c == 3)
        return;
    Vector3 p = *(Vector3*)&dir_10;
    AddXZ46BC20(p, pos_04);
    g_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], p.x, p.z, 0xfe, 3);
}
#endif

// 0x46BCE0 — add member id (rank group arg a2): skip unknown / unranked
// units and existing members, grow the arrays (10 first, then doubling),
// move the unit out of its old group (+0x78, 0x46BE70), append it with a
// clean record, add it to the rank groups (0x46A300), track the largest
// doubled speed at +0x118 and raise mask bit 1 of +0xFC.
extern float __cdecl sub_465860(void* u);
extern int __cdecl sub_465770(void* unit, void* target);
MATCH_FUNC(0x46BCE0)
int C_vt620A64::Add_46BCE0(int id, int a2)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    if (sub_465770(u, 0) == -1)
        return 0;
    if (Has_46C0C0(id) == 1)
        return 1;
    if (count_D0 >= cap_D4 || cap_D4 == 0) {
        if (cap_D4 == 0 && !Grow_472470(10))
            return 0;
        if (!Grow_472470(cap_D4 * 2))
            return 0;
    }
    if (u->group_id_78 != -1) {
        C_vt620A64* g = (C_vt620A64*)World()->FindEffect_5EB0F0(u->group_id_78);
        if (g && g->Remove_46BE70(u->id_04) == 1)
            u->group_id_78 = -1;
    }
    u->group_id_78 = id_C4;
    ids_D8[count_D0] = id;
    recs_DC[count_D0].Reset();
    count_D0++;
    ranks_174.Add_46A300(id, a2);
    float s = sub_465860(u) * 2;
    if (s > *(float*)&field_118)
        *(float*)&field_118 = s;
    flags_FC |= g_620958[1];
    return 1;
}

// 0x46BE70 — remove member id: clear the unit's +0x78 group link, close the
// id / record gap, reset the last record, drop it from its rank group and
// raise mask bit 1 of +0xFC.
MATCH_FUNC(0x46BE70)
int C_vt620A64::Remove_46BE70(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (u && u->group_id_78 == id_C4)
        u->group_id_78 = -1;
    for (int j = i; j < count_D0 - 1; j++) {
        ids_D8[j] = ids_D8[j + 1];
        recs_DC[j] = recs_DC[j + 1];
    }
    ids_D8[count_D0 - 1] = -1;
    recs_DC[count_D0 - 1].Reset();
    count_D0--;
    ranks_174.Remove_46A3D0((int)this, id);
    flags_FC |= g_620958[1];
    return 1;
}

extern unsigned int g_62096c;
// 0x46BF90 — disband: unlink every member (+0x78), stop the ones that may
// rejoin (0x46C4B0), drop them from the rank groups, clear the id / record
// arrays and raise mask bits 1 and 0x62096C of +0xFC.
MATCH_FUNC(0x46BF90)
void C_vt620A64::Disband_46BF90()
{
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->group_id_78 == id_C4) {
            u->group_id_78 = -1;
            if (u->Moving_48F7F0() == 1 && CanJoin_46C4B0(ids_D8[i]) == 1) {
                u->Stop_48F830();
                u->M_4921F0();
            }
        }
        ranks_174.Remove_46A3D0((int)this, ids_D8[i]);
        ids_D8[i] = -1;
        recs_DC[i].Reset();
    }
    count_D0 = 0;
    { unsigned* p = &flags_FC; *p |= g_620958[1]; }
    flags_FC |= g_62096c;
}

MATCH_FUNC(0x46C0C0)
int C_vt620A64::Has_46C0C0(int id)
{
    return Index_472440(id) != -1;
}

// 0x46C0E0 — the unit's formation slot has +0x2C == 3.
MATCH_FUNC(0x46C0E0)
int C_vt620A64::SlotIs3_46C0E0(int id)
{
    if (!form_F0)
        return 0;
    int i = form_F0->Find_465BB0(id);
    if (i == -1)
        return 0;
    if (!form_F0->slots_0c)
        return 0;
    return form_F0->slots_0c[i].kind_2c == 3;
}

// 0x46C130 — 0 when a member's master type is not one of 4, 0x3A, 0x15, 2,
// 0x14, 0x16, 0x35.
struct TUGMasterType {
    char pad_00[0x16];
    short type_16;                // +0x16
};
MATCH_FUNC(0x46C130)
int C_vt620A64::AllMovable_46C130()
{
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            short t = ((TUGMasterType*)u->master_08)->type_16;
            if (t != 4 && t != 0x3a && t != 0x15 && t != 2 && t != 0x14 && t != 0x16 && t != 0x35)
                return 0;
        }
    }
    return 1;
}

// 0x46C1B0 — nearest member to `pos` with 0x465770 rank `rank` (-1 any) vs
// the target (+0x34C), master +0x10 class `cls` (-1 any), not in `excl`.
struct TUGMasterCls {
    char pad_00[0x10];
    short cls_10;                 // +0x10
};
extern int __cdecl sub_465770(void* unit, void* target);
MATCH_FUNC(0x46C1B0)
int C_vt620A64::Pick_46C1B0(Vector3* pos, int rank, int cls, int* excl, int n)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        int r = sub_465770(u, World()->GetObject_5EA420(target_34C));
        if (rank != -1 && r != rank)
            continue;
        if (cls != -1 && ((TUGMasterCls*)u->master_08)->cls_10 != cls)
            continue;
        if (excl) {
            int j;
            for (j = 0; j < n; j++) {
                if (excl[j] == ids_D8[i])
                    break;
            }
            if (j < n)
                continue;
        }
        Vector3 d;
        d = *pos - u->CopyE4_407CB0();
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    return bestId;
}

// 0x46C330 — as 0x46C1B0 (rank vs no target), skipping members whose
// formation slot in `f` has +0x30 <= `lim`.
MATCH_FUNC(0x46C330)
int C_vt620A64::Pick_46C330(Vector3* pos, int rank, int* excl, int n, C_cluster_465B10* f, int lim)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        int r = sub_465770(u, 0);
        if (rank != -1 && r != rank)
            continue;
        if (n > 0 && excl) {
            int j;
            for (j = 0; j < n; j++) {
                if (excl[j] == ids_D8[i])
                    break;
            }
            if (j < n)
                continue;
        }
        if (f) {
            int k = f->Find_465BB0(ids_D8[i]);
            if (k != -1 && f->slots_0c[k].field_30 <= lim)
                continue;
        }
        Vector3 d;
        d = *pos - u->CopyE4_407CB0();
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    return bestId;
}

class T5BF820 { public: int Id_5BF820(); };
MATCH_FUNC(0x46C4B0)
int C_vt620A64::CanJoin_46C4B0(int id)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    int k = u->M_408B90();
    if (k != 0 && k != 1 && k != 2 && k != 0xd && k != 3 && k != 0xe)
        return 0;
    if (u->AI_52BDA0() && ((T5BF820*)u->AI_52BDA0())->Id_5BF820() != -1)
        return 0;
    return 1;
}

MATCH_FUNC(0x46C530)
int C_vt620A64::RecId_46C530(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    return *(int*)((char*)recs_DC + 48 * i);
}

MATCH_FUNC(0x46C690)
int C_vt620A64::RecField8_46C690(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return -1;
    return *(int*)((char*)recs_DC + 48 * i + 8);
}

// 0x46C560 — fill member `id`'s record (a3 == -1 resets it); +0x24 takes
// the unit's 0x23C vector.
MATCH_FUNC(0x46C560)
int C_vt620A64::Place_46C560(int id, int a2, int a3, Vector3 pos, float a5, float a6)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    if (a3 == -1) {
        recs_DC[i].Reset();
        return 1;
    }
    recs_DC[i].id_00 = 1;
    recs_DC[i].field_04 = a2;
    recs_DC[i].field_08 = a3;
    *(Vector3*)&recs_DC[i].a_0c = pos;
    recs_DC[i].b_18.x = a5;
    recs_DC[i].b_18.z = a6;
    *(Vector3*)&recs_DC[i].c_24 = u->CopyE4_407CB0();
    return 1;
}

// 0x46C6C0 — the member's record +0x0C position (garbage when not a member).
MATCH_FUNC(0x46C6C0)
Vector3 C_vt620A64::RecPos_46C6C0(int id)
{
    Vector3 v;
    int i = Index_472440(id);
    if (i == -1)
        return v;
    return *(Vector3*)((char*)recs_DC + 48 * i + 12);
}

// 0x46C730 / 0x46C750 — clear / bump the +0x1C counter of the per-unit
// 0x30-byte record `i` (+0xDC); -1 is ignored.
MATCH_FUNC(0x46C730)
int C_vt620A64::Clear_46C730(int i)
{
    int result = i;
    if (i != -1) {
        result = 48 * i;
        *(int*)((char*)this->recs_DC + 48 * i + 28) = 0;
    }
    return result;
}

MATCH_FUNC(0x46C750)
int* C_vt620A64::Count_46C750(int i)
{
    int* result = (int*)i;
    if (i != -1) {
        result = (int*)((char*)this->recs_DC + 48 * i + 28);
        ++*result;
    }
    return result;
}

// 0x46C770 — may member `id` act on `targetId` (-1 none) under the stance:
// its formation slot point must lie within 2.5 / 5 / 15 of the target edge
// (or of the unit) for stances 2 / 1 / 0.
// WIP: this/t swap esi<->edi; the no-target arm's return-0 blocks are shared, the original
// keeps them inline and cross-jumps only the 15.0 test (flat/goto shapes and permute tried).
WIP_FUNC(0x46C770)
int C_vt620A64::InRange_46C770(int id, int targetId)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (u) {
        C_vt61CE24* t = World()->GetObject_5EA420(targetId);
        if ((t || targetId == -1) && IsIdle_46E810(1) && stance_CC != 3) {
            int k;
            if (form_F0 && (k = form_F0->Find_465BB0(id)) != -1) {
            TFormSlot* s = &form_F0->slots_0c[k];
            float d;
            if (t) {
                d = t->Dist_52B510(s->pos_1c.x, s->pos_1c.z, s->pos_1c.y);
                if (stance_CC == 2 && d - u->F_474800() > 2.5f)
                    return 0;
                if (stance_CC == 1 && d - u->F_474800() > 5.0f)
                    return 0;
                if (stance_CC == 0 && d - u->F_474800() > 15.0f)
                    return 0;
            } else {
                d = u->Dist_52B510(s->pos_1c.x, s->pos_1c.z, s->pos_1c.y);
                if (stance_CC == 2 && d > 2.5f)
                    return 0;
                if (stance_CC == 1 && d > 5.0f)
                    return 0;
                if (stance_CC == 0 && d > 15.0f)
                    return 0;
            }
            }
            return 1;
        }
    }
    return 0;
}

// 0x46C910 — adopt a stance (1/2 reset via 0x46C950).
MATCH_FUNC(0x46C910)
void C_vt620A64::AdoptStance_46C910(int stance)
{
    if (stance == 2 || stance == 1) {
        ClearStance_46C950();
        return;
    }
    active_stance_F8 = stance;
    M_46C980(stance);
    M_46AED0(1, stance);
}

MATCH_FUNC(0x46C950)
void C_vt620A64::ClearStance_46C950()
{
    pending_F4 = 0;
    active_stance_F8 = 0;
    M_46C980(-1);
    M_46AED0(1, active_stance_F8);
}

#ifndef MATCHED_NATIVE
// 0x46C980 — pick the formation type (stance if given, else the active
// stance, else the current type when pending, else 2/1 from the distance to
// the end of the current path against the player's near/far ranges; 0 when
// all members are movable) and rebuild the layout (+0xF0, previous kept in
// +0xEC) when the type changes or a stance is forced.
struct TUGPath46C980 {
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[4];
    Vector3* pts_14;              // +0x14
};
struct TUGA8_46C980 {
    char pad_00[0x10];
    TUGPath46C980* path_10;       // +0x10
    int M_4A69F0();
};
static inline float Z46C980(const Vector3& v) { return v.z; }
struct TUGPlayer46C980 { char pad_00[0x2c]; int near_2c; int far_30; };
extern Vector3 g_66f630;
extern unsigned int g_620960;
// WIP: VC6 hoists and CSEs the 2D distance sqrt(z*z + x*x) above the ft
// test; the original recomputes it in each of the three tests (ft read first,
// `test cl,ah` reuses ft == 1). Also type is in edi (original ebx) and the
// world pointer in ebx (original edi). Tried: Z() accessor (gives the fld
// st(0) square), inline Len helpers (const&, by value, member), separate ifs
// with goto, (float) casts. Block-scoped z fixes the frame (stance home).
WIP_FUNC(0x46C980)
void C_vt620A64::M_46C980(int stance)
{
    if (count_D0 <= 0)
        return;
    if (!form_F0) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_F0 = mem ? mem->Init_465B10() : 0;
        if (!form_F0)
            return;
    }
    int type = 2;
    if (stance != -1) {
        type = stance;
    } else if (active_stance_F8 != -1 && active_stance_F8 != 0) {
        type = active_stance_F8;
    } else if (pending_F4 == 1) {
        type = form_F0->type_00;
        if (type == 6)
            type = 2;
    } else {
        TUGPath46C980* path = (TUGPath46C980*)World()->FindPath_5EACB0(((TUGA8_46C980*)orders_A8)->M_4A69F0());
        if (path || (path = ((TUGA8_46C980*)orders_A8)->path_10) != 0) {
            Vector3* end = path->count_0c >= 2 ? &path->pts_14[path->count_0c - 1] : &g_66f630;
            Vector3 d;
            d = *end - *(Vector3*)pos_04;
            TUGPlayer46C980* pl = (TUGPlayer46C980*)World()->players_4c[player_C8];
            float farR = (float)pl->far_30;
            float nearR = (float)pl->near_2c;
            if (target_34C != -1)
                farR = target_radius_364 + range_360 + farR;
            if (PathDone_488800() != 1 || M_46E890() != 0) {
                type = 1;
            } else {
                int ft = form_F0->type_00;
                if (ft == 1 && sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) < farR)
                    type = 2;
                else if (ft != 1 && sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) < nearR)
                    type = 2;
                else if (sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) > nearR && sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) > farR)
                    type = 1;
            }
        }
        if ((g_620960 & flags_FC) > 0 && type != 6)
            type = 2;
        if (AllMovable_46C130() == 1)
            type = 0;
        else if (type == 6 && target_34C == -1)
            type = 2;
    }
    if (form_F0->type_00 != type || stance != -1) {
        C_cluster_465B10* f = form_EC;
        if (f) {
            f->Clear_465B50();
            sub_5F90B0(f);
        }
        form_EC = form_F0;
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_F0 = mem ? mem->Init_465B10() : 0;
        if (!form_F0) {
            f = form_EC;
            if (f) {
                f->Clear_465B50();
                sub_5F90B0(f);
            }
            form_EC = 0;
            return;
        }
    }
    switch (type) {
    case 0:
        if (form_F0->type_00 != 0 || form_F0->count_04 != count_D0)
            form_F0->Build_4668F0((TFormGroup*)this);
        break;
    case 1:
        if (form_F0->type_00 != 1 || form_F0->count_04 != count_D0) {
            form_F0->Line_465BE0((TFormGroup*)this, 2, -1, (int*)form_EC, 0, 0);
            return;
        }
        break;
    case 2:
        if (form_F0->type_00 != 2 || form_F0->count_04 != count_D0) {
            form_F0->Line_465BE0((TFormGroup*)this, -1, 2, (int*)form_EC, 0, 0);
            return;
        }
        break;
    case 5:
        if (form_F0->type_00 != 5 || form_F0->count_04 != count_D0)
            form_F0->Loose_466B00((TFormGroup*)this);
        break;
    case 4:
        if (form_F0->type_00 != 4 || form_F0->count_04 != count_D0) {
            form_F0->Box_466430((TFormGroup*)this);
            return;
        }
        break;
    case 3:
        if (form_F0->type_00 != 3 || form_F0->count_04 != count_D0) {
            form_F0->Build_466D00((TFormGroup*)this, form_EC);
            return;
        }
        break;
    case 7:
        if (form_F0->type_00 != 7 || form_F0->count_04 != count_D0) {
            form_F0->Line_465BE0((TFormGroup*)this, -1, 2, (int*)form_EC, 1, 0);
            return;
        }
        break;
    case 8:
        if (form_F0->type_00 != 8 || form_F0->count_04 != count_D0) {
            form_F0->Line_465BE0((TFormGroup*)this, -1, 2, (int*)form_EC, 0, 1);
            return;
        }
        break;
    }
    {
        int z = 0;
        form_F0->Layout_4678E0((TFormGroup*)this, &z, 0);
    }
}
#endif

// 0x46CDF0 — formation type of the current layout (+0xF0), -1 without one.
MATCH_FUNC(0x46CDF0)
int C_vt620A64::FormType_46CDF0()
{
    char* p = (char*)this->form_F0;
    if (p != 0)
        return *(int*)p;
    return -1;
}
#pragma function(memcpy)

// 0x46D390 — head for the member nearest (x/z) to the goal +0x100 (or the
// goal itself when there is none): clear the path, set it through slot
// +0x08, re-aim (0x46D500) and flag 0x620980.
extern unsigned int g_620980;
MATCH_FUNC(0x46D390)
void C_vt620A64::GoNearest_46D390()
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        Vector3 d;
        d = u->CopyE4_407CB0() - *(Vector3*)&goal_100;
        d.y = 0.0f;
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    C_vt61CE24* t = World()->GetObject_5EA420(bestId);
    if (bestId != -1 && t) {
        path_130.Clear_469AB0();
        SetGoal_08(t->CopyE4_407CB0());
    } else {
        path_130.Clear_469AB0();
        SetGoal_08(*(Vector3*)&goal_100);
    }
    FaceMembers_46D500();
    flags_FC |= g_620980;
}

// 0x46D500 — face the group along the members' mean +0xF0 direction
// (slot +0x2C8), normalized, with up (0, 1, 0), through slot +0x18.
// The sum is constructed before n = 0 (its zeros stay immediates) and the
// direction is added straight from the returned temporary (inline Add).
static inline void Add46D500(TUGVec& s, const Vector3& v) { s.x += v.x; s.y += v.y; s.z += v.z; }
MATCH_FUNC(0x46D500)
void C_vt620A64::FaceMembers_46D500()
{
    TUGVec sum;
    int n = 0;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            Add46D500(sum, u->CopyF0_407D00());
            n++;
        }
    }
    float fn = (float)n;
    sum.x /= fn;
    sum.y /= fn;
    sum.z /= fn;
    Vector3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    ((Vector3*)&sum)->Normalize();
    Face_18(*(Vector3*)&sum, up, 1);
}

// 0x46D640 — head for the member nearest (x/z) to the point k along the
// heading +0x10 from the group position +0x04 (slot +0x08).
MATCH_FUNC(0x46D640)
void C_vt620A64::GoAhead_46D640(float k)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    Vector3 p = *(Vector3*)&dir_10;
    p.x *= k;
    p.y *= k;
    p.z *= k;
    p += *(Vector3*)pos_04;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        Vector3 d;
        d = u->CopyE4_407CB0() - p;
        d.y = 0.0f;
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    C_vt61CE24* t = World()->GetObject_5EA420(bestId);
    if (t) {
        Vector3 v;
        v = t->CopyE4_407CB0();
        path_130.Clear_469AB0();
        SetGoal_08(v);
    }
}

// 0x46DCE0 — order the group at target / (x, z): the first member whose
// +0x30 >= 1 picks the order (unit slot +0xA4); all movable -> 0x46FE80,
// else by order: attack-type 0x46E6D0, move 0x46DEF0 / 0x46E2D0; success
// resets the members (0x470D00).
// WIP: the original keeps `result` in the dead z home (stored 0 before the -1 test) and
// default jumps to the shared `return result`; ours keeps it in edi and returns 0 directly.
// Tried result at function scope, default break/goto, per-case 0x470D00 checks.
WIP_FUNC(0x46DCE0)
int C_vt620A64::Order_46DCE0(C_vt61CE24* t, float x, float z)
{
    int order = -1;
    float flag = 0;
    for (int i = 0; i < count_D0 && order == -1; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && !(*(float*)((char*)u + 0x30) < 1.0f))
            order = u->M_4080A0(t, x, z, 0, &flag);
    }
    if (AllMovable_46C130() == 1) {
        if (order == -1)
            return M_46FE80(1, t, x, z, 0);
        return M_46FE80(order, t, x, z, flag);
    }
    int result = 0;
    if (order == -1) {
        result = M_46DEF0(t, x, z, 0, 0);
    } else {
        switch (order) {
        case 3: case 5: case 12: case 101: case 105: case 106: case 110: case 111: case 132:
        case 136:
            result = Order_46E6D0(order, t, x, z, flag);
            break;
        case 1:
            M_46DEF0(t, x, z, 0, 0);
        case 7: case 9: case 104: case 125:
            result = M_46E2D0(t, x, z);
            break;
        default:
            return result;
        }
    }
    if (result == 1)
        HaltMembers_470D00();
    return result;
}

extern unsigned int g_620960;
extern unsigned int g_62096c;
class T416E90 { public: void M_416E90(int ms); };
// Unit view for the float-returning slot +0x118 (C_vt61CE24 declares double).
class TUnitSpeed {
public:
    virtual void p00();
    virtual void p01();
    virtual void p02();
    virtual void p03();
    virtual void p04();
    virtual void p05();
    virtual void p06();
    virtual void p07();
    virtual void p08();
    virtual void p09();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual void p43();
    virtual void p44();
    virtual void p45();
    virtual void p46();
    virtual void p47();
    virtual void p48();
    virtual void p49();
    virtual void p50();
    virtual void p51();
    virtual void p52();
    virtual void p53();
    virtual void p54();
    virtual void p55();
    virtual void p56();
    virtual void p57();
    virtual void p58();
    virtual void p59();
    virtual void p60();
    virtual void p61();
    virtual void p62();
    virtual void p63();
    virtual void p64();
    virtual void p65();
    virtual void p66();
    virtual void p67();
    virtual void p68();
    virtual void p69();
    virtual float Speed_118();
};
class T52BDA0 { public: T416E90* Get_52BDA0(); };

struct TUGMaster {
    char pad_00[0x34];
    int field_34;
    char pad_38[0x6e - 0x38];
    short field_6e;
};
class TUGPath {
public:
    char pad_00[0x08];
    int field_08;
    int count_0c;
    char pad_10[0x18 - 0x10];
    float dist_18;
    int M_4A70C0();
    void M_4A7270(int* ids, int n);
};
extern int __cdecl sub_4A7720(const Vector3& from, Vector3* to, int a3, int a4, int target,
                              int* ids, int nids, int a8, int a9, TWorldPath* path, int a11,
                              int a12, int a13);
extern int g_66c9b8[2];

// Inline point zero: its boundary sets the original's store schedule
// (0x46E1B0, 0x46E620).
struct TUGPoint {
    float x, y, z;
    void Zero() { x = 0; y = 0; z = 0; }
    void Set(const Vector3& v) { x = v.x; y = v.y; z = v.z; }
};

#ifndef MATCHED_NATIVE
// 0x46DEF0 — move the group to (x, z): drop the target; all movable ->
// 0x46FE80; else (speed +0xB0 > 0) build a world path (0x5EACE0) through
// +0x04, the +0x330 waypoints and (x, +0x10C, z), flag it direct (bit 0 of
// +0x20 when a5, bit 1 unless within 5 of the goal), queue it on the +0xA8
// order list (0x4A6AC0) and start order 1, picking a formation stance.
struct TUGPath46DEF0 {
    char pad_00[0x18];
    float dist_18;                // +0x18
    char pad_1c[0x20 - 0x1c];
    unsigned int flags_20;        // +0x20
    int Append_4A6FF0(void* p);
    int M_4A70C0();
};
struct TUGA8_46DEF0 {
    char pad_00[0xc];
    int kind_0c;                  // +0x0C
    void M_4A6990();
    void Add_4A6AC0(TUGPath46DEF0* p, float r, int target);
};
struct TUGPlayer46DEF0 { char pad_00[0x2c]; int count_2c; };
extern unsigned int g_620978;
struct TUGGoal46DEF0 {
    float x, y, z;
    TUGGoal46DEF0(float a, float b, float c) { x = a; y = b; z = c; }
};
static inline float Dist46DEF0(TUGPath46DEF0* p) { return p->dist_18; }
static inline float Z46DEF0(const Vector3& v) { return v.z; }
// The goal-distance square: Z(d)*Z(d) gives `fld z; fld st0; fmulp`, and the
// parentheses around it (a no-op node in the x87 scheduler window) keep z*z
// ahead of x*x.
MATCH_FUNC(0x46DEF0)
int C_vt620A64::M_46DEF0(C_vt61CE24* t, float x, float z, float r, int a5)
{
    field_350 = -1;
    target_34C = -1;
    ((TUGPoint*)pos_354)->Zero();
    range_360 = 0;
    target_radius_364 = 0;
    M_472970(-1);
    FillInf_472A70();
    if (AllMovable_46C130() == 1)
        return M_46FE80(1, t, x, z, r);
    if (path_z_B0 < 1e-07f)
        return 0;
    TUGPath46DEF0* p = (TUGPath46DEF0*)World()->AddPath_5EACE0();
    if (!p)
        return 0;
    p->Append_4A6FF0(pos_04);
    if (count_334 > 0) {
        for (int i = 0; i < count_334; i++)
            p->Append_4A6FF0(&arr_330[i]);
        count_334 = 0;
    }
    TUGGoal46DEF0 goal(x, *(float*)&field_10C, z);
    p->Append_4A6FF0(&goal);
    if (a5 == 0) {
        p->flags_20 &= ~g_620958[0];
        { unsigned int* f = &p->flags_20; *f |= g_620958[1]; }
    } else {
        p->flags_20 |= g_620958[0];
        Vector3 d;
        d = *(Vector3*)pos_04 - *(Vector3*)&goal;
        if ((float)sqrt(d.x * d.x + (Z46DEF0(d) * Z46DEF0(d))) < 5.0f)
            p->flags_20 &= ~g_620958[1];
        else {
            unsigned int* f = &p->flags_20; *f |= g_620958[1];
        }
    }
    p->M_4A70C0();
    ((TUGA8_46DEF0*)orders_A8)->M_4A6990();
    if (t)
        ((TUGA8_46DEF0*)orders_A8)->Add_4A6AC0(p, r, t->id_04);
    else
        ((TUGA8_46DEF0*)orders_A8)->Add_4A6AC0(p, r, -1);
    ((TUGA8_46DEF0*)orders_A8)->kind_0c = 2;
    HaltMembers_470D00();
    pos_354[0] = x;
    order_33C = 1;
    pos_354[2] = z;
    if (pending_F4 == 0) {
        if (!Check_94(1)) {
            if (!(Dist46DEF0(p) > ((TUGPlayer46DEF0*)World()->players_4c[player_C8])->count_2c))
                M_46C980(2);
            else
                M_46C980(1);
        }
        flags_FC |= g_620978;
        return 1;
    }
    if (!Check_94(1))
        M_46C980(active_stance_F8);
    return 1;
}

#endif

// 0x46E1B0 — drop the target, reset the per-unit state and append the
// waypoint (x, +0x10C, z) to the +0x330 list (growing it 5, then x2).
struct TUGWay {
    float x;
    int y;
    float z;
};
MATCH_FUNC(0x46E1B0)
int C_vt620A64::AddWaypoint_46E1B0(float x, float z)
{
    field_350 = -1;
    target_34C = -1;
    ((TUGPoint*)pos_354)->Zero();
    range_360 = 0;
    target_radius_364 = 0;
    M_472970(-1);
    FillInf_472A70();
    if (count_334 >= cap_338 || cap_338 == 0) {
        if (cap_338 == 0 && !Grow_472700(5))
            return 0;
        if (!Grow_472700(cap_338 * 2))
            return 0;
    }
    ((TUGWay*)arr_330)[count_334].x = x;
    ((TUGWay*)arr_330)[count_334].y = field_10C;
    ((TUGWay*)arr_330)[count_334].z = z;
    count_334++;
    return 1;
}

MATCH_FUNC(0x46E290)
int C_vt620A64::Reset_46E290()
{
    Reset_471BE0();
    M_472970(-1);
    FillInf_472A70();
    if (!pending_F4) {
        HaltMembers_470D00();
        Disband_46BF90();
    }
    return 1;
}

// 0x46E2D0 — attack target (resolved through 0x472420) from (x, z): a world
// group re-targeting the same object does nothing; otherwise drop the old
// target, lay the path (0x46DEF0, own range when not a world group) and on
// success record the target, its position, range and footprint radius
// (order 9).
// The position + range go through an inline setter on a view of the +0x34C
// order record (lea of the point, as the original); the mask clear goes
// through a pointer so the +0xFC load stays after the radius.
#include "ui/C_cluster_46E2D0.hpp"
struct TUGFoot { char pad_00[0x34]; float r_34; float r_38; };
extern unsigned int g_620964;
extern unsigned int g_620968;
struct TUGRec46E2D0 {
    int target_00;                // +0x34C
    int kind_04;                  // +0x350
    Vector3 pos_08;               // +0x354
    float range_14;               // +0x360
    void Set(const Vector3& v, float r) { pos_08 = v; range_14 = r; }
};
MATCH_FUNC(0x46E2D0)
int C_vt620A64::M_46E2D0(C_vt61CE24* t, float x, float z)
{
    if (t) {
        C_vt61CE24* u = (C_vt61CE24*)C_cluster_46E2D0::Resolve_472420((S472420*)t);
        if (pending_F4 != 1 || target_34C != u->id_04) {
            if (pending_F4 == 1)
                GoNearest_46D390();
            field_350 = -1;
            target_34C = -1;
            ((TUGPoint*)pos_354)->Zero();
            range_360 = 0;
            target_radius_364 = 0;
            if (u->byte_4e == 0x50)
                M_472970(u->id_04);
            else
                M_472970(-1);
            FillInf_472A70();
            if (pending_F4 == 0)
                HandOver_472380(u);
            float r;
            if (pending_F4 == 0)
                r = attack_range_11C;
            else
                r = 0;
            if (pending_F4 == 0)
                PickResponders_46F7B0(u);
            int res = M_46DEF0(u, x, z, r, 0);
            if (res == 1) {
                target_34C = u->id_04;
                field_350 = res;
                ((TUGRec46E2D0*)&target_34C)->Set(u->CopyE4_407CB0(), r);
                TUGFoot* m = (TUGFoot*)u->master_08;
                target_radius_364 = (float)sqrt(m->r_34 * m->r_34 + m->r_38 * m->r_38);
                order_33C = 9;
                { unsigned int* f = &flags_FC; *f &= ~g_620964; }
                flags_FC |= g_620968;
                return 1;
            }
        }
    }
    return 0;
}

// 0x46E470 — drop the target and reset the members; with more than one rank
// queue four re-lay events (0x2712, pi/4) one second apart, else turn by pi
// (0x48A010), raise mask 0x62095C, restamp and flip the formation's +0x1C.
static inline Three46* ZeroP_46E470(Three46& p) { p.a = 0; p.b = 0; p.c = 0; return &p; }
MATCH_FUNC(0x46E470)
int C_vt620A64::Regroup_46E470()
{
    if (!form_F0 || !pending_F4)
        return 0;
    field_350 = -1;
    target_34C = -1;
    ((TUGPoint*)pos_354)->Zero();
    range_360 = 0;
    target_radius_364 = 0;
    M_472970(-1);
    FillInf_472A70();
    HaltMembers_470D00();
    if (ranks_174.field_0 > 1) {
        Three46 p;
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 1000);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 2000);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 3000);
        return 1;
    }
    M_48A010(0x40490fdb);
    { unsigned* q = &flags_FC; *q |= g_620958[1]; }
    form_F0->SetStamp_468530(0);
    form_F0->field_1c = form_F0->field_1c == 0;
    return 1;
}

// 0x46E620 — drop the current target (+0x34C block), reset the per-unit
// state, clear the +0x130 path, run 0x48A010(a), raise mask bit 1 of +0xFC
// and restamp the formation.
MATCH_FUNC(0x46E620)
int C_vt620A64::DropTarget_46E620(int a)
{
    if (!form_F0 || !pending_F4)
        return 0;
    field_350 = -1;
    target_34C = -1;
    ((TUGPoint*)pos_354)->Zero();
    range_360 = 0;
    target_radius_364 = 0;
    M_472970(-1);
    FillInf_472A70();
    HaltMembers_470D00();
    path_130.Clear_469AB0();
    M_48A010(a);
    { unsigned* p = &flags_FC; *p |= g_620958[1]; }
    form_F0->SetStamp_468530(0);
    return 1;
}

// 0x46E6D0 — take a new order: drop the target, reset the per-unit state,
// lay out via 0x46DEF0, then aim at the target (its position, range + 2
// and its master's footprint radius) or at the point (x, z) with range.
// +0x34C target block (S46A650 layout).
struct TUGTarget {
    int target_00;
    int field_04;
    Vector3 pos_08;
    float range_14;
    float field_18;
    void Reset()
    {
        field_04 = -1;
        target_00 = -1;
        pos_08.x = 0;
        pos_08.y = 0;
        pos_08.z = 0;
        range_14 = 0;
        field_18 = 0;
    }
};
struct TUGMasterSize {
    char pad_00[0x34];
    float size_34;                // +0x34
    float size_38;                // +0x38
};
MATCH_FUNC(0x46E6D0)
int C_vt620A64::Order_46E6D0(int order, C_vt61CE24* target, float x, float z, float range)
{
    field_350 = -1;
    target_34C = -1;
    ((TUGPoint*)pos_354)->Zero();
    range_360 = 0;
    target_radius_364 = 0;
    M_472970(-1);
    FillInf_472A70();
    if (!M_46DEF0(target, x, z, range, 0))
        return 0;
    if (!target) {
        ((TUGTarget*)&target_34C)->Reset();
        pos_354[0] = x;
        pos_354[2] = z;
        range_360 = range;
    } else {
        TUGTarget* o = (TUGTarget*)&target_34C;
        o->target_00 = target->id_04;
        o->field_04 = 1;
        o->pos_08 = target->CopyE4_407CB0();
        o->range_14 = range + 2.0f;
        TUGMasterSize* m = (TUGMasterSize*)target->master_08;
        float b = m->size_38;
        float a = m->size_34;
        target_radius_364 = (float)sqrt(a * a + b * b);
    }
    order_33C = order;
    return 1;
}

// 0x46E810 — the group counts as idle for `mode`.
MATCH_FUNC(0x46E810)
int C_vt620A64::IsIdle_46E810(int mode)
{
    if ((flags_FC & g_62096c) > 0)
        return 1;
    if (order_33C == 1 && M_46E890() == 1)
        return 1;
    if (Done_488680() == 1 || M_4886C0() == 1)
        return 0;
    int o = order_33C;
    if (o != -1) {
        if (mode == 0)
            return 0;
        if (mode == 1 && o != 9)
            return 0;
    }
    return 1;
}

struct TUG4887C0 {
    char pad_00[0x20];
    unsigned flags_20;            // +0x20
};
MATCH_FUNC(0x46E890)
int C_vt620A64::M_46E890()
{
    TUG4887C0* p = CurPath_4887C0();
    if (p && (g_620958[0] & p->flags_20) > 0)
        return 1;
    return 0;
}

#include <stddef.h>
// local view kept: the node's inline ctor (with a zeroing position member
// ctor) must be a real C++ ctor so VC6 keeps its duplicate stores.
struct TUGPos_46FC10 {
    int a, b, c;
    TUGPos_46FC10() { a = 0; b = 0; c = 0; }
    void Zero() { a = 0; b = 0; c = 0; }
};
struct TUGNodeNew_46FC10 {
    int type_00;
    int field_04;
    int arg_08;
    TUGPos_46FC10 pos_0c;
    unsigned time_18;
    TUGNode* next_1c;
    TUGNode* prev_20;
    TUGNodeNew_46FC10()
    {
        type_00 = field_04 = -1;
        arg_08 = 0;
        pos_0c.Zero();
        time_18 = 0;
        next_1c = (TUGNode*)this;
        prev_20 = (TUGNode*)this;
    }
    static void* operator new(size_t size) { return sub_5F8F60((int)size); }
};

// 0x46ECF0 — vtable slot +0xA4: load the group from a save file. Versioned by
// the data-file version g_6611fc; files older than 9.73 go through 0x46F530.
#include "ui/C_cluster_489C60.hpp"
#include "host/matched_pe_aliases.hpp"
extern float g_6611fc;
extern int g_669554;
void __cdecl sub_4BE980(int fd, char* buf, int n);
// 0x46E8B0 — vtable slot +0xA0: save the group (the 0x46ECF0 layout at the
// newest version). The responder list is guarded by the +0xE8 count, as in
// the original.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x46E8B0)
void C_vt620A64::Save_46E8B0(int fd)
{
    ((C_cluster_489C60*)this)->Save_48A110(fd);
    sub_4BEBD0(fd, &id_C4, 4);
    sub_4BEBD0(fd, &player_C8, 4);
    sub_4BEBD0(fd, &stance_CC, 4);
    sub_4BEBD0(fd, &count_D0, 4);
    for (int i = 0; i < count_D0; i++) {
        sub_4BEBD0(fd, &ids_D8[i], 4);
        sub_4BEBD0(fd, &recs_DC[i].id_00, 4);
        sub_4BEBD0(fd, &recs_DC[i].field_04, 4);
        sub_4BEBD0(fd, &recs_DC[i].field_08, 4);
        sub_4BEBD0(fd, &recs_DC[i].a_0c, 12);
        sub_4BEBD0(fd, &recs_DC[i].b_18.x, 4);
        sub_4BEBD0(fd, &recs_DC[i].b_18.y, 4);
        sub_4BEBD0(fd, &recs_DC[i].b_18.z, 4);
        sub_4BEBD0(fd, &recs_DC[i].c_24, 12);
        sub_4BEBD0(fd, &vals_3A0[i], 4);
    }
    int flag;
    if (!form_EC) {
        flag = 0;
        sub_4BEBD0(fd, &flag, 4);
    } else {
        flag = 1;
        sub_4BEBD0(fd, &flag, 4);
        form_EC->Save_467F70(fd);
    }
    if (!form_F0) {
        flag = 0;
        sub_4BEBD0(fd, &flag, 4);
    } else {
        flag = 1;
        sub_4BEBD0(fd, &flag, 4);
        form_F0->Save_467F70(fd);
    }
    sub_4BEBD0(fd, &pending_F4, 4);
    sub_4BEBD0(fd, &active_stance_F8, 4);
    int tmp = flags_FC;
    sub_4BEBD0(fd, &tmp, 4);
    sub_4BEBD0(fd, &goal_100, 12);
    sub_4BEBD0(fd, &field_10C, 4);
    sub_4BEBD0(fd, &field_110, 4);
    sub_4BEBD0(fd, &field_114, 4);
    sub_4BEBD0(fd, &field_118, 4);
    sub_4BEBD0(fd, &attack_range_11C, 4);
    sub_4BEBD0(fd, &field_120, 4);
    sub_4BEBD0(fd, &field_124, 4);
    sub_4BEBD0(fd, &field_128, 4);
    path_130.Save_469AF0(fd);
    ranks_174.Save_46A590(fd);
    sub_4BEBD0(fd, &count_334, 4);
    for (int j = 0; j < count_334; j++)
        sub_4BEBD0(fd, &arr_330[j], 12);
    sub_4BEBD0(fd, &order_33C, 4);
    ((S46A650*)&target_34C)->Save_46A650(fd);
    ((S408650Nop*)saved_340)->M_408650(fd);
    sub_4BEBD0(fd, &field_368, 4);
    sub_4BEBD0(fd, &timer_36C, 4);
    sub_4BEBD0(fd, &event_count_394, 4);
    for (TUGNode* n = events_370.next_1c; n != &events_370; n = n->next_1c) {
        sub_4BEBD0(fd, &n->type_00, 4);
        sub_4BEBD0(fd, &n->field_04, 4);
        sub_4BEBD0(fd, &n->arg_08, 4);
        sub_4BEBD0(fd, &n->pos_0c, 12);
        sub_4BEBD0(fd, &n->time_18, 4);
    }
    sub_4BEBD0(fd, &serial_E0, 4);
    sub_4BEBD0(fd, &field_39C, 4);
    sub_4BEBD0(fd, &count_E4, 4);
    if (count_E4 > 0)
        sub_4BEBD0(fd, ids_E4, count_E4 * 4);
    sub_4BEBD0(fd, &field_12C, 4);
    sub_4BEBD0(fd, &responder_count_3A4, 4);
    if (count_E4 > 0)
        sub_4BEBD0(fd, responders_3A8, responder_count_3A4 * 4);
}

MATCH_FUNC(0x46ECF0)
void C_vt620A64::Load_46ECF0(int fd)
{
    if (g_6611fc >= 9.8f)
        ((C_cluster_489C60*)this)->Load_48A260(fd);
    if (g_6611fc < 9.73f) {
        Load_46F530(fd);
        return;
    }
    sub_4BE980(fd, (char*)&id_C4, 4);
    sub_4BE980(fd, (char*)&player_C8, 4);
    if (g_6611fc >= 10.14f)
        sub_4BE980(fd, (char*)&stance_CC, 4);
    else
        stance_CC = -1;
    sub_4BE980(fd, (char*)&count_D0, 4);
    if (count_D0 > 0) {
        if (!Grow_472470(count_D0))
            return;
        for (int i = 0; i < count_D0; i++) {
            sub_4BE980(fd, (char*)&ids_D8[i], 4);
            if (g_6611fc >= 10.11f) {
                sub_4BE980(fd, (char*)&recs_DC[i].id_00, 4);
                sub_4BE980(fd, (char*)&recs_DC[i].field_04, 4);
                sub_4BE980(fd, (char*)&recs_DC[i].field_08, 4);
                if (g_6611fc >= 10.59f)
                    sub_4BE980(fd, (char*)&recs_DC[i].a_0c, 12);
                else
                    recs_DC[i].a_0c.Zero();
                if (g_6611fc >= 10.6f)
                    sub_4BE980(fd, (char*)&recs_DC[i].b_18.x, 4);
                else
                    recs_DC[i].b_18.x = 0;
                if (g_6611fc >= 11.06f)
                    sub_4BE980(fd, (char*)&recs_DC[i].b_18.y, 4);
                else
                    recs_DC[i].b_18.y = 0;
                if (g_6611fc >= 11.26f)
                    sub_4BE980(fd, (char*)&recs_DC[i].b_18.z, 4);
                else
                    recs_DC[i].b_18.z = 0;
                if (g_6611fc >= 11.27f)
                    sub_4BE980(fd, (char*)&recs_DC[i].c_24, 12);
                else
                    recs_DC[i].c_24.Zero();
                if (g_6611fc >= 11.37f)
                    sub_4BE980(fd, (char*)&vals_3A0[i], 4);
                else
                    vals_3A0[i] = 3.4028235e38f;
            }
        }
    }
    int flag;
    sub_4BE980(fd, (char*)&flag, 4);
    if (flag == 1) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_EC = mem ? mem->Init_465B10() : 0;
        if (!form_EC)
            return;
        form_EC->Load_468110(fd);
    }
    sub_4BE980(fd, (char*)&flag, 4);
    if (flag == 1) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_F0 = mem ? mem->Init_465B10() : 0;
        if (!form_F0)
            return;
        form_F0->Load_468110(fd);
    }
    if (g_6611fc >= 10.16f)
        sub_4BE980(fd, (char*)&pending_F4, 4);
    else
        pending_F4 = 0;
    if (g_6611fc >= 10.17f)
        sub_4BE980(fd, (char*)&active_stance_F8, 4);
    else
        active_stance_F8 = 2;
    if (g_6611fc >= 9.79f && g_6611fc <= 10.12f)
        sub_4BE980(fd, (char*)&flag, 4);
    int tmp;
    sub_4BE980(fd, (char*)&tmp, 4);
    flags_FC = tmp;
    sub_4BE980(fd, (char*)&goal_100, 12);
    sub_4BE980(fd, (char*)&field_10C, 4);
    sub_4BE980(fd, (char*)&field_110, 4);
    sub_4BE980(fd, (char*)&field_114, 4);
    sub_4BE980(fd, (char*)&field_118, 4);
    sub_4BE980(fd, (char*)&attack_range_11C, 4);
    if (g_6611fc >= 10.18f)
        sub_4BE980(fd, (char*)&field_120, 4);
    else
        field_120 = 0;
    if (g_6611fc >= 10.71f) {
        sub_4BE980(fd, (char*)&field_124, 4);
        sub_4BE980(fd, (char*)&field_128, 4);
    } else {
        field_124 = 0;
        field_128 = 0;
    }
    path_130.Load_469B70(fd);
    ranks_174.Load_46A5D0(fd);
    sub_4BE980(fd, (char*)&count_334, 4);
    if (count_334 > 0) {
        if (!Grow_472700(count_334))
            return;
        for (int j = 0; j < count_334; j++)
            sub_4BE980(fd, (char*)&arr_330[j], 12);
    }
    sub_4BE980(fd, (char*)&order_33C, 4);
    if (g_6611fc <= 9.93f)
        sub_4BE980(fd, (char*)&tmp, 4);
    else
        ((S46A650*)&target_34C)->Load_46A6A0(fd);
    ((S408650Nop*)saved_340)->M_408650(fd);
    if (g_6611fc >= 10.18f)
        sub_4BE980(fd, (char*)&field_368, 4);
    else
        field_368 = 0;
    if (g_6611fc >= 10.12f) {
        sub_4BE980(fd, (char*)&timer_36C, 4);
        sub_4BE980(fd, (char*)&event_count_394, 4);
        for (int k = 0; k < event_count_394; k++) {
            TUGNode* n = (TUGNode*)new TUGNodeNew_46FC10;
            if (n) {
                sub_4BE980(fd, (char*)&n->type_00, 4);
                sub_4BE980(fd, (char*)&n->field_04, 4);
                sub_4BE980(fd, (char*)&n->arg_08, 4);
                sub_4BE980(fd, (char*)&n->pos_0c, 12);
                sub_4BE980(fd, (char*)&n->time_18, 4);
                n->next_1c = &events_370;
                n->prev_20 = events_370.prev_20;
                events_370.prev_20->next_1c = n;
                events_370.prev_20 = n;
            }
        }
    } else {
        RandTimer_472820();
        event_count_394 = 0;
    }
    if (g_6611fc >= 10.68f) {
        sub_4BE980(fd, (char*)&serial_E0, 4);
        if (g_669554 < serial_E0)
            g_669554 = serial_E0 + 1;
    } else
        serial_E0 = -1;
    if (g_6611fc >= 10.74f)
        sub_4BE980(fd, (char*)&field_39C, 4);
    else
        field_39C = 0;
    if (g_6611fc >= 10.75f) {
        sub_4BE980(fd, (char*)&count_E4, 4);
        if (count_E4 > 0) {
            ids_E4 = (int*)sub_5F8F60(count_E4 * 4);
            if (!ids_E4)
                count_E4 = 0;
            else
                sub_4BE980(fd, (char*)ids_E4, count_E4 * 4);
        }
    } else
        count_E4 = 0;
    if (g_6611fc >= 10.76f)
        sub_4BE980(fd, (char*)&field_12C, 4);
    else
        field_12C = 0;
    if (g_6611fc >= 11.3f) {
        sub_4BE980(fd, (char*)&responder_count_3A4, 4);
        if (responder_count_3A4 > 0)
            sub_4BE980(fd, (char*)responders_3A8, responder_count_3A4 * 4);
    } else
        responder_count_3A4 = 0;
}

// 0x46F530 — load a pre-9.73 group save: id, path flags (9.69+), two skipped
// per-unit record lists, the state bits, goal and the +0x10C..+0x118 fields,
// (9.68+) the attack range and two dropped words, then the formation path.
MATCH_FUNC(0x46F530)
void C_vt620A64::Load_46F530(int fd)
{
    int n1;
    int n2;
    int f;
    TUGVec v;
    int tmp;
    int i;
    sub_4BE980(fd, (char*)&id_C4, 4);
    if (g_6611fc >= 9.69f)
        sub_4BE980(fd, (char*)&player_C8, 4);
    else
        player_C8 = -1;
    sub_4BE980(fd, (char*)&tmp, 4);
    sub_4BE980(fd, (char*)&n1, 4);
    sub_4BE980(fd, (char*)&n2, 4);
    for (i = 0; i < n1; i++) {
        sub_4BE980(fd, (char*)&tmp, 4);
        sub_4BE980(fd, (char*)&v, 12);
        sub_4BE980(fd, (char*)&tmp, 4);
        sub_4BE980(fd, (char*)&f, 4);
        sub_4BE980(fd, (char*)&tmp, 4);
        if (g_6611fc >= 9.7f)
            sub_4BE980(fd, (char*)&tmp, 4);
    }
    for (i = 0; i < n2; i++) {
        sub_4BE980(fd, (char*)&tmp, 4);
        sub_4BE980(fd, (char*)&v, 12);
        sub_4BE980(fd, (char*)&tmp, 4);
        sub_4BE980(fd, (char*)&f, 4);
        sub_4BE980(fd, (char*)&tmp, 4);
        if (g_6611fc >= 9.7f)
            sub_4BE980(fd, (char*)&tmp, 4);
    }
    sub_4BE980(fd, (char*)&tmp, 4);
    flags_FC = tmp;
    sub_4BE980(fd, (char*)&goal_100, 12);
    sub_4BE980(fd, (char*)&field_10C, 4);
    sub_4BE980(fd, (char*)&field_110, 4);
    sub_4BE980(fd, (char*)&field_114, 4);
    sub_4BE980(fd, (char*)&field_118, 4);
    if (g_6611fc >= 9.68f) {
        sub_4BE980(fd, (char*)&attack_range_11C, 4);
        sub_4BE980(fd, (char*)&tmp, 4);
        sub_4BE980(fd, (char*)&tmp, 4);
    }
    path_130.Load_469B70(fd);
}

MATCH_FUNC(0x46F770)
int C_vt620A64::IsResponder_46F770(int id)
{
    for (int i = 0; i < responder_count_3A4; i++) {
        if (responders_3A8[i] == id)
            return 1;
    }
    return 0;
}

// 0x46F7B0 — pick up to count/4 (1..4) members to answer target into the
// +0x3A8 list: up to three of master 0x2E and three of the 0x149/0x14A/0x11A/
// 0x22C classes by target type, else the first rank groups (0x46A500).
struct TUGMasterIds {
    char pad_00[0x10];
    short cls_10;                 // +0x10
    char pad_12[0x16 - 0x12];
    short type_16;                // +0x16
};
MATCH_FUNC(0x46F7B0)
void C_vt620A64::PickResponders_46F7B0(C_vt61CE24* target)
{
    responder_count_3A4 = 0;
    if (!target)
        return;
    int max = count_D0 / 4;
    if (count_D0 > 4)
        max = 4;
    else if (max <= 0)
        max = 1;
    int na = 0;
    int nb = 0;
    int a[4];
    int b[4];
    int i;
    for (i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        if (na < 3 && ((TUGMasterIds*)u->master_08)->type_16 == 0x2e)
            a[na++] = u->id_04;
        if (nb < 3) {
            short c = ((TUGMasterIds*)u->master_08)->cls_10;
            if (c == 0x149 || c == 0x14a || c == 0x11a || c == 0x22c)
                b[nb++] = u->id_04;
        }
    }
    short t = ((TUGMasterIds*)target->master_08)->type_16;
    if (t == 0x18 || t == 0x39 || t == 0xc || t == 0x23 || t == 0x2f) {
        for (i = 0; i < nb; i++) {
            if (responder_count_3A4 >= max)
                break;
            responders_3A8[responder_count_3A4] = b[i];
            responder_count_3A4++;
        }
        for (i = 0; i < na; i++) {
            if (responder_count_3A4 >= max)
                break;
            responders_3A8[responder_count_3A4] = a[i];
            responder_count_3A4++;
        }
        return;
    }
    short c = ((TUGMasterIds*)target->master_08)->cls_10;
    if (c == 7 || c == 6) {
        for (i = 0; i < na; i++) {
            if (responder_count_3A4 >= max)
                break;
            responders_3A8[responder_count_3A4] = a[i];
            responder_count_3A4++;
        }
        return;
    }
    if (t == 4 || t == 0x12 || t == 0x2b || t == 0xd || t == 0x36 || t == 0x33 || t == 0x3b) {
        for (int r = 0; r < 4; r++) {
            if (responder_count_3A4 >= max)
                return;
            C_cluster_469D80* g = ranks_174.Find_46A500(r);
            if (g && g->count_C > 0) {
                for (int j = 0; j < g->count_C; j++) {
                    if (responder_count_3A4 >= max)
                        break;
                    responders_3A8[responder_count_3A4] = g->ids_14[j];
                    responder_count_3A4++;
                }
            }
        }
    }
}

// Unit slot +0x1BC (C_vt61CE24::Path_48D820) with its range passed as float.
// local view kept: the owner declares that slot with int parameters.
class TUGPathVt {
public:
#define TUG_S(n) virtual void s##n();
#define TUG_S8(n) TUG_S(n##0) TUG_S(n##1) TUG_S(n##2) TUG_S(n##3) TUG_S(n##4) TUG_S(n##5) \
    TUG_S(n##6) TUG_S(n##7)
    TUG_S8(0) TUG_S8(1) TUG_S8(2) TUG_S8(3) TUG_S8(4) TUG_S8(5) TUG_S8(6) TUG_S8(7) TUG_S8(8)
    TUG_S8(9) TUG_S8(a) TUG_S8(b) TUG_S8(c)
    TUG_S(d0) TUG_S(d1) TUG_S(d2) TUG_S(d3) TUG_S(d4) TUG_S(d5) TUG_S(d6)
#undef TUG_S8
#undef TUG_S
    virtual int Path_1BC(int id, float range, int a3, int a4, int a5, int a6);   // +0x1BC
};

// 0x46FA60 — a whole world group (+0xF4) that may act (0x46E810(0)) sends
// every member that can join (0x46C4B0) and is in range (0x46C770) at the
// target: path (+0x1BC) at its own range, then stop (+0x290) and attack (+0xA0).
// WIP: register swap only (original: target in ebx, index in ebp spilled to the `busy`
// home); tried nested ifs, the param as index, permute.
WIP_FUNC(0x46FA60)
void C_vt620A64::Attack_46FA60(int a1, int busy, int targetId, int a4, int a5)
{
    if (!pending_F4 || busy || !IsIdle_46E810(0))
        return;
    C_vt61CE24* t = World()->GetObject_5EA420(targetId);
    if (!t)
        return;
    for (int i = 0; i < count_D0; i++) {
        if (!CanJoin_46C4B0(ids_D8[i]))
            continue;
        if (!InRange_46C770(ids_D8[i], t->id_04))
            continue;
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        if (((TUGPathVt*)u)->Path_1BC(t->id_04, u->F_474800(), 0, -1, -1, 0)) {
            u->Stop_48F830();
            u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
        }
    }
}

// 0x46FB80 — fire every +0x370 node whose time has come (0x2712 re-lays
// the formation via 0x46E620) and free it.
MATCH_FUNC(0x46FB80)
void C_vt620A64::FireEvents_46FB80()
{
    if (event_count_394 <= 0)
        return;
    unsigned now = World()->world_time_10;
    TUGNode* n = events_370.next_1c;
    while (n != &events_370) {
        if (n->time_18 > now) {
            n = n->next_1c;
            continue;
        }
        TUGNode* next = n->next_1c;
        if (n->type_00 == 0x2712)
            DropTarget_46E620(n->arg_08);
        event_count_394--;
        n->next_1c->prev_20 = n->prev_20;
        n->prev_20->next_1c = n->next_1c;
        sub_5F90B0(n);
        n = next;
    }
}

// 0x46FC10 — queue a timed event: allocate a 0x24-byte node (inline ctor:
// zero position, -1 type/arg, self-linked), fill it and append it before the
// +0x370 sentinel; 0 when out of memory.
// The ctor re-zeroes the position through an inline Zero() (TUGPos_46FC10,
// defined above 0x46ECF0), which pins the -1 stores right after the member ctor.
MATCH_FUNC(0x46FC10)
int C_vt620A64::AddEvent_46FC10(int type, int a2, int a3, Three46* pos, unsigned time)
{
    TUGNode* n = (TUGNode*)new TUGNodeNew_46FC10;
    if (n == 0)
        return 0;
    n->type_00 = type;
    n->field_04 = a2;
    n->arg_08 = a3;
    n->pos_0c = *pos;
    n->time_18 = time;
    n->next_1c = &events_370;
    n->prev_20 = events_370.prev_20;
    events_370.prev_20->next_1c = n;
    events_370.prev_20 = n;
    event_count_394++;
    return 1;
}

// 0x46FCC0 — order ids by repeatedly taking the one nearest (x/z plane) to
// the group position +0x04: the work copy is 0x66CB48 (-1 = taken), the
// result 0x66D9CC with its count in 0x66D9C8.
extern int g_66cb48[];
extern int g_66d9c8;
extern int g_66d9cc[];
#pragma intrinsic(memcpy)
MATCH_FUNC(0x46FCC0)
void C_vt620A64::SortNear_46FCC0(int* ids, int n)
{
    memcpy(g_66cb48, ids, n * 4);
    for (g_66d9c8 = 0; g_66d9c8 < n; g_66d9c8++) {
        int bestIdx = -1;
        int bestId = -1;
        float best = 3.4028235e38f;
        for (int j = 0; j < n; j++) {
            if (g_66cb48[j] == -1)
                continue;
            C_vt61CE24* u = World()->GetObject_5EA420(g_66cb48[j]);
            if (!u)
                continue;
            Vector3 d;
            d = u->CopyE4_407CB0() - *(Vector3*)pos_04;
            d.y = 0.0f;
            if (d.Magnitude() < best) {
                bestIdx = j;
                bestId = g_66cb48[j];
                best = d.Magnitude();
            }
        }
        g_66cb48[bestIdx] = -1;
        g_66d9cc[g_66d9c8] = bestId;
    }
}
#pragma function(memcpy)

// 0x470D00 — for every live member: unit slots +0xB0 and +0x258, then reset
// its 0x30-byte record.
MATCH_FUNC(0x470D00)
void C_vt620A64::HaltMembers_470D00()
{
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            u->M_4088A0();
            u->Halt_48F170();
            recs_DC[i].Reset();
        }
    }
}

#ifndef MATCHED_NATIVE
// 0x46FDE0 — keep the current formation as the previous one (+0xEC, freeing
// the old previous) and lay out a new one from the saved list L.
MATCH_FUNC(0x46FDE0)
void C_vt620A64::SetFormation_46FDE0(TFormSaved* L)
{
    if (!L)
        return;
    C_cluster_465B10* f = form_EC;
    if (f) {
        f->Clear_465B50();
        sub_5F90B0(f);
    }
    form_EC = form_F0;
    C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
    form_F0 = mem ? mem->Init_465B10() : 0;
    if (!form_F0) {
        f = form_EC;
        if (f) {
            f->Clear_465B50();
            sub_5F90B0(f);
        }
        form_EC = 0;
        return;
    }
    form_F0->Load_466730((TFormGroup*)this, L, (int)form_EC);
}
#endif

#ifndef MATCHED_NATIVE
// 0x46FE80 — order the whole group (order, target t or point (x, z), range
// flag): record the target / point, path the nearest member (+0xB8) there
// (the unit-class pathfinder 0x483F00, else the 0x66FA50 tile search) into a
// local point list, then copy that path (minus its first point for the
// others) into a fresh world path per member, hand it over (slot +0x254) and
// re-send the member at the target (slot +0xA0).
#include "ui/C_cluster_494560.hpp"
#include "ui/C_cluster_483790.hpp"
class TPtList_4A6ED0 : public TPtList_4A6E60 {
public:
    TPtList_4A6ED0(int a) : TPtList_4A6E60(a) {}
    ~TPtList_4A6ED0();            // 0x4A6ED0
};
class TUGObj74_46FE80 {
public:
    C_cluster_483790* Find_487370(void* type);
};
class TUGFind_46FE80 {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, C_vt61CE24* u, float r,
                              int target, float* len, int a9, int a10,
                              TPtList_4A6E60* path, char a12);
};
extern TUGFind_46FE80 g_66fa50;
class TUGUnit_46FE80 {
public:
    virtual void s000();
    virtual void s001();
    virtual void s002();
    virtual void s003();
    virtual void s004();
    virtual void s005();
    virtual void s006();
    virtual void s007();
    virtual void s008();
    virtual void s009();
    virtual void s010();
    virtual void s011();
    virtual void s012();
    virtual void s013();
    virtual void s014();
    virtual void s015();
    virtual void s016();
    virtual void s017();
    virtual void s018();
    virtual void s019();
    virtual void s020();
    virtual void s021();
    virtual void s022();
    virtual void s023();
    virtual void s024();
    virtual void s025();
    virtual void s026();
    virtual void s027();
    virtual void s028();
    virtual void s029();
    virtual void s030();
    virtual void s031();
    virtual void s032();
    virtual void s033();
    virtual void s034();
    virtual void s035();
    virtual void s036();
    virtual void s037();
    virtual void s038();
    virtual void s039();
    virtual void s040();
    virtual void s041();
    virtual void s042();
    virtual void s043();
    virtual void s044();
    virtual void s045();
    virtual void s046();
    virtual void s047();
    virtual void s048();
    virtual void s049();
    virtual void s050();
    virtual void s051();
    virtual void s052();
    virtual void s053();
    virtual void s054();
    virtual void s055();
    virtual void s056();
    virtual void s057();
    virtual void s058();
    virtual void s059();
    virtual void s060();
    virtual void s061();
    virtual void s062();
    virtual void s063();
    virtual void s064();
    virtual void s065();
    virtual void s066();
    virtual void s067();
    virtual void s068();
    virtual void s069();
    virtual void s070();
    virtual void s071();
    virtual void s072();
    virtual void s073();
    virtual void s074();
    virtual void s075();
    virtual void s076();
    virtual void s077();
    virtual void s078();
    virtual void s079();
    virtual void s080();
    virtual void s081();
    virtual void s082();
    virtual void s083();
    virtual void s084();
    virtual void s085();
    virtual void s086();
    virtual void s087();
    virtual void s088();
    virtual void s089();
    virtual void s090();
    virtual void s091();
    virtual void s092();
    virtual void s093();
    virtual void s094();
    virtual void s095();
    virtual void s096();
    virtual void s097();
    virtual void s098();
    virtual void s099();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual int SetPending_254(TWorldPath* p, int target, float r, int mode);   // +0x254
};
struct TUGType_46FE80 { char pad_00[0x34]; float r_34; };
struct TUGNear_46FE80 {
    char pad_00[0x08];
    TUGType_46FE80* type_08;      // +0x08
    int owner_0c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
};
extern unsigned int g_620970;
// The +0x34C order record (S46A650 layout) with its inline reset.
struct TUGOrd46FE80 {
    int target_00;                // +0x34C
    int kind_04;                  // +0x350
    TUGPoint pos_08;              // +0x354
    float range_14;               // +0x360
    float radius_18;              // +0x364
    void Reset()
    {
        kind_04 = -1;
        target_00 = -1;
        pos_08.Zero();
        range_14 = 0;
        radius_18 = 0;
    }
};
static inline void Assign46FE80(Vector3& d, const Vector3& s) { d = s; }
static inline TUGOrd46FE80* Ord46FE80(C_vt620A64* g) { return (TUGOrd46FE80*)&g->target_34C; }
static inline TUGNear_46FE80* NB46FE80(C_vt620A64* g) { return (TUGNear_46FE80*)g->nearest_B8; }
static inline float Hyp46FE80(float a, float b) { return (float)sqrt(a * a + b * b); }
MATCH_FUNC(0x46FE80)
int C_vt620A64::M_46FE80(int order, C_vt61CE24* t, float x, float z, float flag)
{
    Ord46FE80(this)->Reset();
    M_472970(-1);
    FillInf_472A70();
    Nearest_472840();
    if (!nearest_B8) {
        flags_FC |= g_620970;
        return 0;
    }
    if (!t) {
        Ord46FE80(this)->Reset();
        Ord46FE80(this)->pos_08.x = x;
        Ord46FE80(this)->pos_08.z = z;
        Ord46FE80(this)->range_14 = flag;
        Ord46FE80(this)->radius_18 = 0;
    } else {
        target_34C = t->id_04;
        field_350 = 1;
        Assign46FE80(*(Vector3*)pos_354, t->CopyE4_407CB0());
        range_360 = flag + 2.0f;
        TUGFoot* m = (TUGFoot*)t->master_08;
        target_radius_364 = Hyp46FE80(m->r_34, m->r_38);
    }
    TPtList_4A6ED0 list(-1);
    C_vt62D238* w = World();
    C_cluster_483790* pf = ((TUGObj74_46FE80*)w->obj_74)->Find_487370(((TUGNear_46FE80*)nearest_B8)->type_08);
    if (pf)
        pf->FindPath_483F00((C_cluster_483790_Path*)&list, NB46FE80(this)->x_38, NB46FE80(this)->y_3c, x, z,
                            NB46FE80(this)->type_08->r_34 + target_radius_364, flag, NB46FE80(this)->owner_0c, 0, 0);
    else {
        TUGNear_46FE80* nb = NB46FE80(this);
        g_66fa50.Find_4A83B0((int)nb->x_38, (int)nb->y_3c, (int)x, (int)z, (C_vt61CE24*)nb, flag,
                             target_34C, 0, -1, -1, &list, 0);
    }
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        TWorldPath* p = World()->AddPath_5EACE0();
        if (!p)
            continue;
        int k = 0;
        if (u != nearest_B8)
            k = 1;
        for (; k < list.count_0c; k++)
            ((TPtList_4A6E60*)p)->Append_4A6FF0(list.GetAt_4A6EE0(k));
        if (((TPtList_4A6E60*)p)->count_0c > 1)
            ((TUGUnit_46FE80*)u)->SetPending_254(p, target_34C, flag, 2);
        else
            World()->RemovePath_5EAD90(p);
        u->M_408060(t, x, z, 1.0f);
    }
    order_33C = order;
    { unsigned int* f = &flags_FC; *f |= g_620970; }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4701F0 — steer member id (record i) to its formation slot s: settle it
// when it is on the point, drop units that can't join (0x46C4B0 == 0), path
// it there (0x4A7720 to the point, then up to 4 steps further along the
// heading, then the group position, then the 0x66FA50 tile search) and hand
// the path to the unit; with no pathing (g_66e3f4 <= 0) turn and step it
// directly (0x489DD0) and set its speed by the remaining distance.
extern int g_66d650;
extern int g_66d654[];
extern char g_66FA50;
extern float g_6209e8;   // 3.0f (a literal divisor becomes a multiply)
extern float g_6209ec;   // 5.0f (the literal compare schedules differently)
class TUGFind_4701F0 {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, C_vt61CE24* u, float r,
                              int target, float* len, int a9, int a10,
                              TWorldPath* path, char a12);
};
class TUGList_4701F0 {
public:
    char pad_00[0x08];
    int field_08;                 // +0x08
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
// The second distance test squares v.z with `fld; fld st(0); fmulp` ahead of
// x*x: Z(v)*Z(v) in parentheses (as in 0x46DEF0).
MATCH_FUNC(0x4701F0)
void C_vt620A64::M_4701F0(int id, int i, TFormSlot* s)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return;
    if (!u->AI_52BDA0())
        return;
    float dist;
    {
        Vector3 off;
        off = s->pos_1c - u->CopyE4_407CB0();
        dist = (float)sqrt(off.x * off.x + off.z * off.z);
    }
    if (dist <= 1e-7f && s->kind_2c == 3) {
        Clear_46C730(i);
        float z = s->pos_1c.z;
        float x = s->pos_1c.x;
        T61CE24AI* ai = u->AI_52BDA0();
        ai->goal_x_16c = x;
        ai->goal_z_170 = z;
        return;
    }
    if (*(int*)&recs_DC[i].b_18.y > 10) {
        Place_46C560(u->id_04, -1, 2, u->CopyE4_407CB0(), 1.0f, 0);
        u->Stop_48F830();
        flags_FC |= g_620958[9];
        return;
    }
    int r = CanJoin_46C4B0(id);
    if (r == 1) {
        if (s->kind_2c == 3)
            s->kind_2c = 0;
    } else if (r == 0) {
        if (u->M_408C20(1) == 0 && u->M_408B90() != 4 && u->M_408B90() != 5
            && u->M_408B90() != 11 && u->Moving_48F7F0() == 1)
            u->Stop_48F830();
        Clear_46C730(i);
        return;
    }
    if ((unsigned)s->stamp_28 < World()->world_time_10) {
        if (s->kind_2c == 1) {
            s->kind_2c = 2;
            u->Stop_48F830();
        }
        int faced = 0;
        if (s->kind_2c == 2) {
            if (Done_488680() == 0) {
                u->SetLocation_48CF00(s->pos_1c.x, s->pos_1c.z, s->pos_1c.y);
                u->Face_48F190((Vector3*)&dir_10, (Vector3*)pad_1c);
                faced = 1;
            }
            s->kind_2c = 3;
        }
        if (s->kind_2c == 3) {
            u->M_4921F0();
            if (faced == 1)
                u->Face_48F190((Vector3*)&dir_10, (Vector3*)pad_1c);
            Clear_46C730(i);
            return;
        }
    }
    Scan_48BAF0(u, u->CopyE4_407CB0(), s->pos_1c, g_66d654, g_66d650, 1, 1.0f);
    if (g_66e3f4 > 0) {
        TUGList_4701F0* p = (TUGList_4701F0*)CurPath_4887C0();
        if (p) {
            int n = p->count_0c;
            p->GetAt_4A6EE0(n - 1) - s->pos_1c;
            n = p->count_0c;
            p->GetAt_4A6EE0(n - 1) - u->CopyE4_407CB0();
        }
        TWorldPath* path = World()->AddPath_5EACE0();
        if (path) {
            int res = 3;
            if (u->CanStand_48D680(s->pos_1c.x, s->pos_1c.z, ids_D8, count_D0) == 1) {
                TUGMaster* m = (TUGMaster*)u->master_08;
                res = sub_4A7720(u->CopyE4_407CB0(), &s->pos_1c, m->field_34, 0, -1, ids_D8,
                                 count_D0, 0, 0, path,
                                 (int)World()->tbl_60[m->field_6e], 0, player_C8);
            }
            Vector3 d;
            d = s->pos_1c;
            if (res != 1) {
                Vector3 dir;
                dir.x = 0;
                dir.y = 0;
                dir.z = 0;
                if (Done_488680() == 0 && M_4886C0() == 0)
                    dir = s->pos_1c - u->CopyE4_407CB0();
                else
                    dir = *(Vector3*)&dir_10;
                int k = 1;
                dir.y = 0.0f;
                dir.Normalize();
                for (; k < 5; k++) {
                    if (res == 1)
                        break;
                    d = u->CopyE4_407CB0() + dir * (float)k;
                    if (u->CanStand_48D680(d.x, d.z, ids_D8, count_D0)) {
                        ((TUGList_4701F0*)path)->count_0c = 0;
                        TUGMaster* m = (TUGMaster*)u->master_08;
                        res = sub_4A7720(u->CopyE4_407CB0(), &d, m->field_34, 0, -1, ids_D8,
                                         count_D0, 0, 0, path,
                                         (int)World()->tbl_60[m->field_6e], 0, player_C8);
                    }
                }
                if (res != 1) {
                    if (res != 2) {
                        d = *(Vector3*)pos_04;
                        if (u->CanStand_48D680(d.x, d.z, ids_D8, count_D0) == 1) {
                            ((TUGList_4701F0*)path)->count_0c = 0;
                            TUGMaster* m = (TUGMaster*)u->master_08;
                            res = sub_4A7720(u->CopyE4_407CB0(), &d, m->field_34, 0, -1, ids_D8,
                                             count_D0, 0, 0, path,
                                             (int)World()->tbl_60[m->field_6e], 0, player_C8);
                        }
                    }
                    if (res != 1 && res != 2) {
                        ((TUGList_4701F0*)path)->count_0c = 0;
                        ((TUGFind_4701F0*)&g_66FA50)->Find_4A83B0(
                            (int)u->CopyE4_407CB0().x, (int)u->CopyE4_407CB0().z,
                            (int)s->pos_1c.x, (int)s->pos_1c.z, u, 0, -1, 0, -1, -1, path, 0);
                        if (((TUGList_4701F0*)path)->count_0c > 2) {
                            d = ((TUGList_4701F0*)path)->GetAt_4A6EE0(
                                ((TUGList_4701F0*)path)->count_0c - 1);
                            res = 2;
                        }
                    }
                }
            }
            if (res == 1 || res == 2) {
                if (Done_488680() == 0 && M_4886C0() == 0) {
                    Vector3 v;
                    int n = ((TUGList_4701F0*)path)->count_0c;
                    v = s->pos_1c - ((TUGList_4701F0*)path)->GetAt_4A6EE0(n - 1);
                    v.y = 0.0f;
                    if ((float)sqrt(v.x * v.x + v.y * v.y + (Z46DEF0(v) * Z46DEF0(v))) > dist) {
                        u->Stop_48F830();
                        u->M_4921F0();
                        Clear_46C730(i);
                        return;
                    }
                }
                if (u->SetPath_48EEB0(path, -1, 0, 0) == 1) {
                    Place_46C560(u->id_04, ((TUGList_4701F0*)path)->field_08, 0, d, 3.0f, 3.0f);
                    goto done;
                }
            }
        }
        World()->RemovePath_5EAD90(path);
    done:
        s->kind_2c = 0;
        u->Stop_48F830();
        Count_46C750(i);
        return;
    }
    Vector3 to;
    to.x = 0;
    to.y = 0;
    to.z = 0;
    u->Dir_4919E0(&u->CopyE4_407CB0(), &s->pos_1c, &to);
    int clamped = 0;
    float ang = u->TurnAngle_491AA0(&u->CopyF0_407D00(), &to, World()->DeltaSec_5EB2F0(), &clamped);
    u->Rotate_48F6A0(ang);
    Vector3 step;
    step = u->Project_492040(&to, World()->DeltaSec_5EB2F0());
    s->kind_2c = ((C_cluster_489C60*)this)->Side_489DD0(&s->pos_1c, &u->CopyE4_407CB0(), &step, (int)this);
    if (s->kind_2c == 2) {
        u->Stop_48F830();
        u->M_4921F0();
    } else if (dist <= *(float*)&((TUGMaster*)u->master_08)->field_34) {
        u->SetPathZ_48F490(path_z_B0);
        u->UseC8_4921D0();
    } else {
        flags_FC |= g_620958[9];
        if (dist < g_6209ec) {
            float sp;
            if (dist < 3.0f) {
                float t = (float)u->Get_48E2D0() * 1.2f - (float)u->Get_48E2D0();
                sp = (float)u->Get_48E2D0() + t * dist / g_6209e8;
            } else
                sp = (float)u->Get_48E2D0() * 1.2f;
            u->SetPathZ_48F490(sp);
            if (u->UseCC_4921B0() == 0)
                u->UseC8_4921D0();
        } else {
            u->SetPathZ_48F490(u->Get_48E2D0());
            u->UseC8_4921D0();
            flags_FC |= g_620958[9];
        }
    }
    float z = s->pos_1c.z;
    float x = s->pos_1c.x;
    T61CE24AI* ai = u->AI_52BDA0();
    ai->goal_x_16c = x;
    ai->goal_z_170 = z;
}
#endif

// 0x470DA0 — idle/finish check: done when slot +0x94(1) reports done with
// no +0xF4 pending order, or slot +0x78 reports done. Otherwise, unless +0xB4
// is set or 0x4886C0 is busy, drop the order: re-lay the formation (0x472170
// mode 1) when +0xF4 is clear, else reset the target block. The flag updates
// go through a pointer, which keeps the original's reload/store order.
MATCH_FUNC(0x470DA0)
int C_vt620A64::CheckDone_470DA0(int* done)
{
    if (Check_94(1) == 1 && pending_F4 == 0) {
        *done = 1;
        return 0;
    }
    if (Done_488680() == 1) {
        *done = 1;
        return 0;
    }
    if (field_B4 == 0 && M_4886C0() == 0) {
        order_33C = -1;
        unsigned* pf = &flags_FC;
        *pf &= ~g_620960;
        if (pending_F4 == 0) {
            unsigned* pg = &flags_FC;
            *pg |= g_62096c;
            MoveToSlots_472170(form_F0, 1, -1, ids_D8, count_D0);
            return 1;
        }
        field_350 = -1;
        target_34C = -1;
        pos_354[0] = 0.0f;
        pos_354[1] = 0.0f;
        pos_354[2] = 0.0f;
        range_360 = 0.0f;
        target_radius_364 = 0;
    }
    return 0;
}

struct TUGA8 { char pad_00[0x10]; int field_10; };
class TUGPlanner {
public:
    void M_43FAC0(C_vt620A64* g, int* ids, int n, C_vt61CE24* t, TFormSaved* out, int a6, float r);
};
struct TUGEffect { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
class TUGMaster2 { public: char pad_00[0x6d]; char byte_6d; };
class TUnitFC {
public:
    virtual void q00();
    virtual void q01();
    virtual void q02();
    virtual void q03();
    virtual void q04();
    virtual void q05();
    virtual void q06();
    virtual void q07();
    virtual void q08();
    virtual void q09();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual char M_fc(int a);
};
extern float g_6209d8;
extern unsigned int g_620964;
extern unsigned int g_620968;
extern int g_66d4c0[];

// 0x470EA0 — per-tick group step (slot +0xA8 caller 0x46B270): pick the
// target (+0x350 == 1: object +0x34C, else the first unit of effect +0x34C);
// without one, reset and walk to the +0x354 point (0x46DEF0). Per rank 0..3
// (0x46A500) with a positive +0x1C range that passes 0x469E10, order the rank
// at the target (0x471E30 when range >= 7, else plan through the world +0x1E4
// planner 0x43FAC0 and 0x471E30/0x471F60). Then follow-up checks on +0xFC.
// Real size 1064 (catalog 916; tails 0x471234/0x47128F are fragments).
// WIP: logic reconstructed; far off (~400 lines): orig keeps 1 in ebp and t
// in esi, reloads rank->f1c per use (ours caches it with fst), different
// branch layout. Needs a top-down pass.
#pragma intrinsic(memcpy)
WIP_FUNC(0x470EA0)
int C_vt620A64::Step_470EA0(int* done)
{
    if (pending_F4 == 1)
        return 0;
    C_vt61CE24* lead = World()->GetObject_5EA420(ids_D8[0]);
    if (lead == 0)
        return 0;
    C_vt61CE24* t;
    if (field_350 == 1)
        t = World()->GetObject_5EA420(target_34C);
    else {
        TUGEffect* e = (TUGEffect*)World()->FindEffect_5EB0F0(target_34C);
        if (e == 0 || e->count_d0 <= 0)
            goto none;
        t = World()->GetObject_5EA420(e->ids_d8[0]);
    }
    if (t == 0) {
    none:
        float r = range_360;
        Vector3 p = *(Vector3*)pos_354;
        Reset_471BE0();
        M_46DEF0(0, p.x, p.z, r, 0);
        *done = 1;
        return 0;
    }
    TUGPlanner* planner = *(TUGPlanner**)((char*)World() + 0x1e4);
    for (int k = 0; k < 4; k++) {
        C_cluster_469D80* rk = ranks_174.Find_46A500(k);
        if (rk == 0 || rk->count_C <= 0 || !(rk->radius_1c > 0.0f))
            continue;
        if (rk->InRange_469E10(t, rk->radius_1c, g_6209d8) == 0)
            continue;
        int n = rk->count_C;
        memcpy(g_66d4c0, rk->ids_14, n * 4);
        if (rk->radius_1c >= 7.0f)
            Order_471E30(g_66d4c0, n, t->id_04, 1);
        else {
            TFormSaved* sv = (TFormSaved*)saved_340;
            planner->M_43FAC0(this, g_66d4c0, n, t, sv, orders_A8->field_10, rk->radius_1c);
            if (sv->count_00 <= 0)
                Order_471E30(g_66d4c0, n, t->id_04, 1);
            else
                Order_471F60(sv, g_66d4c0, n);
        }
    }
    if (field_350 == 1) {
        Vector3 d = t->CopyE4_407CB0() - *(Vector3*)pos_354;
        if ((float)sqrt(d.z * d.z + d.x * d.x) > 1.0f) {
            char c = ((TUnitFC*)t)->M_fc(lead->owner_int_0c);
            if (c != 0xf && !(c == (char)0x80 && ((TUGMaster2*)t->master_08)->byte_6d != 0)) {
                M_46DEF0(0, pos_354[0], pos_354[2], 0, 0);
                return 0;
            }
            M_46E2D0(t, t->CopyE4_407CB0().x, t->CopyE4_407CB0().z);
            return 0;
        }
    }
    if (Done_488680() == 1)
        *done = 1;
    else if (M_4886C0() == 0)
        flags_FC |= g_620964;
    if (((T52B460Target*)t)->Method_52B510(*(int*)&pos_04[0], *(int*)&pos_04[2], *(int*)&pos_04[1]) <= range_360) {
        slot_32();
        flags_FC |= g_620964;
    }
    if ((flags_FC & g_620964) == 0)
        return 0;
    if ((g_620968 & flags_FC) == 0)
        return 0;
    flags_FC &= ~g_620968;
    int n = count_D0;
    memcpy(g_66d4c0, ids_D8, n * 4);
    TFormSaved* sv = (TFormSaved*)saved_340;
    planner->M_43FAC0(this, ids_D8, count_D0, t, sv, orders_A8->field_10, range_360);
    if (sv->count_00 <= 0)
        Order_471E30(g_66d4c0, n, t->id_04, 1);
    else
        Order_471F60(sv, g_66d4c0, n);
    return 1;
}
#pragma function(memcpy)

// 0x471A90 — attack the +0x34C target: done when slot +0x78 says so and the
// target is gone or out of +0x360 range; otherwise order every unit at it
// (0x2713 = attack-move via slot +0x308, else slot +0xA0), then reset.
MATCH_FUNC(0x471A90)
int C_vt620A64::Attack_471A90(int* done)
{
    float best = 3.402823466e+38F;
    C_vt61CE24* t = World()->GetObject_5EA420(target_34C);
    if (t != 0)
        best = ((T52B460Target*)t)->Method_52B510(*(int*)&pos_04[0], *(int*)&pos_04[2], 0);
    if (Done_488680() == 1 && (t == 0 || best > range_360)) {
        *done = 1;
        return 0;
    }
    if (t != 0) {
        for (int i = 0; i < count_D0; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                u->M_4088A0();
                u->Halt_48F170();
                if (order_33C == 0x2713)
                    u->Order_408370(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40, 0, 3);
                else
                    u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
            }
        }
    }
    order_33C = -1;
    Reset_471BE0();
    unsigned* pf = &flags_FC;
    *pf &= ~g_620960;
    return pending_F4 == 0;
}

// 0x471BE0 — slot +0x80, then clear the order/target block.
MATCH_FUNC(0x471BE0)
void C_vt620A64::Reset_471BE0()
{
    slot_32();
    order_33C = -1;
    field_350 = -1;
    target_34C = -1;
    pos_354[0] = 0;
    pos_354[1] = 0;
    pos_354[2] = 0;
    range_360 = 0;
    target_radius_364 = 0;
}

// 0x471C30 — stop every unit of the +0xEC layout that the +0xF0 layout
// no longer holds (slots +0x290, +0x2D4).
MATCH_FUNC(0x471C30)
void C_vt620A64::StopDropped_471C30()
{
    if (form_EC != 0 && form_F0 != 0) {
        TFormSlot* s = form_EC->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_EC->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1) {
                    C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
                    if (u != 0) {
                        u->Stop_48F830();
                        u->M_4921F0();
                    }
                }
            }
        }
    }
}

// 0x471CB0 — path every +0xF0 layout slot's unit to its slot point
// (0x4A7720); hand good paths to the unit (+0x250) and 0x46C560.
MATCH_FUNC(0x471CB0)
void C_vt620A64::Path_471CB0()
{
    if (form_F0 != 0) {
        TFormSlot* s = form_F0->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_F0->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1)
                    continue;
                C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
                if (u == 0)
                    continue;
                TWorldPath* path = World()->AddPath_5EACE0();
                if (path == 0)
                    continue;
                Vector3* p = &s[i].pos_1c;
                TUGMaster* m = (TUGMaster*)u->master_08;
                int res = sub_4A7720(u->CopyE4_407CB0(), p, m->field_34, 0, -1, ids_D8,
                                     count_D0, 0, 0, path,
                                     (int)World()->tbl_60[m->field_6e], 0, player_C8);
                if (res != 4 && res != 3 && res != 0 && ((TUGPath*)path)->count_0c >= 2) {
                    if (u->SetPath_48EEB0(path, -1, 0, 0) == 1)
                        Place_46C560(u->id_04, ((TUGPath*)path)->field_08, 1, *p, 0, 0);
                } else
                    World()->RemovePath_5EAD90(path);
            }
        }
    }
}

// 0x471E30 — order n units at the target object; optionally drop them from
// the group (0x46BE70) and set their AI timer to 2000 ms per speed unit.
MATCH_FUNC(0x471E30)
void C_vt620A64::Order_471E30(int* ids, int n, int targetId, int remove)
{
    C_vt61CE24* t = World()->GetObject_5EA420(targetId);
    if (targetId != -1 && t != 0 && n > 0) {
        int k = n;
        do {
            C_vt61CE24* u = World()->GetObject_5EA420(*ids);
            if (*ids != -1 && u != 0 && ((T52BDA0*)u)->Get_52BDA0() != 0) {
                if (remove == 1)
                    Remove_46BE70(u->id_04);
                u->Stop_48F830();
                u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                if (IsResponder_46F770(u->id_04) == 1 && ((TUnitSpeed*)u)->Speed_118() > 1e-07f) {
                    float d = u->Dist_52B460(t);
                    int ms = (int)(d / ((TUnitSpeed*)u)->Speed_118()) * 1000;
                    ((T52BDA0*)u)->Get_52BDA0()->M_416E90(ms + ms);
                }
            }
            ids++;
        } while (--k);
    }
}

// 0x471F60 — saved-formation variant of 0x471E30: per record, path the unit
// to its point (0x4A7720) and give the path (+0x254), then order it at the
// record's target.
MATCH_FUNC(0x471F60)
void C_vt620A64::Order_471F60(TFormSaved* L, int* ids, int n)
{
    TFormRec* r = L->recs_08;
    if (r != 0 && L->count_00 > 0) {
        for (int i = 0; i < L->count_00; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(r[i].id_00);
            if (r[i].id_00 == -1 || u == 0)
                continue;
            C_vt61CE24* t = World()->GetObject_5EA420(r[i].field_04);
            if (r[i].field_04 == -1 || t == 0)
                continue;
            u->Stop_48F830();
            TWorldPath* path = World()->AddPath_5EACE0();
            if (path != 0) {
                g_66c9b8[0] = u->id_04;
                g_66c9b8[1] = t->id_04;
                TUGMaster* m = (TUGMaster*)u->master_08;
                int res = sub_4A7720(u->CopyE4_407CB0(), &r[i].pos_0c, m->field_34, 0,
                                     t->id_04, g_66c9b8, 2, 0, 0, path,
                                     (int)World()->tbl_60[m->field_6e], 0, player_C8);
                if (res != 1 && res != 2) {
                    World()->RemovePath_5EAD90(path);
                    path = 0;
                } else
                    u->SetPending_48EFC0(path, r[i].field_04, 0, 0);
            }
            Remove_46BE70(u->id_04);
            u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
            if (IsResponder_46F770(u->id_04) == 1 && ((TUnitSpeed*)u)->Speed_118() > 1e-07f) {
                float d = path != 0 ? (((TUGPath*)path)->M_4A70C0(), ((TUGPath*)path)->dist_18)
                                    : u->Dist_52B460(t);
                int ms = (int)(d / ((TUnitSpeed*)u)->Speed_118()) * 1000;
                ((T52BDA0*)u)->Get_52BDA0()->M_416E90(ms + ms);
            }
        }
    }
}

// 0x472170 — move the units of layout f to their slots (mode 1) or at the
// target (mode 9); slots of type 3 only take the mode-9 target order.
MATCH_FUNC(0x472170)
void C_vt620A64::MoveToSlots_472170(C_cluster_465B10* f, int mode, int targetId, int* ids, int n)
{
    if (f == 0)
        return;
    C_vt61CE24* t = World()->GetObject_5EA420(targetId);
    TFormSlot* s = f->slots_0c;
    if (s == 0)
        return;
    for (int i = 0; i < f->count_04; i++) {
        if (s[i].id_00 == -1)
            continue;
        C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
        if (u == 0)
            continue;
        if (s[i].kind_2c == 3) {
            if (mode == 9 && t != 0)
                u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
            continue;
        }
        TWorldPath* path = World()->AddPath_5EACE0();
        if (path == 0)
            continue;
        Vector3* p = &s[i].pos_1c;
        TUGMaster* m = (TUGMaster*)u->master_08;
        int res = sub_4A7720(u->CopyE4_407CB0(), p, m->field_34, 0, -1, ids_D8,
                             count_D0, 0, 0, path,
                             (int)World()->tbl_60[m->field_6e], 0, player_C8);
        if (res == 4 || res == 3 || res == 0 || ((TUGPath*)path)->count_0c < 2) {
            World()->RemovePath_5EAD90(path);
            path = 0;
        }
        u->Stop_48F830();
        if (path != 0) {
            if (ids != 0 && n > 0)
                ((TUGPath*)path)->M_4A7270(ids, n);
            u->SetPending_48EFC0(path, target_34C, 0, 0);
        }
        if (mode == 1)
            u->M_408060(0, s[i].pos_1c.x, s[i].pos_1c.z, s[i].pos_1c.y);
        else if (mode == 9 && t != 0)
            u->M_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
    }
}

// 0x472380 — hand every unit in range of target over to it (0x46BE70 +
// slot +0xA0). Note: a missing unit does not advance i (original behaviour).
MATCH_FUNC(0x472380)
void C_vt620A64::HandOver_472380(C_vt61CE24* target)
{
    if (target != 0) {
        int i = 0;
        while (i < count_D0) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                float d = u->Dist_52B460(target);
                if (u->F_474800() >= d) {
                    Remove_46BE70(ids_D8[i]);
                    u->M_408060(target, target->world_x_38, target->world_y_alias_3c, target->world_z_40);
                } else
                    i++;
            }
        }
    }
}

// 0x472440 — index of member id, -1 when absent.
MATCH_FUNC(0x472440)
int C_vt620A64::Index_472440(int id)
{
    for (int i = 0; i < count_D0; i++) {
        if (ids_D8[i] == id)
            return i;
    }
    return -1;
}

// 0x472470 — grow the unit arrays (+0xD8 ids, +0xDC records, +0x3A0 floats)
// to n entries. WIP: logic and the new[] ctor loop match; the two Reset loops
// differ: orig keeps -1 in edx for +4/+8 in the copy-tail loop and bases the
// record pointer at +0x14 (ours +8, -1 immediates). Tried chained/param/local
// -1, Reset(int) — no fix.
WIP_FUNC(0x472470)
int C_vt620A64::Grow_472470(int n)
{
    if (n > 0 && cap_D4 < n) {
        int* ids = (int*)sub_5F8F60(n * 4);
        if (ids != 0) {
            TUGRec* recs = new TUGRec[n];
            if (recs != 0) {
                float* vals = (float*)sub_5F8F60(n * 4);
                if (vals == 0) {
                    sub_5F90B0(ids);
                    sub_5F90B0(recs);
                    return 0;
                }
                int i;
                if (ids_D8 != 0) {
                    for (i = 0; i < count_D0; i++) {
                        ids[i] = ids_D8[i];
                        recs[i] = recs_DC[i];
                        vals[i] = vals_3A0[i];
                    }
                    for (; i < n; i++) {
                        ids[i] = -1;
                        recs[i].Reset();
                        vals[i] = 3.402823466e+38F;
                    }
                    sub_5F90B0(ids_D8);
                    sub_5F90B0(recs_DC);
                    sub_5F90B0(vals_3A0);
                } else {
                    for (i = 0; i < n; i++) {
                        ids[i] = -1;
                        recs[i].Reset();
                        vals[i] = 3.402823466e+38F;
                    }
                }
                vals_3A0 = vals;
                cap_D4 = n;
                ids_D8 = ids;
                recs_DC = recs;
                return 1;
            }
            sub_5F90B0(ids);
        }
    }
    return 0;
}

// 0x472700 — grow the +0x330 12-byte array to n entries (zeroed).
MATCH_FUNC(0x472700)
int C_vt620A64::Grow_472700(int n)
{
    if (n > 0 && cap_338 < n) {
        Three46* p = (Three46*)sub_5F8F60(n * 12);
        if (p != 0) {
            int i;
            Three46* q = p;
            int k = n;
            while (--k >= 0) {
                q->a = 0;
                q->b = 0;
                q->c = 0;
                q++;
            }
            if (arr_330 != 0) {
                for (i = 0; i < count_334; i++)
                    p[i] = arr_330[i];
                sub_5F90B0(arr_330);
            }
            arr_330 = p;
            cap_338 = n;
            return 1;
        }
    }
    return 0;
}

// 0x4727D0 — free every node of the +0x370 list and clear +0x394.
MATCH_FUNC(0x4727D0)
void C_vt620A64::ClearList_4727D0()
{
    TUGNode* n = events_370.next_1c;
    while (n != &events_370) {
        TUGNode* next = n->next_1c;
        sub_5F90B0(n);
        n = next;
    }
    event_count_394 = 0;
}

// 0x472820 — reseed the +0x36C timer to rand() % 750 (callers reset it once
// it passes 3000).
MATCH_FUNC(0x472820)
void C_vt620A64::RandTimer_472820()
{
    timer_36C = (unsigned int)rand_5FCA45() % 750;
}

// 0x472840 — +0xB8 = the live member closest to the group centre +0x04.
MATCH_FUNC(0x472840)
void C_vt620A64::Nearest_472840()
{
    float best = 3.402823466e+38F;
    nearest_B8 = 0;
    for (int i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            Vector3 d;
            d = u->CopyE4_407CB0() - *(Vector3*)pos_04;
            if (d.Magnitude() < best) {
                nearest_B8 = u;
                best = d.Magnitude();
            }
        }
    }
}

// 0x472970 — collect the members whose master type is class 13 with id
// 0x23/0x1A6/0x224 into g_66d4c0 (count g_66d4bc); unless the first one's
// rank group state (+0x174, 0x46A4B0) vetoes it, run 0x46BE70 then
// 0x46BCE0(id, a) on each.
struct T472970Master {
    char pad_00[0x10];
    short id;                     // +0x10
    char pad_12[4];
    short cls;                    // +0x16
};
struct T472970Unit {
    void* vt;
    int id;                       // +0x04
    T472970Master* master;        // +0x08
};
extern int g_66d4bc;
MATCH_FUNC(0x472970)
void C_vt620A64::M_472970(int a)
{
    int i;
    g_66d4bc = 0;
    for (i = 0; i < count_D0; i++) {
        T472970Unit* u = (T472970Unit*)World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->master->cls == 13 &&
            (u->master->id == 0x23 || u->master->id == 0x1a6 || u->master->id == 0x224))
            g_66d4c0[g_66d4bc++] = u->id;
    }
    if (g_66d4bc == 0)
        return;
    C_cluster_469D80* e = ranks_174.GroupOf_46A4B0(g_66d4c0[0]);
    if (e) {
        if (e->field_8 == 0 && a != -1)
            return;
        if (e->field_8 == 3 && a == -1)
            return;
    }
    for (i = 0; i < g_66d4bc; i++) {
        Remove_46BE70(g_66d4c0[i]);
        Add_46BCE0(g_66d4c0[i], a);
    }
}

// Views of the +0xA8 order list moved to the authoritative ui/TUGOrder.hpp.
#include "ui/TUGOrder.hpp"

// 0x4885E0 — set the two radii (+0x94/+0x98) and the derived +0x9C
// (2pi / (2pi * a / b)); 0 when either is zero.
MATCH_FUNC(0x4885E0)
int C_vt620A64::SetRadii_4885E0(float a, float b)
{
    if (a == 0.0f || b == 0.0f)
        return 0;
    field_94 = a;
    field_98 = b;
    field_9C = 6.2831855f / (a * 6.2831855f / b);
    return 1;
}

// 0x488640 — +0xA0 = v, +0xA4 = 2pi / v (FLT_MAX when v is zero).
MATCH_FUNC(0x488640)
void C_vt620A64::SetPeriod_488640(float v)
{
    period_A0 = v;
    if (v == 0.0f) {
        rate_A4 = 3.402823466e+38F;
        return;
    }
    rate_A4 = 6.2831855f / v;
}

// 0x488680 — slot +0x78: 1 while the +0x64 vector has a non-zero length.
MATCH_FUNC(0x488680)
int C_vt620A64::Done_488680()
{
    if (((Vector3*)&field_64)->Magnitude() > 0.0f)
        return 1;
    return 0;
}

MATCH_FUNC(0x4886C0)
int C_vt620A64::M_4886C0()
{
    char* p = (char*)orders_A8;
    if (!p)
        return 0;
    int v = *(int*)(p + 0x1c);
    if (v != 1 && v != 2)
        return 0;
    return 1;
}

MATCH_FUNC(0x4886F0)
void C_vt620A64::M_4886F0()
{
    Vat_28(0);
    Vat_4c(0);
}

// 0x488710 — slot +0x7C, then reset the head of the +0xA8 order list.
MATCH_FUNC(0x488710)
void C_vt620A64::ResetOrder_488710()
{
    slot_31();
    if (orders_A8)
        ((TUGOrder*)orders_A8)->Reset_4A6990();
}

// 0x488730 — drop finished orders off the front of the +0xA8 list up to the
// first kind-2 (or last) entry; a kind-2 head is re-armed (+0x18 = 1,
// +0x1C = 2, +0x2C = 10), any other head is reset (0x4A6990).
// The early-out tests read the +0xA8 field, not the local: VC6 then keeps
// the loop-entry null test and the 2 stays an immediate in the loop.
MATCH_FUNC(0x488730)
void C_vt620A64::PopOrders_488730()
{
    if (!orders_A8 || !((TUGOrder*)orders_A8)->next_04)
        return;
    TUGOrder* p = (TUGOrder*)orders_A8;
    TUGOrder* n;
    for (; p; p = n) {
        if (p->kind_0c == 2 || !p->next_04)
            break;
        n = p->next_04;
        p->next_04 = 0;
        delete p;
    }
    orders_A8 = (TUGA8*)p;
    if (!p)
        return;
    if (p->kind_0c == 2) {
        ((TUGOrder*)orders_A8)->field_18 = 1;
        ((TUGOrder*)orders_A8)->field_1c = 2;
        ((TUGOrder*)orders_A8)->field_2c = 10;
    } else {
        p->Reset_4A6990();
    }
}

// 0x4887C0 — the current order's path: +0x10, else looked up by id +0x14.
MATCH_FUNC(0x4887C0)
TUG4887C0* C_vt620A64::CurPath_4887C0()
{
    if (orders_A8) {
        TUGOrderEnt* e = ((TUGOrder*)orders_A8)->Cur_4A6A30();
        if (e) {
            if (e->path_10)
                return (TUG4887C0*)e->path_10;
            if (e->path_id_14 != -1)
                return (TUG4887C0*)World()->FindPath_5EACB0(e->path_id_14);
        }
    }
    return 0;
}

// 0x488800 — the current order's path is finished: its step reached the last
// node (path from +0x10, else looked up by id +0x14 in the world).
MATCH_FUNC(0x488800)
int C_vt620A64::PathDone_488800()
{
    if (!orders_A8)
        return 0;
    TUGOrderEnt* e = ((TUGOrder*)orders_A8)->Cur_4A6A30();
    if (!e)
        return 0;
    TWorldPath* path = e->path_10;
    if (!path) {
        path = World()->FindPath_5EACB0(e->path_id_14);
        if (!path)
            return 0;
    }
    return e->step_18 >= ((TUGPathEnt*)path)->count_0c - 1;
}

// 0x488850 — per-tick motion: 0x488930, integrate the +0x6C rate by +0x78,
// rotate by the three rates (+0x6C 0x489EF0, +0x64 0x489FB0, +0x68 0x489F50)
// scaled by the frame time, then copy the 0x30-byte +0x34 block onto +0x04.
struct TUG30 { int v[12]; };
MATCH_FUNC(0x488850)
int C_vt620A64::Tick_488850(int a, int b)
{
    M_488930(a, b);
    *(float*)&field_64.c = Integrate_489EE0(*(float*)&field_64.c, *(float*)&field_70.c,
                                            World()->DeltaSec_5EB2F0(), pos_04);
    RotA_489EF0(World()->DeltaSec_5EB2F0() * *(float*)&field_64.c);
    RotB_489FB0(World()->DeltaSec_5EB2F0() * *(float*)&field_64.a);
    RotC_489F50(World()->DeltaSec_5EB2F0() * *(float*)&field_64.b);
    *(TUG30*)pos_04 = *(TUG30*)&pos_34;
    return 1;
}

// 0x488900 — slot +0x98(0, 0); when slot +0x94(1) reports 1, +0x98(1, 0).
MATCH_FUNC(0x488900)
void C_vt620A64::M_488900()
{
    Set_98(0, 0);
    if (Check_94(1) == 1)
        Set_98(1, 0);
}
