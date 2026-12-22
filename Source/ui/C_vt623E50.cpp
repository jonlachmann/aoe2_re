#include "C_vt623E50.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_4BE950(void* writer, void* data, int size);
extern void __cdecl sub_4BE920(int fd, void* data, int size);
extern int __cdecl sub_5FD3A5(int* t);                 // time
extern void* __cdecl sub_5F8F80(int size);             // malloc
#include "ui/S4CGetBulk.hpp"

// 0x4CD260 — constructor from a source record: +4 = 0, +8 = 2 (version),
// +0xC = time(0), +0x10 = copy of the source's 0x4CE690 string.
MATCH_FUNC(0x4CD260)
RGE_Scenario_Header* RGE_Scenario_Header::Init_4CD260(S4CGetBulk* src)
{
    int n = 0;
    *(int*)this = (int)g_vt_623E50;
    error_4 = 0;
    version_8 = 2;
    timestamp_c = sub_5FD3A5(0);
    if (src->Get_4CE690()) {
        n = strlen((char*)src->Get_4CE690()) + 1;
        text_10 = (char*)sub_5F8F80(n);
    } else {
        text_10 = 0;
    }
    if (text_10) {
        strcpy(text_10, (char*)src->Get_4CE690());
        text_10[n - 1] = 0;
    }
    return this;
}

MATCH_FUNC(0x4CD300)
RGE_Scenario_Header* RGE_Scenario_Header::D_4CD300(int flags)
{
    Dtor_4CD3E0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4CD320 — load constructor: skip a dword, read +8 (version), +0xC when
// version >= 2, then the counted +0x10 string (+4 = 1 when its allocation fails).
MATCH_FUNC(0x4CD320)
RGE_Scenario_Header* RGE_Scenario_Header::Load_4CD320(int fd)
{
    int skip;
    int len;
    error_4 = 0;
    version_8 = 0;
    timestamp_c = 0;
    text_10 = 0;
    *(int*)this = (int)g_vt_623E50;
    sub_4BE920(fd, &skip, 4);
    sub_4BE920(fd, &version_8, 4);
    if (version_8 >= 2)
        sub_4BE920(fd, &timestamp_c, 4);
    sub_4BE920(fd, &len, 4);
    if (len > 0) {
        text_10 = (char*)sub_5F8F80(len);
        if (!text_10) {
            error_4 = 1;
            return this;
        }
        sub_4BE920(fd, text_10, len);
        return this;
    }
    text_10 = 0;
    return this;
}

// 0x4CD3E0 — reset the vptr to 0x623E50 (the class's own vtable) and release
// the +0x10 owned string, then clear it.
MATCH_FUNC(0x4CD3E0)
void RGE_Scenario_Header::Dtor_4CD3E0()
{
    char* s = text_10;
    *(int*)this = (int)g_vt_623E50;
    if (s != 0)
    {
        sub_5F90B0(s);
        text_10 = 0;
    }
}

// 0x4CD410 — measure the +0x10 string: null yields 0xC, otherwise
// strlen + 0xC (the tail is the compiler's strlen+1 idiom followed by an add).
MATCH_FUNC(0x4CD410)
int RGE_Scenario_Header::Size_4CD410()
{
    // Return the +0x10 string's total size: strlen+1 bytes of text plus the
    // 0xC-byte header, or just the header when the pointer is null.
    char* s = this->text_10;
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
void RGE_Scenario_Header::Save_4CD430(void* writer)
{
    int n = ((T4CD430Vt*)this)->slot4();
    sub_4BE950(writer, &n, 4);
    sub_4BE950(writer, &version_8, 4);
    if (version_8 >= 2)
        sub_4BE950(writer, &timestamp_c, 4);
    int len;
    if (text_10 != 0)
        len = strlen(text_10) + 1;
    else
        len = 0;
    sub_4BE950(writer, &len, 4);
    if (text_10 != 0)
        sub_4BE950(writer, text_10, len);
}
#pragma function(strlen)
