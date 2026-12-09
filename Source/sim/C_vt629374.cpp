// C_vt629374 — vtable class 0x629374 (unit action, code 0x86). This TU carries
// the two constructors and the 0x54C720 scalar deleting dtor.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x54C6B0 / 0x54C740 — ctors (saved game / unit, a2): base action 0x4095A0 /
// 0x409600, vptr 0x629374, code 0x86, +0x40 dword. The unit ctor resets two
// ids (0x2DB, 0x277) on the unit's 0x52BDA0 object when it has one.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T54C740Obj {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T54C740Unit {
public:
    T54C740Obj* Get_52BDA0();
};
class T54C6B0Action {
public:
    T54C6B0Action(T54C740Unit* unit, int a2);
    T54C6B0Action(int file, int unit, int a3);
    ~T54C6B0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T54C740Unit* unit_08;         // +0x08
    char pad_0c[0x40 - 0x0c];
};
class C_vt629374_54C6B0 : public T54C6B0Action {
public:
    C_vt629374_54C6B0(int file, int unit);
    int f40;                      // +0x40
};
class C_vt629374_54C740 : public T54C6B0Action {
public:
    C_vt629374_54C740(T54C740Unit* unit, int a2);
    int f40;                      // +0x40
};
MATCH_FUNC(0x54C6B0)
C_vt629374_54C6B0::C_vt629374_54C6B0(int file, int unit)
    : T54C6B0Action(file, unit, 1)
{
    code_04 = 0x86;
    sub_4BE980(file, &f40, 4);
}
#endif

// 0x54C720 — scalar deleting destructor (vtable slot 0): the 0x54C7D0 dtor,
// then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td54c7d0 {
public:
    void Other_54c7d0();
};
class Sd54C720 {
public:
    Sd54C720* D_54C720(int flags);
};
MATCH_FUNC(0x54C720)
Sd54C720* Sd54C720::D_54C720(int flags)
{
    ((Td54c7d0*)this)->Other_54c7d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54C740)
C_vt629374_54C740::C_vt629374_54C740(T54C740Unit* unit, int a2)
    : T54C6B0Action(unit, 1), f40(a2)
{
    code_04 = 0x86;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

// 0x54C7D0 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt629374_54C7D0 : public T54C6B0Action {
public:
    ~C_vt629374_54C7D0();
};
MATCH_FUNC(0x54C7D0)
C_vt629374_54C7D0::~C_vt629374_54C7D0()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif
