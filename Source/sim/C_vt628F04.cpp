#include "C_vt628F04.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td548720 {
public:
    void Other_548720();
};

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"

// 0x548810 — helper then appends at +0x40 (size 1) and +0x44 (size 4).
extern void __stdcall sub_409600(int a1, int a2);

// 0x5486D0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628F04f;

// 0x5485A0 / 0x548640 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x628F04, code 0x6A. +0x44 holds a
// claim on a resource object (its +0x194 user count, released by the dtor).
#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T5485A0Obj;
class T5485A0Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T5485A0Act { public: float X_409DE0(); float Y_409DF0(); };
class T5485A0Link { public: T5485A0Act* Get_406170(); };
class T5485A0List { public: int pad_00; T5485A0Obj** items_04; int count_08; };
class T5485A0Player { public: char pad_00[0x78]; T5485A0List* objects_78; };
class T5485A0Obj {
public:
    T5485A0_P4(a0) T5485A0_P4(a1) T5485A0_P4(a2) T5485A0_P4(a3) T5485A0_P4(a4) T5485A0_P4(a5) T5485A0_P4(a6)
    T5485A0_P4(a7) T5485A0_P4(a8) T5485A0_P4(a9) T5485A0_P4(a10) T5485A0_P4(a11) T5485A0_P4(a12)
    virtual void ax0();
    virtual void ax1();
    virtual T5485A0Obj* Target_D8();                  // +0xD8
    T5485A0_P4(b0) T5485A0_P4(b1) T5485A0_P4(b2) T5485A0_P4(b3) T5485A0_P4(b4) T5485A0_P4(b5) T5485A0_P4(b6)
    virtual void bx0();
    virtual unsigned char State_150();                // +0x150
    T5485A0_P4(c0) T5485A0_P4(c1)
    virtual void cx0();
    virtual void cx1();
    virtual void SetGoal_17C(float x, float y, float z, int a4, int a5, int a6); // +0x17C
    T5485A0_P4(d0) T5485A0_P4(d1) T5485A0_P4(d2) T5485A0_P4(d3) T5485A0_P4(d4)
    virtual void dx0();
    virtual void dx1();
    virtual void dx2();
    virtual int FindSpot_1DC(int* from, int* to, int* out, int a4, int a5, int a6); // +0x1DC
    int id_04;
    T5485A0Master* master_08;     // +0x08
    T5485A0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x130 - 0x44];
    T5485A0Link* link_130;        // +0x130
    unsigned char b134;           // +0x134
};
class T5485A0Res {
public:
    char pad_00[0x194];
    unsigned char users_194;      // +0x194
};
class T5485A0Action {
public:
    T5485A0Action(int unit, int a2);
    T5485A0Action(int file, int unit, int a3);
    ~T5485A0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T5485A0Obj* unit_08;          // +0x08
    char pad_0c[4];
    T5485A0Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    unsigned char b40;            // +0x40
    char pad_41[3];
    int f44;                      // +0x44
    int Load_548790(int file, int unit);
    T5485A0Res* Res_53E790();
    void SetTarget_549260(T5485A0Obj* obj);
    void Aim_5490C0();
};
class C_vt628F04_5485A0 : public T5485A0Action {
public:
    C_vt628F04_5485A0(int file, int unit, int load);
};
MATCH_FUNC(0x5485A0)
C_vt628F04_5485A0::C_vt628F04_5485A0(int file, int unit, int load)
    : T5485A0Action(file, unit, 0)
{
    f44 = 0;
    if (load)
        Load_548790(file, unit);
    code_04 = 0x6a;
}
#endif
MATCH_FUNC(0x548620)
C_vt628F04* C_vt628F04::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
class C_vt628F04_548640 : public T5485A0Action {
public:
    C_vt628F04_548640(int unit, int target, T5485A0Obj* obj);
};
MATCH_FUNC(0x548640)
C_vt628F04_548640::C_vt628F04_548640(int unit, int target, T5485A0Obj* obj)
    : T5485A0Action(unit, 1)
{
    target_30 = target;
    code_04 = 0x6a;
    b40 = 0;
    f44 = 0;
    SetTarget_549260(obj);
    if (obj) {
        x_20 = obj->x_38;
        y_24 = obj->y_3c;
        z_28 = obj->z_40;
        Aim_5490C0();
    }
}
#endif
MATCH_FUNC(0x5486D0)
C_vt628F04* C_vt628F04::Init_5486D0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_628F04f;
    this->type_04 = 0x6a;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_44 = 0;
    this->byte_40 = 0;
    this->field_28 = a5;
    return this;
}
// 0x548720 — dtor: release the resource claim at +0x44, then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628F04_548720 : public T5485A0Action {
public:
    ~C_vt628F04_548720();
};
MATCH_FUNC(0x548720)
C_vt628F04_548720::~C_vt628F04_548720()
{
    if (f44) {
        T5485A0Res* r = Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
}
#endif
// 0x548790 — load: base action load 0x409660, then the +0x40 flag (data
// version >= 6.5) and the +0x44 claim (>= 10.47); older files clear them.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                // data file version
extern int __cdecl sub_4BE980(int file, void* buf, int len);
class T548790Base { public: int Load_409660(int file, int unit); };
MATCH_FUNC(0x548790)
int T5485A0Action::Load_548790(int file, int unit)
{
    int r = ((T548790Base*)this)->Load_409660(file, unit);
    if (g_6611fc >= 6.5f)
        sub_4BE980(file, &b40, 1);
    else
        b40 = 0;
    if (g_6611fc >= 10.47f)
        sub_4BE980(file, &f44, 4);
    else
        f44 = 0;
    return r;
}
#endif
MATCH_FUNC(0x548810)
void C_vt628F04::M_548810(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 1);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

MATCH_FUNC(0x548840)
void C_vt628F04::M_548840(unsigned char v)
{
    if (v != 0 && field_10 != 0)
        Vat_5C(4);
    else
        Vat_5C(3);
}

// 0x548FF0 — vtable +0x30: go to the point (x, y, z): drop the target, code 0xB.
#include "sim/TActionView.hpp"
class C_vt628F04_548FF0 : public TActView {
public:
    int M_548FF0(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x548FF0)
int C_vt628F04_548FF0::M_548FF0(TActUnit* t, float x, float y, float z)
{
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xb);
    return 1;
}

// 0x549030 — vtable +0x30: work object t (aim 0x5490C0, code 4) or go to
// the point (code 0xB).
class C_vt628F04_549030 : public TActView {
public:
    int M_549030(TActUnit* t, float x, float y, float z);
    void Aim_5490C0();
};
MATCH_FUNC(0x549030)
int C_vt628F04_549030::M_549030(TActUnit* t, float x, float y, float z)
{
    if (t) {
        if (t == target_10 && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_54(t);
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        Aim_5490C0();
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xb);
    return 1;
}

// 0x549260 — vtable +0x54: on a new target release the tracked one (its
// +0x194 count, +0x44 flag), then 0x409AD0.
#include "sim/TActionView.hpp"
struct O549260 { char pad_00[0x194]; unsigned char b194; };
class C_vt628F04_549260 : public TActView {
public:
    int f40;                      // +0x40
    int f44;                      // +0x44
    O549260* Target_53E790();
    void M_409AD0(TActUnit* t);
    void SetTarget_549260(TActUnit* t);
};
MATCH_FUNC(0x549260)
void C_vt628F04_549260::SetTarget_549260(TActUnit* t)
{
    if (t != target_10) {
        if (f44) {
            O549260* o = Target_53E790();
            if (o)
                o->b194--;
            f44 = 0;
        }
    }
    M_409AD0(t);
}

// 0x5490C0 — aim at the target: for docks/shore-type targets (class 20-22,
// 2, 53) take a free spot next to it (FindSpot +0x1DC) unless another
// unit of type 0x9C already works it, then send the target there.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5490C0)
void T5485A0Action::Aim_5490C0()
{
    short k = target_10->master_08->class_16;
    if (k != 0x14 && k != 0x15 && k != 0x16 && k != 2 && k != 0x35)
        return;
    T5485A0Obj** items = unit_08->owner_0c->objects_78->items_04;
    for (int i = 0; i < unit_08->owner_0c->objects_78->count_08; i++, items++) {
        T5485A0Obj* o = *items;
        if (o != unit_08 && o->master_08->id_10 == 0x9c && o->Target_D8() == target_10
            && o->State_150() != 2) {
            if (target_10->State_150() == 0xb) {
                x_20 = target_10->link_130->Get_406170()->X_409DE0();
                y_24 = target_10->link_130->Get_406170()->Y_409DF0();
                return;
            }
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            return;
        }
    }
    T5485A0Obj* u = unit_08;
    int from[2];
    int to[2];
    int out[2];
    from[0] = (int)u->x_38;
    from[1] = (int)u->y_3c;
    T5485A0Obj* t = target_10;
    to[0] = (int)t->x_38;
    to[1] = (int)t->y_3c;
    if (u->FindSpot_1DC(from, to, out, 2, 2, 1) == 1) {
        float fx, fy;
        x_20 = fx = out[0] + 0.5f;
        y_24 = fy = out[1] + 0.5f;
        target_10->SetGoal_17C(fx, fy, target_10->z_40, 0, 1, 0);
        b40 = target_10->b134;
    }
}
#endif
