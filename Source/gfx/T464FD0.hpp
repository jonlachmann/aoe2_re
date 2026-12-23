// RGE_Game_Info — player profile list kept at app +0x1C (no vtable; file name at
// +0x14, current profile index at +0x00, TPlayerProfile profile pointers at +0x08,
// campaign files at +0x10). Ctor body 0x4647C0 loads the list file, methods
// 0x464980..0x465140 (TU gfx/T464FD0.cpp). 0x464FD0 returns the current
// item's name (0x43FAB0), 0x464FF0 its number (0x464290); both bail out when
// the index is negative.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// was T464FD0
class RGE_Game_Info {
public:
    int index_0;              // +0x00 current item (-1 = none)
    int count_4;              // +0x04 item count
    char** items_8;           // +0x08 item pointers (TPlayerProfile, 0x140 bytes)
    int count_c;              // +0x0C campaign file count
    char** tables_10;         // +0x10 campaign files (0x20c-byte, ctor 0x422460)
    char name_14[0x104];      // +0x14 list file name
    int next_id_118;            // +0x118 next record id

    RGE_Game_Info* Init_4647C0(char* name);   // ctor body (returns this)
    void Free_464980();
    void Save_464A30(char* name);
    void Scan_464AF0();
    char Add_464CA0(char* name);
    char SetName_464D70(char* a1);
    bool Set_464D90(int value);
    char SelectCampaign_464DB0(int a1);
    char SelectScenario_464DE0(int a1, int a2);
    int Names_464E10(char*** out, int* sel);
    int Tables_464E80(char*** out, int* sel);
    // Inline wrapper: clearing *out inside it places the zero store after
    // both argument pushes, as in the callers (0x4E8EA0).
    int GetTables(char*** out, int* sel)
    {
        *out = 0;
        return Tables_464E80(out, sel);
    }
    int ScenarioNames_464F00(PTRINT a1, int* sel);
    int GetScenario_464F50();
    int CampaignIndex_464F70();
    int ScenarioCount_464F90();
    void M_464FB0(int v);
    char* Other_464FD0();
    int ProfileId_464FF0();
    void CompleteScenario_465010();
    char IsScenarioDone_465040(int a1);
    int OpenScenario_465070();
    void Remove_465090(int idx);
    void ReadSetup_465100();
    void ApplySetup_465110();
    void ReadSetup2_465120();
    void Apply_465140();
};
