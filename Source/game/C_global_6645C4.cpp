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

MATCH_FUNC(0x4B0EA0)
void THotkeyTable::M_4B0EA0(int a1)
{
    field_2cc = a1;
    if (a1 == -1) {
        field_154 = 0;
    } else {
        field_154 = g_game_6645c4->Sound_41F6E0(a1);
    }
}
