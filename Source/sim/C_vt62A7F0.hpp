// TribeSiegeWeaponUnitAIModule — AI expert-family class (vtable 0x62A7F0, base C_cluster_411D20).
// Promoted from the TU-local view in sim/C_vt62A7F0.cpp by the S6 structure pass.
// VC6-only like its base (the C_cluster_411D20 class is not built natively).
#pragma once

#include "C_cluster_411D20.hpp"
#include "app/C_vt61D890.hpp"

#ifndef MATCHED_NATIVE
struct S62ANote;   // sim/S62AExpert.hpp
// vtable 0x62A7F0 (was C_vt62A7F0)
class TribeSiegeWeaponUnitAIModule : public UnitAIModule {
public:
    virtual void vslot_00();
    int Accepts_589290(int a);
    int Act_5892D0(int a);
    int Flee_416610(int a, int b);  // 0x416610
    int F_419810();                 // 0x419810
    int CanTarget_588FC0(class RGE_Action_Object* o);   // slot +0x4C
    int Notify_589310(S62ANote* n, unsigned long t);   // slot 53
};
#endif
