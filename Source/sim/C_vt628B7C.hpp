// C_vt628B7C — 24-slot unit action (vtable 0x628B7C, dtor 0x546830): makes
// one object of type +0x40 (train/research). +0x44 accumulates progress
// against the type's build time, +0x2C counts down in state 10.
#pragma once

#include "Function.hpp"

#define T628B7C_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

class T628B7CType { public: char pad_00[0x17e]; short time_17e; short w180; };
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class T628B7CWorld {
public:
    char pad_00[0xa8];
    float dt_a8;                  // +0xA8
    int Difficulty_5EA3A0();
};
class T628B7CPlayer {
public:
    T628B7C_PAD4(a) T628B7C_PAD4(b) T628B7C_PAD4(c) T628B7C_PAD4(d)
    T628B7C_PAD4(e) T628B7C_PAD4(f) T628B7C_PAD4(g)
    virtual void h0(); virtual void h1();
    virtual void AddAttr_78(short i, float v);   // +0x78
    T628B7C_PAD4(i0) T628B7C_PAD4(i1) T628B7C_PAD4(i2) T628B7C_PAD4(i3)
    T628B7C_PAD4(j0) T628B7C_PAD4(j1) T628B7C_PAD4(j2) T628B7C_PAD4(j3)
    T628B7C_PAD4(k0) T628B7C_PAD4(k1) T628B7C_PAD4(k2) T628B7C_PAD4(k3)
    T628B7C_PAD4(l0) T628B7C_PAD4(l1) T628B7C_PAD4(l2)
    virtual void Refund_16C(int a1, int id, int unit, int a4);   // +0x16C
    char pad_04[0x74 - 4];
    T628B7CType** types_74;       // +0x74
    char pad_78[0x8c - 0x78];
    T628B7CWorld* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C player id
    int IsHuman_48F970();
    void Count_4AEA70(int id, int delta);
    char CanMake_59F980(short id, float n, int a3);
    float Attr_5A5AD0(int id, int a2);
    void Release_59FA00(short id);
};
class T628B7CUnit {
public:
    T628B7C_PAD4(a) T628B7C_PAD4(b) T628B7C_PAD4(c) T628B7C_PAD4(d)
    T628B7C_PAD4(e) T628B7C_PAD4(f) T628B7C_PAD4(g) T628B7C_PAD4(h)
    T628B7C_PAD4(i) T628B7C_PAD4(j) T628B7C_PAD4(k) T628B7C_PAD4(l)
    T628B7C_PAD4(m) T628B7C_PAD4(n) T628B7C_PAD4(o) T628B7C_PAD4(p)
    T628B7C_PAD4(q) T628B7C_PAD4(r) T628B7C_PAD4(s) T628B7C_PAD4(t)
    T628B7C_PAD4(u) T628B7C_PAD4(v) T628B7C_PAD4(w)
    virtual void M_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    C_vt620C7C* master_08;     // +0x08
    T628B7CPlayer* owner_0c;      // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
    void* Get_52BDA0();
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628B7C_Base
class C_vt628B7C : public C_vt61D2C0 {
public:

    short type_40;                // +0x40
    char pad_42[2];
    float progress_44;            // +0x44
    int f48;                      // +0x48

    void Save_5469F0(int file);                  // slot +0x14
    void Done_546A30(unsigned char ok);
    void SetState_546B40(unsigned char s);
    char Update_546BA0();
    char Finish_546CC0();
    int Cancel_547080();
    char Make_546FF0(int* out);
    void Progress_547130(short* type, short* pct, int a3, int a4);
    C_vt628B7C* D_546830(int flags);   // 0x546830 scalar deleting dtor
};
