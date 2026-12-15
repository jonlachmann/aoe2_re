// C_vt61C8E4 — vtable class 0x61C8E4 (skeleton: Source/skeleton/sim/
// C_vt61C8E4_61C8E4.h). This TU carries the 13-byte slot dispatcher 0x54BE10.
// It calls slot +0x5C with argument 2 and returns 1. Type-5 (gather) action on
// the 0x409600 action base (layout of the former view A403FC0).
#pragma once

#include "Function.hpp"

class U403FC0;   // unit / target view (sim/C_vt61C8E4.cpp)
struct D403FC0;  // task record
class V403FC0;   // movement object at +0x34
class C_vt61C8E4 {

public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12();
    virtual void V_34(U403FC0* t, float x, float y, float z);  // +0x34
    virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20();
    virtual void V_54(U403FC0* t);        // +0x54
    virtual void V_58(U403FC0* t);        // +0x58
    virtual void V_5C(unsigned char st);  // +0x5C
    short type_04;                /* +0x04 */
    char pad_06[2];
    U403FC0* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    U403FC0* target_10;           // +0x10
    U403FC0* field_14;            // +0x14
    int target_id_18;             // +0x18
    int target_id_1c;             // +0x1C
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    float field_2c;               // +0x2C
    D403FC0* field_30;            // +0x30
    V403FC0* move_34;             // +0x34
    char pad_38[0x40 - 0x38];
    int field_40;                 // +0x40
    unsigned char field_44;       // +0x44
    unsigned char field_45;       // +0x45
    char pad_46[2];
    float field_48;               // +0x48
    float field_4c;               // +0x4C
    unsigned char field_50;       // +0x50
    unsigned char field_51;       // +0x51

    int M_54BE10();
    void Clear_403F50(void* a1);
    C_vt61C8E4* Init_403EF0(int a1, D403FC0* a2, float x, float y, float z);
    void Restart_403FC0(char a1);
    int SetTarget_405440(U403FC0* t, float x, float y, float z);
    int SetWorkTarget_405510(U403FC0* t, float x, float y, float z);
    char Update_404850();
    void SetState_4040D0(unsigned char st);
    int M_4053A0();
    int M_4053F0();
};
