#include "C_vt629458.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54cde0 {
public:
    void Other_54cde0();
};
class Sd54CD10 {
public:
    Sd54CD10* D_54CD10(int flags);
};
// 0x54CC60 / 0x54CD30 — ctors (saved game / unit): base action 0x4095A0 /
// 0x409600, vptr 0x629458, code 0x78; +0x40 range (default by difficulty).
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54CC60Player { public: char pad_00[0x9c]; int f9c; };
class T54CC60Unit { public: char pad_00[0x0c]; T54CC60Player* owner_0c; };
class T54CC60Action {
public:
    T54CC60Action(int unit, int a2);
    T54CC60Action(int file, int unit, int a3);
    ~T54CC60Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T54CC60Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0x0d];
    float f2c;                    // +0x2C
    char pad_30[0x40 - 0x30];
};
class C_vt629458_54CC60 : public T54CC60Action {
public:
    C_vt629458_54CC60(int file, int unit);
    float f40;                    // +0x40
    unsigned char b44;            // +0x44
    unsigned char b45;            // +0x45
};
class C_vt629458_54CD30 : public T54CC60Action {
public:
    C_vt629458_54CD30(int unit);
    float f40;                    // +0x40
    unsigned char b44;            // +0x44
    unsigned char b45;            // +0x45
};
MATCH_FUNC(0x54CC60)
C_vt629458_54CC60::C_vt629458_54CC60(int file, int unit)
    : T54CC60Action(file, unit, 1)
{
    code_04 = 0x78;
    b44 = 0;
    b45 = 0;
    if (g_6611fc >= 9.33f)
        sub_4BE980(file, &f40, 4);
    else
        f40 = 2000.0f;
    if (state_0c == 7)
        g_6645c4->SetBound_422260(unit_08->owner_0c->f9c, (int)f2c);
}
#endif

MATCH_FUNC(0x54CD10)
Sd54CD10* Sd54CD10::D_54CD10(int flags)
{
    ((Td54cde0*)this)->Other_54cde0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CD30)
C_vt629458_54CD30::C_vt629458_54CD30(int unit)
    : T54CC60Action(unit, 1)
{
    code_04 = 0x78;
    b44 = 0;
    b45 = 0;
    switch (g_6645c4->Get_5BAD70()) {
    case 0:
    case 1:
    case 2:
        f40 = 2000.0f;
        break;
    case 4:
        f40 = 3500.0f;
        break;
    case 5:
        f40 = 4000.0f;
        break;
    case 3:
    default:
        f40 = 3000.0f;
        break;
    }
    f2c = f40;
}
#endif

MATCH_FUNC(0x54CF90)
void C_vt629458::M_54CF90(unsigned char v)
{
    if (v != 0)
        Vat_5C(2);
}
