// S4A68A0 — the unit mover (C_vt621A28_Mover in ui/C_vt621A28.hpp, held at
// C_vt621A28+0x110): six-dword record with the speed at +0x08 and a factor
// at +0x14. Ctor 0x4A68A0, step 0x4A68C0 (called from 0x48D490).
#include "Function.hpp"

class S4A68A0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    S4A68A0* Init_4A68A0();
};

MATCH_FUNC(0x4A68A0)
S4A68A0* S4A68A0::Init_4A68A0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    return this;
}

// 0x4A68C0 — step the mover (the S4A68A0 object, C_vt621A28_Mover in
// ui/C_vt621A28.hpp): take the owner's position (slot +0x23C, a 12-byte vector
// by value), the new speed from slot +0x294 (speed +0x08, +0x14, dt, position),
// keep it at +0x08 and move by speed*dt (slot +0x280).
struct S4A68C0Vec { float x, y, z; };
class S4A68C0Owner {
public:
#define V4_4A68C0(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4_4A68C0(0) V4_4A68C0(1) V4_4A68C0(2) V4_4A68C0(3) V4_4A68C0(4) V4_4A68C0(5)
    V4_4A68C0(6) V4_4A68C0(7) V4_4A68C0(8) V4_4A68C0(9) V4_4A68C0(10) V4_4A68C0(11)
    V4_4A68C0(12) V4_4A68C0(13) V4_4A68C0(14) V4_4A68C0(15) V4_4A68C0(16) V4_4A68C0(17)
    V4_4A68C0(18) V4_4A68C0(19) V4_4A68C0(20) V4_4A68C0(21) V4_4A68C0(22) V4_4A68C0(23)
    V4_4A68C0(24) V4_4A68C0(25) V4_4A68C0(26) V4_4A68C0(27) V4_4A68C0(28) V4_4A68C0(29)
    V4_4A68C0(30) V4_4A68C0(31) V4_4A68C0(32) V4_4A68C0(33) V4_4A68C0(34)
    virtual void v_230(); virtual void v_234(); virtual void v_238();
    virtual S4A68C0Vec Pos_23C();
    V4_4A68C0(36) V4_4A68C0(37) V4_4A68C0(38) V4_4A68C0(39)
    virtual void Move_280(float d);
    virtual void v_284(); virtual void v_288(); virtual void v_28c(); virtual void v_290();
    virtual float Speed_294(float speed, float a, float dt, const S4A68C0Vec& pos);
#undef V4_4A68C0
};
class S4A68C0Mover {
public:
    int field_0;
    int field_4;
    float speed_8;            // +0x08
    int field_c;
    int field_10;
    float field_14;           // +0x14
    int Step_4A68C0(S4A68C0Owner* owner, float dt);
};

MATCH_FUNC(0x4A68C0)
int S4A68C0Mover::Step_4A68C0(S4A68C0Owner* owner, float dt)
{
    if (!owner)
        return 0;
    speed_8 = owner->Speed_294(speed_8, field_14, dt, owner->Pos_23C());
    owner->Move_280(speed_8 * dt);
    return 1;
}
