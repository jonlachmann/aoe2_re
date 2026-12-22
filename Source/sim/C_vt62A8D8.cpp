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

#ifndef MATCHED_NATIVE
class C_vt62A8D8_589520 : public C_cluster_411D20 {
public:
    C_vt62A8D8_589520(int a, int b);
    virtual void vslot_00();
};

#endif
