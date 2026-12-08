#include "C_vt62B450.hpp"


// 0x59B830 — the other 1-arg vtable-0x62B450 constructor: base init 497DA0,
// literal vtable store, then +0x29 = 1; returns this.
MATCH_FUNC(0x59B830)
C_vt62B450* C_vt62B450::Init_59B830(int a1)
{
    ((T497E90*)this)->Init_497DA0(a1);
    *(int*)((char*)this) = 0x62b450;
    *(unsigned char*)((char*)this + 0x29) = 1;
    return this;
}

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

// 0x59BA00 — text-read factory override: types 0x46/0x50/0x0F get the
// read ctors 597AB0/596220/599030 stored at objs_1c[idx]; anything else goes
// to the base 0x498350.
class TRead59BA00Base {
public:
    void Read_498350(int a1, unsigned char type, int a3, int a4, short idx);
};
class TR597AB0 : public TObj59B8A0 { public: TR597AB0(int, int, int, short, int); char p_[0x1b8 - 4]; };
class TR596220 : public TObj59B8A0 { public: TR596220(int, int, int, short, int); char p_[0x214 - 4]; };
class TR599030 : public TObj59B8A0 { public: TR599030(int, int, int, short, int); char p_[0xc4 - 4]; };
MATCH_FUNC(0x59BA00)
void C_vt62B450::Read_59BA00(int a1, unsigned char type, int a3, int a4, short idx)
{
#ifndef MATCHED_NATIVE
    switch (type) {
    case 0x46:
        objs_1c[idx] = new TR597AB0(a1, a3, a4, idx, 1);
        break;
    case 0x50:
        objs_1c[idx] = new TR596220(a1, a3, a4, idx, 1);
        break;
    case 0x0f:
        objs_1c[idx] = new TR599030(a1, a3, a4, idx, 1);
        break;
    default:
        ((TRead59BA00Base*)this)->Read_498350(a1, type, a3, a4, idx);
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

// 0x59BB90 — vtable 0x62B4E8 factory override (void: the ctors register the
// new objects themselves): type 0x46 builds a 0x1AC
// object (ctor 532DE0), 0x50 a 0x258 object (ctor 52CD90), anything else goes
// to the base 0x49A3A0.
#ifndef MATCHED_NATIVE
class TMk532DE0 { public: TMk532DE0(int, int, int); char p_[0x1ac]; };
class TMk52CD90 { public: TMk52CD90(int, int, int); char p_[0x258]; };
class Sc59BB90 {
public:
    void Base_49A3A0(unsigned char type, int a2, int a3);
    void Make_59BB90(unsigned char type, int a2, int a3);
};
MATCH_FUNC(0x59BB90)
void Sc59BB90::Make_59BB90(unsigned char type, int a2, int a3)
{
    switch (type) {
    case 0x46:
        new TMk532DE0(a2, a3, 1);
        break;
    case 0x50:
        new TMk52CD90(a2, a3, 1);
        break;
    default:
        Base_49A3A0(type, a2, a3);
        break;
    }
}
#endif
