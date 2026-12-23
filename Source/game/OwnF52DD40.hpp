// OwnF52DD40.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct OwnF52DD40 {
    char pad_00[0x74];
    Type52DD40** types_74;      // +0x74
    Count52DD40* count_78;      // +0x78
    char pad_7c[PAD(0x8c - 0x7c, 32)];
    World52DD40* world_8c;      // +0x8C
    Cells52D2E0* cells_90;      // +0x90
    char pad_94[PAD(0x9c - 0x94, 16)];
    int id_9c;                  // +0x9C
    char pad_a0[0xa8 - 0xa0];
    Res52DD40* res_a8;          // +0xA8
    char pad_ac[PAD(0x102c - 0xac, 4160)];
    T59C600Tech* tech_102c;      // +0x102C
    char pad_1030[PAD(0x1674 - 0x1030, 1616)];
    Site52DD40* site_1674;      // +0x1674
};
