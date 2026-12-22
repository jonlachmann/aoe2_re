// R488160_98.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
struct R488160_98 {
    float radius_98, period_9c;   // +0x98/+0x9C
    int f_a0;                     // +0xA0
    float f_a4;                   // +0xA4
    S4A6930* list_a8;             // +0xA8 order list
    int flags_ac;                 // +0xAC
    void Reset()
    {
        radius_98 = 3.402823466e+38F;
        period_9c = 3.402823466e+38F;
        f_a0 = 0;
        f_a4 = 3.402823466e+38F;
        list_a8 = 0;
        flags_ac = 0;
    }
};
#endif
