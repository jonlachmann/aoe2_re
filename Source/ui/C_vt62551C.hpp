// C_vt62551C — vtable class 0x62551C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"

// "Load Multiplayer Saved Game Screen" (panel_ez, 87 slots).
class C_vt62551C : public C_vt622060 {
public:
    char pad_484[0x7f0 - 0x484];
    C_pnl_lst* list_7f0;          // +0x7F0 saved game list

    C_vt62551C* D_4F2980(int flags);   // 0x4F2980 scalar deleting dtor (slot 0)
    void Load_4F3190();
};
