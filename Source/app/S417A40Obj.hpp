// S417A40Obj.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class S417A40Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104();
    virtual void V_108(int f);   // +0x108
    virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();   // +0x118
    virtual void u_11C();
    virtual float V_120(S417A40Obj* o);   // +0x120
    virtual float V_124();   // +0x124
    virtual float V_128();   // +0x128
    virtual void u_12C(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148();
    virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164(); virtual void u_168();
    virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8();
    virtual void u_1AC(); virtual void u_1B0();
    virtual void V_1B4();   // +0x1B4
    virtual void u_1B8();
    virtual int V_1BC(PTRINT id, float range, PTRINT a, int b, int c, int d);   // +0x1BC
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8(); virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual void u_200(); virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C();
    virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual Point3i Pos_23C(float r, int a, int b, int* ids, int n, char f1, char f2);   // +0x23C
    S417A40Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[PAD(0x20, 56)];
    float f_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c;                // +0x38
    char pad_40[PAD(0x38, 80)];
    int field_78;                    // +0x78
};
