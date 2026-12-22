#include "C_vt628280.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"
// 0x53E820 — three-argument constructor wrapper with type word 0x87.
extern char g_vt_628280;

// Scalar deleting destructor wrappers.

// 0x53E870 — ctor (unit, target): base action 0x409600(unit, 1), vptr
// 0x628280, code 0x87, then target via 0x409AD0.
#ifndef MATCHED_NATIVE
class B53E870Action {
public:
    B53E870Action(void* unit, int a2);   // 0x409600
    ~B53E870Action();                    // 0x409630
    virtual void V0();
    short code_04;                       // +0x04
    void M_409AD0(void* t);
};
class C_vt628280_53E870 : public B53E870Action {
public:
    C_vt628280_53E870(void* unit, void* target);
};
#endif

// 0x53E8E0 / 0x53F0B0 / 0x53F150 — slot overrides of the 0x628280 action
// (code 0x87): go to a type-0x6D drop site (code 8) of the unit's own
// player when the unit carries resource 0x39, else work / move.
#include "sim/TActionView.hpp"
class T628280Sound;
#include "sim/C_vt627094.hpp"   // folded: T53E9B0Obj, T5492Snd, U53F070
// The unit as 0x53E8E0 / 0x53F0B0 / 0x53F150 see it: TActUnit's fields (sim/TActionView.hpp) plus
// the carried resource and the +0x1C4 annex host.
#include "app/C_vt61CE24.hpp"   // folded: U628280
class T628280Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};

// 0x53E9B0 — vtable +0x5C: store the state; 4 queues a move-to-object
// (ctor 0x407460, range 0.2) to the target, 8 finds the nearest own type-0x6D
// drop site (0x49A6F0) when carrying resource 0x39 and moves there, 0xB moves
// to the goal point (ctor 0x4073F0); 1/2/6/7/13/14 hand a task id to the unit
// (slot +0x40); failures go to state 0xD (4, 2) or 2 (8, 0xB).
#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
class T53E9B0Sites { public: void* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, int a7); };
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
class T53E9B0Move {
public:
    T53E9B0Move(RGE_Action_Object* unit, RGE_Static_Object* target, float range, int a4);   // 0x407460 move to an object (any object)
    T53E9B0Move(RGE_Action_Object* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#endif

// 0x53ECA0 — vtable +0x28 update: drop vanished / dead / foreign-held
// targets, then: 4 follows the move (done -> 6), 6 waits until the target is
// reachable (slot +0x2F0, -> 7), 7 picks the target up (slot +0xE0; carried
// -> resource 0x39, else 8), 8 waits out the +0x2C delay and follows the move
// to the drop site (done -> unload, state 1; blocked -> retry in 3 s), 0xB
// fails on any move status. Failures report 0x1F9/0x277 and go to 0xD.
// WIP (92 lines; was 136): no goto any more. Full fail copies in 11/4/6/7,
// case 8's group failure as a copy ending in `break` (so its return is not the
// cross-jump head; case 7's Notify copy is kept like the original), case 4's
// inner switch with 3/4/5 before 1/2 (fixes edx). Left: (1) case 6's own
// AI_52BDA0 test is merged into case 11's ours (orig keeps it; jumps.sh: join
// of the AI-test blocks, n=3); (2) the switch-exit `xor al,al; ret` sits after
// case 7's SetState(8) ours vs after case 4's SetState(6) orig. Tried: case 6
// inverted / if-else / break, case 7 SetState(8)+return, labels/goto fail.
// W11: an inline Fail() member for the five fail copies, case 7 SetState(8)
// + return 0: identical output (92).
#ifndef MATCHED_NATIVE
class T53ECA0Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: T53ECA0World
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
class T53ECA0Tasks {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c(); virtual void s10();
    virtual void s14(); virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24();
    virtual char Has_28(RGE_Sprite* t);                   // +0x28
};
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
class T53ECA0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048();
    virtual void Own_4C(void* player);   // +0x4C
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c(); virtual void v060(); virtual void v064();
    virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084();
    virtual void Res_88(int type, float amount);   // +0x88
    virtual void v08c(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0();
    virtual void v0a4(); virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8();
    virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void Attach_E0(T53ECA0Obj* by, int a2);   // +0xE0
    virtual void v0e4(); virtual void v0e8(); virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8();
    virtual void v0fc(); virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110();
    virtual void v114(); virtual void v118(); virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128();
    virtual void v12c(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140();
    virtual void v144(); virtual void v148(); virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158();
    virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c();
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
    virtual void v2dc(); virtual void v2e0(); virtual void v2e4(); virtual void v2e8();
    virtual void Retry_2EC();   // +0x2EC
    virtual unsigned char Reach_2F0(T53ECA0Obj* t, float a2, float a3);   // +0x2F0
    int id_04;                    // +0x04
    void* master_08;              // +0x08
    RGE_Player* player_0c;     // +0x0C
    RGE_Sprite* task_10;         // +0x10
    int pad_14;
    T53ECA0Tasks* tasks_18;       // +0x18
    int pad_1c;
    T53ECA0Obj* holder_20;        // +0x20
    T49AD80List* group_24;       // +0x24
    char pad_28[0x48 - 0x28];
    unsigned char state_48;       // +0x48
    void* AI_52BDA0();
    unsigned char M_52B840(int a1);
};
class T53ECA0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                     // +0x10
};
class C_vt628280_53ECA0 {
public:
    V53E9B0_10(a) V53E9B0_10(b) virtual void c0();
    virtual void SetTarget_54(T53ECA0Obj* t);              // +0x54
    virtual void SetTarget2_58(T53ECA0Obj* t);             // +0x58
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T53ECA0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53ECA0Obj* target_10;        // +0x10
    T53ECA0Obj* target2_14;       // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    char pad_30[0x34 - 0x30];
    T53ECA0List* actions_34;      // +0x34
    char Update_53ECA0();
};
#endif

// 0x53F020 — helper test then nested field at +0xc8.
#include "app/C_vt61C62C.hpp"
#include "sim/Aa53F020.hpp"
#include "sim/Bb53F020.hpp"
#include "sim/Cc53F020.hpp"

// 0x53F040 — helper test then nested field at +0x18.
#include "app/C_vt61C62C.hpp"
#include "sim/Bb53F040.hpp"
#include "sim/Cb53F040.hpp"

// 0x53F070 — vtable +0x2C: report event 0x1F9/0x277 for a unit with an AI
// (unit vtable +0x170), then code 1.
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

// 0x53F200 — release the work target: a unit carrying resource 0x39 (gold
// cart) that can scatter (0x52B840) sends its first garrisoned unit to the
// nearest type-0x6D (else class-3) site of that unit's player; otherwise
// every garrisoned unit is ejected (slots +0xE4, +0x70). Then drop the cargo
// (unit slot +0x88).
class U53F200;
class F53F200 {
public:
    U53F200* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
    U53F200* Find_49AAD0(int cls, float x, float y, int a4, int a5, int a6);
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct L53F200 { U53F200** items; int count; };
class U53F200 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void Eject2_70();   // +0x70
    virtual void v1d(); virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void Drop_88(int a, float b);   // +0x88
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void MoveTo_A0(int a, float x, float y, float d);   // +0xA0
    virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e();
    virtual void v2f(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void Eject_E4();   // +0xE4
    virtual void v3a(); virtual void v3b(); virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v4a(); virtual void v4b();
    virtual void v4c(); virtual void v4d(); virtual void v4e(); virtual void v4f(); virtual void v50(); virtual void v51();
    virtual void Leave_148(int a);   // +0x148
    unsigned char Scatter_52B840(int zone);
    char pad_04[0x0c - 0x04];
    RGE_Player* player_0c;           // +0x0C
    char pad_10[0x24 - 0x10];
    L53F200* list_24;             // +0x24 garrisoned units
    char pad_28[0x38 - 0x28];
    float x_38, y_3c;             // +0x38
    char pad_40[0x4c - 0x40];
    short res_4c;                 // +0x4C
};

#undef V53E9B0_10
#undef V628280_10

MATCH_FUNC(0x53E820)
TRIBE_Action_Kidnap* TRIBE_Action_Kidnap::Init_53E820(int a1, int a2)
{
    Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628280;
    this->actionType_04 = 0x87;
    return this;
}

MATCH_FUNC(0x53E850)
TRIBE_Action_Kidnap* TRIBE_Action_Kidnap::D_53E850(int flags)
{
    Init_53E8D0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x53E870)
C_vt628280_53E870::C_vt628280_53E870(void* unit, void* target)
    : B53E870Action(unit, 1)
{
    code_04 = 0x87;
    M_409AD0(target);
}
#endif

MATCH_FUNC(0x53E8D0)
void TRIBE_Action_Kidnap::Init_53E8D0()
{
    *(int*)((char*)this) = 0x628280;
    Dtor_409630();
}

MATCH_FUNC(0x53E8E0)
void TRIBE_Action_Kidnap::Activate_53E8E0(char ok)
{
    if (ok) {
        if (!target_10) {
            SetState_4015F0(0xd);
            return;
        }
        if (actor_08->GetAI_52BDA0()) {
            ((T628280Sound*)actor_08->GetAI_52BDA0())->SetOrder_412BE0(0x2db);
            ((T628280Sound*)actor_08->GetAI_52BDA0())->SetAction_412BF0(0x277);
        }
        RGE_Action_Object* o = (RGE_Action_Object*)target_10;
        RGE_Action_Object* p = o;
        if (o->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->field_1c4)
            p = ((TRIBE_Building_Object*)o)->field_1c4;
        RGE_Action_Object* u = actor_08;
        if (o->owner_0c == u->owner_0c && p->master_08->id_10 == 0x6d && u->attribute_type_held_4c == 0x39) {
            SetTarget2_409B50(o);
            SetTarget_402960(0);
            SetState_4015F0(8);
            return;
        }
        M_53F200();
        SetState_4015F0(4);
    }
}

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x53E9B0)
void TRIBE_Action_Kidnap::SetState_53E9B0(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 4:
        if (target_10) {
            targetX_20 = (target_10)->world_x_38;
            targetY_24 = ((RGE_Static_Object*)((RGE_Action_Object*)target_10))->world_y_3c;
            targetZ_28 = (target_10)->world_z_40;
            T53E9B0Move* a = new T53E9B0Move(actor_08, ((RGE_Action_Object*)target_10), 0.2f, this->M_53F020());
            if (a) {
                subActions_34->Prepend_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
        }
        if (actor_08->GetAI_52BDA0())
            ((RGE_Static_Object*)actor_08)->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x277, 0, 0);
        SetState_4015F0(0xd);
        break;
    case 6:
        actor_08->SetGraphic_52A380(this->M_53F020());
        break;
    case 7:
        actor_08->SetGraphic_52A380(this->Get_53F060());
        break;
    case 8:
        SetTarget_402960(0);
        if (((RGE_Static_Object*)actor_08)->attribute_type_held_4c == 0x39) {
            SetTarget2_409B50((RGE_Action_Object*)((T53E9B0Sites*)((RGE_Static_Object*)actor_08)->owner_0c->list_78)->NearestReachable_49A6F0(0x6d, -1, actor_08->world_x_38, ((RGE_Static_Object*)actor_08)->world_y_3c, 1, 2, 0));
            if (target2_14) {
                T53E9B0Move* a = new T53E9B0Move(actor_08, target2_14, 0.2f, this->M_53F020());
                if (a) {
                    subActions_34->Prepend_405F00(a);
                    a->SetByte_409E10(1);
                    timer_2C = 0;
                    return;
                }
            }
        }
        SetState_4015F0(2);
        break;
    case 11: {
        T53E9B0Move* a = new T53E9B0Move(actor_08, targetX_20, targetY_24, targetZ_28, 0.2f, this->M_53F020());
        if (a) {
            subActions_34->Prepend_405F00(a);
            a->SetByte_409E10(1);
            return;
        }
        SetState_4015F0(2);
        break;
    }
    case 2:
        if (((RGE_Static_Object*)actor_08)->attribute_type_held_4c == 0x39)
            actor_08->SetGraphic_52A380(this->M_53F040());
        else
            SetState_4015F0(0xd);
        break;
    case 1:
    case 13:
    case 14:
        actor_08->SetGraphic_52A380(this->M_53F040());
        break;
    }
}
#endif
#undef V53E9B0_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#ifndef MATCHED_NATIVE
// WIP: 47 instructions differ (was 52; permute: parenthesised Get_5EA420 negation and replaced return 0 with break in case 6 guard, equivalent to final return 0). Left: remaining register/scheduling differences.
// WIP 2026-12-17 (Scripts/guided_search.py) blk 9 -> 1: case 11 ends with `break` (shared final return 0); left: which SetState arm keeps the inline `xor al,al; ret` tail (6 vs 8).
// blk-near 2026-12-18: 6 tries + guided_search, best blk 1 (baseline), no drop.
// Left: shared return tail sits after SetState(8) (case7) vs orig after SetState(6) (case4 inner 1/2).
// Tried case4 explicit return (1), case8 break (1), case7 goto done label (9), case7 return 0 (28),
// inner switch case order swap (18), case7 condition operand swap (13).
// close-wave 2026-12-18: an explicit `default: return 0;` (anywhere in the switch, or case 4 falling
// into it) puts the shared `xor al,al; ret` after case 4's SetState(6) like the orig and gives case 6
// its own AI test and case 8 its own SetState(8) copies, but the epilog join's pred list turns
// ascending (jumps.sh), so the fail tail is kept in case 11 (L343) instead of case 7's attach fail:
// best blk 7 (case 11 return 0, case 4 inner fail break, case 6 fail return 0). About 850
// return/break combinations over the fail copies and exits (scripted): nothing below 7. Inverted case 7 test, inner
// default:, explicit if-return forms: all 1 (C1 normalises them).
WIP_FUNC(0x53ECA0)
char C_vt628280_53ECA0::Update_53ECA0()
{
    if (target_id_18 != -1 && !unit_08->player_0c->world_8c->GetObject_5EA420(target_id_18))
        SetTarget_54(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target_10 && target_10->holder_20 && target_10->holder_20 != unit_08)
        SetTarget_54(0);
    if (target2_id_1c != -1 && (!unit_08->player_0c->world_8c->GetObject_5EA420(target2_id_1c)))
        SetTarget2_58(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    unsigned char st;
    switch (state_0c) {
    case 11:
        st = actions_34->Status_10();
        if (st <= 0 || st > 5)
            break;
        if (unit_08->AI_52BDA0())
            unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
        SetState_5C(0xd);
        break;
    case 4:
        if (!target_10) {
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(0xd);
            return 0;
        }
        switch (actions_34->Status_10()) {
        case 3:
        case 4:
        case 5:
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(0xd);
            return 0;
        case 1:
        case 2:
            SetState_5C(6);
            break;
        }
        break;
    case 6:
        if (!target_10) {
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(0xd);
            break;
        }
        if (unit_08->Reach_2F0(target_10, 0, 0))
            SetState_5C(7);
        break;
    case 7:
        if (!target_10) {
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(0xd);
            return 0;
        }
        if (!target_10->holder_20) {
            target_10->Attach_E0(unit_08, 0);
            if (target_10->holder_20 != unit_08) {
                if (unit_08->AI_52BDA0())
                    unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
                SetState_5C(0xd);
                return 0;
            }
            unit_08->Res_88(0x39, 1.0f);
            return 0;
        }
        if (unit_08->tasks_18->Has_28(unit_08->task_10) == 1 || !(unit_08->task_10->field_70 & 1))
            SetState_5C(8);
        break;
    case 8:
        if (!target2_14) {
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(8);
            return 0;
        }
        if (timer_2c > 0.0f) {
            timer_2c -= unit_08->player_0c->world_8c->delta_sec_a8;
            if (!(timer_2c > 0.0f)) {
                SetState_5C(8);
                return 0;
            }
        }
        switch (actions_34->Status_10()) {
        case 3:
        case 4:
        case 5:
            timer_2c = 3.0f;
            unit_08->Retry_2EC();
            return 0;
        case 1:
        case 2: {
            T49AD80List* g = unit_08->group_24;
            if (g && g->count_4 > 0 && (target_10 = *((T53ECA0Obj**)g->data_0)) != 0) {
                if (unit_08->M_52B840(-1) > 0)
                    target_10->Own_4C(unit_08->player_0c);
                SetTarget_54(0);
                unit_08->Res_88(-1, 0);
                if (unit_08->AI_52BDA0())
                    unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fa, 0x277, 0, 0);
                SetState_5C(1);
                return 0;
            }
            if (unit_08->AI_52BDA0())
                unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x277, 0, 0);
            SetState_5C(0xd);
            break;
        }
        }
        break;
    case 1:
        return 1;
    case 13:
        return 3;
    }
    return 0;
}
#endif
#undef V53E9B0_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
MATCH_FUNC(0x53F020)
int TRIBE_Action_Kidnap::M_53F020()
{
    int r = ((RGE_Action_Bird*)this)->M_409A10();
    if (r)
        return r;
    return ((Cc53F020*)this->actor_08->master_08)->field_c8;
}
#undef V53E9B0_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
MATCH_FUNC(0x53F040)
int TRIBE_Action_Kidnap::M_53F040()
{
    int r = ((RGE_Action_Bird*)this)->M_409A10();
    if (r)
        return r;
    return ((Cb53F040*)this->actor_08->master_08)->field_18;
}
#undef V53E9B0_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x53F060)
int TRIBE_Action_Kidnap::Get_53F060()
{
    int* p = ((int *)actor_08->master_08);
    return *(int*)((char*)p + 0x11c);
}
#undef V53E9B0_10
#undef V628280_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x53F070)
int TRIBE_Action_Kidnap::Stop_53F070()
{
    if (actor_08->GetAI_52BDA0())
        ((RGE_Static_Object*)actor_08)->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x277, 0, 0);
    SetState_4015F0(1);
    return 1;
}
#undef V53E9B0_10
#undef V628280_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x53F0B0 — vtable +0x30 (new target while carrying): drop at o (code 8)
// or move to the point (code 0xB).
MATCH_FUNC(0x53F0B0)
int TRIBE_Action_Kidnap::MoveTo_53F0B0(RGE_Action_Object* o, float x, float y, float z)
{
    RGE_Action_Object* p = o;
    if (o) {
        if (o->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->field_1c4)
            p = ((TRIBE_Building_Object*)o)->field_1c4;
        RGE_Action_Object* u = actor_08;
        if (o->owner_0c == u->owner_0c && p->master_08->id_10 == 0x6d && u->attribute_type_held_4c == 0x39) {
            SetTarget_402960(0);
            SetTarget2_409B50(o);
            SetState_4015F0(8);
            return 1;
        }
    }
    SetTarget_402960(0);
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetState_4015F0(0xb);
    return 1;
}
#undef V53E9B0_10
#undef V628280_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x53F150 — vtable +0x34: as 0x53F0B0 but keeps a current target and
// reports failure (0) instead of moving.
MATCH_FUNC(0x53F150)
int TRIBE_Action_Kidnap::Work_53F150(RGE_Action_Object* o, float x, float y, float z)
{
    if (o) {
        if (o == (RGE_Action_Object*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        if (o == (RGE_Action_Object*)target2_14 && state_0c == 8)
            return 1;
        RGE_Action_Object* p = o;
        if (o->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->field_1c4)
            p = ((TRIBE_Building_Object*)o)->field_1c4;
        RGE_Action_Object* u = actor_08;
        if (o->owner_0c == u->owner_0c && p->master_08->id_10 == 0x6d && u->attribute_type_held_4c == 0x39) {
            SetTarget_402960(0);
            SetTarget2_409B50(o);
            SetState_4015F0(8);
            return 1;
        }
    }
    return 0;
}
#undef V53E9B0_10
#undef V628280_10

#ifndef MATCHED_NATIVE
#define V53E9B0_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#endif
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x53F200)
void TRIBE_Action_Kidnap::M_53F200()
{
    U53F200* u = (U53F200*)actor_08;
    if (u->res_4c == 0x39) {
        U53F200* o;
        if (u->list_24 && u->list_24->count > 0)
            o = u->list_24->items[0];
        else
            o = 0;
        if (u->Scatter_52B840(-1) > 0) {
            if (o) {
                U53F200* t = ((F53F200*)o->player_0c->list_78)->Find_49A920(0x6d, -1.0f, -1.0f, 0, 0, 0);
                if (!t) {
                    t = ((F53F200*)o->player_0c->list_78)->Find_49AAD0(3, -1.0f, -1.0f, 0, 2, 0);
                    if (!t)
                        goto DROP;
                }
                o->Leave_148(1);
                o->MoveTo_A0(0, t->x_38, t->y_3c, 0);
            }
        } else {
            L53F200* l = ((U53F200*)actor_08)->list_24;
            if (l && l->count > 0) {
                for (int i = l->count - 1; i >= 0; i--) {
                    U53F200* g = ((U53F200*)actor_08)->list_24->items[i];
                    g->Eject_E4();
                    g->Eject2_70();
                }
            }
        }
    }
DROP:
    ((U53F200*)actor_08)->Drop_88(-1, 0);
}
#undef V53E9B0_10
#undef V628280_10
