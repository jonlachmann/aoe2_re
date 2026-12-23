// RGE_Action_Make — vtable class 0x61CB58. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Static_Object;   // TU-local view in app/C_vt61C524.cpp
class RGE_Task;   // TU-local view in app/C_vt61C524.cpp
#include "app/C_vt61D2C0.hpp"   // folded: C_vt61CB58_Base
// vtable 0x61CB58 (was C_vt61CB58)
class RGE_Action_Make : public RGE_Action {
public:
    void Start_406300(char a1);   // +0x1C (0x406300)   // slot body (the slot is the base's)
    char Update_406380();         // +0x28 (0x406380)   // slot body (the slot is the base's)
    void M_406330(char a1);       // +0x5C set state (0x406330)   // slot body (the slot is the base's)

    float timer_40;               // +0x40 (0x406380 fld; 120.0f in 0x4062D0)
    RGE_Action_Make* Init_4062D0(PTRINT a1, PTRINT a2);   // 0x4062D0 ctor body (unit, target)
};
