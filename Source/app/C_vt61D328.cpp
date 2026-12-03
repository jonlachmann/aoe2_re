#include "C_vt61D328.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40aaa0 {
public:
    void Other_40aaa0();
};
class Sd40A5C0 {
public:
    Sd40A5C0* D_40A5C0(int flags);
};
#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
class B40A480 {
public:
    B40A480(char* name, int id, int player, int a4);   // 0x411450
    ~B40A480();
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class N40A480 {
public:
    N40A480();                    // 0x40A190
    ~N40A480();
    char pad_00[0x6c];
    N40A480* next_6c;             // +0x6C
    N40A480* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
};
class T_40A480 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int pad_1a0;                  // +0x1A0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    int field_5b0;                // +0x5B0
    int field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    int field_5bc;                // +0x5BC

    T_40A480(int a1, int a2);
};
MATCH_FUNC(0x40A480)
T_40A480::T_40A480(int a1, int a2)
    : B40A480((char*)0x64d108, 0x3e9, a2, a1)
{
    field_1a4 = 0;
    field_5ac = 0;
    field_5b0 = 0;
    field_5b4 = 0;
    field_5b8 = 0;
    field_5bc = 0;
    vtbl_00 = (void*)0x61d328;
    list_f0.next_6c = &list_f0;
    list_f0.prev_70 = &list_f0;
    strcpy(name_1a8, (char*)ADDR(0x662be0));
    strcpy(name_2a9, (char*)ADDR(0x64d100));
    strcpy(name_3aa, (char*)ADDR(0x64d100));
    strcpy(name_4ab, (char*)ADDR(0x64d100));
}
#endif

MATCH_FUNC(0x40A5C0)
Sd40A5C0* Sd40A5C0::D_40A5C0(int flags)
{
    ((Td40aaa0*)this)->Other_40aaa0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x411590)
int C_vt61D328::Get_411590()
{
    return *(int*)((char*)this + 0x98);
}

MATCH_FUNC(0x40A390)
int C_vt61D328::Get_40A390()
{
    return *(int*)((char*)this + 0x9c);
}
