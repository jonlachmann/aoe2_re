// C_vt62A70C — AI expert-family class (vtable 0x62A70C): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose target/notify slots are overridden.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D890.hpp"

class C_vt61CE24;   // sim/S62AExpert.hpp
struct S62ANote;
class C_vt62A70C : public C_vt61D890 {
public:
    int CanTarget_588B70(C_vt61CE24* o);                 // slot +0x4C
    int Notify_588C40(S62ANote* n, unsigned long t);   // slot 53
};
