// TUGOrd46FE80.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// The +0x34C order record (S46A650 layout) with its inline reset.
struct TUGOrd46FE80 {
    int target_00;                // +0x34C
    int kind_04;                  // +0x350
    TUGPoint pos_08;              // +0x354
    float range_14;               // +0x360
    float radius_18;              // +0x364
    void Reset()
    {
        kind_04 = -1;
        target_00 = -1;
        pos_08.Zero();
        range_14 = 0;
        radius_18 = 0;
    }
};
#endif
