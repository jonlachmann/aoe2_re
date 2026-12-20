#include "C_vt628A9C.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td546350 {
public:
    void Other_546350();
};

// 0x5461F0 / 0x5462A0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628A9C, code 0x88; tell the unit's sound
// object 0x2DB/0x277.
#ifndef MATCHED_NATIVE
class T5461F0Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T5461F0Unit {
public:
    T5461F0Sound* Get_52BDA0();
};
class T5461F0Action {
public:
    T5461F0Action(int file, int unit, int a3);
    T5461F0Action(int unit, int a2);
    ~T5461F0Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    T5461F0Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
};
class C_vt628A9C_5461F0 : public T5461F0Action {
public:
    C_vt628A9C_5461F0(int file, int unit);
};
MATCH_FUNC(0x5461F0)
C_vt628A9C_5461F0::C_vt628A9C_5461F0(int file, int unit)
    : T5461F0Action(file, unit, 1)
{
    code_04 = 0x88;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}

#endif

MATCH_FUNC(0x546280)
C_vt628A9C* C_vt628A9C::D_546280(int flags)
{
    ((Td546350*)this)->Other_546350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
class C_vt628A9C_5462A0 : public T5461F0Action {
public:
    C_vt628A9C_5462A0(int unit, int type, int target);
};
MATCH_FUNC(0x5462A0)
C_vt628A9C_5462A0::C_vt628A9C_5462A0(int unit, int type, int target)
    : T5461F0Action(unit, 1)
{
    code_04 = 0x88;
    type_30 = type;
    if (target) {
        Hook_409AD0(target);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
    }
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}

// 0x546350 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628A9C_546350 : public T5461F0Action {
public:
    ~C_vt628A9C_546350();
};
MATCH_FUNC(0x546350)
C_vt628A9C_546350::~C_vt628A9C_546350()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

// 0x5463D0 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is type 0x68,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T5463D0Move {
public:
    T5463D0Move(C_vt61CE24* unit, C_vt61CE24* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x5463D0)
void C_vt628A9C::SetState_5463D0(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && ((TActMaster*)((C_vt61CE24*)target_10)->master_08)->id_10 == 0x68) {
            T5463D0Move* a = new T5463D0Move(actor_08, ((C_vt61CE24*)target_10), 0, Get_5477D0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            a->SetByte_409E10(1);
            ((TActList*)subActions_34)->Prepend_405F00(a);
            return;
        }
        SetState_4015F0(0xd);
    }
}
#endif

// 0x5464C0 — vtable +0x28 update: drop vanished/dead targets (+0x18/+0x1C ids,
// +0x10/+0x14), then state 4 waits out a negative +0x2C delay or follows the
// queued move (done -> 6, blocked -> retry in 0.5 s, failed -> 0xD); state 6
// spawns effect 0x11D on the target, plays the hit sound and sets the unit
// state from player +0x74 +0x1F4; 0xD stops the work sound (state 2, ret 3).
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T5464C0Fx {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40();
    virtual T5464C0Fx* Spawn_A4(int type, float x, float y, float z, int a5);   // +0xA4
    virtual void t00(); virtual void t01(); virtual void t02(); virtual void t03();
    virtual void t04(); virtual void t05(); virtual void t06(); virtual void t07();
    virtual void t08(); virtual void t09(); virtual void t10(); virtual void t11();
    virtual void t12(); virtual void t13();
    virtual void Attach_E0(void* t, int a2);                                  // +0xE0
};
class T5464C0Map { public: char pad_00[0x660]; C_cluster_51FB60* snd_660; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T5464C0Res { public: char pad_00[0x1f4]; int f1f4; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T5464C0Obj {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void Set_5C(int v);                                               // +0x5C
    virtual void u00(); virtual void u01(); virtual void u02(); virtual void u03();
    virtual void u04(); virtual void u05(); virtual void u06(); virtual void u07();
    virtual void u08(); virtual void u09(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31();
    virtual void u32(); virtual void u33(); virtual void u34(); virtual void u35();
    virtual void u36(); virtual void u37(); virtual void u38(); virtual void u39();
    virtual void u40(); virtual void u41(); virtual void u42(); virtual void u43();
    virtual void u44(); virtual void u45(); virtual void u46(); virtual void u47();
    virtual void u48(); virtual void u49(); virtual void u50(); virtual void u51();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6);  // +0x170
    int id_04;                    // +0x04
    C_vt621200* master_08;     // +0x08
    C_vt622368* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    char M_52C240(int* x, int* y);
};
MATCH_FUNC(0x5464C0)
char C_vt628A9C::Update_5464C0()
{
    if (targetId_18 != -1 && !((T5464C0Obj*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !((T5464C0Obj*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((C_vt61CE24*)target_10)->object_state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && target2_14->object_state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || ((TActMaster*)((C_vt61CE24*)target_10)->master_08)->id_10 != 0x68) {
            SetState_4015F0(0xd);
            break;
        }
        if (timer_2C < 0.0) {
            timer_2C += ((T5464C0Obj*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(4);
            }
        } else {
            switch (((TActList*)subActions_34)->Status_10()) {
            case 3:
            case 4:
                timer_2C = -0.5f;
                break;
            case 5:
                SetTarget_402960(0);
                SetState_4015F0(0xd);
                break;
            case 1:
            case 2:
                SetState_4015F0(6);
                break;
            }
        }
        break;
    case 6:
        if (target_10) {
            T5464C0Obj* u = (T5464C0Obj*)actor_08;
            T5464C0Fx* fx = (*((T5464C0Fx**)u->owner_0c->world_8c->players_4c))->Spawn_A4(0x11d, u->x_38, u->y_3c, u->z_40, 0);
            fx->Attach_E0(target_10, 0);
            int x, y;
            if (((T5464C0Obj*)actor_08)->M_52C240(&x, &y)) {
                C_cluster_51FB60* s = ((T5464C0Map*)((T5464C0Obj*)actor_08)->owner_0c->world_8c->sounds_3c)->snd_660;
                if (s)
                    s->Play_51FF10(1, x, y, -1, -1);
            }
            ((T5464C0Obj*)actor_08)->Set_5C(((T5464C0Res*)((T5464C0Obj*)actor_08)->owner_0c->masters_74)->f1f4);
        }
        break;
    case 1:
        return 1;
    case 13:
        ((T5464C0Obj*)actor_08)->Sound_170(((T5464C0Obj*)actor_08)->id_04, ((T5464C0Obj*)actor_08)->id_04, 0x1f9, 0x267, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x546720 — vtable +0x30/+0x34: only type-0x68 targets: aim at t (code 4),
// otherwise code 0xD and 0.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x546720)
int C_vt628A9C::Work_546720(C_vt61CE24* t, float x, float y, float z)
{
    if (t && ((TActMaster*)t->master_08)->id_10 == 0x68) {
        if (t == ((C_vt61CE24*)target_10))
            return 1;
        SetTarget_402960(t);
        SetState_4015F0(4);
        return 1;
    }
    SetState_4015F0(0xd);
    return 0;
}

MATCH_FUNC(0x547370)
void C_vt628A9C::Activate_547370(int unused)
{
    (void)unused;
    SetState_4015F0(4);
}
