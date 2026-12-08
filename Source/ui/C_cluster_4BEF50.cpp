// C_cluster_4BEF50 — 0x2BC-byte timing/state object owned by game/S438120.cpp
// (0x438120 news it and runs the ctor 0x4BEF50, 0x4382B0 runs 0x4BEFB0 on
// teardown, 0x438730/0x438820 use 0x4BF020/0x4BF110). +0x2A4 is the
// timeGetTime baseline (0x4BF110 restamps it, 0x4BF020 returns the elapsed ms).
#include "Function.hpp"

// 0x4BEF50 — reset a large UI-state object: sentinel/flag fields, the current
// clock copied to three +0x2A4/+0x2A8/+0x2AC slots, a 0x65-dword zeroed
// +0x10C table, and three trailing zero slots; returns this.
extern int (__cdecl *g_61C3C8)();
class S4BEF50 {
public:
    char pad_00[0x100];           // 0x00..0x100
    int field_100;                // +0x100 sentinel
    int field_104;                // +0x104
    char pad_108[0x10c - 0x108];  // +0x108..+0x10C
    int table_10c[0x65];          // +0x10C..+0x2A0
    int field_2a0;                // +0x2A0
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int field_2b8;                // +0x2B8
    S4BEF50* M_4BEF50();
};

MATCH_FUNC(0x4BEF50)
S4BEF50* S4BEF50::M_4BEF50()
{
    field_100 = 0x1869f;
    field_104 = 0;
    field_2a0 = 0;
    int v = g_61C3C8();
    field_2a8 = v;
    field_2ac = v;
    field_2a4 = v;
    for (int i = 0; i < 0x65; i++)
        table_10c[i] = 0;
    field_2b4 = 0;
    field_2b8 = 0;
    field_2b0 = 0;
    return this;
}

// 0x4BEFB0 — call the helper on the nonzero field at +0x2b0.
extern void __cdecl sub_5FCD00v(int a1);
class S4BEFB0 {
public:
    char pad_00[0x2b0];
    int field_2b0;                // +0x2b0
    void M_4BEFB0();
};
MATCH_FUNC(0x4BEFB0)
void S4BEFB0::M_4BEFB0()
{
    if (this->field_2b0)
        sub_5FCD00v(this->field_2b0);
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

class S4BF020 {
public:
    char pad_00[0x2a4];
    unsigned long field_2a4;
    int Elapsed_4BF020();
};

MATCH_FUNC(0x4BF020)
int S4BF020::Elapsed_4BF020()
{
    return timeGetTime() - field_2a4;
}

// sub_4BF110 (VA 0x4BF110, 0x15 bytes) - member: field_2a4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S4BF110 {
public:
    void M_4BF110();
};

MATCH_FUNC(0x4BF110)
void S4BF110::M_4BF110()
{
    *(int*)((char*)this + 0x2a4) = g_61C3C8();
}




