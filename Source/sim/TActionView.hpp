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
#include "app/C_vt61CE24.hpp"   // folded: TActUnit

class TActList {                 // action +0x34: the unit's action list (0x61CAB4 object,
public:                           // app/T4058C0Target.hpp is its unit-side view)
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                        // +0x10
    void Clear_4058C0();
    void Prepend_405F00(void* a);
};

class S589AF0;           // sim/S589AF0.hpp (RGE task)
// engine: RGE_Action (base vtable 0x61D2C0)
#include "app/C_vt61D2C0.hpp"   // folded: TActView
