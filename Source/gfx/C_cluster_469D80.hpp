// C_cluster_469D80 — cluster anchored at 0x469D80 (gfx region).
// This TU carries the single byte-verified bounded dword-table search.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_469D80 {
public:
    C_cluster_469D80* self_0;      // +0x00
    C_cluster_469D80* self_4;      // +0x04
    int field_8;                  // +0x08 (-1 after init)
    int count_C;                  // +0x0C
    int capacity_10;              // +0x10 allocated ids
    int* ids_14;                  // +0x14
    int field_18;                 // +0x18
    float radius_1c;              // +0x1C largest member radius (0x469E90)
    float speed_20;               // +0x20 doubled largest member speed (0x469CE0)
    int type_count_24;            // +0x24 entries in types_28 (0x46A190)
    int types_28[50];               // +0x28
    int type_counts_f0[50];               // +0xF0

    ~C_cluster_469D80() { Clear_469CB0(); }
    float Radius() { return radius_1c; }

    C_cluster_469D80* Init_469C60();
    void Clear_469CB0();
    int Add_469CE0(int id);
    int Remove_469D80(PTRINT unused, int id);
    int IndexOf_469DE0(int v);
    int InRange_469E10(class RGE_Action_Object* target, float range, float pad);
    void Update_469E90();
    void Save_469F30(int fd);
    void Load_469FE0(int fd);
    int Grow_46A100(int n);
    void CountTypes_46A190();
};
