// C_pool_487760 — fixed-size element pool (blocks of per_block elements, free-pointer
// stack at +0x14) and its block node. Promoted from ui/C_pool_487760.cpp by the S6
// structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"


class T487760Block {
public:
    char* data;                    // +0x00
    T487760Block* next;            // +0x04
    T487760Block() { data = 0; next = 0; }
    bool Init_4876F0(int size, int count);
    void Append_487710(T487760Block* node);
    T487760Block* D_487880(int flags);   // free data, delete the chain, free this when flags & 1
};
class C_pool_487760 {
public:
    T487760Block* blocks;          // +0x00
    int elem_size;                 // +0x04
    unsigned int per_block;        // +0x08
    int free_count;                // +0x0C
    unsigned int free_cap;         // +0x10
    char** free_list;              // +0x14
    unsigned char zero_fill;       // +0x18
    void Reserve(unsigned int n)
    {
        if (free_cap <= n)
        {
            free_cap = free_cap + n * 2;
            char** nl = (char**)operator new(free_cap * sizeof(void*));
            if (free_list != 0)
                memcpy(nl, free_list, free_count * sizeof(*nl));
            operator delete(free_list);
            free_list = nl;
        }
    }
    void* Alloc_487760();
    bool Set_487740(int a, int b, unsigned char c);
    void Free_487860(PTRINT v);
};
