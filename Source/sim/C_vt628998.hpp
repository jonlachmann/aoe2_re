// TRIBE_Action_Housing — vtable class 0x628998 (skeleton: Source/skeleton/sim/
// C_vt628998_628998.h holds all slots and lifted methods).
// Unit action (code 0x7B) on the action base (sim/TActionView.hpp). The unit
// pointer at +8 is read through raw per-body chains.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/TActionView.hpp"

struct C544FD0 {
    int field_0;
    float field_4;
};

#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer

#include "sim/C_vt627094.hpp"   // folded: A544FD0

class RGE_Action_Object;   // the worked unit view (sim/C_vt628998.cpp)
// vtable 0x628998 (was C_vt628998)
class TRIBE_Action_Housing : public RGE_Action {
public:
    // +0x08 unit_08: the unit (chains through +0x0C player -> +0xA8 attributes)
    // +0x2C timer_2c: job time left (from attribute +0xF8)
    int field_40;                 // +0x40

    TRIBE_Action_Housing* D_544D60(int flags);   // 0x544D60 scalar deleting dtor
    TRIBE_Action_Housing* Init_544D80(PTRINT a1, int a2);
    void Activate_544E20(char a);                       // slot +0x1C
    void SetState_544E70(unsigned char v);              // slot +0x5C
    char Update_544EA0();                        // slot +0x28
    int Stop_544FD0();
    void Progress_545000(short* pct);   // 0x545000
};
