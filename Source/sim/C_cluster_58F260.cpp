// C_cluster_58F260 — the 0x44-byte record table (+0x00 records, +0x04 short
// count, +0x08 owner) that the tech tree's +0x08 source pointer describes.
// This module (0x58F260-0x5900xx) was built without optimisation (ebp frames,
// `this` spilled to the stack), so the TU compiles with optimisation off.
// Its authoritative header is Source/sim/C_cluster_58F260.hpp.
#include "sim/C_cluster_58F260.hpp"

#pragma optimize("", off)

// 0x58FE5A / 0x58FE93 / 0x58FECC — return record i's dword at +0x38 / +0x3C /
// +0x40; -1 when i is outside [0, count_4] (an index equal to count is valid).
MATCH_FUNC(0x58FE5A)
int C_cluster_58F260::M_58FE5A(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i38;
}
MATCH_FUNC(0x58FE93)
int C_cluster_58F260::M_58FE93(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i3c;
}
MATCH_FUNC(0x58FECC)
int C_cluster_58F260::M_58FECC(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i40;
}

// 0x58FF05 — return record i's +0x2C short as int; -1 when out of range.
MATCH_FUNC(0x58FF05)
int C_cluster_58F260::M_58FF05(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w2c;
}

// 0x58FF3F — return record i's +0x00 name pointer; out-of-range returns the
// shared default string at 0x75FBE4 (original behaviour).
MATCH_FUNC(0x58FF3F)
char* C_cluster_58F260::M_58FF3F(short i)
{
    if (i < 0 || i > count_4)
        return (char*)0x75fbe4;
    return recs_0[i].name_0;
}

// 0x58FF79 — return record i's +0x32 short; -1 when out of range.
MATCH_FUNC(0x58FF79)
short C_cluster_58F260::M_58FF79(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w32;
}

#pragma optimize("", on)
