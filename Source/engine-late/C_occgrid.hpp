// C_occgrid — the unit occupancy grid (live instance g_772278): per-layer
// occupant lists in nrows x (ncols + 1) cells, five per-class gather buffers
// (0x772260 / counts 0x77224C) and a 32x32 distance table. Ctor 0x5DCC40,
// free 0x5DCD10, reset 0x5DCDD0, update 0x5DCEF0, gather 0x5DD0B0. Owner
// header created by the S7 structure pass from the TU-local views of
// C_occgrid.cpp (OccGrid, OccGrid2).
#pragma once

#include "Function.hpp"

struct OccEntry { int id; unsigned char b4, b5, b6, b7; };   // 8 bytes
struct OccCell { OccEntry* items; short cap; short count; };

class OccGrid {
public:
    OccCell** rows_00;            // +0x00
    void* buckets_04[5];          // +0x04 per-class gather buffers (0x772260)
    int nrows_18;                 // +0x18
    int ncols_1c;                 // +0x1C
    unsigned char* dist_20;       // +0x20 32x32 distance table
    OccGrid* Init_5DCC40(int nrows, int ncols);
    void Free_5DCD10();
    void Reset_5DCDD0();
    void Update_5DCEF0(int id, unsigned char b5, unsigned char b6, unsigned char b7,
                       unsigned char b4, int col, unsigned old_bits, unsigned new_bits,
                       OccEntry** slots);
    int Gather_5DD0B0(int x, int y, int range, int row, int* cols, int n, int* kinds);
};
