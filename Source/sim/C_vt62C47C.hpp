// TRIBE_Scenario — vtable class 0x62C47C (ctor 0x5C0AA0 over base 0x4CD4D0): per-player
// tables for 16 players. Raw-offset layout (base 0x4CD4D0 not modelled; the
// ctor views in sim/C_vt62C47C.cpp carry it).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TRIBE_Player;   // sim/C_vt62C47C.cpp
class RGE_Game_World;   // sim/C_vt62C47C.cpp

#include "sim/VictoryCond5C1C30.hpp"

// vtable 0x62C47C (was C_vt62C47C)
class TRIBE_Scenario {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
#include "sim/tribe_scenario_fields.inc"

    void* GetObject_5C20E0(int id);
    void Init_5C1270();
    void Clear_5C12F0();
    void Reset_5C1440();
    void SetDiplomacy_5C14A0(int a, int b, int v);
    int Add_5C1630(int p, int v);
    int Add_5C1680(int p, int v);
    int Add_5C16D0(int p, int v);
    void Clr_5C1720(int p);
    void Clr_5C1770(int p);
    void Clr_5C17C0(int p);
    int Get_5C1850(int p, int i);
    int Get_5C1890(int p, int i);
    int Get_5C18D0(int p, int i);
    void Set_5C1610(int index, int v);
    void Set_5C1810(int index, int v);
    void Set_5C1830(int index, int v);
    void ApplyLists_5C2100();
    void Save_4CEDF0(int fd);     // base 0x4CD4D0 save body (slot 3)
    void Save_5C1080(int fd);     // 0x5C1080 save override
    void Apply_5C1A50();          // 0x5C1A50 push the settings into the players
    void Refresh_5C1C30(int apply);     // 0x5C1C30 refresh before saving
    void ApplyPlayerLists_5C21F0(TRIBE_Player* p);
    // raw-offset accessors (0x5C1360..0x5C1A40)
    int Set_5C1360(int value);
    void M_5C13A0(int v);
    void Init_5C1480();
    int GetDiplomacy_5C14E0(int a2, int a3);
    void Set_5C1510(int index, int value);
    void Set_5C1530(int index, int value);
    void Set_5C1550(int index, int value);
    void Set_5C1570(int index, int value);
    void SetFlag_5C1590(int on);
    int Get_5C1910(int index);
    int Get_5C1930(int index);
    int Get_5C1950(int index);
    int Get_5C1970(int index);
    int Get_5C1990(int index);
    void Dtor_5C0BA0();
    int Get_5C19B0(int index);
    int Get_5C1A20(int index);
    int Get_5C1A30(int index);
    int Get_5C1A40(int index);
    TRIBE_Scenario* D_5C0B80(int flags);   // 0x5C0B80 scalar deleting dtor (slot 0)
};
