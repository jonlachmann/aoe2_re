// C_vt6236D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "C_vt6236D0.hpp"
#include "matched_mem.h"
#include <math.h>


class T4BF1C0 {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
};
struct S4C2900Rec {
    int x;                        // +0x00
    int y;                        // +0x04
    int radius;                   // +0x08
    int weight;                   // +0x0C
};
class C_vt623804 : public C_cluster_4BF6B0 {
public:
    char pad_38[0x984 - 0x38];
    S4C2900Rec rec_984[99];       // +0x984..+0xFB4 (99 0x10-byte records)
    int count_fb4;                // +0xFB4 record count (object ends at 0xFB8)
    C_vt623804* Init_4C25B0(int a1, int a2, int a3);
    void M_4C2900();
};

extern int __cdecl sub_5FCA45();   // rand


// 0x4C02F0 — vtable-0x6236D0 constructor: base init 4BF1C0(a1,a2,1), copy
// the 0x4C4-byte block arg3 to +0x38, literal vtable store, +0x24 = 1.75f.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C02F0)
C_vt6236D0* C_vt6236D0::Init_4C02F0(int a1, int a2, T4C02F0Data data)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x6236d0;
    memcpy((char*)this + 0x38, &data, 0x4c4);
    *(float*)((char*)this + 0x24) = 1.75f;
    return this;
}
#pragma function(memcpy)

// 0x4C0330 — run the 4C0380 reset, then repeat 4C0630 a random-scaled count
// based on the +0x38 start and +0x3C range; returns 1.
//
// WIP: random-scale math only. The original inlines one-operand `imul ecx`
// with eax=0x80010003, then `add edx,ecx; sar edx,0xE` and a sign fixup
// (80 vs 69). Writing `__int64 v = (__int64)(rand()*span) * 0x180010003`
// instead made VC6 call the allmul helper (push/push/push/push/call); candidate
// division/multiply shapes still to try before spending more here.
WIP_FUNC(0x4C0330)
char C_vt6236D0::M_4C0330()
{
    M_4C0380();
    int start = f38;
    int span = f3c - start;
    int r = sub_5FCA45();
    __int64 v = (__int64)(r * span) * 0x180010003;
    int d = (int)(v >> 46);
    int count = start + d;
    for (int i = count; i > 0; i--)
        M_4C0630();
    return 1;
}

#pragma function(memset)

// 0x4C09F0 — clear and unlink the occupied cells inside the square around
// (a1,a2) with radius a3, on the 3x3-band coordinate scale: lower bounds clamp
// to 0, upper bounds to width/3-1 and height/3-1, then walk the bands row by
// row (countdown) and clear/unlink each occupied cell inside.
// WIP (240 vs 235): logic and call sequence exact; only allocation/slots differ.
// Original reserves an 8-byte frame for the two width/height division temps
// ([esp+0x10]/[esp+0x14]), loads the args after those divisions (a1->edi,
// a2->edx, a3->eax), stores x1/count/yoff into the three dead arg slots
// [esp+0x1c]/0x20/0x24, and keeps x0 in ebx/x1 in ebp. Ours computes the same
// math but pushes `ecx` for the frame (no sub esp,8), loads args early and
// reuses different slots. Tried: w3/h3 first vs coordinate locals first, y1
// declared early, count-before-yoff; all stay 240 with the same rotation.
WIP_FUNC(0x4C09F0)
void C_vt6236D0::M_4C09F0(int a1, int a2, int a3)
{
    int w3 = width / 3 - 1;
    int h3 = height / 3 - 1;
    int x0 = a1 - a3;
    int y0 = a2 - a3;
    int x1 = a1 + a3;
    int y1 = a2 + a3;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 > w3)
        x1 = w3;
    if (y1 > h3)
        y1 = h3;
    if (y0 > y1)
        return;
    int yoff = y0 * 4;
    int count = y1 - y0 + 1;
    while (count != 0)
    {
        if (x0 > x1)
        {
            yoff += 4;
            count--;
            continue;
        }
        for (int x = x0; x <= x1; x++)
        {
            char* occ = (char*)*(int*)((char*)pool_2c + yoff);
            if (occ[x] != 0)
            {
                occ[x] = 0;
                Unlink_4BF810((GridNode4BF6B0*)((char*)*(GridNode4BF6B0**)((char*)rows + yoff)
                    + x * 0x18));
            }
        }
        yoff += 4;
        count--;
    }
}

// 0x4C25B0 — vtable-0x623804 constructor: base init 4BF1C0(a1,a2,1), copy the
// 0x3E0-dword block from a3 to +0x38, literal vtable store, +0x24 = 1.5f.
// (Caller 0x4C1487 passes a1=ecx_value, a2=esi, a3=esi+0x4798; the post-call
// reload at [esp+0x18] is a3.)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C25B0)
C_vt623804* C_vt623804::Init_4C25B0(int a1, int a2, int a3)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623804;
    memcpy((char*)this + 0x38, (void*)a3, 0x3e0 * 4);
    *(float*)((char*)this + 0x24) = 1.5f;
    return this;
}
#pragma function(memcpy)

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4c99c0 {
public:
    void Other_4c99c0();
};
class Sd4C25F0 {
public:
    Sd4C25F0* D_4C25F0(int flags);
};
MATCH_FUNC(0x4C25F0)
Sd4C25F0* Sd4C25F0::D_4C25F0(int flags)
{
    ((Td4c99c0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4C2900 — clear the occupancy grid, then grade each cell from the 99
// {x,y,radius,weight} records at +0x984: distance = sqrt(dx^2+dy^2), and for
// records whose radius exceeds it add weight*(radius-distance) to the sum;
// a sum above 0x64 becomes 0x65, otherwise the low byte is stored.
#pragma intrinsic(memset)
WIP_FUNC(0x4C2900)
// WIP (256 vs 244): semantics match; original keeps count on [esp+0x14],
// this in ebp, y in ebx (ours: count [esp+0x14], this in ebx, y in ebp).
// Tried hoisting y/x definitions, x-before-y declaration, hoisted key/base
// pointer, permute.py (best 33) — all keep the this/y rotation.
void C_vt623804::M_4C2900()
{
    memset(pool_28, 0, width * height);
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int sum = 0;
            int* p = (int*)((char*)this + 0x988);
            for (int i = count_fb4; i > 0; i--, p += 4)
            {
                int dx = x - p[-1];
                int dy = y - p[0];
                if (dx < 0)
                    dx = -dx;
                if (dy < 0)
                    dy = -dy;
                int d = (int)sqrt((double)(dx * dx + dy * dy));
                int rem = p[1] - d;
                if (rem > 0)
                    sum += p[2] * rem;
            }
            if (sum > 0x64)
                ((unsigned char*)pool_2c[y])[x] = 0x65;
            else
                ((unsigned char*)pool_2c[y])[x] = (unsigned char)sum;
        }
    }
}
#pragma function(memset)
