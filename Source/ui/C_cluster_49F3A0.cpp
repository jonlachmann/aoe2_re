// C_cluster_49F3A0 — TObPool, the obstruction manager's node pool (owned at
// ob manager +0x1C4, see ui/C_cluster_49B030.cpp): blocks of 0x40-byte nodes
// handed out in order, with a free list (next at node +0x0C). Release
#include "C_cluster_49F3A0.hpp"

extern void* __cdecl sub_5F8F60(int n);                     // operator new / malloc
extern void __cdecl sub_5F90B0(void* p);                    // operator delete / free

// 0x49F250 — empty pool with 8 block slots and a first block of n nodes.
MATCH_FUNC(0x49F250)
TObPool* TObPool::Ctor_49F250(int n, int grow)
{
    blocks_0 = 0;
    sizes_4 = 0;
    count_8 = 0;
    free_10 = 0;
    total_1C = 0;
    curBlock_14 = -1;
    avail_20 = 0;
    curIdx_18 = -1;
    cap_C = 8;
    grow_24 = grow;
    Grow_49F2F0(8);
    AddBlock_49F3A0(n);
    return this;
}

// Real C++ constructor for `new TObPool(...)`; delegates to the matched init
// body so the caller's new-expression keeps its original call shape.
TObPool::TObPool(int n, int grow)
{
    Ctor_49F250(n, grow);
}

// 0x49F2A0 — free every block and both arrays.
MATCH_FUNC(0x49F2A0)
void TObPool::Dtor_49F2A0()
{
    if (blocks_0) {
        for (int i = 0; i < count_8; i++)
            if (blocks_0[i])
                sub_5F90B0(blocks_0[i]);
        sub_5F90B0(blocks_0);
    }
    if (sizes_4)
        sub_5F90B0(sizes_4);
}

// 0x49F2F0 — grow the block/size arrays to n slots (no-op below cap).
MATCH_FUNC(0x49F2F0)
void TObPool::Grow_49F2F0(int n)
{
    if (n < cap_C)
        return;
    TObPoolNode** nb = (TObPoolNode**)sub_5F8F60(n * 4);
    int i;
    for (i = 0; i < n; i++)
        nb[i] = 0;
    int* ns = (int*)sub_5F8F60(n * 4);
    for (i = 0; i < n; i++)
        ns[i] = 0;
    if (blocks_0) {
        for (i = 0; i < count_8; i++) {
            nb[i] = blocks_0[i];
            ns[i] = sizes_4[i];
        }
        sub_5F90B0(blocks_0);
        sub_5F90B0(sizes_4);
    }
    sizes_4 = ns;
    blocks_0 = nb;
    cap_C = n;
}

// 0x49F3A0 — append a block of n fresh nodes.
MATCH_FUNC(0x49F3A0)
void TObPool::AddBlock_49F3A0(int n)
{
    if (count_8 == cap_C)
        Grow_49F2F0(count_8 + 4);
    int i = count_8++;
    sizes_4[i] = n;
    blocks_0[i] = (TObPoolNode*)sub_5F8F60(n << 6);
    total_1C += n;
    avail_20 += n;
    if (curBlock_14 == -1) {
        curBlock_14 = i;
        curIdx_18 = 0;
    }
}

// 0x49F410 — take a node: the free list first, else the next fresh node.
MATCH_FUNC(0x49F410)
TObPoolNode* TObPool::Alloc_49F410()
{
    if (avail_20 == 0)
        AddBlock_49F3A0(grow_24);
    TObPoolNode* p = free_10;
    if (p) {
        free_10 = p->next_C;
        avail_20--;
        return p;
    }
    p = &blocks_0[curBlock_14][curIdx_18];
    avail_20--;
    curIdx_18++;
    if (curIdx_18 == sizes_4[curBlock_14]) {
        curBlock_14++;
        curIdx_18 = 0;
        if (curBlock_14 == count_8)
            curBlock_14 = -1;
    }
    return p;
}

// 0x49F480 — return a node to the free list (node +0x0C becomes the old head).
MATCH_FUNC(0x49F480)
void TObPool::Insert_49F480(TObPoolNode* p)
{
    p->next_C = free_10;
    free_10 = p;
    ++avail_20;
}
