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
    int groupCount_4;                  // +0x04 count
    int rowCount_8;                  // +0x08 row count
    int** rows_c;                // +0x0C block pointer table
    int* rowCap_10;                // +0x10 row capacity table
    char pad_14[0x18 - 0x14];
    int* groupNames_18;                  // +0x18 table base
    char pad_1c[0x11c - 0x1c];
    int field_11c;                // +0x11C
    int field_120;                // +0x120
    char pad_124[0x128 - 0x124];
    unsigned char array_128[9];   // +0x128
    char pad_131[0x134 - 0x131];
    int field_134;                // +0x134
    char pad_138[0x13c - 0x138];
    unsigned char field_13c;      // +0x13C
    char f_13d;  // +0x13D aka b_13d
    char f_13e;  // +0x13E aka b_13e
    char pad_13F[0x15];
    int field_154;                // +0x154
    char pad_158_2[0x1C];
    int f_174;  // +0x174 aka field_174
    char pad_178[0x154];
    int field_2cc;                // +0x2CC

    int Find_472FB0(int row, int value, unsigned char f8, unsigned char f9,
                    unsigned char fa);
    char Name_473010(int row, int col, char* out);
    char Name_473140(int i, char* out);
    char LoadPlayer_472B20(int a1, int a2);   // 0x472B20 reload the player HKI data
    int Rows_47D9F0();                  // 0x47D9F0 returns rowCount_8
    static T473390Key* __stdcall Decode_473390(int v);
    bool SetGroupName_473110(int i, int v);
    bool ReserveRow_4732E0(int a1, int a2);
    bool AddRow_473200(int a1, int a2);
    void InitGroups_4732B0(int a1);
    void M_4B0EA0(int a1);
    bool SetCellId_4730D0(int x, int y, int v);
    void SetHotkey_472EF0(int a1, int a2, int a3, int a4, int a5, int a6, int a7); // 0x472EF0 set a hotkey cell
    int Get_4731E0(int a2);             // 0x4731E0 row a2 capacity (0 out of range)
    void InitHotkeys_539B00(int a1);
    void SetDefaultHotkeys_539C80();
    void M_53A1C0(int unused);
    void SetDefaultHotkey_53BD10(int a, int b);
    int Hotkey_53A960(int id);          // 0x53A960 unit-command hotkey (row 3)
    int Hotkey_53AE30(int id);          // 0x53AE30 train/build hotkey
    int Hotkey_53B3D0(int id);          // 0x53B3D0 game-screen command hotkey
    int ClearKey_53B9E0(int* row, int key, int a3, int ctrl, int shift); // clear the hotkey already using key
    // 0x4645A0 / 0x464610 are T463320 methods (gfx/T463320.cpp).
};
