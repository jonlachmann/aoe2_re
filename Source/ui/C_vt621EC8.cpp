// C_vt621EC8 — a doubly linked list of owned polymorphic objects (vtable
// 0x621EC8): head +0x04, short count +0x08, iteration cursor +0x0C; nodes
// {data, next, prev} from calloc. Init 0x499CA0 and Find 0x499E40 are
// matched below on the S499CA0 / S499E40 views.
#include "Function.hpp"

extern void* __cdecl sub_5F8FF0(unsigned int n, int size);  // calloc
extern void __cdecl sub_5F90B0(void* p);                    // free

class TListItem {
public:
    virtual ~TListItem();
};

struct TListNode {
    TListItem* data_0;                    // +0x00
    TListNode* next_4;                    // +0x04
    TListNode* prev_8;                    // +0x08
};

class C_vt621EC8 {
public:
    void* vtbl_0;                         // +0x00
    TListNode* head_4;                    // +0x04
    short count_8;                        // +0x08
    char pad_0A[2];
    TListNode* cur_C;                     // +0x0C

    void Dtor_499CC0();
    void DeleteAll_499D10();
    void FreeNodes_499D50();
    TListNode* AddHead_499D90(TListItem* data);
    void Remove_499DD0(TListItem* data, TListNode* node);
    void MoveAfter_49A0E0(TListItem* data, int index);
};

class S499CA0 {
public:
    void* vtbl_0;
    int field_4;
    unsigned short field_8;
    int field_c;
    S499CA0* Init_499CA0();
};

MATCH_FUNC(0x499CA0)
S499CA0* S499CA0::Init_499CA0()
{
    vtbl_0 = (void*)0x621ec8;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    return this;
}

// 0x499CC0 — destructor: delete every item, then free the node chain (the
// original frees each node's successor, never the head node), count = 0.
MATCH_FUNC(0x499CC0)
void C_vt621EC8::Dtor_499CC0()
{
    vtbl_0 = (void*)0x621ec8;
    TListNode* n = head_4;
    while (n) {
        TListNode* next = n->next_4;
        delete n->data_0;
        n = next;
    }
    while (head_4) {
        TListNode* next = head_4->next_4;
        sub_5F90B0(next);
        head_4 = next;
    }
    count_8 = 0;
}

// 0x499D10 — delete every item (the nodes are not freed) and empty the list.
MATCH_FUNC(0x499D10)
void C_vt621EC8::DeleteAll_499D10()
{
    TListNode* n = head_4;
    while (n) {
        TListNode* next = n->next_4;
        delete n->data_0;
        n = next;
    }
    head_4 = 0;
    count_8 = 0;
    cur_C = 0;
}

// 0x499D50 — free every node (the items are kept) and empty the list.
MATCH_FUNC(0x499D50)
void C_vt621EC8::FreeNodes_499D50()
{
    TListNode* n = head_4;
    while (n) {
        TListNode* next = n->next_4;
        sub_5F90B0(n);
        n = next;
    }
    head_4 = 0;
    count_8 = 0;
    cur_C = 0;
}

// 0x499D90 — push an item at the head.
MATCH_FUNC(0x499D90)
TListNode* C_vt621EC8::AddHead_499D90(TListItem* data)
{
    TListNode* n = (TListNode*)sub_5F8FF0(1, sizeof(TListNode) + 4);
    if (n == 0)
        return 0;
    n->next_4 = head_4;
    n->prev_8 = 0;
    if (head_4)
        head_4->prev_8 = n;
    n->data_0 = data;
    count_8++;
    head_4 = n;
    return n;
}

// 0x499DD0 — unlink and free a node (given, or found by its item); the
// cursor steps past it.
MATCH_FUNC(0x499DD0)
void C_vt621EC8::Remove_499DD0(TListItem* data, TListNode* node)
{
    TListNode* n = head_4;
    if (n == 0)
        return;
    if (node == 0) {
        while (n->data_0 != data) {
            n = n->next_4;
            if (n == 0)
                return;
        }
    } else
        n = node;
    if (n == cur_C)
        cur_C = n->next_4;
    if (n->prev_8)
        n->prev_8->next_4 = n->next_4;
    else
        head_4 = n->next_4;
    if (n->next_4)
        n->next_4->prev_8 = n->prev_8;
    sub_5F90B0(n);
    count_8--;
}

class S499E40Value {
public:
    char pad_00[4];
    int field_4;
};

class S499E40Node {
public:
    S499E40Value* field_0;
    S499E40Node* field_4;
};

class S499E40 {
public:
    char pad_00[4];
    S499E40Node* field_4;
    S499E40Value* Find_499E40(int key);
};

MATCH_FUNC(0x499E40)
S499E40Value* S499E40::Find_499E40(int key)
{
    S499E40Node* n = field_4;
    while (n != 0) {
        if (n->field_0 != 0 && n->field_0->field_4 == key)
            return n->field_0;
        n = n->field_4;
    }
    return 0;
}

// 0x49A0E0 — move the item's node to just after the node at position index.
MATCH_FUNC(0x49A0E0)
void C_vt621EC8::MoveAfter_49A0E0(TListItem* data, int index)
{
    TListNode* found = 0;
    TListNode* at = 0;
    int i = 0;
    for (TListNode* n = head_4; n; n = n->next_4, i++) {
        if (found && at)
            break;
        if (n->data_0 == data)
            found = n;
        if (i == index)
            at = n;
    }
    if (found == 0 || at == 0 || found == at)
        return;
    if (found->next_4)
        found->next_4->prev_8 = found->prev_8;
    if (found->prev_8)
        found->prev_8->next_4 = found->next_4;
    else
        head_4 = found->next_4;
    if (at->next_4)
        at->next_4->prev_8 = found;
    found->next_4 = at->next_4;
    found->prev_8 = at;
    at->next_4 = found;
}
