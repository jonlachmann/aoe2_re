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
extern void __cdecl sub_5F90B0(void* p);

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
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x401170 — move-to action constructor (type 9): base 0x409600(unit, 1),
// target (a garrison's container when the actor's speed is positive and the
// target is a type-0x50 object with one), destination point, and the
// defaults the actor's master object supplies for zero arguments.
class B401170 {
public:
    B401170(U61C524* unit, int a2);   // 0x409600
    ~B401170();
    virtual void V0();
};
class T_401170 : public B401170 {
public:
    short type_04;                // +0x04
    char pad_06[2];
    U61C524* unit_08;             // +0x08
    char pad_0c[0x20 - 0x0c];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    char pad_2c[0x40 - 0x2c];
    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    float field_4c;               // +0x4C
    int field_50;                 // +0x50
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float field_5c;               // +0x5C
    float field_60;               // +0x60
    float field_64;               // +0x64

    T_401170(U61C524* unit, U61C524* target, int a3, int a4, int a5, float a6,
             int a7, short a8, short a9);
    void M_402960(U61C524* t);
};
MATCH_FUNC(0x401170)
T_401170::T_401170(U61C524* unit, U61C524* target, int a3, int a4, int a5, float a6,
                   int a7, short a8, short a9)
    : B401170(unit, 1)
{
    this->type_04 = 9;
    if (this->unit_08->master_08->field_138 > 0.0f &&
        target->master_08->type_04 == 0x50 && target->field_1c4 != 0)
        target = target->field_1c4;
    M_402960(target);
    if (target != 0)
    {
        this->field_5c = *(float*)&target->field_38;
        this->field_60 = *(float*)&target->field_3c;
        this->field_64 = *(float*)&target->field_40;
    }
    else
    {
        this->field_5c = -1.0f;
        this->field_60 = -1.0f;
        this->field_64 = -1.0f;
    }
    this->field_20 = -1.0f;
    this->field_24 = -1.0f;
    this->field_28 = -1.0f;
    this->field_40 = a3;
    this->field_44 = a4;
    this->field_48 = a5;
    this->field_4c = a6;
    this->field_50 = a7;
    this->field_54 = a8;
    this->field_56 = a9;
    this->field_58 = 0;
    this->field_5a = 0;
    if (target != 0 && target->owner_0c == unit->owner_0c)
        this->field_59 = 1;
    else
        this->field_59 = 0;
    if (!a3)
    {
        M61C524* m = this->unit_08->master_08;
        if (m->field_cc)
            this->field_40 = m->field_cc;
        else
            this->field_40 = m->field_c8;
    }
    if (!a4)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_44 = m->field_11c;
    }
    if (!a5)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_48 = m->field_18;
    }
    if (a6 == 0.0f)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_4c = *(float*)&m->field_134;
    }
}
#endif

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
        sub_5F90B0(this);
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
        sub_5F90B0(this);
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
    SetState_4015F0(1);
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

// Register-only diff: the last two SetState_4015F0(0xd)/SetState_4015F0(6) blocks load the
// vtable into eax/edx swapped vs the original (tried 5 if/else/goto shapes).
WIP_FUNC(0x401500)
void C_vt61C524::M_401500(char a1)
{
    int out;
    if (this->field_08->Get_52BDA0() == 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (this->field_08->field_20 != 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (a1)
        this->field_08->field_164 = 0;
    out = -1;
    int r = M_402230(&out);
    if (r == 2)
        SetState_4015F0(0xd);
    if (this->field_08->V_118() != 0.0f)
    {
        if (this->field_08->Get_52BDA0()->V_C8(this->field_18))
        {
            SetState_4015F0(4);
            return;
        }
    }
    if (r != 0 || out == 1)
        SetState_4015F0(6);
    else
        SetState_4015F0(0xd);
}

MATCH_FUNC(0x402850)
void C_vt61C524::M_402850()
{
    if (this->field_10 != 0)
    {
        this->field_08->V_338(this->field_10, this->field_08);
        this->field_58 = 0;
        return;
    }
    this->field_08->V_334(this->field_20, this->field_24, this->field_28, this->field_08);
    this->field_58 = 0;
}

class D61C524 { public: virtual void Delete(int flags); };

MATCH_FUNC(0x409560)
int C_vt61C524::M_409560()
{
    if (field_20 != -1.0f)
        return field_08->Zone_52BDB0((int)field_20, (int)field_24) & 0xff;
    return -1;
}

MATCH_FUNC(0x409630)
void C_vt61C524::Dtor_409630()
{
    *(void**)this = (void*)0x61D2C0;
    this->Hook_409AD0(0);
    this->C_vt61C524::M_409B50(0);
    if (this->field_34 != 0)
    {
        ((D61C524*)this->field_34)->Delete(1);
        this->field_34 = 0;
    }
}

MATCH_FUNC(0x4097C0)
int C_vt61C524::M_4097C0(U61C524* a1)
{
    this->field_04 = 0;
    this->field_08 = a1;
    this->state_0c = 0;
    this->field_10 = 0;
    this->target_14 = 0;
    this->field_20 = 0;
    this->field_24 = 0;
    this->field_28 = 0;
    this->field_2c = 0;
    this->field_30 = 0;
    this->field_34 = M_409810((int)a1);
    this->field_38 = 0;
    this->field_3c = 0;
    this->field_3d = 0;
    return 1;
}

#ifndef MATCHED_NATIVE
class N409810 {
public:
    N409810(U61C524* u);
    int f0, f4, f8;
};
#endif

MATCH_FUNC(0x409810)
C_vt61CAB4* C_vt61C524::M_409810(int a1)
{
#ifndef MATCHED_NATIVE
    return (C_vt61CAB4*)new N409810(this->field_08);
#else
    return 0;
#endif
}

MATCH_FUNC(0x409B50)
void C_vt61C524::M_409B50(U61C524* t)
{
    if (this->target_14 != 0 && this->target_14 != t)
    {
        U61C524* u = this->field_08->owner_0c->world_8c->Get_5EA420(this->target_id_1c);
        if (u != 0)
            u->V_D0(this->field_08);
    }
    if (this->target_14 != t)
    {
        this->target_14 = t;
        if (t != 0)
        {
            this->target_id_1c = t->id_04;
            t->V_CC(this->field_08, this->field_04, 0);
            return;
        }
        this->target_id_1c = -1;
    }
}

MATCH_FUNC(0x409E20)
U61C524* C_vt61C524::M_409E20()
{
    if (this->field_18 >= 0)
        return this->field_08->owner_0c->world_8c->Get_5EA420(this->field_18);
    return 0;
}

#ifndef MATCHED_NATIVE
// Actions the move-to action queues on its +0x34 list (0x4073F0 move to a
// point, 0x407460 move to an object); both are 0x44 bytes.
class N4073F0 {
public:
    N4073F0(U61C524* unit, float x, float y, float z, int a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class N407460 {
public:
    N407460(U61C524* unit, int target, int a3, int a4);
    char pad_00[0x44];
};
class Q4015F0 { public: void Clear_4058C0(); void M_405F00(int a); };
#endif

// State change: 2 resets the retry count; 4/5/11 (re)queue the sub-move
// (to the stored point for 5/11, else to the target, the +0x20 point or the
// +0x5C point), giving up with state 1 when there is nothing to move to;
// 6 runs the 0x402230 step; 7 and 1/13/14 restart the actor's 0x40 slot.
MATCH_FUNC(0x4015F0)
void C_vt61C524::SetState_4015F0(unsigned char st)
{
#ifndef MATCHED_NATIVE
    ((Q4015F0*)field_34)->Clear_4058C0();
    state_0c = st;
    switch (st)
    {
    case 2:
        field_5a = 0;
        return;
    case 4:
    case 5:
    case 11:
    {
        if (field_5a > 0)
            field_5a--;
        N4073F0* a;
        if (st == 5)
            a = new N4073F0(field_08, field_5c, field_60, field_64, field_4c, field_40);
        else if (st == 11)
            a = new N4073F0(field_08, field_5c, field_60, field_64, 0, field_40);
        else if (field_10 != 0)
            a = (N4073F0*)new N407460(field_08, field_10, field_4c, field_40);
        else if (field_20 != -1.0f)
            a = new N4073F0(field_08, field_20, field_24, field_28, field_4c, field_40);
        else if (field_5c != -1.0f)
            a = new N4073F0(field_08, field_5c, field_60, field_64, field_4c, field_40);
        else
            a = 0;
        if (a == 0)
        {
            if (!field_3c)
                field_08->V_170(field_08->id_04, field_08->id_04, 0x1f9, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        a->SetByte_409E10(1);
        ((Q4015F0*)field_34)->M_405F00((int)a);
        a->field_3d = field_3d;
        field_2c = 0;
        return;
    }
    case 6:
    {
        if (field_10 == 0 && field_20 == -1.0f)
        {
            if (!field_3c)
                field_08->V_170(field_08->id_04, field_08->id_04, 0x1fa, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        if (field_5a > 0 && field_10 != 0)
            field_5a = 0;
        int out = -1;
        int r = M_402230(&out);
        if (r == 1)
        {
            field_08->M_435830();
            SetState_4015F0(7);
            return;
        }
        if (r == 2)
        {
            SetState_4015F0(0xd);
            return;
        }
        if (field_54 == -1)
            field_08->V_40(field_44);
        else
            field_08->V_40(field_48);
        return;
    }
    case 7:
        field_08->V_40(field_44);
        field_58 = 1;
        return;
    case 1:
    case 13:
    case 14:
        field_08->V_40(field_48);
        return;
    }
#endif
}
