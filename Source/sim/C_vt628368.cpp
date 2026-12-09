// C_vt628368 — see C_vt628368.hpp.
#include "C_vt628368.hpp"
#include <math.h>

// 0x53F310 / 0x53F470 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628368, code 0x68, defaults +0x44 = 1,
// +0x48 = -1, +0x5C = -1.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T53F310Target { public: char pad_00[0x38]; float x_38, y_3c, z_40; };
class T53F310Action {
public:
    T53F310Action(int file, int unit, int a3);
    T53F310Action(int unit, int a2);
    ~T53F310Action();
    virtual void V0();
    void Hook_409AD0(T53F310Target* t);
    short code_04;                // +0x04
    short pad_06;
    int unit_08;                  // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
    char pad_34[0x40 - 0x34];
};
class C_vt628368_53F310 : public T53F310Action {
public:
    C_vt628368_53F310(int file, int unit);
    unsigned char b40;            // +0x40
    char pad_41[3];
    float f44;                    // +0x44 range factor
    float f48;                    // +0x48
    unsigned char b4c;            // +0x4C
    unsigned char b4d;            // +0x4D
    char pad_4e[2];
    int f50;                      // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C
};
MATCH_FUNC(0x53F310)
C_vt628368_53F310::C_vt628368_53F310(int file, int unit)
    : T53F310Action(file, unit, 1), f44(1.0f), f48(-1.0f), b4c(0), b4d(0), f50(0),
      seen_x_54(0), seen_y_58(0), target_id_5c(-1)
{
    code_04 = 0x68;
    sub_4BE980(file, &b40, 1);
    sub_4BE980(file, &f44, 4);
    if (g_6611fc >= 9.53f)
        sub_4BE980(file, &f48, 4);
    if (g_6611fc >= 9.54f) {
        sub_4BE980(file, &b4c, 1);
        sub_4BE980(file, &b4d, 1);
        sub_4BE980(file, &f50, 4);
    }
    if (g_6611fc >= 10.33f) {
        sub_4BE980(file, &seen_x_54, 4);
        sub_4BE980(file, &seen_y_58, 4);
        sub_4BE980(file, &target_id_5c, 4);
    }
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td53f590 {
public:
    void Other_53f590();
};
class Sd53F450 {
public:
    Sd53F450* D_53F450(int flags);
};
MATCH_FUNC(0x53F450)
Sd53F450* Sd53F450::D_53F450(int flags)
{
    ((Td53f590*)this)->Other_53f590();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
class C_vt628368_53F470 : public T53F310Action {
public:
    C_vt628368_53F470(int unit, int type, T53F310Target* target);
    unsigned char b40;            // +0x40
    char pad_41[3];
    float f44;                    // +0x44 range factor
    float f48;                    // +0x48
    unsigned char b4c;            // +0x4C
    unsigned char b4d;            // +0x4D
    char pad_4e[2];
    int f50;                      // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C
};
MATCH_FUNC(0x53F470)
C_vt628368_53F470::C_vt628368_53F470(int unit, int type, T53F310Target* target)
    : T53F310Action(unit, 1), f44(1.0f), f48(-1.0f), b4c(0), b4d(0), f50(0),
      seen_x_54(0), seen_y_58(0), target_id_5c(-1)
{
    type_30 = type;
    code_04 = 0x68;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        seen_x_54 = x_20;
        seen_y_58 = y_24;
    }
    b40 = 0;
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x53F520 — five-argument constructor wrapper with default fields at +0x40..+0x5c.
extern char g_vt_628368f;
class Sc53F520 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    char byte_40;                 // +0x40
    char pad_41[3];
    float field_44;               // +0x44
    float field_48;               // +0x48
    char byte_4c;                 // +0x4c
    char byte_4d;                 // +0x4d
    char pad_4e[2];
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int field_5c;                 // +0x5c
    Sc53F520* Init_53F520(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x53F520)
Sc53F520* Sc53F520::Init_53F520(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    // Store order found by hill-climbing (see 0x5433C0).
    this->byte_4c = 0;
    this->field_30 = a2;
    this->byte_4d = 0;
    this->field_20 = a3;
    this->field_50 = 0;
    this->field_54 = 0;
    this->field_44 = 1.0f;
    this->field_58 = 0;
    this->field_48 = -1.0f;
    this->field_5c = -1;
    *(void**)this = &g_vt_628368f;
    this->type_04 = 0x68;
    this->field_24 = a4;
    this->byte_40 = 0;
    this->field_28 = a5;
    return this;
}

// 0x53F590 — dtor: release the engaged target (0x540730), then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class B53F590Action {
public:
    ~B53F590Action();             // 0x409630
    virtual void V0();
};
class C_vt628368_53F590 : public B53F590Action {
public:
    ~C_vt628368_53F590();
};
MATCH_FUNC(0x53F590)
C_vt628368_53F590::~C_vt628368_53F590()
{
    ((C_vt628368*)this)->Release_540730();
}
#endif

// 0x53F5E0 — vtable +0x14 save: base 0x4098D0, then +0x40..+0x5C.
#ifndef MATCHED_NATIVE
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt628368_53F5E0 : public C_vt628368_53F310 {
public:
    void Save_53F5E0(int file);
};
MATCH_FUNC(0x53F5E0)
void C_vt628368_53F5E0::Save_53F5E0(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &b40, 1);
    sub_4BEBD0(file, &f44, 4);
    sub_4BEBD0(file, &f48, 4);
    sub_4BEBD0(file, &b4c, 1);
    sub_4BEBD0(file, &b4d, 1);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &seen_x_54, 4);
    sub_4BEBD0(file, &seen_y_58, 4);
    sub_4BEBD0(file, &target_id_5c, 4);
}
#endif

// 0x540510 — vtable +0x30: chase object o (code via slot +0x1C), keeping
// its position as the goal and last seen spot.
MATCH_FUNC(0x540510)
int C_vt628368::Target_540510(T628368Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        M_54(o);
        x_20 = o->x_38;
        y_24 = o->y_3c;
        z_28 = o->z_40;
        seen_x_54 = x_20;
        seen_y_58 = y_24;
        target_id_5c = -1;
        Slot_1C(1);
        return 1;
    }
    return 0;
}

// 0x540580 — re-acquire the remembered target id when idle, then chase:
// 1 = in range, 3 = moving to the last seen spot, 4 = out of range, 5 = wait.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x540580)
int C_vt628368::Update_540580()
{
    if (state_0c != 6 && state_0c != 7 && !target_10) {
        T628368Obj* o = unit_08->owner_0c->world_8c->Get_5EA420(target_id_5c);
        if (o && unit_08->Dist_52B460(o) < unit_08->master_08->range_2c) {
            Attack_34(o, o->x_38, o->y_3c, o->z_40);
            return 1;
        }
    }
    if (!target_10)
        return 0;
    char vis = 0;
    if (unit_08->Get_52BDA0()) {
        T628368Obj* t = target_10;
        T628368Obj* u = unit_08;
        vis = u->Get_52BDA0()->M_416E20(u->owner_0c->f88, (int)t->x_38, (int)t->y_3c);
        if (vis == 0xf) {
            seen_x_54 = target_10->x_38;
            seen_y_58 = target_10->y_3c;
        }
    }
    if (unit_08->Dist_52B460(target_10) <= range_44)
        return 1;
    float d = 0.0f;
    if (vis != 0xf) {
        float dx = seen_x_54 - target_10->x_38;
        float dy = seen_y_58 - target_10->y_3c;
        d = (float)sqrt(dy * dy + dx * dx);
        if (d > unit_08->master_08->range_2c) {
            x_20 = seen_x_54;
            y_24 = seen_y_58;
            target_id_5c = target_10->id_04;
            M_54(0);
            Vat_5C(0xb);
            return 3;
        }
    }
    if (d > unit_08->master_08->range_2c) {
        Vat_5C(4);
        return 4;
    }
    return 5;
}
#endif

// 0x540700 — engage the target once (slot +0x21C), remembering it in +0x4C.
MATCH_FUNC(0x540700)
int C_vt628368::Engage_540700()
{
    if (engaged_4c)
        return 1;
    if (!target_10)
        return 0;
    target_10->Engage_21C();
    engaged_4c = 1;
    return 1;
}

// 0x540730 — undo 0x540700 (slot +0x220).
MATCH_FUNC(0x540730)
void C_vt628368::Release_540730()
{
    if (engaged_4c) {
        engaged_4c = 0;
        if (target_10)
            target_10->Release_220();
    }
}
