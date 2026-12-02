// C_vt61C62C — vtable class 0x61C62C (skeleton: Source/skeleton/app/
// C_vt61C62C_61C62C.h holds all slots and lifted methods).
// This TU carries the byte-verified methods.
#pragma once

#include "Function.hpp"

// Views used by Update_402AF0 (slot +0x28).
class T402AF0Map { public: char pad_00[8]; int w_08; int h_0c; };
class T402AF0World { public: char pad_00[0x34]; T402AF0Map* map_34; char pad_38[0x70]; float dt_a8; };
class T402AF0Player { public: char pad_00[0x8c]; T402AF0World* world_8c; };
class T402AF0Unit {
public:
    int vtable_00;
    int id_04;                    // +0x04
    char pad_08[4];
    T402AF0Player* owner_0c;      // +0x0c
    int field_10;                 // +0x10
    char pad_14[0x2c];
    float z_40;                   // +0x40
};
class T402AF0Move {               // 0x44-byte action, ctor 0x4073F0 (vtable 0x61CD2C)
public:
    T402AF0Move(T402AF0Unit* u, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
class T402AF0Target { public: char pad_00[0x24]; int field_24; };
class T402AF0List {               // C_vt61CAB4 view
public:
    virtual void L_000(); virtual void L_004(); virtual void L_008(); virtual void L_00C(); virtual unsigned char State_10();
    void M_405F00(T402AF0Move* a);
};

class C_vt61C62C {
public:
    virtual void V_000(); virtual void V_004(); virtual void V_008(); virtual void V_00C(); virtual void V_010(); virtual void V_014();
    virtual void V_018(); virtual void V_01C(); virtual void V_020(); virtual void V_024(); virtual void V_028(); virtual void V_02C();
    virtual void V_030(); virtual void V_034(); virtual void V_038(); virtual void V_03C(); virtual void V_040(); virtual void V_044();
    virtual void V_048(); virtual void V_04C(); virtual void V_050(); virtual void V_054(); virtual void V_058(); virtual void SetState_5C(int s);
    char Update_402AF0();         // slot +0x28
    int M_409A10();
    void M_409CB0(int a, int b, int c);

    char pad_04[4];
    T402AF0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0c
    char pad_0d[0x13];
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2c
    T402AF0Target* target_30;     // +0x30
    T402AF0List* list_34;         // +0x34
};
