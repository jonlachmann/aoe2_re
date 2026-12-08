// C_vt6299CC — vtable class 0x6299CC (skeleton: Source/skeleton/sim/
// C_vt6299CC_6299CC.h holds all slots and lifted methods).
// This TU carries the 3 byte-verified wrappers. They forward to subobjects at
// +0x40E4 and +0x1658, so no member fields are needed; each body casts.
#pragma once

#include "Function.hpp"

class T579640 {
public:
    int Get_579640(int index);
};

class T567BC0 {
public:
    int Get_567BC0(int index);
};

class T567BD0 {
public:
    int Get_567BD0(int index);
};

class C_vt6299CC {
public:
    void Wrap_56ABB0(int arg);
    void Wrap_56ABD0(int arg);
    void Wrap_56ABF0(int arg);
    int Update_56B130(int arg);     // vtable slot +0x30
    int Add_56BB10(int obj);
    int Remove_56BB50(int obj);
    void Wrap_56BC40(int arg);
    void Refresh_56BCD0();
    class Unit56C0A0* Pick_56C0A0(int type);
    int Index_56C2B0(int type);
    void SetSlot_56C3B0(class Unit56C0A0* obj);
    class Unit56C0A0* Slot_56C3E0(int k);
};
