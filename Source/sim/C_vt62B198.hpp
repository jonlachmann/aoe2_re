// C_vt62B198 — vtable class 0x62B198 (skeleton: Source/skeleton/sim/
// C_vt62B198_62B198.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x475980 (method 0x598350). The target is a placeholder until
// its class TU carries the body.
#pragma once

#include "Function.hpp"

class T475980 {
public:
    void Init_475980();
};

// Shared shapes for the creatable-object-type placement checks
// (0x598B10 here, 0x597230 in C_vt62B0A8).
class SPlayer98;
struct SObjType98 {
    char pad0[4];
    unsigned char kind_4;   // +0x04 object kind (0x46 creatable, 0x50 building)
    char pad5[0x10 - 5];
    short id_10;            // +0x10
    char pad12[0x16 - 0x12];
    short class_16;         // +0x16
    char pad18[0x34 - 0x18];
    float rx_34;            // +0x34
    float ry_38;            // +0x38
    float rz_3c;            // +0x3c
    char pad40[0x53 - 0x40];
    char f53;               // +0x53
    char pad54[0xc4 - 0x54];
    float fc4;              // +0xc4
};
struct SObj98 {
    char pad0[4];
    int id_4;               // +0x04
    SObjType98* type_8;     // +0x08
    SPlayer98* owner_c;     // +0x0c
    char pad10[0x30 - 0x10];
    float f30;              // +0x30
    char pad34[4];
    float x_38;             // +0x38
    float y_3c;             // +0x3c
    char pad40[0x48 - 0x40];
    unsigned char state_48; // +0x48
    char pad49[0xa4 - 0x49];
    float fa4;              // +0xa4
    char pada8[0x21d - 0xa8];
    char f21d;              // +0x21d
};
struct STile98 {            // 28 bytes
    char pad0[0xd];
    unsigned char count_d;  // +0x0d
    char pade[0x14 - 0xe];
    SObj98** objs_14;       // +0x14
    char pad18[4];
};
struct SMap98 {
    char pad0[8];
    int w_8;                // +0x08
    int h_c;                // +0x0c
    char pad10[0x8e8c - 0x10];
    STile98** rows_8e8c;    // +0x8e8c
};
struct SWorld98 { char pad0[0x34]; SMap98* map_34; };
class SPlayer98 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual int V1C(int id);
    char pad4[0x8c - 4];
    SWorld98* world_8c;     // +0x8c
    char pad90[0x9c - 0x90];
    int id_9c;              // +0x9c
};
class SObjB98 {
public:
    char pad0[8];
    SObjType98* type_8;     // +0x08
    int M_537330(void* player, int idx, int z);
};
class SObjList98 { public: SObjB98* Find_5EA420(int id); };
class SApp98 {
public:
    char pad0[0x1d8];
    int f1d8;               // +0x1d8
    char pad1dc[0x41c - 0x1dc];
    SObjList98* objs_41c;   // +0x41c
    char pad420[4];
    short f424;             // +0x424
    void* Player_41F840();
};

class T47A080 {
public:
    char Check_47A080(SPlayer98* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, SObj98* skip, char mode);
};

class C_vt62B198 {
public:
    void* vtbl;             // +0x00
    char type_4;            // +0x04
    char pad5[0x10 - 5];
    short id_10;            // +0x10
    char pad12[0x16 - 0x12];
    short class_16;         // +0x16
    char pad18[0x34 - 0x18];
    float rx_34;            // +0x34
    float ry_38;            // +0x38
    float rz_3c;            // +0x3c
    char pad40[0x64 - 0x40];
    float cx_64;            // +0x64
    float cy_68;            // +0x68
    char pad6c[0x1b8 - 0x6c];

    void Init_598350();
    char Check_598B10(SPlayer98* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, SObj98* skip, char mode);
};
