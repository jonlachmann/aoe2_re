// S4A68A0 — bodies of the unit mover C_vt621A28_Mover (ui/C_vt621A28.hpp, held
// at RGE_Moving_Object+0x110): six-dword record with the speed at +0x08 and a factor
// at +0x14. Ctor 0x4A68A0, step 0x4A68C0 (called from 0x48D490).
#include "Function.hpp"

#include "ui/C_vt621A28.hpp"

MATCH_FUNC(0x4A68A0)
C_vt621A28_Mover* C_vt621A28_Mover::Init_4A68A0()
{
    vel.x = 0;
    vel.y = 0;
    vel.z = 0;
    field_c = 0;
    field_10 = 0;
    speed_14 = 0;
    return this;
}

// 0x4A68C0 — step the mover: take the owner's position (slot +0x23C, a 12-byte vector
// by value), the new speed from slot +0x294 (speed +0x08, +0x14, dt, position),
// keep it at +0x08 and move by speed*dt (slot +0x280).
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
class S4A68C0Owner {              // call-only view of the unit's slots +0x23C/+0x280/+0x294
public:
#define V4_4A68C0(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4_4A68C0(0) V4_4A68C0(1) V4_4A68C0(2) V4_4A68C0(3) V4_4A68C0(4) V4_4A68C0(5)
    V4_4A68C0(6) V4_4A68C0(7) V4_4A68C0(8) V4_4A68C0(9) V4_4A68C0(10) V4_4A68C0(11)
    V4_4A68C0(12) V4_4A68C0(13) V4_4A68C0(14) V4_4A68C0(15) V4_4A68C0(16) V4_4A68C0(17)
    V4_4A68C0(18) V4_4A68C0(19) V4_4A68C0(20) V4_4A68C0(21) V4_4A68C0(22) V4_4A68C0(23)
    V4_4A68C0(24) V4_4A68C0(25) V4_4A68C0(26) V4_4A68C0(27) V4_4A68C0(28) V4_4A68C0(29)
    V4_4A68C0(30) V4_4A68C0(31) V4_4A68C0(32) V4_4A68C0(33) V4_4A68C0(34)
    virtual void v_230(); virtual void v_234(); virtual void v_238();
    virtual Vector3 Pos_23C();
    V4_4A68C0(36) V4_4A68C0(37) V4_4A68C0(38) V4_4A68C0(39)
    virtual void Move_280(float d);
    virtual void v_284(); virtual void v_288(); virtual void v_28c(); virtual void v_290();
    virtual float Speed_294(float speed, float a, float dt, const Vector3& pos);
#undef V4_4A68C0
};
MATCH_FUNC(0x4A68C0)
int C_vt621A28_Mover::Step_4A68C0(RGE_Moving_Object* unit, float dt)
{
    S4A68C0Owner* owner = (S4A68C0Owner*)unit;
    if (!owner)
        return 0;
    vel.z = owner->Speed_294(vel.z, speed_14, dt, owner->Pos_23C());
    owner->Move_280(vel.z * dt);
    return 1;
}
