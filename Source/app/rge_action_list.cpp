// rge_action_list.cpp: TU007 of the original link order (0x405790-0x406230), medium confidence; name: inferred: core vt:0x61CAB4 RGE_Action_List.
// Classes: vt:0x61CAB4; unit action list (RGE_Action_List)
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_405790.cpp, Source/app/C_vt61CAB4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_cluster_405790.cpp
#include "ptrint.h"
#include "C_cluster_405790.hpp"
#include "crt/crt_callees.hpp"

// ---- from Source/app/C_vt61CAB4.cpp
#include "C_vt61CAB4.hpp"
#include "app/C_vt61D2C0.hpp"   // the action base: the list calls its slots

// 0x4057B0 — scalar deleting destructor (vtable 0x61CAB4 slot 0): run 0x4057D0, free when flags & 1.

extern char g_vt_61CAB4f;

// 0x4057F0 — load: clear, then append one object per saved nonzero type
// word, each made by slot +0x04 (fd, type).
void __cdecl sub_4BE980(int fd, void* buf, int n);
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
    virtual void Save_14(PTRINT fd);               // slot +0x14
};

// sub_405860 (VA 0x405860) - member: walks the list at +8 and calls virtual
// slot 0x10 on each node's object at +0.
// (The unit's action list RGE_Action_List; C_vt61CE24.hpp calls it through its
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
#include "app/T4058C0Target.hpp"

// 0x4058E0 — slot +0x04: load one action of the saved type (each class's
// (fd, owner) load ctor), 0 for unknown types.
#define LOADCLS(n, sz) class L##n { public: L##n(int fd, PTRINT owner); char pad_[sz]; };
LOADCLS(407360, PAD(0x44, 104))   // type 1
LOADCLS(4039B0, PAD(0x40, 104))   // type 4
LOADCLS(403CF0, PAD(0x54, 120))   // type 5
LOADCLS(406460, PAD(0x60, 136))   // type 8
LOADCLS(401000, PAD(0x68, 160))   // type 9
LOADCLS(402990, PAD(0x40, 104))   // type 10
LOADCLS(405680, PAD(0x40, 104))   // type 13
LOADCLS(406230, PAD(0x44, 104))   // type 0x15
#undef LOADCLS

#define G ((TGame405B70*)this->owner_04)
#undef G

// 0x4060A0 — the list is non-empty. Kept on its S4060A0 view (the native
// alias in host/matched_pe_aliases.cpp binds to that name). `? true : false`
// keeps the value in eax (mov/test/setne, no xor eax).
#include "app/S4060A0.hpp"
#include "vtable.h"

MATCH_FUNC(0x405790)
C_cluster_405790* C_cluster_405790::Init_405790(PTRINT v)
{
    SET_VTABLE(this, 61CAB4);
    field_4 = v;
    field_8 = 0;
    return this;
}

MATCH_FUNC(0x4057B0)
RGE_Action_List* RGE_Action_List::D_4057B0(int flags)
{
    Init_4057D0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4057D0)
void RGE_Action_List::Init_4057D0()
{
    *(void**)this = &g_vt_61CAB4f;
    this->Clear_4058C0();
    this->owner_04 = 0;
    this->head_08 = 0;
}

// Loop shape: `return` (not `break`) on the end marker keeps the read at the
// loop top with two back-edge jmps, as in the original.
MATCH_FUNC(0x4057F0)
void RGE_Action_List::Load_4057F0(int fd)
{
    N4061C0* tail;
    short type;
    if (this->head_08 != 0)
        this->Clear_4058C0();
    tail = 0;
    while (1)
    {
        sub_4BE980(fd, &type, 2);
        if (type == 0)
            return;
        char* obj = ((V4057F0*)this)->Make_4(fd, type);
        N4061C0* node = (N4061C0*)calloc_5F8FF0(1, sizeof(N4061C0));
        node->obj_0 = (RGE_Action*)obj;
        node->next_4 = 0;
        if (tail != 0)
            tail->next_4 = node;
        else
            this->head_08 = node;
        tail = node;
    }
}

MATCH_FUNC(0x405860)
void T4058C0Target::Clear_405860()
{
    N405860* n = (N405860*)head_08;
    while (n != 0) {
        ((T405860*)n->obj_0)->Vat_10();
        n = n->next_4;
    }
}

// 0x405880 — save: each object's slot +0x14, then a zero end word.
MATCH_FUNC(0x405880)
void RGE_Action_List::Save_405880(PTRINT fd)
{
    short end;
    for (N4061C0* node = this->head_08; node != 0; node = node->next_4)
        ((O405880*)node->obj_0)->Save_14(fd);
    end = 0;
    sub_4BEBD0(fd, &end, 2);
}

MATCH_FUNC(0x4058C0)
void RGE_Action_List::Clear_4058C0()
{
    while (this->head_08 != 0)
        this->PopFront_405FD0();
}

MATCH_FUNC(0x4058E0)
char* RGE_Action_List::Make_4058E0(int fd, short type)
{
    switch (type) {
    case 9:
        return (char*)new L401000(fd, (*(PTRINT*)&owner_04));
    case 10:
        return (char*)new L402990(fd, (*(PTRINT*)&owner_04));
    case 4:
        return (char*)new L4039B0(fd, (*(PTRINT*)&owner_04));
    case 5:
        return (char*)new L403CF0(fd, (*(PTRINT*)&owner_04));
    case 8:
        return (char*)new L406460(fd, (*(PTRINT*)&owner_04));
    case 1:
        return (char*)new L407360(fd, (*(PTRINT*)&owner_04));
    case 0x15:
        return (char*)new L406230(fd, (*(PTRINT*)&owner_04));
    case 13:
        return (char*)new L405680(fd, (*(PTRINT*)&owner_04));
    case 2:
        return 0;
    }
    return 0;
}

#define G ((TGame405B70*)this->owner_04)
// Base object factory; 0x545850 Make_545850 falls back here.
MATCH_FUNC(0x405B70)
TObj405B70* RGE_Action_List::Make_405B70(TKey405B70* a1, TSrc405B70* a2, float a3, float a4, float a5)
{
    TObj405B70* r;
    switch (a1->type_6) {
    case 10:
        r = new T4029C0(G, a1, a3, a4, a5);
        break;
    case 7:
        if (G->Get_52BDA0()) {
            G->Get_52BDA0()->SetAction_412BF0(0x258);
            if (a2)
                G->Get_52BDA0()->M_416D50(a2->field_04, a2->field_38, a2->field_3C, a2->field_40);
            else
                G->Get_52BDA0()->M_416D50(-1, a3, a4, a5);
        }
        if (a2)
            r = new T401170(G, a2, a1->field_34, a1->field_38, 0, *(float*)&a1->field_24,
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
}

MATCH_FUNC(0x405E60)
char RGE_Action_List::M_405E60()
{
    N4061C0* node = this->head_08;
    if (node == 0)
        return 1;
    char result = node->obj_0->Vt_8();
    N4061C0* next = this->head_08->next_4;
    while (next != 0)
    {
        next->obj_0->Vt_9();
        next = next->next_4;
    }
    if (result == 1)
        this->PopFront_405FD0();
    return result;
}

MATCH_FUNC(0x405EB0)
char RGE_Action_List::Update_405EB0()
{
    char result;
    N4061C0* node = this->head_08;
    if (node == 0)
    {
        result = 1;
    }
    else
    {
        result = node->obj_0->Update_401930();
        node = this->head_08;
        if (node != 0)
        {
            N4061C0* next = node->next_4;
            while (next != 0)
            {
                next->obj_0->Vt_9();
                next = next->next_4;
            }
            if (result == 1)
                this->PopFront_405FD0();
        }
    }
    return result;
}

MATCH_FUNC(0x405F00)
void RGE_Action_List::Prepend_405F00(void* a1)
{
    if (*(unsigned char*)(this->owner_04 + OFF(RGE_Static_Object, 0x48, 112)) > 2)
    {
        if (a1 != 0)
            ((RGE_Action*)a1)->Delete_00(1);
    }
    else
    {
        N4061C0* node = (N4061C0*)calloc_5F8FF0(1, sizeof(N4061C0));
        node->obj_0 = (RGE_Action*)(char*)a1;
        node->next_4 = this->head_08;
        this->head_08 = node;
        ((RGE_Action*)a1)->M_401500(1);
    }
}

// 0x405F50 — append an object at the list tail (destroy it instead once the
// owner's +0x48 state is past 2), then notify it with slot +0x1C (1).
MATCH_FUNC(0x405F50)
void RGE_Action_List::Append_405F50(void* a1)
{
    if (*(unsigned char*)(this->owner_04 + OFF(RGE_Static_Object, 0x48, 112)) > 2)
    {
        if (a1 != 0)
            ((RGE_Action*)a1)->Delete_00(1);
        return;
    }
    N4061C0* node = (N4061C0*)calloc_5F8FF0(1, sizeof(N4061C0));
    node->next_4 = 0;
    node->obj_0 = (RGE_Action*)(char*)a1;
    if (this->head_08 != 0)
    {
        for (N4061C0* p = this->head_08; p != 0; p = p->next_4)
        {
            if (p->next_4 == 0)
            {
                p->next_4 = node;
                break;
            }
        }
    }
    else
        this->head_08 = node;
    ((RGE_Action*)a1)->M_401500(1);
}

MATCH_FUNC(0x405FD0)
void RGE_Action_List::PopFront_405FD0()
{
    N4061C0* node = this->head_08;
    if (node != 0)
    {
        this->head_08 = node->next_4;
        if (node->obj_0 != 0)
            node->obj_0->Delete_00(1);
        free_5F90B0(node);
        N4061C0* next = this->head_08;
        if (next != 0 && *(unsigned char*)(this->owner_04 + OFF(RGE_Static_Object, 0x48, 112)) < 3)
            next->obj_0->M_401500(0);
    }
}

MATCH_FUNC(0x406020)
void* RGE_Action_List::M_406020()
{
    N4061C0* node = this->head_08;
    void* obj = 0;
    if (node != 0)
    {
        this->head_08 = node->next_4;
        obj = node->obj_0;
        free_5F90B0(node);
        N4061C0* next = this->head_08;
        if (next != 0 && *(unsigned char*)(this->owner_04 + OFF(RGE_Static_Object, 0x48, 112)) < 3)
            next->obj_0->M_401500(0);
    }
    return obj;
}

MATCH_FUNC(0x406060)
void RGE_Action_List::M_406060(PTRINT a1)
{
    if (*(unsigned char*)(this->owner_04 + OFF(RGE_Static_Object, 0x48, 112)) > 2)
    {
        if (a1 != 0)
            ((RGE_Action*)a1)->Delete_00(1);
    }
    else
    {
        N4061C0* node = (N4061C0*)calloc_5F8FF0(1, sizeof(N4061C0));
        node->obj_0 = (RGE_Action*)(char*)a1;
        node->next_4 = this->head_08;
        this->head_08 = node;
    }
}

MATCH_FUNC(0x4060A0)
bool S4060A0::Check_4060A0()
{
    return this->field_8 ? true : false;
}

MATCH_FUNC(0x4060B0)
int RGE_Action_List::HasActionType_4060B0(int a1)
{
    N4061C0* n = this->head_08;
    while (n != 0)
    {
        short id = n->obj_0->Type_18();
        if ((int)id == a1)
            return 1;
        n = n->next_4;
    }
    return 0;
}

MATCH_FUNC(0x4060F0)
int RGE_Action_List::IsBusy_4060F0()
{
    N4061C0* n = this->head_08;
    if (n != 0)
        return n->obj_0->IsBusy_2C();
    return 0;
}

MATCH_FUNC(0x406110)
int RGE_Action_List::M_406110(RGE_Static_Object* t, float x, float y, float z)
{
    N4061C0* n = this->head_08;
    if (n != 0)
        return n->obj_0->MoveTo_30(t, x, y, z);
    return 0;
}

MATCH_FUNC(0x406140)
int RGE_Action_List::Retarget_406140(RGE_Static_Object* t, float x, float y, float z)
{
    N4061C0* n = this->head_08;
    if (n != 0)
        return n->obj_0->Work_34(t, x, y, z);
    return 0;
}

// 0x406170 — the head node's first dword (the current action), 0 if empty.
MATCH_FUNC(0x406170)
PTRINT RGE_Action_List::CurrentAction_406170()
{
    int* v1 = (int*)this->head_08;
    if (v1)
        return *v1;
    else
        return 0;
}

MATCH_FUNC(0x406180)
void* RGE_Action_List::FindByType_406180(int a1)
{
    N4061C0* n = this->head_08;
    while (n != 0)
    {
        short id = n->obj_0->Type_18();
        if ((int)id == a1)
            return n->obj_0;
        n = n->next_4;
    }
    return 0;
}

// 0x4061B0 — the current action's +0x30 dword, 0 if the list is empty.
MATCH_FUNC(0x4061B0)
PTRINT RGE_Action_List::CurrentTask_4061B0()
{
    RGE_Action** obj = (RGE_Action**)this->head_08;
    if (obj != 0)
        return (PTRINT)(*obj)->task_30;
    return 0;
}

MATCH_FUNC(0x4061C0)
void RGE_Action_List::M_4061C0(O_409BD0* v)
{
    N4061C0* n = head_08;
    while (n != 0) {
        n->obj_0->M_409BD0(v);
        n = n->next_4;
    }
}

MATCH_FUNC(0x4061F0)
void RGE_Action_List::RemapTasks_4061F0(O_409BD0* a1, E_409BD0* a2, E_409BD0* a3)
{
    N4061C0* node = this->head_08;
    while (node != 0)
    {
        node->obj_0->V_44(a1, a2, a3);
        node = node->next_4;
    }
}

MATCH_FUNC(0x406220)
void RGE_Action_List::Clear_406220(char* p)
{
    *p = 0;
}
