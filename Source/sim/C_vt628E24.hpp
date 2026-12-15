// C_vt628E24 — unit action, vtable 0x628E24 (dtor 0x548200), code 0x7C.
// +0x2C = progress against the unit type's +0x17E time, +0x40 = target.
#pragma once

#include "Function.hpp"

class T628E24Master {
public:
    char pad_00[0x104];
    float rate_104;               // +0x104 work rate
    char pad_108[0x17e - 0x108];
    short time_17e;               // +0x17E
    char pad_180[0x1fa - 0x180];
    short next_1fa;               // +0x1FA type made when done (-1 none)
};
class T628E24World { public: char pad_00[0xa8]; float dt_a8; };
class T628E24Player {
public:
    char pad_00[0x74];
    void** types_74;              // +0x74
    char pad_78[0x8c - 0x78];
    T628E24World* world_8c;       // +0x8C
};
class T628E24Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void Morph_5C(void* type);   // +0x5C
    int id_04;                    // +0x04
    T628E24Master* master_08;     // +0x08
    T628E24Player* owner_0c;      // +0x0C
};

class C_vt628E24 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetState_5C(unsigned char s);   // +0x5C
    int pad_04;
    T628E24Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0x0d];
    float progress_2c;            // +0x2C
    char pad_30[0x40 - 0x30];
    int f40;                      // +0x40 target
    unsigned char b44;            // +0x44
    void Save_548400(int file);                  // slot +0x14
    void SetCode_548440(unsigned char c);        // slot +0x5C
    void Percent_548550(short* pct);
    char Update_548490();
    C_vt628E24* D_548200(int flags);   // 0x548200 scalar deleting dtor
};
