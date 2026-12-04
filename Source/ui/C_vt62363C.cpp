// C_vt62363C — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4bf2a0 {
public:
    void Other_4bf2a0();
};
class Sd4BF280 {
public:
    Sd4BF280* D_4BF280(int flags);
};
MATCH_FUNC(0x4BF280)
Sd4BF280* Sd4BF280::D_4BF280(int flags)
{
    ((Td4bf2a0*)this)->Other_4bf2a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4BF410 — prepend a1 to the +0x08 singly-linked list.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

class S4BF410Node {
public:
    int value_00;                 // +0
    S4BF410Node* next_04;         // +4
};

class TVt4BF2A0 {
public:
    virtual void slot_00(int a1);
};

class T4BF610Line {
public:
    int M_47D9E0();
    int M_47D9F0();
    int M_47DA00();
};

class S4BF410 {
public:
    char pad_00[4];
    S4BF410* f_04;                 // +4
    S4BF410Node* head_08;          // +8
    int f_0c;                      // +0xC
    int f_10;                      // +0x10
    int f_14;                      // +0x14
    int f_18;                      // +0x18
    int f_1c;                      // +0x1C
    int f_20;                      // +0x20
    char pad_24[0x28 - 0x24];
    void* f_28;                   // +0x28
    void* f_2c;                   // +0x2C
    void* f_30;                   // +0x30
    void* f_34;                   // +0x34

    char Push_4BF410(int* a1);
    char Remove_4BF450(int* a1);
    void D_4BF2A0();
    void Clear_4BF590();
    void Walk_4BF5F0();
    void Init_4BF610(int a1);
};

// 0x4BF2A0 — clear the literal vtable 0x62363C, destroy every +0x08 list
// payload through its virtual slot +0, then unregister from the +0x04 owner
// (freeing the pools) or just clear the pools.
MATCH_FUNC(0x4BF2A0)
void S4BF410::D_4BF2A0()
{
    S4BF410Node* n = this->head_08;
    *(int*)this = 0x62363c;
    while (n)
    {
        TVt4BF2A0* p = (TVt4BF2A0*)n->value_00;
        if (p)
            p->slot_00(1);
        n = this->head_08;
    }
    if (!this->f_04)
    {
        this->Clear_4BF590();
        this->f_0c = 0;
        this->f_10 = 0;
        this->f_14 = 0;
        this->f_18 = 0;
        return;
    }
    this->f_04->Remove_4BF450((int*)this);
    this->f_28 = 0;
    this->f_2c = 0;
    this->f_30 = 0;
    this->f_34 = 0;
    this->f_0c = 0;
    this->f_10 = 0;
    this->f_14 = 0;
    this->f_18 = 0;
}

MATCH_FUNC(0x4BF410)
char S4BF410::Push_4BF410(int* a1)
{
    if (!a1)
        return 0;
    S4BF410Node* node = (S4BF410Node*)sub_5F8FF0(1, 8);
    node->next_04 = this->head_08;
    node->value_00 = (int)a1;
    this->head_08 = node;
    return 1;
}

// 0x4BF450 — unlink the node whose +0 value equals a1 and free it.
// WIP (57 bytes exact): only the pointer-walk register assignment is rotated —
// original keeps cur in ecx and the node** link in eax, ours the reverse. Tried
// pp/cur vs cur/pp declaration order and *pp uses; rotation persists.
WIP_FUNC(0x4BF450)
char S4BF410::Remove_4BF450(int* a1)
{
    S4BF410Node* gone = 0;
    S4BF410Node* n = this->head_08;
    if (n)
    {
        if (n->value_00 == (int)a1)
        {
            gone = n;
            n = gone->next_04;
            this->head_08 = n;
        }
        else
        {
            S4BF410Node** pp = &n->next_04;
            S4BF410Node* cur = n->next_04;
            if (!cur)
                return 0;
            while (cur)
            {
                if (cur->value_00 == (int)a1)
                {
                    gone = cur;
                    cur = gone->next_04;
                    *pp = cur;
                }
                pp = &(*pp)->next_04;
                cur = *pp;
            }
        }
    }
    if (gone)
    {
        sub_5F90B0(gone);
        return 1;
    }
    return 0;
}

// 0x4BF590 — free and zero the four pooled pointers at +0x28..+0x34.
MATCH_FUNC(0x4BF590)
void S4BF410::Clear_4BF590()
{
    if (this->f_28)
        sub_5F90B0(this->f_28);
    this->f_28 = 0;
    if (this->f_2c)
        sub_5F90B0(this->f_2c);
    this->f_2c = 0;
    if (this->f_30)
        sub_5F90B0(this->f_30);
    this->f_30 = 0;
    if (this->f_34)
        sub_5F90B0(this->f_34);
    this->f_34 = 0;
}

// 0x4BF5F0 — for each +0x08 list payload, re-init it with this +0x0C argument.
MATCH_FUNC(0x4BF5F0)
void S4BF410::Walk_4BF5F0()
{
    S4BF410Node* n = this->head_08;
    while (n)
    {
        ((S4BF410*)n->value_00)->Init_4BF610(this->f_0c);
        n = n->next_04;
    }
}

// 0x4BF610 — store a1 at +0x0C, derive the +0x10/+0x14/+0x18 pointers through
// the a1 line slot getters, derive +0x1C/+0x20 (each pointer - 1), then walk.
MATCH_FUNC(0x4BF610)
void S4BF410::Init_4BF610(int a1)
{
    this->f_0c = a1;
    if (a1)
    {
        this->f_10 = ((T4BF610Line*)a1)->M_47D9E0();
        this->f_14 = ((T4BF610Line*)this->f_0c)->M_47D9F0();
        this->f_18 = ((T4BF610Line*)this->f_0c)->M_47DA00();
        this->f_1c = this->f_14 - 1;
        this->f_20 = this->f_18 - 1;
    }
    else
    {
        this->f_10 = 0;
        this->f_14 = 0;
        this->f_18 = 0;
        this->f_1c = 0;
        this->f_20 = 0;
    }
    this->Walk_4BF5F0();
}
