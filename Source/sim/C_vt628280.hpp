// TRIBE_Action_Kidnap — vtable class 0x628280 (skeleton: Source/skeleton/sim/
// C_vt628280_628280.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x409630 (method 0x53E8D0). Base: the unit action (0x61D2C0
// layout, sim/TActionView.hpp); code 0x87 (gold cart / relic pickup).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/T409630.hpp"
#include "sim/TActionView.hpp"

class RGE_Action_Object;   // the unit / drop site (TActUnit + carried resource), sim/C_vt628280.cpp
// vtable 0x628280 (was C_vt628280)
class TRIBE_Action_Kidnap : public RGE_Action {
public:
    TRIBE_Action_Kidnap* Init_53E820(int a1, PTRINT a2);
    TRIBE_Action_Kidnap* D_53E850(int flags);   // 0x53E850 scalar deleting dtor
    void Init_53E8D0();
    void Activate_53E8E0(char ok);                      // slot +0x1C
    void SetState_53E9B0(unsigned char s);       // slot +0x5C
    PTRINT M_53F020();
    PTRINT M_53F040();
    PTRINT Get_53F060();
    int Stop_53F070();                              // slot +0x2C
    int MoveTo_53F0B0(RGE_Action_Object* o, float x, float y, float z);   // slot +0x30
    int Work_53F150(RGE_Action_Object* o, float x, float y, float z);   // slot +0x34
    void M_53F200();
};
