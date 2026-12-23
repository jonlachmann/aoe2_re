// C_cluster_46A700 — cluster anchored at 0x46A700 (gfx region). It owns the
// nested initializer 0x46A260, which embeds a C_cluster_469D80 at +4.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_cluster_469D80.hpp"

class S46A260 {
public:
    int field_0;                  // +0x00
    C_cluster_469D80 sub_4;       // +0x04 (self_0/+4, self_4/+8)

    S46A260* Init_46A260();
    int Add_46A300(int id, PTRINT targetId);
    int Remove_46A3D0(PTRINT a1, int id);
    void Prune_46A460();
    C_cluster_469D80* GroupOf_46A4B0(int id);
    C_cluster_469D80* Find_46A500(int rank);
    C_cluster_469D80* Best_46A520(int all);
    void Update_46A570();
    void Save_46A590(int fd);
    void Load_46A5D0(int fd);
};

// 0x1C-byte group order record (RGE_Unit_Group +0x34C): target id, +4, a
// 12-byte point, +0x14 range, +0x18.
class S46A650 {
public:
    int target_00;                // +0x00
    int field_04;                 // +0x04
    float pos_08[3];              // +0x08
    float range_14;               // +0x14
    int field_18;                 // +0x18

    void Save_46A650(int fd);
    void Load_46A6A0(int fd);
};
