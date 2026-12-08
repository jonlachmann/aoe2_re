// S5BDBD0 — scenario trigger condition (methods 0x5BD520..0x5BE880), moved
// out of free_sim.cpp. Layout and notes: sim/S5BDBD0.hpp.
#include "Function.hpp"
#include "sim/S5BDBD0.hpp"

// 0x5BDBD0 — clear the type and set all 16 fields to -1.
MATCH_FUNC(0x5BDBD0)
void S5BDBD0::Init_5BDBD0()
{
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        ((int*)this)[3 + i] = -1;
}

// 0x5BDBF0 — store field a2 when the current type uses it.
MATCH_FUNC(0x5BDBF0)
char S5BDBD0::Set_5BDBF0(int a2, int a3)
{
    int* row = this->table_00[this->field_4];
    if (!*(unsigned char*)((char*)row + a2))
        return 0;
    this->field_0c[a2] = a3;
    return 1;
}
