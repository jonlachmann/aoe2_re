// C_tpnl_obj_5A77A0.hpp: TU-local records the files sim/tpnl_obj.cpp, sim/tribe_panel_unit_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x5A77A0 — destructor: free the four panel shapes, then the panel-base
// dtor (0x4A03B0).
class C_tpnl_obj_5A77A0 : public C_tpnl_obj_Base {
public:
    ~C_tpnl_obj_5A77A0();
    virtual void Delete_00();
#include "sim/tribe_panel_object_fields.inc"
};
