// RGE_Action_Move_To — vtable class 0x61CD2C (skeleton: Source/skeleton/app/
// C_vt61CD2C_61CD2C.h holds all slots). Move-to action: ctor 0x4073F0
// (Source/app/free_app.cpp, Sc4073F0), 0x44 bytes.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T407650AI {
public:
    char pad_00[0x184];
    int field_184;               // +0x184
    int Order_412BD0();
    int HasPath_419810();
    int PathHasFlags_419960();
    void FreePath_419980();
};
class T407650Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: T407650World
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T407650Obj {
public:
    virtual void V_00();
    int id_04;                   // +0x04
    char pad_08[4];
    RGE_Player* owner_0c;     // +0x0c
    char pad_10[0x28];
    float x_38, y_3c, z_40;      // +0x38
    char pad_44[4];
    unsigned char state_48;      // +0x48
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T407650Unit {
public:
    virtual void U_000(); virtual void U_004(); virtual void U_008(); virtual void U_00C(); virtual void U_010(); virtual void U_014();
    virtual void U_018(); virtual void U_01C(); virtual void U_020(); virtual void U_024(); virtual void U_028(); virtual void U_02C();
    virtual void U_030(); virtual void U_034(); virtual void U_038(); virtual void U_03C(); virtual void Do_040(PTRINT a); virtual void U_044();
    virtual void U_048(); virtual void U_04C(); virtual void U_050(); virtual void U_054(); virtual void U_058(); virtual void U_05C();
    virtual void U_060(); virtual void U_064(); virtual void U_068(); virtual void U_06C(); virtual void U_070(); virtual void U_074();
    virtual void U_078(); virtual void U_07C(); virtual void U_080(); virtual void U_084(); virtual void U_088(); virtual void U_08C();
    virtual void U_090(); virtual void U_094(); virtual void U_098(); virtual void U_09C(); virtual void U_0A0(); virtual void U_0A4();
    virtual void U_0A8(); virtual void U_0AC(); virtual void U_0B0(); virtual void U_0B4(); virtual void U_0B8(); virtual void U_0BC();
    virtual void U_0C0(); virtual void U_0C4(); virtual void U_0C8(); virtual void U_0CC(); virtual void U_0D0(); virtual void U_0D4();
    virtual void U_0D8(); virtual void U_0DC(); virtual void U_0E0(); virtual void U_0E4(); virtual void U_0E8(); virtual void U_0EC();
    virtual void U_0F0(); virtual void U_0F4(); virtual void U_0F8(); virtual void U_0FC(); virtual void U_100(); virtual void U_104();
    virtual void U_108(); virtual void U_10C(); virtual void U_110(); virtual void U_114(); virtual float Speed_118(); virtual void U_11C();
    virtual void U_120(); virtual void U_124(); virtual void U_128(); virtual void U_12C(); virtual void U_130(); virtual void U_134();
    virtual void U_138(); virtual void U_13C(); virtual void U_140(); virtual void U_144(); virtual void U_148(); virtual void U_14C();
    virtual void U_150(); virtual void U_154(); virtual void U_158(); virtual void U_15C(); virtual void U_160(); virtual void U_164();
    virtual void U_168(); virtual void U_16C(); virtual void Notify_170(int a, int b, int c, int d, int e, int f); virtual void U_174(); virtual void U_178(); virtual void U_17C();
    virtual void U_180(); virtual void U_184(); virtual void U_188(); virtual void U_18C(); virtual void U_190(); virtual void U_194();
    virtual void U_198(); virtual void U_19C(); virtual void U_1A0(); virtual void U_1A4(); virtual void U_1A8(); virtual void U_1AC();
    virtual void U_1B0(); virtual void U_1B4(); virtual void U_1B8(); virtual void U_1BC(); virtual void U_1C0(); virtual void U_1C4();
    virtual void U_1C8(); virtual void U_1CC(); virtual void U_1D0(); virtual void U_1D4(); virtual void U_1D8(); virtual void U_1DC();
    virtual void U_1E0(); virtual void U_1E4(); virtual void U_1E8(); virtual void U_1EC(); virtual void U_1F0(); virtual void U_1F4();
    virtual void U_1F8(); virtual void U_1FC(); virtual void U_200(); virtual void U_204(); virtual void U_208(); virtual void U_20C();
    virtual void U_210(); virtual void U_214(); virtual void U_218(); virtual void U_21C(); virtual void U_220(); virtual void U_224();
    virtual void U_228(); virtual void U_22C(); virtual void U_230(); virtual void U_234(); virtual void U_238(); virtual void U_23C();
    virtual void U_240(); virtual void U_244(); virtual void U_248(); virtual void U_24C(); virtual void U_250(); virtual void U_254();
    virtual void U_258(); virtual void U_25C(); virtual void U_260(); virtual void U_264(); virtual void U_268(); virtual void U_26C();
    virtual void U_270(); virtual void U_274(); virtual void U_278(); virtual void U_27C(); virtual void U_280(); virtual void U_284();
    virtual void U_288(); virtual void U_28C(); virtual void Stop_48F830(); virtual void U_294(); virtual void U_298(); virtual void U_29C();
    virtual void U_2A0(); virtual int Check_2A4(); virtual void U_2A8(); virtual void U_2AC(); virtual void U_2B0(); virtual void U_2B4();
    virtual void U_2B8(); virtual void U_2BC(); virtual void U_2C0(); virtual void U_2C4(); virtual void U_2C8(); virtual void U_2CC();
    virtual void U_2D0(); virtual void U_2D4(); virtual void U_2D8(); virtual void U_2DC(); virtual void U_2E0(); virtual void U_2E4();
    virtual void U_2E8(); virtual void U_2EC(); virtual void U_2F0(); virtual void U_2F4(); virtual void U_2F8(); virtual void U_2FC();
    virtual void U_300(); virtual int Move_304(int id, float x, float y, float z, float r, int a, int c, int b);
    int id_04;                   // +0x04
    RGE_Master_Static_Object* master_08;    // +0x08
    RGE_Player* owner_0c;     // +0x0c
    char pad_10[0x28];
    float x_38, y_3c, z_40;      // +0x38
    T407650AI* Act_52BDA0();
    float Dist_52B460(T407650Obj* t);
    void Notify(int a, int b, int c, int d) { Notify_170(id_04, id_04, a, b, c, d); }
};

class RGE_Task;   // TU-local view in app/C_vt61CD2C.cpp
struct M407A00;   // TU-local view in app/C_vt61CD2C.cpp
class RGE_Sprite;   // engine-late/C_vt62D238.cpp
#include "app/C_vt61D2C0.hpp"   // folded: C_vt61CD2C_Base
// vtable 0x61CD2C (was C_vt61CD2C)
class RGE_Action_Move_To : public RGE_Action {
public:
    void Arrive_407570(int a);   // slot body (the slot is the base's)
    void SetState_4075D0(int s);   // slot body (the slot is the base's)
    char Update_407650();
    int M_4079B0();               // body: RGE_Action_Object::M_4079B0 (same object)

    float range_40;              // +0x40
    RGE_Action_Move_To* D_4073D0(int flags);   // 0x4073D0 scalar deleting dtor (slot 0)
    RGE_Action_Move_To* Init_4073F0(PTRINT a1, float a2, float a3, float a4, float a5, PTRINT a6);
    void Remap_407A00(M407A00* m, RGE_Task* from, RGE_Task* to);
};
