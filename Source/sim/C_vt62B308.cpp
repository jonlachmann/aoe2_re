#include "C_vt62B308.hpp"
#include "ui/C_vt6213C0.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5995b0 {
public:
    void Other_5995b0();
};
class Sd599550 {
public:
    Sd599550* D_599550(int flags);
};
MATCH_FUNC(0x599550)
Sd599550* Sd599550::D_599550(int flags)
{
    ((Td5995b0*)this)->Other_5995b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5995C0)
void C_vt62B308::M_5995C0()
{
    ((T47BED0*)this)->Init_47BED0();
}

MATCH_FUNC(0x5995B0)
void C_vt62B308::Init_5995B0()
{
    *(int*)((char*)this) = 0x62b308;
    ((T47BC70*)this)->Init_47BC70();
}

// 0x5998F0 — draw the clamped a3-wide box around (a1,a2); the lit path uses
// a2 as the tile id, the unlit path uses a4.
class T59ABF0 {
public:
    bool M_59ABF0(int a4);
};
class T59AF30 {
public:
    bool M_59AF30(int x, int y);
};
class T481AA0 {
public:
    void M_481AA0(void* p, int x, int y, int a4, int a5, int a6);
};
MATCH_FUNC(0x5998F0)
bool C_vt62B308::M_5998F0(int a1, int a2, int a3, int a4)
{
    int x0 = a1 - a3;
    int x1 = a1 + a3;
    int y0 = a2 - a3;
    int y1 = a3 + a2;

    if (x0 < 0)
        x0 = 0;
    if (x1 >= *(int*)((char*)this + 8))
        x1 = *(int*)((char*)this + 8) - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= *(int*)((char*)this + 0xc))
        y1 = *(int*)((char*)this + 0xc) - 1;

    if (((T59ABF0*)this)->M_59ABF0(a4))
    {
        for (int yy = y0; yy <= y1; yy++)
        {
            for (int xx = x0; xx <= x1; xx++)
            {
                if (((T59AF30*)this)->M_59AF30(xx, yy))
                    ((T481AA0*)this)->M_481AA0(*(void**)((char*)this + 0x8ee8), xx, yy, a4, 0, 0);
            }
        }
    }
    else
    {
        for (int yy = y0; yy <= y1; yy++)
        {
            for (int xx = x0; xx <= x1; xx++)
                ((T481AA0*)this)->M_481AA0(*(void**)((char*)this + 0x8ee8), xx, yy, a4, 0, 0);
        }
    }
    return true;
}

// 0x5999F0 — clamp helper call, then normalise the two diagonal point pairs
// around the radius a5 and forward to the 0x59B0E0 drawer (this in ecx).
class T47EB50 {
public:
    void M_47EB50(int x0, int y0, int x1, int y1, int r, int a6);
};
class T59B0E0 {
public:
    void M_59B0E0(int x0, int y0, int x1, int y1, int a5, int a6);
};
MATCH_FUNC(0x5999F0)
bool C_vt62B308::M_5999F0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    ((T47EB50*)this)->M_47EB50(a1, a2, a3, a4, a5, a6);

    if (a1 < a3)
    {
        a1 -= a5;
        a3 += a5;
    }
    else
    {
        int t = a1;
        a3 -= a5;
        a1 = a3;
        a3 = t + a5;
    }

    if (a2 < a4)
    {
        a2 -= a5;
        a4 += a5;
    }
    else
    {
        int t = a2;
        a4 -= a5;
        a2 = a4;
        a4 = t + a5;
    }

    ((T59B0E0*)this)->M_59B0E0(a1 - 2, a2 - 2, a3 + 2, a4 + 2, 1, a6);
    return true;
}

// 0x599DD0 — compute the +0x9180 table entry index from (a1..a4), then store
// a5..a8, the float a9 at +0x91A0, a10 at +0x91A4, and a1..a4 at +0x9190..9C.
MATCH_FUNC(0x599DD0)
void C_vt62B308::M_599DD0(int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, int a8, float a9, int a10)
{
    int i = a2 + a1 * 4;
    i = a3 + i * 4;
    i = a4 + i * 4 + 0x55;

    int j = i * 5;
    int* p = (int*)((char*)this + j * 8);

    *(int*)((char*)p + 0x9180) = a5;
    *(int*)((char*)p + 0x9184) = a6;
    *(int*)((char*)p + 0x9188) = a7;
    *(int*)((char*)p + 0x918c) = a8;
    *(float*)((char*)this + (i * 5 + 0x1234) * 8) = a9;
    *(int*)((char*)p + 0x91a4) = a10;
    int* q = (int*)((char*)p + 0x9190);
    q[0] = a1;
    q[1] = a2;
    q[2] = a3;
    q[3] = a4;
}

// 0x599FD0 — find the +0x9180 entry whose stored pair (a5,a6) or (a7,a8)
// matches the item's (word at [ptr+8]+0x10, byte at item+0x35) and copy that
// entry's +0x9190 tuple to out. Zero out when no item or no hit.
// WIP: the two zero-out exits use four distinct zero registers in the original
// (xor ebp/ebx/edx/esi, out = ebp,ebx,edx,esi; no-hit = ebp,ebx,ecx,ecx) while
// VC6 coalesces our literal/local zeros into one ebp and drops push ebx/esi.
// Tried literal stores, four int locals, early-out branch: all coalesce.
struct S599FD0Inner {
    char pad_0[0x10];
    short word_10;
};
struct S599FD0Item {
    char pad_0[8];
    S599FD0Inner* ptr_8;
    char pad_C[0x29];
    unsigned char field_35;
};
WIP_FUNC(0x599FD0)
void C_vt62B308::M_599FD0(int* out, S599FD0Item* item)
{
    if (item == 0)
    {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        return;
    }

    int key = item->field_35;
    int w = item->ptr_8->word_10;
    int* p = (int*)((char*)this + 0x9184);
    int i = 0;
    for (;;)
    {
        if (p[-1] == w && p[0] == key)
            break;
        if (p[1] == w && p[2] == key)
            break;
        if (++i >= 0x100)
            break;
        p = (int*)((char*)p + 0x28);
    }
    if (i >= 0x100)
    {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        return;
    }
    int* src = (int*)((char*)this + i * 40 + 0x9190);
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
}

// 0x59A080 — index the +0x9EC8 table by (a1,a2,a3,a4) scaled 8 and return
// whether that pointer entry is non-negative.
// WIP: only the first pair's load/lea registers differ — original has
// eax=a1, edx=a2, lea [edx+eax*4]; ours has eax=a2, edx=a1, lea [eax+edx*4].
// Both operand orders of the source expression give ours' swap.
WIP_FUNC(0x59A080)
bool C_vt62B308::M_59A080(int a1, int a2, int a3, int a4)
{
    int i;
    i = a1 * 4;
    i += a2;
    i = a3 + i * 4;
    i = a4 + i * 4;
    i = i * 5;
    int v = *(int*)((char*)this + i * 8 + 0x9ec8);
    return v >= 0;
}

// 0x59AB70 — refresh the +0x916C..+0x917C cell record when the divided
// (a1,a2) cell differs, then forward the six bounds to the inherited line
// drawer and report success.
MATCH_FUNC(0x59AB70)
bool C_vt62B308::M_59AB70(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (*(int*)((char*)this + 0x9174) != a1 / 3 ||
        *(int*)((char*)this + 0x9178) != a2 / 3)
    {
        *(int*)((char*)this + 0x916c) = -1;
        *(int*)((char*)this + 0x9170) = -1;
        *(int*)((char*)this + 0x9174) = -1;
        *(int*)((char*)this + 0x9178) = -1;
        *(int*)((char*)this + 0x917c) = -1;
    }
    ((C_vt6213C0*)this)->Line_47EEE0(a1, a2, a3, a4, a5, a6);
    return 1;
}

// 0x599820 — build the 0x5720-byte C_vt4CA000 object (ctor 4CA000 with a1) and
// store it at +0x8EE4.
#ifndef MATCHED_NATIVE
class TNew599820 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599820(int a1);
};
MATCH_FUNC(0x599820)
void C_vt62B308::Vt_599820(int a1)
{
    *(void**)((char*)this + 0x8ee4) = (void*)new TNew599820(a1);
}

// 0x599880 — build the 0x5720-byte C_vt4C9FA0 object (ctor 4C9FA0 with the
// arguments pushed a1,a4,a3,a2) and store it at +0x8EE4.
class TNew599880 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599880(int p2, int p3, int p4, int p1);
};
MATCH_FUNC(0x599880)
void C_vt62B308::Vt_599880(int p1, int p2, int p3, int p4)
{
    *(void**)((char*)this + 0x8ee4) = (void*)new TNew599880(p2, p3, p4, p1);
}
#endif