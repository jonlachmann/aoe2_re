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
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x4073F0 — six-argument constructor wrapper with a field-default branch.
extern char g_vt_61CD2Cf;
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
C_vt61CD2C* C_vt61CD2C::D_4073D0(int flags)
{
    ((C_vt61CD2C_407510*)this)->~C_vt61CD2C_407510();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4073F0)
C_vt61CD2C* C_vt61CD2C::Init_4073F0(int a1, float a2, float a3, float a4, float a5, int a6)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->targetX_20 = a2;
    *(void**)this = &g_vt_61CD2Cf;
    this->actionType_04 = 1;
    this->targetY_24 = a3;
    this->targetZ_28 = a4;
    this->range_40 = a5;
    this->sprite_38 = (C_cluster_525610*)a6;
    if (a6 == 0)
    {
        int p = *(int*)((char*)(*(void **)&this->actor_08) + 8);
        int c = *(int*)((char*)p + 0xc8);
        if (c == 0)
            this->sprite_38 = *(C_cluster_525610**)((char*)p + 0x18);
        else
            this->sprite_38 = (C_cluster_525610*)c;
    }
    return this;
}

#ifndef MATCHED_NATIVE
// 0x407460 — move-to-object constructor (type 1): base 0x409600(unit, 1),
// target via 0x409AD0 and its position, then the range default from the
// actor's master object (+0xC8, else +0x18). Real C++ ctor (EH state 0).
#include "types/game/M401930.h"
struct U407460 { char pad_00[8]; M401930* master_08; char pad_0c[0x38 - 0xc]; int field_38, field_3c, field_40; };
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
    float field_40;               // +0x40 range (C_vt61CD2C range_40)
    void Hook_409AD0(U407460* t);
};
class T_407460 : public B407460 {
public:
    T_407460(U407460* unit, U407460* target, float a3, int a4);
};
MATCH_FUNC(0x407460)
T_407460::T_407460(U407460* unit, U407460* target, float a3, int a4)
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
        M401930* m = unit_08->master_08;
        int c = m->f_c8;
        if (c == 0)
            field_38 = m->task_18;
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
    if (((T407650Unit*)actor_08)->Dist_52B460(((T407650Obj*)target_10)) <= 0.01f)
        SetState_4015F0(1);
    else if (((T407650Unit*)actor_08)->Speed_118() == 0.0f)
        SetState_4015F0(13);
    else
        SetState_4015F0(3);
}

// 0x4075D0 — slot +0x5C: set the action state and kick off its side effects.
MATCH_FUNC(0x4075D0)
void C_vt61CD2C::SetState_4075D0(int s)
{
    state_0c = (unsigned char)s;
    switch (state_0c)
    {
    case 4:
        ((T407650Unit*)actor_08)->Do_040((int)sprite_38);
        Update_401930();
        break;
    case 1:
    case 13:
    case 14:
        if (field_3c == 0)
            ((T407650Unit*)actor_08)->Do_040(((int)(C_cluster_525610*)((T407650Unit*)actor_08)->master_08->standing_graphic_18));
        break;
    }
}

// 0x407650 — slot +0x28 update of the move action.
// WIP: only diff is cases 1/13 (notify 0x1FA/0x1F9): original loads unit_08 into
// esi and copies it to ecx; ours loads straight into ecx (2 bytes short).
// Tried: direct Notify_170, local u (inside/outside the if), !flag_3c, inline
// Fin(msg, ret) helper, Notify bodies with id temp / self pointer / nested inline.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W8 ralog: the inlined Notify `this` ($T, prio 32) scores ecx:-1 esi:-1 and
// the tie goes to ecx; the original needs one more esi preference. Park.
// Matched with Scripts/permute (temp field184 for field_184; b store after c call).
MATCH_FUNC(0x407650)
char C_vt61CD2C::Update_407650()
{
    if ((((T407650Obj*)target_10) != 0 && ((T407650Obj*)target_10)->state_48 >= 7) ||
        (targetId_18 != -1 && ((T407650Obj*)((T407650Unit*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18)) == 0))
    {
        SetTarget_402960(0);
        if (field_3c == 1)
            return 5;
        ((T407650Unit*)actor_08)->Notify_170(((T407650Unit*)actor_08)->id_04, ((T407650Unit*)actor_08)->id_04, 0x1fb, 0x262, targetId_18, 0);
        return 4;
    }
    if (target2Id_1C != -1 && ((T407650Obj*)((T407650Unit*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C)) == 0)
        SetTarget2_409B50(0);

    switch (state_0c)
    {
    case 3:
        if (M_4079B0() == 1 && ((T407650Unit*)actor_08)->Act_52BDA0() != 0 &&
            ((T407650Unit*)actor_08)->Act_52BDA0()->Order_412BD0() != 0x2c7)
        {
            SetState_4015F0(1);
            break;
        }
        {
            if (((T407650Obj*)target_10) != 0)
            {
                targetX_20 = ((T407650Obj*)target_10)->x_38;
                targetY_24 = ((T407650Obj*)target_10)->y_3c;
                targetZ_28 = ((T407650Obj*)target_10)->z_40;
            }
            int a = 0;
            int b = -1;
            int c = 0;
            if (((T407650Unit*)actor_08)->Act_52BDA0() != 0 && ((T407650Unit*)actor_08)->Act_52BDA0()->Order_412BD0() == 0x2c7)
            {
                a = 1;
                if (((T407650Unit*)actor_08)->Act_52BDA0()->HasPath_419810() == 1)
                {
                    int field184 = ((T407650Unit*)actor_08)->Act_52BDA0()->field_184;
                    c = ((T407650Unit*)actor_08)->Act_52BDA0()->PathHasFlags_419960();
                    b = field184;
                    ((T407650Unit*)actor_08)->Act_52BDA0()->FreePath_419980();
                }
                else
                {
                    float dx = targetX_20 - ((T407650Unit*)actor_08)->x_38;
                    float dy = targetY_24 - ((T407650Unit*)actor_08)->y_3c;
                    if ((float)sqrt(dx * dx + dy * dy) < 3.0f)
                        c = 0;
                    else
                        c = 1;
                }
            }
            int r;
            if (((T407650Obj*)target_10) != 0)
                r = ((T407650Unit*)actor_08)->Move_304(((T407650Obj*)target_10)->id_04, targetX_20, targetY_24, targetZ_28, range_40, a, c, b);
            else
                r = ((T407650Unit*)actor_08)->Move_304(-1, targetX_20, targetY_24, targetZ_28, range_40, a, c, b);
            if (r == 1)
                SetState_4015F0(4);
            else
                SetState_4015F0(13);
        }
        break;
    case 4:
        if (((T407650Obj*)target_10) != 0)
        {
            float dx = targetX_20 - ((T407650Obj*)target_10)->x_38;
            float dy = targetY_24 - ((T407650Obj*)target_10)->y_3c;
            if (dx < -0.5 || dx > 0.5 || dy < -0.5 || dy > 0.5)
            {
                char f = field_3d;
                if (f == 0)
                {
                    ((T407650Unit*)actor_08)->Notify_170(((T407650Unit*)actor_08)->id_04, ((T407650Unit*)actor_08)->id_04, 0x1fc, 0, 0, 0);
                    SetState_4015F0(3);
                    break;
                }
                if (f == 1)
                {
                    SetState_4015F0(3);
                    break;
                }
            }
        }
        {
            int r = ((T407650Unit*)actor_08)->Check_2A4();
            if (r == 1)
                SetState_4015F0(13);
            else if (r == 2)
                SetState_4015F0(1);
        }
        break;
    case 1:
        if (field_3c == 0)
            ((T407650Unit*)actor_08)->Notify(0x1fa, 0x262, 0, 0);
        return 1;
    case 13:
        if (field_3c == 0)
            ((T407650Unit*)actor_08)->Notify(0x1f9, 0x262, 0, 0);
        return 3;
    }
    return 0;
}

// 0x407A00 — master-object upgrade: remap the +0x38 action reference from the
// actor's current master (+0x18/+0xC8/+0x11C) to the new one, else from the
// old task entry (+0x34..+0x3C) to the new entry.
struct M407A00 {
    char pad_00[0x18];
    C_cluster_525610* f18;            // +0x18 sprites of the master (C_vt61CD2C::sprite_38 candidates)
    char pad_1c[0xc8 - 0x1c];
    C_cluster_525610* fc8;            // +0xC8
    char pad_cc[0x11c - 0xcc];
    C_cluster_525610* f11c;           // +0x11C
};
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
struct U407A00 { char pad_00[8]; M407A00* master_08; };
MATCH_FUNC(0x407A00)
void C_vt61CD2C::Remap_407A00(M407A00* m, S589AF0* from, S589AF0* to)
{
    if (sprite_38)
    {
        M407A00* cur = (*(U407A00 **)&actor_08)->master_08;
        if (sprite_38 == cur->f18)
            sprite_38 = m->f18;
        else if (sprite_38 == cur->fc8)
            sprite_38 = m->fc8;
        else if (sprite_38 == cur->f11c)
            sprite_38 = m->f11c;
        else if (from && to)
        {
            if (sprite_38 == from->moveGfx_34)
                sprite_38 = to->moveGfx_34;
            else if (sprite_38 == from->procGfx_38)
                sprite_38 = to->procGfx_38;
            else if (sprite_38 == from->workGfx_3c)
                sprite_38 = to->workGfx_3c;
        }
    }
}
