// Function order: not address order on purpose (structure pass 5, decision 4): 0x54C040 stays
// before the EH constructor 0x54BF70; this is the order in which every function here matches.
#include "ptrint.h"
#include "C_vt629294.hpp"
#include "crt/crt_callees.hpp"
#include "../app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"


// Scalar deleting destructor wrappers.

class Td54c110 {
public:
    void Other_54c110();
};
MATCH_FUNC(0x54C040)
TRIBE_Action_Unpack_Attack* TRIBE_Action_Unpack_Attack::D_54C040(int flags)
{
    ((Td54c110*)this)->Other_54c110();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x54BF70 / 0x54C060 — ctors (saved game / unit, target, x, y, a5):
// base action 0x4095A0 / 0x409600, vptr 0x629294, code 0x7D.
// Kept after the 0x54C040 dtor: as the first function in the TU, 0x54BF70
// gets its own EH epilogue in the >= 10.27 read branch (any emitted function
// before it gives the original's shared exit).
void __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_save_version_6611fc;                // data file version
#include "types/game/M401930.h"
class T54C060Type { public: char pad_000[PAD(0x134, 420)]; float f134; };   // +0x134 work range (float)
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
class T54BF70Action {
public:
    T54BF70Action(RGE_Action_Object* unit, int a2);
    T54BF70Action(int file, PTRINT unit, int a3);
    ~T54BF70Action();
    virtual void V0();
    void SetTarget_409AD0(void* obj);
    short code_04;                // +0x04
    short pad_06;
    RGE_Action_Object* unit_08;         // +0x08
    char pad_0c[PAD(0x20 - 0x0c, 32)];
    int x_20;                     // +0x20
    int y_24;                     // +0x24
    char pad_28[4];
    int f2c;                      // +0x2C
    char pad_30[PAD(0x40 - 0x30, 28)];
};
class C_vt629294_54BF70 : public T54BF70Action {
public:
    C_vt629294_54BF70(int file, PTRINT unit);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    float f48;                    // +0x48 range (float: 0x54C3D0 fcomp)
};
class C_vt629294_54C060 : public T54BF70Action {
public:
    C_vt629294_54C060(RGE_Action_Object* unit, void* obj, int x, int y, int a5);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    float f48;                    // +0x48 range (float: 0x54C3D0 fcomp)
};
MATCH_FUNC(0x54BF70)
C_vt629294_54BF70::C_vt629294_54BF70(int file, PTRINT unit)
    : T54BF70Action(file, unit, 1)
{
    code_04 = 0x7d;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &b44, 1);
    if (g_save_version_6611fc >= 9.4f)
        sub_4BE980(file, &f48, 4);
    else
        f48 = 0;
    if (g_save_version_6611fc >= 10.27f)
        sub_4BE980(file, &f2c, 4);
    else
        f2c = 0;
}

MATCH_FUNC(0x54C060)
C_vt629294_54C060::C_vt629294_54C060(RGE_Action_Object* unit, void* obj, int x, int y, int a5)
    : T54BF70Action(unit, 1), f40(a5)
{
    code_04 = 0x7d;
    b44 = 0;
    SetTarget_409AD0(obj);
    x_20 = x;
    y_24 = y;
    f48 = 0;
    f2c = 0;
    if (obj) {
        short id = ((M401930*)unit_08->master_08)->id_1fa;
        if (id != -1) {
            T54C060Type* t = ((T54C060Type**)unit_08->owner_0c->masters_74)[id];
            if (t)
                f48 = t->f134;
        }
    }
}

// 0x54C110 — dtor: in a running game, hand a still-pending object type
// (unit master +0x1FA) back to the unit (slot +0x5C), then the base action
// dtor 0x409630.
class C_vt629294_54C110 : public T54BF70Action {
public:
    ~C_vt629294_54C110();
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
};
MATCH_FUNC(0x54C110)
C_vt629294_54C110::~C_vt629294_54C110()
{
    RGE_Game_World* w = g_game_6645c4->world_41C;
    if (!w->game_state_29 && b44 == 1) {
        RGE_Action_Object* u = unit_08;
        short id = ((M401930*)u->master_08)->id_1fa;
        if (id != -1) {
            T54C060Type* t = ((T54C060Type**)u->owner_0c->masters_74)[id];
            if (t) {
                b44 = 0;
                u->SetType_408010((RGE_Master_Static_Object*)t);
            }
        }
    }
}

// 0x54C1A0 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 (1) /
// +0x48 / +0x2C.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x54C1A0)
void TRIBE_Action_Unpack_Attack::Save_54C1A0(int file)
{
    Save_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &b44, 1);
    sub_4BEBD0(file, &range_48, 4);
    sub_4BEBD0(file, (char*)this + OFF(TRIBE_Action_Unpack_Attack, 0x2c, 68), 4);
}

MATCH_FUNC(0x54C1F0)
void TRIBE_Action_Unpack_Attack::Activate_54C1F0(unsigned char v)
{
    if (v != 0)
        SetState_4015F0(0xb);
}

// 0x54C210 — vtable +0x5C: store the state; 11 queues a 0x44 move to the
// target (0x407460) or to the goal point (0x4073F0), range +0x48, on the +0x34
// list; 6 hands the master's pending object type (+0x1FA) to the unit (slot
// +0x5C, keeping the +0x130 stack position) and sets the task (+0x1BC).
// State 0xD when either cannot be done.
class T54C210Stack { public: PTRINT M_406020(); void M_406060(PTRINT a); };
class T54C210Master {
public:
    char pad_000[PAD(0xc8, 264)];
    PTRINT f_c8;                     // +0xC8
    char pad_0cc[PAD(0x1bc - 0xcc, 296)];
    PTRINT task_1bc;                 // +0x1BC
    char pad_1c0[PAD(0x1fa - 0x1c0, 58)];
    short id_1fa;                 // +0x1FA
};
class T54C210Player { public: char pad_00[0x74]; void** types_74; };
class T54C210Unit {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void SetTask_40(int task);                        // +0x40
    virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14();
    virtual void b15(); virtual void b16();
    virtual void SetType_5C(void* t);                         // +0x5C
    int id_04;
    T54C210Master* master_08;     // +0x08
    T54C210Player* owner_0c;      // +0x0C
    char pad_10[PAD(0x130 - 0x10, 368)];
    T54C210Stack* stack_130;      // +0x130
};
class T54C210Move {
public:
    T54C210Move(T54C210Unit* unit, T54C210Unit* target, float range, PTRINT a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[PAD(0x44, 104)];
};
class T54C210Move3 {
public:
    T54C210Move3(T54C210Unit* unit, float x, float y, float z, float range, PTRINT a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[PAD(0x44, 104)];
};
MATCH_FUNC(0x54C210)
void TRIBE_Action_Unpack_Attack::SetState_54C210(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 11: {
        T54C210Move* a;
        if (target_10)
            a = new T54C210Move(((T54C210Unit*)actor_08), (T54C210Unit*)target_10, range_48, ((T54C210Unit*)actor_08)->master_08->f_c8);
        else
            a = (T54C210Move*)new T54C210Move3(((T54C210Unit*)actor_08), targetX_20, targetY_24, 0, range_48, ((T54C210Unit*)actor_08)->master_08->f_c8);
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 6: {
        T54C210Unit* u = ((T54C210Unit*)actor_08);
        short id = u->master_08->id_1fa;
        if (id == -1) {
            SetState_4015F0(0xd);
            return;
        }
        void* t = u->owner_0c->types_74[id];
        if (!t) {
            SetState_4015F0(0xd);
            return;
        }
        PTRINT r = u->stack_130->M_406020();
        ((T54C210Unit*)actor_08)->SetType_5C(t);
        ((T54C210Unit*)actor_08)->stack_130->M_406060(r);
        actor_08->SetGraphic_52A380(((T54C210Unit*)actor_08)->master_08->task_1bc);
        timer_2C = 0;
        b44 = 1;
        return;
    }
    }
}

// 0x54C3D0 — vtable update: drop a dead target; 11 waits on the +0x34 move
// (in range -> 6); 6 counts +0x2C up to the master's +0x17E, then spawns the
// master's four sub-objects (+0x1D0 types at +0x1D8/+0x1E8 offsets) into
// unit +0x1C8, state 1, and plays order sound 0x2BC at the target.
class T54C3D0Snd {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void Play_10(int pl, int snd, int id, int tpl, float x, float y, float z, float vol, int a9, int a10, int a11);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T54C3D0World
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt62B0A8.hpp"   // folded: M531BF0, M5482B0, M548440, T628E24Master, T54C3D0Master
struct T54C3D0Unit {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void SetTask_40(int task);                        // +0x40
    virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14();
    virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18();
    virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22();
    virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26();
    virtual void b27(); virtual void b28(); virtual void b29(); virtual void b30();
    virtual void b31(); virtual void b32(); virtual void b33(); virtual void b34();
    virtual void b35(); virtual void b36(); virtual void b37(); virtual void b38();
    virtual void b39(); virtual void b40(); virtual void b41(); virtual void b42();
    virtual void b43(); virtual void b44(); virtual void b45(); virtual void b46();
    virtual void b47(); virtual void b48(); virtual void b49(); virtual void b50();
    virtual void b51(); virtual void b52(); virtual void b53(); virtual void b54();
    virtual void b55(); virtual void b56(); virtual void b57(); virtual void b58();
    virtual void b59(); virtual void b60(); virtual void b61(); virtual void b62();
    virtual void b63(); virtual void b64(); virtual void b65(); virtual void b66();
    virtual void b67();
    virtual float Vol_128();              // +0x128
    int id_04;                    // +0x04
    TRIBE_Master_Building_Object* master_08;     // +0x08
    RGE_Player* owner_0c;      // +0x0C
    char pad_10[PAD(0x30 - 0x10, 56)];
    float f30;                    // +0x30 hit points (float)
    char pad_34[4];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char state_48;       // +0x48
    char pad_49[PAD(0x1c4 - 0x49, 503)];
    T54C3D0Unit* parent_1c4;      // +0x1C4
    T54C3D0Unit* subs_1c8[4];     // +0x1C8
    float Dist_52B460(T54C3D0Unit* t);
    float Dist_52B510(float x, float y, float z);
    T54C3D0Snd* Get_52BDA0();
};
struct T54C3D0Type {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6();
    virtual T54C3D0Unit* Make_1C(RGE_Player* pl, float x, float y, float z); // +0x1C
};
MATCH_FUNC(0x54C3D0)
unsigned char TRIBE_Action_Unpack_Attack::Update_54C3D0()
{
    if (target_10 && targetId_18 == -1)
        target_10 = 0;
    if (targetId_18 != -1) {
        if (!actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18)
            || (target_10 && ((T54C3D0Unit*)target_10)->state_48 >= 3))
            SetTarget_402960(0);
    }
    switch (state_0c) {
    case 11: {
        unsigned char r = subActions_34->Status_10();
        switch (r) {
        case 4:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            break;
        case 1:
        case 2:
            SetState_4015F0(6);
            break;
        case 0:
        case 3:
            if (target_10) {
                if (((T54C3D0Unit*)actor_08)->Dist_52B460((T54C3D0Unit*)target_10) <= range_48) {
                    SetState_4015F0(6);
                    return 0;
                }
            } else if (r == 3 || actor_08->Dist_52B510(targetX_20, targetY_24, 0) <= range_48) {
                SetState_4015F0(6);
                return 0;
            }
            if (r == 3)
                SetState_4015F0(0xd);
            break;
        }
        break;
    }
    case 6: {
        float d;
        if (g_game_6645c4->field_9DC)
            d = 1000.0f;
        else
            d = actor_08->owner_0c->world_8c->delta_sec_a8 * ((T54C3D0Unit*)actor_08)->master_08->work_rate_104;
        timer_2C += d;
        if (timer_2C < (float)((T54C3D0Unit*)actor_08)->master_08->train_time_17e)
            break;
        actor_08->SetGraphic_52A380(((PTRINT)actor_08->master_08->standing_graphic_18));
        TRIBE_Master_Building_Object* m = ((T54C3D0Unit*)actor_08)->master_08;
        for (int i = 0; i < 4; i++) {
            if (m->annex_unit_1d0[i] != -1) {
                T54C3D0Unit* u = ((T54C3D0Unit*)actor_08);
                ((T54C3D0Unit*)actor_08)->subs_1c8[i] = ((T54C3D0Type**)u->owner_0c->masters_74)[m->annex_unit_1d0[i]]->Make_1C(u->owner_0c,
                    u->x_38 + m->annex_x_1d8[i], m->annex_y_1e8[i] + u->y_3c, u->z_40);
                if (((T54C3D0Unit*)actor_08)->subs_1c8[i]) {
                    ((T54C3D0Unit*)actor_08)->subs_1c8[i]->parent_1c4 = ((T54C3D0Unit*)actor_08);
                    ((T54C3D0Unit*)actor_08)->subs_1c8[i]->f30 = actor_08->hp_30;
                }
            }
        }
        b44 = 2;
        SetState_4015F0(1);
        if (target_10) {
            T54C3D0Snd* snd = ((T54C3D0Unit*)actor_08)->Get_52BDA0();
            snd->Play_10(actor_08->owner_0c->player_id, 0x2bc, target_10->id_04, target_10->owner_0c->player_id,
                         target_10->world_x_38, ((T54C3D0Unit*)target_10)->y_3c, ((T54C3D0Unit*)target_10)->y_3c, actor_08->GetMaxRange_128(), 0, 0, 0x32);
        }
        return 1;
    }
    case 1:
    case 13:
        return 1;
    }
    return 0;
}
