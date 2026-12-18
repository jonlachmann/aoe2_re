// C_vt628368 — 24-slot unit action (vtable 0x628368, code 0x68; init wrapper
// 0x53F520 and dtor 0x53F450 live in sim/free_sim.cpp): +0x08 unit, +0x0C
// state, +0x10 target, +0x20.. goal, +0x44 range, +0x4C target-engaged flag,
// +0x54/+0x58 last seen target position, +0x5C target id.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"   // TActList

#define T628368_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

class T628368Master { public: char pad_00[0x2c]; float range_2c; };
class T628368Vis { public: char M_416E20(int a1, int x, int y); };
class T628368Obj;
class T628368World { public: T628368Obj* Get_5EA420(int id); };
class T628368Owner {
public:
    char pad_00[0x88];
    int f88;                      // +0x88
    T628368World* world_8c;       // +0x8C
};
class T628368Obj {
public:
    T628368_PAD4(a) T628368_PAD4(b) T628368_PAD4(c) T628368_PAD4(d)
    T628368_PAD4(e) T628368_PAD4(f) T628368_PAD4(g) T628368_PAD4(h)
    T628368_PAD4(i) T628368_PAD4(j) T628368_PAD4(k) T628368_PAD4(l)
    T628368_PAD4(m) T628368_PAD4(n) T628368_PAD4(o) T628368_PAD4(p)
    T628368_PAD4(q) T628368_PAD4(r) T628368_PAD4(s) T628368_PAD4(t)
    T628368_PAD4(u) T628368_PAD4(v) T628368_PAD4(w) T628368_PAD4(x)
    T628368_PAD4(y) T628368_PAD4(z) T628368_PAD4(A) T628368_PAD4(B)
    T628368_PAD4(C) T628368_PAD4(D) T628368_PAD4(E) T628368_PAD4(F)
    T628368_PAD4(G)
    virtual void H0(); virtual void H1(); virtual void H2();
    virtual void Engage_21C();    // +0x21C
    virtual void Release_220();   // +0x220
    int id_04;                    // +0x04
    T628368Master* master_08;     // +0x08
    T628368Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float Dist_52B460(T628368Obj* o);
    T628368Vis* Get_52BDA0();
};

class C_vt628368 {
public:
    T628368_PAD4(v0)
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual void Activate_1C(int a);  // +0x1C
    T628368_PAD4(v2)
    virtual void v30();
    virtual void Work_34(T628368Obj* o, float x, float y, float z);   // +0x34
    virtual void v38(); virtual void v3c();
    T628368_PAD4(v4) virtual void v50();
    virtual void SetTarget_54(T628368Obj* t);     // +0x54 set target
    virtual void v58();
    virtual void SetState_5C(int v);   // +0x5C set state

    short type_04;                // +4
    char pad_6[0x2];
    T628368Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T628368Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20
    float f2c;                    // +0x2C work task timer (master +0x140)
    int field_30;                 // +0x30 type record (T53FB30Type)
    TActList* actions_34;         // +0x34
    char pad_38[0x8];
    char byte_40;                 // +0x40
    char pad_41[0x3];
    float range_44;               // +0x44
    float field_48;               // +0x48
    unsigned char engaged_4c;     // +0x4C
    char byte_4d;                 // +0x4d
    char pad_4e[0x2];
    int field_50;                 // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C

    void Save_53F5E0(int file);                  // slot +0x14
    void SetState_53FB30(unsigned char s);       // slot +0x5C
    int Target_540510(T628368Obj* o, float x, float y, float z);
    int Update_540580();
    int Engage_540700();
    void Release_540730();
    C_vt628368* D_53F450(int flags);   // 0x53F450 scalar deleting dtor
    C_vt628368* Init_53F520(int a1, int a2, int a3, int a4, int a5);
};
