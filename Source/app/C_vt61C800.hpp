// C_vt61C800 — vtable class 0x61C800 (skeleton: Source/skeleton/app/
// C_vt61C800_61C800.h). This TU carries the 29-byte guard 0x403A20. It compares
// the raw int at +0x20 with the bit pattern of -1.0f and dispatches slot +0x5C.
#pragma once

#include "Function.hpp"

#define T61C800_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define T61C800_PAD16(p) T61C800_PAD4(p##0) T61C800_PAD4(p##1) T61C800_PAD4(p##2) T61C800_PAD4(p##3)

class T61C800Master {             // unit +0x08
public:
    char pad_00[0x18];
    int f18;                      // +0x18
    char pad_1c[0xc8 - 0x1c];
    int fc8;                      // +0xC8
};
class T61C800Sub;
#include "sim/C_vt627094.hpp"   // folded: T61C800Unit
class T61C800Sub {
public:
    int Get_5BF820();
};
class T61C800Target { public: char pad_00[0x34]; int f34; };
class T61C800Move {               // 0x44-byte move action, ctor 0x4073F0
public:
    T61C800Move(C_vt627094* u, float x, float y, float z, int a5, int a6);
    void SetByte_409E10(int v);
    char pad_00[0x44];
};
class T61C800List {               // C_vt61CAB4 view (action list at +0x34)
public:
    virtual void L_000(); virtual void L_004(); virtual void L_008(); virtual void L_00C();
    virtual unsigned char State_10();
    void Clear_4058C0();
    void Prepend_405F00(T61C800Move* a);
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt61C800_Base
class C_vt61C800 : public C_vt61D2C0 {
public:
    int M_403C90(float unused, float a1, float a2, float a3);  // slot +0x34   // slot body (the slot is the base's)


    C_vt61C800* Init_4039B0(int a1, int a2);   // 0x4039B0 load-ctor body (type 4)
    C_vt61C800* Init_4039E0(int a1, int a2, float a3, float a4, float a5);   // 0x4039E0 ctor body
    void M_403A20(int unused);
    void SetState_403A40(unsigned char s);
    char Update_403BD0();
};
