// C_cluster_4A3BB0 — anonymous cluster class for 0x4A3BB0 (ui region).
// The body dispatches slot +0x20 (index 8), so the object carries a vtable at
// +0; data fields begin at +4. Only the offsets proven by the body are listed.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T460Obj {
public:
    virtual void slot_000(int a1);   // +0x00 release/close slot
};

#include "game/C_vt61E15C.hpp"   // RGE_Color_Table
class T4233E0_4233E0 {
public:
    virtual void slot_000();       // vtable 0x61E15C written by the ctor
    char pad_04[sizeof(RGE_Color_Table) - sizeof(void*)];      // allocated size is 0x38

    // Ctor at 0x4233E0; _<addr> in the class name makes the ctor symbol
    // byte-comparable.
    T4233E0_4233E0(PTRINT a1, int a2, PTRINT a3, char* a4);
};
