// C_vt62819C — vtable class 0x62819C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class T53E790Obj;   // TU-local view in sim/C_vt62819C.cpp
class C_vt62819C {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_6[0xa];
    T53E790Obj* target_10;        // +0x10
    char pad_14[0x4];
    int target_id_18;             // +0x18
    char pad_1c[0x4];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[0x4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    C_vt62819C* D_53D8E0(int flags);   // 0x53D8E0 scalar deleting dtor (slot 0)
    void M_53DA60(int a1);
    C_vt62819C* Init_53D9A0(int a1, int a2, int a3, int a4, int a5);
    T53E790Obj* Target_53E790();
};
