// S421BD0 — shared declaration (identical copies were in game/free_game.cpp, sim/C_vt62C1E0.cpp)
#pragma once

// sub_421BD0 (VA 0x421BD0) - member: sets bit 1 of the byte field at
// 0x9b5 + index to arg<<1, preserving bit 0.
class S421BD0 {
public:
    void M_421BD0(int index, unsigned char v);
};
