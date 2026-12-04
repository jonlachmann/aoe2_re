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

class S4BF410 {
public:
    char pad_00[8];
    S4BF410Node* head_08;         // +8
    char pad_0c[0x28 - 0x0c];
    void* f_28;                   // +0x28
    void* f_2c;                   // +0x2C
    void* f_30;                   // +0x30
    void* f_34;                   // +0x34

    char Push_4BF410(int* a1);
    char Remove_4BF450(int* a1);
    void Clear_4BF590();
};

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
