// C_vt6290C4 — see C_vt6290C4.hpp.
#include "C_vt6290C4.hpp"

// 0x54AB40 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x6290C4, code 0x67; reads the tech id (+0x40) and +0x44.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T54AB40Action {
public:
    T54AB40Action(int file, int unit, int a3);
    ~T54AB40Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
    short type_40;                // +0x40
    short pad_42;
    int f44;                      // +0x44
};
class C_vt6290C4_54AB40 : public T54AB40Action {
public:
    C_vt6290C4_54AB40(int file, int unit);
};
MATCH_FUNC(0x54AB40)
C_vt6290C4_54AB40::C_vt6290C4_54AB40(int file, int unit)
    : T54AB40Action(file, unit, 1)
{
    code_04 = 0x67;
    sub_4BE980(file, &type_40, 2);
    sub_4BE980(file, &f44, 4);
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td54ac20 {
public:
    void Other_54ac20();
};
class Sd54ABC0 {
public:
    Sd54ABC0* D_54ABC0(int flags);
};
MATCH_FUNC(0x54ABC0)
Sd54ABC0* Sd54ABC0::D_54ABC0(int flags)
{
    ((Td54ac20*)this)->Other_54ac20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

extern void __stdcall sub_409600(int a1, int a2);
// 0x54ABE0 — three-argument constructor wrapper, word +0x40, dword +0x44.
extern char g_vt_6290C4f;
class Sc54ABE0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    short word_40;                // +0x40
    char pad_42[2];
    int field_44;                 // +0x44
    Sc54ABE0* Init_54ABE0(int a1, int a2, int a3);
};
MATCH_FUNC(0x54ABE0)
Sc54ABE0* Sc54ABE0::Init_54ABE0(int a1, int a2, int a3)
{
    sub_409600(a1, 1);
    this->field_44 = a3;
    *(void**)this = &g_vt_6290C4f;
    this->type_04 = 0x67;
    this->word_40 = a2;
    return this;
}

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
// 0x54AD00 — helper then appends at +0x40 (size 2) and +0x44 (size 4).
class Sc54AD00 {
public:
    void M_54AD00(int a1);
};
MATCH_FUNC(0x54AD00)
void Sc54AD00::M_54AD00(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 2);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x54AFA0 — report the tech being researched and its progress in percent
// (100 in state 1).
MATCH_FUNC(0x54AFA0)
void C_vt6290C4::Progress_54AFA0(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    *pct = unit_08->owner_0c->tech_102c->Progress_59167D(type_40);
}
