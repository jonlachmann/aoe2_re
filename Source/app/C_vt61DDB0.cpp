#include "C_vt61DDB0.hpp"


// 0x41A740 — call the thiscall helper then store the argument at +4.
class T41A690 {
public:
    void Other_41A690();
};
class S41A740 {
public:
    char pad_00[4];
    int field_04;                 // +4
    void M_41A740(int a1);
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td41a460 {
public:
    void Other_41a460();
};
class Sd41A440 {
public:
    Sd41A440* D_41A440(int flags);
};
MATCH_FUNC(0x41A440)
Sd41A440* Sd41A440::D_41A440(int flags)
{
    ((Td41a460*)this)->Other_41a460();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x41A740)
void S41A740::M_41A740(int a1)
{
    ((T41A690*)this)->Other_41A690();
    this->field_04 = a1;
}

MATCH_FUNC(0x41AAC0)
void C_vt61DDB0::M_41AAC0(int arg, int unused1, int unused2)
{
    (void)unused1; (void)unused2;
    for (N41AAC0* n = list_4; n; n = n->next_8)
        n->obj_0->Vat_28(arg, field_8);
}
