#include "ptrint.h"
#include "C_vt61C800.hpp"
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"

// 0x4039B0 — two-argument constructor wrapper with type word 4.
extern char g_vt_61C800f;

#include "globals.hpp"


MATCH_FUNC(0x4039B0)
RGE_Action_Explore* RGE_Action_Explore::Init_4039B0(int a1, PTRINT a2)
{
    Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C800f;
    this->actionType_04 = 4;
    return this;
}

MATCH_FUNC(0x4039E0)
RGE_Action_Explore* RGE_Action_Explore::Init_4039E0(PTRINT a1, PTRINT a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (RGE_Task*)a2;
    *(void**)this = &g_vt_61C800f;
    this->actionType_04 = 4;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

MATCH_FUNC(0x403A20)
void RGE_Action_Explore::M_403A20(int unused)
{
    (void)unused;
    if (*(int*)&this->targetX_20 == (int)0xbf800000)
        SetState_4015F0(3);
    else
        SetState_4015F0(0xb);
}

// 0x403A40 — slot +0x5C (set state): reset the sub-action list, then enter
// the state (11 = start a move to +0x20..+0x28; 13 = move failed).
// 2026-12-23 wave 11 (8 -> 0, joint grid search over case order, exits, own copies and default forms): the default jump
// aims at the first epilogue copy only with the switch in a one-pass do/while, case 11 first, case 3 with its own
// SetGraphic copy and case 2 sharing case 3's exit. No smaller form found (every single step back is 8 again).
MATCH_FUNC(0x403A40)
void RGE_Action_Explore::SetState_403A40(unsigned char s)
{
#ifndef MATCHED_NATIVE
    subActions_34->Clear_4058C0();
    state_0c = s;
    do {
        switch (s) {
        case 11: {
            PTRINT a;
            if (task_30 && ((PTRINT)task_30->moveGfx_34))
                a = ((PTRINT)task_30->moveGfx_34);
            else
                a = ((T61C800Master*)actor_08->master_08)->fc8;
            T61C800Move* m = new T61C800Move(actor_08, targetX_20, targetY_24, targetZ_28, 0, a);
            if (m == 0) {
                SetState_4015F0(0xd);
                return;
            }
            m->SetByte_409E10(1);
            subActions_34->Prepend_405F00(m);
            return;
        }
        case 1:
        case 13:
        case 14:
            actor_08->SetGraphic_52A380(((T61C800Master*)actor_08->master_08)->f18);
            return;
        case 3:
            actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x25d, 0, 0);
            actor_08->SetGraphic_52A380(((T61C800Master*)actor_08->master_08)->f18);
        done:
            break;
        case 2:
            actor_08->SetGraphic_52A380(((T61C800Master*)actor_08->master_08)->f18);
            SetTarget_402960(0);
            SetTarget2_409B50(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            goto done;
        }
    } while (0);
#endif
}

// 0x403BD0 — slot +0x28 (update). Case 13 re-reads unit_08 for every use (no
// cached local): that gives the original's dead spill slot (Scripts/permute.py).
MATCH_FUNC(0x403BD0)
char RGE_Action_Explore::Update_403BD0()
{
#ifndef MATCHED_NATIVE
    switch (state_0c) {
    case 13: {
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, ((T61C800Sub*)actor_08->GetAI_52BDA0())->Get_5BF820(), 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    case 11:
        switch (subActions_34->Status_10()) {
        case 4:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            return 0;
        case 1:
        case 2:
        case 3:
        case 5:
            SetState_4015F0(3);
            break;
        }
        break;
    case 1:
        return 1;
    }
#endif
    return 0;
}

MATCH_FUNC(0x403C90)
int RGE_Action_Explore::M_403C90(void* target, float a1, float a2, float a3)
{
    (void)target;
    if (a1 >= g_flt_0_61c584 && a2 >= g_flt_0_61c584)
    {
        this->targetX_20 = a1;
        this->targetY_24 = a2;
        this->targetZ_28 = a3;
        SetState_4015F0(0xb);
    }
    else
        SetState_4015F0(3);
    return 1;
}
