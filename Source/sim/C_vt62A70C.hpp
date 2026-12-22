// TribeTowerUnitAIModule — AI expert-family class (vtable 0x62A70C): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose target/notify slots are overridden.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D890.hpp"

class RGE_Action_Object;   // sim/S62AExpert.hpp
struct S62ANote;
// vtable 0x62A70C (was C_vt62A70C)
class TribeTowerUnitAIModule : public UnitAIModule {
public:
    int CanTarget_588B70(RGE_Action_Object* o);                 // slot +0x4C
    int Notify_588C40(S62ANote* n, unsigned long t);   // slot 53
};
