// tribetacticalaimodule_tribetacticalaimodule_5795F0_shared.hpp: TU-local records the files sim/tribetacticalaimodule.cpp, sim/tribetacticalaimodule_5795F0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// Local views for 0x577890: the target's unit type (+0x08) and RGE_Action_Object slot +0xFC
// (declared void GetVisibility_407B50 in the owner header; here it returns the stance byte).
struct T577890Type { char pad_00[4]; unsigned char class_4; char pad_05[0x6d - 5]; char f6d; };
#endif

class T577D20Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    int Owner_52BDA0();
};
