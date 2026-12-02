#include "C_vt621E20.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td497f40 {
public:
    void Other_497f40();
};
class Sd497E70 {
public:
    Sd497E70* D_497E70(int flags);
};
MATCH_FUNC(0x497E70)
Sd497E70* Sd497E70::D_497E70(int flags)
{
    ((Td497f40*)this)->Other_497f40();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x498060 — base object factory (vtable slot +0x08): builds the object for
// `type` and stores it at objs_1c[idx]; unknown types store nothing.
// Source case order sets the EH state numbers (0x0A..0x19 = states 0..6).
MATCH_FUNC(0x498060)
void C_vt621E20::Make_498060(int a1, unsigned char type, int a3, int a4, short idx)
{
#ifndef MATCHED_NATIVE
    switch (type) {
    case 0x0a:
        objs_1c[idx] = new T477DF0(a1, a3, a4, 1);
        break;
    case 0x14:
        objs_1c[idx] = new T474840(a1, a3, a4, 1);
        break;
    case 0x1e:
        objs_1c[idx] = new T4772F0(a1, a3, a4, 1);
        break;
    case 0x3c:
        objs_1c[idx] = new T476BB0(a1, a3, a4, 1);
        break;
    case 0x28:
        objs_1c[idx] = new T473CD0(a1, a3, a4, 1);
        break;
    case 0x32:
        objs_1c[idx] = new T474D90(a1, a3, a4, 1);
        break;
    case 0x19:
        objs_1c[idx] = new T476770(a1, a3, a4, 1);
        break;
    }
#endif
}
