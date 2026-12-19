// C_vt61C71C — unit action, vtable 0x61C71C (base action 0x409600, slot 7 = 0x402EC0). Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the base-action fields (0x04..0x3D) are modelled from 0x402F50.
#pragma once

#include "Function.hpp"

class C_vt61CE24;
class C_vt61CAB4;

// +0x30 parameter record: +0x24 work range, +0x34 move parameter.
struct D61C71C {
    char pad_00[0x24];
    float range_24;               // +0x24
    char pad_28[0x34 - 0x28];
    int field_34;                 // +0x34
};

class C_vt61C71C {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void M_402EC0(char a1);   // slot +0x1C (0x402EC0)
    virtual void Vt_8();
    virtual void Vt_9();
    virtual char Update_403250();     // slot +0x28 (0x403250)
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void SetTarget_409AD0(int a1);       // slot +0x54 (0x409AD0)
    virtual void SetTarget2_409B50(C_vt61CE24* t);      // slot +0x58 (0x409B50)
    virtual void SetState_402F50(unsigned char st);   // slot +0x5C

    C_vt61C71C* D_402DF0(int flags);   // 0x402DF0 scalar deleting dtor (slot 0)
    void Dtor_402EB0();              // 0x402EB0 dtor body: vptr 0x61C71C, base dtor 0x409630
    int Complete_403490();               // 0x403490 completion step
    int TargetPoint_403740(float* x, float* y);   // 0x403740 target point

    short type_04;                // +0x04
    char pad_06[2];
    C_vt61CE24* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    C_vt61CE24* target_10;           // +0x10
    char pad_14[4];
    int target_id_18;             // +0x18 target id
    int target2Id_1C;                 // +0x1C second object id (slot +0x58 clears it)
    float targetX_20;               // +0x20
    float targetY_24;               // +0x24
    float targetZ_28;               // +0x28
    float timer_2C;               // +0x2C
    D61C71C* field_30;            // +0x30
    C_vt61CAB4* subActions_34;          // +0x34
    char pad_38[4];
    unsigned char field_3c;       // +0x3C quiet flag (no 0x1F9/0x1FA notify)
    char pad_3d[3];
    int field_40;                 // +0x40
};
