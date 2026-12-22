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

// Local virtual view of the +0x60 slot for 4779C0.
#define V_V620(n) virtual void v620_##n();
class Vt620C7C {
public:
    V_V620(00) V_V620(01) V_V620(02) V_V620(03) V_V620(04) V_V620(05) V_V620(06) V_V620(07)
    V_V620(08) V_V620(09) V_V620(0a) V_V620(0b) V_V620(0c) V_V620(0d) V_V620(0e) V_V620(0f)
    V_V620(10) V_V620(11) V_V620(12) V_V620(13) V_V620(14) V_V620(15) V_V620(16) V_V620(17)
    virtual void Vt_60(float a);                               // +0x60
};

// 0x477AE0 — vtable +0x20: allocate a 0xF8-byte object with this owner and
// flag 1, then construct it. EH frame comes from the new-expression.
class SNew477AE0 {
public:
    SNew477AE0(RGE_Master_Moving_Object* owner, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xf8 - 4];
};
