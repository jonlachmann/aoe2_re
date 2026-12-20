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
// 0x406670 — slot +0x1C: gate on a bool and two -1.0f bit patterns, dispatch slot +0x5C.
void C_vt61CC40::M_406670(bool a1)
{
    if (a1)
    {
        if (((CC40Obj*)this->target_10) == 0)
        {
            if (*(int*)&this->targetX_20 == (int)0xbf800000 || *(int*)&this->targetY_24 == (int)0xbf800000)
            {
                SetState_4015F0(1);
                return;
            }
        }
        SetState_4015F0(3);
    }
    else
        SetState_4015F0(4);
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
// The scatter spread*dist is a double local: it stays on the FPU stack through
// the 0x164/0x210 tests (fidiv in place, one fst at the join).
MATCH_FUNC(0x4066B0)
void C_vt61CC40::GetAim_4066B0(float* x, float* y, float* z)
{
    *x = this->targetX_20;
    *y = this->targetY_24;
    *z = this->targetZ_28;
    U4066B0* u = (U4066B0*)this->actor_08;
    float dx = *x - u->field_38;
    float dy = *y - u->field_3c;
    float dist = (float)sqrt(dx * dx + dy * dy);
    float spread;
    int acc;
    if (((U4066B0*)this->target2_14) != 0)
    {
        spread = ((U4066B0*)this->target2_14)->master_08->field_168;
        acc = ((U4066B0*)this->target2_14)->master_08->field_146;
    }
    else
    {
        acc = u->master_08->field_146;
        spread = u->master_08->field_168;
    }
    if (((U4066B0*)this->target2_14) != 0 && ((U4066B0*)this->target_10) != 0 &&
        ((U4066B0*)this->target2_14)->master_08->field_16 == 0x36)
    {
        M4066B0* m = ((U4066B0*)this->target_10)->master_08;
        if (m->field_34 < 1.0f)
        {
            short c = m->field_16;
            if (c == 0x1b || c == 0x34 || c == 3)
                acc = 0x50;
        }
    }
    if (acc < rand_5FCA45() * 100 / 32767)
    {
        if (!this->mode_58)
            this->mode_58 = 1;
        u = (U4066B0*)this->actor_08;
        double k0 = spread * dist;
        int n = u->field_164;
        if (n > 0)
        {
            short id = u->master_08->field_10;
            if (id != 0x20f && id == 0x210)
                k0 /= n;
        }
        float k = (float)k0;
        float half = k * 0.5f;
        *x += rand_5FCA45() * k * 3.0518509e-05f - half;
        *y += rand_5FCA45() * k * 3.0518509e-05f - half;
    }
}
#endif
#ifndef MATCHED_NATIVE
// 0x406830 — slot +0x5C (set state): 1 stops the projectile unit (+0x74);
// 3 launches it: aim (0x4066B0), lead a moving target (+0x110 speed capped at
// 1.15, +0x114 heading) when the master leads (+0x16D), store the direction
// for the arc type (+0x16C: 0 straight, 3 instant, 1/2 go to state 4), the
// ballistic vertical speed/gravity from +0x174, and the facing frame.
#include <math.h>
struct M406830 {
    char pad_00[0xc4];
    float speed_c4;               // +0xC4
    char pad_c8[0x16c - 0xc8];
    unsigned char arc_16c;        // +0x16C
    unsigned char lead_16d;       // +0x16D
    char pad_16e[0x174 - 0x16e];
    float arc_174;                // +0x174
};
struct S406830 {
    char pad_00[0x5e];
    short frames_5e;              // +0x5E
    char pad_60[0x70 - 0x60];
    unsigned char flags_70;       // +0x70
};
class G406830 {
public:
    virtual void g00(); virtual void g04(); virtual void g08(); virtual void g0C();
    virtual void g10(); virtual void g14(); virtual void g18();
    virtual void SetFrame_1C(S406830* s, int frame);              // +0x1C
};
class U406830 {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014();
    virtual void u_018(); virtual void u_01C(); virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C();
    virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C(); virtual void u_040(); virtual void u_044();
    virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070();
    virtual void Stop_74();                                      // +0x74
    virtual void u_078(); virtual void u_07C(); virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C();
    virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C(); virtual void u_0A0(); virtual void u_0A4();
    virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void Face_C0(float a);                               // +0xC0
    char pad_04[4];
    M406830* master_08;           // +0x08
    char pad_0c[4];
    S406830* sprite_10;           // +0x10
    char pad_14[4];
    G406830* gfx_18;              // +0x18
    char pad_1c[0x38 - 0x1c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
class T406830 {
public:
    virtual void t_000(); virtual void t_004(); virtual void t_008(); virtual void t_00C(); virtual void t_010(); virtual void t_014();
    virtual void t_018(); virtual void t_01C(); virtual void t_020(); virtual void t_024(); virtual void t_028(); virtual void t_02C();
    virtual void t_030(); virtual void t_034(); virtual void t_038(); virtual void t_03C(); virtual void t_040(); virtual void t_044();
    virtual void t_048(); virtual void t_04C(); virtual void t_050(); virtual void t_054(); virtual void t_058(); virtual void t_05C();
    virtual void t_060(); virtual void t_064(); virtual void t_068(); virtual void t_06C(); virtual void t_070(); virtual void t_074();
    virtual void t_078(); virtual void t_07C(); virtual void t_080(); virtual void t_084(); virtual void t_088(); virtual void t_08C();
    virtual void t_090(); virtual void t_094(); virtual void t_098(); virtual void t_09C(); virtual void t_0A0(); virtual void t_0A4();
    virtual void t_0A8(); virtual void t_0AC(); virtual void t_0B0(); virtual void t_0B4(); virtual void t_0B8(); virtual void t_0BC();
    virtual void t_0C0(); virtual void t_0C4(); virtual void t_0C8(); virtual void t_0CC(); virtual void t_0D0(); virtual void t_0D4();
    virtual void t_0D8(); virtual void t_0DC(); virtual void t_0E0(); virtual void t_0E4(); virtual void t_0E8(); virtual void t_0EC();
    virtual void t_0F0(); virtual void t_0F4(); virtual void t_0F8(); virtual void t_0FC(); virtual void t_100(); virtual void t_104();
    virtual void t_108(); virtual void t_10C();
    virtual float Speed_110();                                  // +0x110
    virtual float Heading_114();                                // +0x114
};
extern float g_61cca4;   // 1/pi
class C_vt61CC40_406830 : public C_vt61CC40 {
public:
    void SetState_406830(unsigned char s);
};
// W8: `fld st(i); fadd/fmul mem` for vy+dy and r*vx comes from a copy local
// (`ny = vy; ny += dy;`, `q = r; dx += q * vx;`); operand order alone is
// canonicalised away.
MATCH_FUNC(0x406830)
void C_vt61CC40_406830::SetState_406830(unsigned char s)
{
    state_0c = s;
    switch (s) {
    case 1:
        ((U406830*)actor_08)->Stop_74();
        break;
    case 3: {
        float x, y, z;
        ((C_vt61CC40*)this)->GetAim_4066B0(&x, &y, &z);
        U406830* u = (U406830*)actor_08;
        float dx = x - u->x_38;
        float dy = y - u->y_3c;
        float dz = z - u->z_40;
        float dist = (float)sqrt(dy * dy + dx * dx + dz * dz);
        field_54 = dist;
        if (u->master_08->lead_16d == 1 && ((CC40Obj*)target_10) != 0 && ((T406830*)target_10)->Speed_110() > 0.0) {
            float speed = ((T406830*)target_10)->Speed_110();
            if (speed > 1.15f)
                speed = 1.15f;
            float vx = (float)cos(((T406830*)target_10)->Heading_114()) * speed;
            double vy = (float)sin(((T406830*)target_10)->Heading_114()) * speed;
            M406830* m = ((U406830*)actor_08)->master_08;
            double nx = vx + dx;
            double ny = vy;
            ny += dy;
            double t = dist - (float)sqrt(ny * ny + nx * nx + dz * dz) + m->speed_c4;
            if (t > m->speed_c4 * 0.5f) {
                double r = dist / t;
                double q = r;
                dx += q * vx;
                dy += vy * r;
                dist = (float)sqrt(dy * dy + dx * dx + dz * dz);
            }
        }
        U406830* v = (U406830*)actor_08;
        switch (v->master_08->arc_16c) {
        case 0:
            field_40 = dx / dist;
            field_44 = dy / dist;
            field_48 = dz / dist;
            v->Face_C0((float)atan2(field_44, field_40));
            timer_2C = 0;
            break;
        case 1:
            SetState_4015F0(4);
            break;
        case 2:
            SetState_4015F0(4);
            break;
        case 3:
            field_40 = dx;
            field_44 = dy;
            field_48 = dz;
            v->Face_C0((float)atan2(dy, dx));
            break;
        }
        v = (U406830*)actor_08;
        M406830* m = v->master_08;
        if (m->arc_174 != 0.0f) {
            double ht = (m->speed_c4 > 0.0f ? dist / m->speed_c4 : 0.0f) * 0.5f;
            double h = m->arc_174 > 0.0f ? -(dist * m->arc_174) : dist * m->arc_174 * dist;
            field_50 = 2.0f * h / (ht * ht);
            field_4c = -(field_50 * ht);
        } else {
            field_4c = 0;
            field_50 = 0;
        }
        S406830* sp = v->sprite_10;
        if (sp->frames_5e > 1 && (sp->flags_70 & 1) != 1)
            v->gfx_18->SetFrame_1C(sp, (int)((float)atan2(v->master_08->speed_c4,
                                         (field_48 + field_4c) * 0.5f) * sp->frames_5e * g_61cca4));
        SetState_4015F0(4);
        break;
    }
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
#include "types/sim/C_cluster_524420.h"
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class CC40Player {
public:
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06();
    virtual int IsAlly_1C(int id);                                    // +0x1C
    char pad_04[0x8c - 4];
    C_vt62D238* world_8c;          // +0x8C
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
    int Move_487DE0();
    CC40HitList* LineHits_487E90(float x, float y, float z);
    int MakePrivateMaster_488030(CC40Obj* src);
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
    float t = ((CC40Obj*)actor_08)->owner_0c->world_8c->delta_sec_a8;
    float step = t * ((CC40Obj*)actor_08)->master_08->speed_c4;
    float ox = ((CC40Obj*)actor_08)->x_38;
    float oy = ((CC40Obj*)actor_08)->y_3c;
    float oz = ((CC40Obj*)actor_08)->z_40;
    if (targetId_18 != -1 && !((CC40Obj*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !((CC40Obj*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((CC40Obj*)target_10)->M_52AD50())
        SetTarget_402960(0);
    if (target2_14 && ((CC40Obj*)target2_14)->M_52AD50()) {
        ((CC40Obj*)actor_08)->MakePrivateMaster_488030(((CC40Obj*)target2_14));
        SetTarget2_409B50(0);
    }
    switch (state_0c) {
    case 1:
        return 1;
    case 4: {
        unsigned char arc = ((CC40Obj*)actor_08)->master_08->b16c;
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
            timer_2C += step;
            field_54 -= step;
            if (timer_2C >= ((CC40Obj*)actor_08)->range_170)
                SetState_4015F0(1);
        }
        if (((CC40Obj*)actor_08)->master_08->f174 != 0.0f) {
            float a = t * field_50;
            dz += (a * 0.5f + field_4c) * t;
            field_4c += a;
        }
        ((CC40Obj*)actor_08)->M_48D440(dx, dy, dz);
        CC40Sprite* s = ((CC40Obj*)actor_08)->sprite_10;
        if (s->frames_5e > 1 && (s->flags_70 & 1) != 1) {
            ((CC40Obj*)actor_08)->gfx_18->SetFrame_1C(s, (int)((float)atan2(((CC40Obj*)actor_08)->master_08->b16c == 0 ? step : sqrt(dy * dy + dx * dx),
                                                         dz * 0.5f) * s->frames_5e * g_61cca4));
        }
        if (field_54 > 0.1f)
            ((CC40Obj*)actor_08)->b174 = 1;
        else
            ((CC40Obj*)actor_08)->b174 = 0;
        char hit = ((CC40Obj*)actor_08)->Move_487DE0();
        unsigned char arc2 = ((CC40Obj*)actor_08)->master_08->b16c;
        if (arc2 > 2) {
            if (arc2 == 3) {
            if (target2_14)
                ((CC40Obj*)target2_14)->V_33C(((CC40Obj*)target_10), ((CC40Obj*)target2_14), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
            else
                ((CC40Obj*)actor_08)->V_33C(((CC40Obj*)target_10), ((CC40Obj*)actor_08), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
            SetState_4015F0(1);
            }
        } else {
            CC40HitList* list = ((CC40Obj*)actor_08)->LineHits_487E90(ox, oy, oz);
            if (list) {
                for (CC40Node* n = list->head; n && state_0c != 1; n = n->next) {
                    if (hits_5c && hits_5c->head) {
                        for (CC40Node* p = hits_5c->head; p; p = p->next)
                            if (p->obj == n->obj)
                                goto next;
                    }
                    switch (mode_58) {
                    case 2:
                        if (target2_14) {
                            if (n->obj == ((CC40Obj*)target2_14))
                                break;
                            if (n->obj->owner_0c != ((CC40Obj*)actor_08)->owner_0c && n->obj->owner_0c->id_9c)
                                ((CC40Obj*)target2_14)->V_33C(n->obj, ((CC40Obj*)target2_14), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            else
                                ((CC40Obj*)target2_14)->V_330(((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, ((CC40Obj*)target2_14), 0, 0);
                            if (!((CC40Obj*)actor_08)->master_08->b16f)
                                SetState_4015F0(1);
                        } else {
                            if (n->obj->owner_0c != ((CC40Obj*)actor_08)->owner_0c && n->obj->owner_0c->id_9c)
                                ((CC40Obj*)actor_08)->V_33C(n->obj, ((CC40Obj*)actor_08), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            else
                                ((CC40Obj*)actor_08)->V_330(((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, ((CC40Obj*)actor_08), 0, 0);
                            if (!((CC40Obj*)actor_08)->master_08->b16f)
                                SetState_4015F0(1);
                        }
                        break;
                    case 1: {
                        if (n->obj->owner_0c == ((CC40Obj*)actor_08)->owner_0c)
                            break;
                        if (n->obj->master_08->type_04 == 0x3c)
                            break;
                        if (((CC40Obj*)actor_08)->owner_0c->IsAlly_1C(n->obj->owner_0c->id_9c))
                            break;
                        CC40Obj* o = n->obj;
                        if (((CC40Obj*)target_10) != o && o->owner_0c->id_9c == 0)
                            break;
                        if (((CC40Obj*)target_10) != o && ((CC40Obj*)actor_08)->master_08->b13c > o->master_08->b93)
                            break;
                        float k;
                        if (((CC40Obj*)target_10) == o)
                            k = 1.0f;
                        else
                            k = 0.5f;
                        if (target2_14)
                            ((CC40Obj*)target2_14)->V_33C(n->obj, ((CC40Obj*)target2_14), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, k);
                        else
                            ((CC40Obj*)actor_08)->V_33C(n->obj, ((CC40Obj*)actor_08), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, k);
                        if (!((CC40Obj*)actor_08)->master_08->b16f) {
                            SetState_4015F0(1);
                            break;
                        }
                        if (((CC40Obj*)actor_08)->master_08->sprite_20)
                            ((C_cluster_524420*)((CC40Obj*)actor_08)->owner_0c->world_8c->obj_70)->Add_524420(((CC40Obj*)actor_08)->master_08->sprite_20,
                                ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, ((CC40Obj*)actor_08)->player_35, 0, -1);
                        if (n->obj == ((CC40Obj*)target_10) && ((CC40Obj*)actor_08)->master_08->b13c > n->obj->master_08->b93)
                            SetState_4015F0(1);
                        break;
                    }
                    case 0:
                        if (n->obj == ((CC40Obj*)target_10)) {
                            if (target2_14)
                                ((CC40Obj*)target2_14)->V_33C(((CC40Obj*)target_10), ((CC40Obj*)target2_14), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            else
                                ((CC40Obj*)actor_08)->V_33C(((CC40Obj*)target_10), ((CC40Obj*)actor_08), ((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            if (!((CC40Obj*)actor_08)->master_08->b16f)
                                SetState_4015F0(1);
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
            CC40Obj* tg = ((CC40Obj*)target_10);
            if (tg) {
                char found = 0;
                if (hits_5c && hits_5c->head) {
                    for (CC40Node* p = hits_5c->head; p; p = p->next)
                        if (p->obj == tg)
                            found = 1;
                }
                if (!found) {
                    unsigned char m = ((CC40Obj*)actor_08)->master_08->b16e;
                    if (m == 0 || m == 2 || (m == 1 && ((CC40Obj*)actor_08)->owner_0c != tg->owner_0c)) {
                        float ux = ((CC40Obj*)actor_08)->x_38;
                        float uy = ((CC40Obj*)actor_08)->y_3c;
                        float ddx = ux - tg->x_38;
                        float ddy = uy - tg->y_3c;
                        if (ddx < 0.0f)
                            ddx = -ddx;
                        if (ddy < 0.0f)
                            ddy = -ddy;
                        if (ddx < tg->master_08->f34 + ((CC40Obj*)actor_08)->master_08->f34 &&
                            ddy < tg->master_08->f38 + ((CC40Obj*)actor_08)->master_08->f38) {
                            if (target2_14)
                                ((CC40Obj*)target2_14)->V_33C(tg, ((CC40Obj*)target2_14), ux, uy, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            else
                                ((CC40Obj*)actor_08)->V_33C(tg, ((CC40Obj*)actor_08), ux, uy, ((CC40Obj*)actor_08)->z_40, 1.0f);
                            SetState_4015F0(1);
                        }
                    }
                }
            }
            if (state_0c != 1) {
                if (target2_14)
                    ((CC40Obj*)target2_14)->V_330(((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, ((CC40Obj*)target2_14), 0, 0);
                else
                    ((CC40Obj*)actor_08)->V_330(((CC40Obj*)actor_08)->x_38, ((CC40Obj*)actor_08)->y_3c, ((CC40Obj*)actor_08)->z_40, ((CC40Obj*)actor_08), 0, 0);
                SetState_4015F0(1);
                ((CC40Obj*)actor_08)->V_70();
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
