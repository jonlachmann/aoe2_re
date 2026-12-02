#include "C_cluster_4C5170.hpp"

// 0x4C5170 — true when no grid / r <= 0 / d < 0, or when the cell at (x,y)
// equals the eight cells at distance r (axis) and d (diagonal) around it.
MATCH_FUNC(0x4C5170)
unsigned char C_cluster_4C5170::Uniform_4C5170(int x, int y, int r, int d)
{
    if (grid == 0 || r <= 0 || d < 0)
        return 1;
    unsigned char c = Get_4C5280(x, y);
    if (Get_4C5280(x, y - r) != c || Get_4C5280(x + d, y - d) != c
        || Get_4C5280(x + r, y) != c || Get_4C5280(x + d, y + d) != c
        || Get_4C5280(x, y + r) != c || Get_4C5280(x - d, y + d) != c
        || Get_4C5280(x - r, y) != c || Get_4C5280(x - d, y - d) != c)
        return 0;
    return 1;
}

// 0x4C5280 — grid cell with x clamped to [0,max_x] and y to [0,max_y].
MATCH_FUNC(0x4C5280)
unsigned char C_cluster_4C5170::Get_4C5280(int x, int y)
{
    if (x < 0)
        x = 0;
    else if (x > max_x)
        x = max_x;
    if (y < 0)
        y = 0;
    else if (y > max_y)
        y = max_y;
    return grid->Get_5EC090(x, y);
}
