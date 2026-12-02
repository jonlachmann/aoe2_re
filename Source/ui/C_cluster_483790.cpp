#include "C_cluster_483790.hpp"
#include <math.h>

typedef C_cluster_483790_Node Node483790;
typedef C_cluster_483790_Cell Cell483790;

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

// 0x4845F0 — expand quadtree cell (level, x, y) from node src in direction dir:
// open a search node on a fully covered cell, descend into split cells, else
// climb to the parent. Returns the node when its cell is a goal cell.
// WIP (672 vs 652): register allocation in the open-node branch. The original
// keeps dir in ebx and x/y in edx/eax throughout (cx in edx, cy in edi, dx
// spilled into the parent slot, 0xC frame); ours puts cy in ebx, spills `half`
// and reloads dir. Tried: check before c, no `a` local, half inline/swapped,
// ternary as ||/flag var, a copy of src.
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
                int cx, cy;
                if (level > 0) {
                    int half = 1 << (level - 1);
                    cx = (x << level) + half;
                    cy = (y << level) + half;
                } else {
                    cx = x;
                    cy = y;
                }

                unsigned char flag = 0;
                Node483790* p = src->parent;
                int dx, dy;
                float rr;
                if (p != 0 && src->flag == 0
                    && ((dir == 2 || dir == 4) ? (src->dir == 1 || src->dir == 8)
                                               : (src->dir == 2 || src->dir == 4))) {
                    flag = 1;
                    dx = p->cx - cx;
                    rr = p->travelled * 1.1f;
                    dy = p->cy - cy;
                } else {
                    dx = src->cx - cx;
                    rr = r;
                    dy = src->cy - cy;
                }
                int d1 = dy * dy + dx * dx;
                int ex = goalX - cx;
                int ey = goalY - cy;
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
            int x2 = x << 1;
            int y2 = y << 1;
            Node483790* n;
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
// WIP (432 vs 425): the original computes x2+1 and y2+1 before the first call
// and parks x2+1/y2/y2+1 in the dead x/y/level arg slots; ours computes x2+1
// lazily at the second call. Tried explicit x3/y3 locals (worse), x <<= 1 on
// the params, one summed expression, x*2 / x+x / x<<1, level-- .
WIP_FUNC(0x484A30)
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
        int nl = level - 1;
        int x2 = x << 1;
        int y2 = y << 1;
        cnt = MarkCell_484A30(nl, x2, y2, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x2 + 1, y2, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x2, y2 + 1, px, py, r, maxd, set);
        cnt += MarkCell_484A30(nl, x2 + 1, y2 + 1, px, py, r, maxd, set);
    }
    return cnt;
}

// 0x484BE0 — 1 when any occupied level-0 cell under (level, x, y) lies within
// maxd of (px, py) after subtracting radius r.
// WIP (400 vs 405): loop body matches; setup differs. The original has this in
// edx, i in edi, y1 in ebx and spills a dead size+y0 temp into the level slot;
// ours swaps eax/edx and ebx/edi. Tried y0-first order, x/y <<= level on the
// params, `<` bounds, a yEnd temp, inline 1<<level.
WIP_FUNC(0x484BE0)
char C_cluster_483790::InRange_484BE0(int level, int x, int y, float px, float py,
                                      float r, float maxd)
{
    if ((minXb >> level) > x || (minYb >> level) > y
        || (maxXb >> level) < x || (maxYb >> level) < y)
        return 0;
    maxd += 0.5f;
    px -= 0.5f;
    py -= 0.5f;
    int size = 1 << level;
    int x0 = x << level;
    int y0 = y << level;
    int x1 = size + x0 - 1;
    int y1 = size + y0 - 1;
    for (int i = x0; i <= x1; i++) {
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

// 0x485ED0 — 1 when tile (x, y) holds an object whose master type is 8 or 0x20.
MATCH_FUNC(0x485ED0)
char C_cluster_483790::HasWallOrGate_485ED0(int x, int y)
{
    if (x >= 0 && x < width && y >= 0 && y < height) {
        C_cluster_483790_Tile* t = &rows[y][x];
        if (t->objCount) {
            for (int i = 0; i < t->objCount; i++) {
                short type = t->objs[i]->master->type;
                if (type == 8 || type == 0x20)
                    return 1;
            }
        }
    }
    return 0;
}

// 0x4861C0 — tile (x, y) terrain has a positive cost.
MATCH_FUNC(0x4861C0)
char C_cluster_483790::Passable_4861C0(int x, int y)
{
    if (terrainCost[rows[y][x].terrain] > 0.0f)
        return 1;
    return 0;
}
