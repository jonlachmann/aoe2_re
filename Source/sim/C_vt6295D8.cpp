#include "C_vt6295D8.hpp"
#include "sim/S54SetBulk.hpp"

// 0x54FD40 — ctor: base 0x40A480, vptr 0x6295D8, zero the 600-int table at
// +0x5C4 and the words around it.
MATCH_FUNC(0x54FD40)
C_vt6295D8* C_vt6295D8::Ctor_54FD40(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    ((T40A480*)this)->Ctor_40A480(a1, a2);
    *(int*)((char*)this + 0x5c0) = 0;
    *(int*)this = 0x6295d8;
    for (int i = 0; i < 0x258; i++)
        ((int*)((char*)this + 0x5c4))[i] = 0;
    *(int*)((char*)this + 0xf24) = 0;
    *(int*)((char*)this + 0xf28) = 0;
#endif
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54fe50 {
public:
    void Other_54fe50();
};
class Sd54FD90 {
public:
    Sd54FD90* D_54FD90(int flags);
};
MATCH_FUNC(0x54FD90)
Sd54FD90* Sd54FD90::D_54FD90(int flags)
{
    ((Td54fe50*)this)->Other_54fe50();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x54FE60)
void S54SetBulk::SetInt_54FE60(int v)
{
    *(int*)((char*)this + 0x5c0) = v;
}

MATCH_FUNC(0x54FE50)
void C_vt6295D8::Init_54FE50()
{
    *(int*)((char*)this) = 0x6295d8;
    ((T40AAA0*)this)->Init_40AAA0();
}
