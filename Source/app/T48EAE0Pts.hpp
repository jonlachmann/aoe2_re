// T48EAE0Pts.hpp: TU-local records the files app/C_vt61CE24.cpp, app/diplomacyaimodule.cpp, app/informationaimodule.cpp, app/rge_action_move_to.cpp, app/rge_animated_object.cpp, app/rge_moving_object.cpp, app/strategyaimodule.cpp, app/tacticalaimodule.cpp, app/tu_40B6B0.cpp, app/tu_4113A0.cpp, app/tu_53CBC0.cpp, sim/stat_obj.cpp, sim/tribe_combat_object.cpp, sim/tribeinformationaimodule.cpp, sim/tribetacticalaimodule.cpp, ui/rge_master_animated_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(PTRINT a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
#endif
