// TribeBuildingUnitAIModule — AI expert-family class (vtable 0x62A8D8, base C_cluster_411D20).
#include "sim/C_vt62A8D8.hpp"
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"
#include "sim/C_vt629C5C.hpp"

extern void __cdecl sub_5F90B0(void* p);
#include "sim/C_cluster_585FF0.hpp"
MATCH_FUNC(0x587A00)
TribeBuildingUnitAIModule* TribeBuildingUnitAIModule::D_587A00(int flags)
{
    ((C_cluster_585FF0*)this)->M_585FF0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
