// C_vt61CC40 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td406600 {
public:
    void Other_406600();
};
class Sd406530 {
public:
    Sd406530* D_406530(int flags);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x406670 — gate on a bool and two -1.0f bit patterns, dispatch slot +0x5C.
class Sc406670 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vat_5C(int v);

    char pad_04[0xc];             // +0x04..+0x10
    int field_10;                 // +0x10
    char pad_14[0xc];             // +0x14..+0x20
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    void M_406670(bool a1);
};

extern void __stdcall sub_4098D0(void* a1);
// 0x407300 — clear six 4-byte sub-fields through sub_4BEBD0.
class Sc407300 {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    void M_407300(void* a1);
};
MATCH_FUNC(0x406530)
Sd406530* Sd406530::D_406530(int flags)
{
    ((Td406600*)this)->Other_406600();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x406670)
void Sc406670::M_406670(bool a1)
{
    if (a1)
    {
        if (this->field_10 == 0)
        {
            if (this->field_20 == (int)0xbf800000 || this->field_24 == (int)0xbf800000)
            {
                Vat_5C(1);
                return;
            }
        }
        Vat_5C(3);
    }
    else
        Vat_5C(4);
}
MATCH_FUNC(0x407300)
void Sc407300::M_407300(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 4);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 4);
    sub_4BEBD0((int)a1, &this->field_54, 4);
}
