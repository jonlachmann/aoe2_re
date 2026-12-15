// C_vt62819C — unit action, code 0x65 (vtable 0x62819C): scalar deleting
// dtor, the two ctors, the +0x40 save hook, slot +0x1C, the live-target
// getter and slot +0x54 (0x53D8E0..0x53E7E0).
#include "Function.hpp"
#include "C_vt62819C.hpp"
#include "globals.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x53D850 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x62819C, code 0x65; +0x40 is read from 10.47 saves on, else 0.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T53D850Action {
public:
    T53D850Action(int file, int unit, int a3);
    ~T53D850Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
};
class C_vt62819C_53D850 : public T53D850Action {
public:
    C_vt62819C_53D850(int file, int unit);
    int f40;                      // +0x40
};
MATCH_FUNC(0x53D850)
C_vt62819C_53D850::C_vt62819C_53D850(int file, int unit)
    : T53D850Action(file, unit, 1)
{
    code_04 = 0x65;
    if (g_6611fc >= 10.47f)
        sub_4BE980(file, &f40, 4);
    else
        f40 = 0;
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td53d9f0 {
public:
    void Other_53d9f0();
};
MATCH_FUNC(0x53D8E0)
C_vt62819C* C_vt62819C::D_53D8E0(int flags)
{
    ((Td53d9f0*)this)->Other_53d9f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- batch 18 (u1): 0x62819C action (type 0x65) ----
#ifndef MATCHED_NATIVE
class T53D900Owner { public: char pad_00[0x9c]; int id_9c; };
class T53D900Unit {
public:
    char pad_00[0x0c];
    T53D900Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
// Two distinct declared names for the same +0x5C slot keep the two code-3
// call sites separate (VC6 merges identical indirect calls otherwise).
#define DECL24(p) virtual void p##00(); virtual void p##01(); virtual void p##02(); virtual void p##03(); \
    virtual void p##04(); virtual void p##05(); virtual void p##06(); virtual void p##07(); virtual void p##08(); \
    virtual void p##09(); virtual void p##10(); virtual void p##11(); virtual void p##12(); virtual void p##13(); \
    virtual void p##14(); virtual void p##15(); virtual void p##16(); virtual void p##17(); virtual void p##18(); \
    virtual void p##19(); virtual void p##20(); virtual void p##21(); virtual void p##22(); virtual void p##23(int code);
class T53DACallA { public: DECL24(A) };
class T53DACallB { public: DECL24(B) };

class B53D900Action {
public:
    B53D900Action(void* unit, int a2);
    ~B53D900Action();
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23(int code);   // +0x5C
    short code_04;                // +0x04
    short pad_06;
    void* unit_08;                // +0x08
    char pad_0c[4];               // +0x0C
    void* target_10;              // +0x10
    char pad_14[0x4];             // +0x14
    int target_id_18;             // +0x18
    char pad_1c[4];               // +0x1C
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    void* type_30;                // +0x30
    char pad_34[0x40 - 0x34];
    int f40;                      // +0x40
    void M_409AD0(T53D900Unit* t);
};
// 0x53D900 — ctor (unit, type, target): base action 0x409600(unit, 1),
// vptr 0x62819C, code 0x65; aims at a same-owner target's position.
class C_vt62819C_53D900 : public B53D900Action {
public:
    C_vt62819C_53D900(T53D900Unit* unit, void* type, T53D900Unit* target);
    void SetTarget_53E7E0(T53D900Unit* t);
    void Slot_53DA90(char a1);
};
MATCH_FUNC(0x53D900)
C_vt62819C_53D900::C_vt62819C_53D900(T53D900Unit* unit, void* type, T53D900Unit* target)
    : B53D900Action(unit, 1)
{
    code_04 = 0x65;
    type_30 = type;
    f40 = 0;
    if (target && unit->owner_0c->id_9c == target->owner_0c->id_9c) {
        SetTarget_53E7E0(target);
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
    }
}

#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x53D9A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_62819Cf;
MATCH_FUNC(0x53D9A0)
C_vt62819C* C_vt62819C::Init_53D9A0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_62819Cf;
    this->type_04 = 0x65;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = 0;
    return this;
}

// 0x53D9F0 — dtor: release the claim on the live target (its +0x194
// count, +0x40 flag), then the base action dtor 0x409630.
#ifndef MATCHED_NATIVE
struct O53D9F0 { char pad_00[0x194]; unsigned char b194; };
class C_vt62819C_53D9F0 : public B53D900Action {
public:
    ~C_vt62819C_53D9F0();
    O53D9F0* Target_53E790();
};
MATCH_FUNC(0x53D9F0)
C_vt62819C_53D9F0::~C_vt62819C_53D9F0()
{
    if (f40) {
        O53D9F0* o = Target_53E790();
        if (o)
            o->b194--;
        f40 = 0;
    }
}
#endif

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40
// (save hook; the identical body is shared by the vtables of several
// actions, this copy sits in the 0x62819C range).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
MATCH_FUNC(0x53DA60)
void C_vt62819C::M_53DA60(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
}

#ifndef MATCHED_NATIVE
// 0x53DA90 — slot +0x1C: choose code 3 when a1 is 0 or no target, else 4.
// Nested if/else with the a1==0 arm last keeps the three call sites apart.
MATCH_FUNC(0x53DA90)
void C_vt62819C_53D900::Slot_53DA90(char a1)
{
    if (a1 != 0)
    {
        if (target_10)
            ((T53DACallA*)this)->A23(4);
        else
            ((T53DACallA*)this)->A23(3);
    }
    else
        ((T53DACallA*)this)->A23(3);
}
#endif

// 0x53DAC0 — vtable +0x5C: release the claim on the live target, clear the
// sub-actions and store the state; 3/2/1/13 idle the unit (3 reports
// 0x202/0x25A, 2 drops both targets and the goal, 1/13 tell the player 6 at
// the target), 11 / 4 queue a move to the goal point / target, 223 moves next
// to the target's footprint (0x4923D0), 6 starts the type's +0x34 task, 7
// checks the target can be worked (msg 0x88, state 2), steps into its
// footprint (223 / 222) or, next to a diagonal neighbour, both corner tiles
// being walls ends it (state 2); then starts the work task (+0x3C for type
// 0x32, else +0x38), pings +0x44 and claims the target (+0x194).
#ifndef MATCHED_NATIVE
#include <stdlib.h>
class T53DAC0Obj;
class T51FF10Snd53D { public: void Play_51FF10(int a, int b, int c, int d, int e); };
class T53DAC0Player;
class T53DAC0World { public: int Find_5EA2C0(int player, int type, int x, int y, int* out, int a6); };
class T53DAC0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014();
    virtual void p018(); virtual void p01c(); virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c();
    virtual void p030(); virtual void p034(); virtual void p038(); virtual void p03c(); virtual void p040(); virtual void p044();
    virtual void p048(); virtual void p04c(); virtual void p050(); virtual void p054(); virtual void p058(); virtual void p05c();
    virtual void p060(); virtual void p064(); virtual void p068(); virtual void p06c(); virtual void p070(); virtual void p074();
    virtual void p078(); virtual void p07c(); virtual void p080(); virtual void p084(); virtual void p088(); virtual void p08c();
    virtual void p090(); virtual void p094(); virtual void p098(); virtual void p09c(); virtual void p0a0(); virtual void p0a4();
    virtual void p0a8(); virtual void p0ac(); virtual void p0b0(); virtual void p0b4(); virtual void p0b8(); virtual void p0bc();
    virtual void p0c0(); virtual void p0c4(); virtual void p0c8(); virtual void p0cc(); virtual void p0d0(); virtual void p0d4();
    virtual void p0d8(); virtual void p0dc(); virtual void p0e0(); virtual void p0e4(); virtual void p0e8(); virtual void p0ec();
    virtual void p0f0(); virtual void p0f4(); virtual void p0f8(); virtual void p0fc(); virtual void p100(); virtual void p104();
    virtual void p108(); virtual void p10c(); virtual void p110(); virtual void p114(); virtual void p118(); virtual void p11c();
    virtual void p120(); virtual void p124(); virtual void p128(); virtual void p12c(); virtual void p130(); virtual void p134();
    virtual void p138(); virtual void p13c(); virtual void p140(); virtual void p144(); virtual void p148(); virtual void p14c();
    virtual void p150(); virtual void p154(); virtual void p158(); virtual void p15c();
    virtual void Event_160(int type, int a2, int a3, float x, float y, int a6, int unit);   // +0x160
    char pad_04[0x8c - 0x04];
    T53DAC0World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T53DAC0Master {
public:
    virtual void m000(); virtual void m004(); virtual void m008(); virtual void m00c(); virtual void m010(); virtual void m014();
    virtual void m018(); virtual void m01c(); virtual void m020();
    virtual char Blocked_24(T53DAC0Player* p, float x, float y, int a4, int a5, int a6, int a7, int a8, int a9, int a10, T53DAC0Obj* o, int a12);   // +0x24
    char pad_04[0x10 - 0x04];
    short id_10;                  // +0x10
    char pad_12[0x18 - 0x12];
    int task_18;                  // +0x18
    char pad_1c[0x34 - 0x1c];
    float size_34, size_38;       // +0x34
    char M_597680(T53DAC0Player* p, float x, float y, T53DAC0Obj* o, int a5);
};
class T53DAC0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void Task_40(int task);   // +0x40
    virtual void v044(); virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058();
    virtual void v05c(); virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070();
    virtual void v074(); virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088();
    virtual void v08c(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0();
    virtual void v0a4(); virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8();
    virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4(); virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8();
    virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100();
    virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160();
    virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Notify_170(int a, int b, int ev, int c, int d, int e);   // +0x170
    int id_04;                    // +0x04
    T53DAC0Master* master_08;     // +0x08
    T53DAC0Player* player_0c;     // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x21d - 0x44];
    unsigned char b21d;           // +0x21D
    char pad_21e[0x24c - 0x21e];
    int f24c;                     // +0x24C
    char Next_4923D0(int x0, int y0, int x1, int y1, int* x, int* y);
};
class T53DAC0Claim { public: char pad_00[0x194]; unsigned char workers_194; };
class T53DAC0Type {
public:
    char pad_00[0x24];
    float range_24;               // +0x24
    char pad_28[0x34 - 0x28];
    int task_34;                  // +0x34
    int task_38;                  // +0x38
    int task_3c;                  // +0x3C
    int pad_40;
    T51FF10Snd53D* snd_44;        // +0x44
};
class T53DAC0List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T53DAC0Move {
public:
    T53DAC0Move(T53DAC0Obj* unit, T53DAC0Obj* target, float range, int a4);
    T53DAC0Move(T53DAC0Obj* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt62819C_53DAC0 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020();
    virtual void SetTarget_54(T53DAC0Obj* t);              // +0x54
    virtual void SetTarget2_58(T53DAC0Obj* t);             // +0x58
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T53DAC0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53DAC0Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2C
    T53DAC0Type* type_30;         // +0x30
    T53DAC0List* actions_34;      // +0x34
    char pad_38[0x40 - 0x38];
    int claimed_40;               // +0x40
    void SetState_53DAC0(unsigned char s);
};
MATCH_FUNC(0x53DAC0)
void C_vt62819C_53DAC0::SetState_53DAC0(unsigned char s)
{
    int x, y;
    if (claimed_40) {
        T53DAC0Claim* c = (T53DAC0Claim*)((C_vt62819C*)this)->Target_53E790();
        if (c)
            c->workers_194--;
        claimed_40 = 0;
    }
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x202, 0x25a, 0, 0);
        unit_08->Task_40(unit_08->master_08->task_18);
        break;
    case 2:
        unit_08->Task_40(unit_08->master_08->task_18);
        SetTarget_54(0);
        SetTarget2_58(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        break;
    case 11: {
        T53DAC0Move* a = new T53DAC0Move(unit_08, x_20, y_24, z_28, 0, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            break;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        break;
    }
    case 4: {
        if (target_10) {
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            z_28 = target_10->z_40;
        }
        T53DAC0Move* a = new T53DAC0Move(unit_08, target_10, type_30->range_24, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            break;
        }
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        break;
    }
    case 223: {
        float rx = target_10->master_08->size_34 + unit_08->master_08->size_34;
        float ry = target_10->master_08->size_38 + unit_08->master_08->size_38;
        if (unit_08->Next_4923D0((int)(target_10->x_38 - rx), (int)(target_10->y_3c - ry), (int)(target_10->x_38 + rx), (int)(target_10->y_3c + ry), &x, &y)) {
            T53DAC0Move* a = new T53DAC0Move(unit_08, (float)x + 0.5f, (float)y + 0.5f, unit_08->z_40, 0, type_30->task_34);
            if (!a) {
                SetState_5C(0xd);
                break;
            }
            actions_34->M_405F00(a);
            a->SetByte_409E10(1);
            break;
        }
        g_6645c4->Notify_40(0x88, unit_08->player_0c->id_9c, target_10->master_08->id_10, unit_08->id_04, 0);
        SetState_5C(2);
        break;
    }
    case 6:
        if (!target_10) {
            SetState_5C(3);
            break;
        }
        unit_08->Task_40(type_30->task_34);
        break;
    case 7: {
        if (!target_10) {
            SetState_5C(3);
            break;
        }
        if (target_10->b21d) {
            if (target_10->master_08->Blocked_24(target_10->player_0c, target_10->x_38, target_10->y_3c, 0, 0, 0, 0, 0, 1, 1, target_10, 1)) {
                g_6645c4->Notify_40(0x88, unit_08->player_0c->id_9c, target_10->master_08->id_10, unit_08->id_04, 0);
                SetState_5C(2);
                break;
            }
            if (target_10->master_08->M_597680(target_10->player_0c, target_10->x_38, target_10->y_3c, target_10, 0)) {
                T53DAC0Master* m = target_10->master_08;
                float w = m->size_34;
                float h = m->size_38;
                float dx = unit_08->x_38 - target_10->x_38;
                float dy = unit_08->y_3c - target_10->y_3c;
                if (dx <= 0.0f)
                    dx = -dx;
                if (dy <= 0.0f)
                    dy = -dy;
                if (dx < w && dy < h)
                    SetState_5C(223);
                else
                    SetState_5C(222);
                break;
            }
        }
        int ux = (int)unit_08->x_38;
        int uy = (int)unit_08->y_3c;
        int tx = (int)target_10->x_38;
        int ty = (int)target_10->y_3c;
        T53DAC0Master* m = target_10->master_08;
        if ((int)m->size_34 == m->size_34 && (int)m->size_38 == m->size_38) {
            if (ty > uy && tx < ux)
                ty--;
            else if (ty < uy && tx > ux)
                ty--;
        }
        int dx = ux - tx;
        int dy = uy - ty;
        if (abs(dx) == abs(dy)) {
            int out;
            int ax = ux, ay = uy, bx = ux, by = uy;
            if (dx > 0 && dy > 0) {
                ay = uy - 1;
                bx = ux - 1;
            } else if (dx < 0 && dy < 0) {
                ax = ux + 1;
                by = uy + 1;
            } else if (dx < 0 && dy > 0) {
                ay = uy - 1;
                bx = ux + 1;
            } else {
                ax = ux - 1;
                by = uy + 1;
            }
            if (unit_08->player_0c->world_8c->Find_5EA2C0(unit_08->player_0c->id_9c, 0x1b, ax, ay, &out, 1) != -1
                && unit_08->player_0c->world_8c->Find_5EA2C0(unit_08->player_0c->id_9c, 0x1b, bx, by, &out, 1) != -1) {
                SetState_5C(2);
                break;
            }
        }
        if (target_10->master_08->id_10 == 0x32)
            unit_08->Task_40(type_30->task_3c);
        else
            unit_08->Task_40(type_30->task_38);
        if (type_30->snd_44)
            type_30->snd_44->Play_51FF10(1, 0, 0, -1, -1);
        if (!claimed_40) {
            T53DAC0Claim* c = (T53DAC0Claim*)((C_vt62819C*)this)->Target_53E790();
            if (c) {
                c->workers_194++;
                claimed_40 = 1;
            }
        }
        break;
    }
    case 222:
        timer_2c = 1.0f;
        break;
    case 1:
    case 13:
        unit_08->Task_40(unit_08->master_08->task_18);
        if (target_10)
            unit_08->player_0c->Event_160(6, -1, 0, target_10->x_38, target_10->y_3c, target_10->f24c, unit_08->id_04);
        break;
    }
}
#endif

// 0x53E1C0 — vtable +0x28 update: drop a vanished target (state 3 unless
// in state 2), a vanished +0x1C target; a damaged, idle (+0x2C == 0) target is
// reported to the player (event 0x2CE, slot +0x34) instead, a destroyed one
// dropped. 11 / 4 / 223 follow the move (done -> 3 / 4 or 6, blocked -> 0xB,
// failed -> 3); 6 waits for reach (-> 7); 7 picks up a finished type-0x10/0x11
// target (+0x2C < 0), else works it at world dt * type rate * +0x30 rate,
// scaled down for targets shared by several workers (+0x194); 222 waits out
// +0x2C (-> 7); 2 -> 0xD; 13 reports 0x1F9/0x25A, state 2, ret 3.
#ifndef MATCHED_NATIVE
class T53E1C0Obj;
class T53E1C0World { public: char pad_00[0xa8]; float dt_a8; T53E1C0Obj* Get_5EA420(int id); };
class T53E1C0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014(); virtual void p018(); virtual void p01c(); virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c(); virtual void p030(); virtual void Report_34(int player, int unit, int ev, int obj, int objplayer, float x, float y, float z, float a9, int a10, int a11, int a12);   // +0x34 
    char pad_04[0x8c - 0x04];
    T53E1C0World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T53E1C0Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x2a - 0x12];
    short hp_2a;                  // +0x2A
    char pad_2c[0x104 - 0x2c];
    float rate_104;               // +0x104
};
class T53E1C0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void Place_A0(T53E1C0Obj* t, float x, float y, int a4);   // +0xA0
    virtual void v0a4(); virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8();
    virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4(); virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8();
    virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100();
    virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144();
    virtual void Show_148(int a);   // +0x148
    virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160();
    virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Notify_170(int a, int b, int ev, int c, int d, int e);   // +0x170
    virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18c(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c(); virtual void v1a0();
    virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4(); virtual void v1b8();
    virtual void v1bc(); virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc(); virtual void v1d0();
    virtual void v1d4(); virtual void v1d8(); virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void v1ec(); virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214(); virtual void v218();
    virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228(); virtual void v22c(); virtual void v230();
    virtual void v234(); virtual void v238(); virtual void v23c(); virtual void v240(); virtual void v244(); virtual void v248();
    virtual void v24c(); virtual void v250(); virtual void v254(); virtual void v258(); virtual void v25c(); virtual void v260();
    virtual void v264(); virtual void v268(); virtual void v26c(); virtual void v270(); virtual void v274(); virtual void v278();
    virtual void v27c(); virtual void v280(); virtual void v284(); virtual void v288(); virtual void v28c(); virtual void v290();
    virtual void v294(); virtual void v298(); virtual void v29c(); virtual void v2a0(); virtual void v2a4(); virtual void v2a8();
    virtual void v2ac(); virtual void v2b0(); virtual void v2b4(); virtual void v2b8(); virtual void v2bc(); virtual void v2c0();
    virtual void v2c4(); virtual void v2c8(); virtual void v2cc(); virtual void v2d0(); virtual void v2d4(); virtual void v2d8();
    virtual void v2dc(); virtual void v2e0(); virtual void v2e4(); virtual void v2e8(); virtual void v2ec();
    virtual char Reach_2F0(T53E1C0Obj* t, int a2, int a3);   // +0x2F0
    int id_04;                    // +0x04
    T53E1C0Master* master_08;     // +0x08
    T53E1C0Player* player_0c;     // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38, y_3c, z_40;       // +0x38
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    void Stop_52C120();
    char Work_52F5D0(float amount);
};
class T53E1C0Lvl { public: char pad_00[0x194]; unsigned char workers_194; };
class T53E1C0Type { public: char pad_00[0x1c]; float rate_1c; };
class T53E1C0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                     // +0x10
};
class C_vt62819C_53E1C0 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020();
    virtual void SetTarget_54(T53E1C0Obj* t);              // +0x54
    virtual void SetTarget2_58(T53E1C0Obj* t);             // +0x58
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T53E1C0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53E1C0Obj* target_10;        // +0x10
    int pad_14;
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    T53E1C0Type* type_30;         // +0x30
    T53E1C0List* actions_34;      // +0x34
    char Update_53E1C0();
};
MATCH_FUNC(0x53E1C0)
char C_vt62819C_53E1C0::Update_53E1C0()
{
    if (target_id_18 != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target_id_18)) {
        SetTarget_54(0);
        if (state_0c != 2) {
            SetState_5C(3);
            return 0;
        }
    }
    if (target2_id_1c != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->state_48 && timer_2c == 0.0f) {
        if (target_10->hp_30 > 1.0f && target_10->master_08->hp_2a > target_10->hp_30) {
            unit_08->Stop_52C120();
            T53E1C0Obj* u = unit_08;
            T53E1C0Obj* t = target_10;
            u->player_0c->Report_34(u->player_0c->id_9c, u->id_04, 0x2ce, t->id_04, t->player_0c->id_9c,
                                    t->x_38, t->y_3c, t->z_40, 1.0f, 1, 0, 100);
            return 0;
        }
        SetTarget_54(0);
    }
    switch (state_0c) {
    case 11:
        switch (actions_34->Status_10()) {
        case 4:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 1:
        case 2:
        case 5:
            SetState_5C(3);
            break;
        case 3:
            SetState_5C(3);
            break;
        }
        break;
    case 4:
    case 223:
        switch (actions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 3:
            SetState_5C(3);
            break;
        case 1:
        case 2:
            if (state_0c == 223)
                SetState_5C(4);
            else
                SetState_5C(6);
            break;
        }
        break;
    case 6:
        if (unit_08->Reach_2F0(target_10, 0, 0))
            SetState_5C(7);
        break;
    case 7: {
        if (timer_2c < 0.0) {
            T53E1C0Obj* t = target_10;
            if (t && t->state_48 == 2 && (t->res_4c == 0x10 || t->res_4c == 0x11) && t->f44 > 0.0f) {
                unit_08->Stop_52C120();
                unit_08->Show_148(1);
                T53E1C0Obj* o = target_10;
                SetTarget_54(0);
                SetState_5C(1);
                unit_08->Place_A0(o, o->x_38, o->y_3c, 0);
                return 0;
            }
        }
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            rate = unit_08->player_0c->world_8c->dt_a8 * unit_08->master_08->rate_104 * type_30->rate_1c;
            if (target_10) {
                float n = ((T53E1C0Lvl*)((C_vt62819C*)this)->Target_53E790())->workers_194;
                if (n > 1.0f)
                    rate = ((n - 1.0f) * 0.33f + 1.0f) / n * rate;
            }
        }
        if (target_10 && !target_10->Work_52F5D0(rate))
            break;
        if (target_10 && (target_10->master_08->id_10 == 0x32 || target_10->master_08->id_10 == 0xc7)) {
            timer_2c = -1.0f;
            break;
        }
        SetState_5C(3);
        break;
    }
    case 2:
        SetState_5C(0xd);
        break;
    case 222:
        timer_2c -= unit_08->player_0c->world_8c->dt_a8;
        if (!(timer_2c > 0.0f)) {
            timer_2c = 0;
            SetState_5C(7);
        }
        break;
    case 1:
        return 1;
    case 13:
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x25a, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x53E6E0 / 0x53E700 — slots +0x30 / +0x34 (target t or point x, y, z).
// +0x30 defers to the base (0x5C6880, returns 0). +0x34 follows a same-owner
// target (code 4 unless already moving to it in state 4/6), otherwise goes
// to the point (code 0xB).
#ifndef MATCHED_NATIVE
class C_vt62819C_53E6E0 {
public:
    DECL24(S)
    int Base_5C6880(T53D900Unit* t, float x, float y, float z);
    int Set_53E6E0(T53D900Unit* t, float x, float y, float z);
};
MATCH_FUNC(0x53E6E0)
int C_vt62819C_53E6E0::Set_53E6E0(T53D900Unit* t, float x, float y, float z)
{
    return Base_5C6880(t, x, y, z);
}

class C_vt62819C_53E700 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetTarget_54(T53D900Unit* t);                 // +0x54
    virtual void V22();
    virtual void SetCode_5C(int code);                         // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T53D900Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53D900Unit* target_10;       // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20
    int Set_53E700(T53D900Unit* t, float x, float y, float z);
};
MATCH_FUNC(0x53E700)
int C_vt62819C_53E700::Set_53E700(T53D900Unit* t, float x, float y, float z)
{
    if (t && t->owner_0c->id_9c == unit_08->owner_0c->id_9c)
    {
        if (t == target_10 && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_54(t);
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xb);
    return 1;
}
#endif

// 0x53E790 — the live target: re-resolve the id at +0x18 and return the
// target (a kind-0x50 building with a parent at +0x1C4 yields the parent).
// The original reads +0x10 twice (test, then reload into esi); VC6 would CSE
// a plain re-read, so the test read is volatile. The world local (loaded
// before the id) gives the eax/ecx/edx picks.
class T53E790Master { public: char pad_00[4]; unsigned char kind_04; };
class T53E790Obj {
public:
    char pad_00[8];
    T53E790Master* master_08;     // +0x08
    char pad_0c[0x194 - 0x0c];
    unsigned char b194;           // +0x194
    char pad_195[0x1c4 - 0x195];
    T53E790Obj* parent_1c4;       // +0x1C4
};
class T53E790Objs { public: T53E790Obj* Find_5EA420(int id); };
MATCH_FUNC(0x53E790)
T53E790Obj* C_vt62819C::Target_53E790()
{
    if (*(T53E790Obj* volatile*)&target_10) {
        T53E790Objs* w = (T53E790Objs*)g_6645c4->field_41c;
        T53E790Obj* t = target_10;
        if (w->Find_5EA420(target_id_18) == t) {
            if (t->master_08->kind_04 != 0x50)
                return t;
            if (!t->parent_1c4)
                return t;
            return t->parent_1c4;
        }
    }
    return 0;
}

// 0x53E7E0 — slot +0x54: when the new target differs and a live target is
// tracked, decrement its +0x194 and clear +0x40, then forward a1 to 0x409AD0.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x53E7E0)
void C_vt62819C_53D900::SetTarget_53E7E0(T53D900Unit* t)
{
    if (t != (T53D900Unit*)target_10)
    {
        if (f40)
        {
            T53E790Obj* o = ((C_vt62819C*)this)->Target_53E790();
            if (o)
                o->b194--;
            f40 = 0;
        }
    }
    M_409AD0(t);
}
#endif
