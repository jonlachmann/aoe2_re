#include "C_vt6234C8.hpp"
#include "matched_mem.h"

struct T6234C8G { char pad[0x424]; short field_424; };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

#ifndef MATCHED_NATIVE   // probe TU: ctor/deleting dtor call out, guest-only
// 0x4BD970 — construct via helper then install vtable 0x6234C8.
extern char g_vt_6234C8;
class Tc44B980 {
public:
    void Other_44B980(int a1);
};
class Sc4BD970 {
public:
    Sc4BD970* Init_4BD970(int a1);
};
MATCH_FUNC(0x4BD970)
Sc4BD970* Sc4BD970::Init_4BD970(int a1)
{
    ((Tc44B980*)this)->Other_44B980(a1);
    *(void**)this = &g_vt_6234C8;
    return this;
}

// 0x4BD990 — deleting dtor (slot 0): dtor body 0x4BDB20, then free.
extern void __cdecl sub_5F90B0(void* p);
class Td4bdb20 {
public:
    void Other_4bdb20();
};
class Sd4BD990 {
public:
    Sd4BD990* D_4BD990(int flags);
};
MATCH_FUNC(0x4BD990)
Sd4BD990* Sd4BD990::D_4BD990(int flags)
{
    ((Td4bdb20*)this)->Other_4bdb20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#endif

// 0x4BDE70 — switch on the +0x81C mode: case 1 reads the short at +0x424 of
// the object stored in the 0x6645C4 global, otherwise return -1. (A switch,
// not an if: the switch form is what picks eax for the global pointer.)
MATCH_FUNC(0x4BDE70)
short C_vt6234C8::M_4BDE70()
{
    switch (field_81C)
    {
    case 1:
        return ((T6234C8G*)ADDR(g_6645c4))->field_424;
    }
    return -1;
}

// 0x4BD9B0 — set the +0x81C mode (a4), clear the +0x824/+0x828 name tables,
// fail on the +0xDC error flag or slot +0x16C; load the records (0x4BDDE0,
// 0x4BDE00), copy each of the +0x820 0x66-byte names into a calloc'd
// pointer table at +0x828, then build the dialog through 0x44BAB0.
#ifndef MATCHED_NATIVE   // probe TU: must link natively on its own
extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // calloc-style allocator
class T44BAB0Dlg {
public:
    int M_44BAB0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10, int a11, int a12, int a13, int a14,
                 char** a15, short a16, short a17, int a18, int a19, int a20,
                 int a21, int a22);
};
#pragma intrinsic(strlen, strcpy)
MATCH_FUNC(0x4BD9B0)
int C_vt6234C8::M_4BD9B0(int a1, int a2, int a3, int a4, int a5)
{
    field_81C = a4;
    field_824 = 0;
    field_828 = 0;
    if (field_dc)
        return 0;
    if (slot_91() == 0)
        return 0;
    M_4BDDE0();
    M_4BDE00();
    field_828 = (char**)sub_5F8FF0(field_820, 4);
    if (field_828 == 0)
        return 0;
    for (int i = 0; i < field_820; i++)
    {
        field_828[i] = (char*)sub_5F8FF0(strlen(field_824 + i * 0x66) + 1, 1);
        if (field_828[i] == 0)
            return 0;
        strcpy(field_828[i], field_824 + i * 0x66);
    }
    if (((T44BAB0Dlg*)this)->M_44BAB0(a1, a2, a3, 0x136, 0x190, 10, 10,
        0x122, 0x19, a5, 10, 0x2d, 0x122, 0x131, field_828, field_820,
        field_822, 10, 0xa0, 0x168, 0x8c, 0x1e))
        return 1;
    return 0;
}
#pragma function(strlen, strcpy)
#endif
