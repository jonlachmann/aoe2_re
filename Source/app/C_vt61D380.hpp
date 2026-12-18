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
    int Get_40B630();               // +0x78
    int Get_40B640();               // +0x7C
    void SetInt_40B650(int v);      // +0x74
    void SetInt_40B660(int v);      // +0x78
    void Inc_40B670();              // ++(+0x7C)
    void M_40B680();                // --(+0x7C), clamped at 0
    void SetInt_40B6A0(int v);      // +0x7C
    C_vt61D380* Init_40B4F0();      // 0x40B4F0 default ctor
    C_vt61D380* Copy_40B5A0(C_vt61D380* src);   // 0x40B5A0 copy ctor
    C_vt61D380* Init_40B540(float x, float y, float z, float a4, float a5, float a6, int a7, char* name);
    C_vt61D380* D_40B520(int flags);   // 0x40B520 scalar deleting dtor
};
