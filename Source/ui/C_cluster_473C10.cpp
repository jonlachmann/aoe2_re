#include "Function.hpp"

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (free_ui.cpp S4781E0). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern "C" void __cdecl sub_5F90B0(void* p);
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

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
    char pad12[0xc8 - 0x12];

    int Load_4749E0(int fd, void** tbl2, void** tbl3);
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
};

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
