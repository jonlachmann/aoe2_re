// rge_game_world_tribe_map_shared.hpp: TU-local records the files engine-late/rge_game_world.cpp, sim/tribe_map.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct TWorldTileObj {
    PTRINT field_0;
    int id_4;                                 // +0x04
    RGE_Master_Static_Object* master_8;               // +0x08
    RGE_Player* owner_c;                   // +0x0C
};

struct TWorldTile {                           // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;                    // +0x0D
    char pad_0e[6];
    TWorldTileObj** objs_14;                  // +0x14
    char pad_18[4];
};
