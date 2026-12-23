// C_cluster_472AA0 — cluster anchored at 0x472AA0 (ui region).
// This TU carries the single byte-verified five-field clear (method 0x472B00).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_472AA0 {
public:
#include "game/hotkey_table_fields.inc"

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
