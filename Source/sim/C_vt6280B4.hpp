// C_vt6280B4 — vtable class 0x6280B4 (skeleton: Source/skeleton/app/
// C_vt6280B4_6280B4.h holds all 24 slots). A unit-task/action object: +0x0C
// state byte, +0x34 the owning action list (0x4058C0 clear, 0x405F00 push).
#pragma once

#include "Function.hpp"

struct T6280B4Proto {             // object +0x08 -> +0x08
    char pad_00[0x10];
    short id_10;                  // +0x10
};
struct T6280B4Player {            // object +0x08 -> +0x0C
    char pad_00[0x9c];
    int field_9c;                 // +0x9C
};
struct T6280B4Unit {              // +0x08
    char pad_00[8];
    T6280B4Proto* proto_08;       // +0x08
    T6280B4Player* player_0c;     // +0x0C
};
struct T6280B4TargetProto {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
};
struct T6280B4Target {            // +0x10
    char pad_00[8];
    T6280B4TargetProto* proto_08; // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
struct T6280B4Owner {             // +0x30
    char pad_00[0x34];
    int field_34;                 // +0x34
};
class T6280B4ActionList {         // +0x34
public:
    void Clear_4058C0();
    void M_405F00(void* a1);
};
// 0x44-byte actions built by 0x53CD90 (ctors 0x407460 / 0x4073F0).
class T53CD90Action5 {
public:
    char pad_00[0x44];
    T53CD90Action5(T6280B4Unit* unit, T6280B4Target* target, float range, int a4);
};
class T53CD90Action4 {
public:
    char pad_00[0x44];
    T53CD90Action4(T6280B4Unit* unit, float x, float y, float z, int a5, int a6);
};

class C_vt6280B4 {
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
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21(int a1);                 // +0x54: 0x409AD0
    virtual void slot_22();
    virtual void SetState_53CD90(unsigned char s); // +0x5C

    // +0x00 vtable
    char pad_04[4];
    T6280B4Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T6280B4Target* target_10;     // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    float speed_2c;               // +0x2C
    T6280B4Owner* owner_30;       // +0x30
    T6280B4ActionList* actions_34; // +0x34
};
