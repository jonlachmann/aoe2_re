// C_global_662C70 — the unit AI's static target scorer (global object at
// 0x662C70, used only by 0x413810): Add() records one candidate (up to 128) and
// the min/max ranges, Score() turns them into weighted scores, Sort() ranks them.
// Bodies in app/C_vt61D890.cpp.
#pragma once

#include "Function.hpp"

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

    void Add_414310(T662Obj* src, T662Obj* tgt, float dist, int idx);
    void Score_4145D0(float* w);
    void Sort_414720(T662Obj* u, char flagged);
};
