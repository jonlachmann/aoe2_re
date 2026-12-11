// C_global_662C70 — the unit AI's static target scorer (global object at
// 0x662C70, used only by 0x413810): Add() records one candidate (up to 128) and
// the min/max ranges, Score() turns them into weighted scores, Sort() ranks them.
// Bodies in app/C_vt61D890.cpp.
#pragma once

#include "Function.hpp"
#include <string.h>

class T662Obj;                   // unit view (app/C_vt61D890.cpp)

struct T662Rec {
    int id_0;                    // +0x00
    unsigned char flag_4;        // +0x04
    char pad_5[3];
    float a_8;                   // +0x08
    float dist_c;                // +0x0C
    int idx_10;                  // +0x10
    float s1_14;                 // +0x14
    float s2_18;                 // +0x18
    float s3_1c;                 // +0x1C
    float s4_20;                 // +0x20
    float total_24;              // +0x24
    T662Rec() {                  // inlined by the static's construction in 0x413810
        id_0 = -1; flag_4 = 1; dist_c = 3.4028235e38f; a_8 = 3.4028235e38f; idx_10 = -1;
        total_24 = 0; s4_20 = 0; s3_1c = 0; s2_18 = 0; s1_14 = 0;
    }
};
class C_global_662C70 {
public:
    float minD_00, maxD_04;      // +0x00
    float minA_08, maxA_0c;      // +0x08
    float minD2_10, maxD2_14;    // +0x10
    float minA2_18, maxA2_1c;    // +0x18
    int n_20, n_24, n_28, n_2c;  // +0x20
    int hits_30[12];             // +0x30
    float best_60;               // +0x60
    int bestId_64;               // +0x64
    T662Rec recs_68[0x80];       // +0x68
    int count_1468;              // +0x1468
    int sorted_146c[0x80];       // +0x146C ranked record indices

    C_global_662C70() { Reset(); }
    ~C_global_662C70() {}        // atexit thunk 0x414300
    void Reset() {               // inlined twice in 0x413810
        minA2_18 = 3.4028235e38f; minD2_10 = 3.4028235e38f;
        minA_08 = 3.4028235e38f; minD_00 = 3.4028235e38f;
        maxA2_1c = -1.0f; maxD2_14 = -1.0f; maxA_0c = -1.0f; maxD_04 = -1.0f;
        n_2c = 0; n_28 = 0; n_24 = 0; n_20 = 0;
        memset(hits_30, 0, sizeof(hits_30));
        best_60 = 3.4028235e38f;
        bestId_64 = -1;
        memset(recs_68, 0, sizeof(recs_68));
        count_1468 = 0;
    }
    void Add_414310(T662Obj* src, T662Obj* tgt, float dist, int idx);
    void Score_4145D0(float* w);
    void Sort_414720(T662Obj* u, char flagged);
};
