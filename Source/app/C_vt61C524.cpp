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
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
class U401000 : public U61C524 { public: int Get_529B60(short id); };
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
class BAct {
public:
    BAct(int fd, int a2, int a3);     // 0x4095A0
    BAct(U61C524* unit, int a2);      // 0x409600
    ~BAct();
    virtual void V0();
};
// 0x61C524 move-to action (type 9) fields after the action base.
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
class T_401000 : public BAct {
public:
    MOVE_FIELDS
    T_401000(int fd, int a2);
};
class T_4012F0 : public BAct {
public:
    MOVE_FIELDS
    T_4012F0(U61C524* unit, float x, float y, float z, int a5, int a6, int a7,
             float a8, int a9, short a10, short a11);
};
// 0x401000 — move-to action load ctor: base 0x4095A0(fd, a2, 1), the saved
// fields, the three master-object references rebuilt from saved ids, and the
// +0x5C point when the data version is >= 9.02.
MATCH_FUNC(0x401000)
T_401000::T_401000(int fd, int a2) : BAct(fd, a2, 1)
{
    short id;
    this->type_04 = 9;
    sub_4BE980(fd, (char*)&this->field_4c, 4);
    sub_4BE980(fd, (char*)&this->field_50, 4);
    sub_4BE980(fd, (char*)&this->field_54, 2);
    sub_4BE980(fd, (char*)&this->field_56, 2);
    sub_4BE980(fd, (char*)&this->field_58, 1);
    sub_4BE980(fd, (char*)&this->field_59, 1);
    sub_4BE980(fd, (char*)&this->field_5a, 1);
    sub_4BE980(fd, (char*)&id, 2);
    this->field_40 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, (char*)&id, 2);
    this->field_44 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, (char*)&id, 2);
    this->field_48 = this->unit_08->Get_529B60(id);
    if (g_6611fc >= 9.02f)
    {
        sub_4BE980(fd, (char*)&this->field_5c, 4);
        sub_4BE980(fd, (char*)&this->field_60, 4);
        sub_4BE980(fd, (char*)&this->field_64, 4);
    }
}
// 0x4012F0 — move-to action ctor to a point: no target, defaults from the
// actor's master object for zero arguments.
MATCH_FUNC(0x4012F0)
T_4012F0::T_4012F0(U61C524* unit, float x, float y, float z, int a5, int a6, int a7,
                   float a8, int a9, short a10, short a11)
    : BAct(unit, 1)
{
    this->type_04 = 9;
    this->field_5c = -1.0f;
    this->field_60 = -1.0f;
    this->field_64 = -1.0f;
    this->field_20 = x;
    this->field_24 = y;
    this->field_28 = z;
    this->field_40 = a5;
    this->field_44 = a6;
    this->field_48 = a7;
    this->field_4c = a8;
    this->field_50 = a9;
    this->field_54 = a10;
    this->field_56 = a11;
    this->field_58 = 0;
    this->field_59 = 0;
    this->field_5a = 2;
    if (!a5)
    {
        M61C524* m = this->unit_08->master_08;
        if (m->field_cc)
            this->field_40 = m->field_cc;
        else
            this->field_40 = m->field_c8;
    }
    if (!a6)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_44 = m->field_11c;
    }
    if (!a7)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_48 = m->field_18;
    }
    if (a8 == 0.0f)
    {
        M61C524* m = this->unit_08->master_08;
        this->field_4c = *(float*)&m->field_134;
    }
}
#endif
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
#ifndef MATCHED_NATIVE
// 0x61C71C action (type 3): +0x30 parameter, +0x40 flag (1 by default).
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U61C524* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
// 0x402D50 — load ctor: base 0x4095A0(fd, a2, 1); the +0x40 flag is saved
// from data version 9.92 on, else 1.
class T_402D50 : public BAct {
public:
    T3_FIELDS
    T_402D50(int fd, int a2);
};
// Only diff: the original gives the read branch its own EH epilogue (no jmp to
// a shared exit); if/else, early return, negated test and pragmas all merge it.
WIP_FUNC(0x402D50)
T_402D50::T_402D50(int fd, int a2) : BAct(fd, a2, 1)
{
    this->type_04 = 3;
    if (g_6611fc >= 9.92f)
    {
        sub_4BE980(fd, (char*)&this->field_40, 4);
        return;
    }
    this->field_40 = 1;
}
// 0x402E10 — ctor: base 0x409600(unit, 1), target (a type-0x50 object's
// +0x1C4 container when it has one), then the 0x403740 point into +0x20/+0x24.
class T_402E10 : public BAct {
public:
    T3_FIELDS
    T_402E10(U61C524* unit, int a2, U61C524* target);
    void Hook_409AD0(U61C524* t);
    int M_403740(float* x, float* y);
};
MATCH_FUNC(0x402E10)
T_402E10::T_402E10(U61C524* unit, int a2, U61C524* target) : BAct(unit, 1), field_40(1)
{
    this->type_04 = 3;
    this->field_30 = a2;
    if (target != 0 && target->master_08->type_04 == 0x50 && target->field_1c4 != 0)
        target = target->field_1c4;
    Hook_409AD0(target);
    M_403740(&this->field_20, &this->field_24);
}
#endif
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
#ifndef MATCHED_NATIVE
// 0x403490 — type-3 action (gather/attack-object) completion step: a
// villager carrying a stockpile resource drops its rounded load on the owner,
// a depleted 0x50 target ends the action (message 0xBEB), otherwise the
// target is handed to the actor (slot +0xE0), the selection/minimap ping and
// owner-change bookkeeping run, and the action finishes with state 1.
struct M403490 {
    char pad_00[4];
    unsigned char byte_04;        // +0x04
    char pad_05[0x10 - 5];
    short field_10;               // +0x10
    char pad_12[4];
    short field_16;               // +0x16
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2A
};
class X403490 { public: void M_51FF10(int a1, int x, int y, int a4, int a5); };
struct Z403490 { char pad_00[0x660]; X403490* field_660; };
struct W403490 { char pad_00[0x3c]; Z403490* field_3c; };
class P403490 {
public:
    virtual void p_0();
    virtual void p_4();
    virtual void p_8();
    virtual void p_c();
    virtual void p_10();
    virtual void p_14();
    virtual void p_18();
    virtual void p_1c();
    virtual void p_20();
    virtual void p_24();
    virtual void p_28();
    virtual void p_2c();
    virtual void p_30();
    virtual void p_34();
    virtual void p_38();
    virtual void p_3c();
    virtual void p_40();
    virtual void p_44();
    virtual void p_48();
    virtual void p_4c();
    virtual void p_50();
    virtual void p_54();
    virtual void V_58(int id, int type, int amount);
    virtual void p_5c();
    virtual void p_60();
    virtual void p_64();
    virtual void p_68();
    virtual void p_6c();
    virtual void p_70();
    virtual void p_74();
    virtual void V_78(short type, float amount, int flag);
    char pad_04[0x8c - 4];
    W403490* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int field_9c;                 // +0x9C
};
class U403490 {
public:
    virtual void u_0();
    virtual void u_4();
    virtual void u_8();
    virtual void u_c();
    virtual void u_10();
    virtual void u_14();
    virtual void u_18();
    virtual void u_1c();
    virtual void u_20();
    virtual void u_24();
    virtual void u_28();
    virtual void u_2c();
    virtual void u_30();
    virtual void u_34();
    virtual void u_38();
    virtual void u_3c();
    virtual void u_40();
    virtual void u_44();
    virtual void u_48();
    virtual void u_4c();
    virtual void u_50();
    virtual void u_54();
    virtual void u_58();
    virtual void u_5c();
    virtual void u_60();
    virtual void u_64();
    virtual void u_68();
    virtual void u_6c();
    virtual void u_70();
    virtual void u_74();
    virtual void u_78();
    virtual void u_7c();
    virtual void u_80();
    virtual void u_84();
    virtual void V_88(int a1, int a2);
    virtual void u_8c();
    virtual void u_90();
    virtual void u_94();
    virtual void u_98();
    virtual void u_9c();
    virtual void u_a0();
    virtual void u_a4();
    virtual void u_a8();
    virtual void u_ac();
    virtual void u_b0();
    virtual void u_b4();
    virtual void u_b8();
    virtual void u_bc();
    virtual void u_c0();
    virtual void u_c4();
    virtual void u_c8();
    virtual void u_cc();
    virtual void u_d0();
    virtual void u_d4();
    virtual void u_d8();
    virtual void u_dc();
    virtual void V_E0(void* t, int a2);
    virtual void u_e4();
    virtual void u_e8();
    virtual void u_ec();
    virtual void u_f0();
    virtual void u_f4();
    virtual void u_f8();
    virtual void u_fc();
    virtual void u_100();
    virtual void u_104();
    virtual void u_108();
    virtual void u_10c();
    virtual void u_110();
    virtual void u_114();
    virtual void u_118();
    virtual void u_11c();
    virtual void u_120();
    virtual void u_124();
    virtual void u_128();
    virtual void u_12c();
    virtual void u_130();
    virtual void u_134();
    virtual void u_138();
    virtual void u_13c();
    virtual void u_140();
    virtual void u_144();
    virtual void u_148();
    virtual void u_14c();
    virtual void u_150();
    virtual void u_154();
    virtual void u_158();
    virtual void u_15c();
    virtual void u_160();
    virtual void u_164();
    virtual void u_168();
    virtual void u_16c();
    virtual void V_170(int a1, int a2, int a3, int a4, int a5, int a6);
    int id_04;                    // +0x04
    M403490* master_08;           // +0x08
    P403490* owner_0c;            // +0x0C
    char pad_10[0x20 - 0x10];
    int field_20;                 // +0x20
    char pad_24[0x36 - 0x24];
    unsigned char byte_36;        // +0x36
    char pad_37[0x44 - 0x37];
    float field_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short field_4c;               // +0x4C
    char M_52C240(int* x, int* y);
};
class O403490 {
public:
    virtual void t_0();
    virtual void t_4();
    virtual void t_8();
    virtual void t_c();
    virtual void t_10();
    virtual void t_14();
    virtual void t_18();
    virtual void t_1c();
    virtual void t_20();
    virtual void t_24();
    virtual void t_28();
    virtual void t_2c();
    virtual void t_30();
    virtual void t_34();
    virtual void t_38();
    virtual void t_3c();
    virtual void t_40();
    virtual void t_44();
    virtual void t_48();
    virtual void V_4C(void* owner);
    int id_04;                    // +0x04
    M403490* master_08;           // +0x08
    P403490* owner_0c;            // +0x0C
    char pad_10[0x30 - 0x10];
    float field_30;               // +0x30
};
class H403490 { public: char pad_00[0x24c]; int field_24c; void M_4AD680(O403490* t, int a2); };
class G403490 {
public:
    virtual void g_0();
    virtual void g_4();
    virtual void g_8();
    virtual void g_c();
    virtual void g_10();
    virtual void g_14();
    virtual void g_18();
    virtual void g_1c();
    virtual void g_20();
    virtual void g_24();
    virtual void g_28();
    virtual void g_2c();
    virtual void g_30();
    virtual void g_34();
    virtual void g_38();
    virtual void g_3c();
    virtual void g_40();
    virtual void V_44(int msg, int player);
    H403490* M_41F840();
};
extern G403490* g_6645c4;
class T_403490 {
public:
    virtual void a_0();
    virtual void a_4();
    virtual void a_8();
    virtual void a_c();
    virtual void a_10();
    virtual void a_14();
    virtual void a_18();
    virtual void a_1c();
    virtual void a_20();
    virtual void a_24();
    virtual void a_28();
    virtual void a_2c();
    virtual void a_30();
    virtual void a_34();
    virtual void a_38();
    virtual void a_3c();
    virtual void a_40();
    virtual void a_44();
    virtual void a_48();
    virtual void a_4c();
    virtual void a_50();
    virtual void V_54(int a1);
    virtual void a_58();
    virtual void V_5C(int st);
    char pad_04[4];
    U403490* unit_08;             // +0x08
    char pad_0c[4];
    O403490* target_10;           // +0x10
    char pad_14[0x3c - 0x14];
    unsigned char field_3c;       // +0x3C
    int M_403490();
};
MATCH_FUNC(0x403490)
int T_403490::M_403490()
{
    U403490* u = this->unit_08;
    if (u->master_08->field_16 == 4)
    {
        M403490* m = this->target_10->master_08;
        if (m->field_16 != 0x34 && m->field_10 != 0x52 && u->field_44 > 0.0f &&
            m->byte_04 == 0x50)
        {
            short type = u->field_4c;
            if (type == 0xf || type == 0x10 || type == 0x11)
                type = 0;
            if (type == 0 || type == 1 || type == 2 || type == 3 || type == 0x38)
            {
            u->field_44 = (float)(int)(u->field_44 + 0.5f);
            this->unit_08->owner_0c->V_78(type, this->unit_08->field_44, 1);
            u = this->unit_08;
            u->owner_0c->V_58(u->id_04, type, (int)u->field_44);
            this->unit_08->V_88(-1, 0);
            }
        }
    }
    O403490* t = this->target_10;
    if (t->master_08->byte_04 == 0x50 && t->master_08->field_2a * 0.2f >= t->field_30)
    {
        g_6645c4->V_44(0xbeb, this->unit_08->owner_0c->field_9c);
        if (!this->field_3c)
            this->unit_08->V_170(this->unit_08->id_04, this->unit_08->id_04, 0x1f9, 0x269, 0, 0);
        this->V_5C(0xd);
        return 0;
    }
    unsigned char flags = this->unit_08->byte_36;
    this->unit_08->V_E0(t, 0);
    if (this->unit_08->field_20 != 0)
    {
        int x, y;
        if (this->target_10->master_08->byte_04 == 0x50 && this->unit_08->M_52C240(&y, &x) &&
            this->unit_08->owner_0c->world_8c->field_3c->field_660 != 0)
            this->unit_08->owner_0c->world_8c->field_3c->field_660->M_51FF10(1, y, x, -1, -1);
        if (this->target_10->owner_0c->field_9c == 0)
            this->target_10->V_4C(this->unit_08->owner_0c);
        if (!this->field_3c)
            this->unit_08->V_170(this->unit_08->id_04, this->unit_08->id_04, 0x1fa, 0x269, 0, 0);
        this->V_5C(1);
        if (flags & 1)
        {
            H403490* h = g_6645c4->M_41F840();
            if (h->field_24c == 0)
                h->M_4AD680(this->target_10, 1);
        }
        return 1;
    }
    if (this->target_10->master_08->byte_04 == 0x50)
        g_6645c4->V_44(0xbf9, this->unit_08->owner_0c->field_9c);
    else
        g_6645c4->V_44(0xbfa, this->unit_08->owner_0c->field_9c);
    this->V_54(0);
    this->V_5C(0xd);
    return 0;
}
#endif
#ifndef MATCHED_NATIVE
// 0x403740 — type-3 action target point: the target's position, a free tile
// next to it (0x1DC search, or the actor's own tile centre on a type-2 map
// cell) for a living gatherable target, or its +0x130 resource point.
extern "C" double __cdecl floor(double);
struct S403740Res { int pad_0; int field_04; };
class S409DE0P { public: float Get_409DE0(); float Get_409DF0(); };
class S406170P { public: S409DE0P* Get_406170(); };
class Map403740 { public: char M_481740(int x, int y); };
struct W403740 { char pad_00[0x34]; Map403740* map_34; };
struct P403740 { char pad_00[0x8c]; W403740* world_8c; };
struct M403740 { char pad_00[0x30]; unsigned char byte_30; };
class U403740 {
public:
    virtual void w_0();
    virtual void w_4();
    virtual void w_8();
    virtual void w_c();
    virtual void w_10();
    virtual void w_14();
    virtual void w_18();
    virtual void w_1c();
    virtual void w_20();
    virtual void w_24();
    virtual void w_28();
    virtual void w_2c();
    virtual void w_30();
    virtual void w_34();
    virtual void w_38();
    virtual void w_3c();
    virtual void w_40();
    virtual void w_44();
    virtual void w_48();
    virtual void w_4c();
    virtual void w_50();
    virtual void w_54();
    virtual void w_58();
    virtual void w_5c();
    virtual void w_60();
    virtual void w_64();
    virtual void w_68();
    virtual void w_6c();
    virtual void w_70();
    virtual void w_74();
    virtual void w_78();
    virtual void w_7c();
    virtual void w_80();
    virtual void w_84();
    virtual void w_88();
    virtual void w_8c();
    virtual void w_90();
    virtual void w_94();
    virtual void w_98();
    virtual void w_9c();
    virtual void w_a0();
    virtual void w_a4();
    virtual void w_a8();
    virtual void w_ac();
    virtual void w_b0();
    virtual void w_b4();
    virtual void w_b8();
    virtual void w_bc();
    virtual void w_c0();
    virtual void w_c4();
    virtual void w_c8();
    virtual void w_cc();
    virtual void w_d0();
    virtual void w_d4();
    virtual void w_d8();
    virtual char V_DC();
    virtual void w_e0();
    virtual void w_e4();
    virtual void w_e8();
    virtual void w_ec();
    virtual void w_f0();
    virtual void w_f4();
    virtual void w_f8();
    virtual void w_fc();
    virtual void w_100();
    virtual void w_104();
    virtual void w_108();
    virtual void w_10c();
    virtual void w_110();
    virtual void w_114();
    virtual float V_118();
    virtual void w_11c();
    virtual void w_120();
    virtual void w_124();
    virtual void w_128();
    virtual void w_12c();
    virtual void w_130();
    virtual void w_134();
    virtual void w_138();
    virtual void w_13c();
    virtual void w_140();
    virtual void w_144();
    virtual void w_148();
    virtual void w_14c();
    virtual char V_150();
    virtual void w_154();
    virtual void w_158();
    virtual void w_15c();
    virtual void w_160();
    virtual void w_164();
    virtual void w_168();
    virtual void w_16c();
    virtual void w_170();
    virtual void w_174();
    virtual void w_178();
    virtual void w_17c();
    virtual void w_180();
    virtual void w_184();
    virtual void w_188();
    virtual void w_18c();
    virtual void w_190();
    virtual void w_194();
    virtual void w_198();
    virtual void w_19c();
    virtual void w_1a0();
    virtual void w_1a4();
    virtual void w_1a8();
    virtual void w_1ac();
    virtual void w_1b0();
    virtual void w_1b4();
    virtual void w_1b8();
    virtual void w_1bc();
    virtual void w_1c0();
    virtual void w_1c4();
    virtual void w_1c8();
    virtual void w_1cc();
    virtual void w_1d0();
    virtual void w_1d4();
    virtual void w_1d8();
    virtual int V_1DC(int* from, int* to, int* out, int a4, int a5, int a6);
    int id_04;                    // +0x04
    M403740* master_08;           // +0x08
    P403740* owner_0c;            // +0x0C
    char pad_10[0x24 - 0x10];
    S403740Res* field_24;         // +0x24
    char pad_28[0x38 - 0x28];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    char pad_40[0x130 - 0x40];
    S406170P* field_130;          // +0x130
};
class T_403740 {
public:
    char pad_00[8];
    U403740* unit_08;             // +0x08
    char pad_0c[4];
    U403740* target_10;           // +0x10
    int M_403740(float* x, float* y);
};
MATCH_FUNC(0x403740)
int T_403740::M_403740(float* x, float* y)
{
    int b[2];
    int a[2];
    int c[2];
    if (this->target_10 != 0)
    {
        if (this->target_10->field_24 != 0 &&
            this->target_10->master_08->byte_30 <= this->target_10->field_24->field_04)
        {
            *x = this->target_10->field_38;
            *y = this->target_10->field_3c;
            return 0;
        }
        if (!(this->target_10->V_118() > 0.0f))
            goto tail;
        if ((this->target_10->V_150() == 2 || this->target_10->V_150() == 0) &&
            this->target_10->V_DC() == 1)
        {
            U403740* u = this->unit_08;
            a[0] = (int)u->field_38;
            a[1] = (int)u->field_3c;
            U403740* t = this->target_10;
            b[0] = (int)t->field_38;
            b[1] = (int)t->field_3c;
            int r = u->V_1DC(a, b, c, 2, 2, 1);
            if (r == 1)
            {
                *x = c[0] + 0.5f;
                *y = c[1] + 0.5f;
                return r;
            }
            u = this->unit_08;
            if (u->owner_0c->world_8c->map_34->M_481740((int)u->field_38, (int)u->field_3c) == 2 &&
                this->target_10->V_150() != 0xb && this->target_10->V_150() != 4 &&
                this->target_10->V_150() != 3)
            {
                *x = (float)floor(this->unit_08->field_38) + 0.5f;
                *y = (float)floor(this->unit_08->field_3c) + 0.5f;
                return 1;
            }
            *x = this->target_10->field_38;
            *y = this->target_10->field_3c;
            return 0;
        }
        if (this->target_10->V_150() != 0xb && this->target_10->V_150() != 4 &&
            this->target_10->V_150() != 3)
        {
tail:
            *x = this->target_10->field_38;
            *y = this->target_10->field_3c;
            return 0;
        }
        *x = this->target_10->field_130->Get_406170()->Get_409DE0();
        *y = this->target_10->field_130->Get_406170()->Get_409DF0();
    }
    return 0;
}
#endif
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

// 0x409DE0 (formerly app/free_app.cpp).
class S409DE0 {
public:
    char pad_00[0x20];
    float Get_409DE0();
};

MATCH_FUNC(0x409DE0)
float S409DE0::Get_409DE0()
{
    return *(float*)((char*)this + 0x20);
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
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: permute --loose --types stays at 17; ternary/goto/nested/else-if
// tail shapes keep the swap (goto `six` tail-merges with the early 0xd blocks).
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

// 0x4095A0 / 0x409600 / 0x409660 — S409600 is a view of this action base
// (formerly app/free_app.cpp; other TUs link these names).
// 0x409600 — base constructor: default fields, vtable, optional hook.
extern char g_vt_61D2C0f;
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_61c718;
extern float g_6611fc;
// Nested lookup behind the +0x08 unit: unit->field_08->field_f8->field_04[idx].
class W409600C {
public:
    char pad_00[4];
    int* field_04;                // +0x04
};
class W409600B {
public:
    char pad_00[0xf8];
    W409600C* field_f8;           // +0xf8
};
class W409600 {
public:
    char pad_00[8];
    W409600B* field_08;           // +0x08
    int Get_529B60(short id);     // 0x529B60
};
// The +0x34 object built by virtual slot +0x0C (its load at 0x4057F0).
class L409600 {
public:
    void Load_4057F0(int fd);     // 0x4057F0
};
// S409600 vtable: slot +0x0C returns the loader object.
class VS409600 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual L409600* V3(int a2);
};
class S409600 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[2];
    W409600* field_08;            // +0x08
    char byte_0c;                 // +0x0c
    char pad_0d[3];
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1c
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2c
    int field_30;                 // +0x30
    L409600* field_34;            // +0x34
    int field_38;                 // +0x38
    char byte_3c;                 // +0x3c
    char byte_3d;                 // +0x3d
    void Hook_4097C0(int a1);     // unresolved callee at 0x4097C0
    int Hook_409660(int a1, int a2);
    S409600* Init_409600(int a1, int a2);
    S409600* Init_4095A0(int fd, int a2, int a3);
};
MATCH_FUNC(0x4095A0)
S409600* S409600::Init_4095A0(int a1, int a2, int a3)
{
    this->field_18 = -1;
    this->field_1c = -1;
    this->byte_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a3 != 0)
        this->Hook_409660(a1, a2);
    return this;
}
MATCH_FUNC(0x409600)
S409600* S409600::Init_409600(int a1, int a2)
{
    this->field_18 = -1;
    this->field_1c = -1;
    this->byte_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a2 != 0)
        this->Hook_4097C0(a1);
    return this;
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

MATCH_FUNC(0x409660)
int S409600::Hook_409660(int fd, int a2)
{
    short idx;
    this->type_04 = 0;
    this->field_08 = (W409600*)a2;
    this->field_34 = ((VS409600*)this)->V3(a2);
    sub_4BE980(fd, &this->byte_0c, 1);
    sub_4BE980(fd, (char*)&a2, 4);
    if (a2 == -1)
        this->field_10 = 0;
    else
        this->field_10 = a2;
    sub_4BE980(fd, (char*)&a2, 4);
    if (a2 == -1)
        this->field_14 = 0;
    else
        this->field_14 = a2;
    sub_4BE980(fd, (char*)&this->field_18, 4);
    sub_4BE980(fd, (char*)&this->field_1c, 4);
    sub_4BE980(fd, (char*)&this->field_20, 4);
    sub_4BE980(fd, (char*)&this->field_24, 4);
    sub_4BE980(fd, (char*)&this->field_28, 4);
    sub_4BE980(fd, (char*)&this->field_2c, 4);
    if (g_6611fc >= g_61c718)
        sub_4BE980(fd, &this->byte_3d, 1);
    else
        this->byte_3d = 0;
    sub_4BE980(fd, (char*)&idx, 2);
    if (idx == -1)
        this->field_30 = 0;
    else
        this->field_30 = this->field_08->field_08->field_f8->field_04[idx];
    sub_4BE980(fd, &this->byte_3c, 1);
    this->field_34->Load_4057F0(fd);
    sub_4BE980(fd, (char*)&idx, 2);
    this->field_38 = this->field_08->Get_529B60(idx);
    return 1;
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

// 0x409880 — slot +0x10: rebuild the +0x10 / +0x14 object pointers from the
// ids loaded into them (unit 0x529B40), refresh their ids, and relink the
// +0x34 list (0x405860).
#ifndef MATCHED_NATIVE
class R409880 { public: U61C524* Relink_529B40(int id); };
class L409880 { public: void Relink_405860(); };
MATCH_FUNC(0x409880)
void C_vt61C524::Relink_409880()
{
    if (field_10) {
        field_10 = (int)((R409880*)field_08)->Relink_529B40(field_10);
        if (field_10)
            field_18 = ((U61C524*)field_10)->id_04;
    }
    if (target_14) {
        target_14 = ((R409880*)field_08)->Relink_529B40((int)target_14);
        if (target_14)
            target_id_1c = target_14->id_04;
    }
    if (field_34)
        ((L409880*)field_34)->Relink_405860();
}

// 0x409A40 — slots +0x20/+0x24: drop the +0x10 / +0x14 objects once gone
// (state >= 7) through slots +0x54 / +0x58.
MATCH_FUNC(0x409A40)
bool C_vt61C524::Check_409A40()
{
    if (field_10 && ((U61C524*)field_10)->state_48 >= 7)
        M_402960(0);
    if (target_14 && target_14->state_48 >= 7)
        M_409B50(0);
    return true;
}

// 0x409A80 — Check_409A40, then the +0x34 sub-action list's slot +0x10 while
// it holds entries, else state == 1 (the ternary drops VC6's xor eax).
class L409A80 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool Done_10();                     // +0x10
    char pad_04[4];
    int count_08;                 // +0x08
};
MATCH_FUNC(0x409A80)
bool C_vt61C524::Check_409A80()
{
    if (field_10 && ((U61C524*)field_10)->state_48 >= 7)
        M_402960(0);
    if (target_14 && target_14->state_48 >= 7)
        M_409B50(0);
    if (((L409A80*)field_34)->count_08)
        return ((L409A80*)field_34)->Done_10();
    return state_0c == 1 ? true : false;
}
#endif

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

// 0x409E10 (formerly app/free_app.cpp).
#include "app/S40SetBulk.hpp"
MATCH_FUNC(0x409E10)
void S40SetBulk::SetByte_409E10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x3c) = v;
}

MATCH_FUNC(0x409E20)
U61C524* C_vt61C524::M_409E20()
{
    if (this->field_18 >= 0)
        return this->field_08->owner_0c->world_8c->Get_5EA420(this->field_18);
    return 0;
}

// 0x409E40 — slot +0x50: the +0x14 target looked up again by its id.
MATCH_FUNC(0x409E40)
U61C524* C_vt61C524::M_409E40()
{
    if (this->target_id_1c >= 0)
        return this->field_08->owner_0c->world_8c->Get_5EA420(this->target_id_1c);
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
