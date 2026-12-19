// C_vt61C62C — vtable class 0x61C62C (skeleton: Source/skeleton/app/
// C_vt61C62C_61C62C.h holds all slots and lifted methods).
// This TU carries the byte-verified methods.
#pragma once

#include "Function.hpp"

// Views used by Update_402AF0 (slot +0x28).
class T402AF0Map { public: char pad_00[8]; int w_08; int h_0c; };
class T402AF0Ref;
class T402AF0World {
public:
    char pad_00[0x34];
    T402AF0Map* map_34;           // +0x34
    char pad_38[0x70];
    float dt_a8;                  // +0xA8
    T402AF0Ref* Find_5EA420(int id);
};
class T402AF0Player { public: char pad_00[0x8c]; T402AF0World* world_8c; };
class T402AF0Unit {
public:
    int vtable_00;
    int id_04;                    // +0x04
    char pad_08[4];
    T402AF0Player* owner_0c;      // +0x0c
    int field_10;                 // +0x10
    char pad_14[0x24];
    int f38_38;                   // +0x38
    int f3c_3c;                   // +0x3c
    float z_40;                   // +0x40
};
class T402AF0Move {               // 0x44-byte action, ctor 0x4073F0 (vtable 0x61CD2C)
public:
    T402AF0Move(T402AF0Unit* u, float x, float y, float z, float range, int a6);
    char pad_00[0x44];
};
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T402AF0List {               // C_vt61CAB4 view
public:
    virtual void L_000(); virtual void L_004(); virtual void L_008(); virtual void L_00C(); virtual unsigned char State_10();
    void Prepend_405F00(T402AF0Move* a);
    void Clear_4058C0();
};

// Vtable view of the unit object (0x38/0x3C/0x40 slots used by 402A00/402A40).
class T402AUnitVt {
public:
    virtual void U_00(); virtual void U_04(); virtual void U_08(); virtual void U_0C();
    virtual void U_10(); virtual void U_14(); virtual void U_18(); virtual void U_1C();
    virtual void U_20(); virtual void U_24(); virtual void U_28(); virtual void U_2C();
    virtual void U_30(); virtual void U_34();
    virtual float U_38(int a1, int a2, float a3);   // +0x38
    virtual void U_3C();
    virtual void U_40(int a1);                      // +0x40
};

// Vtable view for 409AD0's target notifications (+0xCC/+0xD0 slots).
#define VT51(p) virtual void p##00(); virtual void p##01(); virtual void p##02(); virtual void p##03(); \
    virtual void p##04(); virtual void p##05(); virtual void p##06(); virtual void p##07(); virtual void p##08(); \
    virtual void p##09(); virtual void p##10(); virtual void p##11(); virtual void p##12(); virtual void p##13(); \
    virtual void p##14(); virtual void p##15(); virtual void p##16(); virtual void p##17(); virtual void p##18(); \
    virtual void p##19(); virtual void p##20(); virtual void p##21(); virtual void p##22(); virtual void p##23(); \
    virtual void p##24(); virtual void p##25(); virtual void p##26(); virtual void p##27(); virtual void p##28(); \
    virtual void p##29(); virtual void p##30(); virtual void p##31(); virtual void p##32(); virtual void p##33(); \
    virtual void p##34(); virtual void p##35(); virtual void p##36(); virtual void p##37(); virtual void p##38(); \
    virtual void p##39(); virtual void p##40(); virtual void p##41(); virtual void p##42(); virtual void p##43(); \
    virtual void p##44(); virtual void p##45(); virtual void p##46(); virtual void p##47(); virtual void p##48(); \
    virtual void p##49(); virtual void p##50();
class T409AD0Target {
public:
    VT51(T)
    virtual void Tcc(T402AF0Unit* u, short code, int zero);   // +0xCC
    virtual void Td0(T402AF0Unit* u);                       // +0xD0
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt61C62C_Base
class C_vt61C62C : public C_vt61D2C0 {
public:
    void M_402A00(char a1);   // slot body (the slot is the base's)
    void M_409AD0(T402AF0Unit* t);   // slot body (the slot is the base's)
    void M_402A40(unsigned char state);   // slot body (the slot is the base's)
    char Update_402AF0();         // slot +0x28
    int M_409A10();
    void M_409CB0(int a, int b, int c);

    C_vt61C62C* D_403DC0(int flags);   // 0x403DC0 scalar deleting dtor
    C_vt61C62C* Init_402990(int a1, int a2);
    C_vt61C62C* Init_4029C0(int a1, int a2, int a3, int a4, int a5);   // 0x4029C0 ctor body (type 0xA)
};
