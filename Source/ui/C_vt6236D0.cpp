// C_vt6236D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


class T4BF1C0 {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
};
class C_vt623804 {
public:
    C_vt623804* Init_4C25B0(int a1, int a2, int a3);
};

// 0x4C02F0 ctor argument block: 0x131 dwords copied into the object.
struct T4C02F0Data {
    int d[0x131];
};
class C_vt6236D0 {
public:
    char pad_00[0x24];
    float f24;                    // +0x24
    char pad_28[0x38 - 0x28];
    int f38;                      // +0x38
    int f3c;                      // +0x3C
    int arr_40[0x12f];            // +0x40 (rest of the 0x131-dword block)

    C_vt6236D0* Init_4C02F0(int a1, int a2, T4C02F0Data data);
    void M_4C0380();
    void M_4C0630();
    char M_4C0330();
};

extern int __cdecl sub_5FCA45();   // rand


// 0x4C02F0 — vtable-0x6236D0 constructor: base init 4BF1C0(a1,a2,1), copy
// the 0x4C4-byte block arg3 to +0x38, literal vtable store, +0x24 = 1.75f.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C02F0)
C_vt6236D0* C_vt6236D0::Init_4C02F0(int a1, int a2, T4C02F0Data data)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x6236d0;
    memcpy((char*)this + 0x38, &data, 0x4c4);
    *(float*)((char*)this + 0x24) = 1.75f;
    return this;
}
#pragma function(memcpy)

// 0x4C0330 — run the 4C0380 reset, then repeat 4C0630 a random-scaled count
// based on the +0x38 start and +0x3C range; returns 1.
//
// WIP: random-scale math only. The original inlines one-operand `imul ecx`
// with eax=0x80010003, then `add edx,ecx; sar edx,0xE` and a sign fixup
// (80 vs 69). Writing `__int64 v = (__int64)(rand()*span) * 0x180010003`
// instead made VC6 call the allmul helper (push/push/push/push/call); candidate
// division/multiply shapes still to try before spending more here.
WIP_FUNC(0x4C0330)
char C_vt6236D0::M_4C0330()
{
    M_4C0380();
    int start = f38;
    int span = f3c - start;
    int r = sub_5FCA45();
    __int64 v = (__int64)(r * span) * 0x180010003;
    int d = (int)(v >> 46);
    int count = start + d;
    for (int i = count; i > 0; i--)
        M_4C0630();
    return 1;
}

// 0x4C25B0 — vtable-0x623804 constructor: base init 4BF1C0(a1,a2,1), copy the
// 0x3E0-dword block from a3 to +0x38, literal vtable store, +0x24 = 1.5f.
// (Caller 0x4C1487 passes a1=ecx_value, a2=esi, a3=esi+0x4798; the post-call
// reload at [esp+0x18] is a3.)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C25B0)
C_vt623804* C_vt623804::Init_4C25B0(int a1, int a2, int a3)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623804;
    memcpy((char*)this + 0x38, (void*)a3, 0x3e0 * 4);
    *(float*)((char*)this + 0x24) = 1.5f;
    return this;
}
#pragma function(memcpy)

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4c99c0 {
public:
    void Other_4c99c0();
};
class Sd4C25F0 {
public:
    Sd4C25F0* D_4C25F0(int flags);
};
MATCH_FUNC(0x4C25F0)
Sd4C25F0* Sd4C25F0::D_4C25F0(int flags)
{
    ((Td4c99c0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
