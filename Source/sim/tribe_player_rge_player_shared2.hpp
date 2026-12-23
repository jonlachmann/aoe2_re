// tribe_player_rge_player_shared2.hpp: TU-local records the files sim/tribe_player.cpp, ui/rge_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct T4AA600World {
    char pad_00[PAD(0x34, 64)];
    S622368Map34* map_34;         // +0x34
    char pad_38[PAD(0x48 - 0x38, 32)];
    short player_count_48;        // +0x48
    char pad_4a[PAD(0x54 - 0x4a, 22)];
    T4AA600Def** defs_54;         // +0x54 (defs_54[0]->attr_count_20)
    T4AA600SlotVT* slot_58;       // +0x58
};

class T4AA600Vec_4AF060 {
public:
    char pad_00[PAD(0x14, 24)];
    T4AA600Vec_4AF060(int n);     // 0x4AF060
    ~T4AA600Vec_4AF060();         // 0x4AF0A0
};
