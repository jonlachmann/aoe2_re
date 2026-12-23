#include "C_cluster_483790.hpp"
#include "ui/C_vt622368.hpp"   // player (view centre 0x5A5B10/0x5A5B50)
#include "sim/C_vt62B5A0.hpp"
#include <math.h>

typedef C_cluster_483790_Node Node483790;
typedef C_cluster_483790_Cell Cell483790;

// 0x4834F0 — constructor: keep the world and its tile rows, copy the n
// per-terrain costs, size the four quadtree levels (8x8-tile top cells, grids
// rounded up to 8) and build the whole map. The column loop runs over the
// level height (square maps only), as in the original.
// Was WIP (432 vs 429): register choice in the level loop only. The original
// keeps the level width in ebp and spills the column counter j to the dead
// n slot; ours keeps j in ebp and spills the width. Tried for/while j loops,
// reusing n as j, function-scope i/j, >>3<<3 rounding, levelH[i] bound.
// (Note: left = original keeps j in ebp and spills w8.) w8: lowering w8's
// weight (levelMaxX = levelW[i] - 1 and new(levelW[i] * 4)) gives j ebp and
// the w8 spill exactly (25 lines) but re-reads levelW; for-increment form,
// w8 = levelW[i] >> 1: worse.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W11-2: ralog: w8 prio 165 (ebp) vs j 148; no new lever tried. Recommend park.
// close-0: what-if w8 forced to 21/23 (below j) gives 14, not 0: not pure colour
// order. Per-iteration `cw = w8` copy, if+do j loop, a cell local: no change.
// 2026-12-22 wave 9: MATCH with every allocation as a new-expression (`new float[n]`, `new Cell**[4]`,
// `new Cell*[w8]`, `new Cell[h8]`; agent E's wave-9 lesson): each adds a $T range in its block, which
// moves w8 below j.
MATCH_FUNC(0x4834F0)
C_cluster_483790* C_cluster_483790::Ctor_4834F0(RGE_Game_World* w, float* costs, int n)
{
    world = w;
    rows = ((C_cluster_483790_Tile**)w->map_34->rows);
    open.next = 0;
    this->closed.next = 0;
    freeNodes = 0;
    terrainCount = n;
    if (n > 0) {
        terrainCost = new float[n];
        memcpy(terrainCost, costs, terrainCount * 4);
    } else {
        terrainCost = 0;
    }
    pad_04 = 8;
    width = world->map_34->width;
    height = world->map_34->height;
    maxX = width - 1;
    maxY = height - 1;
    int w8 = (width + 7) / 8 * 8;
    int h8 = (height + 7) / 8 * 8;
    if (w8 > 0 && h8 > 0) {
        levels = new C_cluster_483790_Cell**[4];
        for (int i = 0; i < 4; i++) {
            levelW[i] = w8;
            levelH[i] = h8;
            levelMaxX[i] = w8 - 1;
            levelMaxY[i] = h8 - 1;
            levels[i] = new C_cluster_483790_Cell*[w8];
            for (int j = 0; j < h8; j++)
                levels[i][j] = new C_cluster_483790_Cell[h8];
            w8 >>= 1;
            h8 >>= 1;
        }
    } else {
        levels = 0;
    }
    Rebuild_483790();
    Update_4838A0(0, 0, width, height);
    return this;
}

// 0x4836A0 — destructor body: free the cost table, the level grids and the
// node free list.
MATCH_FUNC(0x4836A0)
void C_cluster_483790::Dtor_4836A0()
{
    if (terrainCost)
        operator delete(terrainCost);
    if (levels) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < levelW[i]; j++)
                operator delete(levels[i][j]);
            operator delete(levels[i]);
        }
        operator delete(levels);
    }
    while (freeNodes) {
        C_cluster_483790_Node* nx = freeNodes->next;
        operator delete(freeNodes);
        freeNodes = nx;
    }
}

// 0x483740 — 1 unless the n costs equal the stored table (a different count
// also returns 1).
MATCH_FUNC(0x483740)
unsigned char C_cluster_483790::Same_483740(float* costs, int n)
{
    if (terrainCount == n) {
        for (int i = 0; i < terrainCount; i++)
            if (terrainCost[i] != costs[i])
                return 0;
    }
    return 1;
}

// 0x483790 — rebuild every top-level cell.
MATCH_FUNC(0x483790)
void C_cluster_483790::Rebuild_483790()
{
    for (int x = levelMaxX[3]; x >= 0; x--)
        for (int y = levelMaxY[3]; y >= 0; y--)
            Build_4837C0(3, x, y);
}

// 0x4837C0 — rebuild cell (level, x, y) from its four children; 1 when all
// four quadrants are covered. Level-0 cells outside the grid count as covered.
MATCH_FUNC(0x4837C0)
unsigned char C_cluster_483790::Build_4837C0(unsigned char level, int x, int y)
{
    C_cluster_483790_Cell* c = &levels[level][x][y];
    c->mask = 0;
    c->a = 0;
    if (level > 0) {
        int x2 = x << 1;
        int y2 = y << 1;
        if (Build_4837C0(level - 1, x2, y2))
            c->mask++;
        if (Build_4837C0(level - 1, x2 + 1, y2))
            c->mask += 2;
        if (Build_4837C0(level - 1, x2, y2 + 1))
            c->mask += 4;
        if (Build_4837C0(level - 1, x2 + 1, y2 + 1))
            c->mask += 8;
    } else if (x >= width || y >= height) {
        c->mask = 0xF;
    }
    if ((c->mask & 0xF) == 0xF)
        return 1;
    return 0;
}

// 0x4838A0 — normalise and grow the dirty rectangle by one tile, clamp it to
// the map, store it as the search box and refresh the covering top cells.
MATCH_FUNC(0x4838A0)
void C_cluster_483790::Update_4838A0(int a, int b, int c, int d)
{
    int t;
    if (c < a) {
        t = a;
        a = c;
        c = t;
    }
    if (d < b) {
        t = b;
        b = d;
        d = t;
    }
    a--;
    b--;
    c++;
    d++;
    if (a < 0)
        a = 0;
    if (b < 0)
        b = 0;
    if (c >= width)
        c = maxX;
    if (d >= height)
        d = maxY;
    minYb = b;
    minXb = a;
    maxXb = c;
    unsigned char outA = 0;
    maxYb = d;
    int x0 = a >> 3;
    int y0 = b >> 3;
    unsigned char outB = 0;
    int x1 = c >> 3;
    int y1 = d >> 3;
    for (int x = x0; x <= x1; x++)
        for (int y = y0; y <= y1; y++)
            Update_483970(3, x, y, &outA, &outB);
}

// 0x483970 — recursive quadtree cell update: level-0 cells refresh through
// 0x483D70 when inside the bounds; higher levels combine their four children's
// edge bits (a) and flags (b), marking a cell mixed (0x40) when the children
// disagree. Called from 0x4838A0.
MATCH_FUNC(0x483970)
void C_cluster_483790::Update_483970(unsigned char level, int x, int y, unsigned char* outA, unsigned char* outB)
{
    Cell483790* cell = &levels[level][x][y];
    if (level == 0) {
        cell->mask &= 0xf;
        if (minXb <= x && minYb <= y && maxXb >= x && maxYb >= y)
            Leaf_483D70(x, y, cell);
    } else {
        unsigned char a[4];
        unsigned char b[4];
        unsigned char c[4];
        int x2 = x << 1;
        int y2 = y << 1;
        int x2p = x2 + 1;
        int y2p = y2 + 1;
        unsigned char sub = level - 1;
        if (cell->mask & 0xf) {
            if (!(cell->mask & 1)) Update_483970(sub, x2, y2, &a[0], &b[0]);
            else { a[0] = 0; b[0] = 0; }
            if (!(cell->mask & 2)) Update_483970(sub, x2p, y2, &a[2], &b[2]);
            else { a[2] = 0; b[2] = 0; }
            if (!(cell->mask & 4)) Update_483970(sub, x2, y2p, &a[1], &b[1]);
            else { a[1] = 0; b[1] = 0; }
            if (!(cell->mask & 8)) Update_483970(sub, x2p, y2p, &a[3], &b[3]);
            else { a[3] = 0; b[3] = 0; }
        } else {
            Update_483970(sub, x2, y2, &a[0], &b[0]);
            Update_483970(sub, x2p, y2, &a[2], &b[2]);
            Update_483970(sub, x2, y2p, &a[1], &b[1]);
            Update_483970(sub, x2p, y2p, &a[3], &b[3]);
        }
        unsigned char na = ((a[3] | a[1]) & 8) + ((a[3] | a[2]) & 4) + ((a[1] | a[0]) & 2) + ((a[2] | a[0]) & 1);
        unsigned char nb = cell->mask & 0xf;
        if (level > 0 && ((b[0] & 0x40) || (b[2] & 0x40) || (b[1] & 0x40) || (b[3] & 0x40))) {
            nb += 0x40;
        } else {
            c[0] = a[0] ? 1 : 0;
            c[1] = a[2] ? 2 : 0;
            c[2] = a[1] ? 3 : 0;
            c[3] = a[3] ? 4 : 0;
            int n = 0;
            if (a[0] & 4) { n = 1; c[1] = c[0]; }
            if (a[2] & 8) { c[3] = c[1]; n++; }
            if (a[3] & 2) { c[2] = c[3]; n++; }
            if (a[1] & 1) { c[0] = c[2]; n++; }
            if (a[0] & 4) c[1] = c[0];
            if (a[2] & 8) c[3] = c[1];
            int cnt = 0;
            unsigned char mixed = 0;
            if (n == 3) {
                mixed = 1;
            } else {
                for (int i = 0; i < 4; i++) {
                    if (c[i] > 0) {
                        if (cnt > 0 && cnt != c[i]) mixed = 1;
                        else cnt = c[i];
                    }
                }
            }
            if (mixed) nb += 0x40;
            else if (level == 3) nb += 0x20;
        }
        if (nb & 0x40) {
            if (!(b[0] & 0x60)) levels[sub][x2][y2].mask += 0x20;
            if (!(b[2] & 0x60)) levels[sub][x2p][y2].mask += 0x20;
            if (!(b[1] & 0x60)) levels[sub][x2][y2p].mask += 0x20;
            if (!(b[3] & 0x60)) levels[sub][x2p][y2p].mask += 0x20;
        }
        cell->mask = nb;
        cell->a = na;
    }
    *outA = cell->a;
    *outB = cell->mask;
}

// 0x483D70 — level-0 cell edge bits: 0 unless the tile is passable and not
// blocked (0x4000 in g_object_manager_66db74+0x1C rows); then +2 left, +1 up, +4 right,
// +8 down for each passable, unblocked neighbour.
#include "ui/C_cluster_49B030.hpp"   // folded: S483D70Vis, T49B660, PObs_4A7720
#include "globals.hpp"

MATCH_FUNC(0x483D70)
void C_cluster_483790::Leaf_483D70(int x, int y, Cell483790* cell)
{
    if (terrainCost[rows[y][x].terrain] > g_flt_0_61c584 && !(g_object_manager_66db74->rows_1C[y][x] & 0x4000)) {
        cell->a = 0;
        if (x > 0 && terrainCost[rows[y][x - 1].terrain] > g_flt_0_61c584 && !(g_object_manager_66db74->rows_1C[y][x - 1] & 0x4000))
            cell->a = 2;
        if (y > 0 && terrainCost[rows[y - 1][x].terrain] > g_flt_0_61c584 && !(g_object_manager_66db74->rows_1C[y - 1][x] & 0x4000))
            cell->a++;
        if (x < maxX && terrainCost[rows[y][x + 1].terrain] > g_flt_0_61c584 && !(g_object_manager_66db74->rows_1C[y][x + 1] & 0x4000))
            cell->a += 4;
        if (y < maxY && terrainCost[rows[y + 1][x].terrain] > g_flt_0_61c584 && !(g_object_manager_66db74->rows_1C[y + 1][x] & 0x4000))
            cell->a += 8;
    } else {
        cell->a = 0;
    }
}

// 0x483F00 — find a path from (sx, sy) to (gx, gy) for a unit of radius
// r1 + r2: block the nblk 16-byte extra obstacles, mark the goal area, search
// from the deepest covered level, then walk the node chain back, emitting
// waypoints into path (front insertion) wherever the straight line breaks.
// Returns 1 = reached, 2 = nearest node only, 3 = no node, 0 = off the map.
// Matched: node = 0 before the level loop, the search inside the loop, then
// `if (!node) { node = best; ... }` -- jump threading duplicates that tail after
// the best = 0 constant was already resolved, so +0x8C is reloaded.
MATCH_FUNC(0x483F00)
char C_cluster_483790::FindPath_483F00(C_cluster_483790_Path* path, float sx, float sy,
                                       float gx, float gy, float r1, float r2, int unused,
                                       int nblk, int* blk)
{
    Vector3 pt;
    pt.x = 0;
    pt.y = 0;
    pt.z = 0;
    int isx = (int)sx;
    int isy = (int)sy;
    int igx = (int)gx;
    int igy = (int)gy;
    int i;
    for (i = 0; i < nblk; i++)
        Block_484290(blk[i * 4], blk[i * 4 + 1], blk[i * 4 + 2], blk[i * 4 + 3], 1);
    if (isx < 0 || isx >= width || isy < 0 || isy >= height ||
        igx < 0 || igx >= width || igy < 0 || igy >= height)
        return 0;
    Mark_484880(gx, gy, r1, r2, 1);
    best = 0;
    Node483790* node;
    char result;
    int lv;
    int x;
    int y;
    node = 0;
    for (lv = 3; lv >= 0; lv--) {
        x = isx >> lv;
        y = isy >> lv;
        if (lv == 0 || (levels[lv][x][y].mask & 0x20)) {
            node = Search_484430(lv, x, y, isx, isy);
            break;
        }
    }
    if (!node) {
        node = best;
        result = 2;
    } else {
        result = 1;
    }
    path->count_0c = 0;
    if (node) {
        int px;
        int py;
        int qx;
        int qy;
        lastX = igx;
        lastY = igy;
        if (result == 1) {
            if (levels[0][igx][igy].a != 0) {
                pt.x = gx;
                pt.z = gy;
                path->PushFront_4A6F50(pt);
            }
        } else {
            Closest_4854A0(node, &px, &py, igx, igy);
            pt.x = px + 0.5f;
            pt.z = py + 0.5f;
            path->PushFront_4A6F50(pt);
        }
        Corner_4851C0(node, &px, &py);
        do {
            if (!node->parent || !node->parent->parent ||
                !Corner_4851C0(node->parent->parent, &qx, &qy)) {
                qx = isx;
                qy = isy;
            }
            if (Line_484E70(node, &px, &py, qx, qy, lastX, lastY)) {
                pt.x = px + 0.5f;
                pt.z = py + 0.5f;
                path->PushFront_4A6F50(pt);
                lastX = px;
                lastY = py;
            }
            node = node->parent;
        } while (node);
        pt.x = sx;
        pt.z = sy;
        path->PushFront_4A6F50(pt);
    } else {
        result = 3;
    }
    Mark_484880(gx, gy, r1, r2, 0);
    while (open.next) {
        Node483790* nx = open.next->next;
        open.next->cell->a &= 0xf;
        Insert_484D80(Spare(), open.next, 1);
        open.next = nx;
    }
    while (closed.next) {
        Node483790* nx = closed.next->next;
        closed.next->cell->a &= 0xf;
        Insert_484D80(Spare(), closed.next, 1);
        closed.next = nx;
    }
    for (i = 0; i < nblk; i++)
        Block_484290(blk[i * 4], blk[i * 4 + 1], blk[i * 4 + 2], blk[i * 4 + 3], 0);
    return result;
}

// 0x484290 — set (set) or clear the search-box blocker over the tile rect
// (x0, y0)-(x1, y1) (ordered and clamped to the map), marking every top
// level 8x8 cell it touches through 0x484350.
MATCH_FUNC(0x484290)
void C_cluster_483790::Block_484290(int x0, int y0, int x1, int y1, char set)
{
    int t;
    if (x1 < x0) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y1 < y0) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = maxX;
    if (y1 >= height)
        y1 = maxY;
    minXb = x0;
    maxXb = x1;
    minYb = y0;
    maxYb = y1;
    int sy = y0 >> 3;
    int ex = x1 >> 3;
    int x = x0 >> 3;
    int ey = y1 >> 3;
    for (; x <= ex; x++)
        for (int y = sy; y <= ey; y++)
            BlockCell_484350(3, x, y, set);
}

// 0x484350 — mark (set) / unmark bit 0x20 of every covered cell under
// (level, x, y) that lies in the search box; recurses into the four
// quadrants of uncovered cells (the last one as a loop: tail call).
MATCH_FUNC(0x484350)
void C_cluster_483790::BlockCell_484350(int level, int x, int y, char set)
{
    Cell483790* c = &levels[level][x][y];
    if (!(c->mask & 0x20)) {
        if (level > 0) {
            level--;
            x <<= 1;
            y <<= 1;
            BlockCell_484350(level, x, y, set);
            BlockCell_484350(level, x + 1, y, set);
            BlockCell_484350(level, x + 1, y + 1, set);
            BlockCell_484350(level, x, y + 1, set);
        }
        return;
    }
    if (x < minXb >> level || x > maxXb >> level || y < minYb >> level || y > maxYb >> level)
        return;
    if (set) {
        if (!(c->a & 0x20))
            c->a += 0x20;
    } else if (c->a & 0x20) {
        c->a -= 0x20;
    }
}

// 0x484430 — best-first search from cell (level, x, y) (centre cx, cy)
// towards the goal: open the start node, then pop nodes off the open list
// onto the closed list and expand each unvisited one through its open sides
// (mask bits 2/4/1/8 = -x/+x/-y/+y). Tracks the node nearest the goal in
// +0x8C/+0x90; returns the goal node, or 0.
MATCH_FUNC(0x484430)
Node483790* C_cluster_483790::Search_484430(int level, int x, int y, int cx, int cy)
{
    if (levels[level][x][y].a == 0)
        return 0;
    int dx = goalX - cx;
    int dy = goalY - cy;
    Node483790* n = NewNode_484DE0(x, y, level, 0.0f, (float)sqrt((double)(dy * dy + dx * dx)),
                                   0, 0, cx, cy);
    Node483790* r = 0;
    Insert_484D80(&open, n, 0);
    if (n->cell->mask & 0x10)
        return n;
    n->cell->a += 0x10;
    bestDist = 999999.0f;
    best = 0;
    while ((n = open.next) != 0) {
        Cell483790* c = n->cell;
        unsigned char m = c->a;
        open.next = n->next;
        Insert_484D80(&closed, n, 1);
        if (m & 0x20)
            continue;
        c->a += 0x20;
        float d = n->dist - n->travelled;
        if (d < bestDist) {
            bestDist = d;
            best = n;
        }
        if (m & 2) {
            r = Expand_4845F0(n->level, n->x - 1, n->y, n->travelled, n, 4);
            if (r)
                break;
        }
        if (m & 4) {
            r = Expand_4845F0(n->level, n->x + 1, n->y, n->travelled, n, 2);
            if (r)
                break;
        }
        if (m & 1) {
            r = Expand_4845F0(n->level, n->x, n->y - 1, n->travelled, n, 8);
            if (r)
                break;
        }
        if (m & 8) {
            r = Expand_4845F0(n->level, n->x, n->y + 1, n->travelled, n, 1);
            if (r)
                break;
        }
    }
    return r;
}

// 0x4845F0 — expand quadtree cell (level, x, y) from node src in direction dir:
// open a search node on a fully covered cell, descend into split cells, else
// climb to the parent. Returns the node when its cell is a goal cell.
// WIP (672 vs 652): register allocation in the open-node branch. The original
// keeps dir in ebx and x/y in edx/eax throughout (cx in edx, cy in edi, dx
// spilled into the parent slot, 0xC frame); ours puts cy in ebx, spills `half`
// and reloads dir. Tried: check before c, no `a` local, half inline/swapped,
// ternary as ||/flag var, a copy of src.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form;
// #pragma optimize("p", on) halves the diff (263->154), so check x87 precision first.
// Sweep 2: permute.py (flipped level>0 arms, dy-first, d2 between x2/y2)
// 263 -> 175 diff lines; remaining: the d1/d2 imul/fsqrt schedule and dir
// in ebx vs cl.
// W11-2: ralog: dir has two webs in ours (reloaded for the ternary); the original
// keeps dir in ebx and reuses its dead arg slot for `flag` ([ebp+0x1f]). A local copy
// of dir: coalesced, no change.
// WIP: 155 instructions differ (was 172; permute: reordered y2/d2 declarations). Left: register/scheduling differences.
// WIP: 95 instructions differ (was 155; permute: moved p=src->parent declaration early, swapped dy/rr/dx/flag assignment order, moved ex/ey declarations before d1 kept for gain; cleaned pad1 and restored comm swap c->mask&0x10). Left: register/scheduling differences.
// wave 7 2026-12-22: a clean rewrite from the asm (cx/cy, flag, p, dx/rr/dy in the binary's order): 156..157;
// copysub's `(*pp)` re-reads of src->parent 87 (rejected: the original reads p from its stack home).
WIP_FUNC(0x4845F0)
Node483790* C_cluster_483790::Expand_4845F0(int level, int x, int y, float r,
                                            Node483790* src, unsigned char dir)
{
    Cell483790* c = &levels[level][x][y];
    if (x < 0 || y < 0 || x >= width || y >= height || level < 0 || level > 3)
#ifdef MATCHED_NATIVE
        __builtin_trap();
#else
        __asm int 3
#endif
    unsigned char a = c->a;
    if (dir & a) {
        if (c->mask & 0x20) {
            if (!(a & 0x20)) {
                Node483790* p = src->parent;
                int cx, cy;
                if (!(level > 0)) {
                    cx = x;
                    cy = y;
                } else {
                    int half = 1 << (level - 1);
                    cx = (x << level) + half;
                    cy = (y << level) + half;
                }

                unsigned char flag = 0;
                int dx, dy;
                float rr;
                if (p != 0 && src->flag == 0
                    && ((dir == 2 || dir == 4) ? (src->dir == 1 || src->dir == 8)
                                               : (src->dir == 2 || src->dir == 4))) {
                    dy = p->cy - cy;
                    rr = p->travelled * 1.1f;
                    dx = p->cx - cx;
                    flag = 1;
                } else {
                    dx = src->cx - cx;
                    rr = r;
                    dy = src->cy - cy;
                }
                int ey = goalY - cy;
                int ex = goalX - cx;
                int d1 = dy * dy + dx * dx;
                int d2 = ey * ey + ex * ex;
                Node483790* n = NewNode_484DE0(x, y, level, (float)sqrt((float)d1) + rr,
                                               (float)sqrt((float)d2), src, dir, cx, cy);
                Insert_484D80(&open, n, 0);
                n->flag = flag;
                if (!(c->a & 0x10))
                    c->a += 0x10;
                if (c->mask & 0x10)
                    return n;
            }
        } else if (c->mask & 0x40) {
            Node483790* n;
            int x2 = x << 1;
            int y2 = y << 1;
            unsigned char d2 = dir & 2;
            if (d2 || (dir & 1)) {
                n = Expand_4845F0(level - 1, x2, y2, r, src, dir);
                if (n) return n;
            }
            unsigned char d4 = dir & 4;
            if (d4 || (dir & 1)) {
                n = Expand_4845F0(level - 1, x2 + 1, y2, r, src, dir);
                if (n) return n;
            }
            if (d2 || (dir & 8)) {
                n = Expand_4845F0(level - 1, x2, y2 + 1, r, src, dir);
                if (n) return n;
            }
            if (d4 || (dir & 8)) {
                n = Expand_4845F0(level - 1, x2 + 1, y2 + 1, r, src, dir);
                if (n) return n;
            }
        } else {
            Node483790* n = Expand_4845F0(level + 1, x >> 1, y >> 1, r, src, dir);
            if (n) return n;
        }
    }
    return 0;
}

// 0x484880 — mark/unmark every quadtree cell within r1 + r2 of (x, y).
MATCH_FUNC(0x484880)
void C_cluster_483790::Mark_484880(float x, float y, float r1, float r2, char set)
{
    float R = r1 + r2;
    int x0 = (int)(x - R);
    int y0 = (int)(y - R);
    int x1 = (int)(R + x);
    int y1 = (int)(R + y);
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= width) x1 = maxX;
    if (y1 >= height) y1 = maxY;
    int bx1 = x1 >> 3;
    int by0 = y0 >> 3;
    int by1 = y1 >> 3;
    minXb = x0;
    minYb = y0;
    maxXb = x1;
    maxYb = y1;
    goalX = (int)x;
    goalY = (int)y;
    int count = 0;
    for (int i = x0 >> 3; i <= bx1; i++)
        for (int j = by0; j <= by1; j++)
            count += MarkCell_484A30(3, i, j, x, y, r1, r2, set);
    if (count)
        return;
    for (int lvl = 3; lvl >= 0; lvl--) {
        Cell483790* c = &levels[lvl][goalX >> lvl][goalY >> lvl];
        if (c->mask & 0x20) {
            if (set) {
                if (!(c->mask & 0x10))
                    c->mask += 0x10;
            } else if (c->mask & 0x10) {
                c->mask -= 0x10;
            }
            return;
        }
    }
}

// 0x484A30 — recursive helper for Mark_484880; returns the number of cells changed.
// Matched by defining x2, y2, x2+1, y2+1 as named locals before nl (the
// definition order sets the dead-arg-slot spill schedule).
MATCH_FUNC(0x484A30)
int C_cluster_483790::MarkCell_484A30(int level, int x, int y, float px, float py,
                                      float r, float maxd, char set)
{
    int cnt = 0;
    if ((minXb >> level) > x || (minYb >> level) > y
        || (maxXb >> level) < x || (maxYb >> level) < y)
        return 0;
    Cell483790* c = &levels[level][x][y];
    if (c->mask & 0x20) {
        if (InRange_484BE0(level, x, y, px, py, r, maxd)) {
            if (set) {
                if (!(c->mask & 0x10)) {
                    c->mask += 0x10;
                    cnt = 1;
                }
            } else if (c->mask & 0x10) {
                c->mask -= 0x10;
                cnt = 1;
            }
        }
    } else if (level > 0) {
        int x2 = x << 1;
        int y2 = y << 1;
        int x3 = x2 + 1;
        int y3 = y2 + 1;
        int nl = level - 1;
        cnt = MarkCell_484A30(nl, x2, y2, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x3, y2, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x2, y3, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x3, y3, px, py, r, maxd, set);
    }
    return cnt;
}

// 0x484BE0 — 1 when any occupied level-0 cell under (level, x, y) lies within
// maxd of (px, py) after subtracting radius r.
// WIP (400 vs 405): loop body matches; setup differs. The original has this in
// edx, i in edi, y1 in ebx and spills a dead size+y0 temp into the level slot;
// ours swaps eax/edx and ebx/edi. Tried y0-first order, x/y <<= level on the
// params, `<` bounds, a yEnd temp, inline 1<<level.
// w8: `int j = size + y0` / `level = size + y0` for the dead store: removed by
// VC6, no change.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W11-2: `int j = size + y0; y1 = j - 1` and `level = size + y0`: store still removed
// (62). The orig's dead store is a spill of a CSE temp into the level slot.
// blk-near 2026-12-18: 4 tries + guided_search (no improvement), best blk 34 (baseline), no drop.
// Tried declare i/j before loops (34), reorder x0/y0 before size (40), reorder y0 before x0 after size (38),
// split combined bounds check into four early-return ifs (34); guided_search 34 -> 34.
// 2026-12-21 (34 -> 33, guided_search --prio): x0 defined before size. prioscan: forcing size
// 100 -> 69 with i 20 -> 42 gives blk 9 (size alone 79: 17); size must lose eax to x.
// wave 7 2026-12-22 (33 -> 27, D6 unnamex): x0, x1 and y1 un-named (the bounds written in the loop
// tests). Left: the entry registers (this/x in edx/eax vs eax/edx), the original's `size + y0` temp
// spilled into the level slot before `lea ebx,[ecx-1]`; a `j = size + y0` first def: 33/34.
// Then `maxd = (float)(maxd + 0.5f)` for `maxd += 0.5f` (E6 compound.py): 27 -> 25 (px/py too: 25).
// 2026-12-23 wave 11 (25 -> 5): no named size: both last-cell bounds are locals written out with
// `1 << level` (that gives the original's registers and its size + y0 temp). Left: order only. The
// original shifts y before x and copies i before computing x1; 11000 orders of these definitions: 5.
WIP_FUNC(0x484BE0)
char C_cluster_483790::InRange_484BE0(int level, int x, int y, float px, float py,
                                      float r, float maxd)
{
    if ((minXb >> level) > x || (minYb >> level) > y
        || (maxXb >> level) < x || (maxYb >> level) < y)
        return 0;
    maxd = (float)(maxd + 0.5f);
    px -= 0.5f;
    py -= 0.5f;
    int x1 = (1 << level) + (x << level) - 1;
    int y0 = y << level;
    int y1 = (1 << level) + (y << level) - 1;
    for (int i = x << level; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            if (levels[0][i][j].a) {
                float dx = (float)i - px;
                if (dx < 0.0f) dx = -dx;
                if (dx > r) dx -= r; else dx = 0.0f;
                if (dx <= maxd) {
                    float dy = (float)j - py;
                    if (dy < 0.0f) dy = -dy;
                    if (dy > r) dy -= r; else dy = 0.0f;
                    if (dy <= maxd) {
                        dx = sqrt(dy * dy + dx * dx);
                        if (dx <= maxd)
                            return 1;
                    }
                }
            }
        }
    }

    return 0;
}

// 0x484D80 — link node n into list: at the front, or sorted by dist ascending.
MATCH_FUNC(0x484D80)
void C_cluster_483790::Insert_484D80(Node483790* list, Node483790* n, char front)
{
    if (!n)
        return;
    if (front) {
        n->next = list->next;
        list->next = n;
        return;
    }
    Node483790** pp = &list->next;
    while (*pp) {
        if ((*pp)->dist >= n->dist) {
            n->next = *pp;
            *pp = n;
            return;
        }
        pp = &(*pp)->next;
    }
    if (*pp == 0)
        *pp = n;
}

// 0x484DE0 — take a node from the free list (or allocate one) and fill it.
MATCH_FUNC(0x484DE0)
Node483790* C_cluster_483790::NewNode_484DE0(int x, int y, int level, float travelled,
                                             float remain, Node483790* parent,
                                             unsigned char dir, int cx, int cy)
{
    Node483790* n;
    if (freeNodes) {
        n = freeNodes;
        freeNodes = n->next;
    } else {
        n = 0;
    }
    if (!n)
        n = (Node483790*)operator new(0x2c);
    n->travelled = travelled;
    n->x = x;
    n->parent = parent;
    n->dist = travelled + remain;
    n->y = y;
    n->level = level;
    n->dir = dir;
    n->cell = &levels[level][x][y];
    n->next = 0;
    n->cx = cx;
    n->cy = cy;
    return n;
}

// 0x484E70 — crossing tile of the segment (lx, ly)-(qx, qy) with the edge
// shared by node n and its parent (the smaller cell's edge by n's
// direction), slid along that edge to the nearest tile whose top-level cell
// has the direction bit set; -1 when none. Returns 0 when n has no parent.
MATCH_FUNC(0x484E70)
char C_cluster_483790::Line_484E70(Node483790* n, int* px, int* py, int qx, int qy, int lx, int ly)
{
    Node483790* par = n->parent;
    if (!par)
        return 0;
    int rx = -1;
    int ry = -1;
    unsigned char dir = n->dir;
    int X;
    int Y;
    int lvl;
    if (n->level <= par->level) {
        X = n->x;
        Y = n->y;
        lvl = n->level;
    } else {
        X = par->x;
        Y = par->y;
        lvl = par->level;
    }
    int dx = qx - lx;
    int dy = qy - ly;
    int x0, x1, y0, y1, d, i, dist;
    if (dir == 1 || dir == 8) {
        x0 = X << lvl;
        x1 = ((X + 1) << lvl) - 1;
        y0 = n->y << n->level;
        y1 = ((n->y + 1) << n->level) - 1;
        if (x1 > maxX)
            x1 = maxX;
        if (y1 > maxY)
            y1 = maxY;
        d = 0;
        if (dir == 1) {
            Y = y0;
            if (Y <= ly)
                d = Y - ly;
        } else {
            Y = y1;
            if (Y >= ly)
                d = Y - ly;
        }
        if (d != 0 && dy != 0)
            rx = d * dx / dy + lx;
        else
            rx = lx;
    } else {
        x0 = n->x << n->level;
        x1 = ((n->x + 1) << n->level) - 1;
        y0 = Y << lvl;
        y1 = ((Y + 1) << lvl) - 1;
        d = 0;
        if (dir == 2) {
            X = x0;
            if (X <= lx)
                d = X - lx;
        } else {
            X = x1;
            if (X >= lx)
                d = X - lx;
        }
        if (d != 0 && dx != 0)
            ry = d * dy / dx + ly;
        else
            ry = ly;
    }
    if (dir == 1 || dir == 8) {
        X = -1;
        if (rx <= x0) {
            for (i = x0; i <= x1; i++) {
                if (levels[0][i][Y].a & dir) {
                    X = i;
                    break;
                }
            }
        } else if (rx >= x1) {
            for (i = x1; i >= x0; i--) {
                if (levels[0][i][Y].a & dir) {
                    X = i;
                    break;
                }
            }
        } else {
            dist = 99999;
            for (i = rx; i <= x1; i++) {
                if (levels[0][i][Y].a & dir) {
                    X = i;
                    dist = i - rx;
                    break;
                }
            }
            for (i = rx; i >= x0 && dist > 0; i--, dist--) {
                if (levels[0][i][Y].a & dir) {
                    X = i;
                    break;
                }
            }
        }
    } else {
        Y = -1;
        if (ry <= y0) {
            for (i = y0; i <= y1; i++) {
                if (levels[0][X][i].a & dir) {
                    Y = i;
                    break;
                }
            }
        } else if (ry >= y1) {
            for (i = y1; i >= y0; i--) {
                if (levels[0][X][i].a & dir) {
                    Y = i;
                    break;
                }
            }
        } else {
            dist = 99999;
            for (i = ry; i <= y1; i++) {
                if (levels[0][X][i].a & dir) {
                    Y = i;
                    dist = i - ry;
                    break;
                }
            }
            for (i = ry; i >= y0 && dist > 0; i--, dist--) {
                if (levels[0][X][i].a & dir) {
                    Y = i;
                    break;
                }
            }
        }
    }
    *px = X;
    *py = Y;
    return 1;
}

// 0x4851C0 — exit point of node n toward its parent: the middle of the
// shared edge of the smaller cell (by n's direction), then slid to the
// nearest tile on that edge whose top-level cell has the direction bit set
// (the y scan's second loop indexes the column by *py, as in the original);
// clamped to the map.
// WIP (720 vs 726): register/stack allocation from the start. The original
// zeroes all four range locals ([esp+14..20]) with eax, keeps dir in a byte
// of n's arg slot and x/y in edx/ebp; ours zeroes with ebx, keeps one range
// local in ebp and n in esi. Tried reordering the local declarations.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: permute.py (re-read n->parent in the level pick, flipped arms)
// 372 -> 299; enumerating the dir/x0/x1/y0/y1 init order does not move the
// zero register (orig eax for the four stores, ours ebp/ebx).
// W11-2: logic re-checked against the asm (all four dir arms, both scans, clamps):
// matches. ralog: the original keeps py in ebx for the whole body (one web); ours
// splits py into 3 webs and x0 takes ebx. Recommend park.
// WIP: 170 instructions differ (was 210; permute: negated/swapped level condition arms, decl reorder, comm swap x0+(1<<lvl), split reassigned best/i into best_s1/i_s1, paren remove lvl-1 shift, swaps dist/best and x/y assignments; cleaned cond/lvl parens, temps tmp1/tmp2/tmp3, dead i_s1 init/restore). Left: register/scheduling differences.
// wave 7 2026-12-22: a clean rewrite (no best_s1/i_s1, x0..y1 zeroed by declaration or one chained
// `x0 = x1 = y0 = y1 = 0`): 191..193 against this form's 175.
WIP_FUNC(0x4851C0)
char C_cluster_483790::Corner_4851C0(Node483790* n, int* px, int* py)
{
    Node483790* par = n->parent;
    if (!par)
        return 0;
    int x0 = 0;
    unsigned char dir;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    int lvl;
    dir = n->dir;
    int x;
    int y;
    if (n->level <= n->parent->level) {
        y = n->y;
        x = n->x;
        lvl = n->level;
    } else {
        x = n->parent->x;
        lvl = n->parent->level;
        y = n->parent->y;
    }
    if (dir == 1) {
        *px = x << lvl;
        if (lvl > 0) {
            x0 = *px;
            x1 = (1 << lvl) + x0 - 1;
            *px = (1 << (lvl - 1)) + x0;
        }
        *py = n->y << n->level;
    } else if (dir == 8) {
        *px = x << lvl;
        if (lvl > 0) {
            x0 = *px;
            x1 = x0 + (1 << lvl) - 1;
            *px = (1 << lvl - 1) + x0;
        }
        *py = ((n->y + 1) << n->level) - 1;
    } else if (dir == 2) {
        *py = y << lvl;
        if (lvl > 0) {
            y0 = *py;
            y1 = y0 + (1 << lvl) - 1;
            *py = (1 << (lvl - 1)) + y0;
        }
        *px = n->x << n->level;
    } else if (dir == 4) {
        *py = y << lvl;
        if (lvl > 0) {
            y0 = *py;
            y1 = y0 + (1 << lvl) - 1;
            *py = (1 << (lvl - 1)) + y0;
        }
        *px = ((n->x + 1) << n->level) - 1;
    }
    if (lvl > 0) {
        if (dir == 1 || dir == 8) {
            int best = *px;
            int dist = 99999;
            int i;
            for (i = *px; i <= x1; i++) {
                if (levels[0][i][*py].a & dir) {
                    dist = i - *px;
                    best = i;
                    break;
                }
            }
            for (i = *px; i >= x0 && dist > 0; i--, dist--) {
                if (levels[0][i][*py].a & dir) {
                    best = i;
                    break;
                }
            }
            *px = best;
        } else {
            int best = *py;
            int dist = 99999;
            int i;
            for (i = *py; i <= y1; ++i) {
                if (levels[0][*px][i].a & dir) {
                    dist = i - *py;
                    best = i;
                    break;
                }
            }
            int best_s1 = best;
            int i_s1;
            for (i_s1 = *py; i_s1 >= y0 && dist > 0; i_s1--, dist--) {
                if (levels[0][*py][i_s1].a & dir) {
                    best_s1 = i_s1;
                    break;
                }
            }
            best = best_s1;
            *py = best;
        }
    }
    if (*px > maxX)
        *px = maxX;
    if (*py > maxY)
        *py = maxY;
    return 1;
}

// 0x4854A0 — descend from node n to level 0 towards the goal (gx, gy): at
// each level pick the child quadrant with the smallest 0x4855D0 distance
// (blocked children skipped) and return that tile in *px / *py.
MATCH_FUNC(0x4854A0)
void C_cluster_483790::Closest_4854A0(Node483790* n, int* px, int* py, int gx, int gy)
{
    int level = n->level;
    if (level == 0) {
        *px = n->x;
        *py = n->y;
        return;
    }
    int x = n->x;
    int y = n->y;
    for (int i = 0; i < level; i++) {
        int lv = level - i - 1;
        int sx = gx >> lv;
        int sy = gy >> lv;
        int d[4];
        x <<= 1;
        y <<= 1;
        d[0] = Dist_4855D0(sx, sy, lv, x, y);
        d[1] = Dist_4855D0(sx, sy, lv, x, y + 1);
        d[2] = Dist_4855D0(sx, sy, lv, x + 1, y);
        d[3] = Dist_4855D0(sx, sy, lv, x + 1, y + 1);
        int best = -1;
        int min = 99999;
        for (int i = 0; i < 4; i++) {
            if (d[i] >= 0 && min > d[i]) {
                best = i;
                min = d[i];
            }
        }
        switch (best) {
        case 1:
            y = y + 1;
            break;
        case 2:
            x = x + 1;
            break;
        case 3:
            x = x + 1;
            y = y + 1;
            break;
        }
    }
    *px = x;
    *py = y;
}

// 0x4855D0 — Manhattan distance past (cx, cy) to (x, y) (negative parts
// clamped to 0), or -1 when cell (level, cx, cy) is fully blocked or empty.
MATCH_FUNC(0x4855D0)
int C_cluster_483790::Dist_4855D0(int x, int y, int level, int cx, int cy)
{
    int dx = x - cx;
    int dy = y - cy;
    if (dx < 0)
        dx = 0;
    if (dy < 0)
        dy = 0;
    int d = dx + dy;
    Cell483790* c = &levels[level][cx][cy];
    if ((c->mask & 0xf) == 0xf || c->a == 0)
        d = -1;
    return d;
}

#pragma intrinsic(memset)
// 0x485620 — per-player wall analysis: allocate the two width x height byte
// maps (+0x11C scratch, +0x120 blocker bits), flood the four sides of each
// player's view box (r1 inner / r2 outer radius, 0x485C00) marking bit
// 1 << (player - 1), run the passes 0x486210 / 0x4866B0 (and 0x486BC0 when
// flag), collect the per-player results (8 bytes each, 0x4858E0), free the
// maps and return the result array. The row clears are the inline memset.
MATCH_FUNC(0x485620)
C_cluster_483790_Res* C_cluster_483790::Analyze_485620(int r1, int r2, char flag)
{
    int i;
    mark = (unsigned char**)operator new(width * 4);
    for (i = 0; i < width; i++) {
        mark[i] = (unsigned char*)operator new(height);
        memset(mark[i], 0, height);
    }
    block = (unsigned char**)operator new(width * 4);
    for (i = 0; i < width; i++) {
        block[i] = (unsigned char*)operator new(height);
        memset(block[i], 0, height);
    }
    for (int p = 1; p < world->player_count_48; p++) {
        unsigned char bit = 1 << (p - 1);
        int cx = ((TRIBE_Player*)(world->players_4c[p]))->ViewX_5A5B10();
        int cy = ((TRIBE_Player*)(world->players_4c[p]))->ViewY_5A5B50();
        Flood_485C00(cx - r2, cy - r2, cx - r1, cy + r2, p, 2, bit);
        Flood_485C00(cx + r1, cy - r2, cx + r2, cy + r2, p, 4, bit);
        Flood_485C00(cx - r2, cy - r2, cx + r2, cy - r1, p, 1, bit);
        Flood_485C00(cx - r2, cy + r1, cx + r2, cy + r2, p, 8, bit);
    }
    Pass_486210(flag);
    Pass_4866B0(flag);
    if (flag)
        Pass_486BC0();
    C_cluster_483790_Res* res =
        (C_cluster_483790_Res*)operator new(world->player_count_48 * sizeof(C_cluster_483790_Res));
    for (i = 0; i < world->player_count_48; i++) {
        res[i].a = 0;
        res[i].b = 0;
    }
    Collect_4858E0(res);
    for (i = 0; i < width; i++)
        operator delete(mark[i]);
    operator delete(mark);
    for (i = 0; i < width; i++)
        operator delete(block[i]);
    operator delete(block);
    return res;
}

#pragma function(memset)
#ifndef MATCHED_NATIVE
// 0x4858E0 — collect the wall runs: mark every tile unvisited (+0x11C = 1),
// then for each unvisited tile and each blocker bit p set on it pick a run
// direction (+x, +x+y, +y or +x-y: a neighbour with exactly that bit and the
// same occupied state), walk it while the bit stays set and the occupied
// state holds (marking visited, recording the end tile), and push the run
// node (0x1C bytes) onto player p+1's list. The y loop is bounded by the
// width (square maps), as in the original.
// WIP (800 vs 799): the original walks the result slot as a separate byte
// offset IV (8..0x48, res re-read from its arg slot at each push) next to
// the p counter, and keeps b in al ([esp+12]) for the &1 test; ours folds
// res into a pointer IV and copies b to dl. The run walk and the direction
// pick match. Tried p = 1..8 with res[p], permute.py (114 -> 98 lines).
// w8: ours folds bit = (b&1)<<p to `mov bl,1` (equality propagation), the
// original shifts al; lo local / bit before the test: worse.
// W11-2: an inline PushRun(res, p + 1, r) helper: no change (97).
struct C_cluster_483790_Run {    // 0x1C bytes
    int count;                   // +0x00
    unsigned char occ;           // +0x04
    int x;                       // +0x08
    int y;                       // +0x0C
    int ex;                      // +0x10
    int ey;                      // +0x14
    C_cluster_483790_Run* next;  // +0x18
};
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
// WIP: 47 instructions differ (was 57; permute: swapped equality operands with comparison parens, moved bit declaration before occ). Left: remaining register/scheduling differences.
// WIP: 44 instructions differ (was 47; permute: split reassigned loop i into i_s1, split reassigned b into b_s1, parens around moved, field ptr fp1; cleaned i_s1 dead init, fp1, parens). Left: register/scheduling differences.
// logic-check 2026-12-16: imm 0x48 = codegen: the original walks the record offset 8..0x48 (`cmp edx,0x48`), ours counts j < 8 with a walking pointer
// WIP: 30 instructions differ (was 42; permute: declaration reorder cy/dirs/cx kept for gain; restored neutral if-negate-swap formatting). Left: register/scheduling differences.
// guided search 2026-12-17: blk 42 -> 32 via arm 1 of the if at L1235: copy 1 tail stmt(s) (L1287) + goto; L1236/L1237: swap
// blk-near 2026-12-18: 4 tries + guided_search baseline/improved, best blk 31 (was 32; explicit byte offset off=8 incremented 8 with int* slot accesses); kept improvement, no drop.
// Tried explicit off p<8 slot accesses (32 -> 31), merge b_s1 into b (56), off as loop induction off<0x48 (55), hoist moved decl (32);
// guided_search baseline 32 -> 32, improved 31 -> 31.
// 2026-12-21: the original's loop test is the byte-offset IV (`cmp edx,0x48`, off from 8) with
// res re-read from its arg slot and added in the address ([ecx+edx+4]). A clean rewrite
// (res[p + 1], no b_s1/goto) folds res into a pointer IV (51); p = 1..8 (64); explicit off as the
// loop control with in-address res (43): the off/res shape then matches but b moves to dl.
// 2026-12-21 wave 5: cx/cy/dirs in that order (statement permutation): 31 -> 29. Clean forms (res[p + 1],
// slot pointer &res, rs = res inside the loop, char/short/unsigned p): all fold res into a pointer IV (51-65).
WIP_FUNC(0x4858E0)
void C_cluster_483790::Collect_4858E0(C_cluster_483790_Res* res)
{
    int i;
    int i_s1;
    for (i_s1 = 0; i_s1 < width; i_s1++)
        memset(mark[i_s1], 1, height);
    i = i_s1;
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < width; y++) {
            if (!mark[x][y])
                continue;
            unsigned char b = block[x][y];
            if (!b)
                continue;
            unsigned char b_s1 = b;
            int off = 8;
            for (int p = 0; p < 8; p++) {
                if ((b_s1 & 1) == 1) {
                    int cx = x;
                    int cy = y;
                    unsigned char dirs = 0;
                    unsigned char bit = (b_s1 & 1) << p;
                    unsigned char occ = levels[0][x][y].a != 0;
                    if (x < maxX && block[x + 1][y] == bit && (levels[0][x + 1][y].a != 0) == occ)
                        dirs = 4;
                    else if (x < maxX && y < maxY && block[x + 1][y + 1] == bit &&
                             (levels[0][x + 1][y + 1].a != 0) == occ)
                        dirs = 0xc;
                    else if (y < maxY && block[x][y + 1] == bit && occ == (levels[0][x][y + 1].a != 0))
                        dirs = 8;
                    else if (y > 0 && x < maxX && block[x + 1][y - 1] == bit &&
                             occ == (levels[0][x + 1][y - 1].a != 0))
                        dirs = 5;
                    C_cluster_483790_Run* r = (C_cluster_483790_Run*)operator new(0x1c);
                    r->x = x;
                    r->y = y;
                    r->count = 0;
                    r->occ = occ;
                    while ((block[cx][cy] & bit) == bit) {
                        if (occ != (levels[0][cx][cy].a != 0))
                            break;
                        mark[cx][cy] = 0;
                        char moved = 0;
                        r->count++;
                        r->ex = cx;
                        r->ey = cy;
                        if ((dirs & 4) && cx < maxX) {
                            cx++;
                            moved = 1;
                        }
                        if ((dirs & 8) && cy < maxY) {
                            cy++;
                            moved = 1;
                        }
                        if ((dirs & 2) && cx > 0) {
                            cx--;
                            moved = 1;
                        }
                        if ((dirs & 1) && cy > 0) {
                            cy--;
                            moved = 1;
                        }
                        if (!moved)
                            break;
                    }
                    int* slot = (int*)((char*)res + off);
                    r->next = (C_cluster_483790_Run*)slot[1];
                    slot[1] = (int)r;
                    slot[0]++;
                    b_s1 >>= 1;
                    goto gs_j1;
                }
                b_s1 >>= 1;
                gs_j1:
                off += 8;
            }
            b = b_s1;
        }
    }
}
#pragma function(memset)
#endif

// 0x485C00 — flood search across the tile box (x0, y0)-(x1, y1) (y1 is
// clamped to maxX, as in the original) from the edge given by dir (1/2/4/8):
// expand the 8 neighbours (0x485F50) until a node reaches the opposite edge,
// then OR mask into the blocker map along its parent chain; finally return
// every queued node to the free list. The explicit `if (!n) goto done` loop
// gives the original's `je done; jmp top` bottom test.
MATCH_FUNC(0x485C00)
void C_cluster_483790::Flood_485C00(int x0, int y0, int x1, int y1, int unused,
                                    unsigned char dir, unsigned char mask)
{
    (void)unused;
    if (x0 >= width || x1 < 0 || y0 >= height || y1 <= 0)
        return;
    if (x0 < 0)
        x0 = 0;
    if (x1 > maxX)
        x1 = maxX;
    if (y0 < 0)
        y0 = 0;
    if (y1 > maxX)
        y1 = maxX;
    maxXb = x1;
    maxYb = y1;
    minXb = x0;
    minYb = y0;
    int sx = 0;
    int sy = 0;
    switch (dir) {
    case 2:
        sx = x1;
        sy = y0;
        break;
    case 1:
        sx = x0;
        sy = y1;
        break;
    case 4:
    case 8:
        sx = x0;
        sy = y0;
        break;
    }
    Node483790* p;
    Node483790* n = NewNode_484DE0(sx, sy, 0, 0, 0, 0, 0, 0, 0);
    n->cell->a += 0x10;
    Insert_484D80(&open, n, 0);
    n = open.next;
    if (!n)
        goto done;
    for (;;) {
        switch (dir) {
        case 2:
            if (n->y == y1)
                goto found;
            break;
        case 4:
            if (n->y == y1)
                goto found;
            break;
        case 1:
            if (n->x == x1)
                goto found;
            break;
        case 8:
            if (n->x == x1)
                goto found;
            break;
        }
        open.next = n->next;
        Insert_484D80(&closed, n, 1);
        Expand_485F50(n->x + 1, n->y + 1, n, dir, 1);
        Expand_485F50(n->x - 1, n->y + 1, n, dir, 1);
        Expand_485F50(n->x + 1, n->y - 1, n, dir, 1);
        Expand_485F50(n->x - 1, n->y - 1, n, dir, 1);
        Expand_485F50(n->x + 1, n->y, n, dir, 0);
        Expand_485F50(n->x - 1, n->y, n, dir, 0);
        Expand_485F50(n->x, n->y + 1, n, dir, 0);
        Expand_485F50(n->x, n->y - 1, n, dir, 0);
        n = open.next;
        if (!n)
            goto done;
    }
found:
    for (p = open.next; p; p = p->parent) {
        if (!(block[p->x][p->y] & mask))
            block[p->x][p->y] += mask;
    }
done:
    while (open.next) {
        Node483790* nx = open.next->next;
        open.next->cell->a -= 0x10;
        Insert_484D80(Spare(), open.next, 1);
        open.next = nx;
    }
    while (closed.next) {
        Node483790* nx = closed.next->next;
        closed.next->cell->a -= 0x10;
        Insert_484D80(Spare(), closed.next, 1);
        closed.next = nx;
    }
}
#endif

// 0x485ED0 — 1 when tile (x, y) holds an object whose master type is 8 or 0x20.
MATCH_FUNC(0x485ED0)
char C_cluster_483790::HasWallOrGate_485ED0(int x, int y)
{
    if (x >= 0 && x < width && y >= 0 && y < height) {
        C_cluster_483790_Tile* t = &rows[y][x];
        if (t->objCount) {
            for (int i = 0; i < t->objCount; i++) {
                short type = t->objs[i]->master->cls_16;
                if (type == 8 || type == 0x20)
                    return 1;
            }
        }
    }
    return 0;
}

// 0x485F50 neighbourhood: a grid path-search object (open list +0x08,
// 0x2C-byte nodes from 0x484DE0, per-tile flag map +0x00, terrain rows +0x98,
// blocker rows +0x120, search box +0xF4..+0x100, map edge +0xEC/+0xF0).
// Same object as this quadtree (0x484D80/0x484DE0/0x485ED0 are its methods).
// 0x485F50 — queue tile (x,y) from `parent` (direction 1/2/4/8): skip tiles
// outside the search box or already queued; step cost 0 on the start edge /
// -100 on the goal edge, else 10 on the map border, 300 next to a blocked
// tile (0x485ED0), the per-direction edge distance + 10 on free tiles,
// 100/300 by terrain kind (+10 diagonal) on marked tiles, 2000 on blockers;
// plus the parent's cost, with the distance to the goal edge as heuristic.
// Marks the tile queued. The bool temp for the 0x485ED0 chain is
// load-bearing (a direct `if (a || b ...)` moves the 300 block last).
MATCH_FUNC(0x485F50)
void C_cluster_483790::Expand_485F50(int x, int y, Node483790* parent, unsigned char dir, char diag)
{
    if (x < minXb || x > maxXb || y < minYb || y > maxYb)
        return;
    Cell483790* cell = &levels[0][x][y];
    if (cell->a & 0x10)
        return;
    int cost = -1;
    if (dir != 2 && dir != 4) {
        if (x == minXb)
            cost = 0;
        if (x == maxXb)
            cost = -100;
    } else {
        if (y == minYb)
            cost = 0;
        if (y == maxYb)
            cost = -100;
    }
    if (cost == -1) {
        if (x == 0 || y == 0 || x == maxX || y == maxY) {
            cost = 10;
        } else if (cell->a == 0) {
            char b = HasWallOrGate_485ED0(x, y) || HasWallOrGate_485ED0(x + 1, y) || HasWallOrGate_485ED0(x, y + 1)
                || HasWallOrGate_485ED0(x - 1, y) || HasWallOrGate_485ED0(x, y - 1);
            if (b) {
                cost = 300;
            } else {
                cost = 10;
                switch (dir) {
                case 2:
                    cost = x - minXb + 10;
                    break;
                case 4:
                    cost = maxXb - x + 10;
                    break;
                case 1:
                    cost = y - minYb + 10;
                    break;
                case 8:
                    cost = maxYb - y + 10;
                    break;
                }
            }
        } else {
            cost = (rows[y][x].terrain != 4 ? -200 : 0) + 300;
            if (diag)
                cost += 10;
        }
        if (block[x][y] != 0)
            cost = 2000;
    }
    cost += (int)parent->travelled;
    int dist;
    if (dir != 2 && dir != 4)
        dist = maxXb - x;
    else
        dist = maxYb - y;
    Node483790* node = NewNode_484DE0(x, y, 0, (float)cost, (float)dist, parent, 0, 0, 0);
    Insert_484D80(&open, node, 0);
    cell->a += 0x10;
}

// 0x4861C0 — tile (x, y) terrain has a positive cost.
MATCH_FUNC(0x4861C0)
char C_cluster_483790::Passable_4861C0(int x, int y)
{
    if (terrainCost[rows[y][x].terrain] > 0.0f)
        return 1;
    return 0;
}

// 0x486210 — per-player reachability: clear +0x11C, then breadth-first from
// each player's view centre mark bit 1 << (player - 1) on every tile reached
// through passable tiles (flag) or through the top-level cell's side bits
// (!flag), queuing tiles without that blocker bit; finally keep in +0x120
// only the blocker bits of reached tiles.
// Neighbour visits go through inline helpers taking (nx, ny): TryP (flag:
// mark test, Passable, visit) and TryA (!flag: mark byte read once, &mark
// CSE spilled to the 4th frame slot); y + 1 is a named local.
// WIP (w8, 41 lines, 1 byte long): only the flag-branch y - 1 visit differs:
// the original loads mark[x] before `lea eax,[edi-1]` in the test and after it
// in the update (ours the reverse, and [ecx+eax] vs add+[ecx]). Tried an
// inline visit (88), a ym local, a (ny, nx) helper, 1..7 dead pads.
// blk-near 2026-12-17: 2 tries + guided_search (no improvement), best blk 9 (baseline), no drop.
// Left: flag y-1 visit loads mark[x] before lea y-1 in test vs after; row-pointer local in TryP (45),
// inline y-1 visit with row local (37) both worsen.
// close-WIP 2026-12-18: opdump5 shows the add is already [row + ny] (row key 0x1034c36 > ny 0x101e0), so it is not
// SIB order: the inlined `ny = y - 1` param copy is scheduled before the mark[x] load. y + -1 / -1 + y / ym block
// local / 0 < y / x-before-y decls / `int y;` hoisted / mark row local in TryP: all 9; y >= 1 11; macro visit 35-49.
static inline void TryP486210(C_cluster_483790* self, int nx, int ny, unsigned char bit)
{
    if (!(self->mark[nx][ny] & bit) && self->Passable_4861C0(nx, ny)) {
        self->mark[nx][ny] += bit;
        if (!(self->block[nx][ny] & bit))
            self->Insert_484D80(&self->open, self->NewNode_484DE0(nx, ny, 0, 0, 0, 0, 0, 0, 0), 1);
    }
}
static inline void TryA486210(C_cluster_483790* self, int nx, int ny, unsigned char bit,
                              unsigned char a, unsigned char m)
{
    if (!(self->mark[nx][ny] & bit) && (a & m)) {
        self->mark[nx][ny] += bit;
        if (!(self->block[nx][ny] & bit))
            self->Insert_484D80(&self->open, self->NewNode_484DE0(nx, ny, 0, 0, 0, 0, 0, 0, 0), 1);
    }
}
#pragma intrinsic(memset)
// 2026-12-21 wave 5: named neighbour locals xm/xp/ym next to y1 (as the matched sibling 0x486BC0): MATCH.
MATCH_FUNC(0x486210)
void C_cluster_483790::Pass_486210(char flag)
{
    int i;
    for (i = 0; i < width; i++)
        memset(mark[i], 0, height);
    for (int p = 1; p < world->player_count_48; p++) {
        unsigned char bit = 1 << (p - 1);
        int cx = ((TRIBE_Player*)(world->players_4c[p]))->ViewX_5A5B10();
        int cy = ((TRIBE_Player*)(world->players_4c[p]))->ViewY_5A5B50();
        Insert_484D80(&open, NewNode_484DE0(cx, cy, 0, 0, 0, 0, 0, 0, 0), 0);
        mark[cx][cy] += bit;
        while (open.next) {
            Node483790* n = open.next;
            int y = n->y;
            int x = n->x;
            int xm = x - 1;
            int xp = x + 1;
            int ym = y - 1;
            int y1 = y + 1;
            unsigned char a = n->cell->a;
            open.next = n->next;
            Insert_484D80(Spare(), n, 1);
            if (flag) {
                if (x > 0)
                    TryP486210(this, xm, y, bit);
                if (x < maxX)
                    TryP486210(this, xp, y, bit);
                if (y > 0)
                    TryP486210(this, x, ym, bit);
                if (y < maxY)
                    TryP486210(this, x, y1, bit);
            } else {
                if (x > 0)
                    TryA486210(this, xm, y, bit, a, 2);
                if (x < maxX)
                    TryA486210(this, xp, y, bit, a, 4);
                if (y > 0)
                    TryA486210(this, x, ym, bit, a, 1);
                if (y < maxY)
                    TryA486210(this, x, y1, bit, a, 8);
            }
        }
    }
    for (i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
            block[i][j] &= mark[i][j];
}

// Player view for the diplomacy slot +0x1C (0 = allied/self with player q).

#pragma function(memset)
static inline void Visit4866B0(C_cluster_483790* self, int nx, int ny, unsigned char bits)
{
    if ((self->mark[nx][ny] & bits) != bits) {
        self->mark[nx][ny] |= bits;
        if (!(self->block[nx][ny] & bits))
            self->Insert_484D80(&self->open, self->NewNode_484DE0(nx, ny, 0, 0, 0, 0, 0, 0, 0), 1);
    }
}

#pragma intrinsic(memset)
// 0x4866B0 — allied reachability: like 0x486210, but each player's flood
// carries the mask of players it is not hostile to (slot +0x1C == 0), skips
// tiles already holding that whole mask, and ORs it in. Neighbour visits go
// through an inline helper (the original materialises x-1 etc. in ecx).
// WIP (57 lines): only stack slots differ: the original spills the CSE'd
// &mark[nx][ny] to [esp+14] below the player counter ([esp+18]) and y+1
// ([esp+1c]); ours puts the spill last ([esp+1c]), plus one load-order
// swap in the !flag y-1 visit. Tried function-scope p/y1, i as the player
// counter, a pointer local / reference / value copy in the helper (those
// enregister and lose the lea), a macro/textual expansion, int bits,
// permute --climb 4.
// W11-2: ralog -l: in the !flag y-1 visit the inlined ny copy ($T, ecx) is live when
// [11c] is loaded, so the round robin skips ecx (orig loads the row before y-1). A
// (nx, y, dy) helper: no change; textual y-1 at that site: 46. Frame: slotlog lists
// a,p,y1,? (orig order); ours puts the regalloc spill of &mark[..] lowest.
// 2026-12-21 wave 5: named neighbour locals xm/xp/ym next to y1 (as the matched sibling 0x486BC0): MATCH.
MATCH_FUNC(0x4866B0)
void C_cluster_483790::Pass_4866B0(char flag)
{
    int i;
    for (i = 0; i < width; i++)
        memset(mark[i], 0, height);
    for (int p = 1; p < world->player_count_48; p++) {
        unsigned char bits = 0;
        for (int q = 1; q < world->player_count_48; q++) {
            if (!world->players_4c[p]->IsSelf_4AAEE0(q))
                bits += 1 << (q - 1);
        }
        int cx = ((TRIBE_Player*)(world->players_4c[p]))->ViewX_5A5B10();
        int cy = ((TRIBE_Player*)(world->players_4c[p]))->ViewY_5A5B50();
        if ((mark[cx][cy] & bits) != bits) {
            Insert_484D80(&open, NewNode_484DE0(cx, cy, 0, 0, 0, 0, 0, 0, 0), 0);
            mark[cx][cy] |= bits;
        }
        while (open.next) {
            Node483790* n = open.next;
            int y = n->y;
            int x = n->x;
            int xm = x - 1;
            int xp = x + 1;
            int ym = y - 1;
            int y1 = y + 1;
            unsigned char a = n->cell->a;
            open.next = n->next;
            Insert_484D80(Spare(), n, 1);
            if (flag) {
                if (x > 0 && Passable_4861C0(xm, y)) {
                    Visit4866B0(this, xm, y, bits);
                }
                if (x < maxX && Passable_4861C0(xp, y)) {
                    Visit4866B0(this, xp, y, bits);
                }
                if (y > 0 && Passable_4861C0(x, ym)) {
                    Visit4866B0(this, x, ym, bits);
                }
                if (y < maxY && Passable_4861C0(x, y1)) {
                    Visit4866B0(this, x, y1, bits);
                }
            } else {
                if (x > 0 && (a & 2)) {
                    Visit4866B0(this, xm, y, bits);
                }
                if (x < maxX && (a & 4)) {
                    Visit4866B0(this, xp, y, bits);
                }
                if (y > 0 && (a & 1)) {
                    Visit4866B0(this, x, ym, bits);
                }
                if (y < maxY && (a & 8)) {
                    Visit4866B0(this, x, y1, bits);
                }
            }
        }
    }
    for (i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
            block[i][j] &= mark[i][j];
}

// 0x486BC0 — wall-gap pass (analysis flag set): clear +0x11C, then from each
// player's view centre flood bit 1 << (player - 1) carrying a distance
// (node +0x18; +1 when the node's cell byte is 0). At distances in (0, 3)
// (exactly 1.0 for a non-zero cell byte) the 8 neighbours that are blocked
// for the player are queued with the same distance; otherwise the 4
// neighbours open in the cell's side bits are queued with distance 1.0 when
// blocked for the player, else 0. Finally keep in +0x120 only the blocker
// bits of reached tiles. The 0 / 1.0 pushes are
// two NewNode calls in an if/else that cross-jumping merges (a ternary
// argument spills a float temp instead).
MATCH_FUNC(0x486BC0)
void C_cluster_483790::Pass_486BC0()
{
    int i;
    for (i = 0; i < width; i++)
        memset(mark[i], 0, height);
    for (int p = 1; p < world->player_count_48; p++) {
        unsigned char bit = 1 << (p - 1);
        int cx = ((TRIBE_Player*)(world->players_4c[p]))->ViewX_5A5B10();
        int cy = ((TRIBE_Player*)(world->players_4c[p]))->ViewY_5A5B50();
        Insert_484D80(&open, NewNode_484DE0(cx, cy, 0, 0, 0, 0, 0, 0, 0), 0);
        mark[cx][cy] += bit;
        while (open.next) {
            Node483790* n = open.next;
            int x = n->x;
            int y = n->y;
            int xm = x - 1;
            int xp = x + 1;
            int ym = y - 1;
            int yp = y + 1;
            float d = n->dist;
            unsigned char a = n->cell->a;
            open.next = n->next;
            Insert_484D80(Spare(), n, 1);
            if (!a)
                d += 1.0;
            if (d > 0.0f && d < 3.0f) {
                if (a && d != 1.0f)
                    continue;
                if (xm >= 0) {
                    if (!(mark[xm][y] & bit) && (block[xm][y] & bit) == bit) {
                        mark[xm][y] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xm, y, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (xp < width) {
                    if (!(mark[xp][y] & bit) && (block[xp][y] & bit) == bit) {
                        mark[xp][y] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xp, y, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (ym >= 0) {
                    if (!(mark[x][ym] & bit) && (block[x][ym] & bit) == bit) {
                        mark[x][ym] += bit;
                        Insert_484D80(&open, NewNode_484DE0(x, ym, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (yp < height) {
                    if (!(mark[x][yp] & bit) && (block[x][yp] & bit) == bit) {
                        mark[x][yp] += bit;
                        Insert_484D80(&open, NewNode_484DE0(x, yp, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (ym >= 0 && xm >= 0) {
                    if (!(mark[xm][ym] & bit) && (block[xm][ym] & bit) == bit) {
                        mark[xm][ym] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xm, ym, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (yp < height && xm >= 0) {
                    if (!(mark[xm][yp] & bit) && (block[xm][yp] & bit) == bit) {
                        mark[xm][yp] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xm, yp, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (ym >= 0 && xp < width) {
                    if (!(mark[xp][ym] & bit) && (block[xp][ym] & bit) == bit) {
                        mark[xp][ym] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xp, ym, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (yp < height && xp < width) {
                    if (!(mark[xp][yp] & bit) && (block[xp][yp] & bit) == bit) {
                        mark[xp][yp] += bit;
                        Insert_484D80(&open, NewNode_484DE0(xp, yp, 0, d, 0, 0, 0, 0, 0), 1);
                    }
                }
            } else {
                if (x > 0) {
                    if (!(mark[xm][y] & bit) && (a & 2)) {
                        mark[xm][y] += bit;
                        if (!(block[xm][y] & bit))
                            Insert_484D80(&open, NewNode_484DE0(xm, y, 0, 0, 0, 0, 0, 0, 0), 1);
                        else
                            Insert_484D80(&open, NewNode_484DE0(xm, y, 0, 1.0f, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (x < maxX) {
                    if (!(mark[xp][y] & bit) && (a & 4)) {
                        mark[xp][y] += bit;
                        if (!(block[xp][y] & bit))
                            Insert_484D80(&open, NewNode_484DE0(xp, y, 0, 0, 0, 0, 0, 0, 0), 1);
                        else
                            Insert_484D80(&open, NewNode_484DE0(xp, y, 0, 1.0f, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (y > 0) {
                    if (!(mark[x][ym] & bit) && (a & 1)) {
                        mark[x][ym] += bit;
                        if (!(block[x][ym] & bit))
                            Insert_484D80(&open, NewNode_484DE0(x, ym, 0, 0, 0, 0, 0, 0, 0), 1);
                        else
                            Insert_484D80(&open, NewNode_484DE0(x, ym, 0, 1.0f, 0, 0, 0, 0, 0), 1);
                    }
                }
                if (y < maxY) {
                    if (!(mark[x][yp] & bit) && (a & 8)) {
                        mark[x][yp] += bit;
                        if (!(block[x][yp] & bit))
                            Insert_484D80(&open, NewNode_484DE0(x, yp, 0, 0, 0, 0, 0, 0, 0), 1);
                        else
                            Insert_484D80(&open, NewNode_484DE0(x, yp, 0, 1.0f, 0, 0, 0, 0, 0), 1);
                    }
                }
            }
        }
    }
    for (i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
            block[i][j] &= mark[i][j];
}
