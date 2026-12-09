// C_vt62A7F0 — AI expert-family class (vtable 0x62A7F0, base C_cluster_411D20).
// Promoted from the TU-local view in sim/C_vt62A7F0.cpp by the S6 structure pass.
// VC6-only like its base (the C_cluster_411D20 class is not built natively).
#pragma once

#include "C_cluster_411D20.hpp"
#include "app/C_vt61D890.hpp"

#ifndef MATCHED_NATIVE
struct S62ANote;   // sim/S62AExpert.hpp
class C_vt62A7F0 : public C_vt61D890 {
public:
    virtual void vslot_00();
    int Accepts_589290(int a);
    int Act_5892D0(int a);
    int Base_416610(int a, int b);  // 0x416610
    int F_419810();                 // 0x419810
    int CanTarget_588FC0(class S62AUnit* o);   // slot +0x4C
    int Notify_589310(S62ANote* n, unsigned long t);   // slot 53
    int F_419B20(int id, float r, int f);      // 0x419B20
};
#endif
