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

// 0x4C25B0 — vtable-0x623804 constructor: base init 4BF1C0(a1,a2,1), copy the
// 0x3E0-dword block from a2 to +0x38, literal vtable store, +0x24 = 1.5f.
// WIP (64 vs 59): original keeps a1 in ecx / a2 in eax and reloads a2 from its
// arg slot after the base call; ours caches a2 in esi and uses a1 in eax.
// Original also issues the vtable store between the memcpy setup (lea/mov ecx)
// and `rep movsd`; source-order and a local `src` copy did not move either.
#pragma intrinsic(memcpy)
WIP_FUNC(0x4C25B0)
C_vt623804* C_vt623804::Init_4C25B0(int a1, int a2, int a3)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    memcpy((char*)this + 0x38, (void*)a2, 0x3e0 * 4);
    *(int*)((char*)this) = 0x623804;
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
