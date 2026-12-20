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
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T53D900Unit {
public:
    char pad_00[0x0c];
    C_vt622368* owner_0c;       // +0x0C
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
};
MATCH_FUNC(0x53D900)
C_vt62819C_53D900::C_vt62819C_53D900(T53D900Unit* unit, void* type, T53D900Unit* target)
    : B53D900Action(unit, 1)
{
    code_04 = 0x65;
    type_30 = type;
    f40 = 0;
    if (target && unit->owner_0c->player_id == target->owner_0c->player_id) {
        ((C_vt62819C*)this)->SetTarget_53E7E0((C_vt61CE24*)target);
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
    }
}

#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x53D9A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_62819Cf;
MATCH_FUNC(0x53D9A0)
C_vt62819C* C_vt62819C::Init_53D9A0(int a1, int a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)a2;
    *(void**)this = &g_vt_62819Cf;
    this->actionType_04 = 0x65;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    this->f40 = 0;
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
void C_vt62819C::Save_53DA60(int a1)
{
    ((Ta4098D0*)this)->Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
}

#ifndef MATCHED_NATIVE
// 0x53DA90 — slot +0x1C: choose code 3 when a1 is 0 or no target, else 4.
// Nested if/else with the a1==0 arm last keeps the three call sites apart.
MATCH_FUNC(0x53DA90)
void C_vt62819C::Slot_53DA90(char a1)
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
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T53DAC0Player;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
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
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T53DAC0Master {
public:
    virtual void m000(); virtual void m004(); virtual void m008(); virtual void m00c(); virtual void m010(); virtual void m014();
    virtual void m018(); virtual void m01c(); virtual void m020();
    virtual char Blocked_24(T53DAC0Player* p, float x, float y, int a4, int a5, int a6, int a7, int a8, int a9, int a10, C_vt61CE24* o, int a12);   // +0x24
    char pad_04[0x10 - 0x04];
    short id_10;                  // +0x10
    char pad_12[0x18 - 0x12];
    int task_18;                  // +0x18
    char pad_1c[0x34 - 0x1c];
    float size_34, size_38;       // +0x34
    char M_597680(T53DAC0Player* p, float x, float y, C_vt61CE24* o, int a5);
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
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T53DAC0Move {
public:
    T53DAC0Move(C_vt61CE24* unit, C_vt61CE24* target, float range, int a4);
    T53DAC0Move(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x53DAC0)
void C_vt62819C::SetState_53DAC0(unsigned char s)
{
    int x, y;
    if (f40) {
        T53DAC0Claim* c = (T53DAC0Claim*)((C_vt62819C*)this)->Target_53E790();
        if (c)
            c->workers_194--;
        f40 = 0;
    }
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((T53DAC0Obj*)actor_08)->Notify_170(((T53DAC0Obj*)actor_08)->id_04, ((T53DAC0Obj*)actor_08)->id_04, 0x202, 0x25a, 0, 0);
        ((T53DAC0Obj*)actor_08)->Task_40(((T53DAC0Obj*)actor_08)->master_08->task_18);
        break;
    case 2:
        ((T53DAC0Obj*)actor_08)->Task_40(((T53DAC0Obj*)actor_08)->master_08->task_18);
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        break;
    case 11: {
        T53DAC0Move* a = new T53DAC0Move(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            break;
        }
        a->SetByte_409E10(1);
        ((TActList*)subActions_34)->Prepend_405F00(a);
        break;
    }
    case 4: {
        if (target_10) {
            targetX_20 = ((T53DAC0Obj*)target_10)->x_38;
            targetY_24 = ((T53DAC0Obj*)target_10)->y_3c;
            targetZ_28 = ((T53DAC0Obj*)target_10)->z_40;
        }
        T53DAC0Move* a = new T53DAC0Move(actor_08, ((C_vt61CE24*)target_10), task_30->workRange_24, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            break;
        }
        ((TActList*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        break;
    }
    case 223: {
        float rx = ((T53DAC0Obj*)target_10)->master_08->size_34 + ((T53DAC0Obj*)actor_08)->master_08->size_34;
        float ry = ((T53DAC0Obj*)target_10)->master_08->size_38 + ((T53DAC0Obj*)actor_08)->master_08->size_38;
        if (((T53DAC0Obj*)actor_08)->Next_4923D0((int)(((T53DAC0Obj*)target_10)->x_38 - rx), (int)(((T53DAC0Obj*)target_10)->y_3c - ry), (int)(((T53DAC0Obj*)target_10)->x_38 + rx), (int)(((T53DAC0Obj*)target_10)->y_3c + ry), &x, &y)) {
            T53DAC0Move* a = new T53DAC0Move(actor_08, (float)x + 0.5f, (float)y + 0.5f, ((T53DAC0Obj*)actor_08)->z_40, 0, ((int)task_30->moveGfx_34));
            if (!a) {
                SetState_4015F0(0xd);
                break;
            }
            ((TActList*)subActions_34)->Prepend_405F00(a);
            a->SetByte_409E10(1);
            break;
        }
        g_6645c4->Notify_40(0x88, ((T53DAC0Obj*)actor_08)->player_0c->id_9c, ((T53DAC0Obj*)target_10)->master_08->id_10, ((T53DAC0Obj*)actor_08)->id_04, 0);
        SetState_4015F0(2);
        break;
    }
    case 6:
        if (!target_10) {
            SetState_4015F0(3);
            break;
        }
        ((T53DAC0Obj*)actor_08)->Task_40(((int)task_30->moveGfx_34));
        break;
    case 7: {
        if (!target_10) {
            SetState_4015F0(3);
            break;
        }
        if (((T53DAC0Obj*)target_10)->b21d) {
            if (((T53DAC0Obj*)target_10)->master_08->Blocked_24(((T53DAC0Obj*)target_10)->player_0c, ((T53DAC0Obj*)target_10)->x_38, ((T53DAC0Obj*)target_10)->y_3c, 0, 0, 0, 0, 0, 1, 1, ((C_vt61CE24*)target_10), 1)) {
                g_6645c4->Notify_40(0x88, ((T53DAC0Obj*)actor_08)->player_0c->id_9c, ((T53DAC0Obj*)target_10)->master_08->id_10, ((T53DAC0Obj*)actor_08)->id_04, 0);
                SetState_4015F0(2);
                break;
            }
            if (((T53DAC0Obj*)target_10)->master_08->M_597680(((T53DAC0Obj*)target_10)->player_0c, ((T53DAC0Obj*)target_10)->x_38, ((T53DAC0Obj*)target_10)->y_3c, ((C_vt61CE24*)target_10), 0)) {
                T53DAC0Master* m = ((T53DAC0Obj*)target_10)->master_08;
                float w = m->size_34;
                float h = m->size_38;
                float dx = ((T53DAC0Obj*)actor_08)->x_38 - ((T53DAC0Obj*)target_10)->x_38;
                float dy = ((T53DAC0Obj*)actor_08)->y_3c - ((T53DAC0Obj*)target_10)->y_3c;
                if (dx <= 0.0f)
                    dx = -dx;
                if (dy <= 0.0f)
                    dy = -dy;
                if (dx < w && dy < h)
                    SetState_4015F0(223);
                else
                    SetState_4015F0(222);
                break;
            }
        }
        int ux = (int)((T53DAC0Obj*)actor_08)->x_38;
        int uy = (int)((T53DAC0Obj*)actor_08)->y_3c;
        int tx = (int)((T53DAC0Obj*)target_10)->x_38;
        int ty = (int)((T53DAC0Obj*)target_10)->y_3c;
        T53DAC0Master* m = ((T53DAC0Obj*)target_10)->master_08;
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
            if (((T53DAC0Obj*)actor_08)->player_0c->world_8c->FindObj_5EA2C0(((T53DAC0Obj*)actor_08)->player_0c->id_9c, 0x1b, ax, ay, &out, 1) != -1
                && ((T53DAC0Obj*)actor_08)->player_0c->world_8c->FindObj_5EA2C0(((T53DAC0Obj*)actor_08)->player_0c->id_9c, 0x1b, bx, by, &out, 1) != -1) {
                SetState_4015F0(2);
                break;
            }
        }
        if (((T53DAC0Obj*)target_10)->master_08->id_10 == 0x32)
            ((T53DAC0Obj*)actor_08)->Task_40(((int)task_30->workGfx_3c));
        else
            ((T53DAC0Obj*)actor_08)->Task_40(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        if (!f40) {
            T53DAC0Claim* c = (T53DAC0Claim*)((C_vt62819C*)this)->Target_53E790();
            if (c) {
                c->workers_194++;
                f40 = 1;
            }
        }
        break;
    }
    case 222:
        timer_2C = 1.0f;
        break;
    case 1:
    case 13:
        ((T53DAC0Obj*)actor_08)->Task_40(((T53DAC0Obj*)actor_08)->master_08->task_18);
        if (target_10)
            ((T53DAC0Obj*)actor_08)->player_0c->Event_160(6, -1, 0, ((T53DAC0Obj*)target_10)->x_38, ((T53DAC0Obj*)target_10)->y_3c, ((T53DAC0Obj*)target_10)->f24c, ((T53DAC0Obj*)actor_08)->id_04);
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
class C_vt627428;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: T53E1C0Player, T53FB30Player, T53FE60Player
class T53E1C0Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x2a - 0x12];
    short hp_2a;                  // +0x2A
    char pad_2c[0x104 - 0x2c];
    float rate_104;               // +0x104
};
#include "sim/C_vt627428.hpp"   // folded: T53E1C0Obj
class T53E1C0Lvl { public: char pad_00[0x194]; unsigned char workers_194; };
MATCH_FUNC(0x53E1C0)
char C_vt62819C::Update_53E1C0()
{
    if (targetId_18 != -1 && !((C_vt627428*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18)) {
        SetTarget_402960(0);
        if (state_0c != 2) {
            SetState_4015F0(3);
            return 0;
        }
    }
    if (target2Id_1C != -1 && !((C_vt627428*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((C_vt627428*)target_10)->object_state_48 && timer_2C == 0.0f) {
        if (((C_vt627428*)target_10)->hp_30 > 1.0f && ((T53E1C0Master*)((C_vt627428*)target_10)->master_08)->hp_2a > ((C_vt627428*)target_10)->hp_30) {
            ((C_vt627428*)actor_08)->Set_52C120();
            C_vt627428* u = (C_vt627428*)actor_08;
            C_vt627428* t = (C_vt627428*)target_10;
            u->owner_0c->Forward_4AB020(u->owner_0c->player_id, u->id_04, 0x2ce, t->id_04, t->owner_0c->player_id,
                                    t->world_x_38, t->world_y_3c, t->world_z_40, 1.0f, 1, 0, 100);
            return 0;
        }
        SetTarget_402960(0);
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
        case 5:
            SetState_4015F0(3);
            break;
        case 3:
            SetState_4015F0(3);
            break;
        }
        break;
    case 4:
    case 223:
        switch (((TActList*)subActions_34)->Status_10()) {
        case 4:
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            break;
        case 3:
            SetState_4015F0(3);
            break;
        case 1:
        case 2:
            if (state_0c == 223)
                SetState_4015F0(4);
            else
                SetState_4015F0(6);
            break;
        }
        break;
    case 6:
        if (((C_vt627428*)actor_08)->Turn_48CC70(((C_vt61CE24*)target_10), 0, 0))
            SetState_4015F0(7);
        break;
    case 7: {
        if (timer_2C < 0.0) {
            C_vt627428* t = (C_vt627428*)target_10;
            if (t && t->object_state_48 == 2 && (t->attribute_type_held_4c == 0x10 || t->attribute_type_held_4c == 0x11) && t->attribute_amount_held_44 > 0.0f) {
                ((C_vt627428*)actor_08)->Set_52C120();
                ((C_vt627428*)actor_08)->SetByte_48E330(1);
                C_vt627428* o = (C_vt627428*)target_10;
                SetTarget_402960(0);
                SetState_4015F0(1);
                ((C_vt627428*)actor_08)->OrderTask_408060(o, o->world_x_38, o->world_y_3c, 0);
                return 0;
            }
        }
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            rate = ((C_vt627428*)actor_08)->owner_0c->world_8c->delta_sec_a8 * ((T53E1C0Master*)((C_vt627428*)actor_08)->master_08)->rate_104 * task_30->workValue1_1c;
            if (target_10) {
                float n = ((T53E1C0Lvl*)((C_vt62819C*)this)->Target_53E790())->workers_194;
                if (n > 1.0f)
                    rate = ((n - 1.0f) * 0.33f + 1.0f) / n * rate;
            }
        }
        if (target_10 && !((C_vt627428*)target_10)->M_52F5D0(rate))
            break;
        if (target_10 && (((T53E1C0Master*)((C_vt627428*)target_10)->master_08)->id_10 == 0x32 || ((T53E1C0Master*)((C_vt627428*)target_10)->master_08)->id_10 == 0xc7)) {
            timer_2C = -1.0f;
            break;
        }
        SetState_4015F0(3);
        break;
    }
    case 2:
        SetState_4015F0(0xd);
        break;
    case 222:
        timer_2C -= ((C_vt627428*)actor_08)->owner_0c->world_8c->delta_sec_a8;
        if (!(timer_2C > 0.0f)) {
            timer_2C = 0;
            SetState_4015F0(7);
        }
        break;
    case 1:
        return 1;
    case 13:
        ((C_vt627428*)actor_08)->M_407BF0(((C_vt627428*)actor_08)->id_04, ((C_vt627428*)actor_08)->id_04, 0x1f9, 0x25a, 0, 0);
        SetState_4015F0(2);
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
MATCH_FUNC(0x53E6E0)
int C_vt62819C::Set_53E6E0(C_vt61CE24* t, float x, float y, float z)
{
    return RightDblClick_5C6880(t, x, y, z);
}

MATCH_FUNC(0x53E700)
int C_vt62819C::Set_53E700(C_vt61CE24* t, float x, float y, float z)
{
    if (t && t->owner_0c->player_id == actor_08->owner_0c->player_id)
    {
        if (t == ((C_vt61CE24*)target_10) && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_402960(t);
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
#endif

// 0x53E790 — the live target: re-resolve the id at +0x18 and return the
// target (a kind-0x50 building with a parent at +0x1C4 yields the parent).
// The original reads +0x10 twice (test, then reload into esi); VC6 would CSE
// a plain re-read, so the test read is volatile. The world local (loaded
// before the id) gives the eax/ecx/edx picks.
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T53E790Obj {
public:
    char pad_00[8];
    C_vt621200* master_08;     // +0x08
    char pad_0c[0x194 - 0x0c];
    unsigned char b194;           // +0x194
    char pad_195[0x1c4 - 0x195];
    T53E790Obj* parent_1c4;       // +0x1C4
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
MATCH_FUNC(0x53E790)
T53E790Obj* C_vt62819C::Target_53E790()
{
    if (*(T53E790Obj* volatile*)&target_10) {
        C_vt62D238* w = (C_vt62D238*)g_6645c4->world_41C;
        T53E790Obj* t = (T53E790Obj*)target_10;
        if (((T53E790Obj*)w->GetObject_5EA420(targetId_18)) == t) {
            if (t->master_08->type_04 != 0x50)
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
void C_vt62819C::SetTarget_53E7E0(C_vt61CE24* t)
{
    if (t != (C_vt61CE24*)target_10)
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
