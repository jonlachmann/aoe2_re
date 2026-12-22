// T5E10Unit.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T5E10Unit {
public:
#define T5E10V(n) virtual void u##n##a(); virtual void u##n##b(); virtual void u##n##c(); \
    virtual void u##n##d();
    T5E10V(0) T5E10V(1) T5E10V(2)
    virtual void u3a(); virtual void u3b();
    virtual float Move_38(float x, float y, float a3);              // +0x38
    virtual void u3d();
    T5E10V(4) T5E10V(5) T5E10V(6) T5E10V(7) T5E10V(8) T5E10V(9) T5E10V(10) T5E10V(11)
    T5E10V(12) T5E10V(13)
#undef T5E10V
    virtual void Target_e0(T5E10Unit* t, int a2);                 // +0xE0
    char pad_04[4];
    E5E2Kind* kind_8;             // +0x08
    char pad_0c[4];
    RGE_Sprite* attr_10;          // +0x10
    char pad_14[4];
    T5E10Attr18* attr_18;         // +0x18
    char pad_1c[0x38 - 0x1c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x1c4 - 0x40];
    T5E10Unit* ref_1c4;           // +0x1C4
    char pad_1c8[0x21c - 0x1c8];
    unsigned char b21c;           // +0x21C
    void SetFacing_52C200(char v);
};
#endif
