#include "C_vt62C9CC.hpp"


// sub_5E3100 (VA 0x5E3100, 20 bytes) - member: forwards the byte arg to the
// pointer at +0x34 (a settings store). Null does nothing.
class Tc5E3100;
class T47C1F0 {
public:
    char pad_00[0x8ecd];
    unsigned char field_8ecd;
    void Other_47C1F0(int v);
};

class Tc5E3100 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3100(int v);
};

// sub_5E3120 (VA 0x5E3120, 20 bytes) - member: forwards the arg to the pointer
// at +0x34 (the companion of sub_5E3100, a different store slot).
class Tc5E3120;
class T47C200 {
public:
    char pad_00[0x8ecd];
    void Other_47C200(int v);
};

class Tc5E3120 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3120(int v);
};

// 0x5E7CB0 — two-argument thiscall on the pointer field at +0x34.
class T47D8B0 {
public:
    void Other_47D8B0(int a1, int a2);
};
class S5E7CB0 {
public:
    char pad_00[0x34];
    T47D8B0* field_34;            // +0x34
    void M_5E7CB0(int a1);
};

MATCH_FUNC(0x5E3100)
void Tc5E3100::Other_5E3100(int v)
{
    if (field_34 != 0)
        ((T47C1F0*)field_34)->Other_47C1F0(v);
}

MATCH_FUNC(0x5E3120)
void Tc5E3120::Other_5E3120(int v)
{
    if (field_34 != 0)
        ((T47C200*)field_34)->Other_47C200(v);
}
MATCH_FUNC(0x5E7CB0)
void S5E7CB0::M_5E7CB0(int a1)
{
    this->field_34->Other_47D8B0(a1, 0);
}

MATCH_FUNC(0x5E68D0)
char C_vt62C9CC::Get_5E68D0()
{
    return *(char*)((char*)this + 0x29);
}

MATCH_FUNC(0x5E4380)
void C_vt62C9CC::M_5E4380(int arg)
{
    Vat_34(arg);
}

MATCH_FUNC(0x5E3BE0)
void C_vt62C9CC::M_5E3BE0(int a, int b, int c, int d)
{
    field_34->Vt_2(a, b, c, d);
}
