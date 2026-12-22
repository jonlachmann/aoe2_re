// Master627428.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class Master627428 {
public:
    char pad_00[4];
    unsigned char kind_4;      // +4
    char pad_05[0x10 - 5];
    short f10;                 // +10
    char pad_12[0x16 - 0x12];
    short class_16;            // +16
    char pad_18[0x2a - 0x18];
    short hp_2a;               // +2A
    int f2c;                   // +0x2C
    unsigned char b_30;        // +0x30
    char pad_31[0x34 - 0x31];
    float f34;                 // +0x34 radius
    float f38;                 // +0x38 radius
    char pad_3c[0x44 - 0x3c];
    float f44;                 // +0x44
    char pad_48[0x64 - 0x48];
    float rx_64;               // +64
    float ry_68;               // +68
    char pad_6c;
    char f6d;                  // +0x6D
    char pad_6e[0xf8 - 0x6e];
    struct TaskList627428* tasks_f8; // +0xF8 task (work) list
    char pad_fc[0x10c - 0xfc];
    char f10c;                 // +0x10C
    char pad_10d[0x120 - 0x10d];
    unsigned char b_120;       // +0x120
    char pad_121;
    short n_122;               // +0x122
    R534FB0* arr_124;          // +0x124
    short field_128;           // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;             // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;           // +0x134
    float field_138;           // +0x138
    char pad_13c[0x140 - 0x13c];
    float f140;                // +0x140 work rate (0x5371A0)
    short f144;                // +0x144
    short field_146;           // +0x146
    char pad_148[0x14c - 0x148];
    float f14c;                // +0x14C
    float f150;                // +0x150
    float f154;                // +0x154
    char pad_158[0x15c - 0x158];
    short w_15c;               // +0x15C
    char pad_15e[0x16c - 0x15e];
    Cost627428 cost[3];        // +16C
    short f17e;                // +17E
    char pad_180[0x184 - 0x180];
    short w_184;               // +0x184
    char pad_186[0x198 - 0x186];
    unsigned char f198;        // +0x198 max count
    char pad_199[0x19c - 0x199];
    float f19c;                // +0x19C
    float f1a0;                // +0x1A0
    float f1a4;                // +0x1A4 launch speed divisor (0x534C10)
    int f1a8;                  // +0x1A8
    char pad_1ac[0x1b0 - 0x1ac];
    unsigned char f1b0;        // +0x1B0 stance/mode
    char pad_1b1[0x1bc - 0x1b1];
    int field_1bc;             // +0x1BC
    char field_1c0;            // +0x1C0
    char pad_1c1[0x200 - 0x1c1];
    unsigned char f200;        // +0x200 allowed target classes
};
