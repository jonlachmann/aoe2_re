#include "C_vt62B450.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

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
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x59B890)
void C_vt62B450::Init_59B890()
{
    *(int*)((char*)this) = 0x62b450;
    ((T497F40*)this)->Init_497F40();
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
