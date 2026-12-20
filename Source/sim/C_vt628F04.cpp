#include "C_vt628F04.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td548720 {
public:
    void Other_548720();
};

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"

// 0x548810 — helper then appends at +0x40 (size 1) and +0x44 (size 4).
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x5486D0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628F04f;

// 0x5485A0 / 0x548640 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x628F04, code 0x6A. +0x44 holds a
// claim on a resource object (its +0x194 user count, released by the dtor).
#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T5485A0Obj;
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T5485A0Act { public: float X_409DE0(); float Y_409DF0(); };
class T5485A0Link { public: T5485A0Act* CurrentAction_406170(); };
class T5485A0List { public: int pad_00; T5485A0Obj** items_04; int count_08; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T5485A0Obj {
public:
    T5485A0_P4(a0) T5485A0_P4(a1) T5485A0_P4(a2) T5485A0_P4(a3) T5485A0_P4(a4) T5485A0_P4(a5) T5485A0_P4(a6)
    T5485A0_P4(a7) T5485A0_P4(a8) T5485A0_P4(a9) T5485A0_P4(a10) T5485A0_P4(a11) T5485A0_P4(a12)
    virtual void ax0();
    virtual void ax1();
    virtual T5485A0Obj* Target_D8();                  // +0xD8
    T5485A0_P4(b0) T5485A0_P4(b1) T5485A0_P4(b2) T5485A0_P4(b3) T5485A0_P4(b4) T5485A0_P4(b5) T5485A0_P4(b6)
    virtual void bx0();
    virtual unsigned char State_150();                // +0x150
    T5485A0_P4(c0) T5485A0_P4(c1)
    virtual void cx0();
    virtual void cx1();
    virtual void SetGoal_17C(float x, float y, float z, int a4, int a5, int a6); // +0x17C
    T5485A0_P4(d0) T5485A0_P4(d1) T5485A0_P4(d2) T5485A0_P4(d3) T5485A0_P4(d4)
    virtual void dx0();
    virtual void dx1();
    virtual void dx2();
    virtual int FindSpot_1DC(int* from, int* to, int* out, int a4, int a5, int a6); // +0x1DC
    int id_04;
    C_vt621200* master_08;     // +0x08
    C_vt622368* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x130 - 0x44];
    T5485A0Link* link_130;        // +0x130
    unsigned char b134;           // +0x134
};
class T5485A0Action {
public:
    T5485A0Action(int unit, int a2);
    T5485A0Action(int file, int unit, int a3);
    ~T5485A0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T5485A0Obj* unit_08;          // +0x08
    char pad_0c[4];
    T5485A0Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    unsigned char b40;            // +0x40
    char pad_41[3];
    int f44;                      // +0x44
};
class C_vt628F04_5485A0 : public T5485A0Action {
public:
    C_vt628F04_5485A0(int file, int unit, int load);
};
MATCH_FUNC(0x5485A0)
C_vt628F04_5485A0::C_vt628F04_5485A0(int file, int unit, int load)
    : T5485A0Action(file, unit, 0)
{
    f44 = 0;
    if (load)
        ((C_vt628F04*)this)->Load_548790(file, unit);
    code_04 = 0x6a;
}
#endif
MATCH_FUNC(0x548620)
C_vt628F04* C_vt628F04::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
class C_vt628F04_548640 : public T5485A0Action {
public:
    C_vt628F04_548640(int unit, int target, T5485A0Obj* obj);
};
MATCH_FUNC(0x548640)
C_vt628F04_548640::C_vt628F04_548640(int unit, int target, T5485A0Obj* obj)
    : T5485A0Action(unit, 1)
{
    target_30 = target;
    code_04 = 0x6a;
    b40 = 0;
    f44 = 0;
    ((C_vt628F04*)this)->SetTarget_549260((C_vt61CE24*)obj);
    if (obj) {
        x_20 = obj->x_38;
        y_24 = obj->y_3c;
        z_28 = obj->z_40;
        ((C_vt628F04*)this)->Aim_5490C0();
    }
}
#endif
MATCH_FUNC(0x5486D0)
C_vt628F04* C_vt628F04::Init_5486D0(int a1, int a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)a2;
    *(void**)this = &g_vt_628F04f;
    this->actionType_04 = 0x6a;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->f44 = 0;
    this->b40 = 0;
    this->targetZ_28 = a5;
    return this;
}
// 0x548720 — dtor: release the resource claim at +0x44, then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628F04_548720 : public T5485A0Action {
public:
    ~C_vt628F04_548720();
};
MATCH_FUNC(0x548720)
C_vt628F04_548720::~C_vt628F04_548720()
{
    if (f44) {
        T628F04Res* r = ((C_vt628F04*)this)->Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
}
#endif
// 0x548790 — load: base action load 0x409660, then the +0x40 flag (data
// version >= 6.5) and the +0x44 claim (>= 10.47); older files clear them.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                // data file version
extern int __cdecl sub_4BE980(int file, void* buf, int len);
class T548790Base { public: int Load_409660(int file, int unit); };
MATCH_FUNC(0x548790)
int C_vt628F04::Load_548790(int file, int unit)
{
    int r = ((T548790Base*)this)->Load_409660(file, unit);
    if (g_6611fc >= 6.5f)
        sub_4BE980(file, &b40, 1);
    else
        b40 = 0;
    if (g_6611fc >= 10.47f)
        sub_4BE980(file, &f44, 4);
    else
        f44 = 0;
    return r;
}
#endif
MATCH_FUNC(0x548810)
void C_vt628F04::Save_548810(int a1)
{
    ((Ta4098D0*)this)->Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 1);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

MATCH_FUNC(0x548840)
void C_vt628F04::Activate_548840(unsigned char v)
{
    if (v != 0 && ((C_vt61CE24*)target_10) != 0)
        SetState_4015F0(4);
    else
        SetState_4015F0(3);
}

// 0x548870 — vtable +0x5C: release the resource claim (+0x44), store the
// state; 3 / 1 play the work sound (0x202 / 0x1FA unless +0x3C) and, like 2,
// idle the unit; 11 / 4 queue a 0x44 move to the goal point (0x4073F0) / the
// target (0x407460, range = master +0x134); 10 re-aims a dock-class target
// (class 20-22, 2, 53) whose +0x134 matches +0x40; 6 / 7 set the type's
// work task (+0x34 / +0x38), 7 pings +0x44 and claims the resource.
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T548870List { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
class T548870Master {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    int task_18;                  // +0x18
    char pad_1c[0x134 - 0x1c];
    float range_134;              // +0x134
};
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T548870Obj {
public:
    T548870_P4(a0) T548870_P4(a1) T548870_P4(a2) T548870_P4(a3)
    virtual void SetTask_40(int task);                        // +0x40
    T548870_P4(b0) T548870_P4(b1) T548870_P4(b2) T548870_P4(b3) T548870_P4(b4) T548870_P4(b5)
    T548870_P4(b6) T548870_P4(b7) T548870_P4(b8) T548870_P4(b9) T548870_P4(b10) T548870_P4(b11)
    T548870_P4(b12) T548870_P4(b13) T548870_P4(b14) T548870_P4(b15) T548870_P4(b16) T548870_P4(b17)

    virtual void bx0(); virtual void bx1(); virtual void bx2();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    virtual void cx0(); virtual void cx1();
    virtual void SetGoal_17C(float x, float y, float z, int a4, int a5, int a6); // +0x17C
    int id_04;                    // +0x04
    T548870Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x134 - 0x44];
    unsigned char b134;           // +0x134
};
class T548870Move {
public:
    T548870Move(C_vt61CE24* unit, C_vt61CE24* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T548870Move3 {
public:
    T548870Move3(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x548870)
void C_vt628F04::SetState_548870(unsigned char s)
{
    if (f44) {
        T628F04Res* r = Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((T548870Obj*)actor_08)->Sound_170(((T548870Obj*)actor_08)->id_04, ((T548870Obj*)actor_08)->id_04, 0x202, 0x26a, 0, 0);
        ((T548870Obj*)actor_08)->SetTask_40(((T548870Obj*)actor_08)->master_08->task_18);
        return;
    case 11: {
        T548870Move3* a = new T548870Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        ((TActList*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (target_10) {
            targetX_20 = ((T548870Obj*)target_10)->x_38;
            targetY_24 = ((T548870Obj*)target_10)->y_3c;
            targetZ_28 = ((T548870Obj*)target_10)->z_40;
        }
        T548870Move* a = new T548870Move(actor_08, ((C_vt61CE24*)target_10), ((T548870Obj*)actor_08)->master_08->range_134, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        ((TActList*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 10: {
        ((T548870Obj*)actor_08)->SetTask_40(((T548870Obj*)actor_08)->master_08->task_18);
        timer_2C = 1.0f;
        T548870Obj* t = (T548870Obj*)target_10;
        if (!t)
            return;
        short k = t->master_08->class_16;
        if ((k == 0x14 || k == 0x15 || k == 0x16 || k == 2 || k == 0x35) && t->b134 == b40) {
            T548870Obj* u = (T548870Obj*)actor_08;
            t->SetGoal_17C(u->x_38, u->y_3c, u->z_40, 0, 1, 0);
        }
        return;
    }
    case 6:
        targetX_20 = ((T548870Obj*)target_10)->x_38;
        targetY_24 = ((T548870Obj*)target_10)->y_3c;
        targetZ_28 = ((T548870Obj*)target_10)->z_40;
        ((T548870Obj*)actor_08)->SetTask_40(((int)task_30->moveGfx_34));
        return;
    case 7:
        ((T548870Obj*)actor_08)->SetTask_40(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        if (!f44) {
            T628F04Res* r = Res_53E790();
            if (r) {
                r->users_194++;
                f44 = 1;
            }
        }
        return;
    case 1:
        SetTarget_402960(0);
        if (!field_3c)
            ((T548870Obj*)actor_08)->Sound_170(((T548870Obj*)actor_08)->id_04, ((T548870Obj*)actor_08)->id_04, 0x1fa, 0x26a, 0, 0);
    case 2:
        ((T548870Obj*)actor_08)->SetTask_40(((T548870Obj*)actor_08)->master_08->task_18);
        return;
    }
}

// 0x548BC0 — vtable +0x28 update (twin of 0x542E00): drop a vanished, dead,
// below-half or hostile (non-gaia) target (state 1); 11 / 4 follow the move,
// 4 then compares the target distance - 2 (kept in 0x7409D8) with 0.1 (6 at
// the target, else 10); 6 waits for reach (7); 7 works the target by world
// dt * master rate * type rate, shared by the +0x194 users (kind 0x46 / 0x50
// via slot +0x370, else +0x94), full -> report 0x6B, state 2; 10 waits 1 s
// then re-checks the distance. 13 plays 0x1F9, state 2, ret 3.
// `<=` puts SetState(6) on the fall-through in cases 4 and 10; case 10's copy
// ends in `return 0` (not break), which keeps SP5 from cross-jumping the two
// SetState(6) tails. Matches the 0x46/0x50 arms only after 0x548870 in this
// TU (the FPO/SIB size estimate).
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
extern float g_7409d8;
class T548BC0Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T548BC0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c();
    virtual void p010(); virtual void p014(); virtual void p018();
    virtual int Ally_1C(int player);                          // +0x1C
    char pad_04[0x8c - 0x04];
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class T548BC0Obj {
public:
    T548BC0_P4(a0) T548BC0_P4(a1) T548BC0_P4(a2) T548BC0_P4(a3) T548BC0_P4(a4) T548BC0_P4(a5)
    T548BC0_P4(a6) T548BC0_P4(a7) T548BC0_P4(a8)
    virtual void ax0();
    virtual char Work_94(float amount);                       // +0x94
    T548BC0_P4(b0) T548BC0_P4(b1) T548BC0_P4(b2) T548BC0_P4(b3) T548BC0_P4(b4) T548BC0_P4(b5)
    T548BC0_P4(b6) T548BC0_P4(b7) T548BC0_P4(b8) T548BC0_P4(b9) T548BC0_P4(b10) T548BC0_P4(b11)
    T548BC0_P4(b14)
    virtual void bx0(); virtual void bx1();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    T548BC0_P4(c0) T548BC0_P4(c1) T548BC0_P4(c2) T548BC0_P4(c3) T548BC0_P4(c4) T548BC0_P4(c5)
    T548BC0_P4(c6) T548BC0_P4(c7) T548BC0_P4(c8) T548BC0_P4(c9) T548BC0_P4(c10) T548BC0_P4(c11)
    T548BC0_P4(c12) T548BC0_P4(c13) T548BC0_P4(c14) T548BC0_P4(c15) T548BC0_P4(c16) T548BC0_P4(c17)
    T548BC0_P4(c18) T548BC0_P4(c19) T548BC0_P4(c20) T548BC0_P4(c21) T548BC0_P4(c22)
    virtual void cx0(); virtual void cx1(); virtual void cx2();
    virtual char Reach_2F0(C_vt61CE24* t, float a2, float a3);    // +0x2F0
    T548BC0_P4(d0) T548BC0_P4(d1) T548BC0_P4(d2) T548BC0_P4(d3) T548BC0_P4(d4) T548BC0_P4(d5)
    T548BC0_P4(d6)
    virtual void dx0(); virtual void dx1(); virtual void dx2();
    virtual char Gather_370(float amount, T548BC0Player* pl, int a3); // +0x370
    int id_04;                    // +0x04
    C_vt620C7C* master_08;     // +0x08
    T548BC0Player* player_0c;     // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    float Dist_52B460(T548BC0Obj* o);
};
class T548BC0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                        // +0x10
};
MATCH_FUNC(0x548BC0)
char C_vt628F04::Update_548BC0()
{
    if (targetId_18 != -1 && !((T548BC0Obj*)actor_08)->player_0c->world_8c->GetObject_5EA420(targetId_18)) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    if (target2Id_1C != -1 && !((T548BC0Obj*)actor_08)->player_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && (((T548BC0Obj*)target_10)->state_48 != 2 || ((T548BC0Obj*)target_10)->hp_30 < 0.5f)) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    if (target_10 && !((T548BC0Obj*)actor_08)->player_0c->Ally_1C(((T548BC0Obj*)target_10)->player_0c->id_9c)
        && ((T548BC0Obj*)target_10)->player_0c->id_9c) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    switch (state_0c) {
    case 11:
        switch (((TActList*)subActions_34)->Status_10()) {
        case 4:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            SetState_4015F0(1);
            break;
        }
        break;
    case 4:
        switch (((TActList*)subActions_34)->Status_10()) {
        case 4:
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(1);
            break;
        case 1:
        case 2:
        case 3:
            g_7409d8 = ((T548BC0Obj*)actor_08)->Dist_52B460((T548BC0Obj*)target_10) - 2.0f;
            if (g_7409d8 <= 0.1f) {
                SetState_4015F0(6);
                break;
            }
            SetState_4015F0(10);
            break;
        }
        break;
    case 6:
        if (!target_10) {
            SetState_4015F0(1);
            break;
        }
        if (((T548BC0Obj*)actor_08)->Reach_2F0(((C_vt61CE24*)target_10), 0, 0))
            SetState_4015F0(7);
        break;
    case 7: {
        T548BC0Obj* t = (T548BC0Obj*)target_10;
        if (!t) {
            SetState_4015F0(1);
            break;
        }
        if (t->x_38 != targetX_20 || targetY_24 != t->y_3c) {
            g_7409d8 = ((T548BC0Obj*)actor_08)->Dist_52B460(t) - 2.0f;
            if (g_7409d8 > 0.1f) {
                SetState_4015F0(3);
                break;
            }
            targetX_20 = ((T548BC0Obj*)target_10)->x_38;
            targetY_24 = ((T548BC0Obj*)target_10)->y_3c;
            targetZ_28 = ((T548BC0Obj*)target_10)->z_40;
            break;
        }
        float amount = ((T548BC0Obj*)actor_08)->player_0c->world_8c->delta_sec_a8 * ((T548BC0Obj*)actor_08)->master_08->work_rate_104 * task_30->workValue1_1c;
        float n = Res_53E790()->users_194;
        if (n > 1.0f)
            amount = ((n - 1.0f) * 0.5f + 1.0f) / n * amount;
        char r;
        unsigned char k = ((T548BC0Obj*)target_10)->master_08->type_04;
        if (k == 0x46)
            r = ((T548BC0Obj*)target_10)->Gather_370(amount, ((T548BC0Obj*)actor_08)->player_0c, 1);
        else if (k == 0x50)
            r = ((T548BC0Obj*)target_10)->Gather_370(amount, ((T548BC0Obj*)actor_08)->player_0c, 1);
        else
            r = ((T548BC0Obj*)target_10)->Work_94(amount);
        if (r == 1) {
            SetState_4015F0(1);
            break;
        }
        if (r == 2) {
            ((T548BC0Obj*)actor_08)->Sound_170(((T548BC0Obj*)actor_08)->id_04, ((T548BC0Obj*)actor_08)->id_04, 0x1fb, 0x26a, 0, 0);
            g_6645c4->Notify_40(0x6b, ((T548BC0Obj*)actor_08)->player_0c->id_9c, ((T548BC0Obj*)target_10)->id_04, 0, 0);
            SetState_4015F0(2);
        }
        break;
    }
    case 10: {
        T548BC0Obj* t = (T548BC0Obj*)target_10;
        if (!t)
            break;
        timer_2C -= ((T548BC0Obj*)actor_08)->player_0c->world_8c->delta_sec_a8;
        if (timer_2C > 0.0f)
            break;
        g_7409d8 = ((T548BC0Obj*)actor_08)->Dist_52B460(t) - 2.0f;
        if (g_7409d8 <= 0.1f) {
            SetState_4015F0(6);
            return 0;
        }
        timer_2C = 1.0f;
        break;
    }
    case 1:
        return 1;
    case 13:
        ((T548BC0Obj*)actor_08)->Sound_170(((T548BC0Obj*)actor_08)->id_04, ((T548BC0Obj*)actor_08)->id_04, 0x1f9, 0x26a, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x548FF0 — vtable +0x30: go to the point (x, y, z): drop the target, code 0xB.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x548FF0)
int C_vt628F04::MoveTo_548FF0(C_vt61CE24* t, float x, float y, float z)
{
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}

// 0x549030 — vtable +0x30: work object t (aim 0x5490C0, code 4) or go to
// the point (code 0xB).
MATCH_FUNC(0x549030)
int C_vt628F04::Work_549030(C_vt61CE24* t, float x, float y, float z)
{
    if (t) {
        if (t == ((C_vt61CE24*)target_10) && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_402960(t);
        targetX_20 = t->world_x_38;
        targetY_24 = t->world_y_3c;
        targetZ_28 = t->world_z_40;
        Aim_5490C0();
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}

// 0x549260 — vtable +0x54: on a new target release the tracked one (its
// +0x194 count, +0x44 flag), then 0x409AD0.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x549260)
void C_vt628F04::SetTarget_549260(C_vt61CE24* t)
{
    if (t != ((C_vt61CE24*)target_10)) {
        if (f44) {
            T628F04Res* o = Res_53E790();
            if (o)
                o->users_194--;
            f44 = 0;
        }
    }
    M_409AD0(t);
}

// 0x5490C0 — aim at the target: for docks/shore-type targets (class 20-22,
// 2, 53) take a free spot next to it (FindSpot +0x1DC) unless another
// unit of type 0x9C already works it, then send the target there.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5490C0)
void C_vt628F04::Aim_5490C0()
{
    short k = ((T5485A0Obj*)target_10)->master_08->cls_16;
    if (k != 0x14 && k != 0x15 && k != 0x16 && k != 2 && k != 0x35)
        return;
    T5485A0Obj** items = ((T5485A0List*)((T5485A0Obj*)actor_08)->owner_0c->list_78)->items_04;
    for (int i = 0; i < ((T5485A0List*)((T5485A0Obj*)actor_08)->owner_0c->list_78)->count_08; i++, items++) {
        T5485A0Obj* o = *items;
        if (o != (T5485A0Obj*)actor_08 && o->master_08->id_10 == 0x9c && o->Target_D8() == (T5485A0Obj*)target_10
            && o->State_150() != 2) {
            if (((T5485A0Obj*)target_10)->State_150() == 0xb) {
                targetX_20 = ((T5485A0Obj*)target_10)->link_130->CurrentAction_406170()->X_409DE0();
                targetY_24 = ((T5485A0Obj*)target_10)->link_130->CurrentAction_406170()->Y_409DF0();
                return;
            }
            targetX_20 = ((T5485A0Obj*)target_10)->x_38;
            targetY_24 = ((T5485A0Obj*)target_10)->y_3c;
            return;
        }
    }
    T5485A0Obj* u = (T5485A0Obj*)actor_08;
    int from[2];
    int to[2];
    int out[2];
    from[0] = (int)u->x_38;
    from[1] = (int)u->y_3c;
    T5485A0Obj* t = (T5485A0Obj*)target_10;
    to[0] = (int)t->x_38;
    to[1] = (int)t->y_3c;
    if (u->FindSpot_1DC(from, to, out, 2, 2, 1) == 1) {
        float fx, fy;
        targetX_20 = fx = out[0] + 0.5f;
        targetY_24 = fy = out[1] + 0.5f;
        ((T5485A0Obj*)target_10)->SetGoal_17C(fx, fy, ((T5485A0Obj*)target_10)->z_40, 0, 1, 0);
        b40 = ((T5485A0Obj*)target_10)->b134;
    }
}
#endif
