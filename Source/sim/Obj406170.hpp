// Obj406170.hpp: TU-local records the files sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class Obj406170 {
public:
    char pad_00[PAD(4, 8)];
    short id_4;                // +4
    int Progress_54AFA0(short* b, short* c, int d, int e);
    int Progress_547130(short* b, short* c, int d, int e);
    void Progress_545000(short* c);
    void Percent_548550(short* c);
    void M_548550_alias(short* c);   // identical callee; case 0x7d keeps its own body
};
