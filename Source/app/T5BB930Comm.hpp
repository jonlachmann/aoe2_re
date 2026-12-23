// T5BB930Comm.hpp: TU-local records the files app/basegame.cpp, engine-late/tribe_world.cpp, sim/C_vt62C1E0.cpp, sim/tribe_game.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class T5BB930Comm {
public:
    char pad_00[0x15f0];
    T5BB930Lobby* field_15f0;
    char pad_15f4[0x160c - 0x15f4];
    PTRINT field_160c;
    void M_4328E0(int a1);
    void SetMyName_42E2F0(char* name);
    void M_4320E0(int a1);
    void M_432110(char* name);
    int IsHost_42D490();
    void UpdateAllPlayers_42F0E0();
};
#endif
