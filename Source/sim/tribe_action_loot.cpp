// tribe_action_loot.cpp: TU207 of the original link order (0x541250-0x542A50), medium confidence; name: inferred: core vt:0x6286E8 TRIBE_Action_Loot.
// Classes: vt:0x6286E8 nv:0x542410; TRIBE action code 0x7A (122)
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_542410.cpp, Source/sim/C_vt6286E8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt6286E8.cpp
// TRIBE_Action_Loot — see C_vt6286E8.hpp.
#include "C_vt6286E8.hpp"
#include "crt/crt_callees.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x541250 / 0x5412E0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x6286E8, code 0x7A. The unit ctor aims at the
// target and keeps its object id; type kind 1 tells the unit's sound object
// 0x2DB/0x277.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
class T541250Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T541250Unit {
public:
    T541250Sound* Get_52BDA0();
};
#include "ui/C_vt621200.hpp"   // folded: T541250Master, T5415A0Master
class T541250Target {
public:
    char pad_00[8];
    RGE_Master_Static_Object* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c, z_40;       // +0x38
};
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "app/C_vt61CAB4.hpp"
class T541250Action {
public:
    T541250Action(int file, int unit, int a3);
    T541250Action(int unit, int a2);
    ~T541250Action();
    virtual void V0();
    void Hook_409AD0(T541250Target* target);
    short code_04;                // +0x04
    short pad_06;
    T541250Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    RGE_Task* type_30;         // +0x30
    char pad_34[0x40 - 0x34];
    int target_id_40;             // +0x40
};
class C_vt6286E8_541250 : public T541250Action {
public:
    C_vt6286E8_541250(int file, int unit);
};

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
class Td5413b0 {
public:
    void Other_5413b0();
};

#ifndef MATCHED_NATIVE

class C_vt6286E8_5412E0 : public T541250Action {
public:
    C_vt6286E8_5412E0(int unit, RGE_Task* type, T541250Target* target);
};

class T5429A0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32();
    virtual bool M_84();  // +0x84
    virtual void Set_88(short a, float b);  // +0x88
    virtual void Add_8C(float v, char add, char clamp);  // +0x8C
    virtual void u090(); virtual void u094(); virtual void u098(); virtual void u09c();
    virtual void u0a0(); virtual void u0a4(); virtual void u0a8(); virtual void u0ac();
    virtual void u0b0(); virtual void u0b4(); virtual void u0b8(); virtual void u0bc();
    virtual void u0c0(); virtual void u0c4(); virtual void u0c8(); virtual void u0cc();
    virtual void u0d0(); virtual void u0d4(); virtual void u0d8(); virtual void u0dc();
    virtual void u0e0(); virtual void u0e4(); virtual void u0e8(); virtual void u0ec();
    virtual void u0f0(); virtual void u0f4(); virtual void u0f8(); virtual void u0fc();
    virtual void u100(); virtual void u104(); virtual void u108(); virtual void u10c();
    virtual void u110(); virtual void u114(); virtual void u118(); virtual void u11c();
    virtual void u120(); virtual void u124(); virtual void u128(); virtual void u12c();
    virtual void u130(); virtual void u134(); virtual void u138(); virtual void u13c();
    virtual void u140(); virtual void u144(); virtual void u148(); virtual void u14c();
    virtual void u150();
    virtual bool M_154(int id);  // +0x154
    virtual void u158(); virtual void u15c(); virtual void u160(); virtual void u164();
    virtual void u168(); virtual void u16c();
    virtual void Note_170(int a, int b, int c, int d, int e, int f);  // +0x170
    virtual void u174(); virtual void u178(); virtual void u17c(); virtual void u180();
    virtual void u184(); virtual void u188(); virtual void u18c(); virtual void u190();
    virtual void u194(); virtual void u198(); virtual void u19c(); virtual void u1a0();
    virtual void u1a4(); virtual void u1a8(); virtual void u1ac(); virtual void u1b0();
    virtual void u1b4(); virtual void u1b8(); virtual void u1bc(); virtual void u1c0();
    virtual void u1c4(); virtual void u1c8(); virtual void u1cc(); virtual void u1d0();
    virtual void u1d4(); virtual void u1d8(); virtual void u1dc(); virtual void u1e0();
    virtual void u1e4(); virtual void u1e8(); virtual void u1ec(); virtual void u1f0();
    virtual void u1f4(); virtual void u1f8(); virtual void u1fc(); virtual void u200();
    virtual void u204(); virtual void u208(); virtual void u20c(); virtual void u210();
    virtual void u214(); virtual void u218(); virtual void u21c(); virtual void u220();
    virtual void u224(); virtual void u228(); virtual void u22c(); virtual void u230();
    virtual void u234(); virtual void u238(); virtual void u23c(); virtual void u240();
    virtual void u244(); virtual void u248(); virtual void u24c(); virtual void u250();
    virtual void u254(); virtual void u258(); virtual void u25c(); virtual void u260();
    virtual void u264(); virtual void u268(); virtual void u26c(); virtual void u270();
    virtual void u274(); virtual void u278(); virtual void u27c(); virtual void u280();
    virtual void u284(); virtual void u288(); virtual void u28c(); virtual void u290();
    virtual void u294(); virtual void u298(); virtual void u29c(); virtual void u2a0();
    virtual void u2a4(); virtual void u2a8(); virtual void u2ac(); virtual void u2b0();
    virtual void u2b4(); virtual void u2b8(); virtual void u2bc(); virtual void u2c0();
    virtual void u2c4(); virtual void u2c8(); virtual void u2cc(); virtual void u2d0();
    virtual void u2d4(); virtual void u2d8(); virtual void u2dc(); virtual void u2e0();
    virtual void u2e4(); virtual void u2e8();
    virtual void Stop_2EC();  // +0x2EC
    virtual char Turn_2F0(T5429A0Unit* t, float x, float y);  // +0x2F0
    virtual void u2f4(); virtual void u2f8(); virtual void u2fc(); virtual void u300();
    virtual void u304(); virtual void u308(); virtual void u30c(); virtual void u310();
    virtual void u314(); virtual void u318(); virtual void u31c(); virtual void u320();
    virtual void u324(); virtual void u328(); virtual void u32c(); virtual void u330();
    virtual void u334();
    virtual void Hit_338(T5429A0Unit* t, T5429A0Unit* u);  // +0x338
    virtual void u33c(); virtual void u340(); virtual void u344(); virtual void u348();
    virtual void u34c(); virtual void u350(); virtual void u354(); virtual void u358();
    virtual void u35c();
    virtual void Refresh_360();  // +0x360
    int id_04;                    // +0x04
    class TRIBE_Master_Building_Object* master_08; // +0x08
    class T541A80Player* owner_0c;  // +0x0C
    char pad_10[0x20 - 0x10];
    void* f20;                    // +0x20 holder
    char pad_24[0x44 - 0x24];
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    char pad_4e[0x170 - 0x4e];
    short carry_170[6];           // +0x170 (indexed by 0x536FF0)
    char pad_17c[0x1c4 - 0x17c];
    T5429A0Unit* f1c4;            // +0x1C4 transport
    short Group_536FF0(int res);  // 0x536FF0 (TRIBE_Building_Object)
    int GroupIdInv_537090(int i);          // 0x537090 (TRIBE_Building_Object)
    void ResetReload_435830();              // 0x435830
    float Dist_52B460(T5429A0Unit* o); // 0x52B460 (RGE_Static_Object)
};
// local view kept: the unit type / player / world slots 0x541A80 reads have no shared typed header.
#include "sim/C_vt62B0A8.hpp"   // folded: T6205D0Type, DmMaster, O5AADType, T541A80Master, TlMaster62B214
#include "types/engine-late/C_cluster_5EA420.h"
class T541A80Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c();
    virtual void p010(); virtual void p014(); virtual void p018(); virtual void p01c();
    virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c();
    virtual void p030(); virtual void p034(); virtual void p038(); virtual void p03c();
    virtual void p040(); virtual void p044(); virtual void p048(); virtual void p04c();
    virtual void p050(); virtual void p054();
    virtual void Credit_58(int id, int res, int amount);  // +0x58
    virtual void p05c(); virtual void p060(); virtual void p064(); virtual void p068();
    virtual void p06c(); virtual void p070(); virtual void p074();
    virtual void Add_78(short res, float v, int z);  // +0x78
    char pad_04[0x8c - 0x04];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0xa8 - 0x90];
    float* res_a8;                // +0xA8
    int M_48F970();
};
// 0x5413B0 — dtor: release the work target (0x5429A0), stop the unit's work
// sound for kind-1 types, then the base action dtor 0x409630.
class C_vt6286E8_5413B0 : public T541250Action {
public:
    ~C_vt6286E8_5413B0();
};

// 0x541440 — clear the work target and pick a drop site: a unit drop (code 8)
// when the target's site is the unit's player and carries the matching resource
// (kind-0x50 transports looked through), code 3 when no target/flag, code 4
// when the site/resource mismatches, code 0xD for resource 0x39.
// WIP: block layout now matches (nested ifs, fail arms last); registers only:
// the orig gives the drop id eax and the switch index / owner temps edi
// (pushed around the switch only); ours colours the switch temp first (eax,
// prio 14) and the id later (edi, prio 11), so edi is saved at entry. Tried
// an int index local, a static inline DropId helper, permute.py (no gain).
// Older: goto-label/inline-arm variants kept the fail-3 blocks inline (+86 B).
#include "globals.hpp"

// 0x5415A0 — vtable +0x5C: store the state; 3 reports 0x202/0x261 for
// kind-0 types with +0x28 set and waits 10 s, 2/1/13/14 idle the unit
// (0x542680 task; 2 also drops both targets and the goal), 11/15 / 4 queue a
// move to the goal point / target (range type +0x24), 6 starts the work task
// (0x542660), 7 releases the work target and starts the type's +0x38 task,
// 8 heads for the nearest own drop site for the carried resource (no site ->
// report 0x203/0x261, state 2; empty-handed -> state 3).
class RGE_Static_Object;
class T5415A0Sites { public: RGE_Static_Object* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, int a7); };
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
#include "ui/C_vt621200.hpp"   // folded: T541250Master, T5415A0Master
#include "sim/C_vt627094.hpp"   // folded: T5415A0Obj
class T5415A0Move {
public:
    T5415A0Move(RGE_Action_Object* unit, RGE_Static_Object* target, float range, int a4);   // 0x407460 move to an object (any object)
    T5415A0Move(RGE_Action_Object* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};

// 0x541A80 — vtable +0x28 update of the work/gather action: drop vanished or
// dead targets, then run the state machine (3 wait/notify, 11/15 queued-move
// status, 4 approach, 6 face, 7 work: take resource from the target into the
// unit's carry, 8 return/drop at the site, 13 failed).
// WIP (full size, same block layout): three register-choice misses left.
// (a) state-11 inner case 1/2/5 SetCode(3) loads the vptr into eax (orig edx),
// so VC6 cross-jumps the 'retry' SetCode(3) there (long jne) instead of into
// case 6's copy (+4 bytes). (b) else branch (res != 0xC): the (short)u->f44
// gives movsx ecx,ax (orig eax), flipping eax/edx in the next 8 vtable loads
// (incl. the state-8 Status/Stop copies). (c) state 8's !target2_14 SetCode(8)
// stays inline; the orig cross-jumps it into state 7's copy (a goto in either
// direction makes VC6 lay the shared block in case 8). Fixed so far: case 3
// goto retry, if/else got arms (VC6 tail-duplicates SetCode(8)), local su keeps
// the 3/4/5 Stop copy apart from the dist>1 copy. permute.py: no real gain.
// Batch 46: (a) is one round-robin pick missing between the 0xF copy (edx) and
// the 1/2/5 SetCode(3) (orig edx too, so a block VC6 later deletes sits there
// in the original). Writing the retry code out in state-11 case 3 gives that
// pick (SetCode(3) -> edx, its retry SetCode(3) jumps into case 6's copy like
// the original) but its SetCode(0xd) copy then survives and case 4's retry
// merges into it: net worse (normalized diff 107 -> 135), reverted.

#endif

#ifndef MATCHED_NATIVE
// 0x5426A0 — vtable +0x30: a drop site of the unit's player (type 0x6D or
// the carried resource's site, through a transport's +0x1C4) while carrying
// (code 8 via slot +0x58); else move to the point (code 0xF). Kind-0 types
// also drop the work target.
#include "sim/TActionView.hpp"
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class U6286E8 {
public:
    char pad_00[8];
    RGE_Master_Static_Object* master_08;     // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    U6286E8* f1c4;                // +0x1C4 transport
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
class C_vt6286E8_5426A0 : public RGE_Action {
public:
    RGE_Task* Type() { return this->task_30; }
    U6286E8* Unit() { return (U6286E8*)actor_08; }
    int DropId() {
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
    int MoveTo_5426A0(U6286E8* o, float x, float y, float z);
    int Work_542800(U6286E8* o, float x, float y, float z);
};

#endif

// ---- from Source/sim/C_cluster_542410.cpp
// C_cluster_542410 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_542410.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include "sim/Aa53F020.hpp"
#include "sim/Bb53F020.hpp"
#include "sim/Cc53F020.hpp"
#include "sim/Bb53F040.hpp"
#include "sim/Cb53F040.hpp"

// 0x542410 — work rate for a carrying class-4 unit by resource (+0x4C):
// the world rate table (+0x44) has one column set for the listed builder /
// shore types and one for the rest; 0 when not carrying or no match.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class T542410Rates {
public:
    char pad_0000[0x1904];
    int r1904, pad_1908, r190c, pad_1910, r1914;     // +0x1904..
    char pad_1918[0x1e78 - 0x1918];
    int r1e78;                    // +0x1E78
    char pad_1e7c[0x1e8c - 0x1e7c];
    int r1e8c, pad_1e90, r1e94, r1e98, pad_1e9c, r1ea0;   // +0x1E8C..
    char pad_1ea4[0x2288 - 0x1ea4];
    int r2288, r228c;             // +0x2288
};
#include "engine-late/C_vt62D238.hpp"   // folded: T542410World
#include "ui/C_vt621200.hpp"   // folded: T542410Master
class T542410Unit {
public:
    char pad_00[8];
    RGE_Master_Static_Object* master_08;     // +0x08
    char pad_0c[0x44 - 0x0c];
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
};
static inline T542410Rates* Rates542410() { return ((T542410Rates*)g_game_6645c4->world_41C->sprites_44); }

// 0x542660 — helper test then nested field at +0xc8.
#include "sim/C_cluster_542410.hpp"

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x541250)
C_vt6286E8_541250::C_vt6286E8_541250(int file, int unit)
    : T541250Action(file, unit, 1)
{
    code_04 = 0x7a;
    sub_4BE980(file, &target_id_40, 4);
}
#endif

MATCH_FUNC(0x5412C0)
TRIBE_Action_Loot* TRIBE_Action_Loot::D_5412C0(int flags)
{
    ((Td5413b0*)this)->Other_5413b0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5412E0)
C_vt6286E8_5412E0::C_vt6286E8_5412E0(int unit, RGE_Task* type, T541250Target* target)
    : T541250Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x7a;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        target_id_40 = target->master_08->id_10;
    }
    if (type_30->gatherType_30 == 1 && unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5413B0)
C_vt6286E8_5413B0::~C_vt6286E8_5413B0()
{
    ((TRIBE_Action_Loot*)this)->Release_5429A0(1);
    if (type_30->gatherType_30 == 1 && unit_08->Get_52BDA0()) {
        RGE_Action_Object* u = (RGE_Action_Object*)unit_08;
        u->Notify_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x541440)
void TRIBE_Action_Loot::Activate_541440(char a)
{
    Release_5429A0(0);
    T5429A0Unit* unit = (T5429A0Unit*)actor_08;
    short res = unit->res_4c;
    if (res == 0x39) {
        SetState_4015F0(0xd);
        return;
    }
    if (a) {
        T5429A0Unit* o = (T5429A0Unit*)target_10;
        if (o) {
            T5429A0Unit* p = o;
            if (o->master_08->type_04 == 0x50 && o->f1c4)
                p = o->f1c4;
            int id = -1;
            switch (res) {
            case 2:
                id = 0x248;
                break;
            case 3:
                id = 0x248;
                break;
            case 56:
                id = 0x248;
                break;
            case 1:
                id = 0x232;
                break;
            case 0:
                id = 0x44;
                break;
            }
            if (o->owner_0c == unit->owner_0c) {
                int tid = p->master_08->id_10;
                if ((tid == 0x6d || tid == id) && unit->f44 > g_flt_0_61c584) {
                    SetTarget2_409B50((RGE_Action_Object*)o);
                    SetTarget_402960(0);
                    targetX_20 = -1.0f;
                    targetY_24 = -1.0f;
                    targetZ_28 = -1.0f;
                    SetState_4015F0(8);
                    return;
                }
            }
            SetState_4015F0(4);
            return;
        }
        SetState_4015F0(3);
        return;
    }
    SetState_4015F0(3);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5415A0)
void TRIBE_Action_Loot::SetState_5415A0(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        if (task_30->gatherType_30 != 0 || !task_30->autoSearch_28) {
            SetState_4015F0(2);
            return;
        }
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x261, target_id_40, 0);
        timer_2C = -10.0f;
        actor_08->SetGraphic_52A380(Idle_542680());
        break;
    case 2:
        timer_2C = 0;
        actor_08->SetGraphic_52A380(Idle_542680());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        break;
    case 11:
    case 15: {
        timer_2C = 0;
        T5415A0Move* a = new T5415A0Move(actor_08, targetX_20, targetY_24, targetZ_28, task_30->workRange_24, Task_542660());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        break;
    }
    case 4: {
        timer_2C = 0;
        if (!target_10) {
            SetState_4015F0(0xd);
            return;
        }
        targetX_20 = (target_10)->world_x_38;
        targetY_24 = ((RGE_Static_Object*)((RGE_Action_Object*)target_10))->world_y_3c;
        targetZ_28 = (target_10)->world_z_40;
        T5415A0Move* a = new T5415A0Move(actor_08, ((RGE_Action_Object*)target_10), task_30->workRange_24, Task_542660());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        break;
    }
    case 6:
        timer_2C = 0;
        actor_08->SetGraphic_52A380(Task_542660());
        break;
    case 7:
        if (task_30->gatherType_30 == 1)
            timer_2C = -3.0f;
        else
            timer_2C = 0;
        this->Release_5429A0(0);
        if (task_30->gatherType_30 == 1)
            actor_08->SetGraphic_52A380(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        break;
    case 8: {
        RGE_Static_Object* u = actor_08;
        if (u->attribute_amount_held_44 > 0.0f) {
            int site = -1;
            switch (u->attribute_type_held_4c) {
            case 2:
            case 3:
            case 0x38:
                site = 0x248;
                break;
            case 1:
                site = 0x232;
                break;
            case 0:
                site = 0x44;
                break;
            }
            SetTarget2_409B50((RGE_Action_Object*)((T5415A0Sites*)u->owner_0c->list_78)->NearestReachable_49A6F0(0x6d, site, u->world_x_38, u->world_y_3c, 1, 2, 0));
            if (target2_14) {
                T5415A0Move* a = new T5415A0Move(actor_08, target2_14, task_30->workRange_24, Task_542660());
                if (!a) {
                    SetState_4015F0(2);
                    return;
                }
                subActions_34->Prepend_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
            actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x261, 0, 0);
            SetState_4015F0(2);
            return;
        }
        if (target_10 && (target_10)->attribute_amount_held_44 <= 0.0f && !u->M_407BC0((target_10)->master_08->id_10))
            SetTarget_402960(0);
        SetState_4015F0(3);
        break;
    }
    case 1:
    case 13:
    case 14:
        timer_2C = 0;
        actor_08->SetGraphic_52A380(Idle_542680());
        break;
    }
}
#endif

#ifndef MATCHED_NATIVE
// W11: `SetState_5C(3); break;` for the state-11 1/2/5 copy: the retry copy still
// merges into it (232). Recommend park.
// WIP: 24 instructions differ (was 43; permute: kept parens around t->f44 for gain; removed neutral pads, restored timer expand, kind comm, and amt if formatting). Left: register/scheduling differences.
// 2026-12-21 wave 3: `cap = (t->f44);` (permuter parens) is the fld/fstp copy; the original copies with
// mov ecx,[edi+0x44] = plain `cap = t->f44;`, but that costs 26 -> 45: the movsx after `cap -= q`'s ftol
// then takes ecx (orig eax), pickwhatif @85-1 -> 20. q spellings (no q, int q, cap = cap - ...) all equal.
// 2026-12-21 wave 4 (blk 26 -> 21): greedy break/return-0 flips over the 37 exits (scripted): case 6's
// !target_10 SetState(3) and case 7's gatherType 1 SetState(2) exits as `break`.
WIP_FUNC(0x541A80)
char TRIBE_Action_Loot::Update_541A80()
{
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((T5429A0Unit*)target_10)->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && ((T5429A0Unit*)target2_14)->state_48 >= 7)
        SetTarget2_409B50(0);
    if (target_10 && ((T5429A0Unit*)target_10)->f20 && ((T5429A0Unit*)target_10)->f20 != actor_08)
        SetTarget_402960(0);
    switch (state_0c) {
    case 3:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = -10.0f;
                actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x261, target_id_40, 0);
                return 0;
            }
        }
        break;
    case 11:
    case 15:
        switch (subActions_34->Status_10()) {
        case 4:
            SetTarget_402960(0);
            if (state_0c == 0xb) {
                SetState_4015F0(0xb);
                return 0;
            }
            SetState_4015F0(0xf);
            return 0;
        case 3:
            goto retry;
        case 1:
        case 2:
        case 5:
            if (state_0c == 0xb) {
                SetState_4015F0(3);
                return 0;
            }
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(1);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        }
        break;
    case 4:
        switch (subActions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            return 0;
        case 3:
        retry:
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(0xd);
                return 0;
            }
            SetState_4015F0(3);
            return 0;
        case 1:
        case 2:
            SetState_4015F0(6);
            return 0;
        }
        break;
    case 6:
        if (!target_10) {
            SetState_4015F0(3);
            break;
        }
        if (((T5429A0Unit*)actor_08)->Turn_2F0((T5429A0Unit*)target_10, 0, 0)) {
            if (task_30->gatherType_30 == 0) {
                if (!(target_10->attribute_amount_held_44 > 0.0f) && !actor_08->M_407BC0(target_10->master_08->id_10)) {
                    SetTarget_402960(0);
                    SetState_4015F0(3);
                    return 0;
                }
                SetState_4015F0(7);
                return 0;
            }
            SetState_4015F0(7);
            return 0;
        }
        break;
    case 7: {
        T5429A0Unit* t = (T5429A0Unit*)target_10;
        if (!t) {
            if (actor_08->attribute_amount_held_44 > 0.0f) {
                SetState_4015F0(8);
                return 0;
            }
            SetState_4015F0(3);
            return 0;
        }
        short list[6];
        short n;
        if (task_30->gatherType_30 == 1) {
            if (actor_08->IsReloaded_407B30()) {
                ((T5429A0Unit*)actor_08)->ResetReload_435830();
                ((T5429A0Unit*)actor_08)->Hit_338((T5429A0Unit*)target_10, (T5429A0Unit*)actor_08);
            }
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C >= 0.0f) {
                T5429A0Unit* t = (T5429A0Unit*)target_10;
                TRIBE_Master_Building_Object* m = t->master_08;
                float amt = (float)(rand_5FCA45() % 15) + 10.0f;
                if (amt < 10.0f)
                    amt = 10.0f;
                else if (amt > 25.0f)
                    amt = 25.0f;
                n = 0;
                for (int i = 0; i < 6; i++) {
                    if (m->looting_table_20e[i] == 1 && t->owner_0c->res_a8[t->GroupIdInv_537090(i)] > 0.0f)
                        list[n++] = (short)t->GroupIdInv_537090(i);
                }
                if (n > 0) {
                    short k = (short)(rand_5FCA45() % n);
                    if (k >= n)
                        k = n - 1;
                    short r = list[k];
                    if (r != -1) {
                        float* res = t->owner_0c->res_a8;
                        if (amt > res[r])
                            amt = res[r];
                        if (amt > 0.0f) {
                            res[r] -= amt;
                            ((T5429A0Unit*)actor_08)->Set_88(r, amt);
                            SetState_4015F0(8);
                            return 0;
                        }
                    }
                }
                SetState_4015F0(2);
                break;
            }
            break;
        }
        {
            T5429A0Unit* u = (T5429A0Unit*)actor_08;
            short res = t->res_4c;
            char got = 0;
            float cap = (float)u->master_08->resource_capacity_84;
            short g;
            int i;
            if (res == 0xc) {
                if (u->f44 > 0.0f) {
                    g = t->Group_536FF0(u->res_4c);
                    if (t->carry_170[g] > 0) {
                        cap = cap - (short)actor_08->attribute_amount_held_44;
                        got = 1;
                        if (g != -1)
                            goto have;
                    }
                }
                n = 0;
                for (i = 0; i < 6; i++) {
                    if (t->carry_170[i] > 0)
                        list[n++] = (short)i;
                }
                if (n <= 0)
                    goto done;
                {
                    short k = (short)(rand_5FCA45() % n);
                    if (k >= n)
                        k = n - 1;
                    g = list[k];
                }
                if (g == -1)
                    goto done;
            have:
                {
                    short c = t->carry_170[g];
                    float fc = (float)c;
                    if (cap > fc)
                        cap = fc;
                    if (cap <= 0.0f)
                        goto done;
                    t->carry_170[g] = c - (short)cap;
                    t->Add_8C(-cap, 1, 0);
                    t->Refresh_360();
                    if (got)
                        actor_08->SetAttr_52B350(cap, 1, 0);
                    else
                        ((T5429A0Unit*)actor_08)->Set_88(t->GroupIdInv_537090(g), cap);
                    SetState_4015F0(8);
                    return 0;
                }
            }
            if (u->f44 > 0.0f) {
                got = 1;
                short q = (short)u->f44;
                cap -= q;
            }
            if (cap > t->f44)
                cap = (t->f44);
            if (cap <= 0.0f)
                goto done;
            t->Add_8C(-cap, 1, 0);
            if (got)
                actor_08->SetAttr_52B350(cap, 1, 0);
            else
                ((T5429A0Unit*)actor_08)->Set_88(res, cap);
        done:
            SetState_4015F0(8);
            return 0;
        }
    }
    case 8:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(8);
                return 0;
            }
            break;
        }
        switch (subActions_34->Status_10()) {
        case 3:
        case 4:
        case 5: {
            T5429A0Unit* su = (T5429A0Unit*)actor_08;
            timer_2C = -3.0f;
            su->Stop_2EC();
            return 0;
        }
        case 1:
        case 2:
            if (!target2_14) {
                SetState_4015F0(8);
                return 0;
            }
            if (((T5429A0Unit*)actor_08)->Dist_52B460((T5429A0Unit*)target2_14) > 1.0) {
                timer_2C = -3.0f;
                actor_08->Set_48CBB0();
                return 0;
            }
            if (task_30->depositSnd_48)
                task_30->depositSnd_48->Play_51FF10(1, 0, 0, -1, -1);
            actor_08->attribute_amount_held_44 = (float)(int)(actor_08->attribute_amount_held_44 + 0.5f);
            ((T5429A0Unit*)actor_08)->owner_0c->Add_78(actor_08->attribute_type_held_4c, actor_08->attribute_amount_held_44, 1);
            ((T5429A0Unit*)actor_08)->owner_0c->Credit_58(actor_08->id_04, actor_08->attribute_type_held_4c, (int)actor_08->attribute_amount_held_44);
            ((T5429A0Unit*)actor_08)->Set_88(-1, 0);
            if (task_30->gatherType_30 == 1) {
                SetState_4015F0(1);
                return 0;
            }
            if (target_10) {
                SetTarget2_409B50(0);
                SetState_4015F0(4);
                return 0;
            }
            if (targetX_20 != -1.0f && targetY_24 != -1.0f && task_30->autoSearch_28) {
                SetState_4015F0(0xb);
                return 0;
            }
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(1);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        }
        break;
    case 1:
        return 1;
    case 13:
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x261, 0, 0);
        if (actor_08->owner_0c->Get_48F970() == 1) {
            SetState_4015F0(1);
            return 3;
        }
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

MATCH_FUNC(0x542410)
int C_cluster_542410::Rate_542410()
{
    T542410Unit* u = unit_08;
    if (u->carry_44 > 0.0f && u->master_08->cls_16 == 4) {
        short id = u->master_08->id_10;
        if (id != 0x53 && id != 0x7b && id != 0x7c && id != 0x7a && id != 0x103 && id != 0x78
            && id != 0x38 && id != 0x243 && id != 0x250 && id != 0x76 && id != 0x9c) {
            switch (u->res_4c) {
            case 1:
                return Rates542410()->r1ea0;
            case 2:
                return Rates542410()->r1e8c;
            case 56:
                return Rates542410()->r1e94;
            case 3:
                return Rates542410()->r228c;
            case 0:
                return Rates542410()->r1e98;
            }
        } else {
            switch (u->res_4c) {
            case 1:
                return Rates542410()->r190c;
            case 2:
                return Rates542410()->r1914;
            case 56:
                return Rates542410()->r1e78;
            case 3:
                return Rates542410()->r2288;
            case 0:
                return Rates542410()->r1904;
            }
        }
    }
    return 0;
}

// 0x542680 — helper test then nested field at +0x18.
MATCH_FUNC(0x542660)
int C_cluster_542410::M_542660()
{
    int r = (this)->Rate_542410();
    if (r)
        return r;
    return ((Cc53F020*)((*(Aa53F020 **)&this->unit_08))->field_08)->field_c8;
}

MATCH_FUNC(0x542680)
int C_cluster_542410::M_542680()
{
    int r = (this)->Rate_542410();
    if (r)
        return r;
    return ((Cb53F040*)((*(Aa53F020 **)&this->unit_08))->field_08)->field_18;
}

#ifndef MATCHED_NATIVE
// WIP: register roles only (as 0x549480): the DropId result should take ecx
// and the unit ebp; ours swaps them (permuter --types: no gain).
MATCH_FUNC(0x5426A0)
int C_vt6286E8_5426A0::MoveTo_5426A0(U6286E8* o, float x, float y, float z)
{
    U6286E8* p = o;
    if (o && o->master_08->type_04 == 0x50 && o->f1c4)
        p = o->f1c4;
    int id = DropId();
    if (o && o->owner_0c == Unit()->owner_0c) {
        int tid = p->master_08->id_10;
        if ((tid == 0x6d || tid == id) && Unit()->carry_44 > 0.0f) {
            if (o == (U6286E8*)target2_14 && state_0c == 8)
                return 1;
            if (Type()->gatherType_30 == 0) {
                SetTarget_402960(0);
                targetX_20 = -1.0f;
                targetY_24 = -1.0f;
                targetZ_28 = -1.0f;
            }
            SetTarget2_409B50((RGE_Action_Object*)o);
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    if (Type()->gatherType_30 == 0)
        SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x542800 — vtable +0x2C: work on object o: a drop site of the unit's player
// (as 0x5426A0, code 8); any other object becomes the work target (code 4,
// releasing the old one through 0x5429A0); no object moves (code 0xF).
// WIP: register roles only (as 0x5426A0): the original pushes ebx/ebp late
// around the drop-id switch, unit in ebp and the id in ecx; ours keeps the
// unit in ecx and the id in ebp (pushed at entry). Tried DropId helpers.
MATCH_FUNC(0x542800)
int C_vt6286E8_5426A0::Work_542800(U6286E8* o, float x, float y, float z)
{
    if (o) {
        if (o == (U6286E8*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6286E8* p = o;
        if (o->master_08->type_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        if (o->owner_0c == Unit()->owner_0c) {
            int tid = p->master_08->id_10;
            if (tid == 0x6d || tid == id) {
                if (Type()->gatherType_30 == 0) {
                    *(int*)&this->timer_2C = 0;
                    SetTarget_402960(0);
                    targetX_20 = -1.0f;
                    targetY_24 = -1.0f;
                    targetZ_28 = -1.0f;
                }
                SetTarget2_409B50((RGE_Action_Object*)o);
                SetState_4015F0(8);
                return 1;
            }
        }
        SetTarget_402960((RGE_Action_Object*)o);
        targetX_20 = o->x_38;
        targetY_24 = o->y_3c;
        targetZ_28 = o->z_40;
        SetTarget2_409B50(0);
        ((TRIBE_Action_Loot*)this)->Release_5429A0(0);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    if (Type()->gatherType_30 == 0)
        SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5429A0 — drop the carried resource (unit slot +0x88) unless the unit
// still works the target's matching resource (kind-0 types only).
// As 0x54A720: the `i != -1` arm falls through to the final drop (VC6
// duplicates that short tail back into the arm).
MATCH_FUNC(0x5429A0)
void TRIBE_Action_Loot::Release_5429A0(int all)
{
    T5429A0Unit* u = (T5429A0Unit*)actor_08;
    if (!(u->f44 > 0.0f)) {
        u->Set_88(-1, 0);
        return;
    }
    short r = u->res_4c;
    if (r == 0x39)
        return;
    if (!all) {
        T5429A0Unit* t = (T5429A0Unit*)target_10;
        if (t && task_30->gatherType_30 == 0) {
            if (t->res_4c == 0xc) {
                short i = t->Group_536FF0(r);
                if (i != -1) {
                    if (t->carry_170[i] > 0)
                        return;
                }
            } else if (r == t->res_4c) {
                return;
            }
        }
    }
    ((T5429A0Unit*)actor_08)->Set_88(-1, 0);
}
#endif
