// W401930.hpp: TU-local records the files app/rge_action.cpp, app/rge_action_attack.cpp, app/rge_action_enter.cpp, app/rge_action_make.cpp, app/rge_action_transport.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class W401930 {
public:
    char pad_00[0xa8];
    float rate_a8;                // +0xA8 frame time
    U401930* Get_5EA420(PTRINT id);
    O401930* Find_5EB0F0(int id);
};
#endif
