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
