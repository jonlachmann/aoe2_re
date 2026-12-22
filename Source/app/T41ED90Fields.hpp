// T41ED90Fields.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
struct T41ED90Fields {
    char pad_00[0x94];
    int f94, f98, f9c, fa0;       // +0x94..+0xA0
    char name_a4[0x1a8 - 0xa4];   // +0xA4
    int f1a8, f1ac;               // +0x1A8, +0x1AC
};
#endif
