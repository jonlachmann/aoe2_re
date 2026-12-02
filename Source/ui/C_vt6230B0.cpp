#include "C_vt6230B0.hpp"

// Callee identities for the rectangle layout: the origin setter is the matched
// 4A0630 on the screen-options base, and the rectangle fixup is the matched
// 4B8A80 on the picture shape this object shares.
class C_TRIBE_Screen_Options {
public:
    void M_4A0630(int a1, int a2, int a3, int a4);
};
class C_pnl_pic {
public:
    void M_4B8A80();
};

// 0x4B8910 — recompute the scrollbar rectangles after forwarding the four
// origin/size words to 4A0630. Mode +0x1B8 == 1 lays the vertical arrangement
// (origin +0x10/+0x18, extent +0x0C/+0x14) across +0x128..+0x1B4; any other mode
// lays the horizontal arrangement, then runs the matched 4B8A80 (void: the
// original tail-calls it in both branches and returns nothing). The statement
// order inside each branch was found by search against VC6's scheduler.
MATCH_FUNC(0x4B8910)
void C_vt6230B0::Hook_4B8910(int a2, int a3, int a4, int a5)
{
    ((C_TRIBE_Screen_Options*)this)->M_4A0630(a2, a3, a4, a5);
    if (field_1b8 == 1)
    {
        int v6 = field_10;
        int v8 = v6 + 2;
        int v7 = field_18;
        int v9 = v7 + v6 - 5;
        int v10 = field_c;
        int v12 = v10 + 2;
        field_174 = v9;
        int v11 = field_14 - v7;
        field_168 = v12;
        int v13 = v10 + v11 + 2;
        int v14 = v12 + v7 - 5;
        field_16c = v8;
        field_170 = v14;
        field_178 = v13;
        field_184 = v9;
        field_17c = v8;
        field_180 = v13 + v7 - 5;
        field_194 = v9;
        field_1a4 = v9;
        field_1b4 = v9;
        field_18c = v8;
        field_19c = v8;
        field_1ac = v8;
        field_13c = v14 + 1;
        field_140 = v13 - v7 + 4;
        field_138 = v14 + 1;
    }
    else
    {
        int v17 = field_10;
        int v19 = field_c + 2;
        field_168 = v19;
        int v20 = v17 + 2;
        int v16 = field_14;
        int v23 = v16 + v19 - 5;
        field_16c = v20;
        int v18 = field_18 - v16;
        field_170 = v23;
        field_178 = v19;
        int v21 = v17 + v18 + 2;
        int v22 = v16 + v20 - 5;
        field_188 = v19;
        field_174 = v22;
        field_180 = v23;
        field_17c = v21;
        field_184 = v21 + v16 - 5;
        field_198 = v19;
        field_1a8 = v19;
        field_190 = v23;
        field_1a0 = v23;
        field_1b0 = v23;
        field_12c = v22 + 1;
        field_128 = v22 + 1;
        field_130 = v21 - v16 + 4;
    }
    ((C_pnl_pic*)this)->M_4B8A80();
}

MATCH_FUNC(0x4B9D20)
C_vt6230B0* C_vt6230B0::Init_4B9D20()
{
    this->Hook_4B8730();
    field_1c8 = 1;
    field_1cc = 0;
    *(void**)this = (void*)0x6230b0;
    return this;
}


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

// 0x4B9F60 — tail-call forwarder to 0x4B9600.
extern void sub_4B9600();

// 0x4B9D70 — install the vtable at 0x6230B0 and forward to 0x4B88A0.
class T4B88A0 {
public:
    void Other_4B88A0();
};
class S4B9D70 {
public:
    void M_4B9D70();
};

class Td4b9d70 {
public:
    void Other_4b9d70();
};
class Sd4B9D50 {
public:
    Sd4B9D50* D_4B9D50(int flags);
};
MATCH_FUNC(0x4B9D50)
Sd4B9D50* Sd4B9D50::D_4B9D50(int flags)
{
    ((Td4b9d70*)this)->Other_4b9d70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4B9D70)
void S4B9D70::M_4B9D70()
{
    *(void**)this = (void*)0x6230B0;
    ((T4B88A0*)this)->Other_4B88A0();
}
MATCH_FUNC(0x4B9F60)
void __cdecl sub_4B9F60()
{
    sub_4B9600();
}

MATCH_FUNC(0x4B9E00)
void C_vt6230B0::slot03_4B9E00(int a1, int a2, int a3, int a4)
{
    this->Hook_4B8910(a1, a2, a3, a4);
}
