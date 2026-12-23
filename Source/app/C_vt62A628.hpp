// C_vt62A628 — vtable class 0x62A628 (skeleton: Source/skeleton/sim/
// C_vt62A628_62A628.h holds all slots and lifted methods).
// The TU also carries unit-AI (UnitAIModule) bodies 0x416D20/0x416D50/0x4174A0.
#pragma once

#include "Function.hpp"

struct M416D50 { char pad_00[PAD(0x16, 34)]; short field_16; };
class RGE_Game_World;
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
#include "engine-late/C_vt62D238.hpp"   // folded: W416D50
#include "sim/C_vt627094.hpp"   // folded: U416D50
#include "globals.hpp"   // g_6642ec

class C_vt62A628 {
public:
    // Unit-AI vtable (0x61D890 family); only the slots the bodies here use are named.
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e();
    virtual int V_3C(int id, int a, int b, int c, int d, int* e);   // +0x3C
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14();
    virtual void V_54(int f);                                      // +0x54
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d();
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d();
    virtual void v2e(); virtual void v2f(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual int M_588830(int a1);                                  // +0xD8 (0x588830)
    virtual int M_588890();                                        // +0xDC (0x588890)

    RGE_Static_Object* field_04;            // +0x04
    char pad_08[PAD(0x34 - 8, 52)];
    int field_34;                 // +0x34
    int field_38;                 // +0x38
    float field_3C;               // +0x3C
    float field_40;               // +0x40
    float field_44;               // +0x44
    char pad_48[0x58 - 0x48];
    int field_58;                 // +0x58
    int field_5C;                 // +0x5C
    char pad_60[PAD(0x134 - 0x60, 228)];
    int field_134;                // +0x134
    char pad_138[PAD(0x160 - 0x138, 40)];
    int* cols_160;                  // +0x160 (UnitAIModule base)
    char pad_164[0x16c - 0x164];
    float hx_16c, hy_170;           // +0x16C home point (UnitAIModule base; x87)
    float timer_174;                // +0x174
    char pad_178[0x180 - 0x178];
    void* path_180;                 // +0x180 (UnitAIModule TPtList_4A6E60*)
    char pad_184[0x19c - 0x184];
    void* events_19C;               // +0x19C (UnitAIModule S413Ent*); sizeof 0x1A0: new(0x1A0) before the ctor in the 0x535EE0 unit-AI factory

};
