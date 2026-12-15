#include "C_vt61C800.hpp"
#include "app/Tc4095A0.hpp"

// 0x4039B0 — two-argument constructor wrapper with type word 4.
extern char g_vt_61C800f;
class Sc4039B0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc4039B0* Init_4039B0(int a1, int a2);
};
MATCH_FUNC(0x4039B0)
Sc4039B0* Sc4039B0::Init_4039B0(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C800f;
    this->type_04 = 4;
    return this;
}

extern void __stdcall sub_409600(int a1, int a2);
// 0x4039E0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C800f;
class Sc4039E0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc4039E0* Init_4039E0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4039E0)
Sc4039E0* Sc4039E0::Init_4039E0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C800f;
    this->type_04 = 4;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

extern float g_61c584;
MATCH_FUNC(0x403C90)
int C_vt61C800::M_403C90(float unused, float a1, float a2, float a3)
{
    (void)unused;
    if (a1 >= g_61c584 && a2 >= g_61c584)
    {
        this->field_20 = a1;
        this->field_24 = a2;
        this->field_28 = a3;
        Vat_5C(0xb);
    }
    else
        Vat_5C(3);
    return 1;
}

MATCH_FUNC(0x403A20)
void C_vt61C800::M_403A20(int unused)
{
    (void)unused;
    if (*(int*)((char*)this + 0x20) == (int)0xbf800000)
        Vat_5C(3);
    else
        Vat_5C(0xb);
}

// 0x403A40 — slot +0x5C (set state): reset the sub-action list, then enter
// the state (11 = start a move to +0x20..+0x28; 13 = move failed).
// WIP: only the default jump differs: the original's out-of-range/default
// target is the epilogue after case 1 (short ja), ours the final one (near ja,
// +4 bytes). Tried break vs return in cases 2/11, explicit default: return.
// Sweep 2: permuter (safe) no gain; case-1 group `return` + case-11 `break`,
// `default: break;` after case 14, case 11 before case 2 (worse): no change.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W4: case-1 group moved last (much worse), `default: return;` first, case-1
// `return` + trailing return: all keep default -> final epilogue.
// W5: jump tables re-checked (logic OK). Also tried: case 11 `break` + `return`
// after the switch, `default: break/return` right after the case-1 group, and
// case 11 as `break` with its body after the switch: VC6 always aims default at
// the canonical (last, interleaved) exit; the original's default is the copy.
// Brute force of break/return at all 4 exits x {none, default: break/return}
// (72 forms, the fix that matched 0x403250): every form gives the same diff.
WIP_FUNC(0x403A40)
void C_vt61C800::SetState_403A40(unsigned char s)
{
#ifndef MATCHED_NATIVE
    list_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        unit_08->M_170(unit_08->id_04, unit_08->id_04, 0x202, 0x25d, 0, 0);
    case 1:
    case 13:
    case 14:
        unit_08->M_40(unit_08->master_08->f18);
        break;
    case 2:
        unit_08->M_40(unit_08->master_08->f18);
        M_54(0);
        M_58(0);
        field_20 = -1.0f;
        field_24 = -1.0f;
        field_28 = -1.0f;
        return;
    case 11: {
        int a;
        if (target_30 && target_30->f34)
            a = target_30->f34;
        else
            a = unit_08->master_08->fc8;
        T61C800Move* m = new T61C800Move(unit_08, field_20, field_24, field_28, 0, a);
        if (m == 0) {
            Vat_5C(0xd);
            return;
        }
        m->M_409E10(1);
        list_34->M_405F00(m);
        return;
    }
    }
#endif
}

// 0x403BD0 — slot +0x28 (update). Case 13 re-reads unit_08 for every use (no
// cached local): that gives the original's dead spill slot (Scripts/permute.py).
MATCH_FUNC(0x403BD0)
char C_vt61C800::Update_403BD0()
{
#ifndef MATCHED_NATIVE
    switch (state_0c) {
    case 13: {
        unit_08->M_170(unit_08->id_04, unit_08->id_04, 0x1f9, unit_08->Get_52BDA0()->Get_5BF820(), 0, 0);
        Vat_5C(2);
        return 3;
    }
    case 11:
        switch (list_34->State_10()) {
        case 4:
            M_54(0);
            Vat_5C(0xb);
            return 0;
        case 1:
        case 2:
        case 3:
        case 5:
            Vat_5C(3);
            break;
        }
        break;
    case 1:
        return 1;
    }
#endif
    return 0;
}
