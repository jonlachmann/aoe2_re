// C_vt61C524 — vtable class 0x61C524 (skeleton: Source/skeleton/app/
// C_vt61C524_61C524.h holds all slots and lifted methods).
// This TU carries the 4 byte-verified methods. Slot +0x5C needs 23 placeholders
// before it; they occupy the implicit vptr so field_04 stays at +0x04.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D2C0.hpp"

class C_vt61CE24;
class C_vt61CAB4;

// Owner-player view (unit +0x0C): +0x8C world object table.
class W61C524 { public: C_vt61CE24* Get_5EA420(int id); };
struct P61C524 {
    char pad_00[0x8c];
    W61C524* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};

// Master object view (unit +0x08).
struct M61C524 {
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x18 - 5];
    int field_18;                 // +0x18
    char pad_1c[0xc8 - 0x1c];
    int field_c8;                 // +0xC8
    int field_cc;                 // +0xCC
    char pad_d0[0x11c - 0xd0];
    int field_11c;                // +0x11C
    char pad_120[0x134 - 0x120];
    float field_134;              // +0x134 work range
    float field_138;              // +0x138
};

// Object returned by the unit's 0x52BDA0 getter.
class G61C524 {
public:
    virtual void g_0();
    virtual void g_1();
    virtual void g_2();
    virtual void g_3();
    virtual void g_4();
    virtual void g_5();
    virtual void g_6();
    virtual void g_7();
    virtual void g_8();
    virtual void g_9();
    virtual void g_10();
    virtual void g_11();
    virtual void g_12();
    virtual void g_13();
    virtual void g_14();
    virtual void g_15();
    virtual void g_16();
    virtual void g_17();
    virtual void g_18();
    virtual void g_19();
    virtual void g_20();
    virtual void g_21();
    virtual void g_22();
    virtual void g_23();
    virtual void g_24();
    virtual void g_25();
    virtual void g_26();
    virtual void g_27();
    virtual void g_28();
    virtual void g_29();
    virtual void g_30();
    virtual void g_31();
    virtual void g_32();
    virtual void g_33();
    virtual void g_34();
    virtual void g_35();
    virtual void g_36();
    virtual void g_37();
    virtual void g_38();
    virtual void g_39();
    virtual void g_40();
    virtual void g_41();
    virtual void g_42();
    virtual void g_43();
    virtual void g_44();
    virtual void g_45();
    virtual void g_46();
    virtual void g_47();
    virtual void g_48();
    virtual void g_49();
    virtual int V_C8(int a1);                               // +0xC8
};

// Unit view (the action's actor at +0x08).
#include "app/C_vt61CE24.hpp"   // folded: U61C524

struct E_402890;   // TU-local view in app/C_vt61C524.cpp
class C_vt61CE24;   // TU-local view in app/C_vt61C524.cpp (target unit)
struct O_409BD0;   // TU-local views in app/C_vt61C524.cpp (0x409BD0 owner / task)
struct E_409BD0;
class C_vt61C524 : public C_vt61D2C0 {
public:
    // Overrides of base-action slots (declared virtual in C_vt61D2C0).
    virtual void M_401500(char a1);   // override (slot +0x1C)
    virtual char Update_401930();   // override (slot +0x28)
    virtual void SetTarget_402960(C_vt627094* a1);   // override (slot +0x54)
    virtual void SetState_4015F0(unsigned char st);   // override (slot +0x5C)

    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    float field_4c;                // +0x4C
    float field_50;                // +0x50
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float field_5c;               // +0x5C
    float field_60;               // +0x60
    float field_64;               // +0x64

    int M_4015E0();
    int M_402230(int* out);
    void M_402850();
    C_vt61C524* D_401150(int flags);   // 0x401150 scalar deleting dtor
    void Dtor_4013E0();
    void Remap_402890(M61C524* m, E_402890* from, E_402890* to);
    void Save_4013F0(int fd);
    int Retarget_402110(C_vt61CE24* t, int a2, int a3, int a4);   // 0x402110
};

// Actions the action classes queue on their +0x34 list (0x4073F0 move to a
// point, 0x407460 move to an object); both are 0x44 bytes.
class N4073F0 {
public:
    N4073F0(C_vt61CE24* unit, float x, float y, float z, float a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class N407460 {
public:
    N407460(C_vt61CE24* unit, int target, float a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
