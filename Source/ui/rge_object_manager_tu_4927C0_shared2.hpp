// rge_object_manager_tu_4927C0_shared2.hpp: TU-local records the files ui/rge_object_manager.cpp, ui/tu_4927C0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    void M_494570();
    void Clear_494680();
    void* owner_00;                       // +0x00
    int field_04;                         // +0x04
    int count_08;                         // +0x08
    Obs_496480** array_0c;                // +0x0C
    char pad_10[PAD(0x88 - 0x10, 168)];
    unsigned char byte_88;                // +0x88
    char pad_89[0x8c - 0x89];
    int field_8c;                         // +0x8C
    int field_90;                         // +0x90
    void* field_94;                       // +0x94
    void* field_98;                       // +0x98
    char pad_9c[0xa4 - 0x9c];
    int field_a4;                         // +0xA4
    int field_a8;                         // +0xA8
    void* field_ac;                       // +0xAC
    char pad_b0[0xc0 - 0xb0];
    TPtListC0* array_c0;                  // +0xC0
    TPtListC0* array_c4;                  // +0xC4
    char pad_c8[0xd8 - 0xc8];
};

class TObDrawList {
public:
    TObDrawNode* Add_5DC8F0(int kind, int key, int a3, int a4, int a5, int a6, int a7, int a8,
                            int a9, int a10, int layer, int color, int id);
};
