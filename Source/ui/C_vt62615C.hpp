// TRIBE_Screen_Save_Game — vtable class 0x62615C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"

// The saved game / scenario picker ("scr2", 0xC384, ctor 0x504EB0): a file
// list (+0x7EC, filled by 0x5053C0 from "<dir>*.gam" or "<dir>*.scn").
// vtable 0x62615C (was C_vt62615C)
class TRIBE_Screen_Save_Game : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    TPanel* title_7e4;        // +0x7E4
    TPanel* name_edit_7e8;        // +0x7E8
    TListPanel* list_7ec;          // +0x7EC file list
    TPanel* field_7f0;        // +0x7F0
    TPanel* ok_btn_7f4;        // +0x7F4
    TPanel* cancel_btn_7f8;        // +0x7F8
    TPanel* delete_btn_7fc;        // +0x7FC
    char name_800[0xa08 - 0x800]; // +0x800 chosen file name
    int is_scenario_a08;                // +0xA08 0: saved games, else scenarios
    int field_a0c;                // +0xA0C
    int field_a10;                // +0xA10
    int field_a14;                // +0xA14 (+0xA10 == 2)
    void Fill_5053C0();
    void SaveScenario_505AE0();
    int Notify_5054C0(TPanel* who, int code, int a3, int a4);   // 0x5054C0 notify (slot +0xC4)
    TRIBE_Screen_Save_Game* D_5052A0(int flags);   // 0x5052A0 scalar deleting dtor (slot 0)
};
