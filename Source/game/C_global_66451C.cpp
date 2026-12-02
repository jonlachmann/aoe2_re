#include "C_global_66451C.hpp"

MATCH_FUNC(0x42FD20)
void C_global_66451C::Init_42FD20()
{
    field_17e4 = -1;
    field_1b7c = 0;
    this->Hook_4308C0();
    field_17f8 = 0;
    field_1bb4 = 1;
}

MATCH_FUNC(0x42FD60)
void C_global_66451C::Init_42FD60()
{
    field_1a50 = -1;
    for (int i = 0; i < 10; ++i) {
        array_1a64[i] = 0;
        array_1adc[i] = 0xc800;
        array_1b04[i] = 0xc800;
        array_1b80[i] = 0;
    }
    field_1bac = 0;
    field_1bb8 = 0x100;
}

MATCH_FUNC(0x42FBC0)
int C_global_66451C::Get_42FBC0()
{
    return *(int*)((char*)this + 0x2008);
}

MATCH_FUNC(0x4308C0)
void C_global_66451C::Hook_4308C0()
{
    for (int i = 0; i < 8; ++i)
        ((unsigned char*)this)[0x3860 + i * 0x20c] = 0;
}

MATCH_FUNC(0x432B30)
void C_global_66451C::Set_432B30(int index, int v)
{
    array_267C[index] = v;
}

extern int __cdecl sub_5FDA2B(int a1);                              // _close

class T669558 {
public:
    void M_428470(int a1, int a2);
};

// 0x4316A0 — close the +0x17E4 handle (unless -1), reset through 0x42FD20, then
// dispatch a 12-byte "^3" descriptor through 0x427550 using the +0x1E44 table
// entry selected by 0x42FBC0 (arguments built right-to-left: table id, length,
// buffer, 0, 0, 1). Finally, if +0x10E0 is set, notify through 0x428470 with
// message 0x17AA.
MATCH_FUNC(0x4316A0)
void C_global_66451C::Hook_4316A0()
{
    if (field_17e4 != -1)
    {
        sub_5FDA2B(field_17e4);
        this->Init_42FD20();
        char buf[0xc];
        buf[0] = 0x5e;
        buf[1] = 0x33;
        this->M_427550(array_1e44[this->Get_42FBC0()], buf, 0xc, 0, 0, 1);
    }
    if (field_10e0 != 0)
        ((T669558*)this)->M_428470(0x17aa, field_10e0);
}
