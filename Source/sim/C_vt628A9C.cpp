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
    void M_412BE0(int id);
    void M_412BF0(int id);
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
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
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
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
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
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

// 0x5463D0 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is type 0x68,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T5463D0List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T5463D0Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T5463D0Obj { public: char pad_00[8]; T5463D0Master* master_08; };
class T5463D0Move {
public:
    T5463D0Move(T5463D0Obj* unit, T5463D0Obj* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt628A9C_5463D0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetState_5C(unsigned char s);                  // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T5463D0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5463D0Obj* target_10;        // +0x10
    char pad_14[0x34 - 0x14];
    T5463D0List* actions_34;      // +0x34
    int Get_5477D0();
    void SetState_5463D0(unsigned char s);
};
MATCH_FUNC(0x5463D0)
void C_vt628A9C_5463D0::SetState_5463D0(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && target_10->master_08->id_10 == 0x68) {
            T5463D0Move* a = new T5463D0Move(unit_08, target_10, 0, Get_5477D0());
            if (!a) {
                SetState_5C(0xd);
                return;
            }
            a->SetByte_409E10(1);
            actions_34->M_405F00(a);
            return;
        }
        SetState_5C(0xd);
    }
}
#endif

// 0x5464C0 — vtable +0x28 update: drop vanished/dead targets (+0x18/+0x1C ids,
// +0x10/+0x14), then state 4 waits out a negative +0x2C delay or follows the
// queued move (done -> 6, blocked -> retry in 0.5 s, failed -> 0xD); state 6
// spawns effect 0x11D on the target, plays the hit sound and sets the unit
// state from player +0x74 +0x1F4; 0xD stops the work sound (state 2, ret 3).
#ifndef MATCHED_NATIVE
class T5464C0Snd { public: void Play_51FF10(int a, int b, int c, int d, int e); };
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
class T5464C0Map { public: char pad_00[0x660]; T5464C0Snd* snd_660; };
class T5464C0World {
public:
    char pad_00[0x3c];
    T5464C0Map* map_3c;           // +0x3C
    char pad_40[0x4c - 0x40];
    T5464C0Fx** fx_4c;            // +0x4C
    char pad_50[0xa8 - 0x50];
    float dt_a8;                  // +0xA8
    void* Get_5EA420(int id);
};
class T5464C0Res { public: char pad_00[0x1f4]; int f1f4; };
class T5464C0Player {
public:
    char pad_00[0x74];
    T5464C0Res* res_74;           // +0x74
    char pad_78[0x8c - 0x78];
    T5464C0World* world_8c;       // +0x8C
};
class T5464C0Master { public: char pad_00[0x10]; short id_10; };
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
    T5464C0Master* master_08;     // +0x08
    T5464C0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    char M_52C240(int* x, int* y);
};
class T5464C0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                               // +0x10
};
class C_vt628A9C_5464C0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T5464C0Obj* t);                        // +0x54
    virtual void SetTarget2_58(T5464C0Obj* t);                       // +0x58
    virtual void SetState_5C(int s);                                 // +0x5C
    int pad_04;
    T5464C0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5464C0Obj* target_10;        // +0x10
    T5464C0Obj* target2_14;       // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    char pad_30[0x34 - 0x30];
    T5464C0List* actions_34;      // +0x34
    char Update_5464C0();
};
MATCH_FUNC(0x5464C0)
char C_vt628A9C_5464C0::Update_5464C0()
{
    if (target_id_18 != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(target_id_18))
        SetTarget_54(0);
    if (target2_id_1c != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || target_10->master_08->id_10 != 0x68) {
            SetState_5C(0xd);
            break;
        }
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetState_5C(4);
            }
        } else {
            switch (actions_34->Status_10()) {
            case 3:
            case 4:
                timer_2c = -0.5f;
                break;
            case 5:
                SetTarget_54(0);
                SetState_5C(0xd);
                break;
            case 1:
            case 2:
                SetState_5C(6);
                break;
            }
        }
        break;
    case 6:
        if (target_10) {
            T5464C0Obj* u = unit_08;
            T5464C0Fx* fx = (*u->owner_0c->world_8c->fx_4c)->Spawn_A4(0x11d, u->x_38, u->y_3c, u->z_40, 0);
            fx->Attach_E0(target_10, 0);
            int x, y;
            if (unit_08->M_52C240(&x, &y)) {
                T5464C0Snd* s = unit_08->owner_0c->world_8c->map_3c->snd_660;
                if (s)
                    s->Play_51FF10(1, x, y, -1, -1);
            }
            unit_08->Set_5C(unit_08->owner_0c->res_74->f1f4);
        }
        break;
    case 1:
        return 1;
    case 13:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x546720 — vtable +0x30/+0x34: only type-0x68 targets: aim at t (code 4),
// otherwise code 0xD and 0.
#include "sim/TActionView.hpp"
class C_vt628A9C_546720 : public TActView {
public:
    int M_546720(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x546720)
int C_vt628A9C_546720::M_546720(TActUnit* t, float x, float y, float z)
{
    if (t && t->master_08->id_10 == 0x68) {
        if (t == target_10)
            return 1;
        SetTarget_54(t);
        SetCode_5C(4);
        return 1;
    }
    SetCode_5C(0xd);
    return 0;
}

MATCH_FUNC(0x547370)
void C_vt628A9C::M_547370(int unused)
{
    (void)unused;
    Vat_5C(4);
}
