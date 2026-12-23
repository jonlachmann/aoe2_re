// C_cluster_472E50 — the 12-byte-cell grid object (rows at +0x0C, per-row
// counts at +0x10, row count at +0x08). 0x472EF0 (the setter) lives in
// Source/ui/free_ui.cpp as S472EF0.
#include "ui/C_cluster_472E50.hpp"

// 0x472E50 — grid getter: reject row/col outside +0x08 and the +0x10 per-row
// count (returns 0), copy the cell's three flag bytes out, and return the
// cell value with bit 30/29/28 set for each non-zero flag.
MATCH_FUNC(0x472E50)
int C_cluster_472E50::GetKey_472E50(int row, int col, unsigned char* f8,
                                 unsigned char* f9, unsigned char* fa)
{
    if (row < 0 || row >= rowCount_8 || col < 0 || col >= rowCap_10[row])
        return 0;
    *f8 = ((T472E50Cell**)rows_c)[row][col].flag_8;
    *f9 = ((T472E50Cell**)rows_c)[row][col].flag_9;
    *fa = ((T472E50Cell**)rows_c)[row][col].flag_a;
    int flags = 0;
    if (((T472E50Cell**)rows_c)[row][col].flag_8)
        flags = 0x40000000;
    if (((T472E50Cell**)rows_c)[row][col].flag_9)
        flags |= 0x20000000;
    if (((T472E50Cell**)rows_c)[row][col].flag_a)
        flags |= 0x10000000;
    return ((T472E50Cell**)rows_c)[row][col].value | flags;
}
