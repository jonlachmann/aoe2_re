// TUGPoint.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// Inline point zero: its boundary sets the original's store schedule
// (0x46E1B0, 0x46E620).
struct TUGPoint {
    float x, y, z;
    void Zero() { x = 0; y = 0; z = 0; }
    void Set(const Vector3& v) { x = v.x; y = v.y; z = v.z; }
};
