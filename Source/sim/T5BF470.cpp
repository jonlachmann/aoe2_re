// T5BF470 — scenario trigger (methods 0x5BEF30..0x5BFC40), moved out of
// free_sim.cpp. Layout and notes: sim/T5BF470.hpp.
#include "Function.hpp"
#include "sim/T5BF470.hpp"

extern void __cdecl sub_499C40(void* a1, int a2);

// 0x5BEF30 — ctor: clear everything, state 1, +0x10 id -1, +0x3C owner.
MATCH_FUNC(0x5BEF30)
S5BEF30* S5BEF30::Init_5BEF30(int v)
{
    field_4 = 0;
    field_5 = 0;
    field_8 = 0;
    field_c = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_38 = 0;
    field_0 = 1;
    field_10 = -1;
    field_3c = v;
    return this;
}

MATCH_FUNC(0x5BF6B0)
int T5BF470::Get_5BF6B0(int index)
{
    if (index >= count_20 || index < 0)
        return 0;
    return array_18[index];
}

MATCH_FUNC(0x5BF820)
int T5BF470::Get_5BF820()
{
    return *(int*)((char*)this + 0x30);
}

MATCH_FUNC(0x5BF970)
int T5BF470::Get_5BF970(int index)
{
    if (index >= count_30 || index < 0)
        return 0;
    return array_28[index];
}

MATCH_FUNC(0x5BFA50)
int T5BF470::Get_5BFA50()
{
    return *(int*)((char*)this + 0x2c);
}

// 0x5BFAF0 — assign the +0x14 name string (0x499C40).
MATCH_FUNC(0x5BFAF0)
void T5BF470::M_5BFAF0(int a1)
{
    sub_499C40((char*)this + 0x14, a1);
}

MATCH_FUNC(0x5BFB10)
void T5BF470::SetByte_5BFB10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x5) = v;
}

MATCH_FUNC(0x5BFB20)
void T5BF470::SetInt_5BFB20(int v)
{
    *(int*)((char*)this + 0x8) = v;
}

MATCH_FUNC(0x5BFBA0)
void T5BF470::SetByte_5BFBA0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x4) = v;
}

MATCH_FUNC(0x5BFBB0)
void S5BFBB0::Get_5BFBB0(int* out)
{
    *out = *(int*)((char*)this + 0x14);
}

MATCH_FUNC(0x5BFBC0)
char T5BF470::Get_5BFBC0()
{
    return *(char*)((char*)this + 0x5);
}

// 0x5BFBD0 — the +0x0C description text and +0x10 string id.
MATCH_FUNC(0x5BFBD0)
void S5BFBD0::M_5BFBD0(int* a, int* b)
{
    *a = field_c;
    *b = field_10;
}

MATCH_FUNC(0x5BFBF0)
int S5BFBF0::Get_5BFBF0()
{
    return *(int*)((char*)this + 0x0);
}

MATCH_FUNC(0x5BFC00)
char T5BF470::Get_5BFC00()
{
    return *(char*)((char*)this + 0x4);
}
