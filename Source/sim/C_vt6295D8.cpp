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

// 0x54FE70 — vtable +0x3C save: base 0x40AB40, then the 600-int table at
// +0x5C4 and the two words after it. Always 1.
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt6295D8_54FE70 {
public:
    char pad_00[0x5c4];
    int tbl_5c4[0x258];           // +0x5C4
    int f24;                      // +0xF24
    int f28;                      // +0xF28
    int Base_40AB40(int file);
    int Save_54FE70(int file);
};
MATCH_FUNC(0x54FE70)
int C_vt6295D8_54FE70::Save_54FE70(int file)
{
    Base_40AB40(file);
    for (int i = 0; i < 0x258; i++)
        sub_4BEBD0(file, &tbl_5c4[i], 4);
    sub_4BEBD0(file, &f24, 4);
    sub_4BEBD0(file, &f28, 4);
    return 1;
}

// 0x54FDB0 — load ctor (a1, file): base 0x40A5E0, vptr 0x6295D8, then read
// the 600-int table at +0x5C4 and the two words after it.
#ifndef MATCHED_NATIVE
extern int __cdecl sub_4BE980(int file, void* buf, int len);
class B54FDB0 {
public:
    B54FDB0(int a1, int file);    // 0x40A5E0
    ~B54FDB0();
    virtual void V0();
    char pad_04[0x5c0 - 4];
};
class C_vt6295D8_54FDB0 : public B54FDB0 {
public:
    int f5c0;                     // +0x5C0
    int tbl_5c4[0x258];           // +0x5C4
    int f24;                      // +0xF24
    int f28;                      // +0xF28
    C_vt6295D8_54FDB0(int a1, int file);
};
MATCH_FUNC(0x54FDB0)
C_vt6295D8_54FDB0::C_vt6295D8_54FDB0(int a1, int file)
    : B54FDB0(a1, file)
{
    f5c0 = 0;
    for (int i = 0; i < 0x258; i++)
        sub_4BE980(file, &tbl_5c4[i], 4);
    sub_4BE980(file, &f24, 4);
    sub_4BE980(file, &f28, 4);
}
#endif
