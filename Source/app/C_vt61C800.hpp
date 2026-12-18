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
class T61C800Unit {
public:
    T61C800_PAD16(a)              // +0x00..+0x3C
    virtual void M_40(int v);     // +0x40
    T61C800_PAD16(b) T61C800_PAD16(c) T61C800_PAD16(d) T61C800_PAD16(e)
    T61C800_PAD4(f) T61C800_PAD4(g)  // +0x44..+0x16C
    virtual void h0(); virtual void h1(); virtual void h2();
    virtual void M_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    T61C800Master* master_08;     // +0x08
    T61C800Sub* Get_52BDA0();
};
class T61C800Sub {
public:
    int Get_5BF820();
};
class T61C800Target { public: char pad_00[0x34]; int f34; };
class T61C800Move {               // 0x44-byte move action, ctor 0x4073F0
public:
    T61C800Move(T61C800Unit* u, float x, float y, float z, int a5, int a6);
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

class C_vt61C800 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual char Update_28();                                       // slot +0x28 (0x403BD0)
    virtual void slot_11();
    virtual void slot_12();
    virtual int M_403C90(float unused, float a1, float a2, float a3);  // slot +0x34
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void M_54(int v);                                        // +0x54
    virtual void M_58(int v);                                        // +0x58
    virtual void Vat_5C(int v);                                      // +0x5C set state (0x403A40)

    short type_04;                // +0x04 action type (4)
    char pad_06[2];
    T61C800Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x20 - 0x0d];
    float targetX_20;               // +0x20
    float targetY_24;               // +0x24
    float targetZ_28;               // +0x28
    char pad_2c[4];
    T61C800Target* target_30;     // +0x30
    T61C800List* subActions_34;         // +0x34
    void* field_38;               // +0x38 base-action field (deref in 0x4098D0)
    char pad_3c[0x40 - 0x3c];     // +0x3C: sizeof 0x40 (new(0x40) before the ctor in the 0x4058E0 / 0x405B70 / 0x545850 action factories)

    C_vt61C800* Init_4039B0(int a1, int a2);   // 0x4039B0 load-ctor body (type 4)
    C_vt61C800* Init_4039E0(int a1, int a2, float a3, float a4, float a5);   // 0x4039E0 ctor body
    void M_403A20(int unused);
    void SetState_403A40(unsigned char s);
    char Update_403BD0();
};
