// C_vt623C5C — ui panel (vtable 0x623C5C, 61 slots like the base) deriving from
// the C_vt621F6C panel base; fields from +0xF8 to +0x120. The ctor 0x4CC540
// installs the vtable and zeroes +0x104..+0x120; 0x4CD0F0 dispatches the
// message ids a1/a2 over the +0xFC view and the six +0x104..+0x118 controls.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class C4AF870View {
public:
    int M_4AF870();
};

class S5D40F0View {
public:
    void M_5D40F0(int a, int b, int c, int d);
};

class C_vt623C5C : public C_vt621F6C {
public:
    int field_f8;                 // +0xF8
    S5D40F0View* view_fc;         // +0xFC
    int field_100;                // +0x100
    C4AF870View* obj_104;         // +0x104
    C4AF870View* obj_108;         // +0x108
    C4AF870View* obj_10c;         // +0x10C
    C4AF870View* obj_110;         // +0x110
    C4AF870View* obj_114;         // +0x114
    C4AF870View* obj_118;         // +0x118
    int field_11c;                // +0x11C
    int field_120;                // +0x120

    void M_4CD0F0(int a1, int a2);
    C_vt623C5C* D_4CCAD0(int flags);   // 0x4CCAD0 scalar deleting dtor
};
