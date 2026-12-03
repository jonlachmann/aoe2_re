// C_vt621ECC — growable pointer array (vtable 0x621ECC): items +0x04, count
// +0x08, capacity +0x0C, grow step +0x10, locked flag +0x14. Each item keeps
// a back-pointer to its slot at +0x58 (refreshed on swap-remove). The
// per-item virtual call 0x49A670 is matched in free_ui.cpp (S49A670).
#include "Function.hpp"

extern void* __cdecl sub_5F8F60(int n);                     // operator new / malloc

struct TArrItem {
    char pad_00[0x58];
    TArrItem** slot_58;                   // +0x58 back-pointer into the array
};

class C_vt621ECC {
public:
    void* vtbl_0;                         // +0x00
    TArrItem** items_4;                   // +0x04
    int count_8;                          // +0x08
    int cap_C;                            // +0x0C
    int grow_10;                          // +0x10
    unsigned char locked_14;              // +0x14

    C_vt621ECC* Ctor_49A160(int cap, int grow);
    TArrItem** Add_49A260(TArrItem* p);
    void Grow_49A290();
    void Remove_49A310(TArrItem* p, TArrItem** slot);
};

// 0x49A160 — constructor: cap slots, grow step.
MATCH_FUNC(0x49A160)
C_vt621ECC* C_vt621ECC::Ctor_49A160(int cap, int grow)
{
    vtbl_0 = (void*)0x621ecc;
    cap_C = cap;
    grow_10 = grow;
    items_4 = (TArrItem**)sub_5F8F60(cap * 4);
    count_8 = 0;
    locked_14 = 0;
    return this;
}

// 0x49A260 — append (growing when full); returns the item's slot.
MATCH_FUNC(0x49A260)
TArrItem** C_vt621ECC::Add_49A260(TArrItem* p)
{
    if (count_8 == cap_C)
        Grow_49A290();
    TArrItem** s = &items_4[count_8];
    *s = p;
    count_8++;
    return s;
}

// 0x49A310 — swap-remove an item, by its slot when given, else by search;
// does nothing while locked.
MATCH_FUNC(0x49A310)
void C_vt621ECC::Remove_49A310(TArrItem* p, TArrItem** slot)
{
    if (locked_14)
        return;
    if (slot) {
        int i = slot - items_4;
        if (i < --count_8) {
            items_4[i] = items_4[count_8];
            items_4[i]->slot_58 = &items_4[i];
        }
        return;
    }
    for (int i = 0; i < count_8; i++) {
        if (items_4[i] == p) {
            if (i < --count_8) {
                items_4[i] = items_4[count_8];
                items_4[i]->slot_58 = &items_4[i];
            }
            return;
        }
    }
}
