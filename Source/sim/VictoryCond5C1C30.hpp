// VictoryCond5C1C30: one custom victory condition of a scenario.
#pragma once

// 0x3C-byte custom victory condition (12 per player at +0x1B8C), turned into
// score nodes by 0x5C1C30.
struct VictoryCond5C1C30 {
    int obj_type_00;              // +0x00 unit type
    int none_left_04;             // +0x04
    int player_08;                // +0x08 target player
    int f0c;                      // +0x0C
    float x0_10;                  // +0x10 area
    float y0_14;
    float x1_18;
    float y1_1c;
    int type_20;                  // +0x20 condition kind (0 = unused)
    int amount_24;                // +0x24
    int sub_28;                   // +0x28 sub kind / attribute / tech
    int obj_2c;                   // +0x2C object id
    int obj_30;                   // +0x30 second object id
    int f34;                      // +0x34
    int f38;                      // +0x38
};
