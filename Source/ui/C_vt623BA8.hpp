// TRIBE_RMM_Script_Module — the derived RMS script parser (vtable 0x623BA8, ctor 0x4CBD40
// over the 0x4C5540 RGE_RMM_Script_Module base). Overrides slot +0x00 (dtor 0x4CBD60),
// +0x08 (player-land placement 0x4CBFC0), +0x0C (command setup 0x4CBD90, which
// adds the game-setting #defines) and +0x18 (terrain generation 0x4CC4F0).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt6239A8.hpp"

// vtable 0x623BA8 (was C_vt623BA8)
class TRIBE_RMM_Script_Module : public RGE_RMM_Script_Module {
public:
    TRIBE_RMM_Script_Module* D_4CBD60(int flags);   // 0x4CBD60 scalar deleting dtor (slot 0)
    void DefineCommands_4CBD90();      // slot +0x0C
    TRIBE_RMM_Script_Module* Init_4CBD40(PTRINT a1, int a2);
    char PlaceLands_4CBFC0();          // slot +0x08
    void Dtor_4CBD80();
    void Dtor_4C5640();                // the RGE_RMM_Script_Module destructor
};
