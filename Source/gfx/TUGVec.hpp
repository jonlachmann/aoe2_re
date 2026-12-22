// TUGVec.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct TUGVec {
    float x, y, z;
    TUGVec() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void Zero() { x = 0; y = 0; z = 0; }
};
