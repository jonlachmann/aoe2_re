// TRIBE_Action_Make_Obj — 24-slot unit action (vtable 0x628B7C, dtor 0x546830): makes
// one object of type +0x40 (train/research). +0x44 accumulates progress
// against the type's build time, +0x2C counts down in state 10.
#pragma once

#include "Function.hpp"

#define T628B7C_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

class T628B7CType { public: char pad_00[PAD(0x17e, 494)]; short time_17e; short w180; };
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#include "engine-late/C_vt62D238.hpp"   // folded: T628B7CWorld
// Kept as its own view of the player RGE_Player (not folded): the original calls slot +0x78
// (AddAttr_4AC310, `ret 0xC` in both implementations) with two arguments here, so the
// canonical three-argument slot would change the call (docs/player_vtable.md).
class T628B7CPlayer {
public:
    T628B7C_PAD4(a) T628B7C_PAD4(b) T628B7C_PAD4(c) T628B7C_PAD4(d)
    T628B7C_PAD4(e) T628B7C_PAD4(f) T628B7C_PAD4(g)
    virtual void h0(); virtual void h1();
    virtual void AddAttr_78(short i, float v, char a3);   // +0x78
    T628B7C_PAD4(i0) T628B7C_PAD4(i1) T628B7C_PAD4(i2) T628B7C_PAD4(i3)
    T628B7C_PAD4(j0) T628B7C_PAD4(j1) T628B7C_PAD4(j2) T628B7C_PAD4(j3)
    T628B7C_PAD4(k0) T628B7C_PAD4(k1) T628B7C_PAD4(k2) T628B7C_PAD4(k3)
    T628B7C_PAD4(l0) T628B7C_PAD4(l1) T628B7C_PAD4(l2)
    virtual void Refund_16C(int a1, int id, int unit, int a4);   // +0x16C
    char pad_04[0x74 - 4];
    T628B7CType** types_74;       // +0x74
    char pad_78[PAD(0x8c - 0x78, 40)];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                    // +0x9C player id
    int IsHuman_48F970();
    void Count_4AEA70(int id, int delta);
    char CanMake_59F980(short id, float n, int a3);
    float Attr_5A5AD0(int id);
    void Release_59FA00(short id);
};
#include "app/C_vt61CE24.hpp"   // folded: U403FC0, T628B7CUnit, T54B2B0Obj, T53FE60Obj

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628B7C_Base
// vtable 0x628B7C (was C_vt628B7C)
class TRIBE_Action_Make_Obj : public RGE_Action {
public:

    short type_40;                // +0x40
    char pad_42[2];
    float progress_44;            // +0x44
    int f48;                      // +0x48

    void Save_5469F0(int file);                  // slot +0x14
    void Done_546A30(unsigned char ok);
    void SetState_546B40(unsigned char s);
    char Update_546BA0();
    char Finish_546CC0();
    int Cancel_547080();
    char Make_546FF0(PTRINT* out);
    void Progress_547130(short* type, short* pct, int a3, int a4);
    TRIBE_Action_Make_Obj* D_546830(int flags);   // 0x546830 scalar deleting dtor
};
