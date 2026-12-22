// tu_409E60.cpp: TU014 of the original link order (0x409E60-0x409F50), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_40F0C0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_cluster_40F0C0.cpp
#include "C_cluster_40F0C0.hpp"

#ifndef MATCHED_NATIVE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

// Call a 12-byte action descriptor with its declared number of arguments.
typedef void (__cdecl* Op2Fn1)(int);
typedef void (__cdecl* Op2Fn2)(int, int);
typedef void (__cdecl* Op2Fn3)(int, int, int);
typedef void (__cdecl* Op2Fn4)(int, int, int, int);

// 0x40ED90 — add a rule context: claim a rule set (0x40E2E0) and give it a
// 0xD3-bucket name table (0x52C6B0) at +0x3C[index].
#ifndef MATCHED_NATIVE
#include "app/C_cluster_40E1C0.hpp"
#endif

// 0x40EE00 — reset rule context idx: reset its rule set (0x40E400) and
// replace its name table with a fresh 0xD3-bucket one.

// 0x409E60 / 0x409E80 / 0x409E90 — 12-byte action descriptor: default ctor,
// drop the action, fill it (the rule-file loader 0x40E0B0 appends entries).
MATCH_FUNC(0x409E60)
C_cluster_40F0C0_Op2* C_cluster_40F0C0_Op2::Init_409E60()
{
    argc_00 = 0;
    fn_04 = 0;
    t_08 = 0;
    t_09 = 0;
    t_0a = 0;
    t_0b = 0;
    return this;
}

MATCH_FUNC(0x409E80)
void C_cluster_40F0C0_Op2::Clear_409E80()
{
    *(int*)((char*)this + 0x4) = 0x0;
}

MATCH_FUNC(0x409E90)
void C_cluster_40F0C0_Op2::Init_409E90(unsigned char a, int b, unsigned char c,
                                       unsigned char d, unsigned char e, unsigned char f)
{
    *(unsigned char*)((char*)this) = a;
    *(int*)((char*)this + 4) = b;
    this->t_08 = c;
    this->t_09 = d;
    this->t_0a = e;
    this->t_0b = f;
}

MATCH_FUNC(0x409EC0)
void C_cluster_40F0C0_Op2::Call_409EC0(int a, int b, int c, int d)
{
    switch (argc_00) {
    case 0:
        fn_04();
        break;
    case 1:
        ((Op2Fn1)fn_04)(a);
        break;
    case 2:
        ((Op2Fn2)fn_04)(a, b);
        break;
    case 3:
        ((Op2Fn3)fn_04)(a, b, c);
        break;
    case 4:
        ((Op2Fn4)fn_04)(a, b, c, d);
        break;
    }
}

// 0x409F40 — the action descriptor's argument count (+0x00).
MATCH_FUNC(0x409F40)
int C_cluster_40F0C0_Op2::Argc_409F40()
{
    return this->argc_00;
}
