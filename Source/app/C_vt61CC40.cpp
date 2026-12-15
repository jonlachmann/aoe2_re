// C_vt61CC40 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt61CC40.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td406600 {
public:
    void Other_406600();
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x406670 — gate on a bool and two -1.0f bit patterns, dispatch slot +0x5C.
class Sc406670 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vat_5C(int v);

    char pad_04[0xc];             // +0x04..+0x10
    int field_10;                 // +0x10
    char pad_14[0xc];             // +0x14..+0x20
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    void M_406670(bool a1);
};

extern void __stdcall sub_4098D0(void* a1);
// 0x407300 — clear six 4-byte sub-fields through sub_4BEBD0.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
class BActCC40 {
public:
    BActCC40(int fd, int a2, int a3);     // 0x4095A0
    BActCC40(void* unit, int a2);         // 0x409600
    ~BActCC40();
    virtual void V0();
};
struct MCC40 { char pad_00[0x16e]; unsigned char byte_16e; };   // master object
struct UCC40 { char pad_00[8]; MCC40* master_08; };             // actor unit
#define CC40_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    UCC40* unit_08;               /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    int field_54;                 /* +0x54 */ \
    unsigned char field_58;       /* +0x58 */ \
    char pad_59[3]; \
    int field_5c;                 /* +0x5C */
// 0x406460 — 0x61CC40 action (type 8) load ctor; +0x54 saved from data
// version 10.29 on.
class T_406460 : public BActCC40 {
public:
    CC40_FIELDS
    T_406460(int fd, int a2);
};
MATCH_FUNC(0x406460)
T_406460::T_406460(int fd, int a2) : BActCC40(fd, a2, 1)
{
    this->type_04 = 8;
    sub_4BE980(fd, (char*)&this->field_40, 4);
    sub_4BE980(fd, (char*)&this->field_44, 4);
    sub_4BE980(fd, (char*)&this->field_48, 4);
    sub_4BE980(fd, (char*)&this->field_4c, 4);
    sub_4BE980(fd, (char*)&this->field_50, 4);
    this->field_58 = this->unit_08->master_08->byte_16e;
    if (g_6611fc >= 10.29)
        sub_4BE980(fd, (char*)&this->field_54, 4);
    this->field_5c = 0;
}
#endif
MATCH_FUNC(0x406530)
C_vt61CC40* C_vt61CC40::D_406530(int flags)
{
    ((Td406600*)this)->Other_406600();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x406550 — ctor: target a2, object a3, point (x, y, z).
class T_406550 : public BActCC40 {
public:
    CC40_FIELDS
    T_406550(UCC40* unit, int a2, int a3, float x, float y, float z);
    void Hook_409AD0(int a1);
    void M_409B50(int t);
};
MATCH_FUNC(0x406550)
T_406550::T_406550(UCC40* unit, int a2, int a3, float x, float y, float z)
    : BActCC40(unit, 1), field_40(0), field_44(0), field_48(0), field_4c(0), field_50(0)
{
    this->type_04 = 8;
    this->field_20 = x;
    this->field_24 = y;
    this->field_28 = z;
    this->field_54 = 0;
    this->field_58 = this->unit_08->master_08->byte_16e;
    Hook_409AD0(a3);
    M_409B50(a2);
    this->field_5c = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x406600 — destructor: delete the +0x5C object (0x52BC10 dtor), then the
// action base dtor 0x409630.
class B406600 { public: ~B406600(); virtual void V0(); };   // 0x409630
class P406600 { public: ~P406600(); };                      // 0x52BC10
class T_406600 : public B406600 {
public:
    char pad_04[0x5c - 4];
    P406600* field_5c;            // +0x5C
    ~T_406600();
};
MATCH_FUNC(0x406600)
T_406600::~T_406600()
{
    if (field_5c)
        delete field_5c;
}
#endif
MATCH_FUNC(0x406670)
void Sc406670::M_406670(bool a1)
{
    if (a1)
    {
        if (this->field_10 == 0)
        {
            if (this->field_20 == (int)0xbf800000 || this->field_24 == (int)0xbf800000)
            {
                Vat_5C(1);
                return;
            }
        }
        Vat_5C(3);
    }
    else
        Vat_5C(4);
}
#ifndef MATCHED_NATIVE
// 0x4066B0 — aim point: the stored point, scattered by a random offset that
// grows with distance x the shooter's +0x168 spread when a percentage roll
// beats its +0x146 accuracy (80 against a slow 0x1B/0x34/3 class target when
// the shooter is class 0x36); the scatter is divided by the +0x164 count for
// unit 0x210.
#include <math.h>
extern int __cdecl rand_5FCA45();
struct M4066B0 {
    char pad_00[0x10];
    short field_10;               // +0x10
    char pad_12[4];
    short field_16;               // +0x16
    char pad_18[0x34 - 0x18];
    float field_34;               // +0x34
    char pad_38[0x146 - 0x38];
    short field_146;              // +0x146
    char pad_148[0x168 - 0x148];
    float field_168;              // +0x168
};
struct U4066B0 {
    char pad_00[8];
    M4066B0* master_08;           // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    char pad_40[0x164 - 0x40];
    int field_164;                // +0x164
};
class T_4066B0 {
public:
    char pad_00[8];
    U4066B0* unit_08;             // +0x08
    char pad_0c[4];
    U4066B0* field_10;            // +0x10
    U4066B0* field_14;            // +0x14
    char pad_18[8];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    char pad_2c[0x58 - 0x2c];
    unsigned char field_58;       // +0x58
    void GetAim_4066B0(float* x, float* y, float* z);
};
static inline float Div_4066B0(float v, U4066B0* u)
{
    int n = u->field_164;
    if (n > 0)
    {
        short id = u->master_08->field_10;
        if (id != 0x20f && id == 0x210)
            return v / n;
    }
    return v;
}
// Only the scatter divide differs: the original keeps spread*dist on the FPU
// stack through the 0x164/0x210 tests (fidiv in place, one fst at the join);
// inline/ternary/if-else/compound forms all spill or split the paths.
WIP_FUNC(0x4066B0)
void T_4066B0::GetAim_4066B0(float* x, float* y, float* z)
{
    *x = this->field_20;
    *y = this->field_24;
    *z = this->field_28;
    U4066B0* u = this->unit_08;
    float dx = *x - u->field_38;
    float dy = *y - u->field_3c;
    float dist = (float)sqrt(dx * dx + dy * dy);
    float spread;
    int acc;
    if (this->field_14 != 0)
    {
        spread = this->field_14->master_08->field_168;
        acc = this->field_14->master_08->field_146;
    }
    else
    {
        acc = u->master_08->field_146;
        spread = u->master_08->field_168;
    }
    if (this->field_14 != 0 && this->field_10 != 0 &&
        this->field_14->master_08->field_16 == 0x36)
    {
        M4066B0* m = this->field_10->master_08;
        if (m->field_34 < 1.0f)
        {
            short c = m->field_16;
            if (c == 0x1b || c == 0x34 || c == 3)
                acc = 0x50;
        }
    }
    if (acc < rand_5FCA45() * 100 / 32767)
    {
        if (!this->field_58)
            this->field_58 = 1;
        u = this->unit_08;
        float k = Div_4066B0(spread * dist, u);
        float half = k * 0.5f;
        *x += rand_5FCA45() * k * 3.0518509e-05f - half;
        *y += rand_5FCA45() * k * 3.0518509e-05f - half;
    }
}
#endif
#ifndef MATCHED_NATIVE
// 0x406B70 — projectile action update (slot +0x28): drop dead targets, advance
// the projectile along its direction (arc 0 straight, 3 instant) with gravity,
// set its facing frame, then damage what the swept line hits (mode 0/1/2) and
// finally the target itself on impact.
// local view kept: the projectile/unit/player/world/sprite views are only modelled
// as TU-local views elsewhere (C_vt621518 declares 30 of the 208 slots used here).
#include <math.h>
class CC40Obj;
class CC40Effects { public: void Add_524420(int id, float x, float y, float z, int player, int flags, int extra); };
class CC40World {
public:
    CC40Obj* Get_5EA420(int id);
    char pad_00[0x70];
    CC40Effects* effects_70;      // +0x70
    char pad_74[0xa8 - 0x74];
    float time_a8;                // +0xA8
};
class CC40Player {
public:
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06();
    virtual int IsAlly_1C(int id);                                    // +0x1C
    char pad_04[0x8c - 4];
    CC40World* world_8c;          // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
struct CC40Master {
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x20 - 5];
    int sprite_20;                // +0x20
    char pad_24[0x34 - 0x24];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x93 - 0x3c];
    unsigned char b93;            // +0x93
    char pad_94[0xc4 - 0x94];
    float speed_c4;               // +0xC4
    char pad_c8[0x13c - 0xc8];
    unsigned char b13c;           // +0x13C
    char pad_13d[0x16c - 0x13d];
    unsigned char b16c;           // +0x16C
    char pad_16d;
    unsigned char b16e;           // +0x16E
    unsigned char b16f;           // +0x16F
    char pad_170[4];
    float f174;                   // +0x174
};
struct CC40Sprite {
    char pad_00[0x5e];
    short frames_5e;              // +0x5E
    char pad_60[0x70 - 0x60];
    unsigned char flags_70;       // +0x70
};
class CC40Gfx {
public:
    virtual void g00(); virtual void g01(); virtual void g02(); virtual void g03();
    virtual void g04(); virtual void g05(); virtual void g06();
    virtual void SetFrame_1C(CC40Sprite* s, int frame);              // +0x1C
};
struct CC40Node;
struct CC40HitList {
    CC40Node* head;               // +0x00
    ~CC40HitList();               // 0x52BC10
};
class CC40Obj {
public:
    virtual void o_000(); virtual void o_004(); virtual void o_008(); virtual void o_00C(); virtual void o_010(); virtual void o_014();
    virtual void o_018(); virtual void o_01C(); virtual void o_020(); virtual void o_024(); virtual void o_028(); virtual void o_02C();
    virtual void o_030(); virtual void o_034(); virtual void o_038(); virtual void o_03C(); virtual void o_040(); virtual void o_044();
    virtual void o_048(); virtual void o_04C(); virtual void o_050(); virtual void o_054(); virtual void o_058(); virtual void o_05C();
    virtual void o_060(); virtual void o_064(); virtual void o_068(); virtual void o_06C();
    virtual void V_70();                                              // +0x70
    virtual void o_074(); virtual void o_078(); virtual void o_07C(); virtual void o_080(); virtual void o_084(); virtual void o_088();
    virtual void o_08C(); virtual void o_090(); virtual void o_094(); virtual void o_098(); virtual void o_09C(); virtual void o_0A0();
    virtual void o_0A4(); virtual void o_0A8(); virtual void o_0AC(); virtual void o_0B0(); virtual void o_0B4(); virtual void o_0B8();
    virtual void o_0BC(); virtual void o_0C0(); virtual void o_0C4(); virtual void o_0C8(); virtual void o_0CC(); virtual void o_0D0();
    virtual void o_0D4(); virtual void o_0D8(); virtual void o_0DC(); virtual void o_0E0(); virtual void o_0E4(); virtual void o_0E8();
    virtual void o_0EC(); virtual void o_0F0(); virtual void o_0F4(); virtual void o_0F8(); virtual void o_0FC(); virtual void o_100();
    virtual void o_104(); virtual void o_108(); virtual void o_10C(); virtual void o_110(); virtual void o_114(); virtual void o_118();
    virtual void o_11C(); virtual void o_120(); virtual void o_124(); virtual void o_128(); virtual void o_12C(); virtual void o_130();
    virtual void o_134(); virtual void o_138(); virtual void o_13C(); virtual void o_140(); virtual void o_144(); virtual void o_148();
    virtual void o_14C(); virtual void o_150(); virtual void o_154(); virtual void o_158(); virtual void o_15C(); virtual void o_160();
    virtual void o_164(); virtual void o_168(); virtual void o_16C(); virtual void o_170(); virtual void o_174(); virtual void o_178();
    virtual void o_17C(); virtual void o_180(); virtual void o_184(); virtual void o_188(); virtual void o_18C(); virtual void o_190();
    virtual void o_194(); virtual void o_198(); virtual void o_19C(); virtual void o_1A0(); virtual void o_1A4(); virtual void o_1A8();
    virtual void o_1AC(); virtual void o_1B0(); virtual void o_1B4(); virtual void o_1B8(); virtual void o_1BC(); virtual void o_1C0();
    virtual void o_1C4(); virtual void o_1C8(); virtual void o_1CC(); virtual void o_1D0(); virtual void o_1D4(); virtual void o_1D8();
    virtual void o_1DC(); virtual void o_1E0(); virtual void o_1E4(); virtual void o_1E8(); virtual void o_1EC(); virtual void o_1F0();
    virtual void o_1F4(); virtual void o_1F8(); virtual void o_1FC(); virtual void o_200(); virtual void o_204(); virtual void o_208();
    virtual void o_20C(); virtual void o_210(); virtual void o_214(); virtual void o_218(); virtual void o_21C(); virtual void o_220();
    virtual void o_224(); virtual void o_228(); virtual void o_22C(); virtual void o_230(); virtual void o_234(); virtual void o_238();
    virtual void o_23C(); virtual void o_240(); virtual void o_244(); virtual void o_248(); virtual void o_24C(); virtual void o_250();
    virtual void o_254(); virtual void o_258(); virtual void o_25C(); virtual void o_260(); virtual void o_264(); virtual void o_268();
    virtual void o_26C(); virtual void o_270(); virtual void o_274(); virtual void o_278(); virtual void o_27C(); virtual void o_280();
    virtual void o_284(); virtual void o_288(); virtual void o_28C(); virtual void o_290(); virtual void o_294(); virtual void o_298();
    virtual void o_29C(); virtual void o_2A0(); virtual void o_2A4(); virtual void o_2A8(); virtual void o_2AC(); virtual void o_2B0();
    virtual void o_2B4(); virtual void o_2B8(); virtual void o_2BC(); virtual void o_2C0(); virtual void o_2C4(); virtual void o_2C8();
    virtual void o_2CC(); virtual void o_2D0(); virtual void o_2D4(); virtual void o_2D8(); virtual void o_2DC(); virtual void o_2E0();
    virtual void o_2E4(); virtual void o_2E8(); virtual void o_2EC(); virtual void o_2F0(); virtual void o_2F4(); virtual void o_2F8();
    virtual void o_2FC(); virtual void o_300(); virtual void o_304(); virtual void o_308(); virtual void o_30C(); virtual void o_310();
    virtual void o_314(); virtual void o_318(); virtual void o_31C(); virtual void o_320(); virtual void o_324(); virtual void o_328();
    virtual void o_32C();
    virtual void V_330(float x, float y, float z, CC40Obj* src, int a5, int a6);  // +0x330
    virtual void o_334(); virtual void o_338();
    virtual void V_33C(CC40Obj* tg, CC40Obj* src, float x, float y, float z, float k);  // +0x33C
    char pad_04[4];
    CC40Master* master_08;        // +0x08
    CC40Player* owner_0c;         // +0x0C
    CC40Sprite* sprite_10;        // +0x10
    char pad_14[4];
    CC40Gfx* gfx_18;              // +0x18
    char pad_1c[0x35 - 0x1c];
    unsigned char player_35;      // +0x35
    char pad_36[2];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x170 - 0x44];
    float range_170;              // +0x170
    unsigned char b174;           // +0x174
    bool M_52AD50();
    int M_487DE0();
    CC40HitList* M_487E90(float x, float y, float z);
    int M_488030(CC40Obj* src);
    void M_48D440(float x, float y, float z);
};
struct CC40Node {
    CC40Obj* obj;                 // +0x00
    char pad_04[0xc];
    CC40Node* next;               // +0x10
};

extern float g_61cca4;   // 1/pi
MATCH_FUNC(0x406B70)
char C_vt61CC40::Update_406B70()
{
    float dx = 0.0f;
    float dy = 0.0f;
    float dz = 0.0f;
    float t = unit_08->owner_0c->world_8c->time_a8;
    float step = t * unit_08->master_08->speed_c4;
    float ox = unit_08->x_38;
    float oy = unit_08->y_3c;
    float oz = unit_08->z_40;
    if (target_id_18 != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(target_id_18))
        SetTarget_54(0);
    if (target2_id_1c != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->M_52AD50())
        SetTarget_54(0);
    if (attacker_14 && attacker_14->M_52AD50()) {
        unit_08->M_488030(attacker_14);
        SetTarget2_58(0);
    }
    switch (state_0c) {
    case 1:
        return 1;
    case 4: {
        unsigned char arc = unit_08->master_08->b16c;
        if (arc != 0) {
            if (arc == 3) {
                dx = field_40;
                dy = field_44;
                dz = field_48;
                field_54 = 0.0f;
            }
        } else {
            dx = step * field_40;
            dy = step * field_44;
            dz = step * field_48;
            dist_2c += step;
            field_54 -= step;
            if (dist_2c >= unit_08->range_170)
                SetState_5C(1);
        }
        if (unit_08->master_08->f174 != 0.0f) {
            float a = t * field_50;
            dz += (a * 0.5f + field_4c) * t;
            field_4c += a;
        }
        unit_08->M_48D440(dx, dy, dz);
        CC40Sprite* s = unit_08->sprite_10;
        if (s->frames_5e > 1 && (s->flags_70 & 1) != 1) {
            unit_08->gfx_18->SetFrame_1C(s, (int)((float)atan2(unit_08->master_08->b16c == 0 ? step : sqrt(dy * dy + dx * dx),
                                                         dz * 0.5f) * s->frames_5e * g_61cca4));
        }
        if (field_54 > 0.1f)
            unit_08->b174 = 1;
        else
            unit_08->b174 = 0;
        char hit = unit_08->M_487DE0();
        unsigned char arc2 = unit_08->master_08->b16c;
        if (arc2 > 2) {
            if (arc2 == 3) {
            if (attacker_14)
                attacker_14->V_33C(target_10, attacker_14, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
            else
                unit_08->V_33C(target_10, unit_08, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
            SetState_5C(1);
            }
        } else {
            CC40HitList* list = unit_08->M_487E90(ox, oy, oz);
            if (list) {
                for (CC40Node* n = list->head; n && state_0c != 1; n = n->next) {
                    if (hits_5c && hits_5c->head) {
                        for (CC40Node* p = hits_5c->head; p; p = p->next)
                            if (p->obj == n->obj)
                                goto next;
                    }
                    switch (mode_58) {
                    case 2:
                        if (attacker_14) {
                            if (n->obj == attacker_14)
                                break;
                            if (n->obj->owner_0c != unit_08->owner_0c && n->obj->owner_0c->id_9c)
                                attacker_14->V_33C(n->obj, attacker_14, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
                            else
                                attacker_14->V_330(unit_08->x_38, unit_08->y_3c, unit_08->z_40, attacker_14, 0, 0);
                            if (!unit_08->master_08->b16f)
                                SetState_5C(1);
                        } else {
                            if (n->obj->owner_0c != unit_08->owner_0c && n->obj->owner_0c->id_9c)
                                unit_08->V_33C(n->obj, unit_08, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
                            else
                                unit_08->V_330(unit_08->x_38, unit_08->y_3c, unit_08->z_40, unit_08, 0, 0);
                            if (!unit_08->master_08->b16f)
                                SetState_5C(1);
                        }
                        break;
                    case 1: {
                        if (n->obj->owner_0c == unit_08->owner_0c)
                            break;
                        if (n->obj->master_08->type_04 == 0x3c)
                            break;
                        if (unit_08->owner_0c->IsAlly_1C(n->obj->owner_0c->id_9c))
                            break;
                        CC40Obj* o = n->obj;
                        if (target_10 != o && o->owner_0c->id_9c == 0)
                            break;
                        if (target_10 != o && unit_08->master_08->b13c > o->master_08->b93)
                            break;
                        float k;
                        if (target_10 == o)
                            k = 1.0f;
                        else
                            k = 0.5f;
                        if (attacker_14)
                            attacker_14->V_33C(n->obj, attacker_14, unit_08->x_38, unit_08->y_3c, unit_08->z_40, k);
                        else
                            unit_08->V_33C(n->obj, unit_08, unit_08->x_38, unit_08->y_3c, unit_08->z_40, k);
                        if (!unit_08->master_08->b16f) {
                            SetState_5C(1);
                            break;
                        }
                        if (unit_08->master_08->sprite_20)
                            unit_08->owner_0c->world_8c->effects_70->Add_524420(unit_08->master_08->sprite_20,
                                unit_08->x_38, unit_08->y_3c, unit_08->z_40, unit_08->player_35, 0, -1);
                        if (n->obj == target_10 && unit_08->master_08->b13c > n->obj->master_08->b93)
                            SetState_5C(1);
                        break;
                    }
                    case 0:
                        if (n->obj == target_10) {
                            if (attacker_14)
                                attacker_14->V_33C(target_10, attacker_14, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
                            else
                                unit_08->V_33C(target_10, unit_08, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 1.0f);
                            if (!unit_08->master_08->b16f)
                                SetState_5C(1);
                        }
                        break;
                    }
                next:;
                }
                delete hits_5c;
                hits_5c = list;
            }
        }
        if (hit && state_0c != 1) {
            CC40Obj* tg = target_10;
            if (tg) {
                char found = 0;
                if (hits_5c && hits_5c->head) {
                    for (CC40Node* p = hits_5c->head; p; p = p->next)
                        if (p->obj == tg)
                            found = 1;
                }
                if (!found) {
                    unsigned char m = unit_08->master_08->b16e;
                    if (m == 0 || m == 2 || (m == 1 && unit_08->owner_0c != tg->owner_0c)) {
                        float ux = unit_08->x_38;
                        float uy = unit_08->y_3c;
                        float ddx = ux - tg->x_38;
                        float ddy = uy - tg->y_3c;
                        if (ddx < 0.0f)
                            ddx = -ddx;
                        if (ddy < 0.0f)
                            ddy = -ddy;
                        if (ddx < tg->master_08->f34 + unit_08->master_08->f34 &&
                            ddy < tg->master_08->f38 + unit_08->master_08->f38) {
                            if (attacker_14)
                                attacker_14->V_33C(tg, attacker_14, ux, uy, unit_08->z_40, 1.0f);
                            else
                                unit_08->V_33C(tg, unit_08, ux, uy, unit_08->z_40, 1.0f);
                            SetState_5C(1);
                        }
                    }
                }
            }
            if (state_0c != 1) {
                if (attacker_14)
                    attacker_14->V_330(unit_08->x_38, unit_08->y_3c, unit_08->z_40, attacker_14, 0, 0);
                else
                    unit_08->V_330(unit_08->x_38, unit_08->y_3c, unit_08->z_40, unit_08, 0, 0);
                SetState_5C(1);
                unit_08->V_70();
            }
        }
        break;
    }
    }
    return 0;
}
#endif
MATCH_FUNC(0x407300)
void C_vt61CC40::M_407300(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 4);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 4);
    sub_4BEBD0((int)a1, &this->field_54, 4);
}
