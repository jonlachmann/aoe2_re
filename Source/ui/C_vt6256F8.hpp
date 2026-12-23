// TRIBE_Screen_MP_Setup_Load — vtable class 0x6256F8 (skeleton: Source/skeleton/ui/
// C_vt6256F8_6256F8.h holds all slots and lifted methods).
// Byte-verified: 0x4F6850 (idle tick: player latency labels + countdown),
// 0x4FA920 (constant getter). Only the virtual slots 0x4F6850 calls are named.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "game/C_cluster_438F10.hpp"
#include "ui/C_vt6258F8.hpp"

class TButtonPanel;
class T6256Label;

class C_cluster_4B2730;
// vtable 0x6256F8 (was C_vt6256F8)
class TRIBE_Screen_MP_Setup_Load : public TRIBE_Screen_MP_Setup {
public:
    class TPicturePanel* pics_dbc[8];   // +0xDBC hourglass pictures (0x4F3460)
    R439840Hdr hdr_ddc;                 // +0xDDC saved game header (0x4F3560)

    int M_4A1160();
    void ResetFields_4F5AB0();
    void StopCountdown_4F6B70(int a);
    void Countdown_4F6BE0(int a);
    void ShowCountdown_4F9520(int a);
    int Idle_4F6850();
    int M_4FA920(int a, int b);
    void SyncColor_4FA930(int index, int flag);
    void SyncTeam_4FA9E0(int index, int flag);
    void SyncCiv_4FAA80(int index, int flag);
    TRIBE_Screen_MP_Setup_Load* D_4F3440(int flags);   // 0x4F3440 scalar deleting dtor
    void Load_4F3560(char* game);
    void UpdateControls_4F4300(int a1);              // slot +0x170 override
    int UserCommand_4F4420(unsigned msg, int arg); // slot +0x64 override
    int LaunchCheck_4F4500(int a1);
    int Launch_4F47C0();                     // slot +0x16C override (launch)
    void ShowSavedSettings_4F3830();
    void RefreshPlayers_4F3B70();                    // slot +0x15C override (fillPlayers)
    PTRINT PlayCivMusic_4F6610();                     // play the selected civ's music
    // This class derives from the 0x6258F8 setup screen; its typed controls.
    TRIBE_Screen_MP_Setup* Base() { return (TRIBE_Screen_MP_Setup*)this; }
    void MessageBoxId_4A5CE0(int text, PTRINT a2, int a3, int a4, int a5);   // panel_ez message box by string id
};
