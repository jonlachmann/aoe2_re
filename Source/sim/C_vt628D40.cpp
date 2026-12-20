// C_vt628D40 — see C_vt628D40.hpp.
#include "C_vt628D40.hpp"

// 0x547830 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628D40, code 0x83; reads +0x40 and +0x44.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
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
MATCH_FUNC(0x547830)
C_vt628D40_547830::C_vt628D40_547830(int file, int unit)
    : T547830Action(file, unit, 1)
{
    code_04 = 0x83;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &f44, 4);
}
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x5478B0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628D40f;
MATCH_FUNC(0x5478B0)
C_vt628D40* C_vt628D40::Init_5478B0(int a1, S589AF0* a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)a2;
    *(void**)this = &g_vt_628D40f;
    this->actionType_04 = 0x83;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    this->f40 = -1;
    return this;
}

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
// 0x547900 — helper then two subobject appends at +0x40 and +0x44.
MATCH_FUNC(0x547900)
void C_vt628D40::Save_547900(int a1)
{
    ((Ta4098D0*)this)->Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x547930 — vtable +0x1C: put the unit on task 9 (unless 9 or 3), then
// code 8 (with a +0x14 object) / 2 when a, else 3.
#include "sim/TActionView.hpp"
struct U547930 { char pad_00[0x44]; int f44; char pad_48[0x4c - 0x48]; short task_4c; };
MATCH_FUNC(0x547930)
void C_vt628D40::Activate_547930(char a)
{
    short t = ((U547930*)actor_08)->task_4c;
    if (t != 9 && t != 3) {
        ((U547930*)actor_08)->task_4c = 9;
        ((U547930*)actor_08)->f44 = 0;
    }
    if (a) {
        if (*(int*)((char*)this + 0x14))
            SetState_4015F0(8);
        else
            SetState_4015F0(2);
    } else
        SetState_4015F0(3);
}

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
class C_vt627094;
class T547980Map { public: C_vt627094* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, C_vt627094* u); };
class T547980Player {
public:
    T547980_P4(p0) T547980_P4(p1) T547980_P4(p2) T547980_P4(p3) T547980_P4(p4) T547980_P4(p5)
    T547980_P4(p6)
    virtual void px0(); virtual void px1();
    virtual void Drop_78(int kind, float amount, int a3);    // +0x78
    char pad_04[0x78 - 4];
    T547980Map* map_78;           // +0x78
    int Find_5A5400(C_vt61CE24* u);
    int Time_5A54A0(int id);
    void M_5A5490(C_vt61CE24* u, int id);
    void Apply_5A56C0(int id, C_vt61CE24* u);
};
class T547980Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x108 - 0x12];
    short drop_108;               // +0x108
    short f10a;                   // +0x10A
};
#include "sim/C_vt627094.hpp"   // folded: T547980Obj
class T547980Move {
public:
    T547980Move(C_vt61CE24* unit, C_vt627094* target, float range, int a4);   // 0x407460 move to an object (any object)
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T547980Move3 {
public:
    T547980Move3(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x547980)
void C_vt628D40::SetState_547980(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((C_vt627094*)actor_08)->M_407BF0(((C_vt627094*)actor_08)->id_04, ((C_vt627094*)actor_08)->id_04, 0x202, 0x267, 0, 0);
        ((C_vt627094*)actor_08)->SetGraphic_52A380(Value_547F20());
        return;
    case 2:
        ((C_vt627094*)actor_08)->SetGraphic_52A380(Value_547F20());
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
        ((TActList*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (f40 >= 0 && (((C_vt627094*)actor_08)->attribute_type_held_4c != 9 || ((C_vt627094*)actor_08)->attribute_amount_held_44 < 1.0f)) {
            SetState_4015F0(8);
            return;
        }
        T547980Move3* a = new T547980Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, Value_547EF0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        ((TActList*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 6:
        if (((C_vt627094*)actor_08)->attribute_type_held_4c == 3) {
            SetState_4015F0(8);
            return;
        }
        ((C_vt627094*)actor_08)->SetGraphic_52A380(Value_547EF0());
        if (f40 < 0) {
            f44 = ((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->Find_5A5400(actor_08);
            if (f44 < 0) {
                SetState_4015F0(3);
                return;
            }
            timer_2C = (float)((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->Time_5A54A0(f44);
            float j = ((float)rand() * timer_2C) * g_61e0d4 * g_61cca0;
            timer_2C = j + timer_2C;
        } else
            timer_2C = (float)((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->Time_5A54A0(f40);
        targetX_20 = ((C_vt627094*)actor_08)->world_x_38;
        targetY_24 = ((C_vt627094*)actor_08)->world_y_3c;
        targetZ_28 = ((C_vt627094*)actor_08)->world_z_40;
        ((C_vt627094*)actor_08)->Unplace_34();
        return;
    case 100:
        if (f40 < 0)
            ((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->M_5A5490(actor_08, f44);
        else
            ((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->Apply_5A56C0(f40, actor_08);
        ((C_vt627094*)actor_08)->SetLocation_48CF00(targetX_20, targetY_24, targetZ_28);
        SetState_4015F0(8);
        return;
    case 8: {
        if (!target2_14 || ((T547980Master*)target2_14->master_08)->id_10 != ((T547980Master*)((C_vt627094*)actor_08)->master_08)->drop_108) {
            C_vt627094* u = (C_vt627094*)actor_08;
            short d = ((T547980Master*)u->master_08)->drop_108;
            if (d != -1)
                SetTarget2_409B50((C_vt61CE24*)((T547980Player*)u->owner_0c)->map_78->NearestReachable_49A6F0(d, ((T547980Master*)u->master_08)->f10a, u->world_x_38, u->world_y_3c, 1, 2, u));
            else
                SetTarget2_409B50(0);
        }
        if (target2_14) {
            T547980Move* a = new T547980Move(actor_08, target2_14, 0, Value_547EF0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            ((TActList*)subActions_34)->Prepend_405F00(a);
            a->SetByte_409E10(1);
            return;
        }
        ((C_vt627094*)actor_08)->M_407BF0(((C_vt627094*)actor_08)->id_04, ((C_vt627094*)actor_08)->id_04, 0x203, 0x267, 0, 0);
        SetState_4015F0(2);
        return;
    }
    case 101:
        if (((C_vt627094*)actor_08)->attribute_type_held_4c == 3) {
            ((T547980Player*)((C_vt627094*)actor_08)->owner_0c)->Drop_78(3, ((C_vt627094*)actor_08)->attribute_amount_held_44, 1);
            ((C_vt627094*)actor_08)->attribute_amount_held_44 = 0;
        }
        ((C_vt627094*)actor_08)->attribute_type_held_4c = 9;
        return;
    }
}
#endif

MATCH_FUNC(0x547EF0)
int C_vt628D40::Value_547EF0()
{
    S589AF0* t = (S589AF0*)task_30;
    if (t->resIn_14 != -1 && ((T628D40Unit*)actor_08)->kind_4c == t->resIn_14 && (int)((T628D40Unit*)actor_08)->amount_44 > 0 && ((int)t->carryGfx_40))
        return ((int)t->carryGfx_40);
    return ((int)t->moveGfx_34);
}

MATCH_FUNC(0x547F20)
int C_vt628D40::Value_547F20()
{
    S589AF0* t = (S589AF0*)task_30;
    if (t->resIn_14 != -1 && t->resIn_14 == ((T628D40Unit*)actor_08)->kind_4c && (int)((T628D40Unit*)actor_08)->amount_44 > 0 && ((int)t->carryGfx_40))
        return ((int)t->carryGfx_40);
    return ((int)(C_cluster_525610*)((T628D40Unit*)actor_08)->master_08->standing_graphic_18);
}

// 0x547F60 / 0x548060 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58),
// else move to the point (code 0xB inside the map border) / work it (4).
class U628D40Map { public: char pad_00[8]; int w_08; int h_0c; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class U628D40Player { public: char pad_00[0x8c]; C_vt62D238* world_8c; };
class U628D40Master { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U628D40Obj {
public:
    char pad_00[8];
    U628D40Master* master_08;     // +0x08
    U628D40Player* player_0c;     // +0x0C
};
MATCH_FUNC(0x547F60)
int C_vt628D40::MoveTo_547F60(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        U628D40Obj* u = (U628D40Obj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U628D40Obj*)target2_14 && state_0c == 8)
                return 1;
            SetTarget2_409B50((C_vt61CE24*)o);
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    if (x > 2.0f && y > 2.0f) {
        U628D40Map* m = ((U628D40Map*)((U628D40Obj*)actor_08)->player_0c->world_8c->map_34);
        if (m->w_08 - 2.0f > x && m->h_0c - 2.0f > y) {
            SetState_4015F0(0xb);
            return 1;
        }
    }
    SetState_4015F0(4);
    return 1;
}

MATCH_FUNC(0x548060)
int C_vt628D40::Work_548060(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == (U628D40Obj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U628D40Obj* u = (U628D40Obj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            SetTarget2_409B50((C_vt61CE24*)o);
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((C_vt61CE24*)o);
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

// 0x548110 — set the +0x40 value (caller 0x5A5883 finds the unit's code-0x83
// action through 0x406180, then stores it).
MATCH_FUNC(0x548110)
void C_vt628D40::SetInt_548110(int v)
{
    this->f40 = v;
}
