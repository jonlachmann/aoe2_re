// E5E2Obj.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x41ABD0
struct E5E2Obj {
    char pad_00[PAD(4, 8)];
    int id_4;                     // +0x04
    E5E2Kind* kind_8;             // +0x08
    E5E2Player* owner_c;          // +0x0C
    RGE_Sprite* attr_10;          // +0x10
    char pad_14[4];
    RGE_Active_Sprite_List* attr_18;          // +0x18
    char pad_1c[PAD(0x28 - 0x1c, 24)];
    E5E2Type* type_28;            // +0x28
    char pad_2c[PAD(0x36 - 0x2c, 6)];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    unsigned char flags_40;       // +0x40
    char pad_41[0x48 - 0x41];
    unsigned char b48;            // +0x48
    char pad_49[PAD(0x9c - 0x49, 107)];
    short w9c;                    // +0x9C
    char pad_9e[PAD(0x1c4 - 0x9e, 394)];
    E5E2Obj* ref_1c4;             // +0x1C4
    E5E2Obj* sub_1c8[4];          // +0x1C8
};
