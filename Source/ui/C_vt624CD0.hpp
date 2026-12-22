// TRIBE_Dialog_Game_Mission — vtable class 0x624CD0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class TTextPanel;
// "Game Mission Dialog" (panel_ez, 87 slots): scenario buttons 0x65..0x6C.
// vtable 0x624CD0 (was C_vt624CD0)
class TRIBE_Dialog_Game_Mission : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    int scen_7e4;                 // +0x7E4 selected scenario (1-based)
    int mission_7e8[8];                 // +0x7E8 mission index per button (0x4E9C20)
    int f_808;                    // +0x808
    int f_80c;                    // +0x80C
    TPanel* panel_810;            // +0x810
    TTextPanel *text_814;  // +0x814
    char pad_818[0x8];
    TPanel* start_btn_820;            // +0x820 start button
    TPanel* cancel_btn_824;            // +0x824 cancel button
    TPanel* panel_button_828[8];         // +0x828
    TPanel* text_848[8];         // +0x848
    TPanel* quit_btn_868;            // +0x868 quit button
    char pad_86c[0x870 - 0x86c];
    TPanel* difficulty_870;            // +0x870
    char pad_874[0x878 - 0x874];
    int a_878[8];                 // +0x878 per-button tables read by 0x4E9F80
    int a_898[8];                 // +0x898
    int a_8b8[8];                 // +0x8B8
    int a_8d8[8];                 // +0x8D8
    int a_8f8[8];                 // +0x8F8
    int a_918[8];                 // +0x918
    int a_938[8];                 // +0x938
    int a_958[8];                 // +0x958

    TRIBE_Dialog_Game_Mission* D_4E95B0(int flags);   // 0x4E95B0 scalar deleting dtor (slot 0)
    int Notify_4E96A0(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void StartScenario_4E98A0();
    void Init_4E9BD0();
    void BuildButtons_4E9C20();              // 0x4E9C20 build the mission buttons
    void ReadButtonTable_4E9F80();              // 0x4E9F80 read the mission button table
};
