#include "C_vt61CD2C.hpp"
#include <math.h>


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// The class destructor (0x407510) is a derived destructor: VC6 writes the
// 0x61CD2C vptr at entry and an EH frame only when the class has a polymorphic
// base with an out-of-line non-virtual dtor. Helper keeps the shadow base.
class SdBase510 {
public:
    virtual void Vt_00();
    ~SdBase510();
    char pad_04[4];
};
class C_vt61CD2C_407510 : public SdBase510 {
public:
    T407650Unit* unit_08;         // +0x08
    ~C_vt61CD2C_407510();
};
class Sd4073D0 {
public:
    Sd4073D0* D_4073D0(int flags);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x4073F0 — six-argument constructor wrapper with a field-default branch.
extern char g_vt_61CD2Cf;
class Sc4073F0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[2];
    void* field_08;               // +8
    char pad_0c[0x14];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[0xc];
    int field_38;                 // +0x38
    char pad_3c[4];
    int field_40;                 // +0x40
    Sc4073F0* Init_4073F0(int a1, int a2, int a3, int a4, int a5, int a6);
};
#ifndef MATCHED_NATIVE
// 0x407360 — move-to-point action (type 1) load ctor: base 0x4095A0(fd, a2, 1)
// and the +0x40 range.
void __cdecl sub_4BE980(int fd, char* buf, int n);
class B407360 {
public:
    B407360(int fd, int a2, int a3);  // 0x4095A0
    ~B407360();
    virtual void V0();
};
class T_407360 : public B407360 {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    int field_40;                 // +0x40
    T_407360(int fd, int a2);
};
MATCH_FUNC(0x407360)
T_407360::T_407360(int fd, int a2) : B407360(fd, a2, 1)
{
    this->type_04 = 1;
    sub_4BE980(fd, (char*)&this->field_40, 4);
}
#endif
MATCH_FUNC(0x4073D0)
Sd4073D0* Sd4073D0::D_4073D0(int flags)
{
    ((C_vt61CD2C_407510*)this)->~C_vt61CD2C_407510();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4073F0)
Sc4073F0* Sc4073F0::Init_4073F0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    sub_409600(a1, 1);
    this->field_20 = a2;
    *(void**)this = &g_vt_61CD2Cf;
    this->type_04 = 1;
    this->field_24 = a3;
    this->field_28 = a4;
    this->field_40 = a5;
    this->field_38 = a6;
    if (a6 == 0)
    {
        int p = *(int*)((char*)this->field_08 + 8);
        int c = *(int*)((char*)p + 0xc8);
        if (c == 0)
            this->field_38 = *(int*)((char*)p + 0x18);
        else
            this->field_38 = c;
    }
    return this;
}

#ifndef MATCHED_NATIVE
// 0x407460 — move-to-object constructor (type 1): base 0x409600(unit, 1),
// target via 0x409AD0 and its position, then the range default from the
// actor's master object (+0xC8, else +0x18). Real C++ ctor (EH state 0).
struct M407460 { char pad_00[0x18]; int field_18; char pad_1c[0xc8 - 0x1c]; int field_c8; };
struct U407460 { char pad_00[8]; M407460* master_08; char pad_0c[0x38 - 0xc]; int field_38, field_3c, field_40; };
class B407460 {
public:
    B407460(U407460* unit, int a2);   // 0x409600
    ~B407460();
    void* vtbl_00;                // +0x00
    short type_04;                // +0x04
    char pad_06[2];
    U407460* unit_08;             // +0x08
    char pad_0c[0x20 - 0x0c];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[0x38 - 0x2c];
    int field_38;                 // +0x38
    int pad_3c;
    int field_40;                 // +0x40
    void Hook_409AD0(U407460* t);
};
class T_407460 : public B407460 {
public:
    T_407460(U407460* unit, U407460* target, int a3, int a4);
};
MATCH_FUNC(0x407460)
T_407460::T_407460(U407460* unit, U407460* target, int a3, int a4)
    : B407460(unit, 1)
{
    vtbl_00 = (void*)0x61cd2c;
    type_04 = 1;
    Hook_409AD0(target);
    if (target != 0)
    {
        field_20 = target->field_38;
        field_24 = target->field_3c;
        field_28 = target->field_40;
    }
    field_40 = a3;
    field_38 = a4;
    if (a4 == 0)
    {
        M407460* m = unit_08->master_08;
        int c = m->field_c8;
        if (c == 0)
            field_38 = m->field_18;
        else
            field_38 = c;
    }
}
#endif

// 0x407510 — class destructor: restore the 0x61CD2C vptr (automatic), stop the
// actor/subobject at +0x08 through its virtual slot +0x290 (Stop_48F830), then
// the automatic base destructor 0x409630.
MATCH_FUNC(0x407510)
C_vt61CD2C_407510::~C_vt61CD2C_407510()
{
    unit_08->Stop_48F830();
}

// 0x407570 — slot +0x1C: arrived-check; close enough -> state 1, else 13 when
// the unit cannot move (speed 0), otherwise 3.
MATCH_FUNC(0x407570)
void C_vt61CD2C::Arrive_407570(int a)
{
    if (unit_08->Dist_52B460(target_10) <= 0.01f)
        SetState_4075D0(1);
    else if (unit_08->Speed_118() == 0.0f)
        SetState_4075D0(13);
    else
        SetState_4075D0(3);
}

// 0x4075D0 — slot +0x5C: set the action state and kick off its side effects.
MATCH_FUNC(0x4075D0)
void C_vt61CD2C::SetState_4075D0(int s)
{
    state_0c = (unsigned char)s;
    switch (state_0c)
    {
    case 4:
        unit_08->Do_040(field_38);
        V_028();
        break;
    case 1:
    case 13:
    case 14:
        if (flag_3c == 0)
            unit_08->Do_040(unit_08->master_08->field_18);
        break;
    }
}

// 0x407650 — slot +0x28 update of the move action.
// WIP: only diff is cases 1/13 (notify 0x1FA/0x1F9): original loads unit_08 into
// esi and copies it to ecx; ours loads straight into ecx (2 bytes short).
// Tried: direct Notify_170, local u (inside/outside the if), !flag_3c, inline
// Fin(msg, ret) helper, Notify bodies with id temp / self pointer / nested inline.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x407650)
char C_vt61CD2C::Update_407650()
{
    if ((target_10 != 0 && target_10->state_48 >= 7) ||
        (target_18 != -1 && unit_08->owner_0c->world_8c->Get_5EA420(target_18) == 0))
    {
        V_54(0);
        if (flag_3c == 1)
            return 5;
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x262, target_18, 0);
        return 4;
    }
    if (target_1c != -1 && unit_08->owner_0c->world_8c->Get_5EA420(target_1c) == 0)
        V_58(0);

    switch (state_0c)
    {
    case 3:
        if (M_4079B0() == 1 && unit_08->Act_52BDA0() != 0 &&
            unit_08->Act_52BDA0()->Get_412BD0() != 0x2c7)
        {
            SetState_4075D0(1);
            break;
        }
        {
            if (target_10 != 0)
            {
                x_20 = target_10->x_38;
                y_24 = target_10->y_3c;
                z_28 = target_10->z_40;
            }
            int a = 0;
            int b = -1;
            int c = 0;
            if (unit_08->Act_52BDA0() != 0 && unit_08->Act_52BDA0()->Get_412BD0() == 0x2c7)
            {
                a = 1;
                if (unit_08->Act_52BDA0()->F_419810() == 1)
                {
                    b = unit_08->Act_52BDA0()->field_184;
                    c = unit_08->Act_52BDA0()->F_419960();
                    unit_08->Act_52BDA0()->F_419980();
                }
                else
                {
                    float dx = x_20 - unit_08->x_38;
                    float dy = y_24 - unit_08->y_3c;
                    if ((float)sqrt(dx * dx + dy * dy) < 3.0f)
                        c = 0;
                    else
                        c = 1;
                }
            }
            int r;
            if (target_10 != 0)
                r = unit_08->Move_304(target_10->id_04, x_20, y_24, z_28, range_40, a, c, b);
            else
                r = unit_08->Move_304(-1, x_20, y_24, z_28, range_40, a, c, b);
            if (r == 1)
                SetState_4075D0(4);
            else
                SetState_4075D0(13);
        }
        break;
    case 4:
        if (target_10 != 0)
        {
            float dx = x_20 - target_10->x_38;
            float dy = y_24 - target_10->y_3c;
            if (dx < -0.5 || dx > 0.5 || dy < -0.5 || dy > 0.5)
            {
                char f = flag_3d;
                if (f == 0)
                {
                    unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fc, 0, 0, 0);
                    SetState_4075D0(3);
                    break;
                }
                if (f == 1)
                {
                    SetState_4075D0(3);
                    break;
                }
            }
        }
        {
            int r = unit_08->Check_2A4();
            if (r == 1)
                SetState_4075D0(13);
            else if (r == 2)
                SetState_4075D0(1);
        }
        break;
    case 1:
        if (flag_3c == 0)
            unit_08->Notify(0x1fa, 0x262, 0, 0);
        return 1;
    case 13:
        if (flag_3c == 0)
            unit_08->Notify(0x1f9, 0x262, 0, 0);
        return 3;
    }
    return 0;
}

// 0x407A00 — master-object upgrade: remap the +0x38 action reference from the
// actor's current master (+0x18/+0xC8/+0x11C) to the new one, else from the
// old task entry (+0x34..+0x3C) to the new entry.
struct M407A00 {
    char pad_00[0x18];
    int f18;                      // +0x18
    char pad_1c[0xc8 - 0x1c];
    int fc8;                      // +0xC8
    char pad_cc[0x11c - 0xcc];
    int f11c;                     // +0x11C
};
struct E407A00 { char pad_00[0x34]; int f34, f38, f3c; };
struct U407A00 { char pad_00[8]; M407A00* master_08; };
class T_407A00 {
public:
    char pad_00[8];
    U407A00* unit_08;             // +0x08
    char pad_0c[0x38 - 0xc];
    int field_38;                 // +0x38
    void Remap_407A00(M407A00* m, E407A00* from, E407A00* to);
};
MATCH_FUNC(0x407A00)
void T_407A00::Remap_407A00(M407A00* m, E407A00* from, E407A00* to)
{
    if (field_38)
    {
        M407A00* cur = unit_08->master_08;
        if (field_38 == cur->f18)
            field_38 = m->f18;
        else if (field_38 == cur->fc8)
            field_38 = m->fc8;
        else if (field_38 == cur->f11c)
            field_38 = m->f11c;
        else if (from && to)
        {
            if (field_38 == from->f34)
                field_38 = to->f34;
            else if (field_38 == from->f38)
                field_38 = to->f38;
            else if (field_38 == from->f3c)
                field_38 = to->f3c;
        }
    }
}
