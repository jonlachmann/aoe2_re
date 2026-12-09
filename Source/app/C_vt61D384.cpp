// C_vt61D384 — "ConAI" module (vtable 0x61D384, id 0x3EA): AI module base
// 0x411450 plus two build lists whose sentinels are C_vt61D380 nodes
// (+0xF4 and +0x178).
#include "Function.hpp"
#include "C_vt61D380.hpp"
#include "matched_mem.h"
#include <string.h>

// Build-list node accessors as 0x40C530 calls them (out-of-line getters).
class N40C530 {
public:
    virtual void Delete(int flags);
    float GetX_40A0E0();
    float GetY_40A0F0();
    float GetZ_40A100();
    float GetW_40A110();
    float GetH_40A120();
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    char pad_04[0x6c - 4];
    N40C530* next_6c;             // +0x6C
    N40C530* prev_70;             // +0x70
};

class C_vt61D384 {
public:
    char pad_00[0xf0];
    int count_f0;                 // +0xF0 build-list length
    C_vt61D380 list_f4;           // +0xF4 sentinel (links at +0x160/+0x164)
    int count_174;                // +0x174 second build-list length
    C_vt61D380 list_178;          // +0x178 second sentinel (links +0x1E4/+0x1E8)
    char pad_1f8[0x2fc - 0x1f8];
    float off_2fc;                // +0x2FC
    float off_300;                // +0x300
    float off_304;                // +0x304
    int width_308;                // +0x308
    int height_30c;               // +0x30C

    void MoveToFront_40B370(C_vt61D380* n);
    void Shift_40C530(int w, int h, float dx, float dy, float dz);
    void Clear_40C9D0();
    void Clear_40CA20();
    void SetAt_40C720(C_vt61D380* key, int v);
    void Dec_40C880(int a1, int a2, int n);
    void Inc_40C8B0(int a1, int a2, int n);
    N40C530* FindAt_40C980(float x, float y);
    C_vt61D380* Find_40C8E0(int a1, int a2);
    int Take_40C770(C_vt61D380* key, int flag);
    int TakeAt_40C7F0(float x, float y, int flag);
};

// Folded 4-byte getter / setter of +0x0C as the build-list bodies call them.
class N40C770 { public: int Get_47DA00(); void Set_43A090(int v); };

// Unlink `n` and insert it right after the first list's head.
MATCH_FUNC(0x40B370)
void C_vt61D384::MoveToFront_40B370(C_vt61D380* n)
{
    if (n != 0)
    {
        n->prev_70->next_6c = n->next_6c;
        n->next_6c->prev_70 = n->prev_70;
        C_vt61D380* h = this->list_f4.next_6c;
        n->prev_70 = h;
        n->next_6c = h->next_6c;
        n->next_6c->prev_70 = n;
        h->next_6c = n;
    }
}

// New map size and origin shift: move every planned building by (dx, dy, dz)
// and drop the ones whose footprint leaves the map; bad sizes clear the list.
MATCH_FUNC(0x40C530)
void C_vt61D384::Shift_40C530(int w, int h, float dx, float dy, float dz)
{
    width_308 = w;
    height_30c = h;
    off_2fc = dx;
    off_300 = dy;
    off_304 = dz;
    if (dx > 0.0 && dy > 0.0 && w > dx && h > dy) {
        N40C530* n = (N40C530*)list_f4.next_6c;
        while (n != (N40C530*)&list_f4) {
            if (n == 0)
                break;
            n->SetX_40A150(n->GetX_40A0E0() + dx);
            n->SetY_40A160(n->GetY_40A0F0() + dy);
            n->SetZ_40A170(n->GetZ_40A100() + dz);
            if (n->GetX_40A0E0() - n->GetW_40A110() * 0.5f < 0.0f ||
                n->GetY_40A0F0() - n->GetH_40A120() * 0.5f < 0.0f ||
                n->GetW_40A110() * 0.5f + n->GetX_40A0E0() > width_308 - 1 ||
                n->GetH_40A120() * 0.5f + n->GetY_40A0F0() > height_30c - 1) {
                count_f0--;
                N40C530* next = n->next_6c;
                n->prev_70->next_6c = n->next_6c;
                n->next_6c->prev_70 = n->prev_70;
                n->Delete(1);
                n = next;
            } else
                n = n->next_6c;
        }
        return;
    }
    Clear_40C9D0();
}

#ifndef MATCHED_NATIVE
int SamePos_40B600(const C_vt61D380* a, const C_vt61D380* b);

// 0x40C720 — slot: set +0x78 of the first-list node at key's position.
MATCH_FUNC(0x40C720)
void C_vt61D384::SetAt_40C720(C_vt61D380* key, int v)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B660(v);
            return;
        }
    }
}

// 0x40C770 / 0x40C7F0 — take the first-list node matching key (or at x,y):
// clear its +0x74/+0x78, return its +0x0C value after setting it to -1, and
// count +0x7C down when flag == 1; -1 when none matches.
MATCH_FUNC(0x40C770)
int C_vt61D384::Take_40C770(C_vt61D380* key, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->Get_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}

MATCH_FUNC(0x40C7F0)
int C_vt61D384::TakeAt_40C7F0(float x, float y, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (n->Get_40A0E0() == x && n->Get_40A0F0() == y) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->Get_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}

// 0x40C880 / 0x40C8B0 — slots: count the 0x40C8E0 node's +0x7C down / up n times.
MATCH_FUNC(0x40C880)
void C_vt61D384::Dec_40C880(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->M_40B680();
}

MATCH_FUNC(0x40C8B0)
void C_vt61D384::Inc_40C8B0(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->Inc_40B670();
}

// 0x40C8E0 — node at (x, y) (float bits passed as ints) in the first list,
// else in the second; 0 when none.
MATCH_FUNC(0x40C8E0)
C_vt61D380* C_vt61D384::Find_40C8E0(int a1, int a2)
{
    C_vt61D380* n;
    for (n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    for (n = list_178.next_6c; n != &list_178 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    return 0;
}
#endif

// 0x40C980 — second-list node at (x, y), else 0.
MATCH_FUNC(0x40C980)
N40C530* C_vt61D384::FindAt_40C980(float x, float y)
{
    for (N40C530* n = (N40C530*)list_178.next_6c; n != (N40C530*)&list_178 && n; n = n->next_6c)
        if (n->GetX_40A0E0() == x && n->GetY_40A0F0() == y)
            return n;
    return 0;
}

// 0x40C9D0 / 0x40CA20 — drop every node of the first (sentinel at +0xF4) or
// second (+0x178) build list through its virtual slot-0 delete(1), then reset
// the sentinel links and the matching length. The second body only runs when
// its +0x174 count is nonzero.
MATCH_FUNC(0x40C9D0)
void C_vt61D384::Clear_40C9D0()
{
    N40C530* n = (N40C530*)list_f4.next_6c;
    while (n != (N40C530*)&list_f4) {
        if (n == 0)
            break;
        N40C530* next = n->next_6c;
        n->Delete(1);
        n = next;
    }
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    count_f0 = 0;
}

MATCH_FUNC(0x40CA20)
void C_vt61D384::Clear_40CA20()
{
    if (count_174 != 0) {
        N40C530* n = (N40C530*)list_178.next_6c;
        while (n != (N40C530*)&list_178) {
            if (n == 0)
                break;
            N40C530* next = n->next_6c;
            n->Delete(1);
            n = next;
        }
        list_178.next_6c = &list_178;
        list_178.prev_70 = &list_178;
        count_174 = 0;
    }
}

#ifndef MATCHED_NATIVE
class B40B6B0 {
public:
    B40B6B0(char* name, int id, int player, int a4);   // 0x411450
    ~B40B6B0();
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class N40B6B0 {
public:
    N40B6B0();                    // 0x40B4F0
    ~N40B6B0();
    char pad_00[0x6c];
    N40B6B0* next_6c;             // +0x6C
    N40B6B0* prev_70;             // +0x70
    char pad_74[0x80 - 0x74];
};
class T_40B6B0 : public B40B6B0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178
    char name_1f8[0x104];         // +0x1F8
    float field_2fc;              // +0x2FC
    float field_300;              // +0x300
    float field_304;              // +0x304
    int field_308;                // +0x308
    int field_30c;                // +0x30C
    int field_310;                // +0x310

    T_40B6B0(int a1, int a2);
};
MATCH_FUNC(0x40B6B0)
T_40B6B0::T_40B6B0(int a1, int a2)
    : B40B6B0((char*)0x64d250, 0x3ea, a2, a1), field_f0(0), field_174(0)
{
    field_2fc = -1.0f;
    field_300 = -1.0f;
    field_304 = -1.0f;
    field_308 = -1;
    field_30c = -1;
    field_310 = 0;
    list_178.next_6c = &list_178;
    list_178.prev_70 = &list_178;
    vtbl_00 = (void*)0x61d384;
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    strcpy(name_1f8, (char*)ADDR(0x662be0));
}
#endif
