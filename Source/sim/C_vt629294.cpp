#include "C_vt629294.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#endif


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54c110 {
public:
    void Other_54c110();
};
MATCH_FUNC(0x54C040)
C_vt629294* C_vt629294::D_54C040(int flags)
{
    ((Td54c110*)this)->Other_54c110();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x54BF70 / 0x54C060 — ctors (saved game / unit, target, x, y, a5):
// base action 0x4095A0 / 0x409600, vptr 0x629294, code 0x7D.
// Kept after the 0x54C040 dtor: as the first function in the TU, 0x54BF70
// gets its own EH epilogue in the >= 10.27 read branch (any emitted function
// before it gives the original's shared exit).
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54C060Master { public: char pad_000[0x1fa]; short id_1fa; };
class T54C060Type { public: char pad_000[0x134]; int f134; };
class T54C060Player { public: char pad_00[0x74]; T54C060Type** types_74; };
class T54C060Unit {
public:
    char pad_00[8];
    T54C060Master* master_08;     // +0x08
    T54C060Player* owner_0c;      // +0x0C
};
class T54BF70Action {
public:
    T54BF70Action(T54C060Unit* unit, int a2);
    T54BF70Action(int file, int unit, int a3);
    ~T54BF70Action();
    virtual void V0();
    void SetTarget_409AD0(void* obj);
    short code_04;                // +0x04
    short pad_06;
    T54C060Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    int x_20;                     // +0x20
    int y_24;                     // +0x24
    char pad_28[4];
    int f2c;                      // +0x2C
    char pad_30[0x40 - 0x30];
};
class C_vt629294_54BF70 : public T54BF70Action {
public:
    C_vt629294_54BF70(int file, int unit);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
};
class C_vt629294_54C060 : public T54BF70Action {
public:
    C_vt629294_54C060(T54C060Unit* unit, void* obj, int x, int y, int a5);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
};
MATCH_FUNC(0x54BF70)
C_vt629294_54BF70::C_vt629294_54BF70(int file, int unit)
    : T54BF70Action(file, unit, 1)
{
    code_04 = 0x7d;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &b44, 1);
    if (g_6611fc >= 9.4f)
        sub_4BE980(file, &f48, 4);
    else
        f48 = 0;
    if (g_6611fc >= 10.27f)
        sub_4BE980(file, &f2c, 4);
    else
        f2c = 0;
}

MATCH_FUNC(0x54C060)
C_vt629294_54C060::C_vt629294_54C060(T54C060Unit* unit, void* obj, int x, int y, int a5)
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
        short id = unit_08->master_08->id_1fa;
        if (id != -1) {
            T54C060Type* t = unit_08->owner_0c->types_74[id];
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
    C_vt62D238* w = g_6645c4->field_41c;
    if (!w->game_state_29 && b44 == 1) {
        T54C060Unit* u = unit_08;
        short id = u->master_08->id_1fa;
        if (id != -1) {
            T54C060Type* t = u->owner_0c->types_74[id];
            if (t) {
                b44 = 0;
                ((C_vt61CE24*)u)->M_408010((int)t);
            }
        }
    }
}
#endif

// 0x54C1A0 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 (1) /
// +0x48 / +0x2C.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt629294_54C1A0 : public TActView {
public:
    int f40;                      // +0x40
    unsigned char f44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
    void Save_54C1A0(int file);
};
MATCH_FUNC(0x54C1A0)
void C_vt629294_54C1A0::Save_54C1A0(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 1);
    sub_4BEBD0(file, &f48, 4);
    sub_4BEBD0(file, (char*)this + 0x2c, 4);
}

MATCH_FUNC(0x54C1F0)
void C_vt629294::M_54C1F0(unsigned char v)
{
    if (v != 0)
        Vat_5C(0xb);
}

// 0x54C210 — vtable +0x5C: store the state; 11 queues a 0x44 move to the
// target (0x407460) or to the goal point (0x4073F0), range +0x48, on the +0x34
// list; 6 hands the master's pending object type (+0x1FA) to the unit (slot
// +0x5C, keeping the +0x130 stack position) and sets the task (+0x1BC).
// State 0xD when either cannot be done.
#ifndef MATCHED_NATIVE
class T54C210List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T54C210Stack { public: int M_406020(); void M_406060(int a); };
class T54C210Master {
public:
    char pad_000[0xc8];
    int f_c8;                     // +0xC8
    char pad_0cc[0x1bc - 0xcc];
    int task_1bc;                 // +0x1BC
    char pad_1c0[0x1fa - 0x1c0];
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
    char pad_10[0x130 - 0x10];
    T54C210Stack* stack_130;      // +0x130
};
class T54C210Move {
public:
    T54C210Move(T54C210Unit* unit, T54C210Unit* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T54C210Move3 {
public:
    T54C210Move3(T54C210Unit* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt629294_54C210 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T54C210Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T54C210Unit* target_10;       // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    char pad_28[4];
    int f2c;                      // +0x2C
    char pad_30[4];
    T54C210List* actions_34;      // +0x34
    char pad_38[0x44 - 0x38];
    unsigned char b44;            // +0x44
    char pad_45[3];
    float range_48;               // +0x48
    void SetState_54C210(unsigned char s);
};
MATCH_FUNC(0x54C210)
void C_vt629294_54C210::SetState_54C210(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 11: {
        T54C210Move* a;
        if (target_10)
            a = new T54C210Move(unit_08, target_10, range_48, unit_08->master_08->f_c8);
        else
            a = (T54C210Move*)new T54C210Move3(unit_08, x_20, y_24, 0, range_48, unit_08->master_08->f_c8);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 6: {
        T54C210Unit* u = unit_08;
        short id = u->master_08->id_1fa;
        if (id == -1) {
            SetState_5C(0xd);
            return;
        }
        void* t = u->owner_0c->types_74[id];
        if (!t) {
            SetState_5C(0xd);
            return;
        }
        int r = u->stack_130->M_406020();
        unit_08->SetType_5C(t);
        unit_08->stack_130->M_406060(r);
        unit_08->SetTask_40(unit_08->master_08->task_1bc);
        f2c = 0;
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
class T54C3D0List {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned char State_10();
};
class T54C3D0World {
public:
    char pad_00[0xa8];
    float dt_a8;                  // +0xA8
    struct T54C3D0Unit* GetObject_5EA420(int id);
};
class T54C3D0Player {
public:
    char pad_00[0x74];
    struct T54C3D0Type** types_74; // +0x74
    char pad_78[0x8c - 0x78];
    T54C3D0World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T54C3D0Master {
public:
    char pad_000[0x18];
    int task_18;                  // +0x18
    char pad_01c[0x104 - 0x1c];
    float rate_104;               // +0x104
    char pad_108[0x17e - 0x108];
    short time_17e;               // +0x17E
    char pad_180[0x1d0 - 0x180];
    short ids_1d0[4];             // +0x1D0
    float dx_1d8[4];              // +0x1D8
    float dy_1e8[4];              // +0x1E8
};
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
    T54C3D0Master* master_08;     // +0x08
    T54C3D0Player* owner_0c;      // +0x0C
    char pad_10[0x30 - 0x10];
    int f30;                      // +0x30
    char pad_34[4];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char state_48;       // +0x48
    char pad_49[0x1c4 - 0x49];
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
    virtual T54C3D0Unit* Make_1C(T54C3D0Player* pl, float x, float y, float z); // +0x1C
};
class C_vt629294_54C3D0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T54C3D0Unit* t);                // +0x54
    virtual void s22();
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T54C3D0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T54C3D0Unit* target_10;       // +0x10
    char pad_14[4];
    int target_id_18;             // +0x18
    char pad_1c[4];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    char pad_28[4];
    float timer_2c;               // +0x2C
    char pad_30[4];
    T54C3D0List* actions_34;      // +0x34
    char pad_38[0x44 - 0x38];
    unsigned char b44;            // +0x44
    char pad_45[3];
    float range_48;               // +0x48
    unsigned char Update_54C3D0();
};
MATCH_FUNC(0x54C3D0)
unsigned char C_vt629294_54C3D0::Update_54C3D0()
{
    if (target_10 && target_id_18 == -1)
        target_10 = 0;
    if (target_id_18 != -1) {
        if (!unit_08->owner_0c->world_8c->GetObject_5EA420(target_id_18)
            || (target_10 && target_10->state_48 >= 3))
            SetTarget_54(0);
    }
    switch (state_0c) {
    case 11: {
        unsigned char r = actions_34->State_10();
        switch (r) {
        case 4:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 1:
        case 2:
            SetState_5C(6);
            break;
        case 0:
        case 3:
            if (target_10) {
                if (unit_08->Dist_52B460(target_10) <= range_48) {
                    SetState_5C(6);
                    return 0;
                }
            } else if (r == 3 || unit_08->Dist_52B510(x_20, y_24, 0) <= range_48) {
                SetState_5C(6);
                return 0;
            }
            if (r == 3)
                SetState_5C(0xd);
            break;
        }
        break;
    }
    case 6: {
        float d;
        if (g_6645c4->field_9DC)
            d = 1000.0f;
        else
            d = unit_08->owner_0c->world_8c->dt_a8 * unit_08->master_08->rate_104;
        timer_2c += d;
        if (timer_2c < (float)unit_08->master_08->time_17e)
            break;
        unit_08->SetTask_40(unit_08->master_08->task_18);
        T54C3D0Master* m = unit_08->master_08;
        for (int i = 0; i < 4; i++) {
            if (m->ids_1d0[i] != -1) {
                T54C3D0Unit* u = unit_08;
                unit_08->subs_1c8[i] = u->owner_0c->types_74[m->ids_1d0[i]]->Make_1C(u->owner_0c,
                    u->x_38 + m->dx_1d8[i], m->dy_1e8[i] + u->y_3c, u->z_40);
                if (unit_08->subs_1c8[i]) {
                    unit_08->subs_1c8[i]->parent_1c4 = unit_08;
                    unit_08->subs_1c8[i]->f30 = unit_08->f30;
                }
            }
        }
        b44 = 2;
        SetState_5C(1);
        if (target_10) {
            T54C3D0Snd* snd = unit_08->Get_52BDA0();
            snd->Play_10(unit_08->owner_0c->id_9c, 0x2bc, target_10->id_04, target_10->owner_0c->id_9c,
                         target_10->x_38, target_10->y_3c, target_10->y_3c, unit_08->Vol_128(), 0, 0, 0x32);
        }
        return 1;
    }
    case 1:
    case 13:
        return 1;
    }
    return 0;
}
#endif
