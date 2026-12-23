// TRIBE_Screen_Load_MP_Saved_Game — vtable class 0x62551C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"

// "Load Multiplayer Saved Game Screen" (panel_ez, 87 slots).
// vtable 0x62551C (was C_vt62551C)
class TRIBE_Screen_Load_MP_Saved_Game : public TEasy_Panel {
public:
    char pad_484_2[0x360];
    TPanel *panel_7e4;  // +0x7E4
    TPanel *panel_7e8;  // +0x7E8
    TPanel *panel_7ec;  // +0x7EC
    TListPanel* list_7f0;          // +0x7F0 saved game list
    TListPanel* player_list_7f4;          // +0x7F4
    void* field_7f8;              // +0x7F8
    TButtonPanel* ok_btn_7fc;           // +0x7FC load
    TButtonPanel* cancel_btn_800;           // +0x800 cancel
    TButtonPanel* delete_btn_804;           // +0x804 delete

    TRIBE_Screen_Load_MP_Saved_Game* D_4F2980(int flags);   // 0x4F2980 scalar deleting dtor (slot 0)
    void Fill_4F30F0();
    void Load_4F3190();
    int Notify_4F31E0(TPanel* who, int code, int a3, int a4);   // slot +0xC4
    void Show_4F2A70(PTRINT name);
};
