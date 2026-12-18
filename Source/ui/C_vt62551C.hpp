// C_vt62551C — vtable class 0x62551C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"

// "Load Multiplayer Saved Game Screen" (panel_ez, 87 slots).
class C_vt62551C : public C_vt622060 {
public:
    char pad_484_2[0x360];
    C_vt621F6C *f_7e4;  // +0x7E4
    C_vt621F6C *f_7e8;  // +0x7E8
    C_vt621F6C *f_7ec;  // +0x7EC
    C_pnl_lst* list_7f0;          // +0x7F0 saved game list
    C_pnl_lst* player_list_7f4;          // +0x7F4
    void* field_7f8;              // +0x7F8
    C_pnl_btn* ok_btn_7fc;           // +0x7FC load
    C_pnl_btn* cancel_btn_800;           // +0x800 cancel
    C_pnl_btn* delete_btn_804;           // +0x804 delete

    C_vt62551C* D_4F2980(int flags);   // 0x4F2980 scalar deleting dtor (slot 0)
    void Fill_4F30F0();
    void Load_4F3190();
    int Notify_4F31E0(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
    void Show_4F2A70(int name);
};
