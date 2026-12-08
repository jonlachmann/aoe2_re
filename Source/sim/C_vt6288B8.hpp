// C_vt6288B8 — 24-slot unit action (vtable 0x6288B8) on the RGE action base
// (0x409xxx slots; +0x08 unit, +0x0C state, +0x10 target, +0x20..+0x28 goal,
// +0x34 sub-action list, slot +0x5C set state).
#pragma once

#include "Function.hpp"

class T6288B8Master {             // unit +0x08
public:
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x108 - 0x12];
    short work_id_108;            // +0x108
    short work_id_10a;            // +0x10A
};
#define T6288B8_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
class T6288B8Unit {
public:
    T6288B8_PAD4(a) T6288B8_PAD4(b) T6288B8_PAD4(c) T6288B8_PAD4(d)
    T6288B8_PAD4(e) T6288B8_PAD4(f) T6288B8_PAD4(g) T6288B8_PAD4(h)
    virtual void i0(); virtual void i1();
    virtual void SetTask_88(short id, int a2);   // +0x88
    int id_04;                    // +0x04
    T6288B8Master* master_08;     // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x44 - 0x10];
    float work_44;                // +0x44 work rate
    char pad_48[4];
    short task_4c;                // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    T6288B8Unit* parent_1c4;      // +0x1C4
};
class T6288B8Type {
public:
    char pad_00[0x14];
    short id_14;                  // +0x14 task id
    char pad_16[0x34 - 0x16];
    int f34;                      // +0x34
    char pad_38[0x40 - 0x38];
    int f40;                      // +0x40
};

class C_vt6288B8 {
public:
    T6288B8_PAD4(v0) T6288B8_PAD4(v1) T6288B8_PAD4(v2) T6288B8_PAD4(v3)
    T6288B8_PAD4(v4)
    virtual void V_50();
    virtual void M_54(int v);                    // +0x54
    virtual void M_58(T6288B8Unit* target);      // +0x58
    virtual void Vat_5C(int v);                  // +0x5C set state

    int pad_04;
    T6288B8Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T6288B8Unit* target_10;       // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20 goal
    char pad_2c[4];
    T6288B8Type* type_30;         // +0x30
    char pad_34[0x44 - 0x34];
    float f44;                    // +0x44
    char pad_48[4];
    short w4c;                    // +0x4C
    char pad_4e[2];
    float f50;                    // +0x50
    float f54;                    // +0x54

    void Hook_409AD0(T6288B8Unit* t);
    void Done_543480(unsigned char ok);
    int M_544960();
    void SetTarget_544AB0(T6288B8Unit* t);
    void Collect_544AE0(class T544AE0Unit* u, T544AE0Unit* origin);
};
