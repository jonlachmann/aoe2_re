// free_sim — sim-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/C_vt621F6C.hpp"    // panel base Hook_4A1CD0
#include "C_cluster_520720.hpp"
#include <math.h>
extern void __cdecl sub_5F90B0(void* p);

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// 0x5CF9B0 — order the rect corners, reject it when it misses the bounds,
// else clamp it to them (int corners).
MATCH_FUNC(0x5CF9B0)
bool ClipRect_5CF9B0(int* x0, int* y0, int* x1, int* y1, int minx, int miny, int maxx, int maxy)
{
    if (*x0 > *x1) {
        int t = *x0;
        *x0 = *x1;
        *x1 = t;
    }
    if (*y0 > *y1) {
        int t = *y0;
        *y0 = *y1;
        *y1 = t;
    }
    if (*x0 > maxx || *y0 > maxy || *x1 < minx || *y1 < miny)
        return false;
    if (*x0 < minx)
        *x0 = minx;
    if (*x1 > maxx)
        *x1 = maxx;
    if (*y0 < miny)
        *y0 = miny;
    if (*y1 > maxy)
        *y1 = maxy;
    return true;
}

// 0x5CFA40 — the same for short corners.
MATCH_FUNC(0x5CFA40)
bool ClipRect_5CFA40(short* x0, short* y0, short* x1, short* y1, int minx, int miny, int maxx, int maxy)
{
    if (*x0 > *x1) {
        short t = *x0;
        *x0 = *x1;
        *x1 = t;
    }
    if (*y0 > *y1) {
        short t = *y0;
        *y0 = *y1;
        *y1 = t;
    }
    if (*x0 > maxx || *y0 > maxy || *x1 < minx || *y1 < miny)
        return false;
    if (*x0 < minx)
        *x0 = (short)minx;
    if (*x1 > maxx)
        *x1 = (short)maxx;
    if (*y0 < miny)
        *y0 = (short)miny;
    if (*y1 > maxy)
        *y1 = (short)maxy;
    return true;
}

#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_vt622368.hpp"

// Batch 21: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with declared fields at the
// same byte offsets. A catalog size that disagrees with the decompiled body is
// called out in the comment for that function.

MATCH_FUNC(0x5955C0)
int __stdcall sub_5955C0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 32) > 0)
        result = **(int**)(a1 + 36);
    return result;
}

MATCH_FUNC(0x5955E0)
int __stdcall sub_5955E0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 24) > 0)
        result = **(int**)(a1 + 28);
    return result;
}

#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48
#include "sim/C_vt62C1E0.hpp"

class S59A3B0 {
public:
    int Wrap_59A3B0(int value);
};

MATCH_FUNC(0x59A3B0)
int S59A3B0::Wrap_59A3B0(int value)
{
    value += 2;
    if (value >= 4)
        value -= 4;
    return value;
}


#include "app/Tc4095A0.hpp"

#pragma optimize("s", off)
extern void __stdcall sub_409600(int a1, int a2);

#include "sim/C_539A60.hpp"
