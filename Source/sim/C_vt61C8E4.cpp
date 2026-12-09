#include "C_vt61C8E4.hpp"

// 0x403CF0 / 0x403DE0 — the type-5 action ctors (real C++ ctors over the
// BActApp view of the 0x409600 action base; formerly app/free_app.cpp).
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#endif
#ifndef MATCHED_NATIVE
struct M403DE0 {
    char pad_00[0x84];
    short field_84;               // +0x84
    char pad_86[0x104 - 0x86];
    float field_104;              // +0x104
};
struct P403DE0 { char pad_00[0xa8]; float* field_a8; };     // owner player
struct O403DE0 {                  // target object
    char pad_00[8];
    struct { char pad_00[0x16]; short field_16; }* master_08;   // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    float field_40;               // +0x40
};
struct D403DE0 { char pad_00[0x16]; short field_16; char pad_18[4]; float field_1c; };
struct U403DE0 { char pad_00[8]; M403DE0* master_08; P403DE0* owner_0c; };
// 0x61C8E4 action (type 5) fields after the action base.
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x30 - 0x2c]; \
    D403DE0* field_30;            /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
// 0x403CF0 — type-5 action load ctor; the +0x44..+0x51 state is saved from
// data version 9.01 on.
class T_403CF0 : public BActApp {
public:
    T5_FIELDS
    T_403CF0(int fd, int a2);
};
MATCH_FUNC(0x403CF0)
T_403CF0::T_403CF0(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 5;
    sub_4BE980(fd, (char*)&this->field_40, 4);
    if (g_6611fc >= 9.01f)
    {
        sub_4BE980(fd, (char*)&this->field_44, 1);
        sub_4BE980(fd, (char*)&this->field_45, 1);
        sub_4BE980(fd, (char*)&this->field_48, 4);
        sub_4BE980(fd, (char*)&this->field_4c, 4);
        sub_4BE980(fd, (char*)&this->field_50, 1);
        sub_4BE980(fd, (char*)&this->field_51, 1);
    }
}
// 0x403DE0 — type-5 action ctor: data a2, target (its point and master
// +0x16 id); master id 0x31 with data starts in state 4 with the computed
// +0x48 rate.
class T_403DE0 : public BActApp {
public:
    T5_FIELDS
    T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target);
    void Hook_409AD0(O403DE0* t);
};
MATCH_FUNC(0x403DE0)
T_403DE0::T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target)
    : BActApp(unit, 1), field_40(-1)
{
    this->type_04 = 5;
    this->field_30 = a2;
    Hook_409AD0(target);
    if (target != 0)
    {
        this->field_20 = target->field_38;
        this->field_24 = target->field_3c;
        this->field_28 = target->field_40;
        this->field_40 = target->master_08->field_16;
    }
    this->field_44 = 1;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    if (this->field_30 != 0 && this->field_40 == 0x31)
    {
        float f = 1.0f;
        this->field_44 = 4;
        this->field_45 = 0;
        if (this->field_30->field_16 != -1)
            f = this->unit_08->owner_0c->field_a8[this->field_30->field_16];
        this->field_48 = (this->unit_08->master_08->field_84 * f) /
                         (this->unit_08->master_08->field_104 * this->field_30->field_1c) * 0.25f;
        this->field_4c = 0;
    }
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;
class Sc403EF0 {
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
    int field_40;                 // +0x40
    char byte_44;                 // +0x44
    char byte_45;                 // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4c
    char byte_50;                 // +0x50
    char byte_51;                 // +0x51
    Sc403EF0* Init_403EF0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x403EF0)
Sc403EF0* Sc403EF0::Init_403EF0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C8E4f;
    this->type_04 = 5;
    this->field_20 = a3;
    this->field_24 = a4;
    this->byte_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->byte_50 = 0;
    this->byte_51 = 0;
    this->field_28 = a5;
    this->field_40 = -1;
    this->byte_44 = 1;
    return this;
}

extern void __stdcall sub_4098D0(void* a1);
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
// 0x403F50 — clear six sub-fields then the +0x51 byte.
class Sc403F50 {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    char field_44;                // +0x44
    char field_45;                // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    char field_50;                // +0x50
    char field_51;                // +0x51
    void M_403F50(void* a1);
};
MATCH_FUNC(0x403F50)
void Sc403F50::M_403F50(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 1);
    sub_4BEBD0((int)a1, &this->field_45, 1);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 1);
    sub_4BEBD0((int)a1, &this->field_51, 1);
}

#ifndef MATCHED_NATIVE
// Type-5 (gather) action view used by its slots 0x403FC0 / 0x405440.
struct M403FC0 {                  // master record
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x108 - 0x12];
    short field_108;              // +0x108
    short field_10a;              // +0x10A
};
class U403FC0 {                   // unit / target object
public:
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3();
    virtual void u4(); virtual void u5(); virtual void u6(); virtual void u7();
    virtual void u8(); virtual void u9(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31();
    virtual void u32(); virtual void u33();
    virtual void V_88(short id, int a2);   // +0x88
    int field_04;                 // +0x04
    M403FC0* master_08;           // +0x08
    int owner_0c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float field_44;               // +0x44 carried amount
    short field_48;
    short field_4a;
    short field_4c;               // +0x4C
    unsigned char pad_4e;
    unsigned char field_4f;       // +0x4F
    char pad_50[0x1c4 - 0x50];
    U403FC0* field_1c4;           // +0x1C4
};
struct D403FC0 { char pad_00[0x14]; short field_14; };
class A403FC0 {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20();
    virtual void V_54(U403FC0* t);        // +0x54
    virtual void V_58(U403FC0* t);        // +0x58
    virtual void V_5C(unsigned char st);  // +0x5C
    short type_04;                /* +0x04 */
    char pad_06[2];
    U403FC0* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    U403FC0* target_10;           // +0x10
    U403FC0* field_14;            // +0x14
    char pad_18[0x20 - 0x18];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    int field_2c;                 // +0x2C
    D403FC0* field_30;            // +0x30
    char pad_34[0x40 - 0x34];
    int field_40;                 // +0x40

    void M_403FC0(char a1);
    int M_405440(U403FC0* t, float x, float y, float z);
    int M_405510(U403FC0* t, float x, float y, float z);
};
// 0x403FC0 — (re)start: match the unit's carried type to the data, then
// return the load to the target's drop site or go idle/search.
MATCH_FUNC(0x403FC0)
void A403FC0::M_403FC0(char a1)
{
    if (unit_08->field_4c != field_30->field_14)
        unit_08->V_88(field_30->field_14, 0);
    if (field_40 == 0x31 && target_10 && target_10->field_4f > 1) {
        V_54(0);
        V_5C(1);
        return;
    }
    if (a1) {
        U403FC0* t = target_10;
        if (t) {
            U403FC0* t2 = t;
            if (t->master_08->type_04 == 0x50 && t->field_1c4)
                t2 = t->field_1c4;
            U403FC0* u = unit_08;
            if (t->owner_0c == u->owner_0c &&
                (t2->master_08->id_10 == u->master_08->field_108 ||
                 t2->master_08->id_10 == u->master_08->field_10a) &&
                u->field_44 > 0.0f) {
                V_58(t);
                V_54(0);
                field_20 = -1.0f;
                field_24 = -1.0f;
                field_28 = -1.0f;
                V_5C(8);
            } else
                V_5C(4);
        } else
            V_5C(3);
    } else
        V_5C(3);
}
#endif

// 0x4053A0 / 0x4053F0 — the work-rate pickers called from the 0x4040D0
// slot (ecx = this): the target record's alternate value while the unit
// carries its resource, else the default (cf. C_vt628D40 0x547EF0/0x547F20).
extern float g_61c584;
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
class T4053A0Node {
public:
    char pad_00[0x14];
    unsigned short field_14;      // +0x14
    char pad_16[0x1e];
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
};
// Data at [this+0x08] used by the same guards.
class T4053A0Data {
public:
    char pad_00[0x44];
    float field_44;               // +0x44
    char pad_48[4];
    unsigned short field_4c;      // +0x4C
};

// 0x4053A0 — guard on the +0x30 node id, then float threshold lookup.
class Sc4053A0 {
public:
    char pad_00[8];
    T4053A0Data* field_08;        // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
    int M_4053A0();
};
MATCH_FUNC(0x4053A0)
int Sc4053A0::M_4053A0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        T4053A0Data* data = this->field_08;
        if (data->field_4c == id)
        {
            int value = (int)data->field_44;
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return node->field_34;
}

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};
class Sc4053F0 {
public:
    char pad_00[8];
    void* field_08;               // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int M_4053F0();
};
MATCH_FUNC(0x4053F0)
int Sc4053F0::M_4053F0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        void* data = this->field_08;
        if (id == *(unsigned short*)((char*)data + 0x4c))
        {
            int value = (int)*(float*)((char*)data + 0x44);
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return ((T4053F0Inner*)*(int*)((char*)this->field_08 + 8))->field_18;
}

#ifndef MATCHED_NATIVE
// 0x405440 — new target: a drop site of the carried type takes the load
// (state 8), anything else moves to the point (state 0xF).
MATCH_FUNC(0x405440)
int A403FC0::M_405440(U403FC0* t, float x, float y, float z)
{
    U403FC0* t2 = t;
    if (t) {
        if (t->master_08->type_04 == 0x50 && t->field_1c4)
            t2 = t->field_1c4;
        U403FC0* u = unit_08;
        if (t->owner_0c == u->owner_0c &&
            (t2->master_08->id_10 == u->master_08->field_108 ||
             t2->master_08->id_10 == u->master_08->field_10a) &&
            u->field_44 > 0.0f) {
            if (t == field_14 && state_0c == 8)
                return 1;
            V_54(0);
            field_20 = -1.0f;
            field_24 = -1.0f;
            field_28 = -1.0f;
            V_58(t);
            V_5C(8);
            return 1;
        }
    }
    field_20 = x;
    field_24 = y;
    field_28 = z;
    V_54(0);
    V_5C(0xf);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x405510 — new work target: keep a running gather, refuse an occupied
// 0x31 source, take a drop site (state 8), else approach it (state 4).
MATCH_FUNC(0x405510)
int A403FC0::M_405510(U403FC0* t, float x, float y, float z)
{
    if (t) {
        if (t == target_10) {
            unsigned char st = state_0c;
            if (st == 4 || st == 6 || st == 7 || st == 0xb || st == 0xf)
                return 1;
        }
        if (t != target_10 && t->master_08->id_10 == 0x31 && t->field_4f > 0) {
            V_54(0);
            V_5C(1);
            return 1;
        }
        U403FC0* t2 = t;
        if (t->master_08->type_04 == 0x50 && t->field_1c4)
            t2 = t->field_1c4;
        U403FC0* u = unit_08;
        if (t->owner_0c == u->owner_0c &&
            (t2->master_08->id_10 == u->master_08->field_108 ||
             t2->master_08->id_10 == u->master_08->field_10a) &&
            u->field_44 > 0.0f) {
            field_2c = 0;
            V_54(0);
            field_20 = -1.0f;
            field_24 = -1.0f;
            field_28 = -1.0f;
            V_58(t);
            V_5C(8);
            return 1;
        }
        V_54(t);
        field_20 = t->x_38;
        field_24 = t->y_3c;
        field_28 = t->z_40;
        V_58(0);
        V_5C(4);
        return 1;
    }
    field_20 = x;
    field_24 = y;
    field_28 = z;
    V_54(0);
    V_5C(0xf);
    return 1;
}
#endif

MATCH_FUNC(0x54BE10)
int C_vt61C8E4::M_54BE10()
{
    Vat_5C(2);
    return 1;
}
