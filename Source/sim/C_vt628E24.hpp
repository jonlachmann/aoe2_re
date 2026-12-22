// TRIBE_Action_Pack — unit action, vtable 0x628E24 (dtor 0x548200), code 0x7C.
// +0x2C = progress against the unit type's +0x17E time, +0x40 = target.
#pragma once

#include "Function.hpp"

#include "sim/C_vt62B0A8.hpp"   // folded: M531BF0, M5482B0, M548440, T628E24Master, T54C3D0Master
#include "engine-late/C_vt62D238.hpp"   // folded: T628E24World
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T628E24Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void Morph_5C(void* type);   // +0x5C
    int id_04;                    // +0x04
    TRIBE_Master_Building_Object* master_08;     // +0x08
    RGE_Player* owner_0c;      // +0x0C
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628E24_Base
// vtable 0x628E24 (was C_vt628E24)
class TRIBE_Action_Pack : public RGE_Action {
public:
    int f40;                      // +0x40 target
    unsigned char b44;            // +0x44
    void Save_548400(int file);                  // slot +0x14
    void SetCode_548440(unsigned char c);        // slot +0x5C
    void Percent_548550(short* pct);
    char Update_548490();
    TRIBE_Action_Pack* D_548200(int flags);   // 0x548200 scalar deleting dtor
};
