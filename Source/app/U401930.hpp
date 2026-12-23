// U401930.hpp: TU-local records the files app/rge_action.cpp, app/rge_action_attack.cpp, app/rge_action_enter.cpp, app/rge_action_make.cpp, app/rge_action_transport.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class U401930 {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_c(); virtual void u_10(); virtual void u_14();
    virtual void u_18(); virtual void u_1c(); virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2c();
    virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3c(); virtual void u_40(); virtual void u_44();
    virtual void u_48(); virtual void u_4c(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5c();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6c(); virtual void u_70(); virtual void u_74();
    virtual void u_78(); virtual void u_7c(); virtual void u_80();
    virtual char V_84();   // +0x84
    virtual void u_88(); virtual void u_8c(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9c();
    virtual void u_a0(); virtual void u_a4(); virtual void u_a8(); virtual void u_ac(); virtual void u_b0(); virtual void u_b4();
    virtual void u_b8(); virtual void u_bc(); virtual void u_c0(); virtual void u_c4(); virtual void u_c8(); virtual void u_cc();
    virtual void u_d0(); virtual void u_d4(); virtual void u_d8(); virtual void u_dc(); virtual void u_e0(); virtual void u_e4();
    virtual void u_e8(); virtual void u_ec(); virtual void u_f0(); virtual void u_f4(); virtual void u_f8();
    virtual unsigned char V_FC(P401930* owner);   // +0xFC
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10c(); virtual void u_110(); virtual void u_114();
    virtual float V_118();   // +0x118
    virtual void u_11c(); virtual void u_120(); virtual void u_124();
    virtual float V_128();   // +0x128
    virtual void u_12c(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13c(); virtual void u_140();
    virtual void u_144(); virtual void u_148(); virtual void u_14c(); virtual void u_150(); virtual void u_154(); virtual void u_158();
    virtual void u_15c(); virtual void u_160(); virtual void u_164(); virtual void u_168(); virtual void u_16c();
    virtual void V_170(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x170
    virtual void u_174(); virtual void u_178(); virtual void u_17c(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18c(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19c(); virtual void u_1a0();
    virtual void u_1a4(); virtual void u_1a8(); virtual void u_1ac(); virtual void u_1b0(); virtual void u_1b4(); virtual void u_1b8();
    virtual void u_1bc(); virtual void u_1c0(); virtual void u_1c4(); virtual void u_1c8(); virtual void u_1cc(); virtual void u_1d0();
    virtual void u_1d4(); virtual void u_1d8(); virtual void u_1dc(); virtual void u_1e0(); virtual void u_1e4(); virtual void u_1e8();
    virtual void u_1ec(); virtual void u_1f0(); virtual void u_1f4(); virtual void u_1f8(); virtual void u_1fc(); virtual void u_200();
    virtual void u_204(); virtual void u_208(); virtual void u_20c(); virtual void u_210(); virtual void u_214(); virtual void u_218();
    virtual void u_21c(); virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22c(); virtual void u_230();
    virtual void u_234(); virtual void u_238(); virtual void u_23c(); virtual void u_240(); virtual void u_244(); virtual void u_248();
    virtual void u_24c(); virtual void u_250(); virtual void u_254(); virtual void u_258(); virtual void u_25c(); virtual void u_260();
    virtual void u_264(); virtual void u_268(); virtual void u_26c(); virtual void u_270(); virtual void u_274(); virtual void u_278();
    virtual void u_27c(); virtual void u_280(); virtual void u_284(); virtual void u_288(); virtual void u_28c(); virtual void u_290();
    virtual void u_294(); virtual void u_298(); virtual void u_29c(); virtual void u_2a0(); virtual void u_2a4(); virtual void u_2a8();
    virtual void u_2ac(); virtual void u_2b0(); virtual void u_2b4(); virtual void u_2b8(); virtual void u_2bc(); virtual void u_2c0();
    virtual void u_2c4(); virtual void u_2c8(); virtual void u_2cc(); virtual void u_2d0(); virtual void u_2d4(); virtual void u_2d8();
    virtual void u_2dc(); virtual void u_2e0();
    virtual int V_2E4(int i);   // +0x2E4
    virtual void u_2e8(); virtual void u_2ec();
    virtual char V_2F0(U401930* t, float x, float y);   // +0x2F0
    int id_04;                    // +0x04
    RGE_Master_Combat_Object* master_08;           // +0x08
    P401930* owner_0c;            // +0x0C
    D401930* data_10;             // +0x10
    char pad_14[4];
    S401930* sprite_18;           // +0x18
    char pad_1c[4];
    PTRINT field_20;                 // +0x20
    char pad_24[0x38 - 0x24];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    char pad_49[0x78 - 0x49];
    int field_78;                 // +0x78
    A401930* Get_52BDA0();
    float Dist_52B460(U401930* t);
    float Dist_52B510(float x, float y, float z);
    void ResetReload_435830();
};
#endif
