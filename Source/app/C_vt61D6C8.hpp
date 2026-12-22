// StrategyAIModule — vtable class 0x61D6C8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// Derives from the AI module base AIModule (ctor 0x411980: base 0x411450 with
// module id 0x3F0, then this vtable).
#pragma once

#include "Function.hpp"
#include "app/C_vt61D604.hpp"

// vtable 0x61D6C8 (was C_vt61D6C8)
class StrategyAIModule : public AIModule {
public:
    StrategyAIModule* Init_411980(int a4, int player);   // 0x411980 ctor
    void M_4119D0();
    StrategyAIModule* D_4119B0(int flags);   // 0x4119B0 scalar deleting dtor (slot 0)
};
