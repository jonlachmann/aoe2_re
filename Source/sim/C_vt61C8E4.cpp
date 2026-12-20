#include "C_vt61C8E4.hpp"

// 0x403CF0 / 0x403DE0 — the type-5 action ctors (real C++ ctors over the
// BActApp view of the 0x409600 action base; formerly app/free_app.cpp).
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#include "ui/C_cluster_51FB60.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>
#include <stdlib.h>
#include "app/C_vt61C524.hpp"
#endif
#ifndef MATCHED_NATIVE
#include "types/game/M401930.h"
struct P403DE0 { char pad_00[0xa8]; float* field_a8; };     // owner player
struct O403DE0 {                  // target object
    char pad_00[8];
    struct { char pad_00[0x16]; short field_16; }* master_08;   // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    float field_40;               // +0x40
};
struct D403DE0 { char pad_00[0x16]; short field_16; char pad_18[4]; float field_1c; };
struct U403DE0 { char pad_00[8]; M401930* master_08; P403DE0* owner_0c; };
// 0x61C8E4 action (type 5) fields after the action base.
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x30 - 0x2c]; \
    D403DE0* field_30;            /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
// 0x403CF0 — type-5 action load ctor; the +0x44..+0x51 state is saved from
// data version 9.01 on.
class T_403CF0 : public BActApp {
public:
    T5_FIELDS
    T_403CF0(int fd, int a2);
};
MATCH_FUNC(0x403CF0)
T_403CF0::T_403CF0(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 5;
    sub_4BE980(fd, (char*)&this->field_40, 4);
    if (g_6611fc >= 9.01f)
    {
        sub_4BE980(fd, (char*)&this->field_44, 1);
        sub_4BE980(fd, (char*)&this->field_45, 1);
        sub_4BE980(fd, (char*)&this->field_48, 4);
        sub_4BE980(fd, (char*)&this->field_4c, 4);
        sub_4BE980(fd, (char*)&this->field_50, 1);
        sub_4BE980(fd, (char*)&this->field_51, 1);
    }
}
// 0x403DE0 — type-5 action ctor: data a2, target (its point and master
// +0x16 id); master id 0x31 with data starts in state 4 with the computed
// +0x48 rate.
class T_403DE0 : public BActApp {
public:
    T5_FIELDS
    T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target);
    void Hook_409AD0(O403DE0* t);
};
MATCH_FUNC(0x403DE0)
T_403DE0::T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target)
    : BActApp(unit, 1), field_40(-1)
{
    this->type_04 = 5;
    this->field_30 = a2;
    Hook_409AD0(target);
    if (target != 0)
    {
        this->field_20 = target->field_38;
        this->field_24 = target->field_3c;
        this->field_28 = target->field_40;
        this->field_40 = target->master_08->field_16;
    }
    this->field_44 = 1;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    if (this->field_30 != 0 && this->field_40 == 0x31)
    {
        float f = 1.0f;
        this->field_44 = 4;
        this->field_45 = 0;
        if (this->field_30->field_16 != -1)
            f = this->unit_08->owner_0c->field_a8[this->field_30->field_16];
        this->field_48 = (this->unit_08->master_08->f_84 * f) /
                         (this->unit_08->master_08->rate_104 * this->field_30->field_1c) * 0.25f;
        this->field_4c = 0;
    }
}
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;
MATCH_FUNC(0x403EF0)
C_vt61C8E4* C_vt61C8E4::Init_403EF0(int a1, S589AF0* a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)(a2);
    *(void**)this = &g_vt_61C8E4f;
    this->actionType_04 = 5;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    this->targetZ_28 = a5;
    this->field_40 = -1;
    this->field_44 = 1;
    return this;
}

extern void __stdcall sub_4098D0(void* a1);
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
// 0x403F50 — clear six sub-fields then the +0x51 byte.
MATCH_FUNC(0x403F50)
void C_vt61C8E4::Clear_403F50(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 1);
    sub_4BEBD0((int)a1, &this->field_45, 1);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 1);
    sub_4BEBD0((int)a1, &this->field_51, 1);
}

#ifndef MATCHED_NATIVE
// Type-5 (gather) action view used by its slots 0x403FC0 / 0x405440.
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class U403FC0;
class P403FC0;
// Unit task list at [unit+0x6C] (0x52BDA0 getter), used by 0x404850.
class I403FC0 {
public:
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void i4(); virtual void i5(); virtual void i6(); virtual void i7();
    virtual void i8(); virtual void i9(); virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual int Find_40(int type, int target, int a3, int a4);   // +0x40
    virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46();
    virtual int Pick_BC(int v);   // +0xBC
    int GetA_412C10();            // 0x412C10
    int GetB_412C20();            // 0x412C20
};
struct R403FC0 { char pad_00[4]; int id_04; };
class N403FC0 {                   // owner +0x78 (0x49A6F0 nearest drop site)
public:
    R403FC0* NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner,
                                     unsigned char owner, U403FC0* ref);
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class P403FC0 {                   // owner player
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21();
    virtual void V_58(int id, int type, int amount);     // +0x58
    virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26();
    virtual void p27(); virtual void p28(); virtual void p29();
    virtual void V_78(short type, float amount, int a3);   // +0x78
    char pad_04[0x78 - 4];
    N403FC0* field_78;            // +0x78
    char pad_7c[0x8c - 0x7c];
    C_vt62D238* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int player_id_9c;             // +0x9C
    char pad_a0[0xa8 - 0xa0];
    float* field_a8;              // +0xA8
    int Get_48F970();             // 0x48F970
};
#define U4_403FC0(n) virtual void w##n##_0(); virtual void w##n##_1(); virtual void w##n##_2(); virtual void w##n##_3();
class U403FC0 {                   // unit / target object
public:
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3();
    virtual void u4(); virtual void u5(); virtual void u6(); virtual void u7();
    virtual void u8(); virtual void u9(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void V_40(int a);            // +0x40
    virtual void u17(); virtual void u18();
    virtual void V_4C(P403FC0* p);       // +0x4C
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31();
    virtual void u32(); virtual void u33();
    virtual void V_88(short id, float a2);   // +0x88
    virtual void V_8C(float amount, int a2, int a3);  // +0x8C
    U4_403FC0(36) U4_403FC0(40) U4_403FC0(44) U4_403FC0(48) U4_403FC0(52)
    U4_403FC0(56) U4_403FC0(60) U4_403FC0(64) U4_403FC0(68) U4_403FC0(72)
    U4_403FC0(76) U4_403FC0(80)
    virtual void w84();
    virtual char V_154(int type);                     // +0x154
    virtual void w86(); virtual char V_15C();   // +0x15C
    virtual void w88(); virtual void w89();
    virtual void w90(); virtual void w91();
    virtual void V_170(int a, int b, int c, int d, int e, int f);  // +0x170
    virtual void w93(); virtual void w94(); virtual void w95();
    U4_403FC0(96) U4_403FC0(100) U4_403FC0(104) U4_403FC0(108) U4_403FC0(112)
    U4_403FC0(116) U4_403FC0(120) U4_403FC0(124) U4_403FC0(128) U4_403FC0(132)
    U4_403FC0(136) U4_403FC0(140) U4_403FC0(144) U4_403FC0(148) U4_403FC0(152)
    U4_403FC0(156) U4_403FC0(160) U4_403FC0(164) U4_403FC0(168) U4_403FC0(172)
    U4_403FC0(176) U4_403FC0(180)
    virtual void w184(); virtual void w185(); virtual void w186();
    virtual void V_2EC();                             // +0x2EC
    virtual char V_2F0(U403FC0* t, float a2, float a3);   // +0x2F0
    int field_04;                 // +0x04
    C_vt620C7C* master_08;           // +0x08
    P403FC0* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float field_44;               // +0x44 carried amount
    unsigned char state_48;       // +0x48
    char pad_49[3];
    short field_4c;               // +0x4C
    unsigned char pad_4e;
    unsigned char field_4f;       // +0x4F
    char pad_50[0x1c4 - 0x50];
    U403FC0* field_1c4;           // +0x1C4
    float Dist_52B460(U403FC0* t);    // 0x52B460
    I403FC0* AI_52BDA0();             // 0x52BDA0
};
#undef U4_403FC0
#include "sim/S589AF0.hpp"   // folded: D403FC0 (task record)
// Movement object at [action+0x34]: slot +0x10 reports the move result.
class V403FC0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual unsigned char Status_10();   // +0x10
    void Clear_4058C0();
    void Prepend_405F00(void* a);
};
// 0x403FC0 — (re)start: match the unit's carried type to the data, then
// return the load to the target's drop site or go idle/search.
MATCH_FUNC(0x403FC0)
void C_vt61C8E4::Restart_403FC0(char a1)
{
    if (((U403FC0*)actor_08)->field_4c != task_30->resIn_14)
        ((U403FC0*)actor_08)->V_88(task_30->resIn_14, 0);
    if (field_40 == 0x31 && target_10 && ((U403FC0*)target_10)->field_4f > 1) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return;
    }
    if (a1) {
        U403FC0* t = ((U403FC0*)target_10);
        if (t) {
            U403FC0* t2 = t;
            if (t->master_08->type_04 == 0x50 && t->field_1c4)
                t2 = t->field_1c4;
            U403FC0* u = ((U403FC0*)actor_08);
            if (t->owner_0c == u->owner_0c &&
                (t2->master_08->id_10 == u->master_08->drop_site_108 ||
                 t2->master_08->id_10 == u->master_08->drop_site2_10A) &&
                u->field_44 > 0.0f) {
                SetTarget2_409B50((C_vt61CE24*)(t));
                SetTarget_402960(0);
                targetX_20 = -1.0f;
                targetY_24 = -1.0f;
                targetZ_28 = -1.0f;
                SetState_4015F0(8);
            } else
                SetState_4015F0(4);
        } else
            SetState_4015F0(3);
    } else
        SetState_4015F0(3);
}
#endif

#ifndef MATCHED_NATIVE
extern float g_61c584;
// 0x4040D0 — type-5 (gather) action state change (slot +0x5C): 3 searches
// a drop site, 2 stops, 0xB/0xF/0xF2 move to the point, 4 moves next to
// the target (a random spot around a non-unit target), 6 adopts the
// target's owner, 7 starts work (sound), 8 returns the load, 1/0xD/0xE idle.
MATCH_FUNC(0x4040D0)
void C_vt61C8E4::SetState_4040D0(unsigned char st)
{
    ((V403FC0*)subActions_34)->Clear_4058C0();
    state_0c = st;
    switch (st) {
    case 3: {
        U403FC0* u = ((U403FC0*)actor_08);
        if (target2_14) {
            u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, ((U403FC0*)target2_14)->field_04);
            timer_2C = -10.0f;
        } else {
            C_vt620C7C* m = u->master_08;
            short id = m->drop_site_108;
            if (id == -1) {
                u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, -1);
                timer_2C = -10.0f;
            } else {
                R403FC0* r = u->owner_0c->field_78->NearestReachable_49A6F0(
                    id, m->drop_site2_10A, u->x_38, u->y_3c, 1, 2, u);
                u = ((U403FC0*)actor_08);
                if (r) {
                    u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, r->id_04);
                    timer_2C = -10.0f;
                } else {
                    u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, 0);
                    timer_2C = -10.0f;
                }
            }
        }
        ((U403FC0*)actor_08)->V_40(M_4053F0());
        return;
    }
    case 2:
        timer_2C = 0;
        ((U403FC0*)actor_08)->V_40(M_4053F0());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 0xb: case 0xf: case 0xf2: {
        timer_2C = 0;
        N4073F0* a = new N4073F0((C_vt61CE24*)actor_08, targetX_20, targetY_24, targetZ_28,
                                 task_30->workRange_24, M_4053A0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        ((V403FC0*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        timer_2C = 0;
        U403FC0* t = ((U403FC0*)target_10);
        if (!t) {
            SetState_4015F0(0xd);
            return;
        }
        targetX_20 = t->x_38;
        targetY_24 = t->y_3c;
        targetZ_28 = t->z_40;
        N4073F0* a;
        if (field_44 == 1 || g_6645c4->field_9DC) {
            a = (N4073F0*)new N407460((C_vt61CE24*)actor_08, (int)target_10, task_30->workRange_24, M_4053A0());
        } else {
            C_vt620C7C* m = t->master_08;
            int x0 = (int)(targetX_20 - m->radius_x_34);
            int y0 = (int)(targetY_24 - m->radius_y_38);
            int w = (int)(m->radius_x_34 + m->radius_x_34);
            int h = (int)(m->radius_y_38 + m->radius_y_38);
            int x = field_50;
            int y = field_51;
            for (int i = 0; i < 10; i++) {
                if (x != field_50 || y != field_51)
                    break;
                x = rand() % w + x0;
                y = rand() % h + y0;
            }
            field_50 = (unsigned char)x;
            field_51 = (unsigned char)y;
            a = new N4073F0((C_vt61CE24*)actor_08, (float)x, (float)y, targetZ_28,
                            task_30->workRange_24, M_4053A0());
        }
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        ((V403FC0*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6: {
        U403FC0* t = ((U403FC0*)target_10);
        if (t && t->master_08->cls_16 == 0x31 && t->owner_0c != ((U403FC0*)actor_08)->owner_0c)
            t->V_4C(((U403FC0*)actor_08)->owner_0c);
        timer_2C = 0;
        ((U403FC0*)actor_08)->V_40(M_4053A0());
        return;
    }
    case 7:
        timer_2C = 0;
        {
            short id = task_30->resIn_14;
            if (((U403FC0*)actor_08)->field_4c != id)
                ((U403FC0*)actor_08)->V_88(id, 0);
        }
        ((U403FC0*)actor_08)->V_40(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        return;
    case 8:
        field_45 = 0;
        if (((U403FC0*)actor_08)->field_44 > g_61c584) {
            if (!target2_14) {
                if (((U403FC0*)actor_08)->master_08->drop_site_108 != -1) {
                    if (((U403FC0*)actor_08)->V_15C() == 1) {
                        U403FC0* u = ((U403FC0*)actor_08);
                        C_vt620C7C* m = u->master_08;
                        SetTarget2_409B50((C_vt61CE24*)((U403FC0*)u->owner_0c->field_78->NearestReachable_49A6F0(
                            m->drop_site_108, m->drop_site2_10A, u->x_38, u->y_3c, 1, 2, u)));
                    }
                    if (!target2_14) {
                        U403FC0* u = ((U403FC0*)actor_08);
                        C_vt620C7C* m = u->master_08;
                        SetTarget2_409B50((C_vt61CE24*)((U403FC0*)u->owner_0c->field_78->NearestReachable_49A6F0(
                            m->drop_site_108, m->drop_site2_10A, u->x_38, u->y_3c, 1, 2, 0)));
                    }
                } else
                    SetTarget2_409B50(0);
            }
            if (target2_14) {
                N4073F0* a = (N4073F0*)new N407460((C_vt61CE24*)actor_08, (int)target2_14, task_30->workRange_24, M_4053A0());
                if (!a) {
                    SetState_4015F0(0xd);
                    return;
                }
                ((V403FC0*)subActions_34)->Prepend_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
            ((U403FC0*)actor_08)->V_170(((U403FC0*)actor_08)->field_04, ((U403FC0*)actor_08)->field_04, 0x203, 0x261, 0, 0);
            SetState_4015F0(0xd);
            return;
        }
        if (target_10 && ((U403FC0*)target_10)->field_44 <= g_61c584 &&
            !((U403FC0*)actor_08)->V_154(((U403FC0*)target_10)->master_08->id_10))
            SetTarget_402960(0);
        SetState_4015F0(3);
        return;
    case 1: case 0xd: case 0xe:
        timer_2C = 0;
        ((U403FC0*)actor_08)->V_40(M_4053F0());
        return;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x404850 — type-5 (gather) action update (slot +0x28): drop dead targets,
// then run the state machine (3 search drop site, 4 approach, 6 start work,
// 7 gather, 8 return, 0xB/0xF/0xF2 move, 0xD done).
// WIP: case bodies match the original instruction for instruction; the diff
// is which `V_5C(k); return 0` copies cross-jumping merges, plus the round-
// robin register (eax/edx) of each copy's `mov r,[esi]`. Batch 46 (c2 tools):
// block layout is reverse postorder, so a goto label's source position never
// mattered; a goto-shared tail is laid out after its last pred, a per-site
// copy stays in place. Hence every tail is now a per-site copy (the original
// has in-place copies in the 0xB group that later cases cross-jump into) and
// idle/retry are written out per site: that puts idle after case 8 like the
// original and fixes the rotation through case 4 (each deleted copy still
// consumed its pick). Normalized diff 319 -> 269 lines. Still off: case 6 on
// (V_5C(7) eax vs edx, t-part 0xF2 merges into the !t copy), case 4's V_2EC /
// V_5C(4) copies stay separate (original: merged into case 8's), and the
// return-0 block sits after case 3's first V_170 (original: after case 7's
// final V_5C(8), which falls into it). Small extra: case 8 stores the resource
// type to [esp+0x10] in both arms of the -1 fallback (original once after).
// WIP: 190 instructions differ (was 238; permute: return->break in case 7 (switch ends with return 0), duplicated merged case 3/4/5 body for case 4; formatted case label line). Left: register/scheduling differences.
// logic-check 2026-12-16: imm 5, calls 83/87 = codegen: 5 is a jump-table byte (tables counted past ret); extra calls are per-site `V_5C(k); return` copies (v+0x5C 23/26, 0x48F970 4/5) the original cross-jumps
// W13: goto-shared L_f2 f2 tails from case0xb/case6/case8 -> 111; guided baseline no gain.
WIP_FUNC(0x404850)
char C_vt61C8E4::Update_404850()
{
    U403FC0* u;
    U403FC0* t;
    short id;
    if (targetId_18 != -1 && !((U403FC0*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !((U403FC0*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((U403FC0*)target_10)->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && ((U403FC0*)target2_14)->state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 3:
        if (timer_2C < 0.0) {
            u = ((U403FC0*)actor_08);
            timer_2C += u->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = -10.0f;
                if (target2_14) {
                    u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, ((U403FC0*)target2_14)->field_04);
                    return 0;
                }
                C_vt620C7C* m = u->master_08;
                id = m->drop_site_108;
                if (id == -1) {
                    u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, -1);
                    return 0;
                }
                R403FC0* r = u->owner_0c->field_78->NearestReachable_49A6F0(
                    id, m->drop_site2_10A, u->x_38, u->y_3c, 1, 2, u);
                u = ((U403FC0*)actor_08);
                if (r) {
                    u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, r->id_04);
                    return 0;
                }
                u->V_170(u->field_04, u->field_04, 0x202, 0x261, field_40, 0);
                return 0;
            }
        }
        return 0;
    case 0xb: case 0xf: case 0xf2:
        switch (((V403FC0*)subActions_34)->Status_10()) {
        case 4:
            SetTarget_402960(0);
            if (state_0c == 0xb) {
                SetState_4015F0(0xb);
                return 0;
            }
            if (state_0c == 0xf) {
                SetState_4015F0(0xf);
                return 0;
            }
            SetState_4015F0(0xf2);
            return 0;
        case 3:
            if (state_0c == 0xf2)
                g_6645c4->Notify_40(0x7f, ((U403FC0*)actor_08)->owner_0c->player_id_9c, ((U403FC0*)actor_08)->field_04, 0, 0);
            if (((U403FC0*)actor_08)->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(0xd);
                return 0;
            }
            if (state_0c == 0xb) {
                SetState_4015F0(3);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        case 1: case 2: case 5:
            if (state_0c == 0xf2)
                g_6645c4->Notify_40(0x7f, ((U403FC0*)actor_08)->owner_0c->player_id_9c, ((U403FC0*)actor_08)->field_04, 0, 0);
            if (state_0c == 0xb) {
                SetState_4015F0(3);
                return 0;
            }
            if (((U403FC0*)actor_08)->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(1);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        }
        return 0;
    case 4:
        if (timer_2C < 0.0) {
            timer_2C += ((U403FC0*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0f) {
                timer_2C = 0;
                if (field_44 <= 1) {
                    SetState_4015F0(0xb);
                    return 0;
                }
                SetState_4015F0(4);
                return 0;
            }
            return 0;
        }
        switch (((V403FC0*)subActions_34)->Status_10()) {
        case 4: case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            return 0;
        case 3:
            if (((U403FC0*)actor_08)->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(0xd);
                return 0;
            }
            timer_2C = -3.0f;
            ((U403FC0*)actor_08)->V_2EC();
            return 0;
        case 1: case 2:
            SetState_4015F0(6);
            return 0;
        }
        return 0;
    case 6:
        t = ((U403FC0*)target_10);
        u = ((U403FC0*)actor_08);
        if (!t) {
            if (u->field_44 > 0.0f) {
                SetState_4015F0(8);
                return 0;
            }
            id = u->master_08->id_10;
            if (id == 0x103 || id == 0xd6)
                goto set_f2a;
            if (id == 0xd && field_40 == 0x31) {
                SetState_4015F0(0xf2);
                return 0;
            }
            SetState_4015F0(3);
            return 0;
        }
        if (!u->V_2F0(t, 0, 0))
            return 0;
        t = ((U403FC0*)target_10);
        if (t->field_44 > 0.0f || ((U403FC0*)actor_08)->V_154(t->master_08->id_10)) {
            SetState_4015F0(7);
            field_4c = 0;
            return 0;
        }
        SetTarget_402960(0);
        id = ((U403FC0*)actor_08)->master_08->id_10;
        if (id == 0x103 || id == 0xd6 || (id == 0xd && field_40 == 0x31)) {
            SetState_4015F0(0xf2);
            return 0;
        }
        SetState_4015F0(3);
        return 0;
    case 7: {
        float amount, scale, cap, gain, total, diff;
        if (field_44 > 1 && field_44 > field_45 + 1 && g_6645c4->field_9DC == 0) {
            field_4c += ((U403FC0*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (!(field_4c < field_48)) {
                field_45++;
                SetState_4015F0(4);
                return 0;
            }
        }
        t = ((U403FC0*)target_10);
        if (!t) {
            if (((U403FC0*)actor_08)->field_44 > 0.0f) {
                SetState_4015F0(8);
                return 0;
            }
            SetState_4015F0(3);
            return 0;
        }
        if (g_6645c4->field_9DC)
            amount = t->field_44;
        else
            amount = ((U403FC0*)actor_08)->owner_0c->world_8c->delta_sec_a8 * ((U403FC0*)actor_08)->master_08->work_rate_104 *
                     task_30->workValue1_1c;
        if (amount > t->field_44)
            amount = t->field_44;
        if (task_30->resMult_16 != -1)
            scale = ((U403FC0*)actor_08)->owner_0c->field_a8[task_30->resMult_16];
        else
            scale = 1.0f;
        cap = ((U403FC0*)actor_08)->master_08->resource_capacity_84 * scale;
        gain = scale * amount;
        total = gain + ((U403FC0*)actor_08)->field_44;
        if (total > cap) {
            float over = total - cap;
            gain = gain - over;
            amount = amount - over / scale;
        }
        t->V_8C(-amount, 1, 0);
        t = ((U403FC0*)target_10);
        if (t->field_44 < 0.1f) {
            gain = gain + t->field_44 + 0.01f;
            t->V_8C(0, 0, 0);
        }
        ((U403FC0*)actor_08)->V_8C(gain, 1, 0);
        u = ((U403FC0*)actor_08);
        diff = (float)fabs(u->field_44 - cap);
        if (u->field_44 < cap && diff < 0.1f) {
            t = ((U403FC0*)target_10);
            if (!(t->field_44 < diff)) {
                t->V_8C(-diff, 1, 0);
                ((U403FC0*)actor_08)->V_8C(diff, 1, 0);
            }
        }
        if (!(diff < 0.1f)) {
            t = ((U403FC0*)target_10);
            if (t->field_44 > 0.0f || ((U403FC0*)actor_08)->V_154(t->master_08->id_10))
                return 0;
        }
        SetState_4015F0(8);
        break;
    }
    case 8:
        if (timer_2C < 0.0) {
            timer_2C += ((U403FC0*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(8);
            }
            return 0;
        }
        switch (((V403FC0*)subActions_34)->Status_10()) {
        case 3: case 4:
            timer_2C = -3.0f;
            ((U403FC0*)actor_08)->V_2EC();
            return 0;
        case 5:
            timer_2C = -3.0f;
            ((U403FC0*)actor_08)->V_2EC();
            return 0;
        case 1: case 2:
            if (!target2_14) {
                SetState_4015F0(8);
                return 0;
            }
            if (((U403FC0*)actor_08)->Dist_52B460(((U403FC0*)target2_14)) > 1.0) {
                timer_2C = -3.0f;
                ((U403FC0*)actor_08)->V_2EC();
                return 0;
            }
            if (task_30->depositSnd_48)
                task_30->depositSnd_48->Play_51FF10(1, 0, 0, -1, -1);
            id = task_30->resOut_18;
            if (id == -1)
                id = ((U403FC0*)actor_08)->field_4c;
            ((U403FC0*)actor_08)->owner_0c->V_78(id, ((U403FC0*)actor_08)->field_44, 1);
            u = ((U403FC0*)actor_08);
            u->owner_0c->V_58(u->field_04, id, (int)u->field_44);
            ((U403FC0*)actor_08)->V_88(-1, 0);
            if (target_10) {
                SetTarget2_409B50(0);
                SetState_4015F0(4);
                return 0;
            }
            if (((U403FC0*)actor_08)->AI_52BDA0()) {
                int r;
                if (((U403FC0*)actor_08)->AI_52BDA0()->GetA_412C10() != -1)
                    r = ((U403FC0*)actor_08)->AI_52BDA0()->Pick_BC(((U403FC0*)actor_08)->AI_52BDA0()->GetA_412C10());
                else if (((U403FC0*)actor_08)->AI_52BDA0()->GetB_412C20() != -1)
                    r = ((U403FC0*)actor_08)->AI_52BDA0()->Pick_BC(((U403FC0*)actor_08)->AI_52BDA0()->GetB_412C20());
                else
                    r = ((U403FC0*)actor_08)->AI_52BDA0()->Pick_BC(field_40);
                if (r != -1) {
                    int found;
                    if (target2_14)
                        found = ((U403FC0*)actor_08)->AI_52BDA0()->Find_40(r, ((U403FC0*)target2_14)->field_04, -1, 0);
                    else
                        found = ((U403FC0*)actor_08)->AI_52BDA0()->Find_40(r, -1, -1, 0);
                    if (found != -1) {
                        U403FC0* o = ((U403FC0*)((U403FC0*)actor_08)->owner_0c->world_8c->GetObject_5EA420(found));
                        if (!o)
                            return 0;
                        Work_34((C_vt627094*)(o), o->x_38, o->y_3c, o->z_40);
                        return 0;
                    }
                }
            }
            if (*(int*)&targetX_20 != (int)0xbf800000 && *(int*)&targetY_24 != (int)0xbf800000) {
                id = ((U403FC0*)actor_08)->master_08->id_10;
                if (id == 0x103 || id == 0xd6 || (id == 0xd && field_40 == 0x31)) {
                set_f2a:
                    SetState_4015F0(0xf2);
                    return 0;
                }
                SetState_4015F0(0xb);
                return 0;
            }
            if (((U403FC0*)actor_08)->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(1);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        }
        return 0;
    case 1:
        return 1;
    case 0xd:
        ((U403FC0*)actor_08)->V_170(((U403FC0*)actor_08)->field_04, ((U403FC0*)actor_08)->field_04, 0x1f9, 0x261, 0, 0);
        if (((U403FC0*)actor_08)->owner_0c->Get_48F970() == 1) {
            SetState_4015F0(1);
            return 3;
        }
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x4053A0 / 0x4053F0 — the work-rate pickers called from the 0x4040D0
// slot (ecx = this): the target record's alternate value while the unit
// carries its resource, else the default (cf. C_vt628D40 0x547EF0/0x547F20).
extern float g_61c584;
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
#include "sim/S589AF0.hpp"   // folded: T4053A0Node (native: the include above is guest-only)
// Data at [this+0x08] used by the same guards.
class T4053A0Data {
public:
    char pad_00[0x44];
    float field_44;               // +0x44
    char pad_48[4];
    unsigned short field_4c;      // +0x4C
};

// 0x4053A0 — guard on the +0x30 node id, then float threshold lookup.
MATCH_FUNC(0x4053A0)
int C_vt61C8E4::M_4053A0()
{
    S589AF0* node = (S589AF0*)this->task_30;
    unsigned short id = node->resIn_14;
    if (id != 0xffff)
    {
        T4053A0Data* data = (T4053A0Data*)this->actor_08;
        if (data->field_4c == id)
        {
            int value = (int)data->field_44;
            if (value > g_61c584)
            {
                if (((int)node->carryGfx_40) != 0)
                    return ((int)node->carryGfx_40);
            }
        }
    }
    return ((int)node->moveGfx_34);
}

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};
MATCH_FUNC(0x4053F0)
int C_vt61C8E4::M_4053F0()
{
    S589AF0* node = (S589AF0*)this->task_30;
    unsigned short id = node->resIn_14;
    if (id != 0xffff)
    {
        void* data = this->actor_08;
        if (id == *(unsigned short*)((char*)data + 0x4c))
        {
            int value = (int)*(float*)((char*)data + 0x44);
            if (value > g_61c584)
            {
                if (((int)node->carryGfx_40) != 0)
                    return ((int)node->carryGfx_40);
            }
        }
    }
    return ((T4053F0Inner*)*(int*)((char*)this->actor_08 + 8))->field_18;
}

#ifndef MATCHED_NATIVE
// 0x405440 — new target: a drop site of the carried type takes the load
// (state 8), anything else moves to the point (state 0xF).
MATCH_FUNC(0x405440)
int C_vt61C8E4::SetTarget_405440(U403FC0* t, float x, float y, float z)
{
    U403FC0* t2 = t;
    if (t) {
        if (t->master_08->type_04 == 0x50 && t->field_1c4)
            t2 = t->field_1c4;
        U403FC0* u = ((U403FC0*)actor_08);
        if (t->owner_0c == u->owner_0c &&
            (t2->master_08->id_10 == u->master_08->drop_site_108 ||
             t2->master_08->id_10 == u->master_08->drop_site2_10A) &&
            u->field_44 > 0.0f) {
            if (t == ((U403FC0*)target2_14) && state_0c == 8)
                return 1;
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget2_409B50((C_vt61CE24*)(t));
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x405510 — new work target: keep a running gather, refuse an occupied
// 0x31 source, take a drop site (state 8), else approach it (state 4).
MATCH_FUNC(0x405510)
int C_vt61C8E4::SetWorkTarget_405510(U403FC0* t, float x, float y, float z)
{
    if (t) {
        if (t == ((U403FC0*)target_10)) {
            unsigned char st = state_0c;
            if (st == 4 || st == 6 || st == 7 || st == 0xb || st == 0xf)
                return 1;
        }
        if (t != ((U403FC0*)target_10) && t->master_08->id_10 == 0x31 && t->field_4f > 0) {
            SetTarget_402960(0);
            SetState_4015F0(1);
            return 1;
        }
        U403FC0* t2 = t;
        if (t->master_08->type_04 == 0x50 && t->field_1c4)
            t2 = t->field_1c4;
        U403FC0* u = ((U403FC0*)actor_08);
        if (t->owner_0c == u->owner_0c &&
            (t2->master_08->id_10 == u->master_08->drop_site_108 ||
             t2->master_08->id_10 == u->master_08->drop_site2_10A) &&
            u->field_44 > 0.0f) {
            timer_2C = 0;
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget2_409B50((C_vt61CE24*)(t));
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((C_vt627094*)(t));
        targetX_20 = t->x_38;
        targetY_24 = t->y_3c;
        targetZ_28 = t->z_40;
        SetTarget2_409B50(0);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}
#endif

MATCH_FUNC(0x54BE10)
int C_vt61C8E4::M_54BE10()
{
    SetState_4015F0(2);
    return 1;
}
