// D401930.hpp: TU-local records the files app/rge_action.cpp, app/rge_action_attack.cpp, app/rge_action_enter.cpp, app/rge_action_make.cpp, app/rge_action_transport.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// Views for the attack action's update (0x401930) and range step (0x402230).
// Unit +0x10: the unit's own master copy (+0x5E work range, +0x70 flags).
struct D401930 {
    char pad_00[0x5e];
    short range_5e;               // +0x5E
    char pad_60[0x70 - 0x60];
    unsigned char flags_70;       // +0x70
};
#endif
