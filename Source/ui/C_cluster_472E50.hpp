// C_cluster_472E50 — the 12-byte-cell grid object (rows at +0x0C, per-row
// counts at +0x10, row count at +0x08): the hotkey table (game object +0x10A4;
// cell value = key code, flags = ctrl/alt/shift). 0x472EF0 (the setter) lives
// in Source/ui/free_ui.cpp as S472EF0.
#pragma once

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
    int rowCount_08;                  // +0x08 row count
    T472E50Cell** rows_0c;        // +0x0C row pointer array
    int* rowCap_10;                 // +0x10 per-row count array
    int GetKey_472E50(int row, int col, unsigned char* f8, unsigned char* f9,
                   unsigned char* fa);
    int Hotkey_53A960(int id);   // moved from C_global_6645C4 (rename.py)
    int Hotkey_53B3D0(int id);   // moved from C_global_6645C4 (rename.py)
    int Hotkey_53AE30(int id);   // moved from C_global_6645C4 (rename.py)
};
