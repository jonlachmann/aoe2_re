// C_cluster_52C740 — string-keyed chained hash table (no vtable): +0x00 bucket
// count, +0x04 bucket array. A node is {next, malloc'd key copy, 4-byte value}.
#include "Function.hpp"
#include <string.h>

extern void* __cdecl sub_5F8F80(int size);                // malloc

struct T52C740Value {
    char field_00;                // +0x00 kind (part of the identity)
    char pad_01;
    short field_02;               // +0x02
};

struct T52C740Node {
    T52C740Node* next;            // +0x00
    char* key;                    // +0x04
    T52C740Value value;           // +0x08
};

class C_cluster_52C740 {
public:
    unsigned int field_00;        // +0x00 bucket count
    T52C740Node** field_04;       // +0x04 buckets

    C_cluster_52C740* Init_52C6B0(int n);
    void Free_52C6F0();
    int Hash_52C740(const char* key);
    T52C740Value* Find_52C7B0(const char* key, T52C740Value* v);
    T52C740Value* Get_52C8C0(const char* key, char kind);
};

// 0x52C6B0 — ctor: n empty buckets.
MATCH_FUNC(0x52C6B0)
C_cluster_52C740* C_cluster_52C740::Init_52C6B0(int n)
{
    field_00 = n;
    field_04 = (T52C740Node**)operator new(n * 4);
    for (int i = 0; i < (int)field_00; i++)
        field_04[i] = 0;
    return this;
}

// 0x52C6F0 — dtor: free every node and its key copy, then the buckets.
extern void __cdecl sub_5F90B0(void* p);                  // free
MATCH_FUNC(0x52C6F0)
void C_cluster_52C740::Free_52C6F0()
{
    for (int i = 0; i < (int)field_00; i++)
    {
        T52C740Node* n = field_04[i];
        while (n)
        {
            T52C740Node* next = n->next;
            sub_5F90B0(n->key);
            sub_5F90B0(n);
            n = next;
        }
    }
    sub_5F90B0(field_04);
}

// 0x52C740 — bucket of `key`: sum of its whole dwords plus the zero-padded
// tail dword, mod the bucket count. The pointer bump goes before the add
// (found by Scripts/permute.py; with `sum += v` first VC6 counts down edx).
MATCH_FUNC(0x52C740)
int C_cluster_52C740::Hash_52C740(const char* key)
{
    unsigned len = 0;
    while (key[len] != 0)
        len++;
    int n = len >> 2;
    unsigned sum = 0;
    for (int i = n; i > 0; i--) {
        int v = *(const int*)key;
        key += 4;
        sum += v;
    }
    int tail = 0;
    char* p = (char*)&tail;
    while (*key)
        *p++ = *key++;
    int r = (sum + tail) % field_00;
    if (r < 0)
        r = -r;
    return r;
}

// 0x52C7B0 — find the node whose key equals `key` and whose value kind equals
// v->field_00; append a new node (key copied, value *v) when there is none.
// Returns the node's value.
MATCH_FUNC(0x52C7B0)
T52C740Value* C_cluster_52C740::Find_52C7B0(const char* key, T52C740Value* v)
{
    int h = Hash_52C740(key);
    T52C740Node* prev = 0;
    T52C740Node* n;
    for (n = field_04[h]; n; n = n->next) {
        if (strcmp(key, n->key) == 0 && n->value.field_00 == v->field_00)
            return &n->value;
        prev = n;
    }
    n = new T52C740Node;
    n->next = 0;
    n->key = (char*)sub_5F8F80(strlen(key) + 1);
    n->value = *v;
    strcpy(n->key, key);
    if (!prev)
        field_04[h] = n;
    else
        prev->next = n;
    return &n->value;
}

// 0x52C8C0 — the value stored under (`key`, `kind`), or 0.
MATCH_FUNC(0x52C8C0)
T52C740Value* C_cluster_52C740::Get_52C8C0(const char* key, char kind)
{
    int h = Hash_52C740(key);
    for (T52C740Node* n = field_04[h]; n; n = n->next)
        if (strcmp(key, n->key) == 0 && n->value.field_00 == kind)
            return &n->value;
    return 0;
}
