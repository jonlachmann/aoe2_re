// C_vt61CE24_shared4.hpp: TU-local records the files app/C_vt61CE24.cpp, app/diplomacyaimodule.cpp, app/informationaimodule.cpp, app/rge_action_move_to.cpp, app/rge_action_object.cpp, app/rge_animated_object.cpp, app/rge_moving_object.cpp, app/strategyaimodule.cpp, app/tacticalaimodule.cpp, app/tu_40B6B0.cpp, app/tu_4113A0.cpp, app/tu_53CBC0.cpp, sim/stat_obj.cpp, sim/tribe_combat_object.cpp, sim/tribeinformationaimodule.cpp, sim/tribetacticalaimodule.cpp, ui/rge_master_animated_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};

class T408370Master {
public:
    char pad_00[PAD(4, 8)];
    char b_04;                    // +0x04
    char pad_05[PAD(0x16 - 5, 25)];
    short id_16;                  // +0x16 class
    char pad_18[PAD(0xc4 - 0x18, 220)];
    float range_c4;               // +0xC4
    char pad_c8[PAD(0xf8 - 0xc8, 60)];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
