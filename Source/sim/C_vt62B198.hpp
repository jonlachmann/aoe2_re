// C_vt62B198 — vtable class 0x62B198 (skeleton: Source/skeleton/sim/
// C_vt62B198_62B198.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x475980 (method 0x598350). The target is a placeholder until
// its class TU carries the body.
#pragma once

#include "Function.hpp"
#include "ui/T475980.hpp"
#include "guest_ptr.hpp"

struct SPair98 { short type; short val; };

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
    char pad6c[0x120 - 0x6c];
    unsigned char f120;     // +0x120
    char pad121;
    short f122;             // +0x122 count of the (type, value) list
    GPTR(SPair98) f124;     // +0x124 (type, value) list
    char pad128[0x15c - 0x128];
    short f15c;             // +0x15c
    char pad15e[0x16c - 0x15e];
    struct Ent6 { short type; short val; char on; char pad; };
    Ent6 ent_16c[3];        // +0x16c three 6-byte combat entries
    short f17e;             // +0x17e
    short f180;             // +0x180
    char f182;              // +0x182
    char pad183;
    short f184;             // +0x184
    char pad186[2];
    int f188;               // +0x188
    int f18c;               // +0x18c
    char f190;              // +0x190
    char pad191[3];
    float f194;             // +0x194
    char f198;              // +0x198
    char pad199[3];
    int f19c;               // +0x19c
    int f1a0;               // +0x1a0
    int f1a4;               // +0x1a4
    int f1a8;               // +0x1a8
    int f1ac;               // +0x1ac
    char f1b0;              // +0x1b0
    char f1b1;              // +0x1b1
    char pad1b2[2];
    GPTR(char) f1b4;        // +0x1b4 (record with its id short at +0x72)

    int Read_597FC0(void* f, int a2, int a3, int a4);
    int Load_5981A0(int fd, void** tbl, int a3, int a4);
    void Init_598350();
    void Copy_5983B0(C_vt62B198* src);
    void Vt_5984D0(float v, int id);
    void Save_5988C0(int fd);
    C_vt62B198* Clone_598AA0();
    void* Vt_598A20(int a1, int a2, int a3, int a4);
    void Vt_5985E0(float v, int id);
    void Vt_598700(float v, int id);
    void Vt_598850(int a1);
    char Check_598B10(SPlayer98* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, SObj98* skip, char mode);
    C_vt62B198* D_597A20(int flags);   // 0x597A20 scalar deleting dtor
};
