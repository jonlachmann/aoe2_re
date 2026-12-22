// thotkeytable.cpp: TU092 of the original link order (0x472EF0-0x473410), low confidence; name: inferred: 11 of 11 functions are THotkeyTable.
// Classes: nv:0x43C050
// Assembled by Scripts/tu_move.py from Source/game/C_global_6645C4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/C_global_6645C4.cpp
#include "C_global_6645C4.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_cluster_472E50.hpp"  // hotkey grid view (0x53B9E0)
extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // array allocator
extern void __cdecl Free_5F90B0(void* p);

// 0x4731E0 — bounded pointer-table lookup, 0 for invalid/missing.

// 0x472EF0 — seven-argument grid setter. Call sites pass the +0x83C grid
// object as `this` (not the 0x6645C4 global): reject a1/a2 outside +8 count and
// the +0x10 per-row counts, then fill a 0x20-byte buffer through the global
// 0x6645C4 object's vtable slot +0x24, parse it with 0x5FCFDC, and write the
// 12-byte row selected by a1/a2 (value, then the three byte fields).
extern int __cdecl sub_5FCFDC(char* a1);

// 12-byte hotkey cell of the +0x0C row blocks.
struct T472FB0Cell {
    int value;                     // +0x00 key code
    int id;                        // +0x04 string id (-1 = none)
    unsigned char f8, f9, fa;      // +0x08 ctrl/alt/shift flags
    char pad_0b;
};


MATCH_FUNC(0x472EF0)
void THotkeyTable::SetHotkey_472EF0(int a1, int a2, int a3, int a4, int a5, int a6,
                               int a7)
{
    if (a1 < 0 || a1 >= rowCount_8)
        return;
    if (a2 < 0 || a2 >= rowCap_10[a1])
        return;
    int value;
    if (a7 > -1)
    {
        char buf[0x20];
        g_game_6645c4->GetString_41C920(a7, buf, 0x20);
        if (buf[0] != 0)
        {
            int r = sub_5FCFDC(buf);
            value = r != 0 ? r : (int)(signed char)buf[0];
        }
        else
            value = a3;
    }
    else
        value = a3;
    int off = a2 * 12;
    *(int*)((char*)rows_c[a1] + off) = value;
    *((unsigned char*)rows_c[a1] + off + 8) = (unsigned char)a4;
    *((unsigned char*)rows_c[a1] + off + 9) = (unsigned char)a5;
    *((unsigned char*)rows_c[a1] + off + 0xa) = (unsigned char)a6;
}

// 0x472FB0 — index of the cell in row `row` with this key and flags, -1 if none.
MATCH_FUNC(0x472FB0)
int THotkeyTable::Find_472FB0(int row, int value, unsigned char f8,
                                 unsigned char f9, unsigned char fa)
{
    if (row >= 0 && row < rowCount_8) {
        int i;
        for (i = 0; i < rowCap_10[row]; i++) {
            T472FB0Cell* c = &((T472FB0Cell*)rows_c[row])[i];
            if (c->value == value && c->f8 == f8 && c->f9 == f9 && c->fa == fa)
                return i;
        }
    }
    return -1;
}

// 0x473010 — copy the string of cell (row, col)'s id (0x6645C4 slot +0x24)
// into out; an id < 0 clears out. Returns 1 only when a string was copied.
MATCH_FUNC(0x473010)
char THotkeyTable::Name_473010(int row, int col, char* out)
{
    char buf[256] = "";
    if (row >= 0 && row < rowCount_8 && col >= 0 && col < rowCap_10[row] && out != 0) {
        int id = ((T472FB0Cell*)rows_c[row])[col].id;
        if (id >= 0) {
            g_game_6645c4->GetString_41C920(id, buf, 0x100);
            strcpy(out, buf);
            return 1;
        }
        *out = 0;
    }
    return 0;
}

MATCH_FUNC(0x4730D0)
bool THotkeyTable::SetCellId_4730D0(int x, int y, int v)
{
    if (x < 0 || x >= rowCount_8)
        return false;
    if (y < 0)
        return false;
    if (y >= rowCap_10[x])
        return false;
    rows_c[x][y * 3 + 1] = v;
    return true;
}

MATCH_FUNC(0x473110)
bool THotkeyTable::SetGroupName_473110(int i, int v)
{
    if (i >= 0 && i < groupCount_4) {
        groupNames_18[i] = v;
        return true;
    }
    return false;
}

// 0x473140 — same as 0x473010 for the +0x18 row-id table.
MATCH_FUNC(0x473140)
char THotkeyTable::Name_473140(int i, char* out)
{
    char buf[256] = "";
    if (i >= 0 && i < groupCount_4 && out != 0) {
        int id = groupNames_18[i];
        if (id >= 0) {
            g_game_6645c4->GetString_41C920(id, buf, 0x100);
            strcpy(out, buf);
            return 1;
        }
        *out = 0;
    }
    return 0;
}

// 0x4731E0 — capacity of row a2 (the +0x10 table), 0 when out of range.
MATCH_FUNC(0x4731E0)
int THotkeyTable::Get_4731E0(int a2)
{
    int v2;
    if (a2 >= 0 && a2 < this->rowCount_8 && (v2 = (int)this->rowCap_10) != 0)
        return *(int*)(v2 + 4 * a2);
    else
        return 0;
}

#pragma function(memcpy)
// 0x473200 — ensure row a1 has room for a2 entries: when field_8 already
// exceeds a1, just grow via 0x4732E0; otherwise allocate two a1+1 arrays, copy
// the live row-count and block-pointer tables, free the old ones, install the
// new tables and grow the row. Always returns true (0x4732E0's result is
// ignored). The first memcpy comes out as a bare `rep movsd` because VC6
// folds field_8*4 against the field_8 > 0 guard it just loaded.
MATCH_FUNC(0x473200)
#pragma intrinsic(memcpy)
bool THotkeyTable::AddRow_473200(int a1, int a2)
{
    if (a1 < 0)
        return false;
    if (rowCount_8 <= a1)
    {
        int n = a1 + 1;
        int* rows = (int*)sub_5F8FF0(n, 4);
        int** blocks = (int**)sub_5F8FF0(n, 4);
        if (rowCount_8 > 0)
        {
            memcpy(rows, rowCap_10, rowCount_8 * 4);
            Free_5F90B0(rowCap_10);
            memcpy(blocks, rows_c, rowCount_8 * 4);
            Free_5F90B0(rows_c);
        }
        rowCap_10 = rows;
        rowCount_8 = n;
        rows_c = blocks;
    }
    ReserveRow_4732E0(a1, a2);
    return true;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)

MATCH_FUNC(0x4732B0)
void THotkeyTable::InitGroups_4732B0(int a1)
{
    if (groupCount_4 == 0) {
        groupCount_4 = a1;
        groupNames_18 = (int*)sub_5F8FF0(a1 + 1, 4);
    }
}

// 0x4732E0 — grow index a1 of the cluster to a2 entries. Fail only when the
// index is out of range; when it already has at least a2 entries return true.
// Otherwise allocate a2*0x0C bytes, copy the old entries, free the old block,
// set dword +4 of each new entry to -1, and record the new count and block.
// field_10[a1] is re-read each time (no local), which is what matched.
MATCH_FUNC(0x4732E0)
#pragma intrinsic(memcpy)
bool THotkeyTable::ReserveRow_4732E0(int a1, int a2)
{
    if (a1 < 0 || a1 >= rowCount_8)
        return false;
    if (rowCap_10[a1] < a2)
    {
        int* buf = (int*)sub_5F8FF0(a2, 0xc);
        if (rowCap_10[a1] > 0)
        {
            memcpy(buf, rows_c[a1], rowCap_10[a1] * 0xc);
            Free_5F90B0(rows_c[a1]);
        }
        for (int i = rowCap_10[a1]; i < a2; i++)
            buf[i * 3 + 1] = -1;
        rowCap_10[a1] = a2;
        rows_c[a1] = buf;
    }
    return true;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x473390 — decode a packed key (bits 30/29/28 = flags, see 0x472E50) into
// the static key record at 0x66DB60 and return it. Store order f8,f9,fa,
// value,fb,id was found by brute force.
MATCH_FUNC(0x473390)
T473390Key* __stdcall THotkeyTable::Decode_473390(int v)
{
    g_66db60.f8 = 0;
    g_66db60.f9 = 0;
    g_66db60.fa = 0;
    g_66db60.value = v;
    g_66db60.fb = 0;
    g_66db60.id = -1;
    if (v & 0x40000000) {
        v &= ~0x40000000;
        g_66db60.f8 = 1;
        g_66db60.value = v;
    }
    if (v & 0x20000000) {
        v &= ~0x20000000;
        g_66db60.f9 = 1;
        g_66db60.value = v;
    }
    if (v & 0x10000000) {
        v &= ~0x10000000;
        g_66db60.fa = 1;
        g_66db60.value = v;
    }
    return &g_66db60;
}
#pragma intrinsic(memcpy)
