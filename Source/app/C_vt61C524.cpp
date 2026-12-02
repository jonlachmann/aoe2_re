#include "C_vt61C524.hpp"

class S409DF0 {
public:
    char pad_00[0x24];
    float Get_409DF0();
};
class S409E00 {
public:
    char pad_00[0x28];
    float Get_409E00();
};

// 0x4013E0 — install the vtable at 0x61C524 and forward to 0x409630.
extern void sub_409630();
class S4013E0 {
public:
    void M_4013E0();
};

// 0x402EB0 — install the vtable at 0x61C71C and forward to 0x409630.
class S402EB0 {
public:
    void M_402EB0();
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td4013e0 {
public:
    void Other_4013e0();
};
class Sd401150 {
public:
    Sd401150* D_401150(int flags);
};

class Td402eb0 {
public:
    void Other_402eb0();
};
class Sd402DF0 {
public:
    Sd402DF0* D_402DF0(int flags);
};

class Td409630 {
public:
    void Other_409630();
};
class Sd4095E0 {
public:
    Sd4095E0* D_4095E0(int flags);
};

// --- 0x406330: mode write + node/data derived value pair.
class T406330Node {
public:
    char pad_00[0x14];
    unsigned short field_14;      // +0x14
};
class T406330Data {
public:
    char pad_00[0xc];
    void* field_0c;               // +0x0C
};
class Sc406330 {
public:
    char pad_00[8];
    T406330Data* field_08;        // +0x08
    char field_0c;                // +0x0C
    char pad_0d[0x2c - 0x0d];
    int field_2c;                 // +0x2C
    T406330Node* field_30;        // +0x30
    char pad_34[0x40 - 0x34];
    int field_40;                 // +0x40
    void M_406330(char a1);
};
MATCH_FUNC(0x401150)
Sd401150* Sd401150::D_401150(int flags)
{
    ((Td4013e0*)this)->Other_4013e0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4013E0)
void S4013E0::M_4013E0()
{
    *(void**)this = (void*)0x61C524;
    sub_409630();
}
MATCH_FUNC(0x402DF0)
Sd402DF0* Sd402DF0::D_402DF0(int flags)
{
    ((Td402eb0*)this)->Other_402eb0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x402EB0)
void S402EB0::M_402EB0()
{
    *(void**)this = (void*)0x61C71C;
    sub_409630();
}
MATCH_FUNC(0x406330)
void Sc406330::M_406330(char a1)
{
    this->field_0c = a1;
    if (a1 == 6)
    {
        // Both branches store field_2c directly; field_40 then copies it
        // (VC6 forwards the store through edx).
        if (this->field_30->field_14 == 0x10)
            this->field_2c = *(int*)(*(char**)((char*)this->field_08->field_0c + 0xa8) + 0x90);
        else
            this->field_2c = *(int*)(*(char**)((char*)this->field_08->field_0c + 0xa8) + 0x160);
        this->field_40 = this->field_2c;
    }
}
MATCH_FUNC(0x4095E0)
Sd4095E0* Sd4095E0::D_4095E0(int flags)
{
    ((Td409630*)this)->Other_409630();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x409DF0)
float S409DF0::Get_409DF0()
{
    return *(float*)((char*)this + 0x24);
}

MATCH_FUNC(0x409E00)
float S409E00::Get_409E00()
{
    return *(float*)((char*)this + 0x28);
}

MATCH_FUNC(0x409A00)
unsigned short C_vt61C524::Get_409A00()
{
    return *(unsigned short*)((char*)this + 0x4);
}

MATCH_FUNC(0x409A20)
bool C_vt61C524::M_409A20(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x409A30)
bool C_vt61C524::M_409A30(int a, int b)
{
    (void)a; (void)b;
    return false;
}

MATCH_FUNC(0x4015E0)
int C_vt61C524::M_4015E0()
{
    Vat_5C(1);
    return 1;
}

MATCH_FUNC(0x402960)
void C_vt61C524::M_402960(int a1)
{
    if (a1 != this->field_10)
    {
        int p = (int)this->field_08;
        *(int*)((char*)p + 0x164) = 0;
    }
    this->Hook_409AD0(a1);
}
