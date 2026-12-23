// RGE_Action_Attack — vtable class 0x61C524 (skeleton: Source/skeleton/app/
// C_vt61C524_61C524.h holds all slots and lifted methods).
// This TU carries the 4 byte-verified methods. Slot +0x5C needs 23 placeholders
// before it; they occupy the implicit vptr so field_04 stays at +0x04.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61D2C0.hpp"

class RGE_Action_Object;
class RGE_Action_List;

// Owner-player view (unit +0x0C): +0x8C world object table.
#include "engine-late/C_vt62D238.hpp"   // folded: W61C524
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524

// Master object view (unit +0x08).
#include "ui/C_vt620E50.hpp"   // folded: M61C524, S412C30Master

// Object returned by the unit's 0x52BDA0 getter.
class G61C524 {
public:
    virtual void g_0();
    virtual void g_1();
    virtual void g_2();
    virtual void g_3();
    virtual void g_4();
    virtual void g_5();
    virtual void g_6();
    virtual void g_7();
    virtual void g_8();
    virtual void g_9();
    virtual void g_10();
    virtual void g_11();
    virtual void g_12();
    virtual void g_13();
    virtual void g_14();
    virtual void g_15();
    virtual void g_16();
    virtual void g_17();
    virtual void g_18();
    virtual void g_19();
    virtual void g_20();
    virtual void g_21();
    virtual void g_22();
    virtual void g_23();
    virtual void g_24();
    virtual void g_25();
    virtual void g_26();
    virtual void g_27();
    virtual void g_28();
    virtual void g_29();
    virtual void g_30();
    virtual void g_31();
    virtual void g_32();
    virtual void g_33();
    virtual void g_34();
    virtual void g_35();
    virtual void g_36();
    virtual void g_37();
    virtual void g_38();
    virtual void g_39();
    virtual void g_40();
    virtual void g_41();
    virtual void g_42();
    virtual void g_43();
    virtual void g_44();
    virtual void g_45();
    virtual void g_46();
    virtual void g_47();
    virtual void g_48();
    virtual void g_49();
    virtual int V_C8(int a1);                               // +0xC8
};

// Unit view (the action's actor at +0x08).
#include "app/C_vt61CE24.hpp"   // folded: U61C524

struct E_402890;   // TU-local view in app/C_vt61C524.cpp
class RGE_Action_Object;   // TU-local view in app/C_vt61C524.cpp (target unit)
struct O_409BD0;   // TU-local views in app/C_vt61C524.cpp (0x409BD0 owner / task)
struct E_409BD0;
// vtable 0x61C524 (was C_vt61C524)
class RGE_Action_Attack : public RGE_Action {
public:
    // Overrides of base-action slots (declared virtual in RGE_Action).
    virtual void M_401500(char a1);   // override (slot +0x1C)
    virtual char Update_401930();   // override (slot +0x28)
    virtual void SetTarget_402960(RGE_Static_Object* a1);   // override (slot +0x54)
    virtual void SetState_4015F0(unsigned char st);   // override (slot +0x5C)

    PTRINT move_graphic_40;                 // +0x40
    PTRINT attack_graphic_44;                 // +0x44
    PTRINT idle_graphic_48;                 // +0x48
    float range_4c;                // +0x4C
    float field_50;                // +0x50
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float world_x_5c;               // +0x5C
    float world_y_60;               // +0x60
    float world_z_64;               // +0x64

    int M_4015E0();
    int M_402230(int* out);
    void M_402850();
    RGE_Action_Attack* D_401150(int flags);   // 0x401150 scalar deleting dtor
    void Dtor_4013E0();
    void Remap_402890(RGE_Master_Combat_Object* m, E_402890* from, E_402890* to);
    void Save_4013F0(int fd);
    int Retarget_402110(RGE_Action_Object* t, float a2, float a3, float a4);   // 0x402110
};

// Actions the action classes queue on their +0x34 list (0x4073F0 move to a
// point, 0x407460 move to an object); both are 0x44 bytes.
class N4073F0 {
public:
    N4073F0(RGE_Action_Object* unit, float x, float y, float z, float a5, PTRINT a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[PAD(0x3d, 97)];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class N407460 {
public:
    N407460(RGE_Action_Object* unit, PTRINT target, float a3, PTRINT a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[PAD(0x3d, 97)];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
