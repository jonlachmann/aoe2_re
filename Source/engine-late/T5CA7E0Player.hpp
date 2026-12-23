// T5CA7E0Player.hpp: TU-local records the files engine-late/rge_game_world.cpp, engine-late/tribe_world.cpp, engine-late/tribe_world_5CE750.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T5CA7E0Player {             // local view kept: players_4c entries with the slots this body calls
public:
#define V5CA(n) virtual void V5CA_##n();
    V5CA(00) V5CA(01) V5CA(02) V5CA(03) V5CA(04) V5CA(05) V5CA(06)
    virtual int IsAlly_1C(int player);                          // +0x1C
    V5CA(08) V5CA(09) V5CA(0a) V5CA(0b) V5CA(0c) V5CA(0d) V5CA(0e) V5CA(0f)
    V5CA(10) V5CA(11) V5CA(12) V5CA(13) V5CA(14) V5CA(15) V5CA(16) V5CA(17)
    V5CA(18) V5CA(19) V5CA(1a) V5CA(1b) V5CA(1c)
    virtual void SetAttr_74(short id, float v);                 // +0x74
    virtual void Notify_78(short id, float amount, int flag);   // +0x78
    V5CA(1f) V5CA(20) V5CA(21) V5CA(22) V5CA(23) V5CA(24) V5CA(25) V5CA(26) V5CA(27) V5CA(28)
    virtual void Reveal_A4(int type, float x, float y, float z, int a5);   // +0xA4
#undef V5CA
    char pad_04[0x74 - 4];
    PTRINT* masters_74;              // +0x74
    T5CA7E0List* list_78;         // +0x78
    char pad_7c[PAD(0x84 - 0x7c, 16)];
    RGE_Victory_Conditions* score_84;   // +0x84
    char pad_88[PAD(0xa2 - 0x88, 46)];
    unsigned char type_a2;        // +0xA2 (1 = human)
    char pad_a3[PAD(0xa8 - 0xa3, 9)];
    float* attr_a8;               // +0xA8
    char pad_ac[PAD(0x155 - 0xac, 181)];
    unsigned char civ_155;        // +0x155
    char pad_156[PAD(0x15c - 0x156, 10)];
    short w_15c;                  // +0x15C
    char pad_15e[PAD(0x1674 - 0x15e, 5590)];
    class S539870* sites_1674;    // +0x1674 (0x5CD6B0)
    char pad_1678[0x16c0 - 0x1678];
    class C_cluster_5942E0* obj_16c0; // +0x16C0 (0x5CD6B0)
    void SetStance_5A47A0(short p, char v);
    void Age_59FB00(int a);
    void Res_59FCF0();
    int Get_48F970();
};
