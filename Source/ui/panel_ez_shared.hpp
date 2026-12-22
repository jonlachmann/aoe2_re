// panel_ez_shared.hpp: TU-local records the files ui/panel_ez.cpp, ui/pnl_txt.cpp, ui/tpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~B4A2C00();                    // 0x4A03B0
    char pad_04[0x58 - 4];
    void* first_child_58;       // +0x58 child chain head (TPanel)
};
#endif
