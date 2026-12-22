// Master530460.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class Master530460 {
public:
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0xf8 - 5];
    Handler530460* f8;            // +0xF8
};
