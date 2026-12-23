// RGE_Missile_Object — vtable class 0x621518; layout promoted from the TU-local view RGE_Missile_Object
// (ui/C_vt621518.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T621518List;   // ui/C_vt621518.cpp
class T621518Master;   // ui/C_vt621518.cpp
class RGE_Action_List;   // ui/C_vt621518.cpp
class RGE_Player;   // ui/C_vt621518.cpp

// engine: RGE_Missile_Object (built by the type-60 master make slot 0x476F70)
// vtable 0x621518 (was C_vt621518)
class RGE_Missile_Object {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13();
    virtual float Height_38(float x, float y, float z);               // +0x38
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();
    virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28();
    virtual void Remove_74();                                          // +0x74

    int id_04;                    // +0x04
    T621518Master* master_08;     // +0x08
    RGE_Player* owner_0c;       // +0x0C
    char pad_10[PAD(0x38 - 0x10, 64)];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0xa];
    unsigned char f4e;            // +0x4E
    char pad_4f[PAD(0x5d, 121)];
    float vx_ac;                  // +0xAC
    float vy_b0;                  // +0xB0
    float vz_b4;                  // +0xB4
    char pad_b8[0xc0 - 0xb8];
    unsigned char field_c0;       // +0xC0
    char pad_c1[PAD(0x130 - 0xc1, 139)];
    RGE_Action_List* queue_130;      // +0x130
    char pad_134[PAD(0x164 - 0x134, 88)];
    int field_164;                // +0x164
    char pad_168[0x170 - 0x168];
    float field_170;              // +0x170 longest flight distance
    unsigned char field_174;      // +0x174
    char pad_175[0x178 - 0x175];
    int target_178;               // +0x178
    unsigned char own_master_17c; // +0x17C

    float X() { return x_38; }
    float Y() { return y_3c; }
    float Z() { return z_40; }
    void TargetObj_487C50(RGE_Missile_Object* a1, RGE_Missile_Object* a2, float a3, int a4);
    void TargetPoint_487D10(RGE_Missile_Object* a1, float x, float y, float z, float a5, int a6, PTRINT a7);
    int Move_487DE0();
    T621518List* LineHits_487E90(float x, float y, float z);
    float SetZ_488000(float z);
    float SetZ_48D400(float z);
    int MakePrivateMaster_488030(RGE_Missile_Object* src);
    void RestoreMaster_488120();
    RGE_Missile_Object* D_487950(int flags);   // 0x487950 scalar deleting dtor (slot 0)
    void M_487A30();
    int Init_434970(PTRINT a1, PTRINT a2, int a3, int a4, int a5);   // base init (RGE_Combat_Object)
    int Init_487A50(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    int Load_4349F0(int fd, PTRINT a2);
    int Load_487AA0(int fd, PTRINT a2);
    void Save_434B20(int fd);
    void Save_487BE0(int fd);
    void Relink_487BD0();               // 0x487BD0 slot +0x2C: the base 0x407FB0
    unsigned char Update_487C40();      // 0x487C40 slot +0x24: the base 0x435AD0
};
