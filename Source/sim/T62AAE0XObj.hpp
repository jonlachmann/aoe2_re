// T62AAE0XObj.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T62AAE0XObj {
public:
    VD10(a) virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual float V38(float x, float y, float z);     // +0x38
    virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();
    virtual void b5(); virtual void b6(); virtual void b7();
    virtual void V70();                              // +0x70
    virtual void b9();
    VD10(c) VD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6();
    virtual void VE4();                              // +0xE4
    virtual void e8(); virtual void e9();
    VD10(f) VD10(g)
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6();
    virtual char V15C();                             // +0x15C
    virtual void h8(); virtual void h9();
    virtual void v5a(); virtual void v5b(); virtual void v5c();
    virtual void V174(float a, float b, float c, int d);   // +0x174
    VD10(j) virtual void v68();
    virtual void V1A4(int x, int y, int z);          // +0x1A4
    VD10(k0) VD10(k1) VD10(k2) VD10(k3) VD10(k4) VD10(k5) VD10(k6)
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5();
    virtual int V2D8();                              // +0x2D8
    virtual void V2DC(int on);                       // +0x2DC
    VD10(n0)
    virtual void V308(T62AAE0XObj* t, float x, float y, float z, int a, int b);   // +0x308
    virtual void n11(); virtual void n12(); virtual void n13();
    virtual void V318(void* act);                    // +0x318
    virtual void n15(); virtual void n16(); virtual void n17(); virtual void n18(); virtual void n19();
    VD10(n2)
    virtual void V358();                             // +0x358
    virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3();
    virtual void V36C(short* a, short* b, short* c, PTRINT d, int e);   // +0x36C
    int id_4;                     // +0x04
    T62AAE0XType* type_8;         // +0x08
    T62AAE0XPlayer* owner_c;      // +0x0C
    char pad_10[PAD(0x24 - 0x10, 40)];
    class TB5Kids* list_24; // +0x24
    char pad_28[0x36 - 0x28];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    char state_48;                // +0x48
    char pad_49;
    short w4c_pad;                // +0x4A
    short w4c;                    // +0x4C
    char pad_4e[PAD(0x78 - 0x4e, 66)];
    int group_78;                 // +0x78
    char pad_7c[PAD(0x184 - 0x7c, 348)];
    char b184;                    // +0x184
    char pad_185[PAD(0x1fc - 0x185, 167)];
    int f1fc;                     // +0x1FC
    int f200;                     // +0x200
    int f204;                     // +0x204
    char pad_208[4];
    int f20c;                     // +0x20C
    short w210;                   // +0x210
    char pad_212[PAD(0x220 - 0x212, 18)];
    int f220;                     // +0x220
    int M_52C040();
    void M_52C120();
    void M_52C240(int* a, int* b);
    char M_52B9C0(int a, float* x, float* y, T62AAE0XType* tt, T62AAE0XObj* t, float ox, float oy, float w, float h);
    void SetPos_52B820(float x, float y, float z);
    int EjectUnit_530460(T62AAE0XObj* u, float x, float y);
    void DropCarriedAt_530E00(int a);
    void AddCarried_530AD0(short a, short b);
    void DropCarried_530CA0(short a, short b);
    void Repair_536CE0(T62AAE0XObj* t);
    void Work_536E80(T62AAE0XObj* t, char a);
    void Transform_537CD0(int a);
};
