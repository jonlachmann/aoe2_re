// S412C30Obj.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class S412C30Obj {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014();
    virtual void u_018(); virtual void u_01C(); virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C();
    virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C(); virtual void u_040(); virtual void u_044();
    virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074();
    virtual void u_078(); virtual float V_7C(int count, PTRINT attacks, float f, RGE_Player* owner, S412C30Obj* target); virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C();
    virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C(); virtual void u_0A0(); virtual void u_0A4();
    virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4();
    virtual void u_0D8(); virtual void u_0DC(); virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC();
    virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC(); virtual void u_100(); virtual char V_104();
    virtual void V_108(int f); virtual float V_10C(S412C30Obj* o); virtual void u_110(); virtual void u_114(); virtual void u_118(); virtual void u_11C();
    virtual void u_120(); virtual void u_124(); virtual float V_128(); virtual void u_12C(); virtual void u_130(); virtual void u_134();
    virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C();
    virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164();
    virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C();
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194();
    virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC();
    virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC(); virtual void u_1C0(); virtual void u_1C4();
    virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual unsigned char V_1E0();
    S412C30AIx* Act_52BDA0();
    float Dist_52B460(S412C30Obj* o);
    int id_04;                       // +0x04
    RGE_Master_Combat_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[PAD(0x20, 56)];
    float r_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[5];
    unsigned char class_4e;          // +0x4e
    char pad_4f[PAD(0x29, 65)];
    int group_78;                    // +0x78
};
