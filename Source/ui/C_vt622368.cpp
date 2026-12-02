#include "C_vt622368.hpp"

MATCH_FUNC(0x4AA5D0)
void C_vt622368::M_4AA5D0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}

MATCH_FUNC(0x4AAFC0)
void C_vt622368::M_4AAFC0(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}

MATCH_FUNC(0x4AC9F0)
void C_vt622368::Call_4AC9F0(int v)
{
    ((S4AC9Sub*)field_84)->V3(v);
}

MATCH_FUNC(0x4ADF90)
int __stdcall C_vt622368::M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                   int* p6, int* p7)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    *p6 = 0;
    *p7 = 0;
    return 0;
}

MATCH_FUNC(0x4AE900)
void C_vt622368::M_4AE900(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

// 0x4AD530 — set the seven +0x194 shorts to -1, zero +0x24C and +0x1A4, and
// clear the +0x1A8 int[40] and +0x250 char[0x7F] arrays. Matched with plain
// loops (VC6 turns them into rep stosd / stosw / stosb); memset on the char
// array schedules `mov ecx, 0x1f` before the `lea edi` and misses.
MATCH_FUNC(0x4AD530)
void C_vt622368::M_4AD530()
{
    field_194[0] = -1;
    field_194[1] = -1;
    field_194[2] = -1;
    field_194[3] = -1;
    field_194[4] = -1;
    field_194[5] = -1;
    field_194[6] = -1;
    field_24c = 0;
    field_1a4 = 0;
    int i;
    for (i = 0; i < 40; i++)
        field_1a8[i] = 0;
    for (i = 0; i < 0x7f; i++)
        field_250[i] = 0;
}
