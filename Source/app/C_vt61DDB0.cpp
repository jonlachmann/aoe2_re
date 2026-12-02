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
extern void __cdecl sub_5F90B0(void* p);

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
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x41A460)
void C_vt61DDB0::Dtor_41A460()
{
    *(int*)this = 0x61ddb0;
    Clear_41A690();
    list_4 = 0;
    field_8 = 0;
}

MATCH_FUNC(0x41A690)
void C_vt61DDB0::Clear_41A690()
{
    N41AAC0* n = list_4;
    while (n) {
        N41AAC0* next = n->next_8;
        if (n->obj_0->M_41B010() && field_8)
            ((T52C130*)field_8)->M_52C130();
        if (n->obj_0)
            n->obj_0->Delete_0(1);
        sub_5F90B0(n);
        n = next;
    }
    list_4 = 0;
}

MATCH_FUNC(0x41A740)
void S41A740::M_41A740(int a1)
{
    ((T41A690*)this)->Other_41A690();
    this->field_04 = a1;
}

MATCH_FUNC(0x41A890)
void C_vt61DDB0::Update_41A890(float dt, float speed)
{
    N41AAC0** link = &list_4;
    N41AAC0* n = *link;
    while (n) {
        N41AAC0* next = n->next_8;
        n->obj_0->Update_0C(dt, speed);
        if (n->flags_5 & 1) {
            if (n->obj_0->Done_30()) {
                *link = n->next_8;
                if (n->obj_0->M_41B010() && field_8)
                    ((T52C130*)field_8)->M_52C130();
                if (n->obj_0)
                    n->obj_0->Delete_0(1);
                sub_5F90B0(n);
            }
        } else
            link = &n->next_8;
        n = next;
    }
}

MATCH_FUNC(0x41A910)
void C_vt61DDB0::Draw_41A910(short facing, short x, short y, short a4, short a5,
                             int a6, int a7)
{
    char skip = 0;
    unsigned char group = 0;
    for (N41AAC0* n = list_4; n; n = n->next_8) {
        if (skip) {
            if (n->group_4 == group)
                continue;
            skip = 0;
        }
        n->obj_0->Draw_10(facing, x, y, a4, a5, a6, a7, field_8);
        if ((n->flags_5 & 2) == 2) {
            skip = 1;
            group = n->group_4;
        }
    }
}

MATCH_FUNC(0x41AA30)
short C_vt61DDB0::Get_41AA30(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Get_1C();
    return 0;
}

MATCH_FUNC(0x41AA60)
char C_vt61DDB0::Get_41AA60(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Get_20();
    return 0;
}

MATCH_FUNC(0x41AA90)
void C_vt61DDB0::Set_41AA90(int id, int v)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            n->obj_0->Set_24(v);
}

MATCH_FUNC(0x41AAC0)
void C_vt61DDB0::M_41AAC0(int arg, int unused1, int unused2)
{
    (void)unused1; (void)unused2;
    for (N41AAC0* n = list_4; n; n = n->next_8)
        n->obj_0->Vat_28(arg, field_8);
}

MATCH_FUNC(0x41AAF0)
char C_vt61DDB0::M_41AAF0(int id, int v)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->M_2C(v);
    return 0;
}
