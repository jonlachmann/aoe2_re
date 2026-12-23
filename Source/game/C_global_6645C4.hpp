// THotkeyTable — global class anchored at 0x6645C4 (game region).
// This TU carries the single byte-verified bounded dword-table store (0x473110).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// 0x66DB60 — static decoded-key record returned by 0x473390.
struct T473390Key {
    int value;                    // +0x00 key code without flag bits
    int id;                       // +0x04 always -1
    unsigned char f8, f9, fa, fb; // +0x08 flags from bits 30/29/28
};
extern T473390Key g_hotkey_key_66db60;

// was C_global_6645C4
class THotkeyTable {
public:
#include "game/hotkey_table_fields.inc"

    int Find_472FB0(int row, int value, unsigned char f8, unsigned char f9,
                    unsigned char fa);
    char Name_473010(int row, int col, char* out);
    char Name_473140(int i, char* out);
    char LoadPlayer_472B20(int a1, PTRINT a2);   // 0x472B20 reload the player HKI data
    int Rows_47D9F0();                  // 0x47D9F0 returns rowCount_8
    static T473390Key* __stdcall Decode_473390(int v);
    bool SetGroupName_473110(int i, int v);
    bool ReserveRow_4732E0(int a1, int a2);
    bool AddRow_473200(int a1, int a2);
    void InitGroups_4732B0(int a1);
    bool SetCellId_4730D0(int x, int y, int v);
    void SetHotkey_472EF0(int a1, int a2, int a3, int a4, int a5, int a6, int a7); // 0x472EF0 set a hotkey cell
    int Get_4731E0(int a2);             // 0x4731E0 row a2 capacity (0 out of range)
    void InitHotkeys_539B00(PTRINT a1);
    void SetDefaultHotkeys_539C80();
    void M_53A1C0(PTRINT unused);
    void SetDefaultHotkey_53BD10(int a, int b);
    int ClearKey_53B9E0(int* row, int key, int a3, int ctrl, int shift); // clear the hotkey already using key
    // 0x4645A0 / 0x464610 are TPlayerProfile methods (gfx/T463320.cpp).
};
