// TRIBE_Screen_Campaign_Game — vtable class 0x624AF4. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// Campaign game screen (panel_ez, 87 slots): child panels from +0x7E4,
// per-scenario button tables 0x810..0x950 (8 entries each).
// vtable 0x624AF4 (was C_vt624AF4)
class TRIBE_Screen_Campaign_Game : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    TPanel* title_7e4;            // +0x7E4
    int f_7e8;                    // +0x7E8
    char pad_7ec[0x7fc - 0x7ec];
    TPanel* panel_7fc;            // +0x7FC
    TPanel* panel_800;            // +0x800
    TPanel* panel_804;            // +0x804
    TPanel* panel_808;            // +0x808
    TPanel* panel_80c;            // +0x80C
    TPanel* panel_button_810[8];         // +0x810
    int a_830[8];                 // +0x830
    int a_850[8];                 // +0x850
    int a_870[8];                 // +0x870
    int a_890[8];                 // +0x890
    int scen_8b0[8];              // +0x8B0 scenario ids per button
    TPanel* f_8d0[8];         // +0x8D0
    int a_8f0[8];                 // +0x8F0
    int a_910[8];                 // +0x910
    int a_930[8];                 // +0x930
    int a_950[8];                 // +0x950
    TPanel* back_btn_970;            // +0x970 back button
    TPanel* main_menu_btn_974;            // +0x974 main menu button
    TPanel* x_btn_978;            // +0x978
    TPanel* panel_97c;            // +0x97C
    TPanel* panel_980;            // +0x980
    TPanel* panel_984;            // +0x984
    TPanel* panel_988;            // +0x988

    TRIBE_Screen_Campaign_Game* D_4E8860(int flags);   // 0x4E8860 scalar deleting dtor (slot 0)
    void Init_4E8880();
    void M_4E8C40();              // 0x4E8C40 read the button table
    void M_4E8EA0();              // 0x4E8EA0 build the campaign buttons
    int Notify_4E8A70(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void OpenMission_4E9110();
};
