// C_global_751A28 — global AI-side object at 0x751A28 (methods 0x568C30..;
// used by the 0x568DA0 planner). +0xE01C holds a growable array of 16-byte
// records (+0xE020 count, +0xE024 capacity). Layout before +0xE01C unknown.
#pragma once

#include "Function.hpp"

struct Rec751A28 {
    int a, b, c, d;               // +0x00..+0x0C
};

// 0x34-byte candidate record (reset by 0x569BC0).
struct Cand751A28 {
    int id_0;                     // +0x00 object id
    int id_4;                     // +0x04 AI record id
    int f8;                       // +0x08
    int flag_c;                   // +0x0C
    float x_10, y_14, z_18;       // +0x10
    int f1c;                      // +0x1C
    float sx_20, sy_24, sz_28;    // +0x20 axis scores
    float sflag_2c;               // +0x2C
    float total_30;               // +0x30
};

class C_cluster_55FA40;
class RGE_Action_Object;
struct List55FA40;

class C_global_751A28 {
public:
    float minx_00, maxx_04;       // +0x00
    float miny_08, maxy_0c;       // +0x08
    float minz_10, maxz_14;       // +0x10
    Cand751A28 cands_18[1024];    // +0x18
    int count_d018;               // +0xD018
    int order_d01c[0x400];        // +0xD01C candidate order (0x568840)
    Rec751A28* recs_e01c;         // +0xE01C
    int count_e020;               // +0xE020
    int cap_e024;                 // +0xE024

    void Add_5680B0(int* ids, int n, List55FA40* list, float* pos, int zone, RGE_Action_Object* o,
                    int rec);
    void Score_5685F0(C_cluster_55FA40* ai);
    void Order_568840(C_cluster_55FA40* ai);
    int Add_568C30(int a, int b, int c, int d);
    int Grow_568CF0(int n);
};
