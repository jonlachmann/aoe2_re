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
class C_vt627094;
class T628368World { public: C_vt627094* Get_5EA420(int id); };
class T628368Owner {
public:
    char pad_00[0x88];
    int f88;                      // +0x88
    T628368World* world_8c;       // +0x8C
};
#include "sim/C_vt627094.hpp"   // folded: T628368Obj

class C_vt628368 {
public:
    T628368_PAD4(v0)
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual void Activate_1C(int a);  // +0x1C
    T628368_PAD4(v2)
    virtual void v30();
    virtual void Work_34(C_vt627094* o, float x, float y, float z);   // +0x34
    virtual void v38(); virtual void v3c();
    T628368_PAD4(v4) virtual void v50();
    virtual void SetTarget_54(C_vt627094* t);     // +0x54 set target
    virtual void v58();
    virtual void SetState_5C(int v);   // +0x5C set state

    short type_04;                // +4
    char pad_6[0x2];
    C_vt627094* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    C_vt627094* target_10;        // +0x10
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
    int Target_540510(C_vt627094* o, float x, float y, float z);
    int Update_540580();
    int Engage_540700();
    void Release_540730();
    C_vt628368* D_53F450(int flags);   // 0x53F450 scalar deleting dtor
    C_vt628368* Init_53F520(int a1, int a2, int a3, int a4, int a5);
};
