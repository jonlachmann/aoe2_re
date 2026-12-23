// P401930.hpp: TU-local records the files app/rge_action.cpp, app/rge_action_attack.cpp, app/rge_action_enter.cpp, app/rge_action_make.cpp, app/rge_action_transport.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class P401930 {
public:
    virtual void p_0(); virtual void p_4(); virtual void p_8(); virtual void p_c(); virtual void p_10(); virtual void p_14();
    virtual void p_18();
    virtual int V_1C(int player);   // +0x1C
    char pad_04[PAD(0x8c - 4, 160)];
    W401930* world_8c;            // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                    // +0x9C
    int Get_48F970();
};
