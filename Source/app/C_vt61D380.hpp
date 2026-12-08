// C_vt61D380 — vtable class 0x61D380 (skeleton: Source/skeleton/app/
// C_vt61D380_61D380.h). This TU carries the 19-byte initializer 0x40B5E0: it
// zeroes +0x6C/+0x70, stores vtable 0x61D380, then tail-jumps into the shared
// 0x40A0C0 vtable store.
#pragma once

#include "Function.hpp"
#include "C_vt61D320.hpp"

// Build-list node (item base + list links at +0x6C/+0x70).
class C_vt61D380 : public C_vt61D320 {
public:
    C_vt61D380* next_6c;          // +0x6C
    C_vt61D380* prev_70;          // +0x70
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C

    void Init_40B5E0();
    C_vt61D380* Init_40B4F0();      // 0x40B4F0 default ctor
    C_vt61D380* Init_40B540(float x, float y, float z, int a4, int a5, int a6, int a7, char* name);
};
