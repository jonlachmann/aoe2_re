// C_vt629374 — vtable class 0x629374 (unit action, code 0x86). This TU carries
// the two constructors and the 0x54C720 scalar deleting dtor.
#include "Function.hpp"
#include "C_vt629374.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x54C6B0 / 0x54C740 — ctors (saved game / unit, a2): base action 0x4095A0 /
// 0x409600, vptr 0x629374, code 0x86, +0x40 dword. The unit ctor resets two
// ids (0x2DB, 0x277) on the unit's 0x52BDA0 object when it has one.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T54C740Obj {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T54C740Unit {
public:
    T54C740Obj* Get_52BDA0();
};
class T54C6B0Action {
public:
    T54C6B0Action(T54C740Unit* unit, int a2);
    T54C6B0Action(int file, int unit, int a3);
    ~T54C6B0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T54C740Unit* unit_08;         // +0x08
    char pad_0c[0x40 - 0x0c];
};
class C_vt629374_54C6B0 : public T54C6B0Action {
public:
    C_vt629374_54C6B0(int file, int unit);
    int f40;                      // +0x40
};
class C_vt629374_54C740 : public T54C6B0Action {
public:
    C_vt629374_54C740(T54C740Unit* unit, int a2);
    int f40;                      // +0x40
};
MATCH_FUNC(0x54C6B0)
C_vt629374_54C6B0::C_vt629374_54C6B0(int file, int unit)
    : T54C6B0Action(file, unit, 1)
{
    code_04 = 0x86;
    sub_4BE980(file, &f40, 4);
}
#endif

// 0x54C720 — scalar deleting destructor (vtable slot 0): the 0x54C7D0 dtor,
// then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td54c7d0 {
public:
    void Other_54c7d0();
};
MATCH_FUNC(0x54C720)
C_vt629374* C_vt629374::D_54C720(int flags)
{
    ((Td54c7d0*)this)->Other_54c7d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54C740)
C_vt629374_54C740::C_vt629374_54C740(T54C740Unit* unit, int a2)
    : T54C6B0Action(unit, 1), f40(a2)
{
    code_04 = 0x86;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}

// 0x54C7D0 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt629374_54C7D0 : public T54C6B0Action {
public:
    ~C_vt629374_54C7D0();
};
MATCH_FUNC(0x54C7D0)
C_vt629374_54C7D0::~C_vt629374_54C7D0()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}

// 0x54C850 — vtable +0x5C: store the state; 3 picks a target near the unit
// (player +0x78 map, 0x49A920 kind 0x6D) -> 4, else 2; 2 idles and clears the
// targets and goal; 11 / 4 queue a 0x44 move to the goal point (0x4073F0) /
// to the target (0x407460, goal = target position) on the +0x34 list (state
// 0xD when it cannot be built); 1 and 13 set the master's task.
class T54C850Map { public: struct T54C850Unit* M_49A920(int a1, float x, float y, int a4, int a5, struct T54C850Unit* u); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
struct T54C850Unit {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void SetTask_40(int task);                        // +0x40
    int id_04;
    C_vt621200* master_08;     // +0x08
    C_vt622368* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
class T54C850Move {
public:
    T54C850Move(T54C850Unit* unit, T54C850Unit* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T54C850Move3 {
public:
    T54C850Move3(T54C850Unit* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x54C850)
void C_vt629374::SetState_54C850(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        SetTarget_402960((C_vt61CE24*)((T54C850Map*)((T54C850Unit*)actor_08)->owner_0c->list_78)->M_49A920(0x6d, ((T54C850Unit*)actor_08)->x_38, ((T54C850Unit*)actor_08)->y_3c, 1, 2, ((T54C850Unit*)actor_08)));
        if (target_10) {
            SetState_4015F0(4);
            return;
        }
        SetState_4015F0(2);
        return;
    case 2:
        ((T54C850Unit*)actor_08)->SetTask_40(((int)((T54C850Unit*)actor_08)->master_08->standing_graphic_18));
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 11: {
        T54C850Move3* a = new T54C850Move3(((T54C850Unit*)actor_08), targetX_20, targetY_24, targetZ_28, 0, 0);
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
            targetX_20 = ((C_vt61CE24*)target_10)->world_x_38;
            targetY_24 = ((C_vt61CE24*)target_10)->world_y_3c;
            targetZ_28 = ((C_vt61CE24*)target_10)->world_z_40;
        }
        T54C850Move* a = new T54C850Move(((T54C850Unit*)actor_08), (T54C850Unit*)target_10, 0, 0);
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        ((TActList*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 1:
    case 13:
        ((T54C850Unit*)actor_08)->SetTask_40(((int)((T54C850Unit*)actor_08)->master_08->standing_graphic_18));
        return;
    }
}

// 0x54CAB0 (vtable 0x629374 slot +0x28) — action update twin of C_vt61C71C::Update_403250:
// drop vanished field_18/field_1c targets, then per state 1/4/6/11/13. State 4/11 poll the
// +0x34 list's slot +0x10 and sub-switch; state 6 clears a null target, asks field_10's
// slot +0xDC, flags the unit (+0x180 = 5), hands the target to the unit's slot +0xE0,
// sets state 1 and then passes the owner's +0x74 table[f40] to unit slot +0x5C.
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
class L54CAB0 {
public:
    virtual void l_0(); virtual void l_1(); virtual void l_2(); virtual void l_3();
    virtual unsigned char Poll_10();      // +0x10
};
class T54CAB0Target {
public:
    V8(t, 0) V8(t, 1) V8(t, 2) V8(t, 3) V8(t, 4) V8(t, 5)
    virtual void t_48(); virtual void t_49(); virtual void t_50(); virtual void t_51();
    virtual void t_52(); virtual void t_53(); virtual void t_54();
    virtual char V_DC();                  // +0xDC
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class U54CAB0 {
public:
    V8(u, 0) V8(u, 1)
    virtual void u_16(); virtual void u_17(); virtual void u_18(); virtual void u_19();
    virtual void u_20(); virtual void u_21(); virtual void u_22();
    virtual void SetType_408010(int v);         // +0x5C 0x408010
    V8(u, 3) V8(u, 4) V8(u, 5) V8(u, 6)
    virtual void M_52AE50(T54CAB0Target* t, unsigned char a2);  // +0xE0 0x52AE50 (ret 8)
    int id_04;                            // +0x04
    char pad_08[4];
    C_vt622368* owner_0c;                    // +0x0C
    char pad_10[0x180 - 0x10];
    int field_180;                        // +0x180
};
class A54CAB0 {
public:
    V8(a, 0) V8(a, 1)
    virtual void a_16(); virtual void a_17(); virtual void a_18(); virtual void a_19();
    virtual void a_20();
    virtual void V_54(int a);             // +0x54 0x409AD0
    virtual void V_58(T54CAB0Target* t);  // +0x58 0x409B50
    virtual void SetState_5C(unsigned char st);  // +0x5C 0x54C850
    char pad_04[4];
    U54CAB0* unit_08;                     // +0x08
    unsigned char state_0c;               // +0x0C
    char pad_0d[3];
    T54CAB0Target* target_10;             // +0x10
    char pad_14[0x18 - 0x14];
    int target_id_18;                     // +0x18
    int field_1c;                         // +0x1C
    char pad_20[0x34 - 0x20];
    L54CAB0* list_34;                     // +0x34
    char pad_38[0x40 - 0x38];
    int field_40;                         // +0x40
};
#undef V8
// Inner switches use `break` so the end block sits after the first
// SetState(3) like the original (case 11: 4 -> 0xB, 1/2/3/5 -> 3; case 4:
// 4/5 -> 0xB, 3 -> 3, 1/2 -> 6). Case 4's arm 3 must come before 1/2 in the
// source: it is cross-jumped away but still makes its round-robin register
// pick, which gives SetState(6) its eax vptr load.
MATCH_FUNC(0x54CAB0)
char C_vt629374::Update_54CAB0()
{
    A54CAB0* self = (A54CAB0*)this;
    if (self->target_id_18 != -1) {
        T54CAB0Target* u = ((T54CAB0Target*)self->unit_08->owner_0c->world_8c->GetObject_5EA420(self->target_id_18));
        if (u == 0) {
            self->V_54((int)u);
            if (self->state_0c != 2) {
                self->SetState_5C(3);
                return 0;
            }
        }
    }
    if (self->field_1c != -1 && !self->unit_08->owner_0c->world_8c->GetObject_5EA420(self->field_1c))
        self->V_58(0);
    switch (self->state_0c) {
    case 11: {
        unsigned char r = self->list_34->Poll_10();
        switch (r) {
        case 4:
            self->V_54(0);
            self->SetState_5C(0xb);
            break;
        case 1:
        case 2:
        case 5:
            self->SetState_5C(3);
            break;
        case 3:
            self->SetState_5C(3);
            break;
        }
        break;
    }
    case 4: {
        unsigned char r = self->list_34->Poll_10();
        switch (r) {
        case 4:
        case 5:
            self->V_54(0);
            self->SetState_5C(0xb);
            break;
        case 3:
            self->SetState_5C(3);
            break;
        case 1:
        case 2:
            self->SetState_5C(6);
            break;
        }
        break;
    }
    case 6: {
        if (self->target_10 == 0) {
            self->SetState_5C(3);
            break;
        }
        if (!self->target_10->V_DC())
            break;
        self->unit_08->field_180 = 5;
        self->unit_08->M_52AE50(self->target_10, 0);
        self->SetState_5C(1);
        self->unit_08->SetType_408010(((int*)self->unit_08->owner_0c->masters_74)[self->field_40]);
        return 1;
    }
    case 1:
        return 1;
    case 13:
        self->SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif
