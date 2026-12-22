#include "C_vt628F04.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627844.hpp"   // downcasts of folded views

// Scalar deleting destructor wrappers.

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
#include "app/C_vt61CAB4.hpp"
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
    RGE_Master_Static_Object* master_08;     // +0x08
    RGE_Player* owner_0c;      // +0x0C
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
#endif
#ifndef MATCHED_NATIVE
class C_vt628F04_548640 : public T5485A0Action {
public:
    C_vt628F04_548640(int unit, int target, T5485A0Obj* obj);
};
#endif
// 0x548720 — dtor: release the resource claim at +0x44, then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628F04_548720 : public T5485A0Action {
public:
    ~C_vt628F04_548720();
};
#endif
// 0x548790 — load: base action load 0x409660, then the +0x40 flag (data
// version >= 6.5) and the +0x44 claim (>= 10.47); older files clear them.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                // data file version
extern void __cdecl sub_4BE980(int file, void* buf, int len);
class T548790Base { public: int Load_409660(int file, int unit); };
#endif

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
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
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
    T548870Move(RGE_Action_Object* unit, RGE_Action_Object* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T548870Move3 {
public:
    T548870Move3(RGE_Action_Object* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};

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
class RGE_Action_Object;
#include "engine-late/C_vt62D238.hpp"   // folded: T548BC0World
class T548BC0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c();
    virtual void p010(); virtual void p014(); virtual void p018();
    virtual int Ally_1C(int player);                          // +0x1C
    char pad_04[0x8c - 0x04];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
class T548BC0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                        // +0x10
};
#endif

// 0x548FF0 — vtable +0x30: go to the point (x, y, z): drop the target, code 0xB.
#include "sim/TActionView.hpp"

// 0x549260 — vtable +0x54: on a new target release the tracked one (its
// +0x194 count, +0x44 flag), then 0x409AD0.
#include "sim/TActionView.hpp"

// 0x5490C0 — aim at the target: for docks/shore-type targets (class 20-22,
// 2, 53) take a free spot next to it (FindSpot +0x1DC) unless another
// unit of type 0x9C already works it, then send the target there.

#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5485A0)
C_vt628F04_5485A0::C_vt628F04_5485A0(int file, int unit, int load)
    : T5485A0Action(file, unit, 0)
{
    f44 = 0;
    if (load)
        ((TRIBE_Action_Repair*)this)->Load_548790(file, unit);
    code_04 = 0x6a;
}
#endif
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x548620)
TRIBE_Action_Repair* TRIBE_Action_Repair::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x548640)
C_vt628F04_548640::C_vt628F04_548640(int unit, int target, T5485A0Obj* obj)
    : T5485A0Action(unit, 1)
{
    target_30 = target;
    code_04 = 0x6a;
    b40 = 0;
    f44 = 0;
    ((TRIBE_Action_Repair*)this)->SetTarget_549260((RGE_Action_Object*)obj);
    if (obj) {
        x_20 = obj->x_38;
        y_24 = obj->y_3c;
        z_28 = obj->z_40;
        ((TRIBE_Action_Repair*)this)->Aim_5490C0();
    }
}
#endif
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x5486D0)
TRIBE_Action_Repair* TRIBE_Action_Repair::Init_5486D0(int a1, int a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (RGE_Task*)a2;
    *(void**)this = &g_vt_628F04f;
    this->actionType_04 = 0x6a;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->f44 = 0;
    this->b40 = 0;
    this->targetZ_28 = a5;
    return this;
}
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x548720)
C_vt628F04_548720::~C_vt628F04_548720()
{
    if (f44) {
        T628F04Res* r = ((TRIBE_Action_Repair*)this)->Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
}
#endif
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x548790)
int TRIBE_Action_Repair::Load_548790(int file, int unit)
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
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x548810)
void TRIBE_Action_Repair::Save_548810(int a1)
{
    Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 1);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x548840)
void TRIBE_Action_Repair::Activate_548840(unsigned char v)
{
    if (v != 0 && ((RGE_Action_Object*)target_10) != 0)
        SetState_4015F0(4);
    else
        SetState_4015F0(3);
}
#undef T5485A0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x548870)
void TRIBE_Action_Repair::SetState_548870(unsigned char s)
{
    if (f44) {
        T628F04Res* r = Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x26a, 0, 0);
        actor_08->SetGraphic_52A380(((T548870Obj*)actor_08)->master_08->task_18);
        return;
    case 11: {
        T548870Move3* a = new T548870Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (target_10) {
            targetX_20 = target_10->world_x_38;
            targetY_24 = ((T548870Obj*)target_10)->y_3c;
            targetZ_28 = target_10->world_z_40;
        }
        T548870Move* a = new T548870Move(actor_08, ((RGE_Action_Object*)target_10), ((T548870Obj*)actor_08)->master_08->range_134, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 10: {
        actor_08->SetGraphic_52A380(((T548870Obj*)actor_08)->master_08->task_18);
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
        targetX_20 = target_10->world_x_38;
        targetY_24 = ((T548870Obj*)target_10)->y_3c;
        targetZ_28 = target_10->world_z_40;
        actor_08->SetGraphic_52A380(((int)task_30->moveGfx_34));
        return;
    case 7:
        actor_08->SetGraphic_52A380(((int)task_30->procGfx_38));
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
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x26a, 0, 0);
    case 2:
        actor_08->SetGraphic_52A380(((T548870Obj*)actor_08)->master_08->task_18);
        return;
    }
}
#endif
#undef T5485A0_P4
#undef T548870_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x548BC0)
char TRIBE_Action_Repair::Update_548BC0()
{
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18)) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && (((RGE_Action_Object*)target_10)->object_state_48 != 2 || target_10->hp_30 < 0.5f)) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    if (target_10 && !((T548BC0Player*)actor_08->owner_0c)->Ally_1C(target_10->owner_0c->player_id)
        && target_10->owner_0c->player_id) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return 0;
    }
    switch (state_0c) {
    case 11:
        switch (subActions_34->Status_10()) {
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
        switch (subActions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(1);
            break;
        case 1:
        case 2:
        case 3:
            g_7409d8 = actor_08->Dist_52B460((RGE_Action_Object*)target_10) - 2.0f;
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
        if (actor_08->Turn_48CC70(((RGE_Action_Object*)target_10), 0, 0))
            SetState_4015F0(7);
        break;
    case 7: {
        RGE_Action_Object* t = (RGE_Action_Object*)target_10;
        if (!t) {
            SetState_4015F0(1);
            break;
        }
        if (t->world_x_38 != targetX_20 || targetY_24 != t->world_y_3c) {
            g_7409d8 = actor_08->Dist_52B460(t) - 2.0f;
            if (g_7409d8 > 0.1f) {
                SetState_4015F0(3);
                break;
            }
            targetX_20 = target_10->world_x_38;
            targetY_24 = ((RGE_Action_Object*)target_10)->world_y_3c;
            targetZ_28 = target_10->world_z_40;
            break;
        }
        float amount = actor_08->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)actor_08->master_08)->work_rate_104 * task_30->workValue1_1c;
        float n = Res_53E790()->users_194;
        if (n > 1.0f)
            amount = ((n - 1.0f) * 0.5f + 1.0f) / n * amount;
        char r;
        unsigned char k = ((RGE_Master_Action_Object*)target_10->master_08)->type_04;
        if (k == 0x46)
            r = ((TRIBE_Combat_Object*)target_10)->Slot_370(amount, actor_08->owner_0c, 1);
        else if (k == 0x50)
            r = ((TRIBE_Combat_Object*)target_10)->Slot_370(amount, actor_08->owner_0c, 1);
        else
            r = target_10->Heal_94(amount);
        if (r == 1) {
            SetState_4015F0(1);
            break;
        }
        if (r == 2) {
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fb, 0x26a, 0, 0);
            g_game_6645c4->Notify_40(0x6b, actor_08->owner_0c->player_id, target_10->id_04, 0, 0);
            SetState_4015F0(2);
        }
        break;
    }
    case 10: {
        RGE_Action_Object* t = (RGE_Action_Object*)target_10;
        if (!t)
            break;
        timer_2C -= actor_08->owner_0c->world_8c->delta_sec_a8;
        if (timer_2C > 0.0f)
            break;
        g_7409d8 = actor_08->Dist_52B460(t) - 2.0f;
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
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x26a, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif
#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x548FF0)
int TRIBE_Action_Repair::MoveTo_548FF0(RGE_Action_Object* t, float x, float y, float z)
{
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}
#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
// 0x549030 — vtable +0x30: work object t (aim 0x5490C0, code 4) or go to
// the point (code 0xB).
MATCH_FUNC(0x549030)
int TRIBE_Action_Repair::Work_549030(RGE_Action_Object* t, float x, float y, float z)
{
    if (t) {
        if (t == ((RGE_Action_Object*)target_10) && (state_0c == 4 || state_0c == 6))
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
#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5490C0)
void TRIBE_Action_Repair::Aim_5490C0()
{
    short k = target_10->master_08->cls_16;
    if (k != 0x14 && k != 0x15 && k != 0x16 && k != 2 && k != 0x35)
        return;
    T5485A0Obj** items = ((T5485A0List*)actor_08->owner_0c->list_78)->items_04;
    for (int i = 0; i < actor_08->owner_0c->list_78->count; i++, items++) {
        T5485A0Obj* o = *items;
        if (o != (T5485A0Obj*)actor_08 && o->master_08->id_10 == 0x9c && o->Target_D8() == (T5485A0Obj*)target_10
            && o->State_150() != 2) {
            if (target_10->ActionState_408B90() == 0xb) {
                targetX_20 = ((T5485A0Obj*)target_10)->link_130->CurrentAction_406170()->X_409DE0();
                targetY_24 = ((T5485A0Obj*)target_10)->link_130->CurrentAction_406170()->Y_409DF0();
                return;
            }
            targetX_20 = target_10->world_x_38;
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
        ((T5485A0Obj*)target_10)->SetGoal_17C(fx, fy, target_10->world_z_40, 0, 1, 0);
        b40 = ((T5485A0Obj*)target_10)->b134;
    }
}
#endif
#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4

#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x549260)
void TRIBE_Action_Repair::SetTarget_549260(RGE_Action_Object* t)
{
    if (t != ((RGE_Action_Object*)target_10)) {
        if (f44) {
            T628F04Res* o = Res_53E790();
            if (o)
                o->users_194--;
            f44 = 0;
        }
    }
    M_409AD0(t);
}
#undef T5485A0_P4
#undef T548870_P4
#undef T548BC0_P4
