// rge_rmm_cliff_generator.cpp: TU146 of the original link order (0x4C02F0-0x4C0AE0), low confidence; name: inferred: core vt:0x6236D0 RGE_RMM_Cliff_Generator.
// Classes: vt:0x6236D0; RMM cliff generator
// Assembled by Scripts/tu_move.py from Source/ui/C_vt6236D0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6236D0.cpp
// RGE_RMM_Cliff_Generator — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "C_vt6236D0.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include <math.h>

#include "ui/T4BF1C0.hpp"
#include "ui/C_vt623804.hpp"   // the elevation generator (0x4C25B0..0x4C2B50)
#include "ui/RmMap_4C2790.hpp"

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

#include "types/ui/C_cluster_4C25F0.h"
#include "vtable.h"

// 0x4C02F0 — vtable-0x6236D0 constructor: base init 4BF1C0(a1,a2,1), copy
// the 0x4C4-byte block arg3 to +0x38, literal vtable store, +0x24 = 1.75f.
MATCH_FUNC(0x4C02F0)
RGE_RMM_Cliff_Generator* RGE_RMM_Cliff_Generator::Init_4C02F0(PTRINT a1, PTRINT a2, T4C02F0Data data)
{
    this->Init_4BF1C0(a1, a2, 1);
    SET_VTABLE(this, 6236D0);
    memcpy((char*)this + OFF(RGE_RMM_Cliff_Generator, 0x38, 96), &data, 0x4c4);
    this->field_24 = 1.75f;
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
char RGE_RMM_Cliff_Generator::Generate_4C0330()
{
    BuildGrid_4C0380();
    int start = min_cliffs_38;
    int d = (rand_5FCA45() * (max_cliffs_3c - start)) / 32767;
    int count = start + d;
    for (int i = count; i > 0; i--)
        PlaceCliff_4C0630();
    return 1;
}

#pragma intrinsic(memset)
// 0x4C0380 - rebuild the 3x3-band grid from the map terrain: a band whose nine tiles share one elevation and hold no
// special terrain stores elevation + 1 and joins the +0x4FC list, else it is cleared (4C09F0 around it when special
// terrain was seen). Then the avoid areas are cleared and isolated cells dropped.
MATCH_FUNC(0x4C0380)
void RGE_RMM_Cliff_Generator::BuildGrid_4C0380()
{
    int y, x;
    int i;
    int rx, ry;
    int w3 = width / 3;
    int h3 = height / 3;
    int last = w3 - 1;
    int lasty = h3 - 1;
    ClearLinks_4BF840();
    InitNode_4BF6B0((int*)&head_4fc);
    memset(pool_28, 1, width * height);
    for (y = 0; y < h3; y++)
    {
        for (x = 0; x < w3; x++)
        {
            int elev = -1;
            char ok = 1;
            char special = 0;
            for (ry = 0; ry < 3; ry++)
            {
                for (rx = 0; rx < 3; rx++)
                {
                    MapTile4BF6B0* t = &tiles[y * 3 + ry][x * 3 + rx];
                    unsigned char tr = t->terrain;
                    if (tr == 1 || tr == 0x16 || tr == 0x17 || tr == 4)
                    {
                        ok = 0;
                        special = 1;
                    }
                    else
                    {
                        unsigned char e = t->elevation;
                        if (elev < 0)
                            elev = e;
                        else if (elev != e)
                            ok = 0;
                    }
                }
            }
            if (ok)
            {
                if (((char**)pool_2c)[y][x] != 0)
                {
                    ((char**)pool_2c)[y][x] = elev + 1;
                    Push_4BF700(&head_4fc, x, y, 0, 0);
                }
            }
            else
            {
                if (special)
                    ClearArea_4C09F0(x, y, terrain_dist_4c);
                ((char**)pool_2c)[y][x] = 0;
            }
        }
    }
    for (i = 0; i < avoid_count_4f8; i++)
        ClearArea_4C09F0(avoid_54[i].a / 3, avoid_54[i].b / 3, avoid_54[i].c / 3 + 2);
    for (y = 0; y < h3; y++)
    {
        for (x = 0; x < w3; x++)
        {
            if (((char**)pool_2c)[y][x])
            {
                if (y > 0 && ((char**)pool_2c)[y - 1][x])
                    continue;
                if (x > 0 && ((char**)pool_2c)[y][x - 1])
                    continue;
                if (y < lasty && ((char**)pool_2c)[y + 1][x])
                    continue;
                if (x < last && ((char**)pool_2c)[y][x + 1])
                    continue;
                ((char**)pool_2c)[y][x] = 0;
                Unlink_4BF810(&rows[y][x]);
            }
        }
    }
    TestShuffle_4BF890(&head_4fc);
}

#pragma function(memset)
MATCH_FUNC(0x4C0630)
void RGE_RMM_Cliff_Generator::PlaceCliff_4C0630()
{
    int lo = min_length_40;
    int x = 0;
    int y = 0;
    int px = -1;
    int py = -1;
    int len = rand_5FCA45() * (max_length_44 - lo) / 32767 + lo;
    char first = 1;
    if (head_4fc.next == 0 || len < 3)
        return;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    int c;
    GridNode4BF6B0* head = &head_4fc;
    while (1)
    {
        Pop_4BF790(head, &x, &y, &c);
        if (pool_2c[y][x] != 0)
            break;
        if (head_4fc.next == 0)
            return;
    }
    int terr = pool_2c[y][x];
    Push_4BF700(&node, x, y, 0, 0);
    pool_2c[y][x] = 0;
    int dir = rand_5FCA45() * 4 / 32767;
    for (int i = 0; i < len; i++)
    {
        char stuck = 0;
        int r = rand_5FCA45() * 100 / 32767;
        if (r < curliness_48 >> 1)
        {
            if (dir <= 0)
                dir = 3;
            else
                dir--;
        }
        else if (r < curliness_48)
        {
            if (dir >= 3)
                dir = 0;
            else
                dir++;
        }
        if (!Step_4C0910(dir, &x, &y, terr))
            if (!Step_4C0910(dir + 1, &x, &y, terr))
                if (!Step_4C0910(dir - 1, &x, &y, terr))
                {
                    if (first)
                    {
                        if (!Step_4C0910(dir - 2, &x, &y, terr))
                            stuck = 1;
                    }
                    else
                        stuck = 1;
                }
        first = 0;
        if (stuck)
            break;
        Push_4BF700(&node, x, y, 0, 0);
        pool_2c[y][x] = 0;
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
        ClearArea_4C09F0(x, y, spacing_50);
    }
}

// 0x4C0910 — step one tile along direction dir%3 (0:-y, 1:+x, 2:+y, 3:-x)
// inside the width/3 x height/3 band; return 1 when the stepped cell's byte at
// pool_2c[y][x] equals terr, storing the new x/y, else 0.
// The wrap is two `while` loops: VC6 turns them into the closed-form
// (d-1)/3 / (2-d)/3 steps with the original's `q*4 - q; neg; add`.
MATCH_FUNC(0x4C0910)
char RGE_RMM_Cliff_Generator::Step_4C0910(int dir, int* px, int* py, int terr)
{
    int x = *px;
    int y = *py;
    while (dir > 3)
        dir -= 3;
    while (dir < 0)
        dir += 3;
    switch (dir)
    {
    case 0:
        if (y <= 0)
            return 0;
        y--;
        break;
    case 1:
        if (x >= width / 3 - 1)
            return 0;
        x++;
        break;
    case 2:
        if (y >= height / 3 - 1)
            return 0;
        y++;
        break;
    case 3:
        if (x <= 0)
            return 0;
        x--;
        break;
    }
    if ((unsigned char)(*(char**)((char*)pool_2c + y * sizeof(void*)))[x] == terr)
    {
        *px = x;
        *py = y;
        return 1;
    }
    return 0;
}

// to 0, upper bounds to width/3-1 and height/3-1, then walk the bands row by
// row (countdown) and clear/unlink each occupied cell inside.
// Original bug kept: the y1 clamp tests x1 against height/3-1
// (`cmp ebp,[esp+0x14]` with x1 in ebp), so y1 is only clamped when x1 is.
MATCH_FUNC(0x4C09F0)
void RGE_RMM_Cliff_Generator::ClearArea_4C09F0(int a1, int a2, int a3)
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
    if (x1 > h3)
        y1 = h3;
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            if (((char**)pool_2c)[y][x] != 0)
            {
                ((char**)pool_2c)[y][x] = 0;
                Unlink_4BF810(&rows[y][x]);
            }
        }
    }
}
