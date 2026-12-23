// TribeMainDecisionAIModule — vtable class 0x6299CC (skeleton: Source/skeleton/sim/
// C_vt6299CC_6299CC.h holds all slots and lifted methods).
// This TU carries the 3 byte-verified wrappers. They forward to subobjects at
// +0x40E4 and +0x1658, so no member fields are needed; each body casts.
#pragma once
#include "ptrint.h"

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

// engine: TribeMainDecisionAIModule (AI player)
// vtable 0x6299CC (was C_vt6299CC)
class TribeMainDecisionAIModule {
public:
    void Wrap_56ABB0(int arg);
    void Wrap_56ABD0(int arg);
    void Wrap_56ABF0(int arg);
    void Slot08_56B080(PTRINT a);      // vtable slot +0x08
    int Update_56B130(int arg);     // vtable slot +0x30
    int Save_56B990(int fd);        // vtable slot +0x3C
    int Add_56BB10(PTRINT obj);
    int Remove_56BB50(int obj);
    int Group_56BB90(int type);     // vtable slot +0x4C
    int IsGroup_56BC00(int id, int a); // vtable slot +0x50
    void Wrap_56BC40(int arg);
    int IsMilitary_56BC60(int id);
    void Refresh_56BCD0();
    void Add_56BDF0(PTRINT a, PTRINT b, int v);
    int Notify_56BE30(int kind, int a2, int a3, int a4, int a5);
    class Unit56C0A0* Pick_56C0A0(int type);
    int Index_56C2B0(int type);
    void SetSlot_56C3B0(class Unit56C0A0* obj);
    class Unit56C0A0* Slot_56C3E0(int k);
    TribeMainDecisionAIModule* D_56AC10(int flags);   // 0x56AC10 scalar deleting dtor
};
