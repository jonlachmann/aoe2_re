#include "C_vt62B308.hpp"
#include "ui/C_vt6213C0.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "ui/C_cluster_4ACA10.hpp"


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
    virtual void D_00(int flags);  // slot 0 deleting destructor
    char pad_4[0x8 - 0x4];
    S599FD0Inner* ptr_8;
    char pad_C[0x29];
    unsigned char field_35;
    char pad_36[0x38 - 0x36];
    float f_38;
    float f_3c;
};
WIP_FUNC(0x599FD0)
int* C_vt62B308::M_599FD0(int* out, S599FD0Item* item)
{
    if (item == 0)
    {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        return out;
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
        return out;
    }
    int* src = (int*)((char*)this + i * 40 + 0x9190);
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
    return out;
}

// 0x59A0C0 — look up the +0x9180 record for (a3..a6), compute the two
// values from the record floats, choose the (a5,a6)/(a7,a8) pair (a7 when
// random picks it), place it through the current player's +0xA4 slot,
// enqueue the 2x3 footprint cells on the player's +0xC0 vector, stamp the
// returned object's +0x35 byte and clear the footprint. 0 when out of range.
// WIP: logic/offsets/callees decode; 400 vs 383 bytes. Only register/frame
// allocation differs: original frame sub esp,0x14 with this in edi, a3 cached
// in eax, x/y at [esp+0xc]/[esp+0x10], v1/v2 at [esp+0x18]/[esp+0x1c] and obj
// reusing [esp+0x1c] after the late push ebp; ours sub esp,0xc with this in ebp
// /[esp+0x28], a3/a4 in edx/ecx and f1 stored at [esp+0x20]. Tried if(x<0)
// early-return, success-first `if(x>=0){...} return 0;` (both 400, success-first
// rotates the arg preloads more) and locals/definition orders.
extern int __cdecl rand_5FCA45();
struct S59A0PlayerVT {
#define S59AVT4(n) virtual void p##n##0(); virtual void p##n##1(); virtual void p##n##2(); virtual void p##n##3();
    S59AVT4(0) S59AVT4(4) S59AVT4(8) S59AVT4(12) S59AVT4(16)
    S59AVT4(20) S59AVT4(24) S59AVT4(28) S59AVT4(32) S59AVT4(36)
#undef S59AVT4
    virtual void p400();
    virtual int V41(int id, int a, float b, int c, int d);  // +0xA4
};
WIP_FUNC(0x59A0C0)
int C_vt62B308::M_59A0C0(S59A0Rect r, int a5, int a6)
{
    int i = r.f3 + r.f2 * 4;
    i = a5 + i * 4;
    i = a6 + i * 4 + 0x55;
    int j = i * 5;
    int* p = (int*)((char*)this + j * 8);

    float f1 = (float)(r.f0 * 3) + *(float*)((char*)this + (i * 5 + 0x1234) * 8);
    float f2 = (float)(r.f1 * 3) + *(float*)((char*)p + 0x91a4);

    int x;
    int y;
    if (*(int*)((char*)p + 0x9188) > -1 && rand_5FCA45() * 2 > 0x7fff)
    {
        x = *(int*)((char*)p + 0x9188);
        y = *(int*)((char*)p + 0x918c);
    }
    else
    {
        x = *(int*)((char*)p + 0x9180);
        y = *(int*)((char*)p + 0x9184);
    }
    if (x < 0)
        return 0;

    C_TribeWorld* world = (C_TribeWorld*)((C_vt6213C0*)this)->world_8ee8;
    S59A0PlayerVT* player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];

    int obj = player->V41(x, r.f2, f2, 0, 0);
    int c = -1;
    int v2 = (int)f2;
    int v1 = (int)f1;
    do
    {
        int a = v1 + c;
        int b = v2 - 1;
        int n = 3;
        do
        {
            world = (C_TribeWorld*)((C_vt6213C0*)this)->world_8ee8;
            player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];
            ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(a, b);
            b++;
        } while (--n != 0);
        c++;
    } while (c < 2);

    if (obj != 0)
        *(unsigned char*)((char*)obj + 0x35) = (unsigned char)y;
    world->ClearFootprint_5C9E10(0, x, f1, f2, 1);
    return obj;
}

// 0x59A080 — index the +0x9EC8 table by (a1,a2,a3,a4) scaled 8 and return
// whether that pointer entry is non-negative.
// WIP: only the first pair's load/lea registers differ — original has
// eax=a1, edx=a2, lea [edx+eax*4]; ours has eax=a2, edx=a1, lea [eax+edx*4].
// Tried `a2+a1*4`, `a1*4+a2`, split `int i=a1; int j=a2; i=i*4+j`, and
// `i=a1*4; i+=a2;` — all give ours' swap (register-only plateau).
WIP_FUNC(0x59A080)
bool C_vt62B308::M_59A080(int a1, int a2, int a3, int a4)
{
    int i = a1 * 4;
    i += a2;
    i = a3 + i * 4;
    i = a4 + i * 4;
    i = i * 5;
    int v = *(int*)((char*)this + i * 8 + 0x9ec8);
    return v >= 0;
}

// 0x59A240 — move-to step for direction dir (0 east,1 west,2 south,3 north):
// bump/guard the cell coordinate against width/height, find the tile object at
// (x,y), pull its +0x9190 tuple into rect, add a 3x3 footprint around the
// object's float +0x38/+0x3c position to the current player's +0xC0 vector,
// destroy the object through its slot 0, zero rect[opposite-dir] and rebuild
// the footprint through 59A0C0(rect, x, y).
// WIP: logic/offsets/call shape decode; 368 vs 346 bytes. The first four args
// of 59A0C0 are one 4-int struct by value (callee arg homes +4..+0x10, a5/a6
// +0x14/+0x18; caller sub esp,0x10 then copies). Remaining diff is scheduling:
// original reserves the struct area (`sub esp,0x10`) and zeroes rect[k] BEFORE
// pushing x/y; ours pushes x/y first, then subs, so rect[k] lands at 0x2c not
// 0x24. Tried int[4] vs struct local, do-while vs for (both count-down ours) and
// value-index cast.
WIP_FUNC(0x59A240)
void C_vt62B308::M_59A240(int x, int y, int dir)
{
    switch (dir)
    {
    case 0:
        if (++x >= *(int*)((char*)this + 8))
            return;
        break;
    case 1:
        if (x <= 0)
            return;
        --x;
        break;
    case 2:
        if (y <= 0)
            return;
        --y;
        break;
    case 3:
        if (++y >= *(int*)((char*)this + 0xc))
            return;
        break;
    default:
        break;
    }

    S599FD0Item* found = M_599E60(x, y);
    int out[4];
    int* p = M_599FD0(out, found);
    S59A0Rect rect;
    rect.f0 = p[0];
    rect.f1 = p[1];
    rect.f2 = p[2];
    rect.f3 = p[3];
    if (found == 0)
        return;

    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            C_TribeWorld* world = (C_TribeWorld*)((C_vt6213C0*)this)->world_8ee8;
            S59A0PlayerVT* player = (S59A0PlayerVT*)world->players_4c[world->curr_player_94];
            ((S4AF060Vec*)((char*)player + 0xc0))->Add_4AEF90(
                (int)found->f_38 + rect.f0, (int)found->f_3c + j);
        }
    }

    found->D_00(1);
    int k = M_59A3B0(dir);
    ((int*)&rect)[k] = 0;
    M_59A0C0(rect, x, y);
}

// 0x59A3B0 — return the opposite direction (dir + 2 modulo 4).
MATCH_FUNC(0x59A3B0)
int C_vt62B308::M_59A3B0(int dir)
{
    int d = dir + 2;
    if (d >= 4)
        d -= 4;
    return d;
}

// 0x59A9B0 — re-seat the tile pair when it changed; validates the +8/+0xC
// bounds, snaps a partial neighbour back to its old tile when the modulo
// remainder is out of range, then drives the 0x59A3D0/0x59A3B0 slot pair.
// WIP: logic/offsets/callees decode; 400 vs 434 bytes. The gap is epilogue
// duplication: the original keeps a separate `pop edi/esi/ebp; mov al,1; pop
// ebx; ret` epilogue at 0x45 (inherited-true), 0xf0 (unchanged), 0x12a
// (oldx==-1) and 0x1a0 (tail), while ours cross-jumps the inherited-true,
// unchanged and final success exits into one shared 0x187 epilogue (~11 bytes
// x3). Tried explicit returns vs goto fail; VC6 keeps ours' merge.
class S59A3B0 {
public:
    int Wrap_59A3B0(int value);
};
class T59A9Vt {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15(int a1, int a2);   // slot +0x3C

    char M_59A9B0(int a1, int a2, int a3, int a4);
};

WIP_FUNC(0x59A9B0)
char C_vt62B308::M_59A9B0(int a1, int a2, int a3, int a4)
{
    int qx = a1 / 3;
    int qy = a2 / 3;
    if (((C_vt6213C0*)this)->M_47EED0(a1, a2, a3, a4))
        return 1;
    int oldx = *(int*)((char*)this + 0x916c);
    int oldy;
    int rx;
    int ry;
    int mode;
    int t1;
    int t2;
    *(int*)((char*)this + 0x9174) = qx;
    *(int*)((char*)this + 0x9178) = qy;
    if (oldx == qx && *(int*)((char*)this + 0x9170) == qy)
        goto fail;
    if (qx * 3 + 2 >= *(int*)((char*)this + 8))
        goto fail;
    if (qy * 3 + 2 >= *(int*)((char*)this + 0xc))
        goto fail;
    if (qx < 0)
        goto fail;
    if (qy < 0)
        goto fail;
    if (oldx != -1)
    {
        oldy = *(int*)((char*)this + 0x9170);
        if (oldy != -1)
        {
            rx = a1 - oldx * 3;
            ry = a2 - oldy * 3;
            if (rx >= 3 || rx <= -1)
                qy = oldy;
            else
            {
                if (ry < 3)
                {
                    if (ry > -1)
                        goto fail;
                }
                qx = oldx;
            }
        }
    }
    if (qx == oldx && qy == *(int*)((char*)this + 0x9170))
        return 1;
    if ((unsigned char)a4 != 0)
    {
        ((T59A9Vt*)this)->Vt_15(qx, qy);
        return 1;
    }
    if (oldx == -1)
    {
        *(int*)((char*)this + 0x916c) = qx;
        *(int*)((char*)this + 0x9170) = qy;
        *(int*)((char*)this + 0x917c) = oldx;
        return 1;
    }
    if (oldx < qx)
        mode = 0;
    else if (oldx > qx)
        mode = 2;
    else
    {
        oldy = *(int*)((char*)this + 0x9170);
        mode = 1;
        if (oldy >= qy)
            mode = 3;
    }
    t1 = M_59A3D0(oldx, *(int*)((char*)this + 0x9170), mode, 0,
                   *(int*)((char*)this + 0x917c));
    t2 = ((S59A3B0*)this)->Wrap_59A3B0(mode);
    *(int*)((char*)this + 0x917c) = t2;
    *(int*)((char*)this + 0x916c) = qx;
    *(int*)((char*)this + 0x9170) = qy;
    M_59A3D0(qx, qy, t2, t1, -1);
    return 1;

fail:
    return 0;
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

MATCH_FUNC(0x59ABF0)
char __stdcall sub_59ABF0(char a1)
{
    if (a1 == 1)
        return a1;
    if (a1 == 22)
        return 1;
    if (a1 == 4)
        return 1;
    if (a1 == 23)
        return 1;
    char result = (a1 == 26);
    return result;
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