// tu_411840.cpp: TU030 of the original link order (0x411840-0x411980), low confidence; name: placeholder.
// Classes: vt:0x61D6C4
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_40F0C0.cpp, Source/app/C_vt61D6C4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D6C4.cpp
#include "C_vt61D6C4.hpp"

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
class T40ED90Tab {
public:
    T40ED90Tab(int n);            // 0x52C6B0
    int field_0;
    int field_4;
};
#endif

// 0x40EE00 — reset rule context idx: reset its rule set (0x40E400) and
// replace its name table with a fresh 0xD3-bucket one.
#ifndef MATCHED_NATIVE
class T40EE00Tab {
public:
    T40EE00Tab(int n);            // 0x52C6B0
    ~T40EE00Tab();                // 0x52C6F0
    int field_0;
    int field_4;
};
#endif

// 0x410570 — fill the error record behind +0x3FC: file name, line (-1 for
// codes 1 and 18), message and code (unknown codes become 0x16).
struct E410570 {
    char file[0x104];             // +0x000
    int line_104;                 // +0x104
    char msg[0x80];               // +0x108
    int code_188;                 // +0x188
};

// 0x411940 — clear the rule at +0x44 (header + 16 parse nodes) and return
// the end pointer (the nodes follow the 0x10-byte header).
struct S411940Entry {
    short tag;                   // +0
    int field_04;                // +4
    int field_08;                // +8
    int field_0c;                // +0c
    int field_10;                // +10
};


// Slots [0, n) start at value 0, the rest (up to 8) at -1.
MATCH_FUNC(0x411840)
C_vt61D6C4* C_vt61D6C4::Init_411840(int n)
{
    int i;
    this->field_04 = 0;
    this->field_08 = 0;
    this->count_6c = n;
    this->vtbl_00 = (void*)0x61d6c4;
    for (i = 0; i < this->count_6c; i++)
    {
        if (i >= 8)
            return this;
        this->value_0c[i] = 0;
        this->field_2c[i] = -1;
        this->field_4c[i] = -1;
    }
    for (; i < 8; i++)
    {
        this->value_0c[i] = -1;
        this->field_2c[i] = -1;
        this->field_4c[i] = -1;
    }
    return this;
}

MATCH_FUNC(0x4118B0)
void C_vt61D6C4::Init_4118B0()
{
    *(int*)((char*)this) = 0x61d6c4;
    this->field_08 = 0;
    this->field_04 = 0;
}

// 0x4118C0 — the +0x0C value at index (bounded by the +0x6C count), else -1.
MATCH_FUNC(0x4118C0)
int C_vt61D6C4::Get_4118C0(int index)
{
    if (index < 0 || index >= count_6c)
        return -1;
    return value_0c[index];
}

MATCH_FUNC(0x4118E0)
void C_vt61D6C4::Add_4118E0(int index, int v)
{
    if (index >= 0 && index < this->count_6c)
        this->value_0c[index] += v;
}

// 0x411900 — construct the rule at +0x44 (header + 16 parse nodes; the
// rule-engine ctor 0x40E8D0 runs it on this+0x44).
MATCH_FUNC(0x411900)
C_cluster_40F0C0_RuleNodes* C_cluster_40F0C0_RuleNodes::Init_411900()
{
    field_0 = 0;
    active_4 = 0;
    field_8 = -1;
    field_a = -1;
    lhs_end = 0;
    rhs_end = 0;
    for (int i = 0; i < 16; i++) {
        nodes[i].kind = 0;
        nodes[i].id = -1;
        nodes[i].arg[0] = 0;
        nodes[i].arg[1] = 0;
        nodes[i].arg[2] = 0;
        nodes[i].arg[3] = 0;
    }
    return this;
}

MATCH_FUNC(0x411940)
char* C_cluster_40F0C0_Rule::Reset_411940()
{
    ((short*)&this->pad_8)[0] = -1;   // +0x08
    this->field_0 = 0;
    this->active_4 = 0;
    ((short*)&this->pad_8)[1] = -1;   // +0x0A
    this->lhs_end = 0;
    this->rhs_end = 0;
    char* result = (char*)this + 0x14;
    int count = 16;
    do {
        *(int*)(result - 4) = 0;
        *(short*)result = -1;
        *(int*)(result + 4) = 0;
        *(int*)(result + 8) = 0;
        *(int*)(result + 0xc) = 0;
        *(int*)(result + 0x10) = 0;
        result += 0x18;
        --count;
    } while (count);
    return result;
}
