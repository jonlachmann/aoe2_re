// TActionView — generic view of the unit-action objects (vtables 0x6280B4..
// 0x6295D8, base action 0x409600/0x409630): the common vtable slots and the
// base fields. Used by small slot overrides whose class TU has no typed
// header yet. Guest layout only (no real vptr natively: views are cast to).
#pragma once

struct TActRes {                  // player +0xA8 attribute floats
    float f[0x2b4 / 4];
};
#include "ui/C_vt621200.hpp"   // folded: TActMaster
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "app/C_vt61CE24.hpp"   // folded: TActUnit

#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue

class RGE_Task;           // sim/S589AF0.hpp (RGE task)
// engine: RGE_Action (base vtable 0x61D2C0)
#include "app/C_vt61D2C0.hpp"   // folded: TActView
