// RGE_Animated_Object — vtable class 0x61DA40 (skeleton: Source/skeleton/gfx/
// C_vt61DA40_61DA40.h holds all 187 slots and lifted methods).
// This TU carries the 15 byte-verified methods. 0x41A0D0/0x41A110/0x52C430
// are thiscall methods returning a 12-byte float triple by value (hidden
// return pointer); the named local + return copy gives the original temp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include <math.h>

struct S41A0D0Triple {
    float field_00;
    float field_04;
    float field_08;
    S41A0D0Triple() {}
    S41A0D0Triple(float a, float b, float c)
    {
        field_00 = a;
        field_04 = b;
        field_08 = c;
    }
};

// Engine float 3-vector as used by 0x52C470 (Cross is the out-of-line
// helper 0x5CFCF0 that builds its result in a static temp and copies it out).
class V3_52C470 {
public:
    float x, y, z;
    V3_52C470() {}
    V3_52C470(float a, float b, float c) { x = a; y = b; z = c; }
    V3_52C470 Cross(const V3_52C470& o) const;   // 0x5CFCF0
    float Magnitude() const { return (float)sqrt(x * x + y * y + z * z); }
    void Normalize() { float m = Magnitude(); x /= m; y /= m; z /= m; }
    float Dot(const V3_52C470& o) const { return x * o.x + y * o.y + z * o.z; }
};

// Sprite referenced at +0x10 of 0x52C470's object (+0x60: facing count).
struct S52C470Spr {
    char pad_00[PAD(0x60, 120)];
    short count_60;               // +0x60
};

class RGE_Master_Static_Object;
class C_vt61DA40_UpdTgt;
// vtable 0x61DA40 (was C_vt61DA40)
class RGE_Animated_Object {
public:
    void* f_0;  // +0x0 vptr (0x61DA40 family vtable: 265 vcalls through it)
    float f_4;  // +0x4
    RGE_Master_Static_Object* master_08;               // +0x08 master object (generic pointer in 0x52C610/0x41A060)
    void* owner_0c;               // +0x0C owner player
    S52C470Spr* sprite_10;         // +0x10 current graphic (facing count at +0x60)
    char pad_14[4];
    C_vt61DA40_UpdTgt* sprite_list_18;               // +0x18 sprite list (slot +0x238 result)
    char pad_1c[PAD(0x38 - 0x1c, 40)];
    float field_38;               // +0x38
    float field_3C;               // +0x3C
    float field_40;               // +0x40

    void M_41A030(int a, int b, int c, int d);
    static int __stdcall M_41A040(int a1, float a2, float a3, float a4, int* out);
    bool M_41A050(int a, float b, float c, float d);
    PTRINT Get_41A060(int a, float b, float c, float d);
    int M_41A070(int a, int b, int c, float d, int e, int f, int g, int h, int i);
    int M_41A080(int a, int b, int c, float d, int e, int f, int g, int h,
                 int i, int j, int k, int l);
    char pad_44[4];
    unsigned char state_48;       // +0x48
    char pad_49[0x4e - 0x49];
    unsigned char field_4e;       // +0x4E
    char pad_4f[PAD(0x55, 113)];
    float field_a4;               // +0xA4 (fld in 0x407C70; int-param Set_08 in 0x41A2C0)
    float Get_41A090(float a, float b, float c);
    int M_41A0B0();
    int M_41A0C0(int a, int b, int c);
    S41A0D0Triple M_41A0D0(int a2, float a3);
    S41A0D0Triple M_41A110();
    float Get_474810();
    S41A0D0Triple Copy_52C430();
    void SetFacing_52C200(int facing);
    void Face_52C470(const V3_52C470& dir, PTRINT unused);
    float Get_52C610();
    bool M_547EE0();
    void AddWorker_41A3F0(int a, int b, int c);
    void AddWorker_52B400(int a, int b, int c);   // 0x52B400, RGE_Static_Object slot +0xCC
    RGE_Animated_Object* D_45D0F0(int flags);   // 0x45D0F0 scalar deleting dtor (slot 0)
    void SetType_41A3E0(PTRINT a1);
    void Save_41A3B0(PTRINT a1);
    void Reinit_526B00(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    void SetSleep_52C190(int v);
    void Init_41A1D0(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    void Load_526FD0(int fd, PTRINT a2);
    int Load_41A280(int fd, PTRINT a2);
    int Init_526E10(PTRINT a1, PTRINT a2, int a3, int a4, int a5);   // base init (slot +0x2E8)
    int Init_41A210(PTRINT a1, PTRINT a2, int a3, int a4, int a5);   // 0x41A210 slot +0x2E8
    unsigned char Update_529640();                                // base update (slot +0x24)
    unsigned char Update_41A2C0();                              // 0x41A2C0 slot +0x24
};
