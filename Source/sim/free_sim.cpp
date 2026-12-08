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

// 0x597CE0 — load the type-70 (0x46, creatable) object-type record from fd,
// after the base loader 0x4750D0. Called by the load ctor 0x597A40 (class
// built by 0x59B8A0 for type 0x46). Fields gated on the data version float
// g_6611fc; before 7.01 the +0x184 / +0x15C shorts come from the attribute
// list (types 3 / 4).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;

struct S7CE0Cost {          // 6 bytes
    short type;
    short amount;
    short flag;
};
struct S7CE0Attr {          // 4 bytes
    short type;
    short value;
};
class S7CE0 {
public:
    void* vtbl;             // +0x00
    char type_4;            // +0x04
    char pad5[0x120 - 5];
    unsigned char f120;     // +0x120
    char pad121;
    short attr_count_122;   // +0x122
    S7CE0Attr* attrs_124;   // +0x124
    char pad128[0x15c - 0x128];
    short f15c;             // +0x15c
    char pad15e[0x16c - 0x15e];
    S7CE0Cost costs_16c[3]; // +0x16c
    short f17e;             // +0x17e
    short f180;             // +0x180
    char f182;              // +0x182
    char pad183;
    short f184;             // +0x184
    short pad186;
    float f188;             // +0x188
    int f18c;               // +0x18c
    char f190;              // +0x190
    char pad191[3];
    float f194;             // +0x194
    char f198;              // +0x198
    char pad199[3];
    float f19c;             // +0x19c
    float f1a0;             // +0x1a0
    float f1a4;             // +0x1a4
    int f1a8;               // +0x1a8
    int f1ac;               // +0x1ac
    char f1b0;              // +0x1b0
    char f1b1;              // +0x1b1
    short pad1b2;
    void* f1b4;             // +0x1b4

    int CopyBase_474F00(S7CE0* src);
    int Copy_597BB0(S7CE0* src);
    int LoadBase_4750D0(int fd, void** tbl2, void** tbl3);
    int Load_597CE0(int fd, void** tbl2, void** tbl3);
};

// 0x597BB0 — copy the type-70 (creatable) record from src after the base copy
// 0x474F00.
MATCH_FUNC(0x597BB0)
int S7CE0::Copy_597BB0(S7CE0* src)
{
#ifndef MATCHED_NATIVE
    CopyBase_474F00(src);
    type_4 = 0x46;
    for (int i = 0; i < 3; i++)
        costs_16c[i] = src->costs_16c[i];
    f17e = src->f17e;
    f180 = src->f180;
    f182 = src->f182;
    f184 = src->f184;
    f188 = src->f188;
    f18c = src->f18c;
    f190 = src->f190;
    f194 = src->f194;
    f198 = src->f198;
    f19c = src->f19c;
    f1a0 = src->f1a0;
    f1a4 = src->f1a4;
    f1a8 = src->f1a8;
    f1ac = src->f1ac;
    f1b0 = src->f1b0;
    f1b1 = src->f1b1;
    f1b4 = src->f1b4;
#endif
    return 1;
}

MATCH_FUNC(0x597CE0)
int S7CE0::Load_597CE0(int fd, void** tbl2, void** tbl3)
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int idx;
    LoadBase_4750D0(fd, tbl2, tbl3);
    type_4 = 0x46;
    for (int i = 0; i < 3; i++)
        sub_4BE980(fd, (char*)&costs_16c[i], 6);
    sub_4BE980(fd, (char*)&f17e, 2);
    sub_4BE980(fd, (char*)&f180, 2);
    sub_4BE980(fd, (char*)&f182, 1);
    sub_4BE980(fd, (char*)&f188, 4);
    sub_4BE980(fd, (char*)&f18c, 4);
    sub_4BE980(fd, (char*)&f190, 1);
    if (g_6611fc >= 10.49f)
        sub_4BE980(fd, (char*)&f1b1, 1);
    else
        f1b1 = 0;
    if (g_6611fc >= 10.73f)
        sub_4BE980(fd, (char*)&idx, 4);
    else
        idx = -1;
    f1b4 = idx >= 0 ? tbl2[idx] : 0;
    if (g_6611fc >= 9.07f) {
        sub_4BE980(fd, (char*)&f194, 4);
        sub_4BE980(fd, (char*)&f198, 1);
        sub_4BE980(fd, (char*)&f19c, 4);
        sub_4BE980(fd, (char*)&f1a0, 4);
        sub_4BE980(fd, (char*)&f1a4, 4);
    } else {
        f194 = 1.0f;
        f198 = 10;
        f19c = 2.0f;
        f1a0 = 0.5f;
        f1a4 = 1.0f;
    }
    if (g_6611fc >= 9.08f)
        sub_4BE980(fd, (char*)&f1a8, 4);
    else
        f1a8 = -1;
    if (g_6611fc >= 9.2f) {
        sub_4BE980(fd, (char*)&f1ac, 4);
        sub_4BE980(fd, (char*)&f1b0, 1);
    } else {
        f1ac = -1;
        f1b0 = 0;
    }
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&f184, 2);
        return 1;
    }
    f184 = -1;
    if (attrs_124) {
        for (int j = 0; j < attr_count_122; j++) {
            if (attrs_124[j].type == 3 && attrs_124[j].value > f184)
                f184 = attrs_124[j].value;
        }
    }
    if (f184 == -1)
        f184 = f120;
    f15c = 0;
    if (attrs_124) {
        for (int j = 0; j < attr_count_122; j++) {
            if (attrs_124[j].type == 4 && attrs_124[j].value > f15c)
                f15c = attrs_124[j].value;
        }
    }
    return 1;
#endif
}

#include "app/Tc4095A0.hpp"

#pragma optimize("s", off)
extern void __stdcall sub_409600(int a1, int a2);

#include "sim/C_539A60.hpp"
