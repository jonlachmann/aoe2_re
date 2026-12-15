// C_tpnl_per — recovered period-panel class (skeleton: Source/skeleton/sim/
// C_tpnl_per_<vtable>.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall target at 0x4A03B0. The target is a placeholder until its class TU
// carries the body.
#pragma once

#include "Function.hpp"
#include "ui/T4A03B0.hpp"
#include "ui/C_vt621F6C.hpp"

// Progress-bar panel: a C_vt621F6C panel with the percentage at +0xF8 and
// the full bar width at +0xFC (0x5AC0F0 stores it).
// engine: tpnl_per ("tpnl_per::draw" in 0x5AC230)
class C_tpnl_per : public C_vt621F6C {
public:
    int pct_f8;                  // +0xF8 percentage 0..100
    int full_width_fc;                  // +0xFC full width
    void Dtor_5AC1B0();
    C_tpnl_per* D_5AC190(int flags);   // 0x5AC190 scalar deleting dtor
    void SetPct_5AC1C0(int pct);
    void Draw_5AC230();
};
