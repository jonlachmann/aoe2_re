// AppView.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class TCommunications_Handler;

class AppView {
public:
    virtual void DeletingDtor_000(); virtual void v1(); virtual void WndProc_008(); virtual void SetGameMode_00C(int a1);
    virtual void v4(); virtual void SelectPlayer_014(); virtual void GetError_018(); virtual void GetMessage_01C();
    virtual void GetStringStatic_020(); virtual void v9(); virtual void GetMessageText_028(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void Load_38(); virtual void Load_3C();
    virtual void Notify_40(); virtual void v17(); virtual void RebuildScreens_048(); virtual void v19();
    virtual void LoadOptions_050(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void ShutdownMusic_064(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual int v30(); virtual int v31();
    virtual int v32(); virtual int v33(); virtual int v34(); virtual int v35();
    virtual void v36(); virtual void v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43();
    virtual int v44(); virtual void v45(); virtual void Shutdown_0B8(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void slot50_NewWorld(); virtual void v51();
    virtual void Idle_0D0(); virtual void v53(); virtual void OnMouseWheel_0D8(); virtual void OnKeyDown_0DC();
    virtual void OnUserMessage_0E0(); virtual void OnCommand_0E4(); virtual void OnMciNotify_0E8(); virtual void OnPaint_0EC();
    virtual void OnActivateApp_0F0(); virtual void OnInitMenu_0F4(); virtual void OnExitMenuLoop_0F8();
    virtual int v63(int a1, int a2, int a3, int a4);
    virtual void OnPaletteChanged_100(); virtual void OnQueryNewPalette_104(); virtual void OnClose_108(); virtual void OnDestroy_10C();
    virtual void v68(); virtual void HandleMouse_114(); virtual void HandleKey_118(); virtual void HandleUserMessage_11C();
    virtual void HandleCommand_120(); virtual void Vat_124(); virtual void v74(); virtual void v75();
    virtual void Vat_130(); virtual void Vat_134(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void FormatTimingStats_144(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual int v85(); virtual void v86();
    char pad04[0x1c - 4];
    T4647C0* playerProfile_1C;                   // +0x1C
    T4CFAC0* log_20;                   // +0x20
    CfgApp* cfg_24;                 // +0x24
    void* hwnd_28;                  // +0x28
    int window_active_2C;                        // +0x2C
    char pad30[PAD(0x54 - 0x30, 44)];
    int spi_54;                        // +0x54 SPI mouse 0x10
    int spi_58;                        // +0x58 SPI 0x53
    char pad5c[0x60 - 0x5c];
    int errorCode_60;                   // +0x60 bring-up error code
    int timer_id_64;                        // +0x64 timer id
    char pad68[PAD(0x80 - 0x68, 44)];
    T5200F0* soundSystem_80;                   // +0x80
    char pad84[PAD(0x90 - 0x84, 24)];
    TSound_Driver* soundManager_90;          // +0x90 sound manager
    char pad94[0x1b0 - 0x94];
    TCommunications_Handler* comm_1b0;            // +0x1B0
    int f1b4, f1b8, f1bc, f1c0, f1c4;
    char pad1c8[PAD(0x1d4 - 0x1c8, 28)];
    TRegistry* reg_1d4;               // +0x1D4
    char pad1d8[PAD(0x315 - 0x1d8, 341)];
    char dll_315[0x41c - 0x315];    // +0x315
    T5E4610* world_41C;                  // +0x41C
    char pad420[0x9cc - 0x420];
    float game_speed_9CC;                     // +0x9CC
    char pad9d0[0x9e0 - 0x9d0];
    int profileReady_9E0;                       // +0x9E0
    char pad9e4[0xb48 - 0x9e4];
    int helpMode_B48;                       // +0xB48
    char padb4c[0xb50 - 0xb4c];
    char preset_b50[5][0x104];      // +0xB50
    int f1064[5];                   // +0x1064
    char blk_1078[0x108c - 0x1078]; // +0x1078
    float user_speed_108C;                    // +0x108C
    int diff_1090;                      // +0x1090
    // 0x409A10 is a RGE_Action_Bird method reached on this object.
    int M_409A10();
};
