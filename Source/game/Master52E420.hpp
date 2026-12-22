// Master52E420.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct Master52E420 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                // +0x2A
    char pad_2c[0x34 - 0x2c];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[0x17e - 0x3c];
    short build_17e;            // +0x17E
    char pad_180[0x204 - 0x180];
    float heal_204;             // +0x204
};
