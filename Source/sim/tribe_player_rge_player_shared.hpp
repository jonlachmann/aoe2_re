// tribe_player_rge_player_shared.hpp: TU-local records the files sim/tribe_player.cpp, ui/rge_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T4AA600SlotVT {
public:
    virtual void V00(); virtual void V04();
    virtual void V08(short id, void* player);  // +0x08
};

struct T4AA600Def { char pad_00[PAD(0x20, 40)]; short attr_count_20; };
