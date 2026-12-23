// S418930Obj.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class S418930Obj {
public:
    virtual void O_0(); virtual void O_4(); virtual void O_8(); virtual void O_C(); virtual void O_10(); virtual void O_14(); virtual void O_18(); virtual void O_1C();
    virtual void O_20(); virtual void O_24(); virtual void O_28(); virtual void O_2C(); virtual void O_30(); virtual void O_34(); virtual void O_38(); virtual void O_3C();
    virtual void O_40(); virtual void O_44(); virtual void O_48(); virtual void O_4C(); virtual void O_50(); virtual void O_54(); virtual void O_58(); virtual void O_5C();
    virtual void O_60(); virtual void O_64(); virtual void O_68(); virtual void O_6C(); virtual void O_70(); virtual void O_74(); virtual void O_78(); virtual void O_7C();
    virtual void O_80(); virtual void O_84(); virtual void O_88(); virtual void O_8C(); virtual void O_90(); virtual void O_94(); virtual void O_98(); virtual void O_9C();
    virtual void O_A0(); virtual void O_A4(); virtual void O_A8(); virtual void O_AC(); virtual void O_B0(); virtual void O_B4(); virtual void O_B8(); virtual void O_BC();
    virtual void O_C0(); virtual void O_C4(); virtual void O_C8(); virtual void O_CC(); virtual void O_D0(); virtual void O_D4(); virtual void O_D8(); virtual void O_DC();
    virtual void O_E0(); virtual void O_E4(); virtual void O_E8(); virtual void O_EC(); virtual void O_F0(); virtual void O_F4(); virtual void O_F8(); virtual void O_FC();
    virtual void O_100(); virtual void O_104(); virtual void O_108(); virtual void O_10C(); virtual void O_110(); virtual void O_114(); virtual void O_118(); virtual void O_11C();
    virtual void O_120(); virtual void O_124();
    virtual float V_128();   // +0x128
    virtual void O_12C(); virtual void O_130(); virtual void O_134();
    virtual int V_138();   // +0x138
    virtual void O_13C(); virtual void O_140(); virtual void O_144(); virtual void O_148(); virtual void O_14C();
    virtual unsigned char V_150();   // +0x150
    virtual void O_154(); virtual void O_158(); virtual void O_15C(); virtual void O_160(); virtual void O_164(); virtual void O_168(); virtual void O_16C(); virtual void O_170();
    virtual void O_174(); virtual void O_178(); virtual void O_17C(); virtual void O_180(); virtual void O_184(); virtual void O_188(); virtual void O_18C(); virtual void O_190();
    virtual void O_194(); virtual void O_198(); virtual void O_19C(); virtual void O_1A0(); virtual void O_1A4(); virtual void O_1A8(); virtual void O_1AC(); virtual void O_1B0();
    virtual void O_1B4(); virtual void O_1B8();
    virtual int V_1BC(PTRINT id, float range, PTRINT a, int b, int c, int d);   // +0x1BC
    virtual int V_1C0(Point3i pt, float range, int a, int b, int c, int d, int e);   // +0x1C0
    virtual void O_1C4(); virtual void O_1C8(); virtual void O_1CC(); virtual void O_1D0(); virtual void O_1D4(); virtual void O_1D8(); virtual void O_1DC(); virtual void O_1E0();
    virtual void O_1E4(); virtual void O_1E8(); virtual void O_1EC(); virtual void O_1F0(); virtual void O_1F4(); virtual void O_1F8(); virtual void O_1FC(); virtual void O_200();
    virtual void O_204(); virtual void O_208(); virtual void O_20C(); virtual void O_210(); virtual void O_214(); virtual void O_218(); virtual void O_21C(); virtual void O_220();
    virtual void O_224(); virtual void O_228(); virtual void O_22C(); virtual void O_230(); virtual void O_234(); virtual void O_238();
    virtual Point3i Pos_23C(float r, int a, int b, int c, int d, char f1, char f2);   // +0x23C
    virtual void O_240(); virtual void O_244();
    virtual int V_248(int k);   // +0x248
    float Dist_52B460(S418930Obj* o);
    float Dist_52B510(float x, float y, float z);
    S418930Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[PAD(0x28, 64)];
    float x_38, y_38, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[PAD(0x2f, 71)];
    int field_78;                    // +0x78
};
