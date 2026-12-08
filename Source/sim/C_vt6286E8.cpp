// C_vt6286E8 — see C_vt6286E8.hpp.
#include "C_vt6286E8.hpp"

// 0x541250 / 0x5412E0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x6286E8, code 0x7A. The unit ctor aims at the
// target and keeps its object id; type kind 1 tells the unit's sound object
// 0x2DB/0x277.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T541250Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T541250Unit {
public:
    T541250Sound* Get_52BDA0();
};
class T541250Master { public: char pad_00[0x10]; short id_10; };
class T541250Target {
public:
    char pad_00[8];
    T541250Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c, z_40;       // +0x38
};
class T541250Type { public: char pad_00[0x30]; short kind_30; };
class T541250Action {
public:
    T541250Action(int file, int unit, int a3);
    T541250Action(int unit, int a2);
    ~T541250Action();
    virtual void V0();
    void Hook_409AD0(T541250Target* target);
    short code_04;                // +0x04
    short pad_06;
    T541250Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    T541250Type* type_30;         // +0x30
    char pad_34[0x40 - 0x34];
    int target_id_40;             // +0x40
};
class C_vt6286E8_541250 : public T541250Action {
public:
    C_vt6286E8_541250(int file, int unit);
};
MATCH_FUNC(0x541250)
C_vt6286E8_541250::C_vt6286E8_541250(int file, int unit)
    : T541250Action(file, unit, 1)
{
    code_04 = 0x7a;
    sub_4BE980(file, &target_id_40, 4);
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5413b0 {
public:
    void Other_5413b0();
};
class Sd5412C0 {
public:
    Sd5412C0* D_5412C0(int flags);
};
MATCH_FUNC(0x5412C0)
Sd5412C0* Sd5412C0::D_5412C0(int flags)
{
    ((Td5413b0*)this)->Other_5413b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt6286E8_5412E0 : public T541250Action {
public:
    C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target);
};
MATCH_FUNC(0x5412E0)
C_vt6286E8_5412E0::C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target)
    : T541250Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x7a;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        target_id_40 = target->master_08->id_10;
    }
    if (type_30->kind_30 == 1 && unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}
#endif
