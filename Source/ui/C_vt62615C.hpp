// C_vt62615C — vtable class 0x62615C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"

// The saved game / scenario picker ("scr2", 0xC384, ctor 0x504EB0): a file
// list (+0x7EC, filled by 0x5053C0 from "<dir>*.gam" or "<dir>*.scn").
class C_vt62615C : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;        // +0x7E4
    C_vt621F6C* name_edit_7e8;        // +0x7E8
    C_pnl_lst* list_7ec;          // +0x7EC file list
    C_vt621F6C* field_7f0;        // +0x7F0
    C_vt621F6C* ok_btn_7f4;        // +0x7F4
    C_vt621F6C* cancel_btn_7f8;        // +0x7F8
    C_vt621F6C* delete_btn_7fc;        // +0x7FC
    char name_800[0xa08 - 0x800]; // +0x800 chosen file name
    int is_scenario_a08;                // +0xA08 0: saved games, else scenarios
    int field_a0c;                // +0xA0C
    int field_a10;                // +0xA10
    int field_a14;                // +0xA14 (+0xA10 == 2)
    void Fill_5053C0();
    void SaveScenario_505AE0();
    int Notify_5054C0(C_vt621F6C* who, int code, int a3, int a4);   // 0x5054C0 notify (slot +0xC4)
    C_vt62615C* D_5052A0(int flags);   // 0x5052A0 scalar deleting dtor (slot 0)
};
