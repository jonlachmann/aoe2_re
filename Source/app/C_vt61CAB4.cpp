#include "C_vt61CAB4.hpp"

// 0x4057B0 — scalar deleting destructor (vtable 0x61CAB4 slot 0): run 0x4057D0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4057d0 {
public:
    void Other_4057d0();
};
class Sd4057B0 {
public:
    Sd4057B0* D_4057B0(int flags);
};
MATCH_FUNC(0x4057B0)
Sd4057B0* Sd4057B0::D_4057B0(int flags)
{
    ((Td4057d0*)this)->Other_4057d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

extern char g_vt_61CAB4f;
MATCH_FUNC(0x4057D0)
void C_vt61CAB4::Init_4057D0()
{
    *(void**)this = &g_vt_61CAB4f;
    this->Clear_4058C0();
    this->field_04 = 0;
    this->field_08 = 0;
}

// 0x4057F0 — load: clear, then append one object per saved nonzero type
// word, each made by slot +0x04 (fd, type).
extern void* __cdecl sub_5F8FF0(int a1, int a2);
void __cdecl sub_4BE980(int fd, char* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
class V4057F0 {
public:
    virtual void Vt_0();
    virtual char* Make_4(int fd, short type);   // slot +0x04
};
class O405880 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Save_14(int fd);               // slot +0x14
};
// Loop shape: the original keeps the read at the loop top with two back-edge
// jmps (this in edi, tail in ebx); VC6 rotates every for/while/goto form tried
// into a bottom-tested loop (permute.py plateau 70).
WIP_FUNC(0x4057F0)
void C_vt61CAB4::Load_4057F0(int fd)
{
    N4061C0* tail;
    short type;
    if (this->field_08 != 0)
        this->Clear_4058C0();
    tail = 0;
    for (;;)
    {
        sub_4BE980(fd, (char*)&type, 2);
        if (type == 0)
            break;
        char* obj = ((V4057F0*)this)->Make_4(fd, type);
        N4061C0* node = (N4061C0*)sub_5F8FF0(1, 8);
        node->obj_0 = obj;
        node->next_4 = 0;
        if (tail != 0)
            tail->next_4 = node;
        else
            this->field_08 = node;
        tail = node;
    }
}

// sub_405860 (VA 0x405860) - member: walks the list at +8 and calls virtual
// slot 0x10 on each node's object at +0.
// (The unit's action list C_vt61CAB4; C_vt61CE24.hpp calls it through its
// T4058C0Target view, which binds to this mangled name.)
struct N405860 {
    char* obj_0;
    N405860* next_4;
};
class T405860 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vat_10();
};
class T4058C0Target {
public:
    char pad_00[8];
    N405860* field_8;
    void Clear_405860();
};

MATCH_FUNC(0x405860)
void T4058C0Target::Clear_405860()
{
    N405860* n = field_8;
    while (n != 0) {
        ((T405860*)n->obj_0)->Vat_10();
        n = n->next_4;
    }
}

// 0x405880 — save: each object's slot +0x14, then a zero end word.
MATCH_FUNC(0x405880)
void C_vt61CAB4::Save_405880(int fd)
{
    short end;
    for (N4061C0* node = this->field_08; node != 0; node = node->next_4)
        ((O405880*)node->obj_0)->Save_14(fd);
    end = 0;
    sub_4BEBD0(fd, &end, 2);
}

MATCH_FUNC(0x4058C0)
void C_vt61CAB4::Clear_4058C0()
{
    while (this->field_08 != 0)
        this->Hook_405FD0();
}

#ifndef MATCHED_NATIVE
// 0x4058E0 — slot +0x04: load one action of the saved type (each class's
// (fd, owner) load ctor), 0 for unknown types.
#define LOADCLS(n, sz) class L##n { public: L##n(int fd, int owner); char pad_[sz]; };
LOADCLS(407360, 0x44)   // type 1
LOADCLS(4039B0, 0x40)   // type 4
LOADCLS(403CF0, 0x54)   // type 5
LOADCLS(406460, 0x60)   // type 8
LOADCLS(401000, 0x68)   // type 9
LOADCLS(402990, 0x40)   // type 10
LOADCLS(405680, 0x40)   // type 13
LOADCLS(406230, 0x44)   // type 0x15
#undef LOADCLS
class F4058E0 {
public:
    void* vtbl_00;
    int owner_04;                 // +0x04
    char* Make_4058E0(int fd, short type);
};
MATCH_FUNC(0x4058E0)
char* F4058E0::Make_4058E0(int fd, short type)
{
    switch (type) {
    case 9:
        return (char*)new L401000(fd, owner_04);
    case 10:
        return (char*)new L402990(fd, owner_04);
    case 4:
        return (char*)new L4039B0(fd, owner_04);
    case 5:
        return (char*)new L403CF0(fd, owner_04);
    case 8:
        return (char*)new L406460(fd, owner_04);
    case 1:
        return (char*)new L407360(fd, owner_04);
    case 0x15:
        return (char*)new L406230(fd, owner_04);
    case 13:
        return (char*)new L405680(fd, owner_04);
    case 2:
        return 0;
    }
    return 0;
}
#endif

#define G ((TGame405B70*)this->field_04)
// Base object factory; 0x545850 Make_545850 falls back here.
MATCH_FUNC(0x405B70)
TObj405B70* C_vt61CAB4::Make_405B70(TKey405B70* a1, TSrc405B70* a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    TObj405B70* r;
    switch (a1->type_6) {
    case 10:
        r = new T4029C0(G, a1, a3, a4, a5);
        break;
    case 7:
        if (G->Get_52BDA0()) {
            G->Get_52BDA0()->M_412BF0(0x258);
            if (a2)
                G->Get_52BDA0()->M_416D50(a2->field_04, a2->field_38, a2->field_3C, a2->field_40);
            else
                G->Get_52BDA0()->M_416D50(-1, a3, a4, a5);
        }
        if (a2)
            r = new T401170(G, a2, a1->field_34, a1->field_38, 0, a1->field_24,
                            G->field_08->field_158, G->field_08->field_144, G->field_08->field_14A);
        else
            r = new T4012F0(G, a3, a4, a5, a1->field_34, a1->field_38, 0, a1->field_24,
                            G->field_08->field_158, G->field_08->field_144, G->field_08->field_14A);
        break;
    case 4:
        r = new T4039E0(G, a1, a3, a4, a5);
        break;
    case 5:
        if (a2)
            r = new T403DE0(G, a1, a2);
        else
            r = new T403EF0(G, a1, a3, a4, a5);
        break;
    case 21:
        r = new T4062D0(G, a1);
        break;
    case 13:
        r = new T4056B0(G, a2);
        break;
    default:
        r = 0;
    }
    return r;
#else
    return 0;
#endif
}
#undef G

MATCH_FUNC(0x4060F0)
int C_vt61CAB4::Get_4060F0()
{
    N4061C0* n = this->field_08;
    if (n != 0)
        return ((T4061C0*)n->obj_0)->Vt_11();
    return 0;
}

MATCH_FUNC(0x406110)
int C_vt61CAB4::M_406110(int a1, int a2, int a3, int a4)
{
    N4061C0* n = this->field_08;
    if (n != 0)
        return ((T4061C0*)n->obj_0)->Vt_12(a1, a2, a3, a4);
    return 0;
}

MATCH_FUNC(0x406140)
int C_vt61CAB4::M_406140(int a1, int a2, int a3, int a4)
{
    N4061C0* n = this->field_08;
    if (n != 0)
        return ((T4061C0*)n->obj_0)->Vt_13(a1, a2, a3, a4);
    return 0;
}

// 0x4060A0 — the list is non-empty. Kept on its S4060A0 view (the native
// alias in host/matched_pe_aliases.cpp binds to that name). `? true : false`
// keeps the value in eax (mov/test/setne, no xor eax).
#include "app/S4060A0.hpp"
MATCH_FUNC(0x4060A0)
bool S4060A0::Check_4060A0()
{
    return this->field_8 ? true : false;
}

MATCH_FUNC(0x4060B0)
int C_vt61CAB4::Find_4060B0(int a1)
{
    N4061C0* n = this->field_08;
    while (n != 0)
    {
        short id = ((T4061C0*)n->obj_0)->Vt_6();
        if ((int)id == a1)
            return 1;
        n = n->next_4;
    }
    return 0;
}

MATCH_FUNC(0x406180)
void* C_vt61CAB4::Get_406180(int a1)
{
    N4061C0* n = this->field_08;
    while (n != 0)
    {
        short id = ((T4061C0*)n->obj_0)->Vt_6();
        if ((int)id == a1)
            return n->obj_0;
        n = n->next_4;
    }
    return 0;
}

// 0x406170 — the head node's first dword (the current action), 0 if empty.
MATCH_FUNC(0x406170)
int C_vt61CAB4::Get_406170()
{
    int* v1 = (int*)this->field_08;
    if (v1)
        return *v1;
    else
        return 0;
}

// 0x4061B0 — the current action's +0x30 dword, 0 if the list is empty.
MATCH_FUNC(0x4061B0)
int C_vt61CAB4::M_4061B0()
{
    char* obj = *(char**)((char*)this + 8);
    if (obj != 0)
        return *(int*)(*(char**)obj + 0x30);
    return 0;
}

extern void* __cdecl sub_5F8FF0(int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x405E60)
char C_vt61CAB4::M_405E60()
{
    N4061C0* node = this->field_08;
    if (node == 0)
        return 1;
    char result = ((T4061C0*)node->obj_0)->Vt_8();
    N4061C0* next = this->field_08->next_4;
    while (next != 0)
    {
        ((T4061C0*)next->obj_0)->Vt_9();
        next = next->next_4;
    }
    if (result == 1)
        this->Hook_405FD0();
    return result;
}

MATCH_FUNC(0x405EB0)
char C_vt61CAB4::M_405EB0()
{
    char result;
    N4061C0* node = this->field_08;
    if (node == 0)
    {
        result = 1;
    }
    else
    {
        result = ((T4061C0*)node->obj_0)->Vt_10();
        node = this->field_08;
        if (node != 0)
        {
            N4061C0* next = node->next_4;
            while (next != 0)
            {
                ((T4061C0*)next->obj_0)->Vt_9();
                next = next->next_4;
            }
            if (result == 1)
                this->Hook_405FD0();
        }
    }
    return result;
}

MATCH_FUNC(0x4061F0)
void C_vt61CAB4::M_4061F0(int a1, int a2, int a3)
{
    N4061C0* node = this->field_08;
    while (node != 0)
    {
        ((T4061C0*)node->obj_0)->Vat_44(a1, a2, a3);
        node = node->next_4;
    }
}

MATCH_FUNC(0x405F00)
void C_vt61CAB4::M_405F00(int a1)
{
    if (*(unsigned char*)((char*)this->field_04 + 0x48) > 2)
    {
        if (a1 != 0)
            ((T4061C0*)a1)->Vt_0(1);
    }
    else
    {
        N4061C0* node = (N4061C0*)sub_5F8FF0(1, 8);
        node->obj_0 = (char*)a1;
        node->next_4 = this->field_08;
        this->field_08 = node;
        ((T4061C0*)a1)->Vt_7(1);
    }
}

// 0x405F50 — append an object at the list tail (destroy it instead once the
// owner's +0x48 state is past 2), then notify it with slot +0x1C (1).
MATCH_FUNC(0x405F50)
void C_vt61CAB4::Append_405F50(int a1)
{
    if (*(unsigned char*)((char*)this->field_04 + 0x48) > 2)
    {
        if (a1 != 0)
            ((T4061C0*)a1)->Vt_0(1);
        return;
    }
    N4061C0* node = (N4061C0*)sub_5F8FF0(1, 8);
    node->next_4 = 0;
    node->obj_0 = (char*)a1;
    if (this->field_08 != 0)
    {
        for (N4061C0* p = this->field_08; p != 0; p = p->next_4)
        {
            if (p->next_4 == 0)
            {
                p->next_4 = node;
                break;
            }
        }
    }
    else
        this->field_08 = node;
    ((T4061C0*)a1)->Vt_7(1);
}

MATCH_FUNC(0x405FD0)
void C_vt61CAB4::Hook_405FD0()
{
    N4061C0* node = this->field_08;
    if (node != 0)
    {
        this->field_08 = node->next_4;
        if (node->obj_0 != 0)
            ((T4061C0*)node->obj_0)->Vt_0(1);
        sub_5F90B0(node);
        N4061C0* next = this->field_08;
        if (next != 0 && *(unsigned char*)((char*)this->field_04 + 0x48) < 3)
            ((T4061C0*)next->obj_0)->Vt_7(0);
    }
}

MATCH_FUNC(0x406060)
void C_vt61CAB4::M_406060(int a1)
{
    if (*(unsigned char*)((char*)this->field_04 + 0x48) > 2)
    {
        if (a1 != 0)
            ((T4061C0*)a1)->Vt_0(1);
    }
    else
    {
        N4061C0* node = (N4061C0*)sub_5F8FF0(1, 8);
        node->obj_0 = (char*)a1;
        node->next_4 = this->field_08;
        this->field_08 = node;
    }
}

MATCH_FUNC(0x406020)
void* C_vt61CAB4::M_406020()
{
    N4061C0* node = this->field_08;
    void* obj = 0;
    if (node != 0)
    {
        this->field_08 = node->next_4;
        obj = node->obj_0;
        sub_5F90B0(node);
        N4061C0* next = this->field_08;
        if (next != 0 && *(unsigned char*)((char*)this->field_04 + 0x48) < 3)
            ((T4061C0*)next->obj_0)->Vt_7(0);
    }
    return obj;
}

MATCH_FUNC(0x4061C0)
void C_vt61CAB4::M_4061C0(int v)
{
    N4061C0* n = field_08;
    while (n != 0) {
        ((T4061C0*)n->obj_0)->Vat_40(v);
        n = n->next_4;
    }
}

MATCH_FUNC(0x406220)
void C_vt61CAB4::Clear_406220(char* p)
{
    *p = 0;
}
