// T58AD40Owner.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T58AD40Owner {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i)
    virtual void v5a();
    virtual void M_16C(int a, int b, int c, int d);   // +0x16C
    char pad_04[0x74 - 4];
    T58AD40Tech** techs_74;       // +0x74
    char pad_78[PAD(0x1068 - 0x78, 4320)];
    T58AD40Ai* ai_1068;           // +0x1068
};
