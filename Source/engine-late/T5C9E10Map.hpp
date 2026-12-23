// T5C9E10Map.hpp: TU-local records the files engine-late/tribe_world.cpp, engine-late/tribe_world_5CE750.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct T5C9E10Map {
    char pad_00[PAD(8, 16)];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[PAD(0x8c - 0x10, 128)];
    T5C9E10Terrain terrains_8c[32]; // +0x8C
    char pad_348c[PAD(0x8e8c - 0x348c, 23424)];
    T5C9E10Tile** rows;         // +0x8E8C
    void RemoveAt_482670(T5C9E10Tile* t, int i);
};
