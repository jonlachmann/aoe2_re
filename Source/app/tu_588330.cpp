// tu_588330.cpp: TU248 of the original link order (0x588330-0x5888D0), medium confidence; name: placeholder.
// Classes: vt:0x62A628
// Assembled by Scripts/tu_move.py from Source/app/C_vt62A628.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt62A628.cpp
#include "ptrint.h"
#include "C_vt62A628.hpp"
#include "C_vt61D890.hpp"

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
    C_vt62A628_588330(PTRINT a, int b);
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

#endif

#ifndef MATCHED_NATIVE
// 0x588330 — C_vt62A628 constructor: 32-entry type table.
MATCH_FUNC(0x588330)
C_vt62A628_588330::C_vt62A628_588330(PTRINT a, int b) : C_cluster_411D20(a, b)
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
#endif

#ifndef MATCHED_NATIVE
// 0x588560: slot 53 (notify): 0x1FC keeps the order while the target stands on terrain 0xF, 0x1F9-0x1FB unless the
// order matches, 0x258 records the caller, the listed types are ignored, every other type drops the order. Always 2.
// 2026-12-23 wave 11: MATCH (29 -> 0). The 0x1F9-0x1FB test is two ifs, each with its own reset copy (`if (f28 != -1
// && f30 + 100 == f28) {reset} if (f28 == -1 && f30 == p1) {reset}`); the six copies cross-jump into one, and their
// gone vptr picks give the condition blocks' registers. The first copy breaks, the second returns.
MATCH_FUNC(0x588560)
int C_vt62A628_588330::Notify_588560(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1fc: {
        RGE_Action_Object* o = field_04->owner_0c->world_8c->GetObject_5EA420(field_34);
        if (o != 0) {
            int x = (int)o->world_x_38;
            if (((VisGrid*)field_04->owner_0c->visible_88)->Get_5DDB50(x, (int)o->world_y_3c) == 0xf)
                return 2;
        }
        ((UnitAIModule*)this)->ClearTarget_416D20();
        vslot_54(1);
        V_1C(n);
        return 2;
    }
    case 0x1fa:
        if (field_28 != -1 && field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
            vslot_54(1);
            V_1C(n);
            break;
        }
        if (field_28 == -1 && field_30 == n->p1_c) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
            vslot_54(1);
            V_1C(n);
            return 2;
        }
        return 2;
    case 0x1f9:
        if (field_28 != -1 && field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
            vslot_54(1);
            V_1C(n);
            break;
        }
        if (field_28 == -1 && field_30 == n->p1_c) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
            vslot_54(1);
            V_1C(n);
            return 2;
        }
        return 2;
    case 0x1fb:
        if (field_28 != -1 && field_30 + 100 == field_28) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
            vslot_54(1);
            V_1C(n);
            break;
        }
        if (field_28 == -1 && field_30 == n->p1_c) {
            ((UnitAIModule*)this)->ClearTarget_416D20();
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
        ((UnitAIModule*)this)->ClearTarget_416D20();
        vslot_54(1);
        V_1C(n);
        return 2;
    }
    return 2;
}
#endif

#ifndef MATCHED_NATIVE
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
    RGE_Action_Object* o = field_04->owner_0c->world_8c->GetObject_5EA420(r);
    if (o != 0 && field_04->owner_0c != o->owner_0c) {
        field_04->ChangeOwner_408960(o->owner_0c);
        return 6;
    }
    return 5;
}
#endif

#ifndef MATCHED_NATIVE
// 0x588890 — slot +0xDC: slot +0xD8 with 1; only result 6 resets the timer,
// calls slot +0x54 and clears +0x134 (returning 10), else 9.
MATCH_FUNC(0x588890)
int C_vt62A628::M_588890()
{
    if (M_588830(1) == 6) {
        ((UnitAIModule*)this)->ClearTarget_416D20();
        V_54(1);
        field_134 = 0;
        return 10;
    }
    return 9;
}
#endif
