// RGE_Action_Gather — vtable class 0x61C8E4 (skeleton: Source/skeleton/sim/
// C_vt61C8E4_61C8E4.h). This TU carries the 13-byte slot dispatcher 0x54BE10.
// It calls slot +0x5C with argument 2 and returns 1. Type-5 (gather) action on
// the 0x409600 action base (layout of the former view A403FC0).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Static_Object;   // unit / target view (sim/C_vt61C8E4.cpp)
class RGE_Task;  // task record
class RGE_Action_List;   // movement object at +0x34
#include "app/C_vt61D2C0.hpp"   // folded: C_vt61C8E4_Base
// vtable 0x61C8E4 (was C_vt61C8E4)
class RGE_Action_Gather : public RGE_Action {

public:
    int field_40;                 // +0x40
    unsigned char field_44;       // +0x44
    unsigned char field_45;       // +0x45
    char pad_46[2];
    float field_48;               // +0x48
    float field_4c;               // +0x4C
    unsigned char field_50;       // +0x50
    unsigned char field_51;       // +0x51

    int M_54BE10();
    void Clear_403F50(void* a1);
    RGE_Action_Gather* Init_403EF0(PTRINT a1, RGE_Task* a2, float x, float y, float z);
    void Restart_403FC0(char a1);
    int SetTarget_405440(RGE_Static_Object* t, float x, float y, float z);
    int SetWorkTarget_405510(RGE_Static_Object* t, float x, float y, float z);
    char Update_404850();
    void SetState_4040D0(unsigned char st);
    PTRINT M_4053A0();
    PTRINT M_4053F0();
};
