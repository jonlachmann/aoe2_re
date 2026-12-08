#include "C_vt62B450.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td59b890 {
public:
    void Other_59b890();
};
class Sd59B850 {
public:
    Sd59B850* D_59B850(int flags);
};
MATCH_FUNC(0x59B850)
Sd59B850* Sd59B850::D_59B850(int flags)
{
    ((Td59b890*)this)->Other_59b890();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x59B890)
void C_vt62B450::Init_59B890()
{
    *(int*)((char*)this) = 0x62b450;
    ((T497F40*)this)->Init_497F40();
}

// 0x59B870 — the 1-arg vtable-0x62B450 constructor: base init 497E90, literal
// vtable store, then +0x29 = 1; returns this.
MATCH_FUNC(0x59B870)
C_vt62B450* C_vt62B450::Init_59B870(int a1)
{
    ((T497E90*)this)->Init_497E90(a1);
    *(int*)((char*)this) = 0x62b450;
    *(unsigned char*)((char*)this + 0x29) = 1;
    return this;
}

// 0x59B8A0 — factory override: types 0x46/0x50/0x0F get their own object
// class stored at objs_1c[idx]; anything else goes to the base 0x498060.
// Case order 0x46 before 0x50 gives the original EH state numbers.
MATCH_FUNC(0x59B8A0)
void C_vt62B450::Make_59B8A0(int a1, unsigned char type, int a3, int a4, short idx)
{
#ifndef MATCHED_NATIVE
    switch (type) {
    case 0x46:
        objs_1c[idx] = new T597A40(a1, a3, a4, 1);
        break;
    case 0x50:
        objs_1c[idx] = new T5961B0(a1, a3, a4, 1);
        break;
    case 0x0f:
        objs_1c[idx] = new T598FB0(a1, a3, a4, 1);
        break;
    default:
        ((T497F40*)this)->Make_498060(a1, type, a3, a4, idx);
        break;
    }
#endif
}

// 0x59BB70 is the constructor of the next class in .rdata (vtable 0x62B4E8,
// right after 0x62B450): kept with this TU (formerly sim/free_sim.cpp).
// 0x59BB70 — two-argument constructor wrapper installing vtable 0x62B4E8.
extern char g_vt_62B4E8;
class Tc49A160 {
public:
    void Other_49A160(int a1, int a2);
};
class Sc59BB70 {
public:
    int vtable_00;
    Sc59BB70* Init_59BB70(int a1, int a2);
};
MATCH_FUNC(0x59BB70)
Sc59BB70* Sc59BB70::Init_59BB70(int a1, int a2)
{
    ((Tc49A160*)this)->Other_49A160(a1, a2);
    *(void**)this = &g_vt_62B4E8;
    return this;
}
