// T58B050Player.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T58B050Player {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h)
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c();
    virtual void Queue_160(int a, int b, int c, float d, float e, PTRINT f, int g);   // +0x160
    char pad_04[0x74 - 4];
    T58B050Tech** techs_74;       // +0x74
    char pad_78[PAD(0x3aa - 0x78, 1050)];
    short w3aa;                   // +0x3AA
    char pad_3ac[0x7aa - 0x3ac];
    short w7aa;                   // +0x7AA
    int M_48F970();
    char M_59F980(short type, float f, int a);
    void SubCosts_5A3830(short a, int b);
};
