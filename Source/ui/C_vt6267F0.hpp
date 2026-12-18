// C_vt6267F0 — the "Select Scenario Screen" (vtable 0x6267F0, 87 slots,
// panel_ez-derived; deleting dtor 0x51C770, dtor 0x51C810). A scenario list
// (+0x800, filled from "<dir>*.scn" by 0x51CD10), OK / cancel / help buttons
// (+0x838/+0x83C/+0x840) and a drop-down (+0x84C). When it was opened from
// the "MP Setup Screen" (+0x834) the choice is reported back there.
#pragma once
#include "ui/C_vt622060.hpp"
#include "ui/C_vt6258F8.hpp"       // C_vt622744 drop-down list
#include "ui/C_pnl_lst.hpp"

class C_vt6267F0 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;        // +0x7E4
    C_vt621F6C* select_label_7e8;        // +0x7E8
    C_vt621F6C* field_7ec;        // +0x7EC
    int f_7f0;  // +0x7F0 aka field_7f0
    int f_7f4;  // +0x7F4 aka field_7f4
    int f_7f8;  // +0x7F8 aka field_7f8
    int f_7fc;  // +0x7FC aka field_7fc
    C_pnl_lst* scenario_list_800;         // +0x800 scenario list
    C_vt621F6C* scrollbar_804;        // +0x804
    int name_count_808;                // +0x808 count of +0x80C
    void** names_80c;             // +0x80C allocated strings
    void* field_810;              // +0x810
    int list_filled_814;                // +0x814 list filled
    C_vt621F6C* field_818;        // +0x818
    char pad_81c[0x82c - 0x81c];
    C_vt621F6C* field_82c;        // +0x82C
    C_vt621F6C* field_830;        // +0x830
    C_vt621F6C* mp_setup_834;        // +0x834 "MP Setup Screen" (when opened from it)
    C_vt621F6C* ok_btn_838;        // +0x838 OK button
    C_vt621F6C* cancel_btn_83c;        // +0x83C cancel button
    C_vt621F6C* help_btn_840;        // +0x840 help button
    int selected_844;                // +0x844 selected line
    C_vt621F6C* difficulty_label_848;        // +0x848
    C_vt622744* difficulty_drop_84c;        // +0x84C drop-down
    int relookup_850;                // +0x850 look up +0x834 again on the next tick

    void Reset_51C790();
    int Tick_51C990();                                   // slot +0x4C
    int Msg_51CA30(unsigned a4, int a5);                 // slot +0x64
    int Notify_51CA70(C_vt621F6C* who, int code, int a3, int a4); // slot +0xC4
    void Fill_51CD10();
    void ReadSelection_51CE40();
    void Select_51CE60();
    void Apply_51CEC0();
    void Tabs_51CF50();
    void Focus_51CFC0(int on);                           // slot +0xD0
    int M_4364F0(unsigned a4, int a5);   // COMDAT-folded base handler (0x4364F0)
    void Focus_4B9BB0(int on);               // base slot +0xD0 (0x4B9BB0)
    C_vt6267F0* D_51C770(int flags);   // 0x51C770 scalar deleting dtor
};
