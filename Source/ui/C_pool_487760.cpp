// C_pool_487760 — fixed-size element pool: blocks of per_block elements
// (0x4876F0 allocates a block's storage, 0x487710 appends it to the block
// list) and a free-pointer stack at +0x14. 0x487740 (configure size/count/zero
// flag), 0x487860 (push a free pointer) and 0x487880 (block-chain deleting
// dtor) are on local views below.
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

// sub_487710 (VA 0x487710) - member: appends node at the tail of the +4 list.
// The object is itself the head node: the walk starts at `this`, and the
// empty-list store `[ecx+4]` is the same `p->next = node` with p == this.
class S487710 {
public:
    char pad_00[4];
    S487710* field_4;
    void Append_487710(S487710* node);
};

MATCH_FUNC(0x487710)
void S487710::Append_487710(S487710* node)
{
    S487710* p = this;
    while (p->field_4)
        p = p->field_4;
    p->field_4 = node;
}

// 0x487740 — configure element size, per-block count and the zero-fill flag.
class S487740 {
public:
    char pad_00[4];
    int field_4;
    int field_8;
    char pad_0c[0x18 - 0x0c];
    unsigned char field_18;
    bool Set_487740(int a, int b, unsigned char c);
};
MATCH_FUNC(0x487740)
bool S487740::Set_487740(int a, int b, unsigned char c)
{
    field_4 = a;
    field_8 = b;
    field_18 = c;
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

// sub_487860 (VA 0x487860) - member: appends the arg to the pointer array at
// +0x14 using the count at +0xc.
class S487860 {
public:
    char pad_00[0xc];
    int count_c;
    char pad_10[0x14 - 0x10];
    int* arr_14;
    void M_487860(int v);
};

MATCH_FUNC(0x487860)
void S487860::M_487860(int v)
{
    arr_14[count_c] = v;
    count_c++;
}

// 0x487880 — chained buffer node: free the buffer at +0, delete the next
// node (+4) the same way, free this when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class S487880 {
public:
    void* buf;                    // +0x00
    S487880* next;                // +0x04
    S487880* D_487880(int flags);
};
MATCH_FUNC(0x487880)
S487880* S487880::D_487880(int flags)
{
    sub_5F90B0(buf);
    if (next)
        next->D_487880(1);
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
