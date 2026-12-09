// C_vt62A298 — AI expert-family class (vtable 0x62A298): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose notify/update slots are overridden.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D890.hpp"

struct S62ANote;   // sim/C_vt62A298.cpp
class C_vt62A298 : public C_vt61D890 {
public:
    int Notify_586B30(struct S62ANote* n, unsigned long t);   // slot 53
    int Update_586EF0(int a1);                          // slot 54
};
