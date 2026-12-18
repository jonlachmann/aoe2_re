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
    char pad_12[0x34 - 0x12];
    float size_34;                // +0x34 half-width (0x543560)
    float size_38;                // +0x38 half-depth
    char pad_3c[0x108 - 0x3c];
    short work_id_108;            // +0x108
    short work_id_10a;            // +0x10A
    char pad_10c[0x134 - 0x10c];
    float f134;                   // +0x134 range (passed as bits to 0x543560)
    char pad_138[0x144 - 0x138];
    short w144;                   // +0x144
    char pad_146[0x14a - 0x146];
    short w14a;                   // +0x14A
    char pad_14c[0x158 - 0x14c];
    int f158;                     // +0x158
};
class C_vt61CE24;
class T6288B8Arr { public: C_vt61CE24* Find_49A6F0(int type1, int type2, float x, float y, int a5, int a6, C_vt61CE24* ref); };
struct T6288B8Gfx { char pad_00[0x35b4]; int f35b4; char pad_35b8[4]; int f35bc; };
class T6288B8World {
public:
    char pad_00[0x44];
    T6288B8Gfx* gfx_44;           // +0x44
    void* Find_5EA420(int id);
};
class T6288B8Player {             // unit +0x0C
public:
    char pad_00[0x78];
    T6288B8Arr* arr_78;           // +0x78
    char pad_7c[0x8c - 0x7c];
    T6288B8World* world_8c;       // +0x8C
    int M_48F970();
};
class T6288B8Snd { public: void Play_51FF10(int a, int b, int c, int d, int e); };
class T6288B8List { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
#define T6288B8_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#include "app/C_vt61CE24.hpp"   // folded: T6288B8Unit
class T6288B8Type {
public:
    char pad_00[0x14];
    short id_14;                  // +0x14 task id
    char pad_16[0x24 - 0x16];
    float range_24;               // +0x24
    char pad_28[0x34 - 0x28];
    int f34;                      // +0x34
    int f38;                      // +0x38
    int gfx_3c;                   // +0x3C
    int f40;                      // +0x40
    T6288B8Snd* snd_44;           // +0x44
};
// Sub-actions 0x543560 queues on +0x34 (0x407460 move to an object,
// 0x4073F0 move to a point: 0x44 bytes; 0x401170: 0x68 bytes).
class T6288B8MoveObj {
public:
    T6288B8MoveObj(C_vt61CE24* unit, C_vt61CE24* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8MovePt {
public:
    T6288B8MovePt(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8Attack {
public:
    T6288B8Attack(C_vt61CE24* unit, C_vt61CE24* target, int a3, int a4, int a5, float a6, float a7, short a8, short a9);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x68 - 0x3e];
};

class C_vt6288B8 {
public:
    T6288B8_PAD4(v0) T6288B8_PAD4(v1) T6288B8_PAD4(v2) T6288B8_PAD4(v3)
    T6288B8_PAD4(v4)
    virtual void GetTarget2_50();
    virtual void SetTarget_54(C_vt61CE24* t);           // +0x54 set target
    virtual void SetTarget2_58(C_vt61CE24* target);      // +0x58
    virtual void SetState_5C(int v);                  // +0x5C set state

    short code_04;                // +0x04
    short pad_06;
    C_vt61CE24* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    C_vt61CE24* target_10;       // +0x10
    C_vt61CE24* target2_14;      // +0x14 (slot +0x58)
    int target_id_18;  // +0x18
    int target2_id_1c;  // +0x1C
    float x_20, y_24, z_28;       // +0x20 goal
    float timer_2c;               // +0x2C
    T6288B8Type* type_30;         // +0x30
    T6288B8List* actions_34;      // +0x34
    void *f_38;  // +0x38
    char pad_3C[0x4];
    int f40;                      // +0x40 target class (10: none)
    int f44;                      // +0x44 group gathered (0x544AE0)
    int f48;                      // +0x48 drop-site id
    short w4c;                    // +0x4C
    char pad_4e[2];
    float f50;                    // +0x50
    float f54;                    // +0x54

    C_vt6288B8* Init_5433C0(int a1, T6288B8Type* a2, float x, float y, float z);
    void Save_543420(int file);                  // slot +0x14
    int Stop_544990();                              // slot +0x2C
    int Work_5449D0(class U5449D0Obj* o, float x, float y, float z);   // slot +0x30
    void Hook_409AD0(C_vt61CE24* t);
    void Done_543480(unsigned char ok);
    int M_544960();
    void SetTarget_544AB0(C_vt61CE24* t);
    void Collect_544AE0(class T544AE0Unit* u, T544AE0Unit* origin);
    int Value_547F20();           // 0x547F20 (C_vt628D40 helper)
    void SetState_543560(unsigned char s);
};
