// T4A83B0Finder.hpp: TU-local records the files app/C_vt61CE24.cpp, app/diplomacyaimodule.cpp, app/informationaimodule.cpp, app/rge_action_move_to.cpp, app/rge_animated_object.cpp, app/rge_moving_object.cpp, app/strategyaimodule.cpp, app/tacticalaimodule.cpp, app/tu_40B6B0.cpp, app/tu_4113A0.cpp, app/tu_53CBC0.cpp, sim/stat_obj.cpp, sim/tribe_combat_object.cpp, sim/tribeinformationaimodule.cpp, sim/tribetacticalaimodule.cpp, ui/rge_master_animated_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T4A83B0Finder {
public:
    char pad_00[PAD(0xce83c, 845896)];
    int field_ce83c;              // +0xCE83C search arguments of 0x48DC00
    int field_ce840;
    int field_ce844;
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Action_Object* u, float a6, PTRINT a7,
                              PTRINT a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
