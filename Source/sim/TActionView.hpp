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
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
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
