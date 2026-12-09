// C_vt61CC40 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td406600 {
public:
    void Other_406600();
};
class Sd406530 {
public:
    Sd406530* D_406530(int flags);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x406670 — gate on a bool and two -1.0f bit patterns, dispatch slot +0x5C.
class Sc406670 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vat_5C(int v);

    char pad_04[0xc];             // +0x04..+0x10
    int field_10;                 // +0x10
    char pad_14[0xc];             // +0x14..+0x20
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    void M_406670(bool a1);
};

extern void __stdcall sub_4098D0(void* a1);
// 0x407300 — clear six 4-byte sub-fields through sub_4BEBD0.
class Sc407300 {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    void M_407300(void* a1);
};
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
class BActCC40 {
public:
    BActCC40(int fd, int a2, int a3);     // 0x4095A0
    BActCC40(void* unit, int a2);         // 0x409600
    ~BActCC40();
    virtual void V0();
};
struct MCC40 { char pad_00[0x16e]; unsigned char byte_16e; };   // master object
struct UCC40 { char pad_00[8]; MCC40* master_08; };             // actor unit
#define CC40_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    UCC40* unit_08;               /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    int field_54;                 /* +0x54 */ \
    unsigned char field_58;       /* +0x58 */ \
    char pad_59[3]; \
    int field_5c;                 /* +0x5C */
// 0x406460 — 0x61CC40 action (type 8) load ctor; +0x54 saved from data
// version 10.29 on.
class T_406460 : public BActCC40 {
public:
    CC40_FIELDS
    T_406460(int fd, int a2);
};
MATCH_FUNC(0x406460)
T_406460::T_406460(int fd, int a2) : BActCC40(fd, a2, 1)
{
    this->type_04 = 8;
    sub_4BE980(fd, (char*)&this->field_40, 4);
    sub_4BE980(fd, (char*)&this->field_44, 4);
    sub_4BE980(fd, (char*)&this->field_48, 4);
    sub_4BE980(fd, (char*)&this->field_4c, 4);
    sub_4BE980(fd, (char*)&this->field_50, 4);
    this->field_58 = this->unit_08->master_08->byte_16e;
    if (g_6611fc >= 10.29)
        sub_4BE980(fd, (char*)&this->field_54, 4);
    this->field_5c = 0;
}
#endif
MATCH_FUNC(0x406530)
Sd406530* Sd406530::D_406530(int flags)
{
    ((Td406600*)this)->Other_406600();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x406550 — ctor: target a2, object a3, point (x, y, z).
class T_406550 : public BActCC40 {
public:
    CC40_FIELDS
    T_406550(UCC40* unit, int a2, int a3, float x, float y, float z);
    void Hook_409AD0(int a1);
    void M_409B50(int t);
};
MATCH_FUNC(0x406550)
T_406550::T_406550(UCC40* unit, int a2, int a3, float x, float y, float z)
    : BActCC40(unit, 1), field_40(0), field_44(0), field_48(0), field_4c(0), field_50(0)
{
    this->type_04 = 8;
    this->field_20 = x;
    this->field_24 = y;
    this->field_28 = z;
    this->field_54 = 0;
    this->field_58 = this->unit_08->master_08->byte_16e;
    Hook_409AD0(a3);
    M_409B50(a2);
    this->field_5c = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x406600 — destructor: delete the +0x5C object (0x52BC10 dtor), then the
// action base dtor 0x409630.
class B406600 { public: ~B406600(); virtual void V0(); };   // 0x409630
class P406600 { public: ~P406600(); };                      // 0x52BC10
class T_406600 : public B406600 {
public:
    char pad_04[0x5c - 4];
    P406600* field_5c;            // +0x5C
    ~T_406600();
};
MATCH_FUNC(0x406600)
T_406600::~T_406600()
{
    if (field_5c)
        delete field_5c;
}
#endif
MATCH_FUNC(0x406670)
void Sc406670::M_406670(bool a1)
{
    if (a1)
    {
        if (this->field_10 == 0)
        {
            if (this->field_20 == (int)0xbf800000 || this->field_24 == (int)0xbf800000)
            {
                Vat_5C(1);
                return;
            }
        }
        Vat_5C(3);
    }
    else
        Vat_5C(4);
}
#ifndef MATCHED_NATIVE
// 0x4066B0 — aim point: the stored point, scattered by a random offset that
// grows with distance x the shooter's +0x168 spread when a percentage roll
// beats its +0x146 accuracy (80 against a slow 0x1B/0x34/3 class target when
// the shooter is class 0x36); the scatter is divided by the +0x164 count for
// unit 0x210.
#include <math.h>
extern int __cdecl rand_5FCA45();
struct M4066B0 {
    char pad_00[0x10];
    short field_10;               // +0x10
    char pad_12[4];
    short field_16;               // +0x16
    char pad_18[0x34 - 0x18];
    float field_34;               // +0x34
    char pad_38[0x146 - 0x38];
    short field_146;              // +0x146
    char pad_148[0x168 - 0x148];
    float field_168;              // +0x168
};
struct U4066B0 {
    char pad_00[8];
    M4066B0* master_08;           // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    char pad_40[0x164 - 0x40];
    int field_164;                // +0x164
};
class T_4066B0 {
public:
    char pad_00[8];
    U4066B0* unit_08;             // +0x08
    char pad_0c[4];
    U4066B0* field_10;            // +0x10
    U4066B0* field_14;            // +0x14
    char pad_18[8];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    char pad_2c[0x58 - 0x2c];
    unsigned char field_58;       // +0x58
    void GetAim_4066B0(float* x, float* y, float* z);
};
static inline float Div_4066B0(float v, U4066B0* u)
{
    int n = u->field_164;
    if (n > 0)
    {
        short id = u->master_08->field_10;
        if (id != 0x20f && id == 0x210)
            return v / n;
    }
    return v;
}
// Only the scatter divide differs: the original keeps spread*dist on the FPU
// stack through the 0x164/0x210 tests (fidiv in place, one fst at the join);
// inline/ternary/if-else/compound forms all spill or split the paths.
WIP_FUNC(0x4066B0)
void T_4066B0::GetAim_4066B0(float* x, float* y, float* z)
{
    *x = this->field_20;
    *y = this->field_24;
    *z = this->field_28;
    U4066B0* u = this->unit_08;
    float dx = *x - u->field_38;
    float dy = *y - u->field_3c;
    float dist = (float)sqrt(dx * dx + dy * dy);
    float spread;
    int acc;
    if (this->field_14 != 0)
    {
        spread = this->field_14->master_08->field_168;
        acc = this->field_14->master_08->field_146;
    }
    else
    {
        acc = u->master_08->field_146;
        spread = u->master_08->field_168;
    }
    if (this->field_14 != 0 && this->field_10 != 0 &&
        this->field_14->master_08->field_16 == 0x36)
    {
        M4066B0* m = this->field_10->master_08;
        if (m->field_34 < 1.0f)
        {
            short c = m->field_16;
            if (c == 0x1b || c == 0x34 || c == 3)
                acc = 0x50;
        }
    }
    if (acc < rand_5FCA45() * 100 / 32767)
    {
        if (!this->field_58)
            this->field_58 = 1;
        u = this->unit_08;
        float k = Div_4066B0(spread * dist, u);
        float half = k * 0.5f;
        *x += rand_5FCA45() * k * 3.0518509e-05f - half;
        *y += rand_5FCA45() * k * 3.0518509e-05f - half;
    }
}
#endif
MATCH_FUNC(0x407300)
void Sc407300::M_407300(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 4);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 4);
    sub_4BEBD0((int)a1, &this->field_54, 4);
}
