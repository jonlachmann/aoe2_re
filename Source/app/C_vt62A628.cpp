#include "C_vt62A628.hpp"
#include "C_vt61D890.hpp"

// 0x416D20 / 0x416D50 — unit-AI (UnitAIModule) target snapshot/reset and set.
MATCH_FUNC(0x416D20)
void UnitAIModule::F_416D20()
{
    if (target_34 == -1)
        return;
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = -1;
    targetType_38 = -1;
    tx_3c = -1.0f;
    ty_40 = -1.0f;
    tz_44 = -1.0f;
}

// Snapshot the current target, then aim at object `id` at (x, y, z); the
// +0x38 slot takes the object's master type word when it exists.
MATCH_FUNC(0x416D50)
void UnitAIModule::F_416D50(int id, float x, float y, float z)
{
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = id;
    tx_3c = x;
    ty_40 = y;
    tz_44 = z;
    O416D50* o = ((O416D50*)((RGE_Static_Object*)unit_04)->owner_0c->world_8c->GetObject_5EA420(id));
    if (o != 0)
        targetType_38 = o->master_08->field_16;
}
#include "../sim/C_cluster_411D20.hpp"
#include "../sim/S62AExpert.hpp"
#include "C_vt61D890.hpp"

// C_vt62A628 — AI expert-family class (vtable 0x62A628, base C_cluster_411D20).

#ifndef MATCHED_NATIVE
// VC6-only vtable view of the +0x04 unit object: slot +0x4C takes one
// pointer. (The native build omits these slot bodies like the ctor.)
#include "app/C_vt61CE24.hpp"   // folded: SGHit_4E43A0, VtU588830

class C_vt62A628_588330 : public C_cluster_411D20 {
public:
    C_vt62A628_588330(int a, int b);
    virtual void vslot_00();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual void vslot_3();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void V_1C(S62ANote* n);      // slot +0x1C
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual int vslot_3C(int a, int b, int c, int d, int e, int* f);   // slot +0x3C
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual int vslot_54(int a);         // slot +0x54
    virtual void vslot_22();
    virtual void vslot_23();
    virtual void vslot_24();
    virtual void vslot_25();
    virtual void vslot_26();
    virtual void vslot_27();
    virtual void vslot_28();
    virtual void vslot_29();
    virtual void vslot_30();
    virtual void vslot_31();
    virtual void vslot_32();
    virtual void vslot_33();
    virtual void vslot_34();
    virtual void vslot_35();
    virtual void vslot_36();
    virtual void vslot_37();
    virtual void vslot_38();
    virtual void vslot_39();
    virtual void vslot_40();
    virtual void vslot_41();
    virtual void vslot_42();
    virtual void vslot_43();
    virtual void vslot_44();
    virtual void vslot_45();
    virtual void vslot_46();
    virtual void vslot_47();
    virtual void vslot_48();
    virtual void vslot_49();
    virtual void vslot_50();
    virtual void vslot_51();
    virtual void vslot_52();
    virtual void vslot_53();
    virtual int M_588830(int a1);        // slot +0xD8 (body: C_vt62A628::M_588830)
    virtual int M_588890();              // slot +0xDC (body: C_vt62A628::M_588890)
    int Notify_588560(S62ANote* n, unsigned long t);   // slot 53
};

// 0x4174A0 — method_001: store the stance byte and the unit's x/y as the
// +0x16C/+0x170 floats, then on stance 3 with either of the two town
// coordinates call slot +0x54(1) and reset the snapshot.
MATCH_FUNC(0x4174A0)
void UnitAIModule::SetStance_4174A0(char a1)
{
    stance_169 = a1;
    RGE_Action_Object* u = unit_04;
    hx_16c = u->world_x_38;
    hy_170 = u->world_y_3c;
    if (a1 == 3 && (order_28 == 0x2bc || action_30 == 0x258)) {
        V_54(1);
        F_416D20();
    }
}

// 0x588330 — C_vt62A628 constructor: 32-entry type table.
MATCH_FUNC(0x588330)
C_vt62A628_588330::C_vt62A628_588330(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x20;
    types_160 = new int[0x20];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 4;
        types_160[2] = 0x1a;
        types_160[3] = 0x18;
        types_160[4] = 6;
        types_160[5] = 0x23;
        types_160[6] = 0x19;
        types_160[7] = 0x11;
        types_160[8] = 0xc;
        types_160[9] = 0x17;
        types_160[10] = 0x24;
        types_160[11] = 0x1c;
        types_160[12] = 0x12;
        types_160[13] = 0xd;
        types_160[14] = 0x16;
        types_160[15] = 0x14;
        types_160[16] = 2;
        types_160[17] = 0x15;
        types_160[18] = 0x2c;
        types_160[19] = 0x2e;
        types_160[20] = 0x2b;
        types_160[21] = 0x2d;
        types_160[22] = 0x2f;
        types_160[23] = 0x32;
        types_160[24] = 0x33;
        types_160[25] = 0x35;
        types_160[26] = 0x36;
        types_160[27] = 0x37;
        types_160[28] = 0x38;
        types_160[29] = 0x39;
        types_160[30] = 0x13;
        types_160[31] = 0x3b;
    }
    f169 = 0;
    period_13c = 0x1388;
    ResetTimer_416E60();
}

// 0x588560 — slot 53 (notify): 0x1FC keeps the order while the target
// stands on terrain 0xF, 0x1F9-0x1FB while the order still matches; 0x258
// records the caller; the listed ignorable types return 2 at once; every
// other type drops the order (0x416D20, slot +0x54, slot +0x1C). Always 2.
// WIP: case logic and jump table right; VC6 merges our two identical reset
// blocks (after 0x1FB and default) into one, the original keeps both (with
// rotated registers) and its own 0x1FB tail; tried break/goto/inline shapes.
// W7: original layout (jump table decoded): bodies 0x1FC, 0x1FA, 0x1F9, 0x1FB
// + reset (own epilogue), 0x258, default reset copy falling into one shared
// `return 2` that the 0x1FC/0x1F9/0x1FA/0x1FB no-reset exits also jump to; the
// two reset copies differ only in the vptr registers (edx/eax vs eax/edx). A
// break-to-shared-return rewrite still merges default into reset (280 lines).
// W11: explicit reset copies in every case (168 -> 145): the 0x1FC copy now
// gets the original's edx/eax vptr order, but the 0x1FA/0x1F9/0x1FB copies get
// eax/edx and merge into default. ralog -l: the shared X block (f30 == p1)
// picks edx where the original picks ecx, i.e. one rr pick short between the
// f30+100 test and X. Tried: breaks to the shared return (150), swapped
// disjuncts, p1 == f30 order: no change.
// WIP: 134 instructions differ, blk 29 (was 92 instr/blk 40; blk-near: ternary split of repeated match condition). Left: register/scheduling differences.
// blk-near 2026-12-18: 6 tries + guided_search baseline 40 -> 40, kept own improvement to blk 29, no drop.
// Tried default reset outside switch + ignored cases return2 (40), scoped self alias default reset (40),
// explicit base cast V_1C err, default reset break into trailing return2 (42), ignored cases return2 + drop trailing return2 (40),
// scoped nn alias default V_1C (40), ternary split of repeated match condition (40 -> 29 blk, 134 instr);
// guided_search baseline 40 -> 40; guided_search improved base 29 -> 29.
// logic-check 2026-12-16: imms 0/2 = codegen: +0x50505/+0x5050505 are our switch byte-index table disassembled past the body end (original catalog size excludes its tables); case mapping unchanged
// WIP 2026-12-17 (Scripts/guided_search.py) blk 61 -> 40: the y coordinate converted inline in the Get_5DDB50 call (no `y` local).
// 2026-12-20: the original's condition blocks read as `(f28 != -1 && f30 + 100 == f28) || (f28 == -1
// && f30 == p1)` (A: f28==-1 -> D; B: f30+100==f28 -> reset; C: re-test -1; D: f30 == p1), the
// three cases cross-jumped (1FA's tail into 1F9's, 1FB's B inverted falling into the one reset
// copy). A `goto reset` form (reset label after 1FB's `if (!C) break;`, default keeps its own copy)
// reproduces those blocks exactly but merges default into reset (both pick eax/edx; the original's
// reset needs the rr cursor one pick earlier, edx/eax) and swaps o/n (edi/ebx): 63. Explicit copies
// with this spelling: 48; `(f28 == -1 && ..) || (f28 != -1 && ..)`: 28; 48 inversion combos same.
// 2026-12-21: jump table decoded: index = ascending case value (0 = ignored list, 1 = 1F9, 2 = 1FA,
// 3 = 1FB, 4 = 1FC, 5 = 258, 6 = default); body order 1FC, 1FA, 1F9 (+B/C/D), 1FB, reset, 258,
// default copy, ret 2. Scripted 32 forms (cond || vs ternary, break/return 2 in the cases, the
// ignored list and 1FC's 0xF exit, default break/return): the `||` spelling with explicit per-case
// resets and breaks reproduces the condition blocks but the case copies pick eax/edx (1FC's copy
// edx/eax), so they don't merge; pickwhatif on that form: no shift matches (best 90 flat).
// 2026-12-21 wave 4: one shared reset after the switch (cases break into it, default break / own copy / none,
// both condition spellings): 58-88 (flat 108 best vs 134).
WIP_FUNC(0x588560)
int C_vt62A628_588330::Notify_588560(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1fc: {
        RGE_Action_Object* o = field_04->owner_0c->world_8c->GetObject_5EA420(field_34);
        if (o != 0) {
            int x = (int)o->world_x_38;
            if (((S62AMap*)field_04->owner_0c->visible_88)->Get_5DDB50(x, (int)o->world_y_3c) == 0xf)
                return 2;
        }
        ((UnitAIModule*)this)->F_416D20();
        vslot_54(1);
        V_1C(n);
        return 2;
    }
    case 0x1fa:
        if (field_28 == -1 ? field_30 == n->p1_c : field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->F_416D20();
            vslot_54(1);
            V_1C(n);
            return 2;
        }
        return 2;
    case 0x1f9:
        if (field_28 == -1 ? field_30 == n->p1_c : field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->F_416D20();
            vslot_54(1);
            V_1C(n);
            return 2;
        }
        return 2;
    case 0x1fb:
        if (field_28 == -1 ? field_30 == n->p1_c : field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->F_416D20();
            vslot_54(1);
            V_1C(n);
            return 2;
        }
        return 2;
    case 0x258:
        ((UnitAIModule*)(void*)this)->AddUnique(n->caller_0);
        field_04->SetByte_52BC90(1);
        return 2;
    case 0x1f4: case 0x1f6: case 0x1f7: case 0x1f8: case 0x1fd: case 0x1fe: case 0x1ff:
    case 0x200: case 0x202: case 0x203: case 0x20b: case 0x20f: case 0x259: case 0x25a:
    case 0x25b: case 0x25c: case 0x25d: case 0x25e: case 0x25f: case 0x260: case 0x261:
    case 0x262: case 0x265: case 0x266: case 0x267: case 0x268: case 0x269: case 0x278:
    case 0x2bb:
        break;
    default:
        ((UnitAIModule*)this)->F_416D20();
        vslot_54(1);
        V_1C(n);
        return 2;
    }
    return 2;
}

// 0x588830 — slot +0xD8: six-arg vtable query (-1,-1,-1,-1,-1,0); return 6
// when the found object's +0x0C differs from the unit's owner, else 5.
MATCH_FUNC(0x588830)
int C_vt62A628::M_588830(int)
{
    int r = V_3C(-1, -1, -1, -1, -1, 0);
    if (g_6642ec > 1) {
        return 5;
    }
    if (r == -1) {
        return 5;
    }
    O416D50* o = ((O416D50*)field_04->owner_0c->world_8c->GetObject_5EA420(r));
    if (o != 0 && field_04->owner_0c != o->field_0c) {
        field_04->ChangeOwner_408960(o->field_0c);
        return 6;
    }
    return 5;
}

// 0x588890 — slot +0xDC: slot +0xD8 with 1; only result 6 resets the timer,
// calls slot +0x54 and clears +0x134 (returning 10), else 9.
MATCH_FUNC(0x588890)
int C_vt62A628::M_588890()
{
    if (M_588830(1) == 6) {
        ((UnitAIModule*)this)->F_416D20();
        V_54(1);
        field_134 = 0;
        return 10;
    }
    return 9;
}
#endif

