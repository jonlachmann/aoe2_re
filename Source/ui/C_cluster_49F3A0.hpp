// C_cluster_49F3A0 — TObPool, the obstruction manager's node pool (owned at
// ob manager +0x1C4, see ui/C_cluster_49B030.cpp). Authoritative header for
// the pool: blocks of 0x40-byte nodes handed out in order, with a free list
// (node next link at +0x0C). The bodies live in ui/C_cluster_49F3A0.cpp.
#pragma once

#include "Function.hpp"

struct TObPoolNode {                      // 0x40 bytes
    char pad_00[0xC];
    TObPoolNode* next_C;                  // +0x0C free-list link
    char pad_10[0x40 - 0x10];
};

class TObPool {
public:
    TObPoolNode** blocks_0;               // +0x00
    int* sizes_4;                         // +0x04 nodes per block
    int count_8;                          // +0x08 blocks in use
    int cap_C;                            // +0x0C block slots
    TObPoolNode* free_10;                 // +0x10 free list
    int curBlock_14;                      // +0x14 next fresh block (-1 none)
    int curIdx_18;                        // +0x18 next fresh node in it
    int total_1C;                         // +0x1C
    int avail_20;                         // +0x20 nodes still available
    int grow_24;                          // +0x24 nodes per new block

    TObPool(int n, int grow);
    TObPool* Ctor_49F250(int n, int grow);
    void Dtor_49F2A0();
    void Grow_49F2F0(int n);
    void AddBlock_49F3A0(int n);
    TObPoolNode* Alloc_49F410();
    void Insert_49F480(TObPoolNode* p);
};
