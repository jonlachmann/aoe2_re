// T58B050Tech.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T58B050Tech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual unsigned char Can_24(T58B050Player* p, float x, float y, int* out, int a, int b, int c, int d, int e, int f, PTRINT g, int h);
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64();
    virtual RGE_Action_Object* Make_68(T58B050Player* p, float x, float y, int z, int w);   // +0x68
    char pad_04[PAD(0x10 - 4, 20)];
    short w10;                    // +0x10
    char pad_12[PAD(0x5a - 0x12, 108)];
    char b5a;                     // +0x5A
    char pad_5b[PAD(0x1f8 - 0x5b, 493)];
    short w1f8;                   // +0x1F8
};
