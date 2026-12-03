#include "C_vt62B308.hpp"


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