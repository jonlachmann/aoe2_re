// C_vt628FE4 — unit action, vtable 0x628FE4 (dtor 0x549330), code 0x95.
// +0x30 = target id, +0x20..+0x28 = target position.
#pragma once

#include "Function.hpp"

class T628FE4Obj;
class T628FE4Tile {
public:
    char pad_00[0x0d];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0x0e];
    T628FE4Obj** objs_14;         // +0x14
    char pad_18[4];
};
class T628FE4Map {
public:
    char pad_00[0x08];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T628FE4Tile** rows_8e8c;      // +0x8E8C
};
class T628FE4World { public: char pad_00[0x34]; T628FE4Map* map_34; };
class T628FE4Vis { public: char Get_5DDB50(int x, int y); };
class T628FE4List {
public:
    T628FE4Obj* Find_49A6F0(int a1, int id, float x, float y, int a5, int a6, int a7);
};
class T628FE4Player {
public:
    char pad_00[0x78];
    T628FE4List* objects_78;      // +0x78
    char pad_7c[0x88 - 0x7c];
    T628FE4Vis* vis_88;           // +0x88
    T628FE4World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int f9c;                      // +0x9C
    int IsHuman_48F970();
};
class T628FE4Master {
public:
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x10 - 0x05];
    short id_10;                  // +0x10
    char pad_12[0x2c - 0x12];
    float range_2c;               // +0x2C
};
#define T628FE4_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T628FE4Obj {
public:
    T628FE4_P4(a0) T628FE4_P4(a1) T628FE4_P4(a2) T628FE4_P4(a3)
    virtual void ax0(); virtual void ax1(); virtual void ax2();
    virtual void SetOwner_4C(T628FE4Player* p);      // +0x4C
    T628FE4_P4(b0) T628FE4_P4(b1) T628FE4_P4(b2) T628FE4_P4(b3) T628FE4_P4(b4)
    virtual void bx0(); virtual void bx1();
    virtual void Notify_A8(T628FE4Obj* o, float x, float y, float z); // +0xA8
    int id_04;
    T628FE4Master* master_08;     // +0x08
    T628FE4Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x4c - 0x44];
    short res_4c;                 // +0x4C
};
class C_vt628FE4 {
public:
    T628FE4_P4(v0) T628FE4_P4(v1) T628FE4_P4(v2) T628FE4_P4(v3) T628FE4_P4(v4)
    virtual void v50(); virtual void v54();
    virtual void SetTarget2_58(T628FE4Obj* o);       // +0x58
    int pad_04;
    T628FE4Obj* unit_08;          // +0x08
    char pad_0c[0x14 - 0x0c];
    T628FE4Obj* target_14;        // +0x14
    void Scan_54A7B0();           // claim nearby 0x252 objects
    void Take_54A8F0(T628FE4Obj* o);
};
