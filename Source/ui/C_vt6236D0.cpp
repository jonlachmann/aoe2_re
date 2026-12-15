// C_vt6236D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "C_vt6236D0.hpp"
#include "matched_mem.h"
#include <math.h>


#include "ui/T4BF1C0.hpp"
struct S4C2900Rec {
    int x;                        // +0x00
    int y;                        // +0x04
    int radius;                   // +0x08
    int weight;                   // +0x0C
};
struct S4C2610Rec { int v[6]; };   // 0x18-byte placement record
struct S4C2610Map { void Settle_47E0D0(int x0, int y0, int x1, int y1, unsigned char h); };
class C_vt623804 : public C_cluster_4BF6B0 {
public:
    S4C2610Rec rec_38[99];        // +0x38..+0x980
    int count_980;                // +0x980 record count
    S4C2900Rec rec_984[99];       // +0x984..+0xFB4 (99 0x10-byte records)
    int count_fb4;                // +0xFB4 record count (object ends at 0xFB8)
    C_vt623804* Init_4C25B0(int a1, int a2, int a3);
    void M_4C2900();
    char Gen_4C2610();
    char Place_4C2B50(S4C2610Rec r);
    float M_4C2A00(int t, int x, int y);   // 0x4C2A00 (thiscall at this site)
};
class RmMap_4C2790 {
public:
    unsigned char Check_4C2790(unsigned char terr, int x, int y, int radius,
        unsigned char need, unsigned char minElev);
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
// The random-scale math needs rand in the *left* operand of the multiply, so
// VC6 emits `call rand; mov ecx,eax` then derives (f3c - start) into eax; the
// inlined `/32767` one-operand imul and sign fixup then land byte-exact.
MATCH_FUNC(0x4C0330)
char C_vt6236D0::M_4C0330()
{
    M_4C0380();
    int start = f38;
    int d = (sub_5FCA45() * (f3c - start)) / 32767;
    int count = start + d;
    for (int i = count; i > 0; i--)
        M_4C0630();
    return 1;
}

// 0x4C0380 — rebuild the grid occupancy/list from the map terrain. Divides
// width/height into 3x3 bands; a band whose nine tiles share one elevation and
// contain no special terrain increments the +0x2C row cell and pushes it into
// the +0x4FC head list, otherwise it merges through 4C09F0 (when a special
// terrain was seen) and clears the cell. The +0x54 99-entry source-triple table
// is merged next, then isolated occupied cells are cleared/unlinked.
//
// WIP: frame/local layout + loop peeling. Original frame 0x24 with locals at
// +0x3 special byte, +0x4 x, +0x8 y, +0xC w3, +0x10 xoff, +0x14 yoff,
// +0x18 h3, +0x1C elevation byte temp, +0x20 rowcnt; elevation stays in ecx and
// ok in dl. Drive: band ptr in edi, tile ptr in esi, cell-index x reloaded from
// +0x4. Original peels the first x iteration (separate duplicated prefix at
// 0x0091-0x00A4, backedge 0x052A jumps to 0x007B `xor edi,edi` then 0x007D),
// while ours is 0x20 frame / 688 bytes and keeps band in esi/xoff at +0xC.
// permute --pragmas best score 165; climb tried declarations/type swaps.
WIP_FUNC(0x4C0380)
void C_vt6236D0::M_4C0380()
{
    int w3 = width / 3;
    int h3 = height / 3;
    ClearLinks_4BF840();
    Set_4BF6B0((int*)((char*)this + 0x4fc));
    memset(pool_28, 0x01010101, width * height);
    for (int y = 0; y < h3; y++)
    {
        for (int x = 0; x < w3; x++)
        {
            int elev = -1;
            char ok = 1;
            char special = 0;
            MapTile4BF6B0** band = tiles + y * 3;
            for (int ry = 0; ry < 3; ry++)
            {
                MapTile4BF6B0* row = band[ry];
                MapTile4BF6B0* t = row + x * 3;
                for (int rx = 0; rx < 3; rx++, t++)
                {
                    int terrain = t->terrain;
                    if (terrain == 1 || terrain == 0x16 || terrain == 0x17
                        || terrain == 4)
                    {
                        ok = 0;
                        special = 1;
                    }
                    else
                    {
                        int e = t->elevation;
                        if (elev < 0)
                            elev = e;
                        else if (elev != e)
                            ok = 0;
                    }
                }
            }
            int* cells = (int*)((int*)pool_2c)[y];
            if (ok)
            {
                char* c = (char*)cells + x;
                if (*c != 0)
                {
                    *c = *c + 1;
                    Push_4BF700((GridNode4BF6B0*)((char*)this + 0x4fc),
                                x, y, 0, 0);
                }
            }
            else
            {
                if (special)
                    M_4C09F0(x, y, f4c);
                *(char*)((char*)cells + x) = 0;
            }
        }
    }
    for (int i = 0; i < count_4f8; i++)
    {
        int a = src_54[i].a / 3;
        int b = src_54[i].b / 3;
        int c = src_54[i].c / 3;
        M_4C09F0(a, b, c + 2);
    }
    for (int y2 = 0; y2 < h3; y2++)
    {
        int* cells2 = (int*)((int*)pool_2c)[y2];
        for (int x2 = 0; x2 < w3; x2++)
        {
            if (*(char*)((char*)cells2 + x2) == 0)
                continue;
            if (y2 > 0 && *(char*)((int*)((int*)pool_2c)[y2 - 1] + x2) != 0)
                continue;
            if (x2 > 0 && *(char*)((char*)cells2 + x2 - 1) != 0)
                continue;
            if (y2 < h3 - 1 && *(char*)((int*)((int*)pool_2c)[y2 + 1] + x2) != 0)
                continue;
            if (x2 < w3 - 1 && *(char*)((char*)cells2 + x2 + 1) != 0)
                continue;
            *(char*)((char*)cells2 + x2) = 0;
            Unlink_4BF810(rows[y2] + x2);
        }
    }
    M_4BF890((GridNode4BF6B0*)((char*)this + 0x4fc));
}
#pragma function(memset)

// 0x4C09F0 — clear and unlink the occupied cells inside the square around
// (a1,a2) with radius a3, on the 3x3-band coordinate scale: lower bounds clamp
// 0x4C0630 — one random walk: pop occupied start cells off the +0x4FC list,
// then step up to a random length in [+0x40,+0x44) along a turning direction
// (4C0910 tries dir, dir+1, dir-1 and, on the first step only, dir-2),
// collecting cells in a local list; finally draw each segment through the
// +0x0C map's slots 0x10/0x20 and clear the cells around it (4C09F0).
class T4C0630Map {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Line_10(int x0, int y0, int x1, int y1, int a5, int a6);
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void Line_20(int x0, int y0, int x1, int y1, int a5, int a6);
};
MATCH_FUNC(0x4C0630)
void C_vt6236D0::M_4C0630()
{
    int lo = f40;
    int x = 0;
    int y = 0;
    int px = -1;
    int py = -1;
    int len = sub_5FCA45() * (f44 - lo) / 32767 + lo;
    char first = 1;
    if (head_4fc.next == 0 || len < 3)
        return;
    GridNode4BF6B0 node;
    Set_4BF6B0((int*)&node);
    int c;
    GridNode4BF6B0* head = &head_4fc;
    while (1)
    {
        Pop_4BF790(head, &x, &y, &c);
        if (((unsigned char**)pool_2c)[y][x] != 0)
            break;
        if (head_4fc.next == 0)
            return;
    }
    int terr = ((unsigned char**)pool_2c)[y][x];
    Push_4BF700(&node, x, y, 0, 0);
    ((unsigned char**)pool_2c)[y][x] = 0;
    int dir = sub_5FCA45() * 4 / 32767;
    for (int i = 0; i < len; i++)
    {
        char stuck = 0;
        int r = sub_5FCA45() * 100 / 32767;
        if (r < f48 >> 1)
        {
            if (dir <= 0)
                dir = 3;
            else
                dir--;
        }
        else if (r < f48)
        {
            if (dir >= 3)
                dir = 0;
            else
                dir++;
        }
        if (!M_4C0910(dir, &x, &y, terr))
            if (!M_4C0910(dir + 1, &x, &y, terr))
                if (!M_4C0910(dir - 1, &x, &y, terr))
                {
                    if (first)
                    {
                        if (!M_4C0910(dir - 2, &x, &y, terr))
                            stuck = 1;
                    }
                    else
                        stuck = 1;
                }
        first = 0;
        if (stuck)
            break;
        Push_4BF700(&node, x, y, 0, 0);
        ((unsigned char**)pool_2c)[y][x] = 0;
    }
    while (node.next != 0)
    {
        Pop_4BF790(&node, &x, &y, &c);
        if (px == -1)
        {
            px = x;
            py = y;
        }
        ((T4C0630Map*)map)->Line_10(px * 3 + 1, py * 3 + 1, x * 3 + 1, y * 3 + 1, 1, 0x10);
        ((T4C0630Map*)map)->Line_20(px * 3 + 1, py * 3 + 1, x * 3 + 1, y * 3 + 1, 0, 0);
        px = x;
        py = y;
        M_4C09F0(x, y, f50);
    }
}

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

// 0x4C0910 — step one tile along direction dir%3 (0:-y, 1:+x, 2:+y, 3:-x)
// inside the width/3 x height/3 band; return 1 when the stepped cell's byte at
// pool_2c[y][x] equals terr, storing the new x/y, else 0.
// WIP: modulo arm folds q*4 - q down to 3q (lea [q+q*2]; sub) where the
// original keeps lea [q*4]; sub; neg; add; tried q*4 separate locals, d += q-q*4,
// named -3q forms and unsigned -3u, all fold. Also the goto-fail epilogue lands
// before the success tail (original keeps success first and fail after it).
WIP_FUNC(0x4C0910)
char C_vt6236D0::M_4C0910(int dir, int* px, int* py, int terr)
{
    int x = *px;
    int y = *py;
    int d = dir;
    char* row;
    unsigned char cell;
    if (d > 3)
    {
        unsigned q = (unsigned)(d - 1) / 3;
        d += q - q * 4;
    }
    if (d < 0)
    {
        unsigned q = (unsigned)(2 - d) / 3;
        d += q * 3;
    }
    switch (d)
    {
    case 0:
        if (y <= 0)
            goto fail;
        y--;
        break;
    case 1:
        if (x >= width / 3 - 1)
            goto fail;
        x++;
        break;
    case 2:
        if (y >= height / 3 - 1)
            goto fail;
        y++;
        break;
    case 3:
        if (x <= 0)
            goto fail;
        x--;
        break;
    }
    row = *(char**)((char*)pool_2c + y * 4);
    cell = row[x];
    if (cell != terr)
        goto fail;
    *px = x;
    *py = y;
    return 1;
fail:
    return 0;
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
MATCH_FUNC(0x4C25F0)
C_vt6236D0* C_vt6236D0::D_4C25F0(int flags)
{
    ((Td4c99c0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4C2610 — generate: reset the node links; with records, clear the
// elevation byte of every map tile, grade the occupancy grid (0x4C2900), then
// place each of the +0x38 records (0x4C2B50, by value) and settle the whole
// map's heights (0x47E0D0 with step 8). Returns 1.
MATCH_FUNC(0x4C2610)
char C_vt623804::Gen_4C2610()
{
    ClearLinks_4BF840();
    if (count_980 > 0)
    {
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
                tiles[y][x].elevation = 0;
    }
    M_4C2900();
    for (int i = 0; i < count_980; i++)
    {
        Place_4C2B50(rec_38[i]);
        ((S4C2610Map*)map)->Settle_47E0D0(0, 0, width - 1, height - 1, 8);
    }
    return 1;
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

// 0x4C2B50 — raise one hill record: r.v[2] (<= 999) seeds from the cells
// matching terrain v[5] / elevation v[4] (4C2A20) that pass 4C26C0, each
// marked with height v[1] and given its own node list; then grow every seed
// list round-robin (keys rand%100 + 4C2A00 score) until v[0] tiles are raised.
// WIP (1248 vs 1245, 42 lines): control flow/calls exact. Left: stack slots
// (orig hm1 [esp+0x2c], c [0x30], wm1 [0x34]; ours wm1/hm1/c), the grow loop
// entry puts `lea ebx,nodes` before its jle, and the cell setup keeps y*4 in
// edi / cell in ebp (ours swapped, x loaded earlier). Tried declaration
// orders, index vs pointer list loop, row+x cell form; permute 6x60 flat.
WIP_FUNC(0x4C2B50)
char C_vt623804::Place_4C2B50(S4C2610Rec r)
{
    GridNode4BF6B0 nodes[1000];
    GridNode4BF6B0 head;
    int x, y, c;
    int placed = 0;
    int wm1 = width - 1;
    int hm1 = height - 1;
    if (r.v[2] > 999)
        r.v[2] = 999;
    for (int k = 0; k < r.v[2]; k++)
        Set_4BF6B0((int*)&nodes[k]);
    Set_4BF6B0((int*)&head);
    M_4C2A20(&head, (unsigned char)r.v[5], (unsigned char)r.v[4]);
    int radius = (int)sqrt((float)r.v[0] / r.v[2]) / 2;
    if (radius < 2)
        radius = 2;
    for (int i = 0; i < r.v[2];)
    {
        if (!Pop_4BF790(&head, &x, &y, &c))
            break;
        if (((unsigned char**)pool_2c)[y][x] == 0
            && M_4C26C0(x, y, (unsigned char)r.v[5], (unsigned char)r.v[4], r.v[3]))
        {
            M_4C2AD0(x, y, radius);
            tiles[y][x].elevation = (unsigned char)r.v[1];
            if (x > 0)
                Push_4BF700(&nodes[i], x - 1, y, 0, 0);
            if (y > 0)
                Push_4BF700(&nodes[i], x, y - 1, 0, 0);
            if (x < width - 1)
                Push_4BF700(&nodes[i], x + 1, y, 0, 0);
            if (y < height - 1)
                Push_4BF700(&nodes[i], x, y + 1, 0, 0);
            placed++;
            i++;
        }
    }
    char done;
    do
    {
        done = 1;
        GridNode4BF6B0* list = nodes;
        for (int k = r.v[2]; k > 0; k--, list++)
        {
            if (placed >= r.v[0])
                continue;
            if (!Pop_4BF790(list, &x, &y, &c))
                continue;
            done = 0;
            int yy = y;
            unsigned char* cell = &((unsigned char**)pool_2c)[yy][x];
            if (*cell <= sub_5FCA45() * 100 / 32767)
            {
                MapTile4BF6B0* t = &tiles[yy][x];
                int t2 = ((RmMap_4C2790*)this)->Check_4C2790((unsigned char)r.v[1], x, y,
                    r.v[3], (unsigned char)r.v[5], (unsigned char)r.v[4]);
                if (t->elevation == r.v[4] && t2 > 0)
                {
                    float f = M_4C2A00(t2, x, y);
                    t->elevation = (unsigned char)r.v[1];
                    int rr;
                    if (x > 0 && t[-1].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x - 1, y, 0, (float)rr + f);
                    }
                    if (x < wm1 && t[1].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x + 1, y, 0, (float)rr + f);
                    }
                    if (y > 0 && (t - width)->elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x, y - 1, 0, (float)rr + f);
                    }
                    if (y < hm1 && t[width].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x, y + 1, 0, (float)rr + f);
                    }
                    placed++;
                }
            }
            else
                *cell = 0x65;
        }
    } while (!done);
    for (int m = 0; m < r.v[2]; m++)
        M_4BF6E0(&nodes[m]);
    return 1;
}
