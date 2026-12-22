// RGE_Action_Enter — unit action, vtable 0x61C71C (base action 0x409600, slot 7 = 0x402EC0). Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the base-action fields (0x04..0x3D) are modelled from 0x402F50.
#pragma once

#include "Function.hpp"

class RGE_Action_Object;
class RGE_Action_List;

// +0x30 parameter record: +0x24 work range, +0x34 move parameter.
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type

#include "app/C_vt61D2C0.hpp"   // folded: C_vt61C71C_Base
// vtable 0x61C71C (was C_vt61C71C)
class RGE_Action_Enter : public RGE_Action {
public:
    void M_402EC0(char a1);   // slot +0x1C (0x402EC0)   // slot body (the slot is the base's)
    char Update_403250();     // slot +0x28 (0x403250)   // slot body (the slot is the base's)
    void SetState_402F50(unsigned char st);   // slot +0x5C   // slot body (the slot is the base's)

    RGE_Action_Enter* D_402DF0(int flags);   // 0x402DF0 scalar deleting dtor (slot 0)
    void Dtor_402EB0();              // 0x402EB0 dtor body: vptr 0x61C71C, base dtor 0x409630
    int Complete_403490();               // 0x403490 completion step
    int TargetPoint_403740(float* x, float* y);   // 0x403740 target point

    int field_40;                 // +0x40
};
