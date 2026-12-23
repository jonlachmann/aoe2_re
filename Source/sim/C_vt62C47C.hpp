// TRIBE_Scenario — vtable class 0x62C47C (ctor 0x5C0AA0 over base 0x4CD4D0): per-player
// tables for 16 players. Raw-offset layout (base 0x4CD4D0 not modelled; the
// ctor views in sim/C_vt62C47C.cpp carry it).
#pragma once

#include "Function.hpp"

class TRIBE_Player;   // sim/C_vt62C47C.cpp
class RGE_Game_World;   // sim/C_vt62C47C.cpp

// 0x3C-byte custom victory condition (12 per player at +0x1B8C), turned into
// score nodes by 0x5C1C30.
struct VictoryCond5C1C30 {
    int obj_type_00;              // +0x00 unit type
    int none_left_04;             // +0x04
    int player_08;                // +0x08 target player
    int f0c;                      // +0x0C
    float x0_10;                  // +0x10 area
    float y0_14;
    float x1_18;
    float y1_1c;
    int type_20;                  // +0x20 condition kind (0 = unused)
    int amount_24;                // +0x24
    int sub_28;                   // +0x28 sub kind / attribute / tech
    int obj_2c;                   // +0x2C object id
    int obj_30;                   // +0x30 second object id
    int f34;                      // +0x34
    int f38;                      // +0x38
};

// vtable 0x62C47C (was C_vt62C47C)
class TRIBE_Scenario {
public:
    char pad_0000[PAD(8, 16)];
    RGE_Game_World* world_08;       // +0x08
    unsigned char f_c;  // +0xC
    char pad_D[PAD(0x18E3, 6787)];
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[PAD(4, 12)];
    int limits_19f4[16][6];       // +0x19F4
    int f1b74;                    // +0x1B74
    int f1b78[5];                 // +0x1B78
    union {
        int f1b8c[0xb40];         // +0x1B8C
        VictoryCond5C1C30 conds_1b8c[16][12];   // 12 custom conditions per player
    };
    int diplomacy_488c[16][16];            // +0x488C
    int f4c8c[16];                // +0x4C8C
    int f4ccc;                    // +0x4CCC 0/1 flag (0x5C1360 / 0x5C1390)
    int f_4cd0;  // +0x4CD0 aka pad_4cd0
    int f_4cd4;  // +0x4CD4 aka f4cd4
    int f4cd8[16][20];            // +0x4CD8
    int f51d8[3];                 // +0x51D8 (0x5C1810)
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224 (0x5C13A0 / 0x5C13C0)
    int f5228;                    // +0x5228 (0x5C13D0 / 0x5C13E0)
    int f522c;                    // +0x522C (0x5C13F0 / 0x5C1400)
    int f5230[16];                // +0x5230
    int f5270[16][30];            // +0x5270
    int f59f0[16];                // +0x59F0
    int f5a30[16][30];            // +0x5A30
    int f61b0[16];                // +0x61B0
    int f61f0;                    // +0x61F0
    int f61f4;                    // +0x61F4 (sizeof 0x61F8)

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
