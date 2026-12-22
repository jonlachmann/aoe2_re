// Q488160_88.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// +0x88 and +0x98 are sub-objects cleared by inline members: their stores go
// through another base, so C2's scheduler chains them to the later `this`
// stores and the FLT_MAX / `push 0x34` loads land where the original has them.
struct Q488160_88 {
    int a, b, c, d;
    void Clear() { a = 0; b = 0; c = 0; d = 0; }
};
#endif
