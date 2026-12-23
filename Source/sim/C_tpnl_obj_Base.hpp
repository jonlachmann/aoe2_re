// C_tpnl_obj_Base.hpp: TU-local records the files sim/tpnl_obj.cpp, sim/tribe_panel_unit_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class C_tpnl_obj_Base {
public:
    C_tpnl_obj_Base();            // 0x4A0270
    ~C_tpnl_obj_Base();
    virtual void Delete_00();
    int M_4A0460(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7);
    char pad_04[0xdc - 4];
    int error_dc;                 // +0xDC setup failed
    char pad_e0[0xf8 - 0xe0];
};
#endif
