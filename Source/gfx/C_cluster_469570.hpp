// C_cluster_469570 — formation path: a circular doubly linked list of
// 0x38-byte waypoint nodes with its sentinel at +0x04, the node count at +0
// and the summed ground length at +0x3C (trimmed to +0x40). Lives at +0x130
// of the unit group (0x46B44C, 0x46D479, 0x46EB40, 0x46F1C9).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"   // Vector3

// Zero-initialised vector (inline ctor; the node ctor builds each member).
class TPathVec : public Vector3 {
public:
    TPathVec() { x = 0; y = 0; z = 0; }
    TPathVec& operator=(const Vector3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct TPathNode {
    TPathVec pos_00;              // +0x00 waypoint (y kept 0)
    TPathVec vec_0c;              // +0x0C
    TPathVec vec_18;              // +0x18
    TPathVec vec_24;              // +0x24
    TPathNode* next_30;           // +0x30 toward the tail
    TPathNode* prev_34;           // +0x34 toward the head
    TPathNode()
    {
        next_30 = this;
        prev_34 = this;
    }
};

class C_cluster_469570 {
public:
    int count_00;                 // +0x00 nodes
    TPathNode head_04;            // +0x04 sentinel (+0x34 first, +0x38 last)
    float len_3c;                 // +0x3C summed ground length
    float max_40;                 // +0x40 length limit

    C_cluster_469570* Init_469570();
    void Dtor_4695B0();
    int Sample_4695C0(PTRINT a1, float dist, Vector3* pos, Vector3* dir, Vector3* dir2);
    int Push_469870(PTRINT a1, Vector3* pos, Vector3* v0c, Vector3* v18, Vector3* v24);
    void Clear_469AB0();
    void Save_469AF0(int fd);
    void Load_469B70(int fd);
};
