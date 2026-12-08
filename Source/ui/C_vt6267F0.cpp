// C_vt6267F0 — panel_ez screen with vtable 0x6267F0 (87 slots). Deleting dtor
// 0x51C770 (slot 0) runs the dtor body 0x51C810; 0x51CE40 is called by its
// 0x51C990/0x51CA70 methods.
#include "Function.hpp"
#include "ui/C_pnl_lst.hpp"   // 0x51CE40 reads the +0x800 list

extern void __cdecl sub_5F90B0(void* p);

class Td51c810 {
public:
    void Other_51c810();
};
class Sd51C770 {
public:
    Sd51C770* D_51C770(int flags);
};
MATCH_FUNC(0x51C770)
Sd51C770* Sd51C770::D_51C770(int flags)
{
    ((Td51c810*)this)->Other_51c810();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// sub_51CE40 (VA 0x51CE40) - member: field_844 <- M_4BD3E0() of the object at
// +0x800.
class S51CE40 {
public:
    char pad_00[0x800];
    C_pnl_lst* field_800;
    char pad_804[0x844 - 0x804];
    int field_844;
    void M_51CE40();
};

MATCH_FUNC(0x51CE40)
void S51CE40::M_51CE40()
{
    field_844 = field_800->M_4BD3E0();
}


