// T662Obj.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T662Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();                 // +0x118
    virtual float V_11C();                 // +0x11C
    virtual float V_120(T662Obj* from);    // +0x120
    virtual float V_124();                 // +0x124
    virtual float V_128();                 // +0x128

    T662AI* AI_52BDA0();
    RGE_Player* Owner() { return owner_0c; }
    int id_04;                       // +0x04
    M401930* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[PAD(0x30 - 0x10, 56)];
    float f_30;                      // +0x30
};
