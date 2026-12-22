#include "C_vt61DDB0.hpp"
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);   // calloc


// 0x41A740 — call the thiscall helper then store the argument at +4.
#include "app/C_vt61DDB0.hpp"

// 0x41A420 — ctor: vtable 0x61DDB0, empty list, owner v (caller 0x527500).
MATCH_FUNC(0x41A420)
RGE_Active_Sprite_List* RGE_Active_Sprite_List::Init_41A420(int v)
{
    *(int*)this = 0x61ddb0;
    list_4 = 0;
    object_8 = (RGE_Static_Object*)v;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x41A440)
RGE_Active_Sprite_List* RGE_Active_Sprite_List::D_41A440(int flags)
{
    Dtor_41A460();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x41A460)
void RGE_Active_Sprite_List::Dtor_41A460()
{
    *(int*)this = 0x61ddb0;
    Clear_41A690();
    list_4 = 0;
    object_8 = 0;
}

// 0x41A480 — load: read a flag byte and hand it to slot +0x30 until that
// returns 0, then reverse the list (records were prepended).
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x41A480)
void RGE_Active_Sprite_List::Load_41A480(int fd, int a2)
{
    char flag;
    do
        sub_4BE980(fd, &flag, 1);
    while (((V41A480*)this)->Load_30(fd, flag, a2));
    N41AAC0* prev = 0;
    while (list_4)
    {
        N41AAC0* next = list_4->next_8;
        list_4->next_8 = prev;
        prev = list_4;
        list_4 = next;
    }
    list_4 = prev;
}

// 0x41A4E0 — slot +0x30: load one sprite record by its flag byte (0 = end,
// 1 = plain sprite 0x41AD20, 2 = animated sprite 0x41B190), prepend it and,
// from data version 9.23 on, read its group/flags/count bytes.
// local view kept: the sprite load ctors need real C++ ctors for the new EH states.
class S41A4E0Plain { public: S41A4E0Plain(int fd, int a2); char pad_00[0x18]; };
class S41A4E0Anim { public: S41A4E0Anim(int fd, int a2); char pad_00[0x2c]; };
extern float g_6611fc;
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41A4E0)
char RGE_Active_Sprite_List::Load_41A4E0(int fd, unsigned char flag, int a2)
{
    N41AAC0* n;
    switch (flag)
    {
    case 0:
        return 0;
    case 1:
        n = (N41AAC0*)sub_5F8FF0(0xc, 1);
        n->obj_0 = (T41AAC0*)new S41A4E0Plain(fd, a2);
        n->next_8 = list_4;
        if (g_6611fc >= 9.23)
        {
            sub_4BE980(fd, &n->group_4, 1);
            sub_4BE980(fd, &n->flags_5, 1);
            sub_4BE980(fd, &n->count_6, 1);
        }
        list_4 = n;
        break;
    case 2:
        n = (N41AAC0*)sub_5F8FF0(0xc, 1);
        n->obj_0 = (T41AAC0*)new S41A4E0Anim(fd, a2);
        n->next_8 = list_4;
        if (g_6611fc >= 9.23)
        {
            sub_4BE980(fd, &n->group_4, 1);
            sub_4BE980(fd, &n->flags_5, 1);
            sub_4BE980(fd, &n->count_6, 1);
        }
        list_4 = n;
        break;
    }
    return 1;
}
#endif

// 0x41A630 — save: each sprite (slot +0x08) with its group/flags/count bytes,
// then a 0 terminator byte.
MATCH_FUNC(0x41A630)
void RGE_Active_Sprite_List::Save_41A630(int fd)
{
    char end = 0;
    for (N41AAC0* n = list_4; n; n = n->next_8)
    {
        n->obj_0->Save_08(fd);
        sub_4BEBD0(fd, &n->group_4, 1);
        sub_4BEBD0(fd, &n->flags_5, 1);
        sub_4BEBD0(fd, &n->count_6, 1);
    }
    sub_4BEBD0(fd, &end, 1);
}

MATCH_FUNC(0x41A690)
void RGE_Active_Sprite_List::Clear_41A690()
{
    N41AAC0* n = list_4;
    while (n) {
        N41AAC0* next = n->next_8;
        if (n->obj_0->M_41B010() && object_8)
            object_8->Set_52C130();
        if (n->obj_0)
            n->obj_0->Delete_0(1);
        sub_5F90B0(n);
        n = next;
    }
    list_4 = 0;
}

// 0x41A6F0 — re-add every sprite of the list into a fresh list (0x41A760),
// keep the old list and return the rebuilt one.
MATCH_FUNC(0x41A6F0)
N41AAC0* RGE_Active_Sprite_List::Rebuild_41A6F0()
{
    N41AAC0* old = list_4;
    list_4 = 0;
    for (N41AAC0* n = old; n; n = n->next_8)
        Add_41A760((RGE_Sprite*)n->obj_0->id_04, n->group_4, n->obj_0->x_0c,
                   n->obj_0->y_10, 0);
    N41AAC0* r = list_4;
    list_4 = old;
    return r;
}

MATCH_FUNC(0x41A740)
void RGE_Active_Sprite_List::M_41A740(int a1)
{
    (this)->Clear_41A690();
    (*(int*)&this->list_4) = a1;
}

// Add a sprite for `g` (or bump the existing one's reference count), keeping
// the list ordered by draw group. One cursor p for both walks (head read
// twice); the insert walk is `while (1) { if (...) break; ... }`, unrotated.
MATCH_FUNC(0x41A760)
void RGE_Active_Sprite_List::Add_41A760(RGE_Sprite* g, unsigned char group, int a3, int a4, int a5)
{
    if (g == 0)
        return;
    if (g->Small_5267D0() && object_8)
        object_8->Set_52C130();
    N41AAC0** link = &list_4;
    N41AAC0* p;
    for (p = list_4; p; p = p->next_8) {
        if (p->obj_0->id_04 == (int)g) {
            p->count_6++;
            return;
        }
    }
    p = list_4;
    while (1) {
        if (p == 0 || p->group_4 >= group)
            break;
        link = &p->next_8;
        p = p->next_8;
    }
    N41AAC0* node = (N41AAC0*)sub_5F8FF0(0xc, 1);
    node->obj_0 = ((T41AAC0*)g->MakeSprite_526710((int)object_8, a5));
    node->obj_0->Init_04(a3, a4);
    node->group_4 = group;
    node->next_8 = *link;
    node->flags_5 = 0;
    *link = node;
}

// Drop one reference to the sprite with key `id`; the last one unlinks and
// deletes it.
MATCH_FUNC(0x41A820)
void RGE_Active_Sprite_List::Remove_41A820(int id)
{
    N41AAC0** link = &list_4;
    for (N41AAC0* n = *link; n; n = n->next_8) {
        if (n->obj_0->id_04 == id) {
            if (n->count_6 > 0) {
                n->count_6--;
                return;
            }
            *link = n->next_8;
            if (n->obj_0->M_41B010() && object_8)
                object_8->Set_52C130();
            if (n->obj_0)
                n->obj_0->Delete_0(1);
            sub_5F90B0(n);
            return;
        }
        link = &n->next_8;
    }
}

MATCH_FUNC(0x41A890)
void RGE_Active_Sprite_List::Update_41A890(float dt, float speed)
{
    N41AAC0** link = &list_4;
    N41AAC0* n = *link;
    while (n) {
        N41AAC0* next = n->next_8;
        n->obj_0->Update_0C(dt, speed);
        if (n->flags_5 & 1) {
            if (n->obj_0->Done_30()) {
                *link = n->next_8;
                if (n->obj_0->M_41B010() && object_8)
                    object_8->Set_52C130();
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
void RGE_Active_Sprite_List::Draw_41A910(short facing, short x, short y, short a4, short a5,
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
        n->obj_0->Draw_10(facing, x, y, a4, a5, a6, a7, (int)object_8);
        if ((n->flags_5 & 2) == 2) {
            skip = 1;
            group = n->group_4;
        }
    }
}

MATCH_FUNC(0x41A9A0)
void RGE_Active_Sprite_List::M_41A9A0(int a1, short x, short y, int a4, int a5)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        n->obj_0->Vt_14(a1, x, y, a4, a5, (int)object_8);
}

MATCH_FUNC(0x41A9F0)
void RGE_Active_Sprite_List::M_41A9F0(int a1, short x, short y, int a4, int a5, char a6)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        n->obj_0->Vt_18(a1, x, y, a4, a5, a6);
}

MATCH_FUNC(0x41AA30)
short RGE_Active_Sprite_List::Get_41AA30(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Get_1C();
    return 0;
}

MATCH_FUNC(0x41AA60)
char RGE_Active_Sprite_List::Get_41AA60(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Get_20();
    return 0;
}

MATCH_FUNC(0x41AA90)
void RGE_Active_Sprite_List::Set_41AA90(int id, int v)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            n->obj_0->Set_24(v);
}

MATCH_FUNC(0x41AAC0)
void RGE_Active_Sprite_List::M_41AAC0(int arg, int unused1, int unused2)
{
    (void)unused1; (void)unused2;
    for (N41AAC0* n = list_4; n; n = n->next_8)
        n->obj_0->Vat_28(arg, (int)object_8);
}

MATCH_FUNC(0x41AAF0)
char RGE_Active_Sprite_List::M_41AAF0(int id, int v)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->M_2C(v);
    return 0;
}

MATCH_FUNC(0x41AB20)
bool RGE_Active_Sprite_List::Done_41AB20(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Done_30();
    return 0;
}

MATCH_FUNC(0x41AB50)
short RGE_Active_Sprite_List::Get_41AB50(int id, int v)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->Get_34(v);
    return 0;
}

MATCH_FUNC(0x41AB80)
char RGE_Active_Sprite_List::M_41AB80(int a1, int a2, int a3, int a4, int id, int a6)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
            return n->obj_0->M_38(a1, a2, a3, a4, a6);
    return 0;
}

// 0x41ABD0 — smallest 0x41B000 value over the sprites (20 when empty).
MATCH_FUNC(0x41ABD0)
unsigned char RGE_Active_Sprite_List::Min_41ABD0()
{
    unsigned char m = 0x14;
    for (N41AAC0* n = list_4; n; n = n->next_8)
    {
        unsigned char v = n->obj_0->M_41B000();
        if (v < m)
            m = v;
    }
    return m;
}

// 0x41AC00 — set the +0x05 flags byte of the node whose sprite has key id;
// returns the node (0 when none).
MATCH_FUNC(0x41AC00)
N41AAC0* RGE_Active_Sprite_List::Set_41AC00(int id, unsigned char value)
{
    N41AAC0* result = list_4;
    while (result) {
        if (result->obj_0->id_04 == id) {
            result->flags_5 = value;
            break;
        }
        result = result->next_8;
    }
    return result;
}

MATCH_FUNC(0x41AC30)
char RGE_Active_Sprite_List::M_41AC30(int id)
{
    for (N41AAC0* n = list_4; n; n = n->next_8)
        if (n->obj_0->id_04 == id)
        {
            n->obj_0->Set_24(0);
            return 1;
        }
    return 0;
}

// 0x41B000 / 0x41B010 — sprite accessors through the +0x04 graphic object
// (0x526430 byte, 20 when absent; 0x5267D0 int, 0 when absent). +0x04 holds a
// guest pointer in an int field, so the bodies are guest-only.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_525610.hpp"   // folded: CC40Sprite, G41A760, S406830, T48F6A0Sub, T48F860Sub, T526430
#include "sim/C_cluster_525610.hpp"
MATCH_FUNC(0x41B000)
unsigned char T41AAC0::M_41B000()
{
    if (id_04)
        return ((RGE_Sprite*)id_04)->MinType_526430();
    return 20;
}

MATCH_FUNC(0x41B010)
int T41AAC0::M_41B010()
{
    if (id_04)
        return ((RGE_Sprite*)id_04)->Small_5267D0();
    return 0;
}
#endif
