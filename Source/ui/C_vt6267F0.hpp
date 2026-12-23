// TRIBE_Screen_Select_Scenario — the "Select Scenario Screen" (vtable 0x6267F0, 87 slots,
// panel_ez-derived; deleting dtor 0x51C770, dtor 0x51C810). A scenario list
// (+0x800, filled from "<dir>*.scn" by 0x51CD10), OK / cancel / help buttons
// (+0x838/+0x83C/+0x840) and a drop-down (+0x84C). When it was opened from
// the "MP Setup Screen" (+0x834) the choice is reported back there.
#pragma once
#include "ptrint.h"
#include "ui/C_vt622060.hpp"
#include "ui/C_vt6258F8.hpp"       // TDropDownPanel drop-down list
#include "ui/C_pnl_lst.hpp"

// vtable 0x6267F0 (was C_vt6267F0)
class TRIBE_Screen_Select_Scenario : public TEasy_Panel {
public:
#include "ui/select_scenario_fields.inc"

    void Reset_51C790();
    int Tick_51C990();                                   // slot +0x4C
    int Msg_51CA30(unsigned a4, int a5);                 // slot +0x64
    int Notify_51CA70(TPanel* who, int code, int a3, int a4); // slot +0xC4
    void Fill_51CD10();
    void ReadSelection_51CE40();
    void Select_51CE60();
    void Apply_51CEC0();
    void Tabs_51CF50();
    void Focus_51CFC0(int on);                           // slot +0xD0
    int M_4364F0(UPTRINT a4, PTRINT a5);   // COMDAT-folded base handler (0x4364F0)
    void Focus_4B9BB0(int on);               // base slot +0xD0 (0x4B9BB0)
    TRIBE_Screen_Select_Scenario* D_51C770(int flags);   // 0x51C770 scalar deleting dtor
};
