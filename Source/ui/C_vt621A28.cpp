#include "C_vt621A28.hpp"

// Vtable view for the slot +0x284 call.
class C_vt621A28_VT {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9)
    V4(10) V4(11) V4(12) V4(13) V4(14) V4(15) V4(16) V4(17) V4(18) V4(19)
    V4(20) V4(21) V4(22) V4(23) V4(24) V4(25) V4(26) V4(27) V4(28) V4(29)
    V4(30) V4(31) V4(32) V4(33) V4(34) V4(35) V4(36) V4(37) V4(38) V4(39)
#undef V4
    virtual void v_280();
    virtual void Notify_284(void* p);
};


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td48c1f0 {
public:
    void Other_48c1f0();
};
class Sd48C090 {
public:
    Sd48C090* D_48C090(int flags);
};
MATCH_FUNC(0x48C090)
Sd48C090* Sd48C090::D_48C090(int flags)
{
    ((Td48c1f0*)this)->Other_48c1f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x48D490 — slot +0x24 update: step the mover by the frame time, take its
// speed, fire the arrival notification once, then the base update 0x41A2C0.
MATCH_FUNC(0x48D490)
unsigned char C_vt621A28::Update_48D490()
{
    if (mover_110 != 0) {
        mover_110->Step_4A68C0(this, outer_0c->clock_8c->Get_5EB2F0());
        speed_a4 = mover_110->vel.Magnitude();
        if (arrived_118 == 1) {
            ((C_vt621A28_VT*)this)->Notify_284(block_11c);
            arrived_118 = 0;
            count_128++;
        } else {
            count_128 = 0;
        }
    } else {
        speed_a4 = 0;
    }
    return Update_41A2C0();
}
