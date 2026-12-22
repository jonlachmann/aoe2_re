#include "C_vt621110.hpp"

extern float g_61dd2c;
extern float g_621178;
extern float g_62117c;
extern float g_61c584;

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
