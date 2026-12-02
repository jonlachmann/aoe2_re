#include "C_cluster_483790.hpp"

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
