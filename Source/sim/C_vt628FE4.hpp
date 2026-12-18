// C_vt628FE4 — unit action, vtable 0x628FE4 (dtor 0x549330), code 0x95.
// +0x30 = target id, +0x20..+0x28 = target position.
#pragma once

#include "Function.hpp"

#define T628FE4_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();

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
class T628FE4Obj;
class T628FE4World {
public:
    char pad_00[0x34];
    T628FE4Map* map_34;           // +0x34
    char pad_38[0xa8 - 0x38];
    float step_a8;                // +0xA8 world time step
    T628FE4Obj* Get_5EA420(int id);
};
class T628FE4Vis { public: char Get_5DDB50(int x, int y); };
class T628FE4List {
public:
    T628FE4Obj* Find_49A6F0(int a1, int id, float x, float y, int a5, int a6, int a7);
};
class T628FE4Player {
public:
    T628FE4_P4(p0) T628FE4_P4(p1) T628FE4_P4(p2) T628FE4_P4(p3) T628FE4_P4(p4)
    virtual void p5_0(); virtual void p5_1();
    virtual void Notify_58(int id, int res, int amount);   // +0x58
    virtual void p5_3();
    T628FE4_P4(p6)
    virtual void p7_0(); virtual void p7_1();
    virtual void AddAttr_78(short res, float amount, int flag);  // +0x78
    char pad_04[0x78 - 0x04];
    T628FE4List* objects_78;      // +0x78
    char pad_7c[0x88 - 0x7c];
    T628FE4Vis* vis_88;           // +0x88
    T628FE4World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int f9c;                      // +0x9C
    char pad_a0[0xa8 - 0xa0];
    float* attrs_a8;              // +0xA8 attribute amounts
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
    char pad_30[0x84 - 0x30];
    short cap_84;                 // +0x84 carry capacity
    char pad_86[0x104 - 0x86];
    float rate_104;               // +0x104 work rate
};
class T51FF10;
class T628FE4Task {
public:
    char pad_00[0x0a];
    short id_0a;                  // +0x0A
    char pad_0c[0x16 - 0x0c];
    short res_16;                 // +0x16 attribute (-1 none)
    char pad_18[0x1c - 0x18];
    float rate_1c;                // +0x1C work rate
    char pad_20[0x24 - 0x20];
    float range_24;               // +0x24 work range
    char b28;                     // +0x28
    char pad_29[0x38 - 0x29];
    int graphic_38;               // +0x38 work graphic
    char pad_3c[0x44 - 0x3c];
    T51FF10* sound_44;            // +0x44 work sound
    T51FF10* sound_48;            // +0x48
};
class T628FE4Sub {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual unsigned char State_10();  // +0x10
    void Clear_4058C0();
    void Prepend_405F00(void* a);
};
// The 0x44-byte move actions queued on +0x34 (0x4073F0 to a point,
// 0x407460 to an object).
class T628FE4Move {
public:
    T628FE4Move(T628FE4Obj* unit, float x, float y, float z, float range, int a6);  // 0x4073F0
    T628FE4Move(T628FE4Obj* unit, T628FE4Obj* target, float range, int a4);        // 0x407460
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T628FE4Obj {
public:
    T628FE4_P4(a0) T628FE4_P4(a1) T628FE4_P4(a2) T628FE4_P4(a3)
    virtual void ax0(); virtual void ax1(); virtual void ax2();
    virtual void SetOwner_4C(T628FE4Player* p);      // +0x4C
    T628FE4_P4(b0) T628FE4_P4(b1)
    virtual void b2_0();
    virtual void V_74();                              // +0x74
    virtual void b2_2(); virtual void b2_3();
    virtual void b3_0(); virtual void b3_1();
    virtual void Set_88(int a, int b);                // +0x88
    virtual void AddAttr_8C(float amount, int a, int b); // +0x8C
    T628FE4_P4(b4)
    virtual void bx0(); virtual void bx1();
    virtual void Notify_A8(T628FE4Obj* o, float x, float y, float z); // +0xA8
    int id_04;
    T628FE4Master* master_08;     // +0x08
    T628FE4Player* owner_0c;      // +0x0C
    char pad_10[0x20 - 0x10];
    T628FE4Obj* holder_20;        // +0x20
    char pad_24[0x38 - 0x24];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    char pad_4e[0x170 - 0x4e];
    short carry_170[5];           // +0x170 (indexed by 0x536FF0)
    short Group_536FF0(int res);  // 0x536FF0 (C_vt627428)
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
class C_vt628FE4 {
public:
    T628FE4_P4(v0) T628FE4_P4(v1) T628FE4_P4(v2) T628FE4_P4(v3) T628FE4_P4(v4)
    virtual void v50();
    virtual void SetTarget_54(T628FE4Obj* o);        // +0x54
    virtual void SetTarget2_58(T628FE4Obj* o);       // +0x58
    virtual void SetState_5C(int code);               // +0x5C
    int pad_04;
    T628FE4Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T628FE4Obj* target_10;        // +0x10
    T628FE4Obj* target_14;        // +0x14
    int id_18;                    // +0x18 target id
    int id_1c;                    // +0x1C target 2 id
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    float f2c;                    // +0x2C timer
    T628FE4Task* task_30;         // +0x30
    T628FE4Sub* sub_34;           // +0x34
    void* field_38;               // +0x38 base-action field (deref in 0x4098D0)
    char pad_3c[0x40 - 0x3c];     // +0x3C: sizeof 0x40 (new(0x40) before the ctor in the 0x4058E0 / 0x405B70 / 0x545850 action factories)
    char Update_549B20();         // slot +0x28
    void Scan_54A7B0();           // claim nearby 0x252 objects
    void Take_54A8F0(T628FE4Obj* o);
    void Activate_549480(char ok);
    void SetState_5495B0(unsigned char s);   // slot +0x5C
    int MoveTo_54A470(T628FE4Obj* o, float x, float y, float z);
    int Work_54A5A0(T628FE4Obj* o, float x, float y, float z);
    void Stop_54A720(int force);
    C_vt628FE4* D_549330(int flags);   // 0x549330 scalar deleting dtor
};
