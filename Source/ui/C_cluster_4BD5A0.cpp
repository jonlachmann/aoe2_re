#include "C_cluster_4BD5A0.hpp"


// 0x4BD560 — walk the +0xF8 node chain for index a1 and return its +0x04 slot
// value; when absent, clear the first byte of the 0x73E354 fallback and return
// its address.
extern char g_73e354[];
struct T4BD560Node {
    int field_00;
    int field_04;                 // +0x04 returned slot
    char pad_08[0x24 - 0x08];
    T4BD560Node* next;            // +0x24
};
class S4BD560 {
public:
    char pad_00[0xf8];
    T4BD560Node* field_f8;        // +0xF8 node chain
    int M_4BD560(int a1);
};

MATCH_FUNC(0x4BD560)
int S4BD560::M_4BD560(int a1)
{
    int i = 0;
    for (T4BD560Node* n = field_f8; n; n = n->next, i++)
        if (i == a1)
            return n->field_04;
    g_73e354[0] = 0;
    return (int)g_73e354;
}

// 0x4BD5A0 — sign-extend the word at +0x104 and pass it to 0x4BD5B0.
extern int __stdcall sub_4BD5B0(int a1);
#include "ui/S4BD5A0.hpp"
MATCH_FUNC(0x4BD5A0)
int S4BD5A0::M_4BD5A0()
{
    return sub_4BD5B0(*(__int16*)((char*)this + 0x104));
}

MATCH_FUNC(0x4BD5B0)
int C_cluster_4BD5A0::M_4BD5B0(int idx)
{
    int i = 0;
    for (N4BD5B0* n = list_F8; n; n = n->next_24) {
        if (i == idx)
            return n->value_8;
        i++;
    }
    return -1;
}

// 0x4BD5E0 — jump through the vtable slot at +0x120.
struct VT4BD5E0 {
    char pad_00[0x120];
    void (__stdcall *slot_120)();
};
#include "ui/S4BD5E0.hpp"
MATCH_FUNC(0x4BD5E0)
void S4BD5E0::M_4BD5E0()
{
    ((VT4BD5E0*)*(void**)this)->slot_120();
}

