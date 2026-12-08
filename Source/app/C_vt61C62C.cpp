#include "C_vt61C62C.hpp"

// 0x402990 — three-argument constructor wrapper with type word 0xa.
extern char g_vt_61C62C;
#include "app/Tc4095A0.hpp"
class Sc402990 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc402990* Init_402990(int a1, int a2);
};
MATCH_FUNC(0x402990)
Sc402990* Sc402990::Init_402990(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C62C;
    this->type_04 = 0xa;
    return this;
}

// 0x4029C0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C62Cf;
extern void __stdcall sub_409600(int a1, int a2);
class Sc4029C0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc4029C0* Init_4029C0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4029C0)
Sc4029C0* Sc4029C0::Init_4029C0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C62Cf;
    this->type_04 = 0xa;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

extern int __cdecl rand_5FCA45();

// 0x402A00 — slot +0x1C: nothing when the flag is 0; otherwise drive the
// unit's +0x38 slot with its two fields and 9.0f, then set state 3.
MATCH_FUNC(0x402A00)
void C_vt61C62C::M_402A00(char a1)
{
    if (a1)
    {
        T402AF0Unit* u = unit_08;
        ((T402AUnitVt*)u)->U_38(u->f38_38, u->f3c_3c, 9.0f);
        M_402A40(3);
    }
    else
        M_402A40(3);
}

// 0x402A40 — slot +0x5C: set the state byte; in states 4/2 roll a 5..10 timer
// and notify the unit's +0x40 slot with target 0x38/0x34 (or the unit's +8
// object's +0x18 when zero); any other state clears the action list.
MATCH_FUNC(0x402A40)
void C_vt61C62C::M_402A40(unsigned char state)
{
    state_0c = state;
    int v;
    switch (state)
    {
    case 6:
        timer_2c = (float)(rand_5FCA45() * 10 / 32767 + 5);
        v = target_30->f38_38;
        if (v)
            ((T402AUnitVt*)unit_08)->U_40(v);
        else
            ((T402AUnitVt*)unit_08)->U_40(*(int*)(*(int*)((char*)unit_08 + 8) + 0x18));
        break;
    case 4:
        timer_2c = (float)(rand_5FCA45() * 10 / 32767 + 5);
        v = target_30->f34_34;
        if (v)
            ((T402AUnitVt*)unit_08)->U_40(v);
        else
            ((T402AUnitVt*)unit_08)->U_40(*(int*)(*(int*)((char*)unit_08 + 8) + 0x18));
        break;
    default:
        list_34->Clear_4058C0();
        return;
    }
}

// 0x402AF0 — slot +0x28 update: random wander (state 3 picks a map point and
// queues a 0x61CD2C move action), waits in states 4/6 on the action list.
MATCH_FUNC(0x402AF0)
char C_vt61C62C::Update_402AF0()
{
    if (timer_2c > 0.0)
        timer_2c -= unit_08->owner_0c->world_8c->dt_a8;

    switch (state_0c)
    {
    case 4:
        if (timer_2c <= 0.0)
            M_402A40(6);
        switch (list_34->State_10())
        {
        case 1:
        case 3:
            M_402A40(3);
            return 0;
        }
        break;
    case 6:
        if (timer_2c <= 0.0)
            M_402A40(4);
        switch (list_34->State_10())
        {
        case 1:
            M_402A40(3);
            break;
        }
        break;
    case 3:
    {
        T402AF0Map* map = unit_08->owner_0c->world_8c->map_34;
        x_20 = (float)(rand_5FCA45() * map->w_08 / 32767);
        y_24 = (float)(rand_5FCA45() * map->h_0c / 32767);
        z_28 = unit_08->z_40;
        if (x_20 <= 0.0f)
            x_20 = 1.0f;
        if (x_20 > (float)(map->w_08 - 1))
            x_20 = (float)(map->w_08 - 1);
        if (y_24 <= 0.0f)
            y_24 = 1.0f;
        if (y_24 > (float)(map->h_0c - 1))
            y_24 = (float)(map->h_0c - 1);
        T402AF0Move* m = new T402AF0Move(unit_08, x_20, y_24, z_28, target_30->field_24, unit_08->field_10);
        if (m == 0)
        {
            M_402A40(3);
            return 0;
        }
        list_34->M_405F00(m);
        M_402A40(4);
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td540780 {
public:
    void Other_540780();
};
class Sd403DC0 {
public:
    Sd403DC0* D_403DC0(int flags);
};
MATCH_FUNC(0x403DC0)
Sd403DC0* Sd403DC0::D_403DC0(int flags)
{
    ((Td540780*)this)->Other_540780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x409AD0 — slot +0x54: notify the owner world's old target before switching
// to the new one; a non-null new target stores its +4 id and gets the unit,
// this's +4 code and 0 through its +0xCC slot; null stores -1.
MATCH_FUNC(0x409AD0)
void C_vt61C62C::M_409AD0(T402AF0Unit* t)
{
    if (old_target_10 && old_target_10 != t)
    {
        T402AF0Ref* found = unit_08->owner_0c->world_8c->Find_5EA420(old_target_id_18);
        if (found)
            ((T409AD0Target*)found)->Td0(unit_08);
    }
    if (old_target_10 != t)
    {
        old_target_10 = t;
        if (t)
        {
            old_target_id_18 = *(int*)((char*)t + 4);
            ((T409AD0Target*)t)->Tcc(unit_08, *(short*)((char*)this + 4), 0);
        }
        else
        {
            old_target_id_18 = -1;
        }
    }
}

MATCH_FUNC(0x409A10)
int C_vt61C62C::M_409A10()
{
    return 0;
}

MATCH_FUNC(0x409CB0)
void C_vt61C62C::M_409CB0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}
