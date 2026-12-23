// Master52DD40.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct Master52DD40 {
    char pad_00[PAD(0x10, 28)];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    PTRINT f18;                    // +0x18 graphic
    char pad_1c[PAD(0x34 - 0x1c, 36)];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[PAD(0x16c - 0x3c, 384)];
    Cost52DD40 cost_16c[3];     // +0x16C
    short build_17e;            // +0x17E
    char pad_180[PAD(0x1b8 - 0x180, 64)];
    RGE_Sound* sound_1b8;    // +0x1B8 completion sound
    char pad_1bc[PAD(0x1c0 - 0x1bc, 8)];
    char b1c0;                  // +0x1C0
    char pad_1c1;
    char b1c2;                  // +0x1C2
    char pad_1c3;
    char b1c4;                  // +0x1C4
    char pad_1c5;
    short type_1c6;             // +0x1C6 annex master
    short f1c8;                 // +0x1C8 terrain notice
    char pad_1ca[2];
    short tech_1cc;             // +0x1CC
};
