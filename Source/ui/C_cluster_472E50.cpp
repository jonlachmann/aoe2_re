// C_cluster_472E50 — the 12-byte-cell grid object (rows at +0x0C, per-row
// counts at +0x10, row count at +0x08). 0x472EF0 (the setter) lives in
// Source/ui/free_ui.cpp as S472EF0.
#include "Function.hpp"

struct T472E50Cell {
    int value;                     // +0x00
    int field_04;
    unsigned char flag_8;          // +0x08
    unsigned char flag_9;          // +0x09
    unsigned char flag_a;          // +0x0A
    char pad_0b;
};

class C_cluster_472E50 {
public:
    char pad_00[0x08];
    int field_08;                  // +0x08 row count
    T472E50Cell** field_0c;        // +0x0C row pointer array
    int* field_10;                 // +0x10 per-row count array
    int Get_472E50(int row, int col, unsigned char* f8, unsigned char* f9,
                   unsigned char* fa);
};

// 0x472E50 — grid getter: reject row/col outside +0x08 and the +0x10 per-row
// count (returns 0), copy the cell's three flag bytes out, and return the
// cell value with bit 30/29/28 set for each non-zero flag.
MATCH_FUNC(0x472E50)
int C_cluster_472E50::Get_472E50(int row, int col, unsigned char* f8,
                                 unsigned char* f9, unsigned char* fa)
{
    if (row < 0 || row >= field_08 || col < 0 || col >= field_10[row])
        return 0;
    *f8 = field_0c[row][col].flag_8;
    *f9 = field_0c[row][col].flag_9;
    *fa = field_0c[row][col].flag_a;
    int flags = 0;
    if (field_0c[row][col].flag_8)
        flags = 0x40000000;
    if (field_0c[row][col].flag_9)
        flags |= 0x20000000;
    if (field_0c[row][col].flag_a)
        flags |= 0x10000000;
    return field_0c[row][col].value | flags;
}
