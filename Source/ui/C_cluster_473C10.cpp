#include "Function.hpp"

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (S4781E0, below). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern "C" void __cdecl sub_5F90B0(void* p);
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/S4781E0.hpp"       // type-10 base record (vtable 0x621200)

class TMasterActList {
public:
    void Dtor_58A150();
    void Load_58A160(int fd, void** tbl2, void** tbl3);
};

struct TMasterAttack {
    short a;
    short b;
};

class TMasterAnimObj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual TMasterActList* v64();

    char type;              // +0x04
    char pad5[3];
    char pad8[8];
    short f10;              // +0x10
    char pad12[0x6d - 0x12];
    char f6d;               // +0x6d
    char pad6e[0xb0 - 0x6e];
    char fb0;               // +0xb0
    char padb1[0xc4 - 0xb1];
    float fc4;              // +0xc4

    int Copy_4749B0(TMasterAnimObj* src);
    int Load_4749E0(int fd, void** tbl2, void** tbl3);
    TMasterAnimObj* Clone_474B90();
    void Add_474C50(float v, unsigned char attr);
    void Mul_474C80(float v, unsigned char attr);
};

// Type 25 (vtable 0x620F40): the type-20 record with byte +0x6d forced to 3.
class TMasterDoppObj : public TMasterAnimObj {
public:
    void* Clone_476A90();
    void* Make_4769B0(void* world, float x, float y, int a5, void* t);
    int Copy_4768E0(TMasterDoppObj* src);
    int Load_476900(int fd, void** tbl2, void** tbl3);
};

class TMasterMovingObj : public TMasterAnimObj {
public:
    void* fc8;              // +0xc8
    void* fcc;              // +0xcc
    int fd0;                // +0xd0
    char fd4;               // +0xd4
    char padd5;
    short fd6;              // +0xd6
    char fd8;               // +0xd8
    char padd9[3];
    int fdc;                // +0xdc
    char fe0;               // +0xe0
    char pade1[3];
    float fe4;              // +0xe4
    float fe8;              // +0xe8
    float fec;              // +0xec
    float ff0;              // +0xf0
    float ff4;              // +0xf4

    int Copy_4774C0(TMasterMovingObj* src);
    int Load_477570(int fd, void** tbl2, void** tbl3);
};

class TMasterActionObj : public TMasterMovingObj {
public:
    TMasterActList* ff8;         // +0xf8
    short ffc;              // +0xfc
    short padfe;
    int f100;               // +0x100
    int f104;               // +0x104
    short f108;             // +0x108
    short f10a;             // +0x10a
    char f10c;              // +0x10c
    char pad10d[3];
    void* f110;             // +0x110
    void* f114;             // +0x114
    char f118;              // +0x118
    char pad119[3];

    int Copy_473E40(TMasterActionObj* src);
    int Load_473EE0(int fd, void** tbl2, void** tbl3);
};

class TMasterCombatObj : public TMasterActionObj {
public:
    void* f11c;             // +0x11c
    unsigned char f120;     // +0x120
    char pad121;
    short f122;             // +0x122
    TMasterAttack* f124;           // +0x124
    short f128;             // +0x128
    short pad12a;
    TMasterAttack* f12c;           // +0x12c
    short f130;             // +0x130
    short pad132;
    float f134;             // +0x134
    float f138;             // +0x138
    char f13c;              // +0x13c
    char pad13d[3];
    float f140;             // +0x140
    short f144;             // +0x144
    short f146;             // +0x146
    char f148;              // +0x148
    char pad149;
    short f14a;             // +0x14a
    int f14c;               // +0x14c
    int f150;               // +0x150
    int f154;               // +0x154
    int f158;               // +0x158
    short f15c;             // +0x15c
    short f15e;             // +0x15e
    float f160;             // +0x160
    float f164;             // +0x164
    float f168;             // +0x168

    int Copy_474F00(TMasterCombatObj* src);
    int Load_4750D0(int fd, void** tbl2, void** tbl3);
    void Dtor_475980();
    void Add_475E70(float v, int id);       // slot +0x0C
    void Mul_476090(float v, int id);       // slot +0x10
};

// Type 60 (vtable 0x621028).
class TMasterMissileObj : public TMasterCombatObj {
public:
    char f16c;              // +0x16c
    char f16d;              // +0x16d
    char f16e;              // +0x16e
    char f16f;              // +0x16f
    char f170;              // +0x170
    char pad171[3];
    int f174;               // +0x174

    int Copy_476D20(TMasterMissileObj* src);
    int Load_476D90(int fd, void** tbl2, void** tbl3);
    TMasterMissileObj* Clone_477040();
};

#ifndef MATCHED_NATIVE
// The chain's constructors, written as real C++ constructors so VC6 emits the
// EH frame (base subobject = state 0). Each takes (src, copy) or
// (fd, tbl2, tbl3, load): base ctor with 0, the literal vtable store, then the
// level's Copy_/Load_ when the flag is set. The base classes forward to the
// parent level's ctor; their dtors are empty stand-ins for the unwind path.
// Copy ctors: 10 0x477DA0, 20 0x474790, 25 0x4766F0, 30 0x477240,
// 40 0x473C10, 50 0x474D10, 60 0x476B30, 70 0x5979C0, 80 0x596130.
// Load ctors: 10 0x477DF0, 20 0x474840, 30 0x4772F0, 40 0x473CD0,
// 50 0x474D90, 60 0x476BB0.
class TMasterCtorCalls {
public:
    void CopyCtor10(void* src, int copy);
    void CopyCtor20(void* src, int copy);
    void CopyCtor30(void* src, int copy);
    void CopyCtor40(void* src, int copy);
    void CopyCtor50(void* src, int copy);
    void LoadCtor10(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor20(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor30(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor40(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor50(int fd, void** tbl2, void** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, void** t2, void** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
TMASTER_COPY_BASE(TMasterCopyBase10, CopyCtor10)
TMASTER_COPY_BASE(TMasterCopyBase20, CopyCtor20)
TMASTER_COPY_BASE(TMasterCopyBase30, CopyCtor30)
TMASTER_COPY_BASE(TMasterCopyBase40, CopyCtor40)
TMASTER_COPY_BASE(TMasterCopyBase50, CopyCtor50)
TMASTER_LOAD_BASE(TMasterLoadBase10, LoadCtor10)
TMASTER_LOAD_BASE(TMasterLoadBase20, LoadCtor20)
TMASTER_LOAD_BASE(TMasterLoadBase30, LoadCtor30)
TMASTER_LOAD_BASE(TMasterLoadBase40, LoadCtor40)
TMASTER_LOAD_BASE(TMasterLoadBase50, LoadCtor50)

class TMasterCopy20_474790 : public TMasterCopyBase10 {
public:
    TMasterCopy20_474790(void* src, int copy);
    char body_[0xc8];      // EBO: the empty base adds nothing
};
class TMasterLoad20_474840 : public TMasterLoadBase10 {
public:
    TMasterLoad20_474840(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy25_4766F0 : public TMasterCopyBase20 {
public:
    TMasterCopy25_4766F0(void* src, int copy);
    char body_[0xc8];      // the type-25 master record size
};
class TMasterLoad25_476770 : public TMasterLoadBase20 {
public:
    TMasterLoad25_476770(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy40_473C10 : public TMasterCopyBase30 {
public:
    TMasterCopy40_473C10(void* src, int copy);
};
class TMasterLoad40_473CD0 : public TMasterLoadBase30 {
public:
    TMasterLoad40_473CD0(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy50_474D10 : public TMasterCopyBase40 {
public:
    TMasterCopy50_474D10(void* src, int copy);
};
class TMasterLoad50_474D90 : public TMasterLoadBase40 {
public:
    TMasterLoad50_474D90(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy60_476B30 : public TMasterCopyBase50 {
public:
    TMasterCopy60_476B30(void* src, int copy);
    char body_[0x178];     // 0x477040 allocates 0x178 bytes
};
class TMasterLoad60_476BB0 : public TMasterLoadBase50 {
public:
    TMasterLoad60_476BB0(int fd, void** tbl2, void** tbl3, int load);
};
#endif

#ifndef MATCHED_NATIVE
// 0x473C10 — type-40 copy ctor (vtable 0x620C7C).
MATCH_FUNC(0x473C10)
TMasterCopy40_473C10::TMasterCopy40_473C10(void* src, int copy) : TMasterCopyBase30(src)
{
    *(int*)this = 0x620c7c;
    if (copy)
        ((TMasterActionObj*)this)->Copy_473E40((TMasterActionObj*)src);
}

// 0x473CD0 — type-40 load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473CD0)
TMasterLoad40_473CD0::TMasterLoad40_473CD0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase30(fd, tbl2, tbl3)
{
    *(int*)this = 0x620c7c;
    if (load)
        ((TMasterActionObj*)this)->Load_473EE0(fd, tbl2, tbl3);
}
#endif

// 0x473E40 — copy the type-40 (action) record from src after the base copy.
MATCH_FUNC(0x473E40)
int TMasterActionObj::Copy_473E40(TMasterActionObj* src)
{
    Copy_4774C0(src);
    type = 40;
    ffc = src->ffc;
    f100 = src->f100;
    f104 = src->f104;
    f108 = src->f108;
    f10a = src->f10a;
    f10c = src->f10c;
    f110 = src->f110;
    f114 = src->f114;
    f118 = src->f118;
    ff8 = src->ff8;
    return 1;
}

MATCH_FUNC(0x473EE0)
int TMasterActionObj::Load_473EE0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_477570(fd, tbl2, tbl3);
    type = 40;
    sub_4BE980(fd, (char*)&ffc, 2);
    sub_4BE980(fd, (char*)&f100, 4);
    sub_4BE980(fd, (char*)&f104, 4);
    sub_4BE980(fd, (char*)&f108, 2);
    sub_4BE980(fd, (char*)&f10a, 2);
    sub_4BE980(fd, (char*)&f10c, 1);
    sub_4BE980(fd, (char*)&a, 2);
    if (g_6611fc >= 6.92f)
        sub_4BE980(fd, (char*)&b, 2);
    else
        b = a;
    sub_4BE980(fd, (char*)&f118, 1);
    f110 = a >= 0 ? tbl3[a] : 0;
    f114 = b >= 0 ? tbl3[b] : 0;
    if (g_6611fc < 11.24f) {
        ff8 = v64();
        ff8->Load_58A160(fd, tbl2, tbl3);
        TMasterActList* p = ff8;
        if (p) {
            p->Dtor_58A150();
            sub_5F90B0(p);
        }
    }
    ff8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[f10];
    return 1;
#else
    return 1;
#endif
}

#ifndef MATCHED_NATIVE
// 0x474790 — type-20 copy ctor (vtable 0x620D6C).
MATCH_FUNC(0x474790)
TMasterCopy20_474790::TMasterCopy20_474790(void* src, int copy) : TMasterCopyBase10(src)
{
    *(int*)this = 0x620d6c;
    if (copy)
        ((TMasterAnimObj*)this)->Copy_4749B0((TMasterAnimObj*)src);
}

// 0x474840 — type-20 load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474840)
TMasterLoad20_474840::TMasterLoad20_474840(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase10(fd, tbl2, tbl3)
{
    *(int*)this = 0x620d6c;
    if (load)
        ((TMasterAnimObj*)this)->Load_4749E0(fd, tbl2, tbl3);
}
#endif

// 0x4749B0 — copy the type-20 record: base copy, then the float at +0xc4.
MATCH_FUNC(0x4749B0)
int TMasterAnimObj::Copy_4749B0(TMasterAnimObj* src)
{
    ((S4781E0*)this)->Copy_477EA0((S4781E0*)src);
    type = 20;
    fc4 = src->fc4;
    return 1;
}

// 0x4749E0 — load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x4749E0)
int TMasterAnimObj::Load_4749E0(int fd, void** tbl2, void** tbl3)
{
    ((S4781E0*)this)->Load_4781E0(fd, tbl2, tbl3);
    type = 20;
    sub_4BE980(fd, (char*)&fc4, 4);
    return 1;
}

// 0x474B90 — clone: new 0xC8-byte type-20 record copied from this.
MATCH_FUNC(0x474B90)
TMasterAnimObj* TMasterAnimObj::Clone_474B90()
{
#ifndef MATCHED_NATIVE
    return (TMasterAnimObj*)new TMasterCopy20_474790(this, 1);
#else
    return 0;
#endif
}

// 0x474C50 — attribute add: 5 adds to the float at +0xc4, else the base.
MATCH_FUNC(0x474C50)
void TMasterAnimObj::Add_474C50(float v, unsigned char attr)
{
    if (attr != 5) {
        ((S4781E0*)this)->Add_479830(v, attr);
        return;
    }
    fc4 = v + fc4;
}

// 0x474C80 — attribute multiply: 5 scales the float at +0xc4, else the base.
MATCH_FUNC(0x474C80)
void TMasterAnimObj::Mul_474C80(float v, unsigned char attr)
{
    if (attr != 5) {
        ((S4781E0*)this)->Mul_479910(v, attr);
        return;
    }
    fc4 = v * fc4;
}

#ifndef MATCHED_NATIVE
// 0x474D10 — type-50 copy ctor (vtable 0x620E50).
MATCH_FUNC(0x474D10)
TMasterCopy50_474D10::TMasterCopy50_474D10(void* src, int copy) : TMasterCopyBase40(src)
{
    *(int*)this = 0x620e50;
    if (copy)
        ((TMasterCombatObj*)this)->Copy_474F00((TMasterCombatObj*)src);
}

// 0x474D90 — type-50 load ctor (vtable 0x620E50).
MATCH_FUNC(0x474D90)
TMasterLoad50_474D90::TMasterLoad50_474D90(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase40(fd, tbl2, tbl3)
{
    *(int*)this = 0x620e50;
    if (load)
        ((TMasterCombatObj*)this)->Load_4750D0(fd, tbl2, tbl3);
}
#endif

// 0x474F00 — copy the type-50 (combat) record from src after the base copy.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x474F00)
int TMasterCombatObj::Copy_474F00(TMasterCombatObj* src)
{
#ifndef MATCHED_NATIVE
    Copy_473E40(src);
    type = 50;
    f11c = src->f11c;
    f120 = src->f120;
    f128 = src->f128;
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        memcpy(f12c, src->f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    f122 = src->f122;
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        memcpy(f124, src->f124, f122 * 4);
    } else {
        f124 = 0;
    }
    f130 = src->f130;
    f134 = src->f134;
    f138 = src->f138;
    f140 = src->f140;
    f144 = src->f144;
    f146 = src->f146;
    f148 = src->f148;
    f14a = src->f14a;
    f14c = src->f14c;
    f150 = src->f150;
    f154 = src->f154;
    f13c = src->f13c;
    f158 = src->f158;
    f15c = src->f15c;
    f15e = src->f15e;
    f160 = src->f160;
    f164 = src->f164;
    f168 = src->f168;
#endif
    return 1;
}

MATCH_FUNC(0x4750D0)
int TMasterCombatObj::Load_4750D0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short s;
    int i;

    Load_473EE0(fd, tbl2, tbl3);
    type = 50;
    sub_4BE980(fd, (char*)&f120, 1);
    sub_4BE980(fd, (char*)&f128, 2);
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        sub_4BE980(fd, (char*)f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    sub_4BE980(fd, (char*)&f122, 2);
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        sub_4BE980(fd, (char*)f124, f122 * 4);
    } else {
        f124 = 0;
    }
    sub_4BE980(fd, (char*)&f130, 2);
    sub_4BE980(fd, (char*)&f134, 4);
    sub_4BE980(fd, (char*)&f138, 4);
    sub_4BE980(fd, (char*)&f140, 4);
    sub_4BE980(fd, (char*)&f144, 2);
    sub_4BE980(fd, (char*)&f146, 2);
    sub_4BE980(fd, (char*)&f148, 1);
    sub_4BE980(fd, (char*)&f14a, 2);
    sub_4BE980(fd, (char*)&f14c, 4);
    sub_4BE980(fd, (char*)&f150, 4);
    sub_4BE980(fd, (char*)&f154, 4);
    sub_4BE980(fd, (char*)&f13c, 1);
    sub_4BE980(fd, (char*)&f158, 4);
    if (g_6611fc >= 10.36f) {
        sub_4BE980(fd, (char*)&f168, 4);
    } else {
        f168 = f146;
        f146 = 0;
    }
    sub_4BE980(fd, (char*)&s, 2);
    f11c = s >= 0 ? tbl2[s] : 0;
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&f15c, 2);
        sub_4BE980(fd, (char*)&f15e, 2);
        sub_4BE980(fd, (char*)&f160, 4);
        sub_4BE980(fd, (char*)&f164, 4);
        return 1;
    }
    f15c = -1;
    if (f124) {
        for (i = 0; i < f122; i++) {
            if (f124[i].a == 4 && f124[i].b > f15c)
                f15c = f124[i].b;
        }
    }
    if (f15c == -1) {
        f15c = f120;
        if (f124) {
            for (i = 0; i < f122; i++) {
                if (f124[i].b > f15c)
                    f15c = f124[i].b;
            }
        }
    }
    f15e = 0;
    if (f12c) {
        for (i = 0; i < f128; i++) {
            if ((f12c[i].a == 4 || f12c[i].a == 3) && f12c[i].b > f15e)
                f15e = f12c[i].b;
        }
    }
    if (f15e == 0 && f12c) {
        for (i = 0; i < f128; i++) {
            if (f12c[i].b > f15e)
                f15e = f12c[i].b;
        }
    }
    f160 = f134;
    f164 = f140;
    return 1;
#else
    return 1;
#endif
}

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
class TMasterDtorCalls {
public:
    void Dtor40_474250();
};
MATCH_FUNC(0x475980)
void TMasterCombatObj::Dtor_475980()
{
    *(int*)this = 0x620e50;
    if (f12c) {
        sub_5F90B0(f12c);
        f12c = 0;
    }
    if (f124) {
        sub_5F90B0(f124);
        f124 = 0;
    }
    ((TMasterDtorCalls*)this)->Dtor40_474250();
}

// 0x475E70 — type-50 slot +0x0C: add v to the attribute selected by the low
// byte of id (6 +0xD0, 10 +0x140, 11 +0x146, 12 +0x134, 15 +0x120, 16 +0x144,
// 18 sets +0x130, 20 +0x158, 22 +0x138); ids 8/9 add the low byte of (int)v to
// the attack/armour entry whose class is the next byte. Other ids go to the
// type-40 slot 0x474550.
class TMasterAttrCalls {
public:
    void Add40_474550(float v, int id);
    void Mul40_474590(float v, int id);
};
MATCH_FUNC(0x475E70)
void TMasterCombatObj::Add_475E70(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f124) {
            for (unsigned short i = 0; i < f122; i++) {
                if (f124[i].a == cls) {
                    f124[i].b += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f12c) {
            for (unsigned short i = 0; i < f128; i++) {
                if (f12c[i].a == cls) {
                    f12c[i].b += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 6:
        *(float*)&fd0 += v;
        return;
    case 10:
        f140 += v;
        return;
    case 11:
        f146 += (short)(int)v;
        return;
    case 12:
        f134 += v;
        return;
    case 15:
        f120 += (unsigned char)(int)v;
        return;
    case 16:
        f144 += (short)(int)v;
        return;
    case 18:
        f130 = (short)(int)v;
        return;
    case 20:
        *(float*)&f158 += v;
        return;
    case 22:
        f138 += v;
        return;
    default:
        ((TMasterAttrCalls*)this)->Add40_474550(v, id);
        return;
    }
}

// 0x476090 — type-50 slot +0x10: the multiply counterpart of 0x475E70
// (integer fields rounded with +0.5; ids 8/9 scale the entry by the low byte
// of (int)v in percent). Other ids go to the type-40 slot 0x474590.
// The float temps pct/fb give the original's fild + fmulp (no fimul) and its
// shared tail between cases 8 and 9.
MATCH_FUNC(0x476090)
void TMasterCombatObj::Mul_476090(float v, int id)
{
    int iv;
    unsigned short i;
    switch ((unsigned char)id) {
    case 8: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f124) {
            for (i = 0; i < f122; i++) {
                if (f124[i].a == cls) {
                    short* p = &f124[i].b;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f12c) {
            for (i = 0; i < f128; i++) {
                if (f12c[i].a == cls) {
                    short* p = &f12c[i].b;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 6:
        *(float*)&fd0 *= v;
        return;
    case 10:
        f140 *= v;
        return;
    case 11:
        f146 = (short)(f146 * v + 0.5f);
        return;
    case 12:
        f134 *= v;
        return;
    case 15:
        f120 = (unsigned char)(f120 * v + 0.5f);
        return;
    case 16:
        f144 = (short)(f144 * v + 0.5f);
        return;
    case 18:
        f130 = (short)(f130 * v + 0.5f);
        return;
    case 20:
        *(float*)&f158 *= v;
        return;
    case 22:
        f138 *= v;
        return;
    default:
        ((TMasterAttrCalls*)this)->Mul40_474590(v, id);
        return;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4766F0 — type-25 copy ctor (vtable 0x620F40).
MATCH_FUNC(0x4766F0)
TMasterCopy25_4766F0::TMasterCopy25_4766F0(void* src, int copy) : TMasterCopyBase20(src)
{
    *(int*)this = 0x620f40;
    if (copy)
        ((TMasterDoppObj*)this)->Copy_4768E0((TMasterDoppObj*)src);
}

// 0x476770 — type-25 load ctor (vtable 0x620F40).
MATCH_FUNC(0x476770)
TMasterLoad25_476770::TMasterLoad25_476770(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    *(int*)this = 0x620f40;
    if (load)
        ((TMasterDoppObj*)this)->Load_476900(fd, tbl2, tbl3);
}
#endif

// 0x4768E0 — copy the type-25 record (type-20 copy, +0x6d forced to 3).
MATCH_FUNC(0x4768E0)
int TMasterDoppObj::Copy_4768E0(TMasterDoppObj* src)
{
    Copy_4749B0(src);
    type = 25;
    f6d = 3;
    return 1;
}

// 0x476900 — load the type-25 record (the type-20 load, retyped).
MATCH_FUNC(0x476900)
int TMasterDoppObj::Load_476900(int fd, void** tbl2, void** tbl3)
{
    Load_4749E0(fd, tbl2, tbl3);
    type = 25;
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x4769B0 / 0x476A90 — type-25 master record factory and clone.
// The returned pool object is a vtable-0x6205D0 unit; slot +0x2EC (index 187)
// takes the type record, world, x, y, a5 and the target as stack args.
#ifndef MATCHED_NATIVE
class T4769B0Obj {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual void d144();
    virtual void d145();
    virtual void d146();
    virtual void d147();
    virtual void d148();
    virtual void d149();
    virtual void d150();
    virtual void d151();
    virtual void d152();
    virtual void d153();
    virtual void d154();
    virtual void d155();
    virtual void d156();
    virtual void d157();
    virtual void d158();
    virtual void d159();
    virtual void d160();
    virtual void d161();
    virtual void d162();
    virtual void d163();
    virtual void d164();
    virtual void d165();
    virtual void d166();
    virtual void d167();
    virtual void d168();
    virtual void d169();
    virtual void d170();
    virtual void d171();
    virtual void d172();
    virtual void d173();
    virtual void d174();
    virtual void d175();
    virtual void d176();
    virtual void d177();
    virtual void d178();
    virtual void d179();
    virtual void d180();
    virtual void d181();
    virtual void d182();
    virtual void d183();
    virtual void d184();
    virtual void d185();
    virtual void d186();
    virtual void M_2EC(TMasterDoppObj* src, void* world, float x, float y, int a5, void* t); // +0x2EC
};
class T4769B0Pool {
public:
    T4769B0Obj* Find_5EA880(char type);
};
struct T4769B0World {
    char pad_00[0x8c];
    T4769B0Pool* pool_8c;         // +0x8C
};
class T45CEA0Object {
public:
    T45CEA0Object(int a1, int a2, float a3, float a4, int a5, int a6, void* t);
    char pad_00[0xcc];
};

// 0x4769B0 — make a type-25 unit: reuse a pool object when fb0 is set via
// 0x5EA880(type), else new the 0xCC-byte vtable-0x6205D0 unit through 0x45CEA0.
MATCH_FUNC(0x4769B0)
void* TMasterDoppObj::Make_4769B0(void* world, float x, float y, int a5, void* t)
{
    if (fb0) {
        T4769B0Obj* o = ((T4769B0World*)world)->pool_8c->Find_5EA880(type);
        if (o) {
            o->M_2EC(this, world, x, y, a5, t);
            return o;
        }
    }
    return new T45CEA0Object((int)this, (int)world, x, y, a5, 1, t);
}

// 0x476A90 — clone: new 0xC8-byte copy via the type-25 copy ctor 0x4766F0.
MATCH_FUNC(0x476A90)
void* TMasterDoppObj::Clone_476A90()
{
    return new TMasterCopy25_4766F0(this, 1);
}
#endif

// 0x476B30 — type-60 copy ctor (vtable 0x621028).
MATCH_FUNC(0x476B30)
TMasterCopy60_476B30::TMasterCopy60_476B30(void* src, int copy) : TMasterCopyBase50(src)
{
    *(int*)this = 0x621028;
    if (copy)
        ((TMasterMissileObj*)this)->Copy_476D20((TMasterMissileObj*)src);
}

// 0x476BB0 — type-60 load ctor (vtable 0x621028).
MATCH_FUNC(0x476BB0)
TMasterLoad60_476BB0::TMasterLoad60_476BB0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase50(fd, tbl2, tbl3)
{
    *(int*)this = 0x621028;
    if (load)
        ((TMasterMissileObj*)this)->Load_476D90(fd, tbl2, tbl3);
}
#endif

// 0x476D20 — copy the type-60 record from src after the base copy.
MATCH_FUNC(0x476D20)
int TMasterMissileObj::Copy_476D20(TMasterMissileObj* src)
{
    Copy_474F00(src);
    type = 60;
    f16c = src->f16c;
    f16d = src->f16d;
    f16e = src->f16e;
    f16f = src->f16f;
    f170 = src->f170;
    f174 = src->f174;
    return 1;
}

// 0x476D90 — load the type-60 record after the base load.
MATCH_FUNC(0x476D90)
int TMasterMissileObj::Load_476D90(int fd, void** tbl2, void** tbl3)
{
    Load_4750D0(fd, tbl2, tbl3);
    type = 60;
    sub_4BE980(fd, &f16c, 1);
    sub_4BE980(fd, &f16d, 1);
    sub_4BE980(fd, &f16e, 1);
    sub_4BE980(fd, &f16f, 1);
    sub_4BE980(fd, &f170, 1);
    sub_4BE980(fd, (char*)&f174, 4);
    return 1;
}

// 0x477040 — clone: new 0x178-byte type-60 record copied from this.
MATCH_FUNC(0x477040)
TMasterMissileObj* TMasterMissileObj::Clone_477040()
{
#ifndef MATCHED_NATIVE
    return (TMasterMissileObj*)new TMasterCopy60_476B30(this, 1);
#else
    return 0;
#endif
}

#ifndef MATCHED_NATIVE
// 0x477240 — type-30 copy ctor (vtable 0x621110): range defaults, then copy.
MATCH_FUNC(0x477240)
TMasterCopy30_477240::TMasterCopy30_477240(void* src, int copy) : TMasterCopyBase20(src)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (copy)
        self->Copy_4774C0((TMasterMovingObj*)src);
}

// 0x4772F0 — type-30 load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x4772F0)
TMasterLoad30_4772F0::TMasterLoad30_4772F0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (load)
        self->Load_477570(fd, tbl2, tbl3);
}
#endif

// 0x4774C0 — copy the type-30 (moving) record from src after the base copy;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4774C0)
int TMasterMovingObj::Copy_4774C0(TMasterMovingObj* src)
{
    Copy_4749B0(src);
    type = 30;
    fc8 = src->fc8;
    fcc = src->fcc;
    fd0 = src->fd0;
    fd4 = src->fd4;
    fd6 = src->fd6;
    fd8 = src->fd8;
    fdc = src->fdc;
    fe0 = src->fe0;
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
    return 1;
}

MATCH_FUNC(0x477570)
int TMasterMovingObj::Load_477570(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_4749E0(fd, tbl2, tbl3);
    type = 30;
    sub_4BE980(fd, (char*)&a, 2);
    sub_4BE980(fd, (char*)&b, 2);
    sub_4BE980(fd, (char*)&fd0, 4);
    sub_4BE980(fd, (char*)&fd4, 1);
    sub_4BE980(fd, (char*)&fd6, 2);
    sub_4BE980(fd, (char*)&fd8, 1);
    sub_4BE980(fd, (char*)&fdc, 4);
    sub_4BE980(fd, (char*)&fe0, 1);
    fc8 = a >= 0 ? tbl2[a] : 0;
    fcc = b >= 0 ? tbl2[b] : 0;
    if (g_6611fc >= 10.28f) {
        sub_4BE980(fd, (char*)&fe4, 4);
        sub_4BE980(fd, (char*)&fe8, 4);
        sub_4BE980(fd, (char*)&fec, 4);
        sub_4BE980(fd, (char*)&ff0, 4);
        sub_4BE980(fd, (char*)&ff4, 4);
        return 1;
    }
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
    return 1;
#else
    return 1;
#endif
}
#include "ui/S4781E0Entry.hpp"
#include "ui/S4781E0.hpp"

// 0x477DA0 — type-10 copy ctor (vtable 0x621200; no base, no EH frame).
MATCH_FUNC(0x477DA0)
S4781E0* S4781E0::Ctor_477DA0(S4781E0* src, int copy)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (copy)
        Copy_477EA0(src);
#endif
    return this;
}

// 0x477DF0 — type-10 load ctor (vtable 0x621200): Load_4781E0 (above)
// when `load` is set.
MATCH_FUNC(0x477DF0)
S4781E0* S4781E0::Ctor_477DF0(int fd, void** tbl2, void** tbl3, int load)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (load)
        Load_4781E0(fd, tbl2, tbl3);
#endif
    return this;
}

// 0x477EA0 — copy the base object-type record (type byte 10) from src.
void __cdecl sub_499C40(void** a1, char* a2);
MATCH_FUNC(0x477EA0)
int S4781E0::Copy_477EA0(S4781E0* src)
{
#ifndef MATCHED_NATIVE
    short i;
    type = 10;
    fb0 = src->fb0;
    fc = src->fc;
    fe = src->fe;
    f12 = f10 = src->f10;
    f14 = f10;
    f16 = src->f16;
    f18 = src->f18;
    f1c = src->f1c;
    f20 = src->f20;
    f24 = src->f24;
    f28 = src->f28;
    f2a = src->f2a;
    f2c = src->f2c;
    f30 = src->f30;
    f34 = src->f34;
    f38 = src->f38;
    f3c = src->f3c;
    f44 = src->f44;
    f4c = src->f4c;
    f50 = src->f50;
    f52 = src->f52;
    f53 = src->f53;
    f54 = src->f54;
    f56 = src->f56;
    f58 = src->f58;
    f5a = src->f5a;
    f5b = src->f5b;
    f5c = src->f5c;
    f5e = src->f5e;
    f60 = src->f60;
    f62 = src->f62;
    f64 = src->f64;
    f68 = src->f68;
    f6c = src->f6c;
    f6d = src->f6d;
    f6e = src->f6e;
    f70 = src->f70;
    f84 = src->f84;
    f88 = src->f88;
    f93 = src->f93;
    f94 = src->f94;
    f95 = src->f95;
    f96 = src->f96;
    f97 = src->f97;
    f8c = src->f8c;
    f40 = src->f40;
    f48 = src->f48;
    f99 = src->f99;
    f9a = src->f9a;
    f98 = src->f98;
    fa4 = src->fa4;
    fa8 = src->fa8;
    fac = src->fac;
    fb1 = src->fb1;
    fb2 = src->fb2;
    fb3 = src->fb3;
    fb4 = src->fb4;
    fb5 = src->fb5;
    fb8 = src->fb8;
    fbc = src->fbc;
    fc0 = src->fc0;
    fa0 = src->fa0;
    fa1 = src->fa1;
    fa2 = src->fa2;
    for (i = 0; i < 3; i++)
    {
        f72[i] = src->f72[i];
        f78[i] = src->f78[i];
        f90[i] = src->f90[i];
    }
    f9b = src->f9b;
    if (f9b > 0)
    {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++)
        {
            f9c[i].ptr = src->f9c[i].ptr;
            f9c[i].b4 = src->f9c[i].b4;
            f9c[i].b5 = src->f9c[i].b5;
        }
    }
    else
        f9c = 0;
    buf8 = 0;
    sub_499C40(&buf8, (char*)src->buf8);
#endif
    return 1;
}

// 0x4781E0 — load the base object-type record (type byte 10) from fd.
// Called by the vtable-0x621200 load ctor 0x477DF0 and the type-20 loader
// 0x4749E0. Fields gated on the data version float g_6611fc; the two short
// index arrays resolve through tbl2/tbl3 (negative index -> NULL).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern float g_6611fc;
#include "ui/S4781E0Entry.hpp"
#include "ui/S4781E0.hpp"

MATCH_FUNC(0x4781E0)
int S4781E0::Load_4781E0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, (char*)&len8, 2);
    sub_4BE980(fd, (char*)&f10, 2);
    sub_4BE980(fd, (char*)&fc, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, (char*)&fe, 2);
    else
        fe = -1;
    sub_4BE980(fd, (char*)&f16, 2);
    sub_4BE980(fd, (char*)&s2_0, 2);
    sub_4BE980(fd, (char*)&s2_1, 2);
    sub_4BE980(fd, (char*)&s2_2, 2);
    sub_4BE980(fd, (char*)&s2_3, 2);
    sub_4BE980(fd, (char*)&f28, 1);
    sub_4BE980(fd, (char*)&f2a, 2);
    sub_4BE980(fd, (char*)&f2c, 4);
    sub_4BE980(fd, (char*)&f30, 1);
    sub_4BE980(fd, (char*)&f34, 4);
    sub_4BE980(fd, (char*)&f38, 4);
    sub_4BE980(fd, (char*)&f3c, 4);
    sub_4BE980(fd, (char*)&s3_2, 2);
    sub_4BE980(fd, (char*)&s3_3, 2);
    sub_4BE980(fd, (char*)&f50, 2);
    sub_4BE980(fd, (char*)&f52, 1);
    sub_4BE980(fd, (char*)&f53, 1);
    sub_4BE980(fd, (char*)&f54, 2);
    sub_4BE980(fd, (char*)&f56, 1);
    sub_4BE980(fd, (char*)&f58, 2);
    sub_4BE980(fd, (char*)&f5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&f5b, 1);
    else
        f5b = 0;
    sub_4BE980(fd, (char*)&f5c, 2);
    sub_4BE980(fd, (char*)&f5e, 2);
    sub_4BE980(fd, (char*)&f60, 2);
    sub_4BE980(fd, (char*)&f62, 2);
    sub_4BE980(fd, (char*)&f64, 4);
    sub_4BE980(fd, (char*)&f68, 4);
    sub_4BE980(fd, (char*)&f6c, 1);
    sub_4BE980(fd, (char*)&f6d, 1);
    sub_4BE980(fd, (char*)&f6e, 2);
    sub_4BE980(fd, (char*)&f70, 1);
    sub_4BE980(fd, (char*)&f84, 2);
    sub_4BE980(fd, (char*)&f88, 4);
    sub_4BE980(fd, (char*)&f93, 1);
    sub_4BE980(fd, (char*)&f94, 1);
    sub_4BE980(fd, (char*)&f95, 1);
    sub_4BE980(fd, (char*)&f96, 1);
    sub_4BE980(fd, (char*)&f97, 1);
    sub_4BE980(fd, (char*)&f8c, 4);
    sub_4BE980(fd, (char*)&f98, 1);
    sub_4BE980(fd, (char*)&fa4, 4);
    sub_4BE980(fd, (char*)&fa8, 4);
    sub_4BE980(fd, (char*)&fac, 4);
    sub_4BE980(fd, (char*)&fb0, 1);
    sub_4BE980(fd, (char*)&fb1, 1);
    sub_4BE980(fd, (char*)&fb2, 1);
    sub_4BE980(fd, (char*)&fb3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, (char*)&fa0, 1);
    else
        fa0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, (char*)&fa1, 1);
    else
        fa1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, (char*)&fa2, 1);
    else
        fa2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, (char*)&fb4, 1);
        sub_4BE980(fd, (char*)&fb5, 1);
        sub_4BE980(fd, (char*)&fb8, 4);
        sub_4BE980(fd, (char*)&fbc, 4);
        sub_4BE980(fd, (char*)&fc0, 4);
    } else {
        fb4 = 0;
        fb5 = 0;
        fb8 = f34;
        fbc = f38;
        fc0 = f3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, (char*)&f72[i], 2);
        sub_4BE980(fd, (char*)&f78[i], 4);
        sub_4BE980(fd, (char*)&f90[i], 1);
    }
    sub_4BE980(fd, (char*)&f9b, 1);
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            sub_4BE980(fd, (char*)&e, 2);
            sub_4BE980(fd, (char*)&f9c[i].b4, 2);
            sub_4BE980(fd, (char*)&f9c[i].b5, 1);
            f9c[i].ptr = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        f9c = 0;
    }
    sub_4BE980(fd, (char*)&s3_0, 2);
    sub_4BE980(fd, (char*)&s3_1, 2);
    sub_4BE980(fd, (char*)&f99, 1);
    sub_4BE980(fd, (char*)&f9a, 1);
    if (len8 > 0) {
        buf8 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, (char*)buf8, len8);
    } else {
        buf8 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, (char*)&f12, 2);
    else
        f12 = f10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, (char*)&f14, 2);
    else
        f14 = f10;
    f40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    f48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    f44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    f4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    f18 = s2_0 >= 0 ? tbl2[s2_0] : 0;
    f1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    f20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    f24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    return 1;
#else
    return 0;
#endif
}

// 0x4791D0 — destructor body: free the +0x08 buffer and the +0x9C entry array.
MATCH_FUNC(0x4791D0)
void S4781E0::Dtor_4791D0()
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
#endif
    if (buf8) {
        sub_5F90B0(buf8);
        buf8 = 0;
    }
    if (f9c) {
        sub_5F90B0(f9c);
        f9c = 0;
    }
}

// 0x479210 — make an object of this type: reuse one from world->pool_8c
// (when +0xB0 is set) via its slot +4, else new a 0xA4-byte object (0x526890).
class T479210Obj {
public:
    virtual void V0();
    virtual void Reuse_04(S4781E0* type, void* world, int a2, int a3, int a4);
};
class T479210Pool {
public:
    T479210Obj* Find_5EA880(char type);
};
struct T479210World {
    char pad[0x8c];
    T479210Pool* pool_8c;
};
class T526890 {
public:
    T526890(S4781E0* type, void* world, int a2, int a3, int a4, int flag);
    char pad[0xa4];
};
MATCH_FUNC(0x479210)
void* S4781E0::Make_479210(void* world, int a2, int a3, int a4)
{
    if (fb0) {
        T479210Obj* o = ((T479210World*)world)->pool_8c->Find_5EA880(type);
        if (o) {
            o->Reuse_04(this, world, a2, a3, a4);
            return o;
        }
    }
    return new T526890(this, world, a2, a3, a4, 1);
}

// 0x4792E0 — clone: new 0xC4-byte copy via the copy ctor 0x477DA0.
class T477DA0 {
public:
    T477DA0(S4781E0* src, int flag);
    char pad[0xc4];
};
MATCH_FUNC(0x4792E0)
void* S4781E0::Clone_4792E0()
{
    return new T477DA0(this, 1);
}

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f
MATCH_FUNC(0x479830)
void S4781E0::Add_479830(float v, unsigned char attr)
{
    switch (attr) {
    case 0: f2a += (short)v; break;
    case 1: f2c += v; break;
    case 2: f30 += (char)v; break;
    case 3: f34 += v; break;
    case 4: f38 += v; break;
    case 14: f84 += (short)v; break;
    case 21: f78[0] += (short)v; break;
    }
}

MATCH_FUNC(0x479910)
void S4781E0::Mul_479910(float v, unsigned char attr)
{
    switch (attr) {
    case 0: f2a = (short)(f2a * v + g_61c588); break;
    case 1: f2c *= v; break;
    case 2: f30 = (unsigned char)((unsigned char)f30 * v + g_61c588); break;
    case 3: f34 *= v; break;
    case 4: f38 *= v; break;
    case 14: f84 = (short)(f84 * v + g_61c588); break;
    case 21: { float t = f78[0]; t *= v; f78[0] = (short)(t + g_61c588); } break;
    }
}
