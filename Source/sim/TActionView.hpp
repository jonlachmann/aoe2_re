// TActionView — generic view of the unit-action objects (vtables 0x6280B4..
// 0x6295D8, base action 0x409600/0x409630): the common vtable slots and the
// base fields. Used by small slot overrides whose class TU has no typed
// header yet. Guest layout only (no real vptr natively: views are cast to).
#pragma once

struct TActRes {                  // player +0xA8 attribute floats
    float f[0x2b4 / 4];
};
struct TActMaster {               // unit +0x08 (unit type)
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
};
class TActPlayer {                // unit +0x0C
public:
    char pad_00[0x8c];
    void* world_8c;               // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0xa8 - 0xa0];
    TActRes* res_a8;              // +0xA8
    int M_48F970();
};
class TActUnit {                  // action +0x08 / +0x10
public:
    char pad_00[4];
    int id_04;                    // +0x04
    TActMaster* master_08;        // +0x08
    TActPlayer* player_0c;        // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char sel_36;         // +0x36
    unsigned char sel_37;         // +0x37
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
};

class TActList {                 // action +0x34: the unit's action list (0x61CAB4 object,
public:                           // app/T4058C0Target.hpp is its unit-side view)
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                        // +0x10
    void Clear_4058C0();
    void M_405F00(void* a);
};

class TActView {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual void Slot_1C(int a);                              // +0x1C
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(TActUnit* t);                   // +0x54
    virtual void SetTarget2_58(TActUnit* t);                  // +0x58
    virtual void SetCode_5C(int code);                        // +0x5C
    short code_04;                // +0x04
    short pad_06;
    TActUnit* unit_08;            // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    TActUnit* target_10;          // +0x10
    TActUnit* target2_14;         // +0x14 (slot +0x58)
    int target_id_18;             // +0x18 (-1: none)
    int target2_id_1c;            // +0x1C (-1: none)
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    float timer_2c;               // +0x2C
    int type_30;                  // +0x30 (task / unit type, per action)
    TActList* actions_34;         // +0x34
    int f38;                      // +0x38
    unsigned char b3c;            // +0x3C
    unsigned char b3d;            // +0x3D
    char pad_3e[2];
};
