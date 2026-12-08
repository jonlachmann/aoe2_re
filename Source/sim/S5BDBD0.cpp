// S5BDBD0 — scenario trigger condition (methods 0x5BD520..0x5BE880), moved
// out of free_sim.cpp. Layout and notes: sim/S5BDBD0.hpp.
#include "Function.hpp"
#include "sim/S5BDBD0.hpp"

extern double g_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

// 0x5BD520 — ctor: field table, +0x08, no type, all 16 fields -1.
MATCH_FUNC(0x5BD520)
S5BDBD0* S5BDBD0::Init_5BD520(int** table, int a2)
{
    table_00 = table;
    field_8 = a2;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O
// 0x5BD550 — load ctor: the type, then 13 fields (version <= 1.0) or a
// counted field block; missing fields stay -1.
MATCH_FUNC(0x5BD550)
S5BDBD0* S5BDBD0::Load_5BD550(int fd, int** table, int a3)
{
    table_00 = table;
    field_8 = a3;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    sub_4BE980(fd, &field_4, 4);
    if (g_65dcf8 <= 1.0) {
        sub_4BE980(fd, field_0c, 0x34);
        return this;
    }
    int n;
    sub_4BE980(fd, &n, 4);
    sub_4BE980(fd, field_0c, n * 4);
    for (; n < 0x10; n++)
        field_0c[n] = -1;
    return this;
}

// 0x5BD600 — save: the type, the field count (16) and the fields.
MATCH_FUNC(0x5BD600)
void S5BDBD0::Save_5BD600(int fd)
{
    sub_4BEBD0(fd, &field_4, 4);
    int n = 0x10;
    sub_4BEBD0(fd, &n, 4);
    sub_4BEBD0(fd, field_0c, 0x40);
}

#endif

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
