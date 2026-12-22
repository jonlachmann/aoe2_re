// tribe_action_off_map_trade.cpp: TU215 of the original link order (0x547830-0x548120), medium confidence; name: inferred: core vt:0x628D40 TRIBE_Action_Off_Map_Trade.
// Classes: vt:0x628D40; TRIBE action code 0x83 (131)
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DA40.cpp, Source/sim/C_vt628D40.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt628D40.cpp
// TRIBE_Action_Off_Map_Trade — see C_vt628D40.hpp.
#include "C_vt628D40.hpp"

// 0x547830 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628D40, code 0x83; reads +0x40 and +0x44.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
class T547830Action {
public:
    T547830Action(int file, int unit, int a3);
    ~T547830Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
    int f40;                      // +0x40
    int f44;                      // +0x44
};
class C_vt628D40_547830 : public T547830Action {
public:
    C_vt628D40_547830(int file, int unit);
};
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x5478B0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628D40f;

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
#include "app/C_vt61CAB4.hpp"

// 0x547930 — vtable +0x1C: put the unit on task 9 (unless 9 or 3), then
// code 8 (with a +0x14 object) / 2 when a, else 3.
#include "sim/TActionView.hpp"
#include "sim/C_vt627094.hpp"   // folded: U547930

// 0x547980 — vtable +0x5C: store the state; 3 plays 0x202 and, like 2,
// sets the idle task (0x547F20); 11 / 4 queue a 0x44 move to the goal point
// (4 only while gathering is still possible); 6 starts work at the target
// record (+0x40, else a fresh 0x5A5400 site with a random +10% time spread);
// 100 hands the gathered load over and walks back (8); 8 finds the drop site
// (master +0x108) and queues a move to it, else plays 0x203 -> 2; 101 drops
// a carried kind-3 load.
#ifndef MATCHED_NATIVE
extern "C" int __cdecl rand();
extern float g_61cca0;              // 1 / 32767
extern float g_61e0d4;              // 0.1
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class RGE_Static_Object;
class T547980Map { public: RGE_Static_Object* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, RGE_Static_Object* u); };
class T547980Player {
public:
    T547980_P4(p0) T547980_P4(p1) T547980_P4(p2) T547980_P4(p3) T547980_P4(p4) T547980_P4(p5)
    T547980_P4(p6)
    virtual void px0(); virtual void px1();
    virtual void Drop_78(int kind, float amount, int a3);    // +0x78
    char pad_04[0x78 - 4];
    T547980Map* map_78;           // +0x78
    int Find_5A5400(RGE_Action_Object* u);
    int Time_5A54A0(int id);
    void M_5A5490(RGE_Action_Object* u, int id);
    void Apply_5A56C0(int id, RGE_Action_Object* u);
};
#include "ui/C_vt621200.hpp"   // folded: T547980Master
#include "sim/C_vt627094.hpp"   // folded: T547980Obj
class T547980Move {
public:
    T547980Move(RGE_Action_Object* unit, RGE_Static_Object* target, float range, int a4);   // 0x407460 move to an object (any object)
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T547980Move3 {
public:
    T547980Move3(RGE_Action_Object* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#endif

// 0x547F60 / 0x548060 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58),
// else move to the point (code 0xB inside the map border) / work it (4).
#include "ui/C_vt6213C0.hpp"   // folded: U628D40Map
#include "engine-late/C_vt62D238.hpp"   // folded: U628D40World
class U628D40Player { public: char pad_00[0x8c]; RGE_Game_World* world_8c; };
class U628D40Master { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U628D40Obj {
public:
    char pad_00[8];
    U628D40Master* master_08;     // +0x08
    U628D40Player* player_0c;     // +0x0C
};

#undef T547980_P4

// ---- from Source/app/C_vt61DA40.cpp
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61DA40.hpp"

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
#include "app/T_41A160.hpp"
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
#include "app/C_vt61DA40.hpp"   // folded: C_vt61DA40_InitUnit
#include "sim/C_vt627094.hpp"   // folded: C_vt61DA40_Init
#undef V41A210_S8

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
#include "app/C_cluster_41A150.hpp"
#endif

#undef V41A210_S8

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x547830)
C_vt628D40_547830::C_vt628D40_547830(int file, int unit)
    : T547830Action(file, unit, 1)
{
    code_04 = 0x83;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &f44, 4);
}
#endif

MATCH_FUNC(0x5478B0)
TRIBE_Action_Off_Map_Trade* TRIBE_Action_Off_Map_Trade::Init_5478B0(int a1, RGE_Task* a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = a2;
    *(void**)this = &g_vt_628D40f;
    this->actionType_04 = 0x83;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    this->f40 = -1;
    return this;
}

// 0x547900 — helper then two subobject appends at +0x40 and +0x44.
MATCH_FUNC(0x547900)
void TRIBE_Action_Off_Map_Trade::Save_547900(int a1)
{
    Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

MATCH_FUNC(0x547930)
void TRIBE_Action_Off_Map_Trade::Activate_547930(char a)
{
    short t = ((RGE_Static_Object*)actor_08)->attribute_type_held_4c;
    if (t != 9 && t != 3) {
        ((RGE_Static_Object*)actor_08)->attribute_type_held_4c = 9;
        actor_08->attribute_amount_held_44 = 0.0f;
    }
    if (a) {
        if (((int)this->target2_14))
            SetState_4015F0(8);
        else
            SetState_4015F0(2);
    } else
        SetState_4015F0(3);
}

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x547980)
void TRIBE_Action_Off_Map_Trade::SetState_547980(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((RGE_Static_Object*)actor_08)->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x267, 0, 0);
        actor_08->SetGraphic_52A380(Value_547F20());
        return;
    case 2:
        actor_08->SetGraphic_52A380(Value_547F20());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 11: {
        T547980Move3* a = new T547980Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, Value_547EF0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (f40 >= 0 && (((RGE_Static_Object*)actor_08)->attribute_type_held_4c != 9 || actor_08->attribute_amount_held_44 < 1.0f)) {
            SetState_4015F0(8);
            return;
        }
        T547980Move3* a = new T547980Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, Value_547EF0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 6:
        if (((RGE_Static_Object*)actor_08)->attribute_type_held_4c == 3) {
            SetState_4015F0(8);
            return;
        }
        actor_08->SetGraphic_52A380(Value_547EF0());
        if (f40 < 0) {
            f44 = ((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->Find_5A5400(actor_08);
            if (f44 < 0) {
                SetState_4015F0(3);
                return;
            }
            timer_2C = (float)((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->Time_5A54A0(f44);
            float j = ((float)rand() * timer_2C) * g_61e0d4 * g_61cca0;
            timer_2C = j + timer_2C;
        } else
            timer_2C = (float)((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->Time_5A54A0(f40);
        targetX_20 = actor_08->world_x_38;
        targetY_24 = ((RGE_Static_Object*)actor_08)->world_y_3c;
        targetZ_28 = actor_08->world_z_40;
        actor_08->Unplace_34();
        return;
    case 100:
        if (f40 < 0)
            ((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->M_5A5490(actor_08, f44);
        else
            ((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->Apply_5A56C0(f40, actor_08);
        ((RGE_Static_Object*)actor_08)->SetLocation_48CF00(targetX_20, targetY_24, targetZ_28);
        SetState_4015F0(8);
        return;
    case 8: {
        if (!target2_14 || target2_14->master_08->id_10 != ((RGE_Master_Action_Object*)actor_08->master_08)->drop_site_108) {
            RGE_Static_Object* u = actor_08;
            short d = ((RGE_Master_Action_Object*)u->master_08)->drop_site_108;
            if (d != -1)
                SetTarget2_409B50((RGE_Action_Object*)((T547980Player*)u->owner_0c)->map_78->NearestReachable_49A6F0(d, ((RGE_Master_Action_Object*)u->master_08)->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u));
            else
                SetTarget2_409B50(0);
        }
        if (target2_14) {
            T547980Move* a = new T547980Move(actor_08, target2_14, 0, Value_547EF0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            subActions_34->Prepend_405F00(a);
            a->SetByte_409E10(1);
            return;
        }
        ((RGE_Static_Object*)actor_08)->M_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x267, 0, 0);
        SetState_4015F0(2);
        return;
    }
    case 101:
        if (((RGE_Static_Object*)actor_08)->attribute_type_held_4c == 3) {
            ((T547980Player*)((RGE_Static_Object*)actor_08)->owner_0c)->Drop_78(3, actor_08->attribute_amount_held_44, 1);
            actor_08->attribute_amount_held_44 = 0;
        }
        ((RGE_Static_Object*)actor_08)->attribute_type_held_4c = 9;
        return;
    }
}
#endif
#undef T547980_P4

MATCH_FUNC(0x547EE0)
bool RGE_Animated_Object::M_547EE0()
{
    return false;
}

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x547EF0)
int TRIBE_Action_Off_Map_Trade::Value_547EF0()
{
    RGE_Task* t = task_30;
    if (t->resIn_14 != -1 && ((RGE_Static_Object*)actor_08)->attribute_type_held_4c == t->resIn_14 && (int)actor_08->attribute_amount_held_44 > 0 && ((int)t->carryGfx_40))
        return ((int)t->carryGfx_40);
    return ((int)t->moveGfx_34);
}
#undef T547980_P4

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x547F20)
int TRIBE_Action_Off_Map_Trade::Value_547F20()
{
    RGE_Task* t = task_30;
    if (t->resIn_14 != -1 && t->resIn_14 == ((RGE_Static_Object*)actor_08)->attribute_type_held_4c && (int)actor_08->attribute_amount_held_44 > 0 && ((int)t->carryGfx_40))
        return ((int)t->carryGfx_40);
    return ((int)(RGE_Sprite*)actor_08->master_08->standing_graphic_18);
}
#undef T547980_P4

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x547F60)
int TRIBE_Action_Off_Map_Trade::MoveTo_547F60(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        U628D40Obj* u = (U628D40Obj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U628D40Obj*)target2_14 && state_0c == 8)
                return 1;
            SetTarget2_409B50((RGE_Action_Object*)o);
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    if (x > 2.0f && y > 2.0f) {
        RGE_Map* m = actor_08->owner_0c->world_8c->map_34;
        if (m->width - 2.0f > x && m->height - 2.0f > y) {
            SetState_4015F0(0xb);
            return 1;
        }
    }
    SetState_4015F0(4);
    return 1;
}
#undef T547980_P4

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
MATCH_FUNC(0x548060)
int TRIBE_Action_Off_Map_Trade::Work_548060(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == (U628D40Obj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U628D40Obj* u = (U628D40Obj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            SetTarget2_409B50((RGE_Action_Object*)o);
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((RGE_Action_Object*)o);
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
#undef T547980_P4

#ifndef MATCHED_NATIVE
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
// 0x548110 — set the +0x40 value (caller 0x5A5883 finds the unit's code-0x83
// action through 0x406180, then stores it).
MATCH_FUNC(0x548110)
void TRIBE_Action_Off_Map_Trade::SetInt_548110(int v)
{
    this->f40 = v;
}
#undef T547980_P4
