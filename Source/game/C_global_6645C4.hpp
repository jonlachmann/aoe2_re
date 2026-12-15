// C_global_6645C4 — global class anchored at 0x6645C4 (game region).
// This TU carries the single byte-verified bounded dword-table store (0x473110).
#pragma once

#include "Function.hpp"

// 0x66DB60 — static decoded-key record returned by 0x473390.
struct T473390Key {
    int value;                    // +0x00 key code without flag bits
    int id;                       // +0x04 always -1
    unsigned char f8, f9, fa, fb; // +0x08 flags from bits 30/29/28
};
extern T473390Key g_66db60;

class C_global_6645C4 {
public:
    char pad_00[4];
    int field_4;                  // +0x04 count
    int field_8;                  // +0x08 row count
    int** field_c;                // +0x0C block pointer table
    int* field_10;                // +0x10 row capacity table
    char pad_14[0x18 - 0x14];
    int* arr_18;                  // +0x18 table base
    char pad_1c[0x11c - 0x1c];
    int field_11c;                // +0x11C
    int field_120;                // +0x120
    char pad_124[0x128 - 0x124];
    unsigned char array_128[9];   // +0x128
    char pad_131[0x134 - 0x131];
    int field_134;                // +0x134
    char pad_138[0x13c - 0x138];
    unsigned char field_13c;      // +0x13C
    char pad_13d[0x154 - 0x13d];
    int field_154;                // +0x154
    char pad_158[0x2cc - 0x158];
    int field_2cc;                // +0x2CC

    int Find_472FB0(int row, int value, unsigned char f8, unsigned char f9,
                    unsigned char fa);
    char Name_473010(int row, int col, char* out);
    char Name_473140(int i, char* out);
    char Hook_472B20(int a1, int a2);   // 0x472B20 reload the player HKI data
    int Rows_47D9F0();                  // 0x47D9F0 returns field_8
    static T473390Key* __stdcall Decode_473390(int v);
    bool M_473110(int i, int v);
    bool M_4732E0(int a1, int a2);
    bool M_473200(int a1, int a2);
    void M_4732B0(int a1);
    void M_4B0EA0(int a1);
    bool M_4730D0(int x, int y, int v);
    // 0x472EF0 grid setter (body matched as S472EF0::M_472EF0 in free_ui.cpp;
    // same +8/+0xC/+0x10 row layout, called on this object).
    void M_472EF0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_539B00(int a1);
    void M_539C80();
    void M_53A1C0(int unused);
    void M_53BD10(int a, int b);
    int Hotkey_53A960(int id);          // 0x53A960 unit-command hotkey (row 3)
    int Hotkey_53AE30(int id);          // 0x53AE30 train/build hotkey
    int Hotkey_53B3D0(int id);          // 0x53B3D0 game-screen command hotkey
    int M_53B9E0(int* row, int key, int a3, int ctrl, int shift); // clear the hotkey already using key
    // 0x4645A0 / 0x464610 are T463320 methods (gfx/T463320.cpp).
};
