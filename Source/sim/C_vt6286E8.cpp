// C_vt6286E8 — see C_vt6286E8.hpp.
#include "C_vt6286E8.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x541250 / 0x5412E0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x6286E8, code 0x7A. The unit ctor aims at the
// target and keeps its object id; type kind 1 tells the unit's sound object
// 0x2DB/0x277.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T541250Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T541250Unit {
public:
    T541250Sound* Get_52BDA0();
};
class T541250Master { public: char pad_00[0x10]; short id_10; };
class T541250Target {
public:
    char pad_00[8];
    T541250Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c, z_40;       // +0x38
};
class T541250Type { public: char pad_00[0x30]; short kind_30; };
class T541250Action {
public:
    T541250Action(int file, int unit, int a3);
    T541250Action(int unit, int a2);
    ~T541250Action();
    virtual void V0();
    void Hook_409AD0(T541250Target* target);
    short code_04;                // +0x04
    short pad_06;
    T541250Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    T541250Type* type_30;         // +0x30
    char pad_34[0x40 - 0x34];
    int target_id_40;             // +0x40
};
class C_vt6286E8_541250 : public T541250Action {
public:
    C_vt6286E8_541250(int file, int unit);
};
MATCH_FUNC(0x541250)
C_vt6286E8_541250::C_vt6286E8_541250(int file, int unit)
    : T541250Action(file, unit, 1)
{
    code_04 = 0x7a;
    sub_4BE980(file, &target_id_40, 4);
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5413b0 {
public:
    void Other_5413b0();
};
MATCH_FUNC(0x5412C0)
C_vt6286E8* C_vt6286E8::D_5412C0(int flags)
{
    ((Td5413b0*)this)->Other_5413b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt6286E8_5412E0 : public T541250Action {
public:
    C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target);
};
MATCH_FUNC(0x5412E0)
C_vt6286E8_5412E0::C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target)
    : T541250Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x7a;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        target_id_40 = target->master_08->id_10;
    }
    if (type_30->kind_30 == 1 && unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

class T5429A0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33();
    virtual void Set_88(int a, int b);                // +0x88
    char pad_04[0x44 - 0x04];
    float f44;                    // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
    char pad_4e[0x170 - 0x4e];
    short carry_170[5];           // +0x170 (indexed by 0x536FF0)
    short Group_536FF0(int res);  // 0x536FF0 (C_vt627428)
};
class C_vt6286E8_5429A0 {
public:
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T5429A0Unit* unit_08;         // +0x08
    char pad_0c[0x10 - 0x0c];
    T5429A0Unit* target_10;       // +0x10
    char pad_14[0x30 - 0x14];
    T541250Type* type_30;         // +0x30
    void Release_5429A0(int all);
};
// 0x5413B0 — dtor: release the work target (0x5429A0), stop the unit's work
// sound for kind-1 types, then the base action dtor 0x409630.
class C_vt6286E8_5413B0 : public T541250Action {
public:
    ~C_vt6286E8_5413B0();
};
MATCH_FUNC(0x5413B0)
C_vt6286E8_5413B0::~C_vt6286E8_5413B0()
{
    ((C_vt6286E8_5429A0*)this)->Release_5429A0(1);
    if (type_30->kind_30 == 1 && unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}

// 0x5429A0 — drop the carried resource (unit slot +0x88) unless the unit
// still works the target's matching resource (kind-0 types only).
// WIP: tail merging only — ours merges the f44<=0 drop call into the final
// generic drop; the original keeps its own copy (tried !(>)/<=, if/else,
// u-> vs unit_08-> calls, kind check placement). Inverse of 0x54A720.
WIP_FUNC(0x5429A0)
void C_vt6286E8_5429A0::Release_5429A0(int all)
{
    T5429A0Unit* u = unit_08;
    if (u->f44 <= 0.0f) {
        u->Set_88(-1, 0);
    } else {
        short r = u->res_4c;
        if (r == 0x39)
            return;
        if (!all) {
            T5429A0Unit* t = target_10;
            if (t && type_30->kind_30 == 0) {
                if (t->res_4c == 0xc) {
                    short i = t->Group_536FF0(r);
                    if (i != -1) {
                        if (t->carry_170[i] > 0)
                            return;
                        unit_08->Set_88(-1, 0);
                        return;
                    }
                } else if (r == t->res_4c) {
                    return;
                }
            }
        }
        unit_08->Set_88(-1, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x5426A0 — vtable +0x30: a drop site of the unit's player (type 0x6D or
// the carried resource's site, through a transport's +0x1C4) while carrying
// (code 8 via slot +0x58); else move to the point (code 0xF). Kind-0 types
// also drop the work target.
#include "sim/TActionView.hpp"
class U6286E8Master { public: char pad_00[4]; unsigned char kind_04; char pad_05[0x10 - 5]; short id_10; };
class U6286E8 {
public:
    char pad_00[8];
    U6286E8Master* master_08;     // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    U6286E8* f1c4;                // +0x1C4 transport
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
class C_vt6286E8_5426A0 : public TActView {
public:
    T541250Type* Type() { return *(T541250Type**)((char*)this + 0x30); }
    U6286E8* Unit() { return (U6286E8*)unit_08; }
    int DropId() {
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
    int M_5426A0(U6286E8* o, float x, float y, float z);
    int M_542800(U6286E8* o, float x, float y, float z);
};
// WIP: register roles only (as 0x549480): the DropId result should take ecx
// and the unit ebp; ours swaps them (permuter --types: no gain).
WIP_FUNC(0x5426A0)
int C_vt6286E8_5426A0::M_5426A0(U6286E8* o, float x, float y, float z)
{
    U6286E8* p = o;
    if (o && o->master_08->kind_04 == 0x50 && o->f1c4)
        p = o->f1c4;
    int id = DropId();
    if (o && o->owner_0c == Unit()->owner_0c) {
        int tid = p->master_08->id_10;
        if ((tid == 0x6d || tid == id) && Unit()->carry_44 > 0.0f) {
            if (o == (U6286E8*)target2_14 && state_0c == 8)
                return 1;
            if (Type()->kind_30 == 0) {
                SetTarget_54(0);
                x_20 = -1.0f;
                y_24 = -1.0f;
                z_28 = -1.0f;
            }
            SetTarget2_58((TActUnit*)o);
            SetCode_5C(8);
            return 1;
        }
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    if (Type()->kind_30 == 0)
        SetTarget_54(0);
    SetCode_5C(0xf);
    return 1;
}

// 0x542800 — vtable +0x2C: work on object o: a drop site of the unit's player
// (as 0x5426A0, code 8); any other object becomes the work target (code 4,
// releasing the old one through 0x5429A0); no object moves (code 0xF).
// WIP: register roles only (as 0x5426A0): the original pushes ebx/ebp late
// around the drop-id switch, unit in ebp and the id in ecx; ours keeps the
// unit in ecx and the id in ebp (pushed at entry). Tried DropId helpers.
WIP_FUNC(0x542800)
int C_vt6286E8_5426A0::M_542800(U6286E8* o, float x, float y, float z)
{
    if (o) {
        if (o == (U6286E8*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6286E8* p = o;
        if (o->master_08->kind_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        if (o->owner_0c == Unit()->owner_0c) {
            int tid = p->master_08->id_10;
            if (tid == 0x6d || tid == id) {
                if (Type()->kind_30 == 0) {
                    *(int*)((char*)this + 0x2c) = 0;
                    SetTarget_54(0);
                    x_20 = -1.0f;
                    y_24 = -1.0f;
                    z_28 = -1.0f;
                }
                SetTarget2_58((TActUnit*)o);
                SetCode_5C(8);
                return 1;
            }
        }
        SetTarget_54((TActUnit*)o);
        x_20 = o->x_38;
        y_24 = o->y_3c;
        z_28 = o->z_40;
        SetTarget2_58(0);
        ((C_vt6286E8_5429A0*)this)->Release_5429A0(0);
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    if (Type()->kind_30 == 0)
        SetTarget_54(0);
    SetCode_5C(0xf);
    return 1;
}
#endif
