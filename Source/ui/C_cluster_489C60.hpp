// C_cluster_489C60 — this-edge cluster around the 0x488850 per-tick update:
// an oriented frame (position +0x34, axes +0x40/+0x4C/+0x58, previous copy
// at +0x04) with vector helpers. Partial layout.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"   // Vector3, Matrix3

class C_cluster_489C60 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37();
    virtual void Changed_98(int a, int b);   // +0x98

    Vector3 prev_04[4];           // +0x04 copy of +0x34..+0x63 (0x488850)
    Vector3 pos_34;               // +0x34
    Vector3 axis_40;              // +0x40
    Vector3 axis_4c;              // +0x4C
    Vector3 axis_58;              // +0x58
    float field_64;               // +0x64
    float field_68;               // +0x68
    float speed_6c;               // +0x6C
    char pad_70[0x78 - 0x70];
    float accel_78;               // +0x78
    char pad_7c[PAD(0x9c - 0x7c, 36)];
    float angleScale_9c;               // +0x9C angle scale

    Vector3 Advance_489C60(Vector3* p, Vector3* dir, float dt);
    int Dir_489CD0(Vector3* from, Vector3* to, Vector3* out);
    float Turn_489D40(Vector3* a1, Vector3* a2, float a3, int clamp);
    int Side_489DD0(Vector3* a1, Vector3* a2, Vector3* a3, PTRINT unused);
    double MultiplyAdd_489EE0(float addend, float factorA, float factorB,
                              PTRINT unused);
    void Move_489EF0(float d);
    void Move_489F50(float d);
    void Move_489FB0(float d);
    void Rotate_48A010(float angle);
    void Save_48A110(int fd);
    void Load_48A260(int fd);
};
