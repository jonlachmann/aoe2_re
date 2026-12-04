#include "C_vt623E50.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_4BE950(void* writer, void* data, int size);

class Td4cd3e0 {
public:
    void Other_4cd3e0();
};
class Sd4CD300 {
public:
    Sd4CD300* D_4CD300(int flags);
};
MATCH_FUNC(0x4CD300)
Sd4CD300* Sd4CD300::D_4CD300(int flags)
{
    ((Td4cd3e0*)this)->Other_4cd3e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4CD3E0 — reset the vptr to 0x623E50 (the class's own vtable) and release
// the +0x10 owned string, then clear it.
MATCH_FUNC(0x4CD3E0)
void C_vt623E50::M_4CD3E0()
{
    char* s = field_10;
    *(int*)this = (int)ADDR(0x623e50);
    if (s != 0)
    {
        sub_5F90B0(s);
        field_10 = 0;
    }
}

// 0x4CD410 — measure the +0x10 string: null yields 0xC, otherwise
// strlen + 0xC (the tail is the compiler's strlen+1 idiom followed by an add).
MATCH_FUNC(0x4CD410)
int C_vt623E50::M_4CD410()
{
    // Return the +0x10 string's total size: strlen+1 bytes of text plus the
    // 0xC-byte header, or just the header when the pointer is null.
    char* s = *(char**)((char*)this + 0x10);
    int n;
    if (s != 0)
        n = strlen(s) + 1;
    else
        n = 0;
    return n + 0xc;
}

// 0x4CD430 — serialize this record through the 0x4BE950 writer: a virtual
// +4 call's result, +0x08 always, +0x0C when +0x08 >= 2, the +0x10 string
// length, then the string bytes.
class T4CD430Vt {
public:
    virtual int slot0();                   // vtable +0x00 (unused)
    virtual int slot4();                   // vtable +0x04
};

#pragma intrinsic(strlen)
MATCH_FUNC(0x4CD430)
void C_vt623E50::Copy_4CD430(void* writer)
{
    int n = ((T4CD430Vt*)this)->slot4();
    sub_4BE950(writer, &n, 4);
    sub_4BE950(writer, &field_8, 4);
    if (field_8 >= 2)
        sub_4BE950(writer, &field_c, 4);
    int len;
    if (field_10 != 0)
        len = strlen(field_10) + 1;
    else
        len = 0;
    sub_4BE950(writer, &len, 4);
    if (field_10 != 0)
        sub_4BE950(writer, field_10, len);
}
#pragma function(strlen)
