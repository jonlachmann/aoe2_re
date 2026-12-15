// C_vt61D384 — vtable class 0x61D384; layout promoted from the TU-local view C_vt61D384
// (app/C_vt61D384.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D380.hpp"

class N40C530;   // app/C_vt61D384.cpp

class C_vt61D384 {
public:
    char pad_00[0xf0];
    int count_f0;                 // +0xF0 build-list length
    C_vt61D380 list_f4;           // +0xF4 sentinel (links at +0x160/+0x164)
    int count_174;                // +0x174 second build-list length
    C_vt61D380 list_178;          // +0x178 second sentinel (links +0x1E4/+0x1E8)
    char name_1f8[0x104];         // +0x1F8
    float off_2fc;                // +0x2FC
    float off_300;                // +0x300
    float off_304;                // +0x304
    int width_308;                // +0x308
    int height_30c;               // +0x30C

    void MoveToFront_40B370(C_vt61D380* n);
    void Shift_40C530(int w, int h, float dx, float dy, float dz);
    void Clear_40C9D0();
    void Clear_40CA20();
    void SetAt_40C720(C_vt61D380* key, int v);
    void Dec_40C880(int a1, int a2, int n);
    void Inc_40C8B0(int a1, int a2, int n);
    N40C530* FindAt_40C980(float x, float y);
    C_vt61D380* Find_40C8E0(int a1, int a2);
    int Take_40C770(C_vt61D380* key, int flag);
    int TakeAt_40C7F0(float x, float y, int flag);
    int Save_40BD60(int fd);
    int Load_40C240(char* name, int w, int h, float dx, float dy, float dz);
    C_vt61D384* D_40B7B0(int flags);   // 0x40B7B0 scalar deleting dtor (slot 0)
};

#ifndef MATCHED_NATIVE
// Load-ctor view of this module (0x40B7D0, defined in app/C_vt61D384.cpp):
// match.py needs the address in the ctor's class name. sim 0x550950 builds
// on it (C_vt6296A0_550950 there).
// AI module base (ctor 0x411450, dtor 0x4114F0).
class B40B6B0 {
public:
    B40B6B0(char* name, int id, int player, int a4);   // 0x411450
    ~B40B6B0();
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class N40B6B0 {
public:
    N40B6B0();                    // 0x40B4F0
    ~N40B6B0();
    char pad_00[0x6c];
    N40B6B0* next_6c;             // +0x6C
    N40B6B0* prev_70;             // +0x70
    char pad_74[0x80 - 0x74];
};
class T_40B7D0 : public B40B6B0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178
    char name_1f8[0x104];         // +0x1F8
    float field_2fc;              // +0x2FC
    float field_300;              // +0x300
    float field_304;              // +0x304
    int field_308;                // +0x308
    int field_30c;                // +0x30C
    int field_310;                // +0x310

    T_40B7D0(int a1, int fd);
};
// Same module, plain ctor 0x40B6B0 (address-named view of the T_40B7D0 layout;
// sim 0x550900 builds on it).
class T_40B6B0 : public B40B6B0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178
    char name_1f8[0x104];         // +0x1F8
    float field_2fc;              // +0x2FC
    float field_300;              // +0x300
    float field_304;              // +0x304
    int field_308;                // +0x308
    int field_30c;                // +0x30C
    int field_310;                // +0x310

    T_40B6B0(int a1, int a2);
};
#endif
