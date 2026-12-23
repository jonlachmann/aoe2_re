// T58AD40Unit.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T58AD40Unit {
public:
    VD100(a) VD100(b) VD10(c0)
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void Order_36C(short* a, short* b, short* c, PTRINT d, int e);   // +0x36C
    char pad_04[8 - 4];
    RGE_Master_Static_Object* type_8;          // +0x08
    T58AD40Owner* owner_c;        // +0x0C
    char pad_10[PAD(0x48 - 0x10, 80)];
    char state_48;                // +0x48
    char pad_49[PAD(0x220 - 0x49, 631)];
    int f220;                     // +0x220
    void AddCarried_530AD0(short a, int b);
    T58AD40Action* Get_52BDA0();
};
