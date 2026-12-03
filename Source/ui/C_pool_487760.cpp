// C_pool_487760 — fixed-size element pool: blocks of per_block elements
// (0x4876F0 allocates a block's storage, 0x487710 appends it to the block
// list) and a free-pointer stack at +0x14. 0x487740 (configure size/count/zero
// flag) and 0x487860 (push a free pointer) are still in Source/ui/free_ui.cpp.
#include "Function.hpp"

class T487760Block {
public:
    char* data;                    // +0x00
    T487760Block* next;            // +0x04
    T487760Block() { data = 0; next = 0; }
    bool Init_4876F0(int size, int count);
    void Append_487710(T487760Block* node);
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
            char** nl = (char**)operator new(free_cap * 4);
            if (free_list != 0)
                memcpy(nl, free_list, free_count * 4);
            operator delete(free_list);
            free_list = nl;
        }
    }
    void* Alloc_487760();
};

// 0x4876F0 — allocate the block's storage (size * count dwords).
MATCH_FUNC(0x4876F0)
bool T487760Block::Init_4876F0(int size, int count)
{
    data = (char*)operator new(size * count * 4);
    return true;
}

// 0x487760 — pop an element; when the free stack is empty grow it (inline
// Reserve: the per_block argument is loaded before free_cap), allocate a new
// block and push all its elements. Zero-fills when +0x18 is set.
#pragma intrinsic(memset)
MATCH_FUNC(0x487760)
void* C_pool_487760::Alloc_487760()
{
    if (free_count == 0)
    {
        Reserve(per_block);
        T487760Block* b = new T487760Block;
        if (blocks == 0)
            blocks = b;
        else
            blocks->Append_487710(b);
        b->Init_4876F0(elem_size, per_block);
        char* p = b->data;
        for (unsigned int i = 0; i < per_block; i++)
        {
            free_list[free_count] = p;
            free_count++;
            p += elem_size;
        }
    }
    free_count--;
    char* r = free_list[free_count];
    if (zero_fill)
        memset(r, 0, elem_size);
    return r;
}
#pragma function(memset)
