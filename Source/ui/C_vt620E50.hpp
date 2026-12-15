// C_vt620E50 — vtable class 0x620E50: the type-50 (combat) master object record of
// the DAT unit-type chain (formerly the TU-local view TMasterCombatObj in
// ui/C_cluster_473C10.cpp). Base = type 40 (C_vt620C7C, 0x620C7C), derived = type
// 60 (C_vt621028) and type 70 (sim C_vt62B198). Ctors: copy 0x474D10, load
// 0x474D90, text-read 0x474E00, table-load 0x474E80 (views in the cluster TU);
// size 0x16C (0x475AA0 allocates 0x16C bytes).
#pragma once

#include "Function.hpp"
#include "ui/C_vt620C7C.hpp"

// One armour/attack table entry (+0x124 / +0x12C): class, amount.
struct TMasterAttack {
    short a;
    short b;
};

class C_vt620E50 : public C_vt620C7C {
public:
    GPTR(void) f11c;        // +0x11c projectile/unit type (saved as its +0x72 id)
    unsigned char f120;     // +0x120 default armour
    char pad121;
    short f122;             // +0x122 armour entry count
    GPTR(TMasterAttack) f124; // +0x124 armour entries
    short f128;             // +0x128 attack entry count
    short pad12a;
    GPTR(TMasterAttack) f12c; // +0x12c attack entries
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

    C_vt620E50* D_474D70(int flags);
    int Copy_474F00(C_vt620E50* src);
    int Load_4750D0(int fd, void** tbl2, void** tbl3);
    int Read_475450(void* f, int a2, int a3, int a4);
    int Load_475720(int fd, void** tbl, int a3, int a4);
    void Dtor_475980();
    void* Clone_475AA0();
    void Update_475B10(C_vt620E50* src);
    void Set_475D00(float v, int id);       // slot +0x08
    void Add_475E70(float v, int id);       // slot +0x0C
    void Mul_476090(float v, int id);       // slot +0x10
    void* Vt_4759D0(S4778C0Arg* arg, int a2, int a3, int a4);   // +0x1C make
    void Write_476350(int fd);
    void Save_476450(int fd);
    int Damage_476620(C_vt620E50* attacker);
};
