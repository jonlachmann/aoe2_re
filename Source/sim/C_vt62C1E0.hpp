// TRIBE_Game — vtable class 0x62C1E0, the TRIBE game/application object
// (global 0x6645C4). Authoritative declaration. Derives from the basegame
// RGE_Base_Game (app/C_vt61DF78.hpp): the 0x5B0EC0 constructor runs the base
// 0x41B760 body first and its vtable repeats the base slots it does not
// override, so the base fields (+0x00..+0x10A4) and the 0x41xxxx/0x42xxxx
// methods live in the base. The vtable overrides (0x5BB2D0 slot +0xD0,
// 0x5BB8A0 slot +0xF0, 0x5BC500 slot +0x158, ...) are declared non-virtual
// here; the matched bodies call them directly. The layout is partial: the
// +0x430/+0x149c/+0x19b8 forwarding bytes of 0x5B5C50 stay raw to avoid
// overlapping the accessor block.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61DF78.hpp"

// Subobject at [this+0x149c] used by 0x5B5C50.
class TRIBE_Screen_Game;                 // ui/C_scr_game.hpp
class T4DF8F0 {
public:
    char pad_0000[0x1064];
    int field_1064;               // +0x1064 (0x5B4240)
    int field_1068;               // +0x1068 (0x5B4290)

    void SetChatText_4DF8F0(char* a, char* b);
    void SetMode_4DF1A0(int old_state, int new_state);  // 0x5B2CC0 state change
};

// One row of the per-object-class cursor / help table (0x2C bytes): the class id, then a
// (cursor, help string) pair per diplomacy stance of the object's owner (0x5A2800 picks the
// pair by stance 1, 0, 2, 3, 4 at +0x04, +0x0C, +0x14, +0x1C, +0x24). 0x5BC500 points the
// game object at one of two static table pairs (by the mouse mode ProgInfo +0x8E0).
struct TCursorHelpEntry {
    int id_00;
    int s04, s08, s0C, s10, s14, s18, s1C, s20, s24, s28;
};

// engine: TRIBE_Game (game/application object g_game_6645c4)
class SGNameTbl;
// vtable 0x62C1E0 (was C_vt62C1E0)
class TRIBE_Game : public RGE_Base_Game {
public:
    // +0x000..+0x10A4: RGE_Base_Game (basegame) subobject.
    SGNameTbl* hotkeys_10A4;             // +0x10A4 replaceable 0x539A60 object (0x5B1CD0)
    char records_10A8[9][31];     // +0x10A8 per player (0x5BB060)
    char pad_11BF[0x11C0 - 0x11BF];
    TCursorHelpEntry* cursorHelpAlt_11C0;   // +0x11C0 table used for the alternative mode (0x5A2800)
    int cursorHelpAltCount_11C4;            // +0x11C4
    TCursorHelpEntry* cursorHelp_11C8;      // +0x11C8
    int cursorHelpCount_11CC;               // +0x11CC
    int field_11D0;               // +0x11D0
    int field_11D4;               // +0x11D4
    int field_11D8;               // +0x11D8
    int field_11DC;               // +0x11DC
    int field_11E0;               // +0x11E0
    int field_11E4;               // +0x11E4
    int field_11E8;               // +0x11E8
    unsigned char array_11EC[0xC]; // +0x11EC
    int array_11F8[9];            // +0x11F8 per player (0x5BAFC0)
    unsigned char array_121C[9];  // +0x121C per player
    unsigned char array_1225[9];  // +0x1225 per player
    unsigned char f_122e;  // +0x122E
    unsigned char f_122f;  // +0x122F
    unsigned char f_1230;  // +0x1230
    unsigned char f_1231;  // +0x1231
    char pad_1232[0x2];
    int f_1234;  // +0x1234
    int f_1238;  // +0x1238
    unsigned char f_123c;  // +0x123C
    unsigned char f_123d;  // +0x123D
    unsigned char f_123e;  // +0x123E
    unsigned char f_123f;  // +0x123F
    char name_1240[0x14];         // +0x1240 (0x5BAEE0)
    unsigned char f_1254;  // +0x1254
    char pad_1255[0x103];
    unsigned char f_1358;  // +0x1358
    char pad_1359[0xFF];
    int f_1458;  // +0x1458
    unsigned char f_145c;  // +0x145C
    unsigned char f_145d;  // +0x145D
    char pad_145E[0x2];
    void* videoWnd_1460;             // +0x1460 MCI video window
    int movieId_1464;             // +0x1464 multimedia screen id (0x5B4590), -1 = none
    void* videoProc_1468;             // +0x1468 video window's previous WndProc (0x5BC480)
    int field_146c;               // +0x146C
    int pollStamp_1470;               // +0x1470 SendMessage poll stamp
    int videoPlaying_1474;               // +0x1474 video playing (0x5BC7C0)
    int videoDouble_1478;               // +0x1478 video double-size flag (0x5BC550)
    int modeSwitched_147c;               // +0x147C display mode switched for the video
    int field_1480;               // +0x1480 (0x5BB840)
    int savedWidth_1484;               // +0x1484 saved display width
    int savedHeight_1488;               // +0x1488 saved display height
    void* savedPalette_148c;             // +0x148C saved palette
    char pad_1490[4];             // +0x1490
    int field_1494;               // +0x1494 (0x5B9DF0 clears it)
    int debugInfo_1498;               // +0x1498 debug info display (0x5A7950)
    TRIBE_Screen_Game* screen_game_149c;       // +0x149C the game screen (while one is up)
    unsigned char f_14a0;  // +0x14A0
    char pad_14A1[0x103];
    unsigned char f_15a4;  // +0x15A4
    char pad_15A5[0x103];
    unsigned char f_16a8;  // +0x16A8
    char pad_16A9[0x103];
    int f_17ac;  // +0x17AC
    char name_17B0[0x104];        // +0x17B0 (0x5B2EA0)
    char name_18B4[0x104];        // +0x18B4 (0x5B2EE0)
    unsigned char f_19b8;  // +0x19B8
    char pad_19B9[0x1AB8 - 0x19B9];
    int array_1AB8[9];            // +0x1AB8 per player
    unsigned char field_1ADC;     // +0x1ADC
    char pad_1ADD[0x1AE0 - 0x1ADD];
    int field_1AE0;               // +0x1AE0
    unsigned char f_1ae4;  // +0x1AE4
    char keysUsed_1AE5[18][20];   // +0x1AE5 (0x5BC460 clears it)
    char pad_1C4D[0x1C54 - 0x1C4D];
    int field_1C54;               // +0x1C54
    int field_1C58;               // +0x1C58
    int lobbyTick_1C5C;               // +0x1C5C lobby tick stamp
    char pad_1C60_2[0x8];
    char keyHeld_1C68[7];         // +0x1C68
    char pad_1C6F[0x1C70 - 0x1C6F];
    int keyTime_1C70[7];          // +0x1C70
    int field_1C8C;               // +0x1C8C
    int field_1C90;               // +0x1C90

    void M_5BAD80(int a1);
    void ApplyOptions_5BA5C0();              // 0x5BA5C0 apply the host's packed options (0x5BA220 format)
    void Hook_5B4B10(int a1);
    int OnActivateApp_5BB8A0(int a1, int a2, int a3, int a4);
    void M_5BCA10(int a1, int a2);
    // Derived constructor 0x5B0EC0 is the real C++ constructor
    // CvApp_5B0EC0::CvApp_5B0EC0 in C_vt62C1E0.cpp; this inline entry keeps
    // WinMain's thiscall-member call site (free_boot.cpp) and constructs in place.
    TRIBE_Game* NewApp(void* parent, int flag);
    TRIBE_Game* M_5B0EC0(void* parent, int flag) { return NewApp(parent, flag); }
    int SetupGame_5B17D0();              // game-session bring-up 0x5B17D0
    int CmdLine_5B1D40();              // 0x5B1D40 slot30 override (command-line extras)
    void TimingStats_5B5AB0();             // 0x5B5AB0 timing-stats strings into +0x19B8/+0x430
    int Idle_5BB2D0();              // 0x5BB2D0 idle tick (vtable slot +0xD0)
    void M_5BAEE0(char* src);     // inline strcpy into +0x1240
    void SetName_5B2EA0(char* s); // +0x17B0 (empty on null)
    void SetName_5B2EE0(char* s); // +0x18B4 (empty on null)
    int CreateWorld_5B57F0();               // create + load the game world (+0x41C)
    int Save_5B5860(char* name, int a2); // 0x5B5860 save the game as <name>
    int Save_5B59C0(char* name);  // 0x5B59C0 save the game (world slot +0xFC)
    void Wrap_5B5C50();
    int Get_5BAD50();
    char Check_5BD3E0();
    void SetInt_5BAD60(int v);
    int Get_5BAD70();
    int Get_5BAEA0();
    char* Get_5BAEB0();
    void SetInt_5BAF20(int v);
    void SetInt_5BAF40(int v);
    void M_5BAEC0(int a1);
    void Set_5BAF70(int a, int b);
    void SetByte_5BAFA0(int index, int v);
    void SetInt_5BAFD0(int index, int v);
    int Set_5BB000(int a2, int a3);
    void SetByte2_5BB040(int index, int v);
    void SetByte_5BB170(int v);
    void SetByte_5BB180(int v);
    void SetByte_5BB190(int v);
    void SetByte_5BB1A0(int v);
    void SetInt_5BB1B0(int v);
    void SetInt_5BB1C0(int v);
    void SetByte_5BB1D0(int v);
    void SetByte_5BB1E0(unsigned char v);
    void SetByte_5BB1F0(unsigned char v);
    void SetByte_5BB200(unsigned char v);
    void SetByte_5BB210(unsigned char v);
    void SetInt_5BB220(int v);
    unsigned char* Clear_5BB230();
    void Set_5BC4D0(TCursorHelpEntry* a, int b, TCursorHelpEntry* c, int d);
    void SetRecord_5BB080(int a1, char* a2);
    void M_5BC500();
    int LoadSounds_5B1EB0();     // 0x5B1EB0 vtable slot +0xA8 (overrides 0x41E5D0)
    void UnregisterPanels_5B1560(int a1);       // 0x5B1560 unregister the dialog/screen panels
    int StartMovie_5B4590(int id, char* name); // 0x5B4590 start a multimedia screen / AVI
    int OpenEditor_5B50D0(int a1);        // 0x5B50D0 open the scenario-editor screen
    int LaunchGame_5B88C0(int a1);        // 0x5B88C0 game start (launch record)
    int LoadGame_5B7D90(char* name);    // 0x5B7D90 load the saved game <name> (0x4F4420)
    // 0x62C1E0 methods the matched bodies call that are still lifted only.
    int StartScenario_5B81B0(char* name);     // 0x5B81B0 start scenario <name> (fallbacks)
    int M_5B8260(char* name, int a2);
    int M_5BA080(char* name, int a2);
    int M_5B84F0(char* name, int a2);
    int TestLoadWorld_5B5740();              // 0x5B5740 test-load the game world (1 = ok)
    void M_5B9DF0();
    void QuitGame_5B8800();
    int Get_5B4540();
    unsigned char Get_5B4560();
    unsigned char Get_5B4580();
    unsigned char Get_5BCA00();
    int StartVideo_5BC550();
    int M_5B9430();              // returns 1 on success (0x5B7BC0 returns it)
    void M_5B4520();             // 0x5B4520 g_panel_system_66ea48.M_49F7C0(1)
    char* Name_5BCAD0(int id, int a, int b, int c); // hotkey name text
    void SetByte_5BC9F0(int v);        // 0x5BC9F0
    void PackOptions_5BA220();             // 0x5BA220 slot +0x4C: pack options+settings to +0x1B0
    void LobbyLaunch_5BB930(char restore);   // 0x5BB930 lobby launch (COMM_LOBBY_GAME / _RESTORE_GAME)
    int CommNotify_5BBD40(int id, int arg); // 0x5BBD40 slot +0x11C: comm notification ids
    int M_5BC350(int a1);
    char* Title_5BC350();         // 0x5BC350 (takes no argument)
    char* Title_5B5C70(PTRINT i);    // 0x5B5C70
    char* Name_5B5CB0(PTRINT i);     // 0x5B5CB0
    void Notify_5B5D00(int msg, int player, PTRINT a3, PTRINT a4, int a5); // 0x5B5D00 slot +0x40
    void GameOver_5B5360();
    void Restart_5B55A0();              // 0x5B55A0
    void EndVideo_5BC7C0();
    int GetId_5BAF90(int index);
    int Get_5BAFF0(int index);
    int Get_5BAFC0(int index);    // array_11F8[index]
    int StartGame_5B7BC0(int a1);        // 0x5B7BC0 start a game (0 on failure)
    int Get_5BB030(int index);
    char* M_5BB060(int index);
    int M_5BC3A0(int civ);
    int Cheat_5B9740(int player, char* text); // 0x5B9740 chat cheat codes
    void M_5BAB10(PTRINT a1);
    void ReadSettings_5BAC30(PTRINT a1);       // 0x5BAC30 (read-back counterpart of 0x5BAB10)
    RGE_Game_World* NewWorld_5B2C60(); // 0x5B2C60 slot +0xC8 override (new 0x2A8 world)
    void Set_5B2CC0(int a, int b); // 0x5B2CC0 slot +0x10 override
    char* Text_5B2F20(int kind, int id, int a3, char* buf, int len); // slot +0x28 override
    int Get_5B4240();            // 0x5B4240 slot +0x2C override
    int Get_5B4290();            // 0x5B4290 slot +0x30 override
    void M_5B4420(char* text, char* name, int a3, int a4);
    int QuickSave_5B9240();
    void M_5B44D0(int id, char* name, int a3, int a4); // string id -> 0x5B4420
    int Get_5BB0D0();
    int Get_5BB0E0();
    int Get_5BB130();
    // Accessors matched in sim/free_sim.cpp.
    void Clear_5BC460();          // zeroes 0x5A dwords from +0x1AE5
    void M_5B1CD0();              // replace the +0x10A4 object
    char* Get_5B42E0();
    int Get_5BAF10();
    int Get_5BAF30();
    int Get_5BAF50();
    int Get_5BAF60();
    int Get_5BB0F0();             // byte +0x1230 (body on free_sim.cpp S5BB0F0)
    int Get_5BB100();             // byte +0x1231 (body on free_sim.cpp S5BB100)
    int Get_5BB110();
    int Get_5BB120();
    unsigned char Get_5BB140();
    unsigned char Get_5BB150();
    unsigned char Get_5BB160();
    PTRINT Get_5BC9B0();
    // Batch 30 (h2): slot overrides 0x5B42F0.. and their callees.
    void* New_5B42F0(int a1);     // slot +0x38: new 0x1C object (0x5C09E0)
    void* New_5B4350(PTRINT a1);     // slot +0x34: new 0x1C object (0x5C0950)
    void* New_5B43B0(int a1);     // slot +0x3C: new 0x61F8 object (0x5C0BB0)
    void M_5B7B60(int a1, int player); // slot +0x44
    int OnQueryNewPalette_420E40(PTRINT a1, int a2, int a3, int a4); // base slot +0x104 body
    int Repaint_5BB840(PTRINT a1, int a2, int a3, int a4); // slot +0x104
    int HandleKey_5BC2E0(int key, int a2, int a3, int a4, int a5); // slot +0x118
    int M_5BC320();               // slot +0x13C
    long VideoWndProc_5BC480(void* hwnd, unsigned msg, unsigned wp, long lp); // video WndProc
    void LeaveSession_5BC8A0();
    int M_5BC9C0(int a1);         // slot +0x68
    void SetInt_5B4530(int v);    // +0x1458 (sim/C_cluster_5B4530.cpp)
    void SetByte_5B4550(unsigned char v); // +0x145C
    void SetByte_5B4570(unsigned char v); // +0x145D
    char Set_5BCA60(int a1, unsigned char a2, unsigned char a3);
    void Get_5BCAA0(int* a1, unsigned char* a2, unsigned char* a3);
    void SelectPlayer_41F630(short player);  // base: set the current player
    void SetViewPlayer_5B2D00(short player);  // slot +0x14: switch the viewed player
    TRIBE_Game* D_5B1170(int flags);   // 0x5B1170 scalar deleting dtor
    TRIBE_Game* Other_5BD400();
};

// The game/application object (0x6645C4).
extern TRIBE_Game* g_game_6645c4;

// The two cursor / help table pairs 0x5BC500 chooses from, with their row counts.
extern TCursorHelpEntry g_cursor_help_table_c_65B488[];
extern int g_cursor_help_count_c_65C928;
extern TCursorHelpEntry g_cursor_help_table_d_65BED8[];
extern int g_cursor_help_count_d_65C92C;
extern TCursorHelpEntry g_cursor_help_table_a_659FE0[];
extern int g_cursor_help_count_a_65B480;
extern TCursorHelpEntry g_cursor_help_table_b_65AA30[];
extern int g_cursor_help_count_b_65B484;
