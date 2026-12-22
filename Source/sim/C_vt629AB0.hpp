// TribeResourceAIModule — vtable class 0x629AB0 (skeleton: Source/skeleton/sim/
// C_vt629AB0_629AB0.h). AI module (id 0x3EF, name at 0x64D460) embedded at
// AI player (TribeMainDecisionAIModule) +0x3720; derived from the AI module base AIModule.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D604.hpp"

class T4114F0 {
public:
    void Init_4114F0();
};

// Resource amount list (module base layout): +0x0C values, +0x6C count.
class Res629AB0 {
public:
    int Count_52BDA0();           // folded [this+0x6C] getter
    int Get_4118C0(int i);        // value i, -1 out of range
};

struct Player629AB0 {
    char pad_00[0xa8];
    float* res_a8;                // +0xA8 resource amounts
};
struct Ai629AB0 {
    char pad_00[0xf0];
    Player629AB0* player_f0;      // +0xF0
};

// engine: TribeResourceAIModule
// vtable 0x629AB0 (was C_vt629AB0)
class TribeResourceAIModule : public AIModule {
public:
    Ai629AB0* ai_f0;              // +0xF0 owning AI player
    int count_f4;                 // +0xF4 resource count

    TribeResourceAIModule* Init_56C410(int a1, int a2, int count, int a4, int a5, int a6);
    void Init_56C4F0();
    int Save_56C500(int fd);            // 0x56C500 writes the +0xF4 resource count
    int Stock_56C520(int i);
    int CanAfford_56C560(Res629AB0* cost);
    const char* Name_56C5F0(int i);
    TribeResourceAIModule* D_56C450(int flags);   // 0x56C450 scalar deleting dtor
};
