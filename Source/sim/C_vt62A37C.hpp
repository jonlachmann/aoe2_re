// TribeTransportShipUnitAIModule — vtable class 0x62A37C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D890.hpp"

class A5872E0;   // TU-local view in sim/C_vt62A37C.cpp
struct S62ANote;   // sim/S62AExpert.hpp
// vtable 0x62A37C (was C_vt62A37C)
class TribeTransportShipUnitAIModule : public UnitAIModule {
public:
    int Notify_5870B0(S62ANote* n, unsigned long t);   // slot 53
    int M_5872E0(int a1);
};
