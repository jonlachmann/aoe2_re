#include "ui/C_vt6218FC.hpp"
#include "C_vt620A64.hpp"

MATCH_FUNC(0x46A900)
RGE_Unit_Group* RGE_Unit_Group::Ref_46A900()
{
    return (RGE_Unit_Group*)((char*)this + 4);
}

// 0x46A910 — set the +0x34 and +0x04 positions.
MATCH_FUNC(0x46A910)
void RGE_Unit_Group::SetPos_46A910(Vector3 v)
{
    pos_34 = v;
    *(Vector3*)pos_04 = pos_34;
}

MATCH_FUNC(0x46A940)
RGE_Unit_Group* RGE_Unit_Group::Ref_46A940()
{
    return (RGE_Unit_Group*)((char*)this + 0x10);
}

MATCH_FUNC(0x46A950)
RGE_Unit_Group* RGE_Unit_Group::Ref_46A950()
{
    return (RGE_Unit_Group*)((char*)this + 0x1c);
}

MATCH_FUNC(0x46A960)
RGE_Unit_Group* RGE_Unit_Group::Ref_46A960()
{
    return (RGE_Unit_Group*)((char*)this + 0x28);
}

MATCH_FUNC(0x46A970)
RGE_Unit_Group* RGE_Unit_Group::Ref_46A970()
{
    return (RGE_Unit_Group*)((char*)this + 0x64);
}

MATCH_FUNC(0x46A980)
void RGE_Unit_Group::Copy_46A980(Vector3* src)
{
    field_64 = *src;
}

MATCH_FUNC(0x46A9A0)
float RGE_Unit_Group::Get_46A9A0()
{
    return this->field_64.z;
}

MATCH_FUNC(0x46A9B0)
void RGE_Unit_Group::SetInt_46A9B0(int v)
{
    *(int*)((char*)this + 0x6c) = v;
}

MATCH_FUNC(0x46A9C0)
void RGE_Unit_Group::SetInt_46A9C0(int v)
{
    *(int*)&this->path_z_B0 = v;
}

MATCH_FUNC(0x46A9D0)
float RGE_Unit_Group::Get_46A9D0()
{
    return this->field_64.y;
}

MATCH_FUNC(0x46A9E0)
void RGE_Unit_Group::SetInt_46A9E0(int v)
{
    *(int*)((char*)this + 0x68) = v;
}

MATCH_FUNC(0x46A9F0)
float RGE_Unit_Group::Get_46A9F0()
{
    return this->field_64.x;
}

MATCH_FUNC(0x46AA00)
void RGE_Unit_Group::SetInt_46AA00(int v)
{
    *(int*)((char*)this + 0x64) = v;
}

MATCH_FUNC(0x46AA10)
RGE_Unit_Group* RGE_Unit_Group::Ref_46AA10()
{
    return (RGE_Unit_Group*)((char*)this + 0x70);
}

MATCH_FUNC(0x46AA20)
void RGE_Unit_Group::Copy_46AA20(Vector3* src)
{
    field_70 = *src;
}

MATCH_FUNC(0x46AA40)
float RGE_Unit_Group::Get_46AA40()
{
    return this->field_70.z;
}

MATCH_FUNC(0x46AA50)
void RGE_Unit_Group::SetInt_46AA50(int v)
{
    *(int*)((char*)this + 0x78) = v;
}

MATCH_FUNC(0x46AA60)
float RGE_Unit_Group::Get_46AA60()
{
    return this->field_70.y;
}

MATCH_FUNC(0x46AA70)
void RGE_Unit_Group::SetInt_46AA70(int v)
{
    *(int*)((char*)this + 0x74) = v;
}

MATCH_FUNC(0x46AA80)
float RGE_Unit_Group::Get_46AA80()
{
    return this->field_70.x;
}

MATCH_FUNC(0x46AA90)
void RGE_Unit_Group::SetInt_46AA90(int v)
{
    *(int*)((char*)this + 0x70) = v;
}

MATCH_FUNC(0x46AAA0)
float RGE_Unit_Group::Get_46AAA0()
{
    return this->field_94;
}

MATCH_FUNC(0x46AAB0)
float RGE_Unit_Group::Get_46AAB0()
{
    return this->field_98;
}

MATCH_FUNC(0x46AAC0)
float RGE_Unit_Group::Get_46AAC0()
{
    return this->field_9C;
}

// 0x46AAD0 — test bit `bit` (0..31) of +0xAC via the 0x620958 mask table.
extern unsigned int g_620958[32];
MATCH_FUNC(0x46AAD0)
int RGE_Unit_Group::Check_46AAD0(int bit)
{
    if (bit >= 0 && bit < 32 && (mask_AC & g_620958[bit]) > 0)
        return 1;
    return 0;
}

// 0x46AB00 — set (on == 1) or clear bit `bit` (0..31) of +0xAC via the
// 0x620958 mask table.
extern unsigned int g_620958[32];
MATCH_FUNC(0x46AB00)
void RGE_Unit_Group::SetBit_46AB00(int bit, int on)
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
void RGE_Unit_Group::SetInt_46AB60(int v)
{
    this->mask_AC = v;
}

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td46ab90 {
public:
    void Other_46ab90();
};
MATCH_FUNC(0x46AB70)
RGE_Unit_Group* RGE_Unit_Group::D_46AB70(int flags)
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
static inline RGE_Game_World* World() { return g_game_6645c4->world_41C; }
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
// W8: the member test reads +0x78 through an inline getter (fixes eax/ecx for
// the compare), and the ids_D8 free after the loop goes through an `ids` local.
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
static inline int Grp46AB90(RGE_Action_Object* u) { return u->group_id_78; }
MATCH_FUNC(0x46AB90)
C_vt620A64_46AB90::~C_vt620A64_46AB90()
{
    RGE_Unit_Group* g = (RGE_Unit_Group*)this;
    RGE_Action_Object* t = 0;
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
                RGE_Action_Object* u = World()->GetObject_5EA420(g->ids_D8[i]);
                if (u && Grp46AB90(u) == g->id_C4) {
                    u->group_id_78 = -1;
                    if (u->Moving_48F7F0() == 1 && g->CanJoin_46C4B0(g->ids_D8[i]) == 1) {
                        u->Stop_48F830();
                        u->M_4921F0();
                    }
                    if (g->pending_F4 == 1 && g->order_33C != -1) {
                        u->StopActions_4088A0();
                        u->Stop_48F830();
                        if (t)
                            u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                        else
                            u->OrderTask_408060(0, g->pos_354[0], g->pos_354[2], 0);
                    }
                }
            }
        }
        int* ids = g->ids_D8;
        sub_5F90B0(ids);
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
void RGE_Unit_Group::SetId_46AE40(int v)
{
    id_C4 = v;
}

// 0x46AE50 — set the group stance; a whole world group (+0xF4 == 1) pushes
// it to every member's AI (0x4174A0).
MATCH_FUNC(0x46AE50)
void RGE_Unit_Group::SetStance_46AE50(int v)
{
    stance_CC = v;
    if (pending_F4 == 1) {
        for (int i = 0; i < count_D0; i++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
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
void RGE_Unit_Group::M_46AED0(int a1, int stance)
{
    int n0 = 0;
    int n1 = 0;
    int n2 = 0;
    int n3 = 0;
    int i;
    RGE_Action_Object* u;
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
void RGE_Unit_Group::Vote_46B080()
{
    int counts[9];
    int i;
    for (i = 0; i < 9; i++)
        counts[i] = 0;
    for (i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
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
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0())
            u->AI_52BDA0()->byte_190 = 0;
    }
}

// 0x46B1B0 — replace the +0xE4 id list with a copy of ids[n].
#pragma intrinsic(memcpy)
MATCH_FUNC(0x46B1B0)
int RGE_Unit_Group::SetIds_46B1B0(int* ids, int n)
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
int RGE_Unit_Group::Drop_46B230(int id)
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
extern RGE_Object_Manager* g_object_manager_66db74;
extern int g_66db5c;
extern int g_64d4d8;
extern unsigned char g_65e3c7;
extern unsigned char g_65e3c8;
extern int g_652bb8;
extern int g_66e3f4;
extern float g_620b10;
void Scan_48BAF0(RGE_Action_Object* obj, const Vector3& p0, const Vector3& p1, int* list, int count,
                 char draw, float scale);
static inline float Z46B270(const Vector3& v) { return v.z; }
// WIP: 284 instructions differ (was 330; permute: comm swap dir*3.0f, temps tmp1/tmp2 e.x and tmp3 second line, swapped SaveValues/flags bit clear, parens around field_39C, split reassigned i into i_s1; cleaned dead i_s1 init/restore and Step/pending parens; kept temps and field_39C paren for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0x54/0x50 = codegen: frame size; calls 1x5/1x4 = codegen: the permuter's float temps tmp1/tmp2 push e.x via push ecx + fstp [esp] instead of a dword push (same 6 DrawLine args, value-preserving); the fabs/angle test is the same compare with swapped operands
// guided search 2026-12-17: blk 274 -> 208 via arm 1 of the if at L565: copy 1 tail stmt(s) (L654) + goto
// 2026-12-21 wave 6 (208 -> 196): `int z` (the Layout out-parameter) declared at function scope
// (block-scope hoist sweep); the permuter's i_s1/tmp1/tmp2 are still gains (203..229 without).
// 2026-12-21 wave 6 (196 -> 170): ids_D8 in the Scan_48BAF0 arguments and the recs_DC store's base read
// through inline accessors (accgreedy, two sites).
static inline int* Ids46B270(RGE_Unit_Group* p) { return p->ids_D8; }
static inline TUGRec* Recs46B270(RGE_Unit_Group* p) { return p->recs_DC; }
WIP_FUNC(0x46B270) // 2336 vs 2330 B, ~450 diff lines, all control flow/calls right: register roles differ (orig: ebx=0, ebp=refill then the record offset i*0x30 of both loops with spill [esp+0x20], form slot k on the stack [esp+0x18]; ours: ebp=0, ebx=&dir_10/refill/k/loop-2 offset, loop-1 offset on the stack, constant 1 in edi), frame 0x50 vs 0x54; also the sqrt squares z first with fld st0 in the orig. Tried k/i/j scoping, nested ifs, permute.py (no gain). W9 (436 -> 434): `Z46B270(d)` square gives the orig's fld st(0); note the frame is orig 0x54 vs ours 0x50 (orig has one more slot between 0x20 and 0x28; its loop-1 offset spill shares 0x20 with z)
int RGE_Unit_Group::Update_46B270()
{
    int z;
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
    Vector3 dir = dir_10;
    if (pending_F4 == 0 && (g_620958[8] & flags_FC) > 0)
        Tick_488850(0, (int)this);
    else
        Tick_488850(1, (int)this);
    if ((g_620958[8] & flags_FC) > 0) {
        if (pending_F4 == 0) {
            if (g_66db5c) {
                g_object_manager_66db74->Zero_49F240(6);
                Vector3 e;
                e = dir * 3.0f + *(Vector3*)pos_04;
                float tmp2 = e.x;
                g_object_manager_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], tmp2, e.z, g_65e3c7, 6);
                Vector3 tmp3 = 5.0f * dir_10 + *(Vector3*)pos_04;
                e = tmp3;
                float tmp1 = e.x;
                g_object_manager_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], tmp1, e.z, g_65e3c8, 6);
            }
            if (fabs((&dir_10)->Angle(dir)) > g_620b10) {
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
            z = 0;
            form_F0->Layout_4678E0((TFormGroup*)this, &z, 0);
        }
        flags_FC &= ~g_620958[8];
    }
    int oldCount = count_D0;
    Refresh_46CE10(1);
    flags_FC &= ~g_620958[9];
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
    if ((g_620958[7] & flags_FC) > 0 && (field_39C) > 6.0f) {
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
                AttackStep_4712D0(&relayout);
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
    ((C_cluster_46BF90*)this)->SaveValues_472930();
    int i;
    RGE_Action_Object* u;
    TFormSlot* slots;
    if (form_F0 && (slots = form_F0->slots_0c) != 0 && form_F0->count_04 > 0) {
        int i_s1;
        for (i_s1 = 0; i_s1 < count_D0; i_s1++) {
            g_652bb8 = ids_D8[i_s1];
            u = World()->GetObject_5EA420(ids_D8[i_s1]);
            if (!u)
                continue;
            int k = form_F0->Find_465BB0(ids_D8[i_s1]);
            if (k == -1) {
                if (u->HasActionType_408C20(1) == 0 && u->ActionState_408B90() != 4 && u->ActionState_408B90() != 5
                    && u->ActionState_408B90() != 11 && u->Moving_48F7F0() == 1)
                    u->Stop_48F830();
                continue;
            }
            if (pending_F4 == 1 && vals_3A0[i_s1] < 5.0f)
                continue;
            if (recs_DC[i_s1].id_00 == 1) {
                Scan_48BAF0(u, u->Position_407CB0(), slots[k].pos_1c, Ids46B270(this), count_D0, 1, 1.0f);
                if (g_66e3f4 <= 0) {
                    u->Halt_48F170();
                    recs_DC[i_s1].Reset();
                    goto gs_j227;
                } else {
                    Recs46B270(this)[i_s1].b_18.x = recs_DC[i_s1].b_18.x - World()->DeltaSec_5EB2F0();
                    if (!(recs_DC[i_s1].b_18.x > 0.0f)) {
                        u->Halt_48F170();
                    } else {
                        if (recs_DC[i_s1].b_18.z > 0.0f)
                            continue;
                        u->Halt_48F170();
                    }
                }
                recs_DC[i_s1].Reset();
                gs_j227: ;
            }
            M_4701F0(ids_D8[i_s1], i_s1, &slots[k]);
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
        } else if (u->Slot_2A4()) {
            recs_DC[i].Reset();
        } else {
            u->UseC8_4921D0();
            Vector3 d;
            d = u->Position_407CB0() - *(Vector3*)&recs_DC[i].c_24;
            recs_DC[i].b_18.z -= (float)sqrt(d.x * d.x + Z46B270(d) * Z46B270(d));
            *(Vector3*)&recs_DC[i].c_24 = u->Position_407CB0();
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
int RGE_Unit_Group::M_46BB90()
{
    return g_game_6645c4->world_41C->players_4c[player_C8]->Get_48F970();
}

#ifndef MATCHED_NATIVE
// 0x46BBB0 — push the current waypoint onto the +0x130 path when slot
// +0x94(0) holds, refresh (0x488900) and raise mask bit 1 of +0xFC once
// slot +0x94(1) stops holding.
MATCH_FUNC(0x46BBB0)
void RGE_Unit_Group::PushPath_46BBB0()
{
    if (Check_94(0) == 1)
        path_130.Push_469870((int)this, &pos_34, &vec_40,
                             &vec_4c, &vec_58);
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
void RGE_Unit_Group::DebugDraw_46BC20()
{
    if (g_64d4d8 != -1 && g_64d4d8 != id_C4)
        return;
    if (!g_66db5c)
        return;
    if (count_D0 <= 0)
        return;
    if (!form_F0)
        return;
    g_object_manager_66db74->Zero_49F240(3);
    form_F0->M_468560((TFormGroup*)this);
    if (g_66db5c == 3)
        return;
    Vector3 p = dir_10;
    AddXZ46BC20(p, pos_04);
    g_object_manager_66db74->DrawLine_49F1C0(pos_04[0], pos_04[2], p.x, p.z, 0xfe, 3);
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
int RGE_Unit_Group::Add_46BCE0(int id, int a2)
{
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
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
        RGE_Unit_Group* g = (RGE_Unit_Group*)World()->FindEffect_5EB0F0(u->group_id_78);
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
int RGE_Unit_Group::Remove_46BE70(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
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
void RGE_Unit_Group::Disband_46BF90()
{
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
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
int RGE_Unit_Group::Has_46C0C0(int id)
{
    return Index_472440(id) != -1;
}

// 0x46C0E0 — the unit's formation slot has +0x2C == 3.
MATCH_FUNC(0x46C0E0)
int RGE_Unit_Group::SlotIs3_46C0E0(int id)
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
#include "ui/C_vt621200.hpp"   // folded: TUGMasterIds, TUGFoot, TUGMasterCls, TUGMasterSize, TUGMasterType
MATCH_FUNC(0x46C130)
int RGE_Unit_Group::AllMovable_46C130()
{
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            short t = u->master_08->cls_16;
            if (t != 4 && t != 0x3a && t != 0x15 && t != 2 && t != 0x14 && t != 0x16 && t != 0x35)
                return 0;
        }
    }
    return 1;
}

// 0x46C1B0 — nearest member to `pos` with 0x465770 rank `rank` (-1 any) vs
// the target (+0x34C), master +0x10 class `cls` (-1 any), not in `excl`.
extern int __cdecl sub_465770(void* unit, void* target);
MATCH_FUNC(0x46C1B0)
int RGE_Unit_Group::Pick_46C1B0(Vector3* pos, int rank, int cls, int* excl, int n)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        int r = sub_465770(u, World()->GetObject_5EA420(target_34C));
        if (rank != -1 && r != rank)
            continue;
        if (cls != -1 && u->master_08->id_10 != cls)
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
        d = *pos - u->Position_407CB0();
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
int RGE_Unit_Group::Pick_46C330(Vector3* pos, int rank, int* excl, int n, C_cluster_465B10* f, int lim)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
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
        d = *pos - u->Position_407CB0();
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    return bestId;
}

class T5BF820 { public: int Id_5BF820(); };
MATCH_FUNC(0x46C4B0)
int RGE_Unit_Group::CanJoin_46C4B0(int id)
{
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    int k = u->ActionState_408B90();
    if (k != 0 && k != 1 && k != 2 && k != 0xd && k != 3 && k != 0xe)
        return 0;
    if (u->AI_52BDA0() && ((T5BF820*)u->AI_52BDA0())->Id_5BF820() != -1)
        return 0;
    return 1;
}

MATCH_FUNC(0x46C530)
int RGE_Unit_Group::RecId_46C530(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    return *(int*)((char*)recs_DC + 48 * i);
}

MATCH_FUNC(0x46C690)
int RGE_Unit_Group::RecField8_46C690(int id)
{
    int i = Index_472440(id);
    if (i == -1)
        return -1;
    return *(int*)((char*)recs_DC + 48 * i + 8);
}

// 0x46C560 — fill member `id`'s record (a3 == -1 resets it); +0x24 takes
// the unit's 0x23C vector.
MATCH_FUNC(0x46C560)
int RGE_Unit_Group::Place_46C560(int id, int a2, int a3, Vector3 pos, float a5, float a6)
{
    int i = Index_472440(id);
    if (i == -1)
        return 0;
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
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
    *(Vector3*)&recs_DC[i].c_24 = u->Position_407CB0();
    return 1;
}

// 0x46C6C0 — the member's record +0x0C position (garbage when not a member).
MATCH_FUNC(0x46C6C0)
Vector3 RGE_Unit_Group::RecPos_46C6C0(int id)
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
int RGE_Unit_Group::Clear_46C730(int i)
{
    int result = i;
    if (i != -1) {
        result = 48 * i;
        *(int*)((char*)this->recs_DC + 48 * i + 28) = 0;
    }
    return result;
}

MATCH_FUNC(0x46C750)
int* RGE_Unit_Group::Count_46C750(int i)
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
// W8 (71 -> 67): an `st` stance local in the no-target arm inlines its return-0 blocks as in
// the original, but VC6 then keeps d on the x87 stack (orig: fstp to the id home, fld per
// test) and the t-arm's 15.0 test is no longer cross-jumped. Arms swapped, nested ifs,
// else-if chain, d at function scope, a copy local: no fix. W9: a switch on the
// stance in the no-target arm gives a sub/dec chain (orig: cmp edi,2 / cmp edi,1 /
// test edi), 69. W11: an inline Far(d, stance) helper for the no-target arm,
// 63; d still stays on the x87 stack (orig: fstp [id home], fld per test, and the
// t-arm's 15.0 test cross-jumps into it). (float)(d*1.0), const float&, else-if
// nesting: no fld.
static inline int Far_46C770(float d, int st)
{
    if (st == 2 && d > 2.5f)
        return 1;
    if (st == 1 && d > 5.0f)
        return 1;
    if (st == 0 && d > 15.0f)
        return 1;
    return 0;
}
// 2026-12-21 wave 5 (50 -> 40): d computed by its own if/else before the stance tests (`if (t) d =
// t->Dist(..); else d = u->Dist(..); if (t) {..} else {..}`, VC6 threads the second test). Left: this and
// t swap esi/edi; d stays on the x87 stack in the no-target arm (orig: fstp, fld per test).
WIP_FUNC(0x46C770)
int RGE_Unit_Group::InRange_46C770(int id, int targetId)
{
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
    if (u) {
        RGE_Action_Object* t = World()->GetObject_5EA420(targetId);
        if ((t || targetId == -1) && IsIdle_46E810(1) && stance_CC != 3) {
            int k;
            if (form_F0 && (k = form_F0->Find_465BB0(id)) != -1) {
            TFormSlot* s = &form_F0->slots_0c[k];
            float d;
            if (t)
                d = t->Dist_52B510(s->pos_1c.x, s->pos_1c.z, s->pos_1c.y);
            else
                d = u->Dist_52B510(s->pos_1c.x, s->pos_1c.z, s->pos_1c.y);
            if (t) {
                if (stance_CC == 2 && d - u->F_474800() > 2.5f)
                    return 0;
                if (stance_CC == 1 && d - u->F_474800() > 5.0f)
                    return 0;
                if (stance_CC == 0 && d - u->F_474800() > 15.0f)
                    return 0;
            } else {
                if (Far_46C770(d, stance_CC))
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
void RGE_Unit_Group::AdoptStance_46C910(int stance)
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
void RGE_Unit_Group::ClearStance_46C950()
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
// Left: VC6 hoists and CSEs the 2D distance sqrt(z*z + x*x) above the ft
// test; the original recomputes it in each of the three tests (ft read first,
// `test cl,ah` reuses ft == 1). Also type is in edi (original ebx) and the
// world pointer in ebx (original edi). Tried: Z() accessor (gives the fld
// st(0) square), inline Len helpers (const&, by value, member), separate ifs
// with goto, (float) casts. Block-scoped z fixes the frame (stance home).
// W9: swapping the summands in one test (x*x + Z*Z) is canonicalised, still CSE'd.
// blk-near 2026-12-18: 4 tries + guided_search baseline 39 -> 38 (37 instr), kept improvement, no drop.
// Tried move type init after guards (58), declare type then assign after guards (58), type=1 then +=1 (39),
// invert stance branch nested if (45); guided_search best edit swapped PathDone arms + negated condition (39 -> 38);
// guided_search improved base 38 -> 38.
// WIP: 37 instructions differ, blk 38 (was 38 instr/blk 39; blk-near guided_search: swapped PathDone arms and negated condition; permute: moved type = 2 declaration above early guards).
// 2026-12-20: the third test is one sqrt compared twice (orig fcom nearR; fcomp farR): `float l` for it,
// blk 38 -> 34. Left: the first two sqrts are still CSE'd and hoisted above the ft test (orig recomputes
// each); inline Len helpers (const&, pointer, double), a Lt(d, r) helper, double l: no change or worse.
// 2026-12-21 (wave 4, 34): the sqrt CSE also survives reading d through Vector3* locals in one or two
// of the three tests (26 combinations, all 34).
WIP_FUNC(0x46C980)
void RGE_Unit_Group::M_46C980(int stance)
{
    int type = 2;
    if (count_D0 <= 0)
        return;
    if (!form_F0) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_F0 = mem ? mem->Init_465B10() : 0;
        if (!form_F0)
            return;
    }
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
            if (PathDone_488800() == 1 && M_46E890() == 0) {
                int ft = form_F0->type_00;
                float l;
                if (ft == 1 && sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) < farR)
                    type = 2;
                else if (ft != 1 && sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x) < nearR)
                    type = 2;
                else if ((l = sqrt(Z46C980(d) * Z46C980(d) + d.x * d.x)) > nearR && l > farR)
                    type = 1;
            } else {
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
int RGE_Unit_Group::FormType_46CDF0()
{
    char* p = (char*)this->form_F0;
    if (p != 0)
        return *(int*)p;
    return -1;
}
#pragma function(memcpy)

// 0x46CE10 — recompute the group statistics. Members that are gone, have no
// AI, are dead (hp < 1) or belong to another player leave the group (0x46BE70;
// a found unit is stopped). Each live member adds its target candidates
// (0x417040 into +0x3B8/+0x480); unless `force` or the owner's +0x04 is 0 it
// leaves the group when it is more than 20 (x/z) from its formation slot.
// The rest sum into the centre (+0x100) and the radius / speed / range
// extremes (+0x110..+0x12C, 0x465860, unit slots +0x118 / +0x128; the
// positive-range minimum is kept twice, +0x120 and +0x128), the selected flag
// (+0x398) and the per-member idle timers (+0x3A0, reset in action 600).
// Then the speed (slot +0x2C, /1.2 with flag 9), the idle timer +0x39C, the
// ranged flag +0x368 (re-attack the order-9 target when it drops), the rank
// groups (0x46A570) and the vote (0x46B080).
#include "app/C_vt61D890.hpp"
static inline void Div46CE10(Vector3& v, float d) { v.x /= d; v.y /= d; v.z /= d; }
extern float g_6209e4;   // 1.2f
static inline void Add46CE10(Vector3& s, const Vector3& v) { float a = v.x; s.x += a; float b = v.y; s.y += b; float c = v.z; s.z += c; }
MATCH_FUNC(0x46CE10)
void RGE_Unit_Group::Refresh_46CE10(char force)
{
    ((TUGVec*)&goal_100)->Zero();
    int n = 0;
    centre_y_10C = 0.0f;
    radius_max_110 = 0.0f;
    radius_min_114 = 0.0f;
    attack_range_11C = 0.0f;
    range_min_pos_120 = 0.0f;
    range_max_124 = 0.0f;
    range_min_pos_128 = 0.0f;
    spacing_118 = 0.0f;
    width_12C = 0.0f;
    float speed = 0.0f;
    selected_398 = 0;
    int busy = 0;
    target_count_480 = 0;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0() && !(u->hp_30 < 1.0f)
            && u->owner_0c->player_id == player_C8) {
            ((UnitAIModule*)u->AI_52BDA0())->CollectTargets_417040(-1, targets_3B8, &target_count_480, 0x32);
            if ((force == 1 || !u->owner_0c->Get_48F970()) && form_F0) {
                int s = form_F0->Find_465BB0(ids_D8[i]);
                if (s != -1) {
                    Vector3 d;
                    TFormSlot* sl = form_F0->slots_0c;
                    d = u->Position_407CB0() - sl[s].pos_1c;
                    d.y = 0.0f;
                    if (d.Magnitude() > 20.0f) {
                        if (Remove_46BE70(ids_D8[i]) == 1) {
                            u->Stop_48F830();
                            i--;
                        }
                        continue;
                    }
                }
            }
            n++;
            Add46CE10(goal_100, u->Position_407CB0());
            float r = sub_465860(u);
            width_12C += r;
            if (i == 0 || r > radius_max_110)
                radius_max_110 = r;
            if (i == 0 || r < radius_min_114)
                radius_min_114 = r;
            if (i == 0 || u->Get_48E2D0() < speed)
                speed = u->Get_48E2D0();
            if (i == 0 || u->F_474800() < attack_range_11C)
                attack_range_11C = u->F_474800();
            if (i == 0 || u->F_474800() > range_max_124)
                range_max_124 = u->F_474800();
            if (u->F_474800() > 0.0f && (i == 0 || u->F_474800() < range_min_pos_120))
                range_min_pos_120 = u->F_474800();
            if (u->F_474800() > 0.0f && (i == 0 || u->F_474800() < range_min_pos_128))
                range_min_pos_128 = u->F_474800();
            if (u->selected_36 == 1)
                selected_398 = 1;
            if (u->Get_52BC80() == 1)
                busy = 1;
            if (((UnitAIModule*)u->AI_52BDA0())->Action_5BF820() == 600)
                vals_3A0[i] = 0;
            else
                vals_3A0[i] += World()->delta_sec_a8;
            if (u->inside_obj_20)
                u->Stop_48F830();
        } else {
            if (Remove_46BE70(ids_D8[i]) == 1) {
                if (u)
                    u->Stop_48F830();
                i--;
            }
        }
    }
    if (n > 0) {
        Div46CE10(goal_100, (float)n);
        centre_y_10C /= (float)n;
    }
    double size = radius_max_110 * 2.0f;
    spacing_118 = size;
    width_12C = (width_12C + radius_max_110) * 2.0f;
    path_130.max_40 = (float)count_D0 * size;
    unsigned* f = &flags_FC;
    if ((g_620958[9] & *f) > 0)
        SetPathZ_2C(speed / g_6209e4);
    else
        SetPathZ_2C(speed);
    if (busy == 1)
        field_39C = 0;
    else
        field_39C += World()->delta_sec_a8;
    int was = field_368;
    field_368 = 0;
    if (pending_F4 == 1) {
        if (range_max_124 > 1e-7f)
            field_368 = 1;
        else
            field_368 = 0;
    }
    ranks_174.Update_46A570();
    if (was == 1 && field_368 == 0 && order_33C == 9 && target_34C != -1) {
        RGE_Action_Object* t = World()->GetObject_5EA420(target_34C);
        if (t)
            M_46E2D0(t, t->world_x_38, t->world_y_3c);
    }
    if (Check_94(1) == 1)
        Vote_46B080();
}

// 0x46D390 — head for the member nearest (x/z) to the goal +0x100 (or the
// goal itself when there is none): clear the path, set it through slot
// +0x08, re-aim (0x46D500) and flag 0x620980.
extern unsigned int g_620980;
MATCH_FUNC(0x46D390)
void RGE_Unit_Group::GoNearest_46D390()
{
    int bestId = -1;
    float best = 3.4028235e38f;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        Vector3 d;
        d = u->Position_407CB0() - goal_100;
        d.y = 0.0f;
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    RGE_Action_Object* t = World()->GetObject_5EA420(bestId);
    if (bestId != -1 && t) {
        path_130.Clear_469AB0();
        SetGoal_08(t->Position_407CB0());
    } else {
        path_130.Clear_469AB0();
        SetGoal_08(goal_100);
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
void RGE_Unit_Group::FaceMembers_46D500()
{
    TUGVec sum;
    int n = 0;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            Add46D500(sum, u->Forward_407D00());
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
void RGE_Unit_Group::GoAhead_46D640(float k)
{
    int bestId = -1;
    float best = 3.4028235e38f;
    Vector3 p = dir_10;
    p.x *= k;
    p.y *= k;
    p.z *= k;
    p += *(Vector3*)pos_04;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        Vector3 d;
        d = u->Position_407CB0() - p;
        d.y = 0.0f;
        if (d.Magnitude() < best) {
            bestId = ids_D8[i];
            best = d.Magnitude();
        }
    }
    RGE_Action_Object* t = World()->GetObject_5EA420(bestId);
    if (t) {
        Vector3 v;
        v = t->Position_407CB0();
        path_130.Clear_469AB0();
        SetGoal_08(v);
    }
}

// 0x46D7B0 — head for a member ahead of the group: the point k along the
// heading +0x10 from +0x04; members within half the largest member size
// (+0x118) of the centre (mean position, or +0x04 when slot +0x94 says no)
// across the heading's main axis are collected in g_66ccd8, the one nearest
// to the point wins (else the overall nearest); a lone stance-8 leader
// that can stand at the centre (unit slot +0x130) just goes there.
extern int g_66ccd8[];
MATCH_FUNC(0x46D7B0)
void RGE_Unit_Group::M_46D7B0(float k)
{
    int n = 0;
    TUGVec sum;
    Vector3 p = dir_10;
    p.x *= k;
    p.y *= k;
    p.z *= k;
    p += *(Vector3*)pos_04;
    int i;
    for (i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u)
            Add46D500(sum, u->Position_407CB0());
    }
    float fn = (float)count_D0;
    sum.x /= fn;
    sum.y /= fn;
    sum.z /= fn;
    if (!Check_94(1))
        *(Vector3*)&sum = *(Vector3*)pos_04;
    if (active_stance_F8 == 8 && nearest_B8
        && nearest_B8->CanStand_48D680(sum.x, sum.z, ids_D8, count_D0) == 1) {
        SetGoal_08(*(Vector3*)&sum);
        return;
    }
    char horiz = 1;
    if (fabs((&dir_10)->x) < fabs((&dir_10)->z))
        horiz = 0;
    int bestId = -1;
    float best = 3.4028235e38f;
    for (i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        float off;
        if (horiz == 1)
            off = fabs(u->Position_407CB0().z - sum.z);
        else
            off = fabs(u->Position_407CB0().x - sum.x);
        if (off < *(float*)&field_118 * 0.5f)
            g_66ccd8[n++] = u->id_04;
        Vector3 d;
        d = u->Position_407CB0() - p;
        d.y = 0.0f;
        if (d.Magnitude() < best) {
            bestId = u->id_04;
            best = d.Magnitude();
        }
    }
    int sel = -1;
    if (n == 1)
        sel = g_66ccd8[0];
    float side = 3.4028235e38f;
    if (n > 0) {
        float near_ = 3.4028235e38f;
        for (i = 0; i < n; i++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(g_66ccd8[i]);
            if (!u)
                continue;
            Vector3 d;
            d = u->Position_407CB0() - p;
            d.y = 0.0f;
            if (d.Magnitude() < near_) {
                near_ = d.Magnitude();
                sel = g_66ccd8[i];
                side = (float)sqrt((u->Position_407CB0().z - sum.z) * (u->Position_407CB0().z - sum.z)
                    + (u->Position_407CB0().x - sum.x) * (u->Position_407CB0().x - sum.x));
            }
        }
    }
    RGE_Action_Object* t = World()->GetObject_5EA420(sel);
    float m;
    if (t) {
        Vector3 d;
        d = t->Position_407CB0() - p;
        m = (float)sqrt(d.x * d.x + d.z * d.z);
    }
    if (!t || (n == 0 && t->master_08->radius_x_34 * 2.0f < side && m > best)) {
        sel = bestId;
        t = World()->GetObject_5EA420(sel);
    }
    if (sel != -1 && t) {
        path_130.Clear_469AB0();
        SetGoal_08(t->Position_407CB0());
    }
}

// 0x46DCE0 — order the group at target / (x, z): the first member whose
// +0x30 >= 1 picks the order (unit slot +0xA4); all movable -> 0x46FE80,
// else by order: attack-type 0x46E6D0, move 0x46DEF0 / 0x46E2D0; success
// resets the members (0x470D00).
// W8: the default case jumps (`goto done`) past the result test to a `done:` label
// on the final return; result then lives in the dead z home as in the original.
MATCH_FUNC(0x46DCE0)
int RGE_Unit_Group::Order_46DCE0(RGE_Action_Object* t, float x, float z)
{
    int order = -1;
    float flag = 0;
    for (int i = 0; i < count_D0 && order == -1; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && !(u->hp_30 < 1.0f))
            order = u->TaskType_4080A0(t, x, z, 0, &flag);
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
            goto done;
        }
    }
    if (result == 1)
        HaltMembers_470D00();
done:
    return result;
}

extern unsigned int g_620960;
extern unsigned int g_62096c;
class T416E90 { public: void M_416E90(int ms); };
// Unit view for the float-returning slot +0x118 (RGE_Action_Object declares double).
#include "sim/C_vt627094.hpp"   // folded: T472970Unit, TUGNear_46FE80, TUnitSpeed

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
    int ComputeLength_4A70C0();
    void SetIndex_4A7270(int* ids, int n);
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
    int ComputeLength_4A70C0();
};
struct TUGA8_46DEF0 {
    char pad_00[0xc];
    int kind_0c;                  // +0x0C
    void Reset_4A6990();
    void Add_4A6AC0(TUGPath46DEF0* p, float r, int target);
};
#include "ui/C_vt622368.hpp"   // folded: TUGPlayer46DEF0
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
int RGE_Unit_Group::M_46DEF0(RGE_Action_Object* t, float x, float z, float r, int a5)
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
    p->ComputeLength_4A70C0();
    ((TUGA8_46DEF0*)orders_A8)->Reset_4A6990();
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
            if (!(Dist46DEF0(p) > World()->players_4c[player_C8]->field_2c))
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
int RGE_Unit_Group::AddWaypoint_46E1B0(float x, float z)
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
int RGE_Unit_Group::Reset_46E290()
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
int RGE_Unit_Group::M_46E2D0(RGE_Action_Object* t, float x, float z)
{
    if (t) {
        RGE_Action_Object* u = (RGE_Action_Object*)C_cluster_46E2D0::Resolve_472420((S472420*)t);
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
                ((TUGRec46E2D0*)&target_34C)->Set(u->Position_407CB0(), r);
                RGE_Master_Static_Object* m = u->master_08;
                target_radius_364 = (float)sqrt(m->radius_x_34 * m->radius_x_34 + m->radius_y_38 * m->radius_y_38);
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
static inline Vector3* ZeroP_46E470(Vector3& p) { p.x = 0; p.y = 0; p.z = 0; return &p; }
MATCH_FUNC(0x46E470)
int RGE_Unit_Group::Regroup_46E470()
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
        Vector3 p;
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 1000);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 2000);
        AddEvent_46FC10(0x2712, -1, 0x3f490fdb, ZeroP_46E470(p), World()->world_time_10 + 3000);
        return 1;
    }
    Rotate_48A010(0x40490fdb);
    { unsigned* q = &flags_FC; *q |= g_620958[1]; }
    form_F0->SetStamp_468530(0);
    form_F0->field_1c = form_F0->field_1c == 0;
    return 1;
}

// 0x46E620 — drop the current target (+0x34C block), reset the per-unit
// state, clear the +0x130 path, run 0x48A010(a), raise mask bit 1 of +0xFC
// and restamp the formation.
MATCH_FUNC(0x46E620)
int RGE_Unit_Group::DropTarget_46E620(int a)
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
    Rotate_48A010(a);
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
MATCH_FUNC(0x46E6D0)
int RGE_Unit_Group::Order_46E6D0(int order, RGE_Action_Object* target, float x, float z, float range)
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
        o->pos_08 = target->Position_407CB0();
        o->range_14 = range + 2.0f;
        RGE_Master_Static_Object* m = target->master_08;
        float b = m->radius_y_38;
        float a = m->radius_x_34;
        target_radius_364 = (float)sqrt(a * a + b * b);
    }
    order_33C = order;
    return 1;
}

// 0x46E810 — the group counts as idle for `mode`.
MATCH_FUNC(0x46E810)
int RGE_Unit_Group::IsIdle_46E810(int mode)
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
int RGE_Unit_Group::M_46E890()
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
void __cdecl sub_4BE980(int fd, void* buf, int n);
// 0x46E8B0 — vtable slot +0xA0: save the group (the 0x46ECF0 layout at the
// newest version). The responder list is guarded by the +0xE8 count, as in
// the original.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x46E8B0)
void RGE_Unit_Group::Save_46E8B0(int fd)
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
void RGE_Unit_Group::Load_46ECF0(int fd)
{
    if (g_6611fc >= 9.8f)
        ((C_cluster_489C60*)this)->Load_48A260(fd);
    if (g_6611fc < 9.73f) {
        Load_46F530(fd);
        return;
    }
    sub_4BE980(fd, &id_C4, 4);
    sub_4BE980(fd, &player_C8, 4);
    if (g_6611fc >= 10.14f)
        sub_4BE980(fd, &stance_CC, 4);
    else
        stance_CC = -1;
    sub_4BE980(fd, &count_D0, 4);
    if (count_D0 > 0) {
        if (!Grow_472470(count_D0))
            return;
        for (int i = 0; i < count_D0; i++) {
            sub_4BE980(fd, &ids_D8[i], 4);
            if (g_6611fc >= 10.11f) {
                sub_4BE980(fd, &recs_DC[i].id_00, 4);
                sub_4BE980(fd, &recs_DC[i].field_04, 4);
                sub_4BE980(fd, &recs_DC[i].field_08, 4);
                if (g_6611fc >= 10.59f)
                    sub_4BE980(fd, &recs_DC[i].a_0c, 12);
                else
                    recs_DC[i].a_0c.Zero();
                if (g_6611fc >= 10.6f)
                    sub_4BE980(fd, &recs_DC[i].b_18.x, 4);
                else
                    recs_DC[i].b_18.x = 0;
                if (g_6611fc >= 11.06f)
                    sub_4BE980(fd, &recs_DC[i].b_18.y, 4);
                else
                    recs_DC[i].b_18.y = 0;
                if (g_6611fc >= 11.26f)
                    sub_4BE980(fd, &recs_DC[i].b_18.z, 4);
                else
                    recs_DC[i].b_18.z = 0;
                if (g_6611fc >= 11.27f)
                    sub_4BE980(fd, &recs_DC[i].c_24, 12);
                else
                    recs_DC[i].c_24.Zero();
                if (g_6611fc >= 11.37f)
                    sub_4BE980(fd, &vals_3A0[i], 4);
                else
                    vals_3A0[i] = 3.4028235e38f;
            }
        }
    }
    int flag;
    sub_4BE980(fd, &flag, 4);
    if (flag == 1) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_EC = mem ? mem->Init_465B10() : 0;
        if (!form_EC)
            return;
        form_EC->Load_468110(fd);
    }
    sub_4BE980(fd, &flag, 4);
    if (flag == 1) {
        C_cluster_465B10* mem = (C_cluster_465B10*)sub_5F8F60(0x3c);
        form_F0 = mem ? mem->Init_465B10() : 0;
        if (!form_F0)
            return;
        form_F0->Load_468110(fd);
    }
    if (g_6611fc >= 10.16f)
        sub_4BE980(fd, &pending_F4, 4);
    else
        pending_F4 = 0;
    if (g_6611fc >= 10.17f)
        sub_4BE980(fd, &active_stance_F8, 4);
    else
        active_stance_F8 = 2;
    if (g_6611fc >= 9.79f && g_6611fc <= 10.12f)
        sub_4BE980(fd, &flag, 4);
    int tmp;
    sub_4BE980(fd, &tmp, 4);
    flags_FC = tmp;
    sub_4BE980(fd, &goal_100, 12);
    sub_4BE980(fd, &field_10C, 4);
    sub_4BE980(fd, &field_110, 4);
    sub_4BE980(fd, &field_114, 4);
    sub_4BE980(fd, &field_118, 4);
    sub_4BE980(fd, &attack_range_11C, 4);
    if (g_6611fc >= 10.18f)
        sub_4BE980(fd, &field_120, 4);
    else
        field_120 = 0;
    if (g_6611fc >= 10.71f) {
        sub_4BE980(fd, &field_124, 4);
        sub_4BE980(fd, &field_128, 4);
    } else {
        field_124 = 0;
        field_128 = 0;
    }
    path_130.Load_469B70(fd);
    ranks_174.Load_46A5D0(fd);
    sub_4BE980(fd, &count_334, 4);
    if (count_334 > 0) {
        if (!Grow_472700(count_334))
            return;
        for (int j = 0; j < count_334; j++)
            sub_4BE980(fd, &arr_330[j], 12);
    }
    sub_4BE980(fd, &order_33C, 4);
    if (g_6611fc <= 9.93f)
        sub_4BE980(fd, &tmp, 4);
    else
        ((S46A650*)&target_34C)->Load_46A6A0(fd);
    ((S408650Nop*)saved_340)->M_408650(fd);
    if (g_6611fc >= 10.18f)
        sub_4BE980(fd, &field_368, 4);
    else
        field_368 = 0;
    if (g_6611fc >= 10.12f) {
        sub_4BE980(fd, &timer_36C, 4);
        sub_4BE980(fd, &event_count_394, 4);
        for (int k = 0; k < event_count_394; k++) {
            TUGNode* n = (TUGNode*)new TUGNodeNew_46FC10;
            if (n) {
                sub_4BE980(fd, &n->type_00, 4);
                sub_4BE980(fd, &n->field_04, 4);
                sub_4BE980(fd, &n->arg_08, 4);
                sub_4BE980(fd, &n->pos_0c, 12);
                sub_4BE980(fd, &n->time_18, 4);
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
        sub_4BE980(fd, &serial_E0, 4);
        if (g_669554 < serial_E0)
            g_669554 = serial_E0 + 1;
    } else
        serial_E0 = -1;
    if (g_6611fc >= 10.74f)
        sub_4BE980(fd, &field_39C, 4);
    else
        field_39C = 0;
    if (g_6611fc >= 10.75f) {
        sub_4BE980(fd, &count_E4, 4);
        if (count_E4 > 0) {
            ids_E4 = (int*)sub_5F8F60(count_E4 * 4);
            if (!ids_E4)
                count_E4 = 0;
            else
                sub_4BE980(fd, ids_E4, count_E4 * 4);
        }
    } else
        count_E4 = 0;
    if (g_6611fc >= 10.76f)
        sub_4BE980(fd, &field_12C, 4);
    else
        field_12C = 0;
    if (g_6611fc >= 11.3f) {
        sub_4BE980(fd, &responder_count_3A4, 4);
        if (responder_count_3A4 > 0)
            sub_4BE980(fd, responders_3A8, responder_count_3A4 * 4);
    } else
        responder_count_3A4 = 0;
}

// 0x46F530 — load a pre-9.73 group save: id, path flags (9.69+), two skipped
// per-unit record lists, the state bits, goal and the +0x10C..+0x118 fields,
// (9.68+) the attack range and two dropped words, then the formation path.
MATCH_FUNC(0x46F530)
void RGE_Unit_Group::Load_46F530(int fd)
{
    int n1;
    int n2;
    int f;
    TUGVec v;
    int tmp;
    int i;
    sub_4BE980(fd, &id_C4, 4);
    if (g_6611fc >= 9.69f)
        sub_4BE980(fd, &player_C8, 4);
    else
        player_C8 = -1;
    sub_4BE980(fd, &tmp, 4);
    sub_4BE980(fd, &n1, 4);
    sub_4BE980(fd, &n2, 4);
    for (i = 0; i < n1; i++) {
        sub_4BE980(fd, &tmp, 4);
        sub_4BE980(fd, &v, 12);
        sub_4BE980(fd, &tmp, 4);
        sub_4BE980(fd, &f, 4);
        sub_4BE980(fd, &tmp, 4);
        if (g_6611fc >= 9.7f)
            sub_4BE980(fd, &tmp, 4);
    }
    for (i = 0; i < n2; i++) {
        sub_4BE980(fd, &tmp, 4);
        sub_4BE980(fd, &v, 12);
        sub_4BE980(fd, &tmp, 4);
        sub_4BE980(fd, &f, 4);
        sub_4BE980(fd, &tmp, 4);
        if (g_6611fc >= 9.7f)
            sub_4BE980(fd, &tmp, 4);
    }
    sub_4BE980(fd, &tmp, 4);
    flags_FC = tmp;
    sub_4BE980(fd, &goal_100, 12);
    sub_4BE980(fd, &field_10C, 4);
    sub_4BE980(fd, &field_110, 4);
    sub_4BE980(fd, &field_114, 4);
    sub_4BE980(fd, &field_118, 4);
    if (g_6611fc >= 9.68f) {
        sub_4BE980(fd, &attack_range_11C, 4);
        sub_4BE980(fd, &tmp, 4);
        sub_4BE980(fd, &tmp, 4);
    }
    path_130.Load_469B70(fd);
}

MATCH_FUNC(0x46F770)
int RGE_Unit_Group::IsResponder_46F770(int id)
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
MATCH_FUNC(0x46F7B0)
void RGE_Unit_Group::PickResponders_46F7B0(RGE_Action_Object* target)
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
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        if (na < 3 && u->master_08->cls_16 == 0x2e)
            a[na++] = u->id_04;
        if (nb < 3) {
            short c = u->master_08->id_10;
            if (c == 0x149 || c == 0x14a || c == 0x11a || c == 0x22c)
                b[nb++] = u->id_04;
        }
    }
    short t = target->master_08->cls_16;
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
    short c = target->master_08->id_10;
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

// Unit slot +0x1BC (RGE_Action_Object::Path_48D820) with its range passed as float.
// local view kept: the owner declares that slot with int parameters.
#include "sim/C_vt627094.hpp"   // folded: TUGPathVt

// 0x46FA60 — a whole world group (+0xF4) that may act (0x46E810(0)) sends
// every member that can join (0x46C4B0) and is in range (0x46C770) at the
// target: path (+0x1BC) at its own range, then stop (+0x290) and attack (+0xA0).
// WIP: register swap only (original: target in ebx, index in ebp spilled to the `busy`
// home); tried nested ifs, the param as index, permute. W8: ralog: t prio 54 < u-vptr
// temp 60 / i 62; function-scope u, && form, a TUGPathVt local, a tid local, an inline
// id getter (worse), a copy of t for OrderTask: no flip.
// WIP: 32 instructions differ (was 34; permute: parenthesised u->F_474800()). Left: register swap (target ebx vs index ebp spilled to busy home).
// 2026-12-21 (23 -> 11): prioscan: t's priority 54 -> 61 (above the Path vptr temp) is the fix (blk 5);
// block-scoped `tid`/`id` locals in the InRange test raise that block's N and give the original's
// t/ebx, vptr/ebp, i/busy-home roles. Left: one rr pick: the original's InRange block loads t->id_04
// as an rr pick (edx) before the ids_D8 base (eax); ours picks the base first (pickdiff phase break at
// pick 4). Tried the other local orders, id at loop top, cid/uid locals, a tp copy: 13..46.
// 2026-12-21 (wave 4, 11): pickwhatif: no single shift matches; @4+1 @8+1 gives 6, the rest is the
// original's `mov eax,ebp; call [eax+0x128]` vptr copy for F_474800 (ours calls [ebp+0x128]). Tried
// casts of u to RGE_Static_Object for either call, u2 copy, named float, direct world reads, slot/`ids` locals
// in the InRange block, named Path/OrderTask args (3x3x4 cross product): 11..54.
WIP_FUNC(0x46FA60)
void RGE_Unit_Group::Attack_46FA60(int a1, int busy, int targetId, int a4, int a5)
{
    if (!pending_F4 || busy || !IsIdle_46E810(0))
        return;
    RGE_Action_Object* t = World()->GetObject_5EA420(targetId);
    if (!t)
        return;
    for (int i = 0; i < count_D0; i++) {
        if (!CanJoin_46C4B0(ids_D8[i]))
            continue;
        { int tid = t->id_04; int id = ids_D8[i];
        if (!InRange_46C770(id, tid))
            continue; }
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (!u)
            continue;
        if (u->Path_48D820(t->id_04, (u->F_474800()), 0, -1, -1, 0)) {
            u->Stop_48F830();
            u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
        }
    }
}

// 0x46FB80 — fire every +0x370 node whose time has come (0x2712 re-lays
// the formation via 0x46E620) and free it.
MATCH_FUNC(0x46FB80)
void RGE_Unit_Group::FireEvents_46FB80()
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
int RGE_Unit_Group::AddEvent_46FC10(int type, int a2, int a3, Vector3* pos, unsigned time)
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
void RGE_Unit_Group::Sort_46FCC0(int* ids, int n)
{
    memcpy(g_66cb48, ids, n * 4);
    for (g_66d9c8 = 0; g_66d9c8 < n; g_66d9c8++) {
        int bestIdx = -1;
        int bestId = -1;
        float best = 3.4028235e38f;
        for (int j = 0; j < n; j++) {
            if (g_66cb48[j] == -1)
                continue;
            RGE_Action_Object* u = World()->GetObject_5EA420(g_66cb48[j]);
            if (!u)
                continue;
            Vector3 d;
            d = u->Position_407CB0() - *(Vector3*)pos_04;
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
void RGE_Unit_Group::HaltMembers_470D00()
{
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            u->StopActions_4088A0();
            u->Halt_48F170();
            recs_DC[i].Reset();
        }
    }
}

#ifndef MATCHED_NATIVE
// 0x46FDE0 — keep the current formation as the previous one (+0xEC, freeing
// the old previous) and lay out a new one from the saved list L.
MATCH_FUNC(0x46FDE0)
void RGE_Unit_Group::SetFormation_46FDE0(TFormSaved* L)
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
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r,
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
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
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
static inline TUGOrd46FE80* Ord46FE80(RGE_Unit_Group* g) { return (TUGOrd46FE80*)&g->target_34C; }
static inline RGE_Static_Object* NB46FE80(RGE_Unit_Group* g) { return (RGE_Static_Object*)g->nearest_B8; }
static inline float Hyp46FE80(float a, float b) { return (float)sqrt(a * a + b * b); }
MATCH_FUNC(0x46FE80)
int RGE_Unit_Group::M_46FE80(int order, RGE_Action_Object* t, float x, float z, float flag)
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
        Assign46FE80(*(Vector3*)pos_354, t->Position_407CB0());
        range_360 = flag + 2.0f;
        RGE_Master_Static_Object* m = t->master_08;
        target_radius_364 = Hyp46FE80(m->radius_x_34, m->radius_y_38);
    }
    TPtList_4A6ED0 list(-1);
    RGE_Game_World* w = World();
    C_cluster_483790* pf = ((TUGObj74_46FE80*)w->obj_74)->Find_487370(nearest_B8->master_08);
    if (pf)
        pf->FindPath_483F00((C_cluster_483790_Path*)&list, NB46FE80(this)->world_x_38, NB46FE80(this)->world_y_3c, x, z,
                            NB46FE80(this)->master_08->radius_x_34 + target_radius_364, flag, NB46FE80(this)->owner_int_0c, 0, 0);
    else {
        RGE_Static_Object* nb = NB46FE80(this);
        g_66fa50.Find_4A83B0((int)nb->world_x_38, (int)nb->world_y_3c, (int)x, (int)z, (RGE_Action_Object*)nb, flag,
                             target_34C, 0, -1, -1, &list, 0);
    }
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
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
        u->OrderTask_408060(t, x, z, 1.0f);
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
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r,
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
void RGE_Unit_Group::M_4701F0(int id, int i, TFormSlot* s)
{
    RGE_Action_Object* u = World()->GetObject_5EA420(id);
    if (!u)
        return;
    if (!u->AI_52BDA0())
        return;
    float dist;
    {
        Vector3 off;
        off = s->pos_1c - u->Position_407CB0();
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
        Place_46C560(u->id_04, -1, 2, u->Position_407CB0(), 1.0f, 0);
        u->Stop_48F830();
        flags_FC |= g_620958[9];
        return;
    }
    int r = CanJoin_46C4B0(id);
    if (r == 1) {
        if (s->kind_2c == 3)
            s->kind_2c = 0;
    } else if (r == 0) {
        if (u->HasActionType_408C20(1) == 0 && u->ActionState_408B90() != 4 && u->ActionState_408B90() != 5
            && u->ActionState_408B90() != 11 && u->Moving_48F7F0() == 1)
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
                u->Face_48F190(&dir_10, (Vector3*)pad_1c);
                faced = 1;
            }
            s->kind_2c = 3;
        }
        if (s->kind_2c == 3) {
            u->M_4921F0();
            if (faced == 1)
                u->Face_48F190(&dir_10, (Vector3*)pad_1c);
            Clear_46C730(i);
            return;
        }
    }
    Scan_48BAF0(u, u->Position_407CB0(), s->pos_1c, g_66d654, g_66d650, 1, 1.0f);
    if (g_66e3f4 > 0) {
        TUGList_4701F0* p = (TUGList_4701F0*)CurPath_4887C0();
        if (p) {
            int n = p->count_0c;
            p->GetAt_4A6EE0(n - 1) - s->pos_1c;
            n = p->count_0c;
            p->GetAt_4A6EE0(n - 1) - u->Position_407CB0();
        }
        TWorldPath* path = World()->AddPath_5EACE0();
        if (path) {
            int res = 3;
            if (u->CanStand_48D680(s->pos_1c.x, s->pos_1c.z, ids_D8, count_D0) == 1) {
                TUGMaster* m = (TUGMaster*)u->master_08;
                res = sub_4A7720(u->Position_407CB0(), &s->pos_1c, m->field_34, 0, -1, ids_D8,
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
                    dir = s->pos_1c - u->Position_407CB0();
                else
                    dir = dir_10;
                int k = 1;
                dir.y = 0.0f;
                dir.Normalize();
                for (; k < 5; k++) {
                    if (res == 1)
                        break;
                    d = u->Position_407CB0() + dir * (float)k;
                    if (u->CanStand_48D680(d.x, d.z, ids_D8, count_D0)) {
                        ((TUGList_4701F0*)path)->count_0c = 0;
                        TUGMaster* m = (TUGMaster*)u->master_08;
                        res = sub_4A7720(u->Position_407CB0(), &d, m->field_34, 0, -1, ids_D8,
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
                            res = sub_4A7720(u->Position_407CB0(), &d, m->field_34, 0, -1, ids_D8,
                                             count_D0, 0, 0, path,
                                             (int)World()->tbl_60[m->field_6e], 0, player_C8);
                        }
                    }
                    if (res != 1 && res != 2) {
                        ((TUGList_4701F0*)path)->count_0c = 0;
                        ((TUGFind_4701F0*)&g_66FA50)->Find_4A83B0(
                            (int)u->Position_407CB0().x, (int)u->Position_407CB0().z,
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
    u->Dir_4919E0(&u->Position_407CB0(), &s->pos_1c, &to);
    int clamped = 0;
    float ang = u->TurnAngle_491AA0(&u->Forward_407D00(), &to, World()->DeltaSec_5EB2F0(), &clamped);
    u->Rotate_48F6A0(ang);
    Vector3 step;
    step = u->Project_492040(&to, World()->DeltaSec_5EB2F0());
    s->kind_2c = ((C_cluster_489C60*)this)->Side_489DD0(&s->pos_1c, &u->Position_407CB0(), &step, (int)this);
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
int RGE_Unit_Group::CheckDone_470DA0(int* done)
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

#include "ui/C_cluster_4A6990.hpp"   // folded: T48E5C0Node, TUGA8
#include "game/T5E2CF0Obj1E4.hpp"   // world +0x1E4 formation planner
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
// WIP (W9: 384 -> 27 instructions; logic re-checked against the asm, no bugs):
// what fixed it: the whole body nested under `if (pending_F4 != 1)` / `if (lead)`
// with one final `return 0` (gives the shared return-0 epilogue after the none
// block), `t = 0` in the else arm instead of `goto none`, the `(float)(r * 1.0)`
// radius args (rank in ebp, t split around the rep movsd), `int* ids` local,
// `Vector3 d; d = ...` with x*x + z*z, unsigned `> 0` flag tests, the
// `unsigned* f` clear, p declared before r. Left: three x87 scheduling slips
// around the radius fld/fstp (InRange `mov ecx,ebp` before the fstp, Plan
// `lea esi` before the fstp, `n` home store after `fnstsw` instead of after
// `fcomp`). `(float)(double)r` instead of `* 1.0`: 193.
// W11 (27 -> 23, only real diff left: the `n` home store `mov [esp+0x14],edx`
// lands after `test ah,1` instead of right after the 7.0 `fcomp`; sched.sh: the
// store has priority 4, issued last in its window): the radius args as a
// parenthesised member `(rk->radius_1c)` fix both fld/fstp slips. Tried for the
// store: n after memcpy (218), `(n = count)` in the memcpy arg (same), copy
// loop (252), `< 7.0f` arms swapped (76).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x470EA0)
int RGE_Unit_Group::Step_470EA0(int* done)
{
    if (pending_F4 != 1) {
        RGE_Action_Object* lead = World()->GetObject_5EA420(ids_D8[0]);
        if (lead != 0) {
            RGE_Action_Object* t;
            if (field_350 == 1)
                t = World()->GetObject_5EA420(target_34C);
            else {
                TUGEffect* e = (TUGEffect*)World()->FindEffect_5EB0F0(target_34C);
                if (e == 0 || e->count_d0 <= 0)
                    t = 0;
                else {
                    int* ids = e->ids_d8;
                    t = World()->GetObject_5EA420(ids[0]);
                }
            }
            if (t == 0) {
                Vector3 p = *(Vector3*)pos_354;
                float r = range_360;
                Reset_471BE0();
                M_46DEF0(0, p.x, p.z, r, 0);
                *done = 1;
            } else {
                T5E2CF0Obj1E4* planner = (World())->obj_1e4;
                for (int k = 0; k < 4; k++) {
                    C_cluster_469D80* rk = ranks_174.Find_46A500(k);
                    if (rk == 0 || rk->count_C <= 0 || !(rk->radius_1c > 0.0f))
                        continue;
                    if (rk->InRange_469E10(t, (rk->radius_1c), g_6209d8) == 0)
                        continue;
                    int n = rk->count_C;
                    memcpy(g_66d4c0, rk->ids_14, n * 4);
                    if ((rk->radius_1c) >= 7.0f)
                        Order_471E30(g_66d4c0, n, t->id_04, 1);
                    else {
                        TFormSaved* sv = (TFormSaved*)saved_340;
                        planner->Plan_43FAC0(this, g_66d4c0, n, t, (S43F8C0*)sv, (T43FAC0Path*)orders_A8->entry_10, (rk->radius_1c));
                        if (sv->count_00 <= 0)
                            Order_471E30(g_66d4c0, n, t->id_04, 1);
                        else
                            Order_471F60(sv, g_66d4c0, n);
                    }
                }
                if (field_350 == 1) {
                    Vector3 d;
                    d = t->Position_407CB0() - *(Vector3*)pos_354;
                    if ((float)sqrt(d.x * d.x + d.z * d.z) > 1.0f) {
                        char c = ((TUnitFC*)t)->M_fc(lead->owner_int_0c);
                        if (c != 0xf && !(c == (char)0x80 && ((TUGMaster2*)t->master_08)->byte_6d != 0)) {
                            M_46DEF0(0, pos_354[0], pos_354[2], 0, 0);
                            return 0;
                        }
                        M_46E2D0(t, t->Position_407CB0().x, t->Position_407CB0().z);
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
                if ((flags_FC & g_620964) > 0 && (g_620968 & flags_FC) > 0) {
                    {
                        unsigned* f = &flags_FC;
                        *f &= ~g_620968;
                    }
                    int n = count_D0;
                    memcpy(g_66d4c0, ids_D8, n * 4);
                    TFormSaved* sv = (TFormSaved*)saved_340;
                    planner->Plan_43FAC0(this, ids_D8, count_D0, t, (S43F8C0*)sv, (T43FAC0Path*)orders_A8->entry_10, range_360);
                    if (sv->count_00 <= 0)
                        Order_471E30(g_66d4c0, n, t->id_04, 1);
                    else
                        Order_471F60(sv, g_66d4c0, n);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma function(memcpy)

// 0x4712D0 — per-tick attack step (slot +0xA8 caller 0x46B270, `done` set when
// finished). Target: object +0x34C (+0x350 == 1) or group +0x34C (== 2). With
// the target gone, clear the slot kinds (candidates left) or walk to +0x354,
// re-adopt the stance and stop. The distance is to the object (minus half
// +0x118) or the group's picked member / centre, -2 unless ranged (+0x368).
// The first rank group decides (0x46A520, 0x469E10) whether the group is in
// place (slot +0x80, flag 0x620964); a far target is chased (0x46E2D0), a
// moved one (> 0.1 from +0x354) is re-walked (0x46DEF0) unless the lead can
// attack it (unit slot +0xFC). Flag 0x620968 re-plans the formation
// (world +0x1E4 planner 0x43FAC0 / 0x4400F0). In place, members whose AI
// accepts the target (AI slot +0x4C) and stand at their slot (<= 1 or within
// range) attack it (unit slots +0x258, +0xA0).
// WIP (1984 vs 1976 B, ~126 diff lines, logic and calls complete): (1) the
// lost-target tails cross-jump the other way (orig: walk arm after the
// return, `jmp` back into the clear arm's tail; ours: clear arm jumps into
// the walk arm's tail) - no if/else, goto or duplicated-tail spelling flips
// it; (2) the 0x469E10 radius argument is reloaded with fld/fstp only via the
// `(float)(r * 1.0)` stand-in (plain / Radius() / inline getter CSE it into a
// spill); (3) `test` operand order on the 0x620964 checks (flags vs global;
// both spellings canonicalise the same) and eax/ecx picks in the
// `flags |= 0x620964` arms. The three-arm in-place block, indexed slot loop
// and `int id = e->ids_D8[0]` fixed the t/e register roles. permute: no gain.
// W9 (119 -> 108): a `lost:` label on the clear arm's tail with `goto lost` from
// the walk arm (layout now clear / walk / tail; orig clear / tail / walk-jmp-back);
// `if (count <= 0) goto walk` with walk after the tail gets inverted by VC6 (123).
// A dead early `unsigned gm = g_620964;` does not flip the `test` operand order.
// Walk arm first with its own full tail (`if (count <= 0) {...return 0;}`): no merge, 203.
// W11 (108 -> 106): the 0x469E10 radius arg as a parenthesised member `(rk->radius_1c)`
// instead of the `* 1.0` stand-in (same lever closed 0x470EA0's slips).
// WIP: 70 instructions differ (was 74; permute: parenthesised dist subtraction expression; rejected inline_temp reading range_360 after Reset_471BE0 cleared it). Left: remaining register/scheduling differences.
// WIP: 48 instructions differ, blk 46 (was 49 instr/blk 47; blk-near: swapped t/e declaration order). Left: register/scheduling differences.
// blk-near 2026-12-18: 1 try + guided_search improved base (46 -> 46), kept improvement, no drop.
// Tried swap t and e declaration order (47 -> 46 blk, 48 instr); guided_search improved base 46 -> 46.
// 2026-12-20 (46 -> 28): LOGIC FIX: the walk arm reads range_360 before Reset_471BE0 (which zeroes it;
// the original loads +0x360 first and pushes the saved copy), so `float r = range_360;` first. With it the
// `lost:` goto form went to 63; a plain `if (count <= 0) {walk} else {clear}` + one tail gives 29 (p before r: 28; e = 0 after the t
// test, px/pz locals: no gain). Left: the
// original lays out clear / tail / walk-jmp-back (ours walk first: `jg clear`); `count > 0` first (63),
// full tails in both arms (49), goto walk (30). Then the e store/copy order after FindEffect, the
// test/or operand order on the 0x620964 flags, and rr picks.
// 2026-12-21 (wave 4, 28): `e = 0` after the t test, goto-walk (C2 still puts walk first, `jg clear`),
// full tails per arm (clear first: 43, the clear copy jumps forward into walk's; walk first 47).
// 2026-12-21 wave 5 (28 -> 20): the FindEffect argument through an inline target_34C accessor (accx
// sweep; the GetObject site, or both, 34-35).
static inline int Target4712D0(RGE_Unit_Group* p) { return p->target_34C; }
WIP_FUNC(0x4712D0)
int RGE_Unit_Group::AttackStep_4712D0(int* done)
{
    if (pending_F4 == 0)
        return 1;
    RGE_Action_Object* lead = World()->GetObject_5EA420(ids_D8[0]);
    if (!lead)
        return 0;
    RGE_Unit_Group* e = 0;
    RGE_Action_Object* t = 0;
    if (field_350 == 1)
        t = World()->GetObject_5EA420(target_34C);
    if (field_350 == 2)
        e = (RGE_Unit_Group*)World()->FindEffect_5EB0F0(Target4712D0(this));
    if ((!t && field_350 == 1) || (!e && field_350 == 2)) {
        if (target_count_480 <= 0) {
            Vector3 p = *(Vector3*)pos_354;
            float r = range_360;
            Reset_471BE0();
            M_46DEF0(0, p.x, p.z, r, 0);
        } else {
            if (form_F0) {
                TFormSlot* sl = form_F0->slots_0c;
                for (int i = 0; i < form_F0->count_04; i++)
                    sl[i].kind_2c = 0;
            }
            Reset_471BE0();
        }
        M_46C980(active_stance_F8);
        *done = 0;
        return 0;
    }
    float dist = 3.4028235e38f;
    if (t && field_350 == 1) {
        dist = (t->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]) - spacing_118 * 0.5f);
    } else if (e && field_350 == 2) {
        RGE_Action_Object* m = World()->GetObject_5EA420(e->Pick_46C1B0((Vector3*)pos_04, -1, -1, 0, 0));
        Vector3 d;
        if (m)
            d = m->Position_407CB0() - *Pos_04();
        else
            d = *e->Pos_04() - *Pos_04();
        dist = (float)sqrt(d.z * d.z + d.x * d.x);
    }
    if (field_368 == 0)
        dist -= 2.0f;
    C_cluster_469D80* rk = ranks_174.Best_46A520(0);
    if (!(rk->radius_1c < dist) && (flags_FC & g_620964) <= 0) {
        int in = rk->InRange_469E10(t, (rk->radius_1c), 0.0f);
        if (Done_488680() == 1 && in == 1) {
            slot_32();
            flags_FC |= g_620964;
        } else if (Done_488680() == 0 && M_4886C0() == 0 && in == 1) {
            slot_32();
            flags_FC |= g_620964;
        } else if (field_368 == 0) {
            slot_32();
            flags_FC |= g_620964;
        }
    } else if (Done_488680() == 0 && rk->radius_1c < dist) {
        if (field_368 != 1 && !(dist > 1.0f)) {
            if ((flags_FC & g_620964) <= 0)
                flags_FC |= g_620964;
            slot_32();
        } else {
            if (t) {
                M_46E2D0(t, t->Position_407CB0().x, t->Position_407CB0().z);
                return 0;
            }
            if (!e)
                return 0;
            int id = e->ids_D8[0];
            RGE_Action_Object* m = World()->GetObject_5EA420(id);
            if (!m)
                return 0;
            M_46E2D0(m, m->Position_407CB0().x, m->Position_407CB0().z);
            return 0;
        }
    }
    if ((flags_FC & g_620964) <= 0 && field_350 == 1 && t) {
        Vector3 d;
        d = t->Position_407CB0() - *(Vector3*)pos_354;
        if ((float)sqrt(d.x * d.x + d.z * d.z) > 0.1f) {
            char c = ((TUnitFC*)t)->M_fc(lead->owner_int_0c);
            if (c == 0xf || (c == (char)0x80 && ((TUGMaster2*)t->master_08)->byte_6d)) {
                M_46E2D0(t, t->Position_407CB0().x, t->Position_407CB0().z);
                return 0;
            }
            M_46DEF0(0, pos_354[0], pos_354[2], 0, 0);
            return 0;
        }
    }
    if (Done_488680() == 1)
        *done = 1;
    else if (M_4886C0() == 0 && (flags_FC & g_620964) <= 0) {
        unsigned* f = &flags_FC;
        *f |= g_620964;
    }
    if ((flags_FC & g_620964) > 0 && (flags_FC & g_620968) > 0) {
        {
            unsigned* f = &flags_FC;
            *f &= ~g_620968;
        }
        TFormSaved* sv = (TFormSaved*)saved_340;
        T5E2CF0Obj1E4* planner = World()->obj_1e4;
        if (field_350 == 1)
            planner->Plan_43FAC0(this, ids_D8, count_D0, t, (S43F8C0*)sv, (T43FAC0Path*)orders_A8->entry_10, 0.0f);
        else
            planner->Plan_4400F0(this, e, (S43F8C0*)sv, (T43FAC0Path*)orders_A8->entry_10, 0.0f);
        if (!saved_340[2] || sv->count_00 <= 0) {
            Vector3 p = *(Vector3*)pos_354;
            Reset_471BE0();
            M_46DEF0(0, p.x, p.z, 0, 0);
            return 0;
        }
        SetFormation_46FDE0(sv);
        StopDropped_471C30();
        Path_471CB0();
        *done = 0;
    }
    if ((flags_FC & g_620964) > 0 && form_F0) {
        TFormSlot* s = form_F0->slots_0c;
        if (s) {
            for (int k = 0; k < form_F0->count_04; k++) {
                RGE_Action_Object* u = World()->GetObject_5EA420(s[k].id_00);
                if (u && u->AI_52BDA0() && CanJoin_46C4B0(s[k].id_00)
                    && ((UnitAIModule*)u->AI_52BDA0())->AcceptsTarget_4C(t)) {
                    Vector3 d;
                    d = s[k].pos_1c - u->Position_407CB0();
                    float m = (float)sqrt(d.x * d.x + d.z * d.z);
                    if (!(m > 1.0f) || u->F_474800() > m) {
                        if (u->CurActionType_408C00() != 9 && field_350 == 1 && t) {
                            u->Halt_48F170();
                            u->OrderTask_408060(t, t->world_x_38, t->world_y_3c, t->world_z_40);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 0x471A90 — attack the +0x34C target: done when slot +0x78 says so and the
// target is gone or out of +0x360 range; otherwise order every unit at it
// (0x2713 = attack-move via slot +0x308, else slot +0xA0), then reset.
MATCH_FUNC(0x471A90)
int RGE_Unit_Group::Attack_471A90(int* done)
{
    float best = 3.402823466e+38F;
    RGE_Action_Object* t = World()->GetObject_5EA420(target_34C);
    if (t != 0)
        best = ((T52B460Target*)t)->Method_52B510(*(int*)&pos_04[0], *(int*)&pos_04[2], 0);
    if (Done_488680() == 1 && (t == 0 || best > range_360)) {
        *done = 1;
        return 0;
    }
    if (t != 0) {
        for (int i = 0; i < count_D0; i++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                u->StopActions_4088A0();
                u->Halt_48F170();
                if (order_33C == 0x2713)
                    u->Order_408370(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40, 0, 3);
                else
                    u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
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
void RGE_Unit_Group::Reset_471BE0()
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
void RGE_Unit_Group::StopDropped_471C30()
{
    if (form_EC != 0 && form_F0 != 0) {
        TFormSlot* s = form_EC->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_EC->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1) {
                    RGE_Action_Object* u = World()->GetObject_5EA420(s[i].id_00);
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
void RGE_Unit_Group::Path_471CB0()
{
    if (form_F0 != 0) {
        TFormSlot* s = form_F0->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_F0->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1)
                    continue;
                RGE_Action_Object* u = World()->GetObject_5EA420(s[i].id_00);
                if (u == 0)
                    continue;
                TWorldPath* path = World()->AddPath_5EACE0();
                if (path == 0)
                    continue;
                Vector3* p = &s[i].pos_1c;
                TUGMaster* m = (TUGMaster*)u->master_08;
                int res = sub_4A7720(u->Position_407CB0(), p, m->field_34, 0, -1, ids_D8,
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
void RGE_Unit_Group::Order_471E30(int* ids, int n, int targetId, int remove)
{
    RGE_Action_Object* t = World()->GetObject_5EA420(targetId);
    if (targetId != -1 && t != 0 && n > 0) {
        int k = n;
        do {
            RGE_Action_Object* u = World()->GetObject_5EA420(*ids);
            if (*ids != -1 && u != 0 && ((T416E90*)u->GetAI_52BDA0()) != 0) {
                if (remove == 1)
                    Remove_46BE70(u->id_04);
                u->Stop_48F830();
                u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                if (IsResponder_46F770(u->id_04) == 1 && u->Get_48E2D0() > 1e-07f) {
                    float d = u->Dist_52B460(t);
                    int ms = (int)(d / u->Get_48E2D0()) * 1000;
                    ((T416E90*)u->GetAI_52BDA0())->M_416E90(ms + ms);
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
void RGE_Unit_Group::Order_471F60(TFormSaved* L, int* ids, int n)
{
    TFormRec* r = L->recs_08;
    if (r != 0 && L->count_00 > 0) {
        for (int i = 0; i < L->count_00; i++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(r[i].id_00);
            if (r[i].id_00 == -1 || u == 0)
                continue;
            RGE_Action_Object* t = World()->GetObject_5EA420(r[i].field_04);
            if (r[i].field_04 == -1 || t == 0)
                continue;
            u->Stop_48F830();
            TWorldPath* path = World()->AddPath_5EACE0();
            if (path != 0) {
                g_66c9b8[0] = u->id_04;
                g_66c9b8[1] = t->id_04;
                TUGMaster* m = (TUGMaster*)u->master_08;
                int res = sub_4A7720(u->Position_407CB0(), &r[i].pos_0c, m->field_34, 0,
                                     t->id_04, g_66c9b8, 2, 0, 0, path,
                                     (int)World()->tbl_60[m->field_6e], 0, player_C8);
                if (res != 1 && res != 2) {
                    World()->RemovePath_5EAD90(path);
                    path = 0;
                } else
                    u->SetPending_48EFC0(path, r[i].field_04, 0, 0);
            }
            Remove_46BE70(u->id_04);
            u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
            if (IsResponder_46F770(u->id_04) == 1 && u->Get_48E2D0() > 1e-07f) {
                float d = path != 0 ? (((TUGPath*)path)->ComputeLength_4A70C0(), ((TUGPath*)path)->dist_18)
                                    : u->Dist_52B460(t);
                int ms = (int)(d / u->Get_48E2D0()) * 1000;
                ((T416E90*)u->GetAI_52BDA0())->M_416E90(ms + ms);
            }
        }
    }
}

// 0x472170 — move the units of layout f to their slots (mode 1) or at the
// target (mode 9); slots of type 3 only take the mode-9 target order.
MATCH_FUNC(0x472170)
void RGE_Unit_Group::MoveToSlots_472170(C_cluster_465B10* f, int mode, int targetId, int* ids, int n)
{
    if (f == 0)
        return;
    RGE_Action_Object* t = World()->GetObject_5EA420(targetId);
    TFormSlot* s = f->slots_0c;
    if (s == 0)
        return;
    for (int i = 0; i < f->count_04; i++) {
        if (s[i].id_00 == -1)
            continue;
        RGE_Action_Object* u = World()->GetObject_5EA420(s[i].id_00);
        if (u == 0)
            continue;
        if (s[i].kind_2c == 3) {
            if (mode == 9 && t != 0)
                u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
            continue;
        }
        TWorldPath* path = World()->AddPath_5EACE0();
        if (path == 0)
            continue;
        Vector3* p = &s[i].pos_1c;
        TUGMaster* m = (TUGMaster*)u->master_08;
        int res = sub_4A7720(u->Position_407CB0(), p, m->field_34, 0, -1, ids_D8,
                             count_D0, 0, 0, path,
                             (int)World()->tbl_60[m->field_6e], 0, player_C8);
        if (res == 4 || res == 3 || res == 0 || ((TUGPath*)path)->count_0c < 2) {
            World()->RemovePath_5EAD90(path);
            path = 0;
        }
        u->Stop_48F830();
        if (path != 0) {
            if (ids != 0 && n > 0)
                ((TUGPath*)path)->SetIndex_4A7270(ids, n);
            u->SetPending_48EFC0(path, target_34C, 0, 0);
        }
        if (mode == 1)
            u->OrderTask_408060(0, s[i].pos_1c.x, s[i].pos_1c.z, s[i].pos_1c.y);
        else if (mode == 9 && t != 0)
            u->OrderTask_408060(t, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
    }
}

// 0x472380 — hand every unit in range of target over to it (0x46BE70 +
// slot +0xA0). Note: a missing unit does not advance i (original behaviour).
MATCH_FUNC(0x472380)
void RGE_Unit_Group::HandOver_472380(RGE_Action_Object* target)
{
    if (target != 0) {
        int i = 0;
        while (i < count_D0) {
            RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                float d = u->Dist_52B460(target);
                if (u->F_474800() >= d) {
                    Remove_46BE70(ids_D8[i]);
                    u->OrderTask_408060(target, target->world_x_38, target->world_y_alias_3c, target->world_z_40);
                } else
                    i++;
            }
        }
    }
}

// 0x472440 — index of member id, -1 when absent.
MATCH_FUNC(0x472440)
int RGE_Unit_Group::Index_472440(int id)
{
    for (int i = 0; i < count_D0; i++) {
        if (ids_D8[i] == id)
            return i;
    }
    return -1;
}

// 0x472470 — grow the unit arrays (+0xD8 ids, +0xDC records, +0x3A0 floats)
// to n entries. logic-check 2026-12-17: fields/imms flags are false positives;
// original base +0x14 and ours +0x8 have matching shifted store displacements
// (-0x44.. vs -0x38..), and the -1 immediates land at the same record fields.
// WIP: logic and the new[] ctor loop match; the two Reset loops
// differ: orig keeps -1 in edx for +4/+8 in the copy-tail loop and bases the
// record pointer at +0x14 (ours +8, -1 immediates). Tried chained/param/local
// -1, Reset(int) — no fix. Also the `vals == 0` fail block and the new[] fail
// free(ids) sit inline before the success path in the original (ours: at the end).
// W8: expanded Reset stores, a record pointer, ids store after Reset, a goto-ok
// layout: all worse. W9: explicit else arms (vals-fail / success, recs / free(ids)):
// no change. Note the -1/base diffs are only in the two Reset loops; the new[]
// ctor loop (TUGVec ctors + Reset) already gets base +0x14 and `or edx,-1`.
// 2026-12-21 (parked 21 -> MATCH): early-return failure checks (the original's fail blocks
// sit before the success path), the two Reset loops spelled with TUGVec::Zero() for the
// two TUGVec members (base +0x14, -1 in edx like the ctor loop), and the record copy read
// through `TUGRec** pr = &recs_DC` (SIB operand order of the copy source).
MATCH_FUNC(0x472470)
int RGE_Unit_Group::Grow_472470(int n)
{
    if (n <= 0 || cap_D4 >= n)
        return 0;
    int* ids = (int*)sub_5F8F60(n * 4);
    if (ids == 0)
        return 0;
    TUGRec* recs = new TUGRec[n];
    if (recs == 0) {
        sub_5F90B0(ids);
        return 0;
    }
    float* vals = (float*)sub_5F8F60(n * 4);
    if (vals == 0) {
        sub_5F90B0(ids);
        sub_5F90B0(recs);
        return 0;
    }
    int i;
    if (ids_D8 != 0) {
        TUGRec** pr = &recs_DC;
        for (i = 0; i < count_D0; i++) {
            ids[i] = ids_D8[i];
            recs[i] = (*pr)[i];
            vals[i] = vals_3A0[i];
        }
        for (; i < n; i++) {
            ids[i] = -1;
            recs[i].id_00 = 0;
            recs[i].field_04 = -1;
            recs[i].field_08 = -1;
            recs[i].a_0c.Zero();
            recs[i].b_18.x = 0.0f; recs[i].b_18.y = 0.0f; recs[i].b_18.z = 0.0f;
            recs[i].c_24.Zero();
            vals[i] = 3.402823466e+38F;
        }
        sub_5F90B0(ids_D8);
        sub_5F90B0(recs_DC);
        sub_5F90B0(vals_3A0);
    } else {
        for (i = 0; i < n; i++) {
            ids[i] = -1;
            recs[i].id_00 = 0;
            recs[i].field_04 = -1;
            recs[i].field_08 = -1;
            recs[i].a_0c.Zero();
            recs[i].b_18.x = 0.0f; recs[i].b_18.y = 0.0f; recs[i].b_18.z = 0.0f;
            recs[i].c_24.Zero();
            vals[i] = 3.402823466e+38F;
        }
    }
    vals_3A0 = vals;
    cap_D4 = n;
    ids_D8 = ids;
    recs_DC = recs;
    return 1;
}

// 0x472700 — grow the +0x330 12-byte array to n entries (zeroed).
MATCH_FUNC(0x472700)
int RGE_Unit_Group::Grow_472700(int n)
{
    if (n > 0 && cap_338 < n) {
        Vector3* p = (Vector3*)sub_5F8F60(n * 12);
        if (p != 0) {
            int i;
            Vector3* q = p;
            int k = n;
            while (--k >= 0) {
                q->x = 0;
                q->y = 0;
                q->z = 0;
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
void RGE_Unit_Group::ClearList_4727D0()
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
void RGE_Unit_Group::RandTimer_472820()
{
    timer_36C = (unsigned int)rand_5FCA45() % 750;
}

// 0x472840 — +0xB8 = the live member closest to the group centre +0x04.
MATCH_FUNC(0x472840)
void RGE_Unit_Group::Nearest_472840()
{
    float best = 3.402823466e+38F;
    nearest_B8 = 0;
    for (int i = 0; i < count_D0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u) {
            Vector3 d;
            d = u->Position_407CB0() - *(Vector3*)pos_04;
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
#include "ui/C_vt621200.hpp"   // native (the include above is guest-only)
extern int g_66d4bc;
MATCH_FUNC(0x472970)
void RGE_Unit_Group::M_472970(int a)
{
    int i;
    g_66d4bc = 0;
    for (i = 0; i < count_D0; i++) {
        RGE_Static_Object* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->master_08->cls_16 == 13 &&
            (u->master_08->id_10 == 0x23 || u->master_08->id_10 == 0x1a6 || u->master_08->id_10 == 0x224))
            g_66d4c0[g_66d4bc++] = u->id_04;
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
int RGE_Unit_Group::SetRadii_4885E0(float a, float b)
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
void RGE_Unit_Group::SetPeriod_488640(float v)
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
int RGE_Unit_Group::Done_488680()
{
    if ((&field_64)->Magnitude() > 0.0f)
        return 1;
    return 0;
}

MATCH_FUNC(0x4886C0)
int RGE_Unit_Group::M_4886C0()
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
void RGE_Unit_Group::M_4886F0()
{
    Vat_28(0);
    Vat_4c(0);
}

// 0x488710 — slot +0x7C, then reset the head of the +0xA8 order list.
MATCH_FUNC(0x488710)
void RGE_Unit_Group::ResetOrder_488710()
{
    slot_31();
    if (orders_A8)
        orders_A8->Reset_4A6990();
}

// 0x488730 — drop finished orders off the front of the +0xA8 list up to the
// first kind-2 (or last) entry; a kind-2 head is re-armed (+0x18 = 1,
// +0x1C = 2, +0x2C = 10), any other head is reset (0x4A6990).
// The early-out tests read the +0xA8 field, not the local: VC6 then keeps
// the loop-entry null test and the 2 stays an immediate in the loop.
MATCH_FUNC(0x488730)
void RGE_Unit_Group::PopOrders_488730()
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
    orders_A8 = (C_cluster_4A6990*)p;
    if (!p)
        return;
    if (p->kind_0c == 2) {
        orders_A8->step_18 = 1;
        orders_A8->state_1c = 2;
        orders_A8->field_2c = 10;
    } else {
        p->Reset_4A6990();
    }
}

// 0x4887C0 — the current order's path: +0x10, else looked up by id +0x14.
MATCH_FUNC(0x4887C0)
TUG4887C0* RGE_Unit_Group::CurPath_4887C0()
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
int RGE_Unit_Group::PathDone_488800()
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
int RGE_Unit_Group::Tick_488850(int a, int b)
{
    M_488930(a, b);
    field_64.z = (float)((C_cluster_489C60*)this)->MultiplyAdd_489EE0(field_64.z, field_70.z,
                                            World()->DeltaSec_5EB2F0(), (int)pos_04);
    ((C_cluster_489C60*)this)->Move_489EF0(World()->DeltaSec_5EB2F0() * field_64.z);
    ((C_cluster_489C60*)this)->Move_489FB0(World()->DeltaSec_5EB2F0() * field_64.x);
    ((C_cluster_489C60*)this)->Move_489F50(World()->DeltaSec_5EB2F0() * field_64.y);
    *(TUG30*)pos_04 = *(TUG30*)&pos_34;
    return 1;
}

// 0x488900 — slot +0x98(0, 0); when slot +0x94(1) reports 1, +0x98(1, 0).
MATCH_FUNC(0x488900)
void RGE_Unit_Group::M_488900()
{
    Set_98(0, 0);
    if (Check_94(1) == 1)
        Set_98(1, 0);
}

#ifndef MATCHED_NATIVE
// 0x488930 — per-tick path following of the +0xA8 order list (Tick_488850):
// count down the order's wait timer; then (at most 20 passes) take the order's
// path (+0x10, else by id), advance its step and update the state: 4/5 at the
// end of the path pops to the next order (link kind 1/2/3); 2 replans the
// leg to the current waypoint (quadtree 0x483F00, short-range 0x4A7720, a
// straight line when the way is clear, else the 0x66FA50 tile search) into a
// new order node pushed in front. Then steer one step towards the waypoint:
// scan the line for blocking units (0x48BAF0) and turn the heading.
extern unsigned int g_62187c;     // order category bit 0 (1)
extern unsigned int g_621880;     // order category bit 1 (2)
extern unsigned int g_621884;     // order category bit 2 (4)
extern int g_64d4dc;              // use the short-range planner 0x4A7720
extern int g_64d4e0;              // use the quadtree planner 0x483F00
extern int g_64d4e4;              // use the tile search 0x4A83B0
extern int g_66e3fc;              // exclusion list count (0x48BD20)
extern int g_66dfe4[128];         // exclusion list
extern double g_61c590;           // |d| epsilon (1e-7f)
struct THit_488930 { char pad_00[8]; RGE_Action_Object* obj_08; };
extern THit_488930* g_66e380[];   // scan hits (count g_66e3f4)
void Clear_48BD10();
unsigned char __cdecl AddExclude_48BD20(RGE_Action_Object* u);
void Smooth_48BD90(RGE_Action_Object* obj, TPtList_4A6E60* path);
extern int __cdecl sub_4A7720(const Vector3& from, Vector3* to, float r, float range, int target,
                              int* ids, int nids, int a8, int a9, TPtList_4A6E60* path, int* a11,
                              int a12, int a13);
class TUGPath_488930 : public TPtList_4A6E60 {
public:
    Vector3 At_4A6EE0(int i);
    int PushFrontV_4A6F50(const Vector3& p);
    int AppendV_4A6FF0(const Vector3& p);
};
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
struct TUGGroup_488930 { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
static inline float Z488930(const Vector3& v) { return v.z; }
static inline float Mag488930(const Vector3& v) { double y = v.y; double z = v.z; return (float)sqrt(v.x * v.x + (z * z + y * y)); }
#define ORD ((TUGOrder*)orders_A8)
#define POS (*(Vector3*)pos_04)
// WIP: 4880 vs 4910 B, logic and call sequence complete. Normalized diff 485 lines, 351 ignoring
// [esp+X] offsets, ~80 ignoring registers too. Open: (1) frame 0x1a4 vs 0x1bc and a different slot
// order (orig: r/ok 10, pf/res/blocked 14, dist/dist2 18, last/xx 1c, no 20, target 24, player 2c,
// quad 30, d2 34, h 40, tr 4c, zz 50, iter 54, tdist 58, d 5c, d5 68, d3 74, n 80, next 84, self 90,
// self2 98, dir a0, temps from ac); (2) the timer's own `slot_31(); return 0;` copy fixes the loop
// top's rr picks but stays inline (the orig cross-jumps it into the shared tail at the end); zero
// const in ebp (orig, shared with `no` after new) vs edi (ours: the World temp of
// FindPath(PathId()) takes ebp, and `if (!no)` compares with the zero reg, orig `test`); (3) exits:
// orig keeps the Retry(1) fail copy (vptr in eax) apart from the shared Fail/Reset/slot_31/return 0
// tail (edx), ours merges them (3 calls fewer), and the AddPath/Retry(0) vs ok==1 exits swap eax/edx;
// (4) the zz temp of the d3 compare is copied with mov (orig) vs fld/fstp (ours, Z488930 accessor).
// Tried: goto-shared exits (put the early returns at the end like the orig), turn tail after the
// loop (epilogue placement), World() local for the 4A7720 call pair (head merge), ids local in the
// exclusion loop, double locals for d6, sqrt(x*x + z*z) operand order for h; permute.py (no gain).
// WIP: 343 instructions differ (was 466; permute: field ptr fp1=&ORD->kind_0c, decl reorder self2/grp, temp tmp1 d6, compound expand h.z/=m, swapped orders_A8/path, comm swap 4==field_1c, swapped nx field/ORD next, ++blocked; cleaned pads; kept fp1 and tmp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 133/131 = codegen: per-callee counts match except one Fail_4A6B70 + one Reset_4A6990 the original keeps in its separate Retry(1) fail copy (item 3 above: ours merges it into the shared tail); imms 0x1bc/0x1c8 vs 0x1a8/0x1b4 = codegen: frame size (item 1)
// 2026-12-18 slot wave (333, unchanged): orig frame 0x1bc vs ours 0x1a8 (orig is 0x14 bigger). Orig slots,
// listing offsets: r/ok -452, pf/res/blocked -448, dist/dist2 -444, last/k/xx -440, hitTarget -436, target
// -432, ids/turn -428, player -424, quad -420, d2/d6 -416(12), h -404(12), tr -392, zz -388, iter -384,
// tdist -380, d -376(12), d5 -364(12), d3 + d6's operator- temp -352(12), n -340, next -336(12), self -324,
// self2 -316, dir -308(12). Ours shares d with h and d5 with tmp1, keeps hitTarget with pf/res. Findings:
// fp1 is not in the orig (it reloads ORD->kind_0c) but removing it costs registers 98 -> 197; the orig builds
// h after the Turn call's `push 1` (an inline `Vector3* Flat(Vector3& h, const Vector3& d)` argument
// reproduces that, 333 -> 340); `float zz = d2.z;` (orig copies d2.z with mov into its own slot) makes VC6
// CSE the whole sqrt with dist2; dist via a by-value MagV(POS - At()) inline gives the same frame ($T joins h).
// 2026-12-21 (333 -> 295): the nearest member's group id read through an inline accessor
// at all three FindEffect sites (scripted accessor sweep; single sites 301..331).
static inline int NearGroup488930(RGE_Unit_Group* t) { return t->nearest_B8->group_id_78; }
// 2026-12-21 wave 5 (295 -> 287): `nx->field_1c = 2;` before `ORD->next_04 = 0;` (statement swap sweep).
// 2026-12-21 wave 6 (287 -> 254): `Vector3 h;` declared at function scope (block-scope hoist sweep, 278)
// and the permuter's `tmp1` copy for d6 dropped (254; the hoisted tmp1 also gave 254): h and d no
// longer share a frame slot. Dropping fp1 is still worse (408).
// 2026-12-21 wave 6 (254 -> 248): `self2 = nearest_B8->id_04` read before the FindEffect call, as the
// original does (it stores the id to [esp+0x98] before the push). Swap-sweep hits that reverse the
// original's call order (Inc/field_B4, fail_ret0's Reset/slot_31: 247/249) rejected.
// 2026-12-21 wave 6 (248 -> 224): path->count_0c (two sites) and path->flags_20 (two sites) read through inline
// accessors (accgreedy).
static inline int PathCount488930(TUGPath_488930* p) { return p->count_0c; }
static inline TFlags20 PathFlags488930(TUGPath_488930* p) { return p->flags_20; }
WIP_FUNC(0x488930)
int RGE_Unit_Group::M_488930(int a, int b)
{
    Vector3 h;
    TUGOrder* o = ORD;
    if (!o)
        goto ret0;
    if (o->timer_28 > 0.0f) {
        ORD->timer_28 = o->timer_28 - World()->DeltaSec_5EB2F0();
        if (ORD->timer_28 > 0.0f) {
            slot_31();              // own copy: its rr pick lines up the loop's registers
            return 0;
        }
        ORD->timer_28 = 0;
    }
    int iter;
    iter = 0;
    TUGPath_488930* path;
    Vector3 dir;
    while (1) {
        if (++iter > 20)
            goto ret0;
        path = (TUGPath_488930*)ORD->path_10;
        if (!path) {
            path = (TUGPath_488930*)World()->FindPath_5EACB0(ORD->path_id_14);
            if (!path)
                goto ret0;
            ORD->path_10 = path;
        }
        float tdist = 3.402823466e+38F;
        RGE_Action_Object* target = 0;
        if (ORD->target_24 > -1) {
            target = World()->GetObject_5EA420(ORD->target_24);
            if (target)
                tdist = target->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]);
        }
        int last = (ORD->flags_30 & g_621884) > 0;
        if ((g_62187c & ORD->flags_30) > 0) {
            if ((g_621880 & ORD->flags_30) > 0) {
                if (PathCount488930(path) > ORD->field_18)
                    SetGoal_08(path->At_4A6EE0(ORD->field_18));
                ORD->SetCategory_4A6B90(1, 0);
            }
            ORD->SetCategory_4A6B90(0, 0);
            ORD->field_18++;
            if (!((g_62187c & path->flags_20.v) > 0)) {
                Vector3 d;
                d = POS - path->At_4A6EE0(ORD->field_18 - 1);
                float dist = d.Magnitude();
                float r;
                if (target) {
                    TUGOrder* o2 = ORD;
                    r = target->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]) - o2->range_20 - 0.1f;
                    if ((g_621884 & o2->flags_30) > 0) {
                        r = 0;
                        o2->SetCategory_4A6B90(2, 0);
                    }
                } else {
                    r = dist - ORD->range_20 - 0.1f;
                }
                if (ORD->field_18 >= path->count_0c) {
                    if (r < 1e-7f)
                        ORD->field_1c = 4;
                    else if (!target && r < 1.0f && ORD->kind_0c != 0)
                        ORD->field_1c = 4;
                    else if (dist < 1e-7f)
                        ORD->field_1c = 4;
                    else {
                        ORD->field_18--;
                        ORD->field_1c = 2;
                    }
                } else if (ORD->kind_0c > 0)
                    ORD->field_1c = 2;
            } else {
                ORD->field_18 = path->M_4A7140(ORD->field_18 - 1, 1);
                ORD->field_1c = 2;
            }
        }
        if (4 == ORD->field_1c || ORD->field_1c == 5) {
            Reached_8C(&path->At_4A6EE0(PathCount488930(path) - 1));
            TUGOrder* nx = ORD->next_04;
            if (!nx)
                goto reset_ret1;
            if (ORD->link_08 == 1 || last == 1) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->SetCategory_4A6B90(0, 1);
                continue;
            }
            if (ORD->link_08 == 2) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->field_1c = 2;
                TPtList_4A6E60* p = ORD->path_10;
                if (p && (g_62187c & p->flags_20.v) > 0)
                    ORD->field_18 = p->M_4A7140(ORD->field_18, 1);
                continue;
            }
            if (ORD->link_08 == 3) {
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                nx->field_1c = 2;
                continue;
            }
        }
        if (ORD->field_1c == 2) {
            int* fp1 = &ORD->kind_0c;
            RGE_Player* player = nearest_B8->owner_0c;
            if (a == 1 && !player->M_4AB200(field_B4)) {
                slot_31();
                field_B4++;
                return 0;
            }
            player->Inc_4AB240();
            field_B4 = 0;
            TPtList_4A6E60* lp = ORD->LastPath_4A6A10();
            if (!lp)
                lp = (TPtList_4A6E60*)World()->FindPath_5EACB0(ORD->PathId_4A69F0());
            if (!lp || !((g_62187c & lp->flags_20.v) > 0)) {
                if (ORD->Retry_4A6A90(1) <= 0) {
                    ORD->Fail_4A6B70();
                    ORD->Reset_4A6990();
                    slot_31();
                    return 0;
                }
            }
            TUGOrder* no = new TUGOrder;
            if (!no)
                goto fail_ret0;
            TUGPath_488930* np = (TUGPath_488930*)World()->AddPath_5EACE0();
            if (!np) {
                delete no;
                ORD->Fail_4A6B70();
                ORD->Reset_4A6990();
                slot_31();
                return 0;
            }
            int ok = 0;
            int quad = 0;
            Vector3 d2;
            d2 = path->At_4A6EE0(ORD->field_18) - POS;
            float dist2 = (float)sqrt(d2.x * d2.x + d2.z * d2.z);
            if ((*fp1) == 2 && g_64d4e0 == 1 && dist2 > 5.0f) {
                C_cluster_483790* pf = ((TUGObj74_46FE80*)World()->obj_74)->Find_487370(nearest_B8->master_08);
                if (pf) {
                    float tr = 0;
                    if (ORD->target_24 != -1) {
                        RGE_Action_Object* t = World()->GetObject_5EA420(ORD->target_24);
                        if (t)
                            tr = t->master_08->radius_x_34;
                    }
                    int res = (unsigned char)pf->FindPath_483F00((C_cluster_483790_Path*)np, pos_04[0], pos_04[2],
                                                                 path->At_4A6EE0(ORD->field_18).x,
                                                                 path->At_4A6EE0(ORD->field_18).z,
                                                                 tr + nearest_B8->master_08->radius_x_34,
                                                                 ORD->range_20, (int)nearest_B8->owner_0c, 0, 0);
                    if (res != 3 && res != 4 && res != 0) {
                        quad = 1;
                        ok = 1;
                        Smooth_48BD90(nearest_B8, np);
                    }
                } else {
                    np->PushFrontV_4A6F50(POS);
                    np->AppendV_4A6FF0(path->At_4A6EE0(ORD->field_18));
                    quad = 1;
                    ok = 1;
                }
                np->ComputeLength_4A70C0();
                np->field_1c = World()->world_time_10;
                if (ok && np->count_0c > 2)
                    goto have;
            }
            if (g_64d4dc == 1 && dist2 <= 10.0f) {
                quad = 0;
                np->count_0c = 0;
                int self = nearest_B8->id_04;
                TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
                int res;
                RGE_Game_World* w = World();
                if (grp) {
                    int n = grp->count_d0;
                    int* ids = grp->ids_d8;
                    res = sub_4A7720(POS, &path->At_4A6EE0(ORD->field_18), nearest_B8->master_08->radius_x_34,
                                     ORD->range_20, ORD->target_24, ids, n, 0, 0, np,
                                     w->tbl_60[nearest_B8->master_08->terrain_table_6E], 0,
                                     player->player_id);
                } else {
                    res = sub_4A7720(POS, &path->At_4A6EE0(ORD->field_18), nearest_B8->master_08->radius_x_34,
                                     ORD->range_20, ORD->target_24, &self, 1, 0, 0, np,
                                     w->tbl_60[nearest_B8->master_08->terrain_table_6E], 0,
                                     player->player_id);
                }

                np->ComputeLength_4A70C0();
                np->field_1c = player->world_8c->world_time_10;
                if (res != 3 && res != 4 && np->length_18 > 1e-7f) {
                    ok = 1;
                    goto check;
                }
            }
        have:
            if (!ok) {
                if (dist2 < 1.0f || tdist < 1.0f) {
                    int self2 = nearest_B8->id_04;
                    TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
                    if (grp) {
                        int n = grp->count_d0;
                        int* ids = grp->ids_d8;
                        Scan_48BAF0(nearest_B8, POS, path->At_4A6EE0(ORD->field_18), ids, n, 1, 1.0f);
                    } else
                        Scan_48BAF0(nearest_B8, POS, path->At_4A6EE0(ORD->field_18), &self2, 1, 1, 1.0f);
                    if (g_66e3f4 == 0) {
                        np->count_0c = 0;
                        np->PushFrontV_4A6F50(POS);
                        np->AppendV_4A6FF0(path->At_4A6EE0(ORD->field_18));
                        np->field_1c = World()->world_time_10;
                        np->ComputeLength_4A70C0();
                        ok = 1;
                        goto check;
                    }
                }
                goto tile;
            }
        check:
            if (np->count_0c >= 2 && np->length_18 >= 0.01f)
                goto done;
        tile:
            if (g_64d4e4 == 1) {
                np->count_0c = 0;
                ok = g_66fa50.Find_4A83B0((int)pos_04[0], (int)pos_04[2],
                                          (int)path->At_4A6EE0(ORD->field_18).x,
                                          (int)path->At_4A6EE0(ORD->field_18).z, nearest_B8,
                                          ORD->range_20, ORD->target_24, 0, -1, -1, np, 0);
                np->field_1c = player->world_8c->world_time_10;
                np->ComputeLength_4A70C0();
                if (np->length_18 < 1e-7f)
                    ok = 0;
                else {
                    Vector3 d3;
                    d3 = path->At_4A6EE0(ORD->field_18) - np->At_4A6EE0(np->count_0c - 1);
                    if ((float)sqrt(d3.x * d3.x + (Z488930(d3) * Z488930(d3))) > (float)sqrt(Z488930(d2) * Z488930(d2) + d2.x * d2.x)) {
                        np->count_0c = 0;
                        np->length_18 = 0;
                    }
                }
            }
        done:
            if (np->count_0c <= 1) {
                delete no;
                World()->RemovePath_5EAD90((TWorldPath*)np);
                if (ok == 1) {
                    if (!((g_62187c & PathFlags488930(path).v) > 0)) {
                        slot_31();
                        ORD->Reset_4A6990();
                        return 1;
                    }
                    ORD->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (ORD->field_18 < path->count_0c - 1) {
                    ORD->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (ORD->Retry_4A6A90(0) > 0) {
                    slot_31();
                    return 0;
                }
                if ((g_62187c & path->flags_20.v) > 0) {
                    ORD->timer_28 = 0.5f;
                    return 0;
                }
                if ((*fp1) >= 2 || ORD->HasMoreSteps_4A6A50() != 1)
                    goto fail_ret0;
                ORD->field_1c = 5;
                continue;
            }
            ORD->field_1c = 0;
            ORD->field_2c = 10;
            if ((*fp1) == 2 && quad == 1) {
                no->SetPath_4A6AC0(np, ORD->range_20, ORD->target_24);
                if (ok == 1)
                    no->Link_4A6B50(ORD, 1);
                else
                    no->Link_4A6B50(ORD, 2);
                no->kind_0c = 1;
                no->range_20 = ORD->range_20;
                no->target_24 = ORD->target_24;
                orders_A8 = (C_cluster_4A6990*)no;
                path = np;
                if (g_64d4dc == 1 || g_64d4e4 == 1)
                    continue;
            } else {
                no->SetPathOnly_4A6B10(np);
                if (ok == 1)
                    no->Link_4A6B50(ORD, 1);
                else
                    no->Link_4A6B50(ORD, 2);
                no->kind_0c = 0;
                no->range_20 = ORD->range_20;
                no->target_24 = ORD->target_24;
                path = np;
                orders_A8 = (C_cluster_4A6990*)no;
            }
        }
        Vector3 d5;
        d5 = POS - path->At_4A6EE0(ORD->field_18);
        if ((float)sqrt(d5.x * d5.x + (Z488930(d5) * Z488930(d5))) < 1e-7f) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
            continue;
        }
        ((C_cluster_489C60*)this)->Dir_489CD0(&POS, &path->At_4A6EE0(ORD->field_18), &dir);
        Vector3 next;
        next = ((C_cluster_489C60*)this)->Advance_489C60(&POS, &dir, World()->DeltaSec_5EB2F0());
        int side = ((C_cluster_489C60*)this)->Side_489DD0(&path->At_4A6EE0(ORD->field_18), &POS, &next, b);
        if (side == 2) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
            continue;
        }
        if (side == 1) {
            ORD->SetCategory_4A6B90(1, 1);
            ORD->SetCategory_4A6B90(0, 1);
        }
        Clear_48BD10();
        AddExclude_48BD20(nearest_B8);
        TUGGroup_488930* grp = (TUGGroup_488930*)World()->FindEffect_5EB0F0(NearGroup488930(this));
        if (grp) {
            int* ids = grp->ids_d8;
            for (int i = 0; i < grp->count_d0; i++)
                AddExclude_48BD20(World()->GetObject_5EA420(ids[i]));
        }
        Scan_48BAF0(nearest_B8, POS, next, g_66dfe4, g_66e3fc, 0, 1.0f);
        if (g_66e3f4 > 0) {
            int hitTarget = 0;
            int blocked = 0;
            for (int k = 0; k < g_66e3f4; k++) {
                if (g_66e380[k]->obj_08) {
                    RGE_Action_Object* u = World()->GetObject_5EA420(g_66e380[k]->obj_08->id_04);
                    if (u && path->FindIndex_4A7240(u->id_04) != 1) {
                        TPtList_4A6E60* lp = ORD->LastPath_4A6A10();
                        if (!lp || lp->FindIndex_4A7240(u->id_04) != 1) {
                            if (ORD->target_24 >= 0 && u->id_04 == ORD->target_24)
                                hitTarget = 1;
                            unsigned t = path->field_1c;
                            if (t < (unsigned)u->MoveTime_407CF0())
                                ++blocked;
                        }
                    }
                }
            }
            if (g_66e3f4 == 1 && hitTarget == 1) {
                ORD->SetCategory_4A6B90(0, 1);
                ORD->SetCategory_4A6B90(2, 1);
                continue;
            }
            if (blocked > 0) {
                TUGOrder* nx = ORD->next_04;
                if (!nx)
                    goto reset_ret1;
                nx->field_1c = 2;
                ORD->next_04 = 0;
                delete ORD;
                orders_A8 = (C_cluster_4A6990*)nx;
                continue;
            }
        }
        if (target) {
            RGE_Action_Object* t = World()->GetObject_5EA420(ORD->target_24);
            TUGOrder* o3 = ORD;
            if (fabs(t->Dist_52B510(pos_04[0], pos_04[2], pos_04[1]) - o3->range_20) < g_61c590) {
                o3->SetCategory_4A6B90(0, 1);

                continue;
            }
        } else if (!((g_62187c & PathFlags488930(path).v) > 0) && ORD->range_20 > 0.1f) {
            TUGPath_488930* lp = (TUGPath_488930*)ORD->LastPath_4A6A10();
            if (lp) {
                Vector3 d6;
                d6 = POS - lp->At_4A6EE0(lp->count_0c - 1);
                if (Mag488930(d6) - ORD->range_20 < 1e-7f) {
                    ORD->Reset_4A6990();
                    slot_31();
                    return 1;
                }
            }
        }
        break;
    }
    {
        h = dir_10;
        h.y = 0.0f;
        float m = (float)sqrt(h.x * h.x + h.z * h.z);
        h.x /= m;
        h.y /= m;
        h.z = h.z / m;

        float turn = ((C_cluster_489C60*)this)->Turn_489D40(&h, &dir, World()->DeltaSec_5EB2F0(), 1);
        Rotate_48A010(*(int*)&turn);
        Vat_28(*(int*)&path_z_B0);
        return 1;
    }
fail_ret0:
    ORD->Fail_4A6B70();
    ORD->Reset_4A6990();
    slot_31();
ret0:
    return 0;
reset_ret1:
    ORD->Reset_4A6990();
    slot_31();
    return 1;
}
#undef ORD
#undef POS
#endif
