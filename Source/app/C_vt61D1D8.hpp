// RGE_Action_Transport — vtable class 0x61D1D8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Static_Object;   // TU-local view in app/C_vt61D1D8.cpp
class RGE_Task;   // TU-local view in app/C_vt61D1D8.cpp
class RGE_Action_List;  // app/C_vt61CAB4.hpp (+0x34 action list)
#include "app/C_vt61D2C0.hpp"   // folded: C_vt61D1D8_Base
// vtable 0x61D1D8 (was C_vt61D1D8)
class RGE_Action_Transport : public RGE_Action {
public:
    void Start_408F40(char a1);                                 // +0x1C   // slot body (the slot is the base's)
    char Update_4090D0();                                       // +0x28   // slot body (the slot is the base's)
    int SetPoint_4092B0(int a1, float x, float y, float z);     // +0x30   // slot body (the slot is the base's)
    int MoveTo_4092E0(void* unit, float x, float y, float z);   // +0x34   // slot body (the slot is the base's)
    void SetState_408F90(unsigned char st);                     // +0x5C   // slot body (the slot is the base's)
    virtual int Reached_4093F0();                                       // +0x60

    RGE_Action_Transport* Init_408ED0(int a1, PTRINT a2);
    RGE_Action_Transport* Init_408F00(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    int M_409560();
};
