// TLobbyHandler — class; layout promoted from the TU-local view TLobbyHandler
// (game/C_lobby_433550.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class IDPUnknown;            // game/dplay.hpp
class IDirectPlayLobby3A;    // game/dplay.hpp
struct DPLCONNECTION;        // game/dplay.hpp
class TDPlayErrorReporter;   // game/C_cluster_424BC0.hpp

struct G433550 {
    int d0, d1, d2, d3;
};
// was C_lobby_433550
class TLobbyHandler {
public:
    PTRINT hwnd_0;                // +0x00
    IDPUnknown* unknown_4;        // +0x04 the object DirectPlayLobbyCreate gave
    IDirectPlayLobby3A* lobby_8;  // +0x08
    PTRINT log_c;                 // +0x0C log handle
    IDPUnknown* dplay_10;         // +0x10 the DirectPlay object Connect gave
    DPLCONNECTION* connSettings_14; // +0x14 connection settings
    unsigned char lobbyLaunched_18;       // +0x18 launched from a lobby
    char pad_19[3];
    TDPlayErrorReporter* errors_1c; // +0x1C error reporter
    // +0x20..+0x178: Zone AgePresetData (0x158 bytes, copied by 0x433ED0).
    unsigned char civ_avail_20[15]; // +0x20 m_bCivAvail
    unsigned char lock_civ_2f;    // +0x2F m_bLockCivAvail
    unsigned char gameType_30;       // +0x30 m_bGameType (4/5 = restore)
    unsigned char lock_type_31;   // +0x31 m_bLockGameType
    char game_file_32[0x136 - 0x32]; // +0x32 m_sGameFilename
    unsigned char map_avail_136[16]; // +0x136 m_bMapTypeAvail
    unsigned char lock_map_146;   // +0x146 m_bLockMapTypeAvail
    unsigned char map_size_147;   // +0x147 m_bMapSize
    unsigned char lock_size_148;  // +0x148 m_bLockMapSize
    unsigned char difficulty_149; // +0x149 m_bDifficulty
    unsigned char lock_diff_14a;  // +0x14A m_bLockDifficulty
    unsigned char resources_14b;  // +0x14B m_bResources
    unsigned char lock_res_14c;   // +0x14C m_bLockResources
    char pad_14d[0x150 - 0x14d];
    int population_150;           // +0x150 m_dPopulation
    unsigned char lock_pop_154;   // +0x154 m_bLockPopulation
    unsigned char speed_155;      // +0x155 m_bGamespeed
    unsigned char lock_speed_156; // +0x156 m_bLockGamespeed
    char pad_157[0x175 - 0x157];
    unsigned char bonuses_175;    // +0x175 m_bTeamBonuses
    unsigned char lock_bonus_176; // +0x176 m_bLockTeamBonuses
    char pad_177[0x178 - 0x177];
    int field_178;                // +0x178
    int field_17c;                // +0x17C
    int launched_180;                // +0x180 launched
    int presetsRetrieved_184;                // +0x184 presets retrieved
    int playerIdSet_188;                // +0x188 player id set
    int field_18c;                // +0x18C

    int Status_4337C0();
    unsigned char Connect_433890(void* dp_out); // 0x433890 lobby-launch check / connect
    unsigned char IsHost_433E50();
    char Get_433E70(char** a2, char** a3);
    int Presets_434530(void* out)  /* 0x158 bytes */;
    char GetSettings_433EA0(void* out);
    int Receive_433ED0();
    void SatisfyLaunchCriteria_434460(int what);
    int RequestPresets_434570();
    int Send_434640(void* data, unsigned int len, G433550 guid);
    void Release_433780();
    void Destroy_433750();
};
