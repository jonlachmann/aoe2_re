// A401930.hpp: TU-local records the files app/rge_action.cpp, app/rge_action_attack.cpp, app/rge_action_enter.cpp, app/rge_action_make.cpp, app/rge_action_transport.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// Unit AI (0x52BDA0).
class A401930 {
public:
    virtual void a_0(); virtual void a_4(); virtual void a_8(); virtual void a_c(); virtual void a_10(); virtual void a_14();
    virtual void a_18(); virtual void a_1c(); virtual void a_20(); virtual void a_24(); virtual void a_28(); virtual void a_2c();
    virtual void a_30(); virtual void a_34(); virtual void a_38(); virtual void a_3c(); virtual void a_40(); virtual void a_44();
    virtual void a_48(); virtual void a_4c(); virtual void a_50(); virtual void a_54(); virtual void a_58(); virtual void a_5c();
    virtual void a_60(); virtual void a_64(); virtual void a_68(); virtual void a_6c(); virtual void a_70(); virtual void a_74();
    virtual void a_78(); virtual void a_7c(); virtual void a_80(); virtual void a_84(); virtual void a_88(); virtual void a_8c();
    virtual void a_90(); virtual void a_94(); virtual void a_98(); virtual void a_9c(); virtual void a_a0(); virtual void a_a4();
    virtual void a_a8(); virtual void a_ac(); virtual void a_b0(); virtual void a_b4(); virtual void a_b8(); virtual void a_bc();
    virtual void a_c0(); virtual void a_c4();
    virtual int V_C8(int id);   // +0xC8
    char pad_04[0x169 - 4];
    unsigned char stance_169;     // +0x169
    char pad_16a[2];
    float hx_16c;                 // +0x16C
    float hy_170;                 // +0x170
    int Order_412BD0();
    void ClearTarget_416D20();
    float HomeX() { return hx_16c; }
    float HomeY() { return hy_170; }
};
#endif
