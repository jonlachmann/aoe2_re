// TribeBuildingUnitAIModule — vtable class 0x62A8D8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D890.hpp"

struct S62ANote;   // sim/S62AExpert.hpp
// vtable 0x62A8D8 (was C_vt62A8D8)
class TribeBuildingUnitAIModule : public UnitAIModule {
public:
    int Notify_5897A0(S62ANote* n, unsigned long t);   // slot 53
    TribeBuildingUnitAIModule* D_587A00(int flags);
};
