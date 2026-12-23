// C_cluster_472AA0 — cluster anchored at 0x472AA0 (ui region).
// This TU carries the single byte-verified five-field clear (method 0x472B00).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_472AA0 {
public:
    char pad_00[4];
    int groupCount_4;                  // +0x04 command-name count
    int rowCount_8;                  // +0x08 hotkey row count
    int** rows_c;                // +0x0C row block table (12-byte cells)
    int* rowCap_10;                // +0x10 per-row cell counts
    char* playerName_14;               // +0x14 player-name buffer
    int* groupNames_18;                // +0x18 command-name id table

    char LoadPlayer_472B20(int a1, PTRINT a2);   // load player HKI data into +0x14
    void Clear_472B00();
    C_cluster_472AA0* Init_472AA0(int a1, PTRINT a2);
    char Load_472C10(int fd);
    char Save_472CC0(int unused, char* prefix);
    char Save_472D40(int fd);
    void Free_472DE0();
    // grid helpers matched in game/C_global_6645C4.cpp (same object)
    bool AddRow_473200(int a1, int a2);
    void InitGroups_4732B0(int a1);
    bool ReserveRow_4732E0(int a1, int a2);
};
