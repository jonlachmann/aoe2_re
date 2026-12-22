// TUGPath46DEF0.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// 0x46DEF0 — move the group to (x, z): drop the target; all movable ->
// 0x46FE80; else (speed +0xB0 > 0) build a world path (0x5EACE0) through
// +0x04, the +0x330 waypoints and (x, +0x10C, z), flag it direct (bit 0 of
// +0x20 when a5, bit 1 unless within 5 of the goal), queue it on the +0xA8
// order list (0x4A6AC0) and start order 1, picking a formation stance.
struct TUGPath46DEF0 {
    char pad_00[0x18];
    float dist_18;                // +0x18
    char pad_1c[0x20 - 0x1c];
    unsigned int flags_20;        // +0x20
    int Append_4A6FF0(void* p);
    int ComputeLength_4A70C0();
};
#endif
