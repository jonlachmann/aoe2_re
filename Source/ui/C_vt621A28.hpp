// RGE_Moving_Object — vtable class 0x621A28 (ui; skeleton:
// Source/skeleton/ui/C_vt621A28_621A28.h). Its slot +0x24 update calls the
// RGE_Animated_Object update 0x41A2C0 directly, so it derives from that class.
// Partial layout from 0x48D490.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include <math.h>

struct C_vt621A28_Vec3 {
    float x, y, z;
    float Magnitude() const { return (float)sqrt(x * x + y * y + z * z); }
};

// Direction vector with a value ctor (0x492210 assigns temporaries).
struct C_vt621A28_Dir {
    float x, y, z;
    C_vt621A28_Dir() {}
    C_vt621A28_Dir(float a, float b, float c) : x(a), y(b), z(c) {}
};

class C_vt621A28_Clock {
public:
    float DeltaSec_5EB2F0();
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer

// Waypoint path owned at +0x108/+0x10C (dtor 0x4A6980).
class C_vt621A28_Path {
public:
    ~C_vt621A28_Path();
};

// Sprite at +0x10: facet count +0x60, flags +0x70 (bit 1 = random facing).
struct C_vt621A28_Sprite {
    char pad_00[PAD(0x60, 120)];
    short facets_60;              // +0x60
    char pad_62[PAD(0x70 - 0x62, 14)];
    unsigned char flags_70;       // +0x70
};

// Master (type) record at +0x08: moving (+0xC8) / standing (+0xCC) sprites.
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master

class RGE_Moving_Object;
// Mover at +0x110 (0x18 bytes, ctor 0x4A68A0, step 0x4A68C0; bodies in
// ui/S4A68A0.cpp). vel.z (+0x08) is the speed the step keeps.
class C_vt621A28_Mover {
public:
    C_vt621A28_Vec3 vel;  // +0x00
    int field_c;          // +0x0C
    int field_10;         // +0x10
    float speed_14;       // +0x14 speed factor (slot +0x294 argument)
    C_vt621A28_Mover* Init_4A68A0();
    int Step_4A68C0(RGE_Moving_Object* owner, float dt);
};

// vtable 0x621A28 (was C_vt621A28)
class RGE_Moving_Object {
public:
    virtual void V_000();
    // slot +0x284: virtual void Notify_284(void* p) — declared via helper.

    int id_04;                      // +0x04
    RGE_Master_Action_Object* master_08;   // +0x08
    RGE_Player* outer_0c;     // +0x0C
    C_vt621A28_Sprite* sprite_10;   // +0x10
    char pad_14[PAD(0xa4 - 0x14, 192)];
    float speed_a4;                 // +0xA4
    float f_a8, f_ac, f_b0, f_b4;     // +0xA8..+0xB4
    float angle_b8;                     // +0xB8 facing angle (radians)
    float f_bc;                       // +0xBC
    char f_c0;                      // +0xC0
    char pad_c1[3];
    int f_c4, f_c8;                 // +0xC4/+0xC8
    int f_cc, f_d0;                 // +0xCC/+0xD0
    char f_d4, f_d5;                // +0xD4/+0xD5
    char pad_d6[2];
    PTRINT f_d8;                       // +0xD8
    char pad_dc[8];
    float f_e4, f_e8, f_ec;           // +0xE4..+0xEC
    C_vt621A28_Dir dir_f0;          // +0xF0 (reset to 1,0,0)
    C_vt621A28_Dir dir_fc;          // +0xFC (reset to 0,0,-1)
    C_vt621A28_Path* path_108;      // +0x108
    C_vt621A28_Path* path_10c;      // +0x10C
    C_vt621A28_Mover* mover_110;    // +0x110
    int pad_114;
    int arrived_118;                // +0x118
    char block_11c[0x128 - 0x11c];  // +0x11C
    int count_128;                  // +0x128

    unsigned char Update_41A2C0();
    void Base_41A3E0(PTRINT a1);       // RGE_Animated_Object slot +0x5C
    void Set_48CB50(PTRINT a1);        // slot +0x5C
    void Init_41A1D0(PTRINT a1, PTRINT a2, float a3, float a4, float a5);   // RGE_Animated_Object base init
    void Init_48C240(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    unsigned char Update_48D490();
    void Reset_492210();
    void Change_48E8F0(RGE_Master_Action_Object* m);   // slot: master-type change
    void Base_52A8B0(RGE_Master_Action_Object* m);     // base master-type change
    RGE_Moving_Object* D_48C090(int flags);   // 0x48C090 scalar deleting dtor
};
