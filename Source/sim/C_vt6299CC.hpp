// TribeMainDecisionAIModule — vtable class 0x6299CC (skeleton: Source/skeleton/sim/
// C_vt6299CC_6299CC.h holds all slots and lifted methods).
// This TU carries the 3 byte-verified wrappers. They forward to subobjects at
// +0x40E4 and +0x1658, so no member fields are needed; each body casts.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T579640 {
public:
    int Get_579640(int index);
};

class T567BC0 {
public:
    int Get_567BC0(int index);
};

class T567BD0 {
public:
    int Get_567BD0(int index);
};

// engine: TribeMainDecisionAIModule (AI player)
// vtable 0x6299CC (was C_vt6299CC)
class TribeMainDecisionAIModule {
public:
    void* vtbl_00;
    char pad_04[PAD(0xf0 - 4, 248)];   // AIModule
    class RGE_Player* world_f0;        // +0xF0
    int* ids_f4;                       // +0xF4 unit ids
    int id_count_f8;                   // +0xF8
    int id_limit_fc;                   // +0xFC
    int id_cap_100;                    // +0x100
    NPAD(0x104, 4)
    // The nine modules, objects of these classes.
    char build_104[PAD(0xf2c, 3936)];          // +0x104 TribeBuildAIModule
    char construction_1030[PAD(0x318, 856)];   // +0x1030 TribeConstructionAIModule
    char diplomacy_1348[PAD(0x150, 360)];      // +0x1348 DiplomacyAIModule
    char emotional_1498[PAD(0x1c0, 472)];      // +0x1498 EmotionalAIModule
    char information_1658[PAD(0x20c8, 8576)];  // +0x1658 TribeInformationAIModule
    char resource_3720[PAD(0xf8, 272)];        // +0x3720 TribeResourceAIModule
    char strategy_3818[PAD(0x8cc, 2320)];      // +0x3818 TribeStrategyAIModule
    char tactical_40e4[PAD(0x10a0, 4464)];     // +0x40E4 TribeTacticalAIModule
    char trade_5184[PAD(0xf4, 264)];           // +0x5184 TradeAIModule
    class TRIBE_Player* player_5278;           // +0x5278
    int f527c;                                 // +0x527C
    int f5280;                                 // +0x5280
    int id_5284;                               // +0x5284
    int f5288[8];                              // +0x5288
    int f52a8;                                 // +0x52A8
    int f52ac;                                 // +0x52AC
    int f52b0[9];                              // +0x52B0
    int slots_52d4[10];                        // +0x52D4

    void Wrap_56ABB0(int arg);
    void Wrap_56ABD0(int arg);
    void Wrap_56ABF0(int arg);
    void Slot08_56B080(PTRINT a);      // vtable slot +0x08
    int Update_56B130(int arg);     // vtable slot +0x30
    int Save_56B990(int fd);        // vtable slot +0x3C
    int Add_56BB10(PTRINT obj);
    int Remove_56BB50(int obj);
    int Group_56BB90(int type);     // vtable slot +0x4C
    int IsGroup_56BC00(int id, int a); // vtable slot +0x50
    void Wrap_56BC40(int arg);
    int IsMilitary_56BC60(int id);
    void Refresh_56BCD0();
    void Add_56BDF0(PTRINT a, PTRINT b, int v);
    int Notify_56BE30(int kind, int a2, int a3, int a4, int a5);
    class Unit56C0A0* Pick_56C0A0(int type);
    int Index_56C2B0(int type);
    void SetSlot_56C3B0(class Unit56C0A0* obj);
    class Unit56C0A0* Slot_56C3E0(int k);
    TribeMainDecisionAIModule* D_56AC10(int flags);   // 0x56AC10 scalar deleting dtor
};
