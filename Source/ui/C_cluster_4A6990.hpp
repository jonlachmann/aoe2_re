// C_cluster_4A6990 - path object (S4A69F0 is a narrower view of the same object:
// +0x04 list, +0x10/+0x14; held at +0x108 by app/C_vt61CE24.cpp callers).
#pragma once
#include "ptrint.h"

class S4A69F0 {
public:
    char pad_00[4];
    char* list_4;             // +0x04
    char pad_08[0x10 - 0x08];
    PTRINT entry_10;             // +0x10
    int entryId_14;             // +0x14

    int M_4A69F0();
    PTRINT M_4A6A10();
};

// The path-follow state object (reset 0x4A6990, save/load 0x4A6BF0/0x4A6C90):
// a chain of these hangs off +0x04 (each node is itself a path object).
class S4A6Child;   // ui/C_cluster_4A6990.cpp: world path entry (+0x08 id, +0x28 refs)
class C_cluster_4A6990 {
public:
    char pad_0[0x4];
    union {
        char* list_4;                     // +0x04 next node (raw walk in 0x4A6A90)
        C_cluster_4A6990* field_04;       // +0x04 next node
    };
    int field_08;                         // +0x08 link kind to the +0x04 node (1..3, 0x48F990)
    int field_0c;                         // +0x0C mode (2 = waypoint path)
    S4A6Child* entry_10;                  // +0x10 current path entry
    int entryId_14;                         // +0x14 entry id (-1 none)
    int step_18;                         // +0x18 step index
    int state_1c;                         // +0x1C state (2 moving, 4/5 done, 6 failed)
    union {
        int field_20;                     // +0x20
        float range_20;                   //       arrival range (0x48F990)
    };
    int field_24;                         // +0x24 target object id (-1 none)
    union {
        int field_28;                     // +0x28
        float wait_28;                    //       wait time left (0x48F950/0x48F990)
    };
    int field_2c;                         // +0x2C
    int categoryMask_30;                         // +0x30 category mask (0x6221BC bits)

    C_cluster_4A6990();                       // 0x4A6930 (ctor used by `new`, 0x48F990)
    ~C_cluster_4A6990();                      // 0x4A6980 (jmp to the 0x4A6990 reset)
    void Reset_4A6990();                      // reset
    void Dtor_4A6980();
    C_cluster_4A6990* LastNode_4A6A30();         // last node of the +0x04 chain
    int HasMoreSteps_4A6A50();
    int M_4A6A90(int v);
    void M_4A6AC0(S4A6Child* obj, float a2, int a3);
    void M_4A6B10(S4A6Child* obj);
    void M_4A6B50(PTRINT a, int b);          // store +0x04/+0x08
    int M_4A6B70();
    void SetCategory_4A6B90(int a, int b);
    void Save_4A6BF0(PTRINT fd);
    void Load_4A6C90(int fd);
    void ReleaseEntry_4A6DD0();                      // release the current entry
};
