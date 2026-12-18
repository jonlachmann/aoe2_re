// C_vt627844 — vtable class 0x627844 (tribe combat object). Owner header created
// by the S7 structure pass. Ctor 0x532CD0 calls the C_vt61E328 base ctor 0x434740
// and stores this vtable; object size 0x1AC. C_vt627428 (0x627428, ctors
// 0x52C930/0x52CB90 call 0x532CD0) derives from it.
// Chain: C_vt627094 (static, 0xA4) -> [0x61DA40 animated, 0x621A28 moving] ->
// C_vt61CE24 (action, 0x138) -> [0x61E328 combat, 0x170] -> C_vt627844 (0x1AC).
// The bracketed levels have no header in the chain yet; their fields live in the
// next class down (0x138..0x16F of the combat object are declared here).
#pragma once

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"

class T5336C0Master;
class T5336C0Player;
class T5336C0Sprites;
class T5336C0Check4175B0;
class T5336C0Check4060A0;

struct Spr627428 { char pad_00[5]; unsigned char color_5; };

// engine: TRIBE_Combat_Object (type 70)
class C_vt627844 : public C_vt61CE24 {
public:
    struct Spr627428* sprites_138[9]; // +0x138 attached sprites
    char pad_15c[0x160 - 0x15c];
    char field_160;               // +0x160
    char field_161;               // +0x161
    char pad_162[0x164 - 0x162];
    int field_164;                // +0x164 (0x434FB0)
    float field_168;              // +0x168
    char field_16C;               // +0x16C
    char pad_16D[3];
    union {
        short carried_170[6];       // +0x170 carried resource ids (0x5336C0 decays them)
        float carried_170f[3];      //       cleared as three floats by 0x532FB0
    };
    short decayTimer_17C;              // +0x17C decay timer
    char pad_17E[2];
    int field_180;                // +0x180
    char field_184;               // +0x184
    char pad_185[3];
    int field_188;                // +0x188
    float field_18C;              // +0x18C
    float field_190;              // +0x190
    char field_194;               // +0x194
    char field_195;               // +0x195
    char pad_196[2];
    float field_198;              // +0x198 work rate (0x533A00 fadd/fstp, 0x533A30 fmul/fstp, 0x531740 fld)
    char field_19C;               // +0x19C
    char overlayShown_19D;               // +0x19D sprite overlay shown (0x5336C0)
    char pad_19E[2];
    int field_1A0;                // +0x1A0
    char field_1A4;               // +0x1A4
    char pad_1A5[3];
    union {
        float regenCarry_1A8;          // +0x1A8 regeneration carry (0x5336C0)
        int regenCarryI_1A8;           //       cleared/saved as an int by the 0x627428 bodies
    };

    unsigned char M_435AD0();     // 0x435AD0 C_vt61E328 slot +0x24 update (base call)
    unsigned char Update_5336C0();   // 0x5336C0 slot +0x24 update
    C_vt627844* D_532DC0(int flags);   // 0x532DC0 scalar deleting dtor (slot 0)
};
