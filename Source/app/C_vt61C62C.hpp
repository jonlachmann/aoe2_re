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
    T402AF0Move(T402AF0Unit* u, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
class T402AF0Target {
public:
    char pad_00[0x24];
    int field_24;                 // +0x24
    char pad_28[0xc];
    int f34_34;                   // +0x34
    int f38_38;                   // +0x38
};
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

class C_vt61C62C {
public:
    virtual void V_000(); virtual void V_004(); virtual void V_008(); virtual void V_00C(); virtual void V_010(); virtual void V_014();
    virtual void V_018(); virtual void M_402A00(char a1); virtual void V_020(); virtual void V_024(); virtual void V_028(); virtual void V_02C();
    virtual void V_030(); virtual void V_034(); virtual void V_038(); virtual void V_03C(); virtual void V_040(); virtual void V_044();
    virtual void V_048(); virtual void V_04C(); virtual void V_050(); virtual void M_409AD0(T402AF0Unit* t); virtual void V_058(); virtual void M_402A40(unsigned char state);
    char Update_402AF0();         // slot +0x28
    int M_409A10();
    void M_409CB0(int a, int b, int c);

    short code_04;                // +0x04
    short pad_06;
    T402AF0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0c
    char pad_0d[3];
    T402AF0Unit* old_target_10;   // +0x10
    char pad_14[4];
    int old_target_id_18;         // +0x18
    char pad_1c[4];
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2c
    T402AF0Target* target_30;     // +0x30
    T402AF0List* list_34;         // +0x34
    void* field_38;               // +0x38 base-action field (deref in 0x4098D0)
    char pad_3c[0x40 - 0x3c];     // +0x3C: sizeof 0x40 (new(0x40) before the ctor in the 0x4058E0 / 0x405B70 / 0x545850 action factories)
    C_vt61C62C* D_403DC0(int flags);   // 0x403DC0 scalar deleting dtor
    C_vt61C62C* Init_402990(int a1, int a2);
    C_vt61C62C* Init_4029C0(int a1, int a2, int a3, int a4, int a5);   // 0x4029C0 ctor body (type 0xA)
};
