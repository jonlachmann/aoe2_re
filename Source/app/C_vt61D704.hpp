// TacticalAIModule — vtable class 0x61D704. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// Derives from the AI module base AIModule (ctor 0x4119E0: base 0x411450 with
// module id 0x3F1, then this vtable).
#pragma once

#include "Function.hpp"
#include "app/C_vt61D604.hpp"

// vtable 0x61D704 (was C_vt61D704)
class TacticalAIModule : public AIModule {
public:
    TacticalAIModule* Init_4119E0(int a4, int player);   // 0x4119E0 ctor
    void M_411A30();
    TacticalAIModule* D_411A10(int flags);   // 0x411A10 scalar deleting dtor (slot 0)
};
