#include "C_vt621110.hpp"

extern float g_61dd2c;
extern float g_621178;
extern float g_62117c;
extern float g_61c584;

// 0x4778C0 — vtable +0x1C: ask the arg's +0x8C service for a placement object
// when +0xB0 is set; if found, run its +4 slot with (this, arg, a2..a4) and
// return it. Otherwise allocate a 0x12C-byte object and construct it.
// (S4778C0Arg / T5EA880 / T4778C0Ret: ui/C_vt621110.hpp)
class SNew4778C0 {
public:
    SNew4778C0(RGE_Master_Moving_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x12c - 4];
};

extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x4772D0)
RGE_Master_Moving_Object* RGE_Master_Moving_Object::D_4772D0(int flags)
{
    Dtor_4778B0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4778C0)
void* RGE_Master_Moving_Object::Make_4778C0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4778C0(this, arg, a2, a3, a4, 1);
}


MATCH_FUNC(0x473C70)
float RGE_Master_Moving_Object::GetTurnRadius_473C70()
{
    return turn_radius_E4;
}

MATCH_FUNC(0x473C80)
float RGE_Master_Moving_Object::GetTurnRadiusSpeed_473C80()
{
    return turn_radius_speed_E8;
}

MATCH_FUNC(0x473C90)
float RGE_Master_Moving_Object::GetMaxYawMoving_473C90()
{
    return max_yaw_moving_EC;
}

MATCH_FUNC(0x473CA0)
float RGE_Master_Moving_Object::GetMaxYawStationary_473CA0()
{
    return max_yaw_stationary_F4;
}

MATCH_FUNC(0x477990)
float RGE_Master_Moving_Object::GetSpeed_477990(int unused)
{
    (void)unused;
    return speed_C4;
}

MATCH_FUNC(0x4779A0)
float RGE_Master_Moving_Object::Get_4779A0(int unused)
{
    (void)unused;
    return g_61dd2c;
}

MATCH_FUNC(0x4779B0)
float RGE_Master_Moving_Object::Get_4779B0(int unused)
{
    (void)unused;
    return g_621178;
}

// Local virtual view of the +0x60 slot for 4779C0.
#define V_V620(n) virtual void v620_##n();
class Vt620C7C {
public:
    V_V620(00) V_V620(01) V_V620(02) V_V620(03) V_V620(04) V_V620(05) V_V620(06) V_V620(07)
    V_V620(08) V_V620(09) V_V620(0a) V_V620(0b) V_V620(0c) V_V620(0d) V_V620(0e) V_V620(0f)
    V_V620(10) V_V620(11) V_V620(12) V_V620(13) V_V620(14) V_V620(15) V_V620(16) V_V620(17)
    virtual void Vt_60(float a);                               // +0x60
};

// 0x4779C0 — vtable +0x50: reset the four radius floats when +0xD0 is zero;
// otherwise scale the node's +0x60 by it through slot 0x60 and copy +0xF4 to
// +0xEC. 0 when there is no node.
MATCH_FUNC(0x4779C0)
int RGE_Master_Moving_Object::InitTurning_4779C0()
{
    if (turn_speed_D0 == g_61c584) {
        turn_radius_E4 = 0.0f;
        turn_radius_speed_E8 = 3.40282347e38f;
        max_yaw_moving_EC = 3.40282347e38f;
        stationary_yaw_time_F0 = 0.0f;
        max_yaw_stationary_F4 = 3.40282347e38f;
        return 0;
    }
    if (!walk_graphic_C8)
        return 0;
    int n = walk_graphic_C8->count_60;
    ((Vt620C7C*)this)->Vt_60((float)n * turn_speed_D0);
    max_yaw_moving_EC = max_yaw_stationary_F4;
    return 1;
}

// 0x477A40 — vtable +0x54: rejects a==0/b==0 (x87 C3 test), stores both raw
// values at +0xE4/+0xE8 and derives +0xEC = g_62117c / (a*g_62117c/b).
MATCH_FUNC(0x477A40)
int RGE_Master_Moving_Object::SetTurnRadius_477A40(float a, float b)
{
    if (a == g_61c584 || b == g_61c584)
        return 0;
    float t = a;
    t *= g_62117c;
    turn_radius_E4 = a;
    turn_radius_speed_E8 = b;
    max_yaw_moving_EC = g_62117c / (t / b);
    return 1;
}

// 0x477AE0 — vtable +0x20: allocate a 0xF8-byte object with this owner and
// flag 1, then construct it. EH frame comes from the new-expression.
class SNew477AE0 {
public:
    SNew477AE0(RGE_Master_Moving_Object* owner, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xf8 - 4];
};

MATCH_FUNC(0x477AE0)
void* RGE_Master_Moving_Object::Clone_477AE0()
{
    return new SNew477AE0(this, 1);
}

// 0x477B50 — vtable +0x04: copy the +0xC8..+0xE0 state block from another
// object after its 474C00 update.
MATCH_FUNC(0x477B50)
void RGE_Master_Moving_Object::Update_477B50(RGE_Master_Moving_Object* src)
{
    Update_474C00(src);
    walk_graphic_C8 = src->walk_graphic_C8;
    run_graphic_CC = src->run_graphic_CC;
    turn_speed_D0 = src->turn_speed_D0;
    old_size_class_D4 = src->old_size_class_D4;
    trail_unit_D6 = src->trail_unit_D6;
    trail_options_D8 = src->trail_options_D8;
    trail_spacing_DC = src->trail_spacing_DC;
    old_move_algorithm_E0 = src->old_move_algorithm_E0;
}

// 0x477BD0 — vtable +0x08: id 6 replaces +0xD0 with the value; other ids go
// through 474C20.
MATCH_FUNC(0x477BD0)
void RGE_Master_Moving_Object::Set_477BD0(float v, char id)
{
    if (id != 6) {
        Set_474C20(v, id);
        return;
    }
    turn_speed_D0 = v;
}

// 0x477C00 — vtable +0x0C: id 6 adds the value to +0xD0; other ids go through
// the 474C50 dispatcher (still thiscall, ecx = this).
MATCH_FUNC(0x477C00)
void RGE_Master_Moving_Object::Add_477C00(float v, char id)
{
    if (id != 6) {
        Add_474C50(v, id);
        return;
    }
    turn_speed_D0 += v;
}

// 0x477C30 — vtable +0x10: id 6 multiplies +0xD0 by the value; other ids go
// through 474C80.
MATCH_FUNC(0x477C30)
void RGE_Master_Moving_Object::Mul_477C30(float v, char id)
{
    if (id != 6) {
        Mul_474C80(v, id);
        return;
    }
    turn_speed_D0 *= v;
}
