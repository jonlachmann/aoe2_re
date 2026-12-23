// B46A700_488160.hpp: TU-local records the files gfx/rge_unit_group.cpp, ui/tu_488160.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class B46A700_488160 {
public:
    B46A700_488160();
    ~B46A700_488160();
    char pad_00[PAD(4, 8)];
    int pos_04a, pos_04b, pos_04c;   // +0x04
    S488310 dir_10;               // +0x10
    S488310 f_1c;                 // +0x1C
    S488310 f_28;                 // +0x28
    int pos_34a, pos_34b, pos_34c; // +0x34
    S488310 vec_40;               // +0x40
    S488310 vec_4c;               // +0x4C
    S488310 vec_58;               // +0x58
    int f_64, f_68, f_6c, f_70, f_74, f_78, f_7c;   // +0x64..+0x78
    int f_80, f_84;               // +0x80
    Q488160_88 q_88;              // +0x88..+0x94
    R488160_98 r_98;              // +0x98..+0xAC
    int f_b0, f_b4;               // +0xB0
    PTRINT f_b8;                  // +0xB8
    void* self_bc;                // +0xBC
    void* self_c0;                // +0xC0
    void M_488380(Vector3 a, Vector3 b, int c);
};
