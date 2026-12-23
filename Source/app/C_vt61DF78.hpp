// RGE_Base_Game — vtable class 0x61DF78 ("basegame" application object; global
// 0x6645C4). Authoritative declaration: the TRIBE game object TRIBE_Game
// (sim/C_vt62C1E0.hpp) derives from it. All 87 vtable slots are listed in
// order (+0x000..+0x158); placeholder names stay where no view gives a
// signature. Several slots also have a non-virtual alias (SetGameMode_41BC00,
// GetStringStatic_41C900, ...) so the matched bodies and the native host build can call
// them directly. Data: base size 0x10A4 (the 0x41B760 constructor's highest
// store is +0x10A0; the derived constructor starts at +0x10A4).
#pragma once

#include "Function.hpp"
#include "ptrint.h"
#include "app/ProgInfo.hpp"

// Subobject at [this+0x1b0] used by 0x4213D0.
class TSound_Driver;           // sound manager (sim/C_cluster_520CE0.hpp)
class RGE_Game_World;                 // game world (engine-late/C_vt62D238.hpp)
class TMousePointer;                 // mouse pointer (ui/C_mouseptr.hpp)
class RGE_Game_Info;                    // player-profile list (gfx/T464FD0.hpp)

class T42FAE0 {
public:
    void SetHostOptions_42FAE0(char* buf, int size);
};

// Subobject at [this+0x1b0]: its thiscall at 0x42D210 reports whether the
// screen/menu subobject is still alive.
class T41B0 {
public:
    int IsPaused_42D210();
};

// Record returned by 0x41CB00 (defined where it is used, sim/C_vt62C1E0.cpp).
class T41CB00Saved;
// Object returned by 0x41F840 (current player); +0xA2 is its type byte.
class T41F840Player { public: char pad_00[PAD(0x70, 116)]; int field_70; char pad_74[PAD(0x9c - 0x74, 80)]; int player_id_9c; char pad_a0[0xa2 - 0xa0]; unsigned char field_a2; char pad_a3[PAD(0xa8 - 0xa3, 9)]; float* attrs_a8; char pad_ac[PAD(0x1a4 - 0xac, 272)]; PTRINT field_1a4; };

// 32-byte per-slot timing record at +0x554 + 32*slot (0x41C800 accumulates,
// 0x41C860 writes +0x14, 0x41C880/0x41C8A0/0x41C8C0 read).
struct TAppStat41C800 {
    unsigned total_00;            // +0x00 accumulated
    unsigned field_04;            // +0x04
    unsigned field_08;            // +0x08
    unsigned field_0c;            // +0x0C
    unsigned field_10;            // +0x10
    unsigned last_14;             // +0x14 last sample
    unsigned high_18;             // +0x18 high-water
    unsigned field_1c;            // +0x1C
};

// Mouse point unpacked from a WM_* lParam by 0x41F780.
struct TMousePt41F780 { int x; int y; };

class T4CD260;   // TU-local view in app/C_vt61DF78.cpp
class T4CD320;   // TU-local view in app/C_vt61DF78.cpp
class T4CD5C0;   // TU-local view in app/C_vt61DF78.cpp
class T5E28B0;   // TU-local view in app/C_vt61DF78.cpp
// engine: basegame / RGE_Base_Game (assert "basegame::setup_fonts" in slot +0xA4)
class TDrawSystem;
class TSoundMixer;               // sim/C_cluster_5200F0.hpp
class TMusic_System;             // ui/S498DC0.hpp
class TDrawArea;                 // gfx/TDrawArea.hpp
class TRegistry;                 // ui/C_cluster_4BDE90.hpp
// vtable 0x61DF78 (was C_vt61DF78)
class RGE_Base_Game {
public:
    virtual void DeletingDtor_000();
    virtual int Run_41CF70();
    virtual void WndProc_008();
    virtual void SetGameMode_00C(int v);      // +0x0C (alias SetGameMode_41BC00)
    virtual void slot_004(int a, int b);    // +0x10
    virtual void SelectPlayer_014(short id);        // +0x14 (0x5DFF50 passes a unit word)
    virtual void GetError_018();
    virtual void GetMessage_01C(int type, int id, char* buf, int len);  // +0x1C string by type/id
    virtual char* GetStringStatic_020(PTRINT id);    // +0x20 string by id (alias GetStringStatic_41C900)
    virtual char* GetString_41C920(PTRINT id, char* buf, int len);  // +0x24
    virtual char* GetMessageText_028(int a, int b, PTRINT e, PTRINT c, int d);   // +0x28 string by type/id into buffer c
    virtual void* slot_011();               // +0x2C sound player object
    virtual void* slot_012();               // +0x30 (0x5EA9D0: object, slot +0x20 refresh)
    virtual void* slot_013(PTRINT a1);         // +0x34 object factory (0x41CCC0)
    virtual void slot_014();
    virtual void slot_015();
    virtual void Notify_40(int msg, int player, PTRINT a, PTRINT b, int c);  // +0x40
    virtual void slot_017(int id, int player);  // +0x44 message for a player (0x5B7B60 in the game object)
    virtual void RebuildScreens_048();
    virtual void slot_019();
    virtual void LoadOptions_050();
    virtual void slot_021();
    virtual void Resize_421FC0(int w, int h);
    virtual int slot_023(int player, char* text);   // +0x5C chat command (0x44F032)
    virtual int SetupMusic_41E2D0();
    virtual void ShutdownMusic_064();
    virtual void slot_026();
    virtual bool slot_027();                // +0x6C (base 0x407B30, folded bool)
    virtual bool slot_028();                // +0x70 (base 0x407BE0, folded bool)
    virtual int Setup_41BC80();
    virtual int ParseCommandLine_41D070();
    virtual int RegisterWindowClass_41D5D0();
    virtual int CreateMainWindow_41D6A0();
    virtual int SetupDrawSystem_41D7F0();
    virtual int SetupPalette_41DA70();
    virtual int SetupMouse_41DAA0();
    virtual int SetupRegistry_41DC10();
    virtual int slot37_41DC80();
    virtual int slot38_41DBA0();
    virtual int SetupComm_41DE50();
    virtual int SetupSound_41E070();
    virtual int SetupFonts_41E760();
    virtual int LoadSounds_41E5D0();
    virtual int LoadShapes_41E4A0();
    virtual int SetupBlankScreen_41EA60();
    void RebuildScreens_41E000();              // 0x41E000 tear down 0x66450C / +0x1B0, rebuild via slot 39
    void Shutdown_41EB60();              // 0x41EB60
    void ResetSounds()            // +0x08..+0x18 = -1 (inlined into 0x41EB60)
    {
        int* p = &sound_08;
        p[0] = -1;
        p[1] = -1;
        p[2] = -1;
        p[3] = -1;
        p[4] = -1;
    }
    int M_41F3A0();
    int Idle_420450();
    int CheckExpiry_41F200();
    int CheckCD_41F0C0(int a1);
    virtual void slot_045();
    virtual void Shutdown_0B8();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual RGE_Game_World* slot50_NewWorld();  // +0xC8 create the game world (0x5B57F0)
    virtual int slot_051(void* msg);
    virtual int Idle_0D0();
    virtual int OnMouseMove_4205E0(int hwnd, int msg, int wParam, int lParam);
    virtual void OnMouseWheel_0D8();
    virtual void OnKeyDown_0DC();
    virtual void OnUserMessage_0E0();
    virtual void OnCommand_0E4();
    virtual void OnMciNotify_0E8();
    virtual void OnPaint_0EC();
    virtual void OnActivateApp_0F0();
    virtual void OnInitMenu_0F4();
    virtual void OnExitMenuLoop_0F8();
    virtual int OnSize_420D10(PTRINT a1, int a2, int a3, int a4);
    virtual void OnPaletteChanged_100();
    virtual void OnQueryNewPalette_104(PTRINT a1, int a2, int a3, int a4);   // +0x104
    virtual void OnClose_108();
    virtual void OnDestroy_10C();
    virtual void slot_068();
    virtual void HandleMouse_114(int x, int y, int left, int right, int ctrl, int shift);
    virtual void HandleKey_118();
    virtual int HandleUserMessage_11C(int id, int arg);  // +0x11C (0x4207F0 tests the result)
    virtual int HandleCommand_120(int a, int b);
    virtual int Vat_124();
    virtual void slot_074();
    virtual void slot_075();
    virtual int Vat_130();
    virtual int Vat_134();
    virtual void slot_078();
    virtual int slot_079();                 // +0x13C
    virtual void slot_080();
    virtual void FormatTimingStats_144();
    virtual void slot_082();
    virtual void slot_083();
    virtual void slot_084();
    virtual int SetupMapSaveArea_422340();
    virtual void slot86_4378C0();           // +0x158 (derived: 0x5BC500)

    // +0x00 vtable pointer
    unsigned char menu_mode_04;       // +0x04 current menu mode
    char pad_05[0x08 - 0x05];
    int sound_08;                 // +0x08 sound id (0x4EDC70/0x4EE210)
    int sound_0C;                 // +0x0C sound id
    int victoryMusic_10;                 // +0x10 victory music stream (-1 = not loaded; 0x4D3970)
    int defeatMusic_14;                 // +0x14 defeat music stream (-1 = not loaded)
    int sound_18;                 // +0x18 sound id
    RGE_Game_Info* playerProfile_1C;    // +0x1C player-profile list (gfx/T464FD0.hpp)
    void* scenarioInfo_20;        // +0x20 scenario information (0x4CFAC0, "<scenario dir>scenario.inf")
    ProgInfo* progInfo_24;   // +0x24 program-information record (app/ProgInfo.hpp)
    void* hwnd_28;               // +0x28 window handle (HWND)
    int window_active_2C;                 // +0x2C window active
    int appActive_30;                 // +0x30
    PTRINT palette_34;                 // +0x34, result of the 0x49FB60 build
    PTRINT instanceMutex_38;         // +0x38 single-instance mutex (0x41F3A0)
    int field_3C;                 // +0x3C
    int field_40;                 // +0x40
    int seed_44;                  // +0x44 fixed world random seed (-1 = pick one, 0x5E5450)
    int seed_48;                  // +0x48 fixed random-map seed (-1 = pick one, 0x47FC30)
    int seed_4C;                  // +0x4C world random seed in use (0x5E5450 stores it)
    int seed_50;                  // +0x50 random-map seed in use
    int spi_54;                   // +0x54 saved SystemParametersInfo 0x10 (screen saver)
    int spi_58;                   // +0x58 saved SystemParametersInfo 0x53 (low-power screen saver)
    int fullScreen_5C;                 // +0x5C full-screen flag (0x421F20/0x421F40)
    int errorCode_60;                 // +0x60 bring-up error code
    int timer_id_64;              // +0x64 window timer (0x41BC80)
    TDrawSystem* drawSystem_68;               // +0x68 map/view config (+0x2C tile divisor)
    PTRINT drawArea_6C;              // +0x6C back buffer area (TDrawArea*, 0x41D7F0)
    char field_70;                // +0x70 (0x627094 compares with 3)
    char pad_71[0x74 - 0x71];
    int customMouse_74;                 // +0x74
    short shapeCount_78;          // +0x78 entries of shapes_7C
    char pad_7a[0x7C - 0x7A];
    PTRINT* shapes_7C;             // +0x7C int table (0x41F6C0)
    TSoundMixer* soundSystem_80;         // +0x80 DirectSound owner
    TMusic_System* music_84;      // +0x84 music player
    short soundCount_88;               // +0x88 sound-table count
    char pad_8a[0x8C - 0x8A];
    PTRINT sounds_8C;              // +0x8C sound table (int* of entries)
    TSound_Driver* soundManager_90;   // +0x90 sound manager
    char field_94;                // +0x94
    char pad_95[0x98 - 0x95];
    int field_98;                 // +0x98
    int field_9C;                 // +0x9C
    int field_A0;                 // +0xA0
    char text_A4[0x1A8 - 0xA4];   // +0xA4
    int field_1A8;                // +0x1A8
    int field_1AC;                // +0x1AC
    class TCommunications_Handler* comm_1B0; // +0x1B0 the comm object (0x41DE50; also g_comm_handler_664520)
    int field_1B4;                // +0x1B4 .. +0x1C4: options 0x41DE50 hands to comm_1B0
    int field_1B8;                // +0x1B8
    int field_1BC;                // +0x1BC
    int field_1C0;                // +0x1C0
    int field_1C4;                // +0x1C4
    void* debugLog_1C8;           // +0x1C8 debug log (0x440B40; also g_debug_log_669558)
    void* log_sink_1CC;              // +0x1CC debug log sink (0x4378C0 self)
    int logToFile_1D0;            // +0x1D0 debug log goes to a file
    TRegistry* registry_1D4;         // +0x1D4 registry (ui/C_cluster_4BDE90.hpp)
    int gameMode_1D8;                // +0x1D8 game mode
    int game_state_1DC;                // +0x1DC game screen/state
    int field_1E0;                // +0x1E0
    int field_1E4;                // +0x1E4
    TMousePointer* mousePtr_1E8;        // +0x1E8 mouse pointer (cursor set)
    int field_1EC;                // +0x1EC
    int msync_1F0;                // +0x1F0 "MSYNC" command line option (0x41D070)
    int cursor_enabled_1f4;                // +0x1F4 cursor enable
    int field_1f8;                // +0x1F8
    PTRINT cursor_1fc;                // +0x1FC current cursor
    int active_200;                // +0x200 active flag
    PTRINT early_exit_204;                // +0x204 early-exit flag
    short fontCount_208;          // +0x208 entries of fonts_20C
    char pad_20a[0x20C - 0x20A];
    PTRINT fonts_20C;                // +0x20C 12-byte record table (0x41F6A0)
    char installDir_210[0x105];         // +0x210 install directory
    char languageDll_315[0x41C - 0x315]; // +0x315 "language.dll"
    RGE_Game_World* world_41C;        // +0x41C game world
    int redrawPending_420;                // +0x420 redraw-pending flag (0x422420)
    short field_424;              // +0x424
    short field_426;              // +0x426 (0x4E2A50)
    unsigned char field_428;      // +0x428 (0x4E2A50)
    char pad_429;
    short editorTerrain_42A;              // +0x42A editor terrain selection
    short editorElevation_42C;              // +0x42C editor elevation selection
    short editorBrushSize_42E;              // +0x42E editor brush size (0x5D5AB0)
    char text_430[0x100];         // +0x430
    int frameCount_530;                // +0x530 (0x41C7A0 clears +0x530..+0x550)
    int field_534;                // +0x534 counter (0x41C840)
    int field_538;                // +0x538 counter (0x41C850)
    int prev53c;                // +0x53C
    unsigned statSamples_540;           // +0x540 stats sample count (0x41C8E0)
    int prev544;                // +0x544
    int rate548;                // +0x548
    int rate54c;                // +0x54C
    int rate550;                // +0x550
    TAppStat41C800 stats_554[30]; // +0x554 per-slot timing stats (0x41C800..0x41C8C0)
    int field_914;                // +0x914 (0x4E30C0 toggle)
    int field_918;                // +0x918 (calls slot +0x14C when set)
    int field_91C;                // +0x91C (calls slot +0x150 when set)
    int field_920;                // +0x920
    // +0x924..+0x9D4: the 0xB0-byte options block (memset by 0x41B760, handed
    // to the +0x1B0 subobject by 0x4213D0).
    float field_924;              // +0x924
    unsigned char field_928;      // +0x928
    char text_929[0x80];          // +0x929 (0x421A80: 0x80 bytes, NUL at +0x9A8)
    unsigned char field_9A9;      // +0x9A9
    unsigned char field_9AA;      // +0x9AA
    unsigned char field_9AB;      // +0x9AB
    unsigned char field_9AC;      // +0x9AC
    unsigned char field_9AD;      // +0x9AD
    unsigned char field_9AE;      // +0x9AE
    unsigned char field_9AF;      // +0x9AF
    unsigned char field_9B0;      // +0x9B0
    unsigned char field_9B1;      // +0x9B1
    unsigned char field_9B2;      // +0x9B2
    unsigned char field_9B3;      // +0x9B3
    unsigned char field_9B4;      // +0x9B4
    unsigned char array_9B5[9];   // +0x9B5 per-player flag bytes (bit 0: 0x421BB0, bit 1: 0x421BD0)
    unsigned char field_9BE;      // +0x9BE
    unsigned char field_9BF;      // +0x9BF
    unsigned char array_9C0[9];   // +0x9C0 per-player bytes (0x421A00 bounds index < 9)
    unsigned char field_9C9;      // +0x9C9
    unsigned char field_9CA;      // +0x9CA
    char pad_9CB[0x9CC - 0x9CB];
    float game_speed_9CC;              // +0x9CC game speed (0x41BC80 fstp, 0x421D20 fld)
    unsigned char field_9D0;      // +0x9D0
    char pad_9D1[0x9D4 - 0x9D1];
    int field_9D4;                // +0x9D4
    int field_9D8;                // +0x9D8
    int field_9DC;                // +0x9DC
    int profileReady_9E0;                // +0x9E0 profile ready
    int array_9E4[(0xA10 - 0x9E4) / 4]; // +0x9E4 (0x422210/0x422220)
    int array_A10[0x40];          // +0xA10 (0x422240 clears, 0x422290 reads index < 9)
    char pad_B10[0xB38 - 0xB10];
    int pausedByFocus_B38;                // +0xB38 paused-by-focus flag (0x420BE0)
    int last_41F660_B3C;                // +0xB3C last 0x41F660 result (0x41F730)
    int field_B40;                // +0xB40 (0x41F730)
    int field_B44;                // +0xB44
    int helpMode_B48;                // +0xB48 help mode
    int autoSave_B4C;                // +0xB4C
    char soundNames_B50[5][0x104]; // +0xB50 sounds playing when the driver closes (0x520FB0)
    int soundPos_1064[5];         // +0x1064 their positions
    char block_1078[0x108C - 0x1078]; // +0x1078
    float user_speed_108C;             // +0x108C user speed (0x41BC80 fstp, 0x421D10 fld)
    int diff_1090;               // +0x1090
    unsigned char field_1094;     // +0x1094
    unsigned char array_1095[0x10A0 - 0x1095]; // +0x1095 per-player bytes
    TDrawArea* mapSaveArea_10A0;  // +0x10A0 diamond-map save area (0x422340 creates it)
    // sizeof == 0x10A4 (32-bit)

    // Base methods matched in sim/C_vt62C1E0.cpp / game/free_game.cpp.
    RGE_Base_Game* M_41B760(void* parent, int flag);  // base constructor body 0x41B760
    void SetCursor_41FA40(PTRINT a1);        // 0x41FA40 set cursor
    float Get924_421750();
    int Get928_421760();
    int Get9D4_421780();
    char* Ptr9A9_4217A0();
    int Get9A9_4217B0();
    int Get9AA_4217C0();
    void Set928_421A60(int v);       // byte setter; callers pass an int (0x421430, 0x5BA5C0)
    void M_421A80(char* src);     // 0x80-byte copy into +0x929, terminator +0x9A8
    void Set9D4_421AB0(int v);
    void Set9D8_421AC0(int v);
    void M_421AD0(int v);
    void M_421B10(unsigned char a, unsigned char b, unsigned char c);
    void Set9AE_421B40(int v);
    void Set9B1_421B70(unsigned char v);
    void Set9BE_421C20(int v);    // callers pass a full dword (0x464610)
    void SetC9_421CF0();
    void SetCA_421D00();
    void ClearC9_421D30();
    void ClearCA_421D40();
    void ConditionC9_421D70(unsigned char v);
    void ConditionCA_421D90(unsigned char v);
    unsigned char SumPlayers_421DB0(int* a1, int* a2, int* a3);
    void Hook_421E60();
    void Hook_421EC0();
    void M_41F980(int a);         // 0x41F980 (+0x74/+0x1F8 mouse-state toggle)
    int Get_422320();
    // Accessors over +0x924..+0x1094 matched in game/free_game.cpp.
    void Set9BF_421710(int v);
    void SetB44_421720(int v);
    int GetB44_421730();
    unsigned char Get9BF_421740();
    int Get9D8_421790();
    int Get9AD_4217F0();
    int Get9AE_421800();
    int Get9B0_421810();
    int Get9B2_421840();
    int Get9B4_421850();
    unsigned char GetIndexed9B5_4219D0(int index);
    int Get9BE_4219E0();
    void M_421AF0(int v);
    void Set9B0_421B50(unsigned char v);
    void Set9D0_421B60(int v);
    void Set9B2_421B80(unsigned char v);
    void Set9B3_421B90(int v);    // callers pass a full dword (0x464610)
    void Clear9B4_421BA0(unsigned char unused);
    void SetBit_421BB0(int index, unsigned char v);
    void Set_421C00(int index, unsigned char v);
    void Set_421C30(int index, int v);  // 0x464610 zero-extends the byte
    void Set1094_421C50(unsigned char v);
    void Set_421C60(unsigned char v);
    void Set9CC_421CD0(float v);
    float Get108C_421D10();
    float Get9CC_421D20();
    unsigned char GetC9_421D50();
    unsigned char GetCA_421D60();
    void GetBounds_422290(int index, int* out);
    void Set_422330(int v);
    int M_421860(int index);      // bit 0 of array_9B5[index]
    int Get9D0_421820();          // game/C_cluster_421820.cpp
    int Get_421880(int index);    // game/C_cluster_421880.cpp: array_9B5[index] >> 1
    PTRINT M_4218A0(int a1);
    void Set924Raw_421A70(int v); // game/C_cluster_421430.cpp
    int M_421A50();
    void M_421CB0();
    int M_421CC0();               // the profile list's 0x465070 (opens the scenario file: a CRT fd)
    void M_421F20();
    void M_421F60(int w, int h);
    void M_421F90(int v);
    int Get_421FB0();
    int M_422440();
    void M_421BD0(int index, unsigned char v);  // bit 1 of array_9B5[index]
    void M_41F5F0();              // 0x41F5F0 (app/free_app.cpp)
    bool M_422180(const char* opt); // 0x422180 is `opt` in the command line (+0x24 object's +0x518)
    // Methods matched in app/free_app.cpp.
    void* Add_41C800(int index, unsigned value);  // returns this + 32*index
    void Inc_41C840();
    void Inc_41C850();
    void M_41C860(int index, int value);
    unsigned M_41C880(int index);
    unsigned M_41C8A0(int index);
    unsigned M_41C8C0(int index);
    unsigned Get_41C8E0();
    int M_41CE50();
    char* M_41CE60();             // 0x41CE60 the current profile's name (0x464FD0)
    void M_41CE70(int v);
    char SelectProfiles_41CF10(int a1, int a2, int a3);
    void M_41CF60();
    int CreateFont_41EEE0(PTRINT a1, int a2, int a3);
    int CreateFontEx_41EFE0(PTRINT a1, char* a2, int a3, int a4, int a5, int a6);
    void* Font_41F6A0(int index);  // 12-byte record at fonts_20C + 12*index
    PTRINT Shape_41F6C0(int index);
    PTRINT Sound_41F6E0(int i);
    int Find_41F880(int value);
    int M_41F8A0();
    void M_41F8B0();
    int M_41F470();               // app/C_cluster_41F470.cpp
    void M_41F540();
    void M_41F920();              // app/C_cluster_48B300_member_1E8.cpp
    void SetCursor_41FAA0(int row);   // 0x41FAA0 the mouse pointer's cursor frame (0x48B3C0)
    // Base methods the matched bodies call that are still lifted only.
    void M_41F7F0(TMousePt41F780* pt);
    bool OnUserMessage_4207F0(int a1, int a2, int a3, int a4);  // slot +0xE0
    void Clear_41C7A0();
    void M_41F710();
    T41CB00Saved* LoadGame_41CB00(char* name, int a2);
    T41F840Player* CurrentPlayer_41F840();
    void Destroy_4A2120(void* slot);  // panel helper 0x4A2120 (delete *slot, clear it) called on the game object
    int Get9B1_421830();
    int Get9AB_4217D0();
    int Get9AC_4217E0();
    int IsZero928_421770();       // returns BOOL (callers test eax)
    int M_4221E0(char* name);     // 0x4221E0
    int Get9B3_4219F0();
    int GetIndexed9C0_421A00(int index);
    unsigned char Get1094_421A20();
    unsigned char Get9AF_421A30();
    void M_421C70(int a1);
    void M_421C90(int a1);
    void Set108C_421CE0(float v);
    void M_421F40();
    int Get_422210(PTRINT index);
    void Set_422220(int index, int v);
    void Clear_422240(int index);
    void SetBound_422260(int index, int v);
    void Mark_422420();           // 0x422420 (game/free_game.cpp)

    bool OnCommand_4208B0(int a, int b, int c, int d);
    char* GetStringStatic_41C900(PTRINT id);
    void GetMessage_41C950(int a, int b, PTRINT c, int d);
    void SetGameMode_41BC00(int v);
    void M_41BC10(int a, int b, int c, int d, int e);
    int M_41BC20();
    int HandleMouse_41BC30(int a, int b, int c, int d, int e, int f);
    int HandleKey_41BC40(int a, int b, int c, int d, int e);
    int CommNotify_41BC50(int a, int b);
    int GetError_41C8F0();
    int OnActivateApp_420BE0(int a1, int a2, int a3, int a4);
    int Hook_41F660(int a1);
    void Hook_41F730(int a1, int a2);
    void Init_41EB30();
    void Set_41F610(int a, int b);
    bool OnMciNotify_4208D0(int a, int b, int c, int d);
    int OnPaint_4208F0(PTRINT a1, int a2, int a3, int a4);
    void M_420FA0();
    bool OnInitMenu_420CD0(int a, int b, int c, int d);
    bool OnExitMenuLoop_420CF0(int a, int b, int c, int d);
    void SetText_4213B0();
    void Wrap_4213D0();
    void GetOptions_4215B0(PTRINT a1);        // 0x4215B0 read the +0x924 options back into a 0xB0 block
    char* ClearGlobal_421A40();
    void M_5E2CC0(int a, int b);
    void UnpackMouse_41F780(int keys, int lParam, TMousePt41F780* pt, int* left, int* right,
                  int* ctrl, int* shift);
    int PlaySound_4222C0(int id, int a2, int a3);
    RGE_Base_Game* D_41BC60(int flags);   // 0x41BC60 scalar deleting dtor
    void SetProfileName_41CE90(int idx, char* name);
    void GetProfileIndices_41CED0(int* a, int* b, int* c);
    int M_41ECF0();
    void ReadMusicSettings_41ED90();
    int ApplyMusicSettings_41EDE0();
    void ShutdownMusic_41EE80();
    void LoadOptions_4213F0();
    void ApplyOptions_421430(PTRINT rec);
    int OnPaletteChanged_420DB0(PTRINT a1, int a2, int a3, int a4);
    int OnQueryNewPalette_420E40(PTRINT hwnd, int a2, int a3, int a4);
    int OnClose_420F20(int a1, int a2, int a3, int a4);
    int OnDestroy_420F60(int a1, int a2, int a3, int a4);
    int OnMouseWheel_420590(int hwnd, int msg, unsigned int wParam, int lParam);
    char* GetMessageText_41C970(int kind, int id, int a3, char* buf, int len);
    void* M_41CC10(char* name, int a2);
    void Save_41CCC0(int fd);
    T4CD320* Make_41CD20(int a1);
    T4CD260* Make_41CD80(PTRINT a1);
    T4CD5C0* Make_41CDE0(int a1);
    T5E28B0* Make_41F590();
    void SelectPlayer_41F630(short p);
    void FormatTimingStats_421320();
    int OnKeyDown_4206A0(int hwnd, int msg, int wParam, int lParam);
};
