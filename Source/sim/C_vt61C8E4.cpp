#include "C_vt61C8E4.hpp"

extern void __stdcall sub_409600(int a1, int a2);
// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;
class Sc403EF0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    char byte_44;                 // +0x44
    char byte_45;                 // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4c
    char byte_50;                 // +0x50
    char byte_51;                 // +0x51
    Sc403EF0* Init_403EF0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x403EF0)
Sc403EF0* Sc403EF0::Init_403EF0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C8E4f;
    this->type_04 = 5;
    this->field_20 = a3;
    this->field_24 = a4;
    this->byte_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->byte_50 = 0;
    this->byte_51 = 0;
    this->field_28 = a5;
    this->field_40 = -1;
    this->byte_44 = 1;
    return this;
}

extern void __stdcall sub_4098D0(void* a1);
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
// 0x403F50 — clear six sub-fields then the +0x51 byte.
class Sc403F50 {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    char field_44;                // +0x44
    char field_45;                // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    char field_50;                // +0x50
    char field_51;                // +0x51
    void M_403F50(void* a1);
};
MATCH_FUNC(0x403F50)
void Sc403F50::M_403F50(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 1);
    sub_4BEBD0((int)a1, &this->field_45, 1);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 1);
    sub_4BEBD0((int)a1, &this->field_51, 1);
}

// 0x4053A0 / 0x4053F0 — the work-rate pickers called from the 0x4040D0
// slot (ecx = this): the target record's alternate value while the unit
// carries its resource, else the default (cf. C_vt628D40 0x547EF0/0x547F20).
extern float g_61c584;
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
class T4053A0Node {
public:
    char pad_00[0x14];
    unsigned short field_14;      // +0x14
    char pad_16[0x1e];
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
};
// Data at [this+0x08] used by the same guards.
class T4053A0Data {
public:
    char pad_00[0x44];
    float field_44;               // +0x44
    char pad_48[4];
    unsigned short field_4c;      // +0x4C
};

// 0x4053A0 — guard on the +0x30 node id, then float threshold lookup.
class Sc4053A0 {
public:
    char pad_00[8];
    T4053A0Data* field_08;        // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
    int M_4053A0();
};
MATCH_FUNC(0x4053A0)
int Sc4053A0::M_4053A0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        T4053A0Data* data = this->field_08;
        if (data->field_4c == id)
        {
            int value = (int)data->field_44;
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return node->field_34;
}

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};
class Sc4053F0 {
public:
    char pad_00[8];
    void* field_08;               // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int M_4053F0();
};
MATCH_FUNC(0x4053F0)
int Sc4053F0::M_4053F0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        void* data = this->field_08;
        if (id == *(unsigned short*)((char*)data + 0x4c))
        {
            int value = (int)*(float*)((char*)data + 0x44);
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return ((T4053F0Inner*)*(int*)((char*)this->field_08 + 8))->field_18;
}

MATCH_FUNC(0x54BE10)
int C_vt61C8E4::M_54BE10()
{
    Vat_5C(2);
    return 1;
}
