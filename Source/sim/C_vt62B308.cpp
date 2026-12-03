#include "C_vt62B308.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5995b0 {
public:
    void Other_5995b0();
};
class Sd599550 {
public:
    Sd599550* D_599550(int flags);
};
MATCH_FUNC(0x599550)
Sd599550* Sd599550::D_599550(int flags)
{
    ((Td5995b0*)this)->Other_5995b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5995C0)
void C_vt62B308::M_5995C0()
{
    ((T47BED0*)this)->Init_47BED0();
}

MATCH_FUNC(0x5995B0)
void C_vt62B308::Init_5995B0()
{
    *(int*)((char*)this) = 0x62b308;
    ((T47BC70*)this)->Init_47BC70();
}

// 0x599820 — build the 0x5720-byte C_vt4CA000 object (ctor 4CA000 with a1) and
// store it at +0x8EE4.
#ifndef MATCHED_NATIVE
class TNew599820 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599820(int a1);
};
MATCH_FUNC(0x599820)
void C_vt62B308::Vt_599820(int a1)
{
    *(void**)((char*)this + 0x8ee4) = (void*)new TNew599820(a1);
}

// 0x599880 — build the 0x5720-byte C_vt4C9FA0 object (ctor 4C9FA0 with the
// arguments pushed a1,a4,a3,a2) and store it at +0x8EE4.
class TNew599880 {
public:
    char pad_00[0x5720];          // guest object size 0x5720
    TNew599880(int p2, int p3, int p4, int p1);
};
MATCH_FUNC(0x599880)
void C_vt62B308::Vt_599880(int p1, int p2, int p3, int p4)
{
    *(void**)((char*)this + 0x8ee4) = (void*)new TNew599880(p2, p3, p4, p1);
}
#endif