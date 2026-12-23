// TacticalAIGroup — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt629C38.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include <stdlib.h>
#include "ui/C_cluster_494560.hpp"

// 0x56F9C0 — unit group ctor (view class with a real vptr; guest-only).
// +0x244..+0x24C is an int triple with its own zeroing inline ctor: that
// sub-object places its stores before the six -1.0f floats.
#ifndef MATCHED_NATIVE
extern unsigned int g_ai_group_bit_masks_629bb8[32];
class TPt_56F9C0 { public: TPt_56F9C0(int a); char pad[0x34]; };   // 0x4A6E60
class TFl_56F9C0 { public: unsigned int bits; TFl_56F9C0() : bits(0) {} void Set(unsigned int m) { bits |= m; } };
class C_vt629C38_56F9C0 {
public:
    virtual void v0();
    TPt_56F9C0 pts_04;            // +0x04
    int next_38, prev_3c;
    int id_40, f44, type_48, f4c;
    int units_50[40];
    int count_f0, f_f4, sub_f8, target_id_fc, f100;
    float target_x_104, target_y_108, target_z_10c;
    int f110;
    float x_114, y_118, z_11c;
    int f120, f124, f128, f12c, time_130;
    char task_repeat_134;
    int f138;
    int f13c[20];
    int f18c, time_190;
    float f194, f198, f19c;       // +0x194 group centre (float: 0x571620 fld)
    TFl_56F9C0 flags_1a0;
    int f1a4[40];
    struct I3 { int a, b, c; I3() : a(0), b(0), c(0) {} } f244;   // +0x244
    int f250, f254;
    C_vt629C38_56F9C0();
};
MATCH_FUNC(0x56F9C0)
C_vt629C38_56F9C0::C_vt629C38_56F9C0()
    : pts_04(-1), id_40(-1), f44(0), type_48(-1), f4c(-1), count_f0(0), f_f4(0), sub_f8(0),
      target_id_fc(-1), f100(-1), f124(0), f128(-1), f12c(-1), time_130(0), task_repeat_134(0), f138(0),
      f18c(-1), time_190(0), f194(0), f198(0), f19c(0), f250(0)
{
    target_x_104 = -1.0f; target_y_108 = -1.0f; target_z_10c = -1.0f; x_114 = -1.0f; y_118 = -1.0f; z_11c = -1.0f;
    int i;
    for (i = 0; i < 40; i++) {
        units_50[i] = -1;
        f1a4[i] = 0;
    }
    for (i = 0; i < 20; i++)
        f13c[i] = -1;
    flags_1a0.bits = 0;
    flags_1a0.Set(g_ai_group_bit_masks_629bb8[5]);
}
#endif

// Scalar deleting destructor wrappers.

class Td56faf0 {
public:
    void Other_56faf0();
};
MATCH_FUNC(0x56FAD0)
TacticalAIGroup* TacticalAIGroup::D_56FAD0(int flags)
{
    ((Td56faf0*)this)->Other_56faf0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x56FAF0 — destructor: vptr 0x629C38, then the embedded +0x04 object's dtor (0x4A6ED0).
#ifndef MATCHED_NATIVE
class TPt_56FAF0 { public: ~TPt_56FAF0(); char pad[0x34]; };   // 0x4A6ED0
class C_vt629C38_56FAF0 {
public:
    virtual void v0();
    TPt_56FAF0 pts_04;            // +0x04
    ~C_vt629C38_56FAF0();
};
MATCH_FUNC(0x56FAF0)
C_vt629C38_56FAF0::~C_vt629C38_56FAF0()
{
}
#endif

// 0x56FB00 — load a group from a saved game; the layout depends on the save
// version g_save_version_6611fc (dropped pre-10.86 fields are read into dummies).
#include <string.h>
extern float g_save_version_6611fc;
extern int g_group_load_buf_75faf0[60];
extern void __cdecl sub_4BE980(int fd, void* p, int n);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
#pragma intrinsic(memset)
MATCH_FUNC(0x56FB00)
int TacticalAIGroup::Load_56FB00(int fd)
{
    int tmp10;
    char buf[16];
    int i;
    sub_4BE980(fd, &id_40, 4);
    sub_4BE980(fd, &f44, 4);
    if (g_save_version_6611fc >= 10.62f) {
        for (i = 0; i < 40; i++) {
            sub_4BE980(fd, &units_50[i], 4);
            if (g_save_version_6611fc < 10.86f) { int d; sub_4BE980(fd, &d, 4); }
        }
    } else {
        for (i = 0; i < 25; i++) {
            sub_4BE980(fd, &units_50[i], 4);
            if (g_save_version_6611fc < 10.86f) { int d; sub_4BE980(fd, &d, 4); }
        }
        for (i = 25; i < 40; i++)
            units_50[i] = -1;
    }
    sub_4BE980(fd, &count_f0, 4);
    sub_4BE980(fd, &count_f4, 4);
    if (g_save_version_6611fc < 10.86f) {
        int d;
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
        if (g_save_version_6611fc < 10.86f)
            sub_4BE980(fd, buf, 16);
    }
    sub_4BE980(fd, &sub_f8, 4);
    sub_4BE980(fd, &target_id_fc, 4);
    sub_4BE980(fd, &f100, 4);
    sub_4BE980(fd, &target_x_104, 16);
    sub_4BE980(fd, &x_114, 16);
    if (g_save_version_6611fc < 10.86f)
        sub_4BE980(fd, buf, 16);
    sub_4BE980(fd, &f124, 4);
    if (g_save_version_6611fc < 10.86f) { int d; sub_4BE980(fd, &d, 4); }
    sub_4BE980(fd, &f128, 4);
    sub_4BE980(fd, &f12c, 4);
    sub_4BE980(fd, &type_48, 4);
    sub_4BE980(fd, &f4c, 4);
    sub_4BE980(fd, &time_130, 4);
    if (g_save_version_6611fc < 10.86f) {
        int d;
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, g_group_load_buf_75faf0, 0xf0);
        sub_4BE980(fd, &tmp10, 4);
    }
    if (g_save_version_6611fc >= 6.94f)
        sub_4BE980(fd, &task_repeat_134, 1);
    else
        task_repeat_134 = 0;
    if (g_save_version_6611fc >= 7.13f) {
        sub_4BE980(fd, &f138, 4);
        sub_4BE980(fd, f13c, 0x50);
        sub_4BE980(fd, &f18c, 4);
        if (g_save_version_6611fc < 10.86f) { int d; sub_4BE980(fd, &d, 4); }
    }
    if (g_save_version_6611fc >= 7.14f && g_save_version_6611fc < 10.86f) { int d; sub_4BE980(fd, &d, 4); }
    if (g_save_version_6611fc >= 7.2f)
        sub_4BE980(fd, &time_190, 4);
    if (g_save_version_6611fc >= 10.86f)
        sub_4BE980(fd, &f194, 12);
    else {
        f194 = 0; f198 = 0; f19c = 0;
    }
    if (g_save_version_6611fc >= 10.87f) {
        int d;
        sub_4BE980(fd, &d, 4);
        flags_1a0.bits = d;
    } else
        flags_1a0.bits = 0;
    if (g_save_version_6611fc >= 10.92f) {
        sub_4BE980(fd, f1a4, 0xa0);
        sub_4BE980(fd, &random_x_244, 12);
        sub_4BE980(fd, &f250, 4);
    } else {
        memset(f1a4, 0, sizeof(f1a4));
        random_x_244 = 0; f248 = 0; random_y_24c = 0; f250 = 0;
    }
    f254 = 0;
    if (g_save_version_6611fc >= 11.18f)
        ((TPtList_4A6E60*)pad_04)->Load_4A7440(fd);
    else
        f10 = 0;
    return 1;
}
#pragma function(memset)

// 0x56FF90 — save a group (the current-version layout of 0x56FB00).
MATCH_FUNC(0x56FF90)
int TacticalAIGroup::Save_56FF90(int fd)
{
    sub_4BEBD0(fd, &id_40, 4);
    sub_4BEBD0(fd, &f44, 4);
    for (int i = 0; i < 40; i++)
        sub_4BEBD0(fd, &units_50[i], 4);
    sub_4BEBD0(fd, &count_f0, 4);
    sub_4BEBD0(fd, &count_f4, 4);
    sub_4BEBD0(fd, &sub_f8, 4);
    sub_4BEBD0(fd, &target_id_fc, 4);
    sub_4BEBD0(fd, &f100, 4);
    sub_4BEBD0(fd, &target_x_104, 16);
    sub_4BEBD0(fd, &x_114, 16);
    sub_4BEBD0(fd, &f124, 4);
    sub_4BEBD0(fd, &f128, 4);
    sub_4BEBD0(fd, &f12c, 4);
    sub_4BEBD0(fd, &type_48, 4);
    sub_4BEBD0(fd, &f4c, 4);
    sub_4BEBD0(fd, &time_130, 4);
    sub_4BEBD0(fd, &task_repeat_134, 1);
    sub_4BEBD0(fd, &f138, 4);
    sub_4BEBD0(fd, f13c, 0x50);
    sub_4BEBD0(fd, &f18c, 4);
    sub_4BEBD0(fd, &time_190, 4);
    sub_4BEBD0(fd, &f194, 12);
    unsigned int bits = flags_1a0.bits;
    sub_4BEBD0(fd, &bits, 4);
    sub_4BEBD0(fd, f1a4, 0xa0);
    sub_4BEBD0(fd, &random_x_244, 12);
    sub_4BEBD0(fd, &f250, 4);
    ((TPtList_4A6E60*)pad_04)->Save_4A7370(fd);
    return 1;
}

// ---- unit group methods (0x570790..) ----
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"

// 0x570150 — per-tick group refresh: drop dead/foreign members, average the
// member positions into +0x194, collect up to five targets the members are
// attacking (600 = attack action) and, for attack groups (type 100/0x66),
// send idle members after them; then prune the +0x13C target table.
extern unsigned int g_ai_group_bit_masks_629bb8[32];
#ifndef MATCHED_NATIVE
extern int g_group_targets_75fad8[5];
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
class T570150Act {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48();
    virtual int CanTarget_4c(class T570150U* t);    // +0x4C
    virtual int CanType_50(int type);               // +0x50
    int Target_412C00();
    int Kind_5BF820();
};
class T570150Act2 : public T570150Act {
public:
    virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual int CanAttack_c0(int id, int a);        // +0xC0
};
class T570150U {
public:
    PTRINT vtbl_00;
    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;          // +0x08
    RGE_Player* owner_c;        // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[2];
    char b36;                     // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    T570150Act2* Act_52BDA0();
    RGE_Action_Object* U() { return (RGE_Action_Object*)this; }
};
int __cdecl sub_4A7CC0(T570150U* a, T570150U* b, Vector3 pa, Vector3 pb, float range,
                       PTRINT c, int d, int e, int f, PTRINT g, PTRINT h);
#endif

static inline void Set570150(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits |= g_ai_group_bit_masks_629bb8[b]; }
static inline void Clr570150(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits &= ~g_ai_group_bit_masks_629bb8[b]; }
// The world getter must be an inline call: it fixes the load order of
// g_game_6645c4 vs the id at every GetObject call.
static inline RGE_Game_World* W570150() { return g_game_6645c4->world_41C; }
MATCH_FUNC(0x570150)
void TacticalAIGroup::Update_570150(TribeTacticalAIModule* ai)
{
#ifndef MATCHED_NATIVE
    Vector3 sum;
    int n;
    int cnt;
    int i;
    int j;
    Set570150(&flags_1a0, 0);
    sum.x = 0.0f;
    sum.y = 0.0f;
    sum.z = 0.0f;
    Clr570150(&flags_1a0, 1);
    Clr570150(&flags_1a0, 2);
    n = 0;
    cnt = 0;
    for (i = 0; i < count_f0; i++) {
        T570150U* u = (T570150U*)W570150()->GetObject_5EA420(units_50[i]);
        if (u && u->Act_52BDA0() && u->hp_30 > 0.0f
            && u->owner_c->player_id == ai->player_f4->info_f0->id_9c) {
            sum += u->U()->Position_407CB0();
            n++;
            if (u->b36 == 1)
                flags_1a0.bits |= g_ai_group_bit_masks_629bb8[2];
            if (!ai->M_581510(u->id_4)) {
                flags_1a0.bits &= ~g_ai_group_bit_masks_629bb8[0];
                f1a4[i] = g_game_6645c4->world_41C->world_time_10;
                if (u->Act_52BDA0()->Target_412C00() != -1 && u->Act_52BDA0()->Kind_5BF820() == 600
                    && cnt < 5) {
                    for (j = 0; j < cnt; j++)
                        if (g_group_targets_75fad8[j] == u->Act_52BDA0()->Target_412C00())
                            break;
                    if (j >= cnt) {
                        g_group_targets_75fad8[cnt] = u->Act_52BDA0()->Target_412C00();
                        cnt++;
                    }
                }
            } else {
                flags_1a0.bits &= ~g_ai_group_bit_masks_629bb8[1];
            }
        } else {
            Remove_570850(i);
            i--;
        }
    }
    *(Vector3*)&f194 = sum / (float)n;
    unsigned int f = flags_1a0.bits;
    if (!((f & g_ai_group_bit_masks_629bb8[0]) > 0u))
        time_130 = g_game_6645c4->world_41C->world_time_10;
    if ((type_48 == 100 || type_48 == 0x66) && !((f & g_ai_group_bit_masks_629bb8[1]) > 0u) && cnt > 0) {
        for (i = 0; i < count_f0; i++) {
            T570150U* u = (T570150U*)W570150()->GetObject_5EA420(units_50[i]);
            if (u && u->Act_52BDA0() && ai->M_581510(u->id_4)
                && g_game_6645c4->world_41C->world_time_10 - f1a4[i] >= 3000 && cnt > 0) {
                for (j = 0; j < cnt; j++) {
                    T570150U* t = (T570150U*)W570150()->GetObject_5EA420(g_group_targets_75fad8[j]);
                    if (t
                        && (u->type_8->cls_16 != 0x12 || u->Act_52BDA0()->CanAttack_c0(t->id_4, 0))
                        && u->Act_52BDA0()->CanTarget_4c(t)
                        && (!u->owner_c->IsAlly_4AAF30(t->owner_c->player_id) || u->Act_52BDA0()->CanType_50(t->type_8->id_10))
                        && sub_4A7CC0(u, t, u->U()->Position_407CB0(), t->U()->Position_407CB0(),
                                      u->U()->GetMaxRange_128(), 0, -1, -1, 0, 0, 0))
                        ai->Order_57D850(u->id_4, t->x_38, t->y_3c, t->id_4, t->owner_c->player_id, 0, 0, -1, 0, 100);
                }
            }
        }
    }
    int dropped = 0;
    for (i = 0; i < f138; i++) {
        T570150U* t = (T570150U*)W570150()->GetObject_5EA420(f13c[i]);
        if (!t || ai->player_f4->info_f0->Rel_1c(t->owner_c->player_id) == 1 || t->owner_c->b_a2 == 2) {
            Drop_5716F0(f13c[i]);
            i--;
            dropped = 1;
        }
    }
    if (dropped == 1) {
        Reset_571620(1);
        sub_f8 = 2;
    }
#endif
}

// 0x570710 — group type name (types 100..109).
MATCH_FUNC(0x570710)
const char* TacticalAIGroup::TypeName_570710()
{
    switch (type_48) {
    case 100: return "LandAttack";
    case 101: return "LandExplore";
    case 102: return "BoatAttack";
    case 103: return "BoatExplore";
    case 104: return "BoatTransport";
    case 105: return "BoatFish";
    case 106: return "BoatTrade";
    case 107: return "ForwardBuilder";
    case 108: return "Monk";
    case 109: return "LandTrade";
    default: return "Unknown";
    }
}

// 0x570790 — append a unit id (max 40) and stamp the group's update time.
MATCH_FUNC(0x570790)
int TacticalAIGroup::AddUnit_570790(int id)
{
    if (count_f0 >= 40)
        return 0;
    units_50[count_f0] = id;
    count_f0++;
    time_190 = g_game_6645c4->world_41C->world_time_10;
    return 1;
}

// 0x5707E0 — remove a unit id, closing the gap.
MATCH_FUNC(0x5707E0)
int TacticalAIGroup::Remove_5707E0(int id)
{
    for (int i = 0; i < count_f0; i++) {
        if (units_50[i] == id) {
            int j;
            for (j = i; j < count_f0 - 1; j++)
                units_50[j] = units_50[j + 1];
            units_50[j] = -1;
            count_f0--;
            return 1;
        }
    }
    return 0;
}

// 0x570850 — remove the unit at index i, closing the gap.
MATCH_FUNC(0x570850)
int TacticalAIGroup::Remove_570850(int i)
{
    if (i < 0 || i >= 40)
        return 0;
    for (; i < count_f0 - 1; i++)
        units_50[i] = units_50[i + 1];
    units_50[i] = -1;
    count_f0--;
    return 1;
}

// 0x5708B0 — split off the members whose +0x20 is clear: fewer than three
// just leave the group, otherwise they move into a new group of this type.
MATCH_FUNC(0x5708B0)
int TacticalAIGroup::Split_5708B0(TribeTacticalAIModule* ai)
{
    if (!ai)
        return 0;
    int n = 0;
    int i;
    RGE_Action_Object* u;
    for (i = 0; i < count_f0; i++) {
        u = W570150()->GetObject_5EA420(units_50[i]);
        if (u && !u->inside_obj_20)
            n++;
    }
    if (!n)
        return 1;
    if (n < 3) {
        for (i = 0; i < count_f0; i++) {
            u = W570150()->GetObject_5EA420(units_50[i]);
            if (u && !u->inside_obj_20) {
                Remove_570850(i);
                i--;
            }
        }
        return 1;
    }
    TacticalAIGroup* g = ai->NewGroup_57FC20(1);
    for (i = 0; i < count_f0; i++) {
        u = W570150()->GetObject_5EA420(units_50[i]);
        if (u && !u->inside_obj_20) {
            Remove_570850(i);
            ai->Order_57BE80(u->id_04, 100);
            if (g)
                g->AddUnit_570790(u->id_04);
            i--;
        }
    }
    if (g) {
        if (g->count_f0 > 0) {
            g->type_48 = type_48;
            g->sub_f8 = 1;
            g->target_id_fc = -1;
            g->f100 = -1;
            g->f44 = 0;
            g->flags_1a0 = flags_1a0;
            g->count_f4 = g->count_f0;
            return 1;
        }
        ai->Disband_57FCD0(g->id_40);
    }
    return 1;
}

// 0x570A70 — is the unit id in the group?
MATCH_FUNC(0x570A70)
int TacticalAIGroup::Has_570A70(PTRINT id)
{
    for (int i = 0; i < count_f0; i++) {
        if (units_50[i] == id)
            return 1;
    }
    return 0;
}

// 0x570AA0 — the n-th live (non -1) unit id, or -1.
MATCH_FUNC(0x570AA0)
int TacticalAIGroup::NthUnit_570AA0(int n)
{
    int i = 0;
    int j = -1;
    for (; i < count_f0 && j < n + 1; i++) {
        if (units_50[i] != -1)
            j++;
        if (j == n)
            return units_50[i];
    }
    return -1;
}

// 0x570AF0 — group task name (tasks 0..21; body order puts 21 before 20).
MATCH_FUNC(0x570AF0)
const char* TacticalAIGroup::TaskName_570AF0()
{
    switch (sub_f8) {
    case 0: return "NoAction";
    case 1: return "Idle";
    case 2: return "Attack";
    case 3: return "Follow";
    case 4: return "Patrol";
    case 5: return "Exterminate";
    case 6: return "Explore";
    case 7: return "Gather";
    case 8: return "Fish";
    case 9: return "Trade";
    case 10: return "Transport";
    case 11: return "WaitingForTransport";
    case 12: return "TightGather";
    case 13: return "EnteringTransport";
    case 14: return "BeingTransported";
    case 15: return "Stop";
    case 16: return "Garrison";
    case 18: return "RandomMove";
    case 19: return "GetRelic";
    case 21: return "TryToGetRelic";
    case 20: return "ReturnRelic";
    default: return "Unknown";
    }
}

// 0x570BF0 — hand a task to the group's members (switch on the task id; the
// debug-log hook 0x4378C0 is an empty cdecl member taking the group id).
// Per-case block-scoped locals reproduce the original's shared frame slots.
// Case 2 register order (batch 48, ralog + priolog): the sites temp
// (&player->sites_1658, prio 72) must be coloured before t, so it takes ebp
// and t ebx. `if (t) {...}` instead of `if (!t) return 1;` takes the `return 1`
// constant out of t's last block (t 81 -> 73); n assigned in both arms adds a
// block t is live through (73 -> 72); the tie then favours the sites temp.
#ifndef MATCHED_NATIVE
#define OWN570BF0(u) ((C_vt629C5C_World*)(u)->owner_int_0c)
static inline T629C5CCmd* Cmd570BF0() { return (T629C5CCmd*)g_game_6645c4->world_41C->sim_68; }
#endif
MATCH_FUNC(0x570BF0)
int TacticalAIGroup::Task_570BF0(TribeTacticalAIModule* ai, C_vt629C5C_Owner* player, int task, int force)
{
#ifndef MATCHED_NATIVE
    T629C5CUnit* u;
    T629C5CUnit* t;
    ai->Log_4378C0(id_40, "Entering task:  taskID=%d, oCA=%d.", task, force);
    if (task != 7 && task != 12)
        task_repeat_134 = 0;
    switch (task) {
    case 0:
    case 1: {
        int i;
        ai->Log_4378C0(id_40, "  Going to stop my units.");
        for (i = 0; i < count_f0; i++) {
            ai->Log_4378C0(id_40, "    Checking on Unit #%d:", units_50[i]);
            if (player->Get_410F20(units_50[i]))
                ai->Order_57BE80(units_50[i], 100);
        }
        f44 = 0;
        return 1;
    }
    case 16: {
        int i;
        for (i = 0; i < count_f0; i++) {
            u = (T629C5CUnit*)player->Get_410F20(units_50[i]);
            if (u) {
                t = (T629C5CUnit*)player->Get_410F20(target_id_fc);
                if (t) {
                    T61CE24Action* a = u->actions_130->Cur_406170();
                    if (!a || a->type_04 != 3)
                        player->info_f0->Garrison_c0(u, t, t->world_x_38, t->world_y_alias_3c);
                }
            }
        }
        return 1;
    }
    case 7:
    case 12: {
        int i;
        if (task_repeat_134 < 0xff)
            task_repeat_134++;
        for (i = 0; i < count_f0; i++) {
            u = (T629C5CUnit*)player->Get_410F20(units_50[i]);
            if (u) {
                if (force || u->Get_52BDA0()->Id_5BF820() == -1 || u->Get_52BDA0()->Id_5BF820() == 0x266) {
                    float range;
                    if (task == 12)
                        range = 1.0f;
                    else
                        range = (float)ai->Get_579640(0x29);
                    float d = u->Dist_52B510(x_114, y_118, z_11c) - 1.0f;
                    if (d < range) {
                        if (u->Get_52BDA0()->Id_412BD0() != -1)
                            ai->Order_57BE80(units_50[i], 100);
                    } else {
                        ai->Order_57BF20(units_50[i], -1, x_114, y_118, z_11c, range, ai->Percent_57DE20(d));
                    }
                }
            }
        }
        return 1;
    }
    case 18: {
        int pt[2];
        pt[0] = rand() % 40 + (int)random_x_244 - 20;
        pt[1] = rand() % 40 + (int)random_y_24c - 20;
        player->sites_1658.Clamp_564E20(pt);
        ai->Log_4378C0(id_40, "      Tasking group to random move to (%d, %d), RMP=(%f, %f).",
                       pt[0], pt[1], (double)random_x_244, (double)random_y_24c);
        Cmd570BF0()->Cmd02_43D7B0(player->info_f0->id_9c, units_50, count_f0, -1, -1,
                                  (float)pt[0], (float)pt[1]);
        return 1;
    }
    case 6: {
        int i;
        ai->Log_4378C0(id_40, "  Going to send my units exploring.");
        for (i = 0; i < count_f0; i++) {
            u = (T629C5CUnit*)player->Get_410F20(units_50[i]);
            if (u) {
                ai->Log_4378C0(id_40, "    Checking on Unit #%d:", units_50[i]);
                if (!force && !ai->M_581510(u->id_04)) {
                    ai->Log_4378C0(id_40, "      Unit %d is busy with action=%d, skipping.", units_50[i],
                                   u->Get_52BDA0()->Id_5BF820());
                } else {
                    ai->Log_4378C0(id_40, "      Tasking at %ld.", g_game_6645c4->world_41C->world_time_10);
                    ai->Mark_57D2A0(units_50[i], 0);
                }
            }
        }
        f44 = 1;
        return 1;
    }
    case 2: {
        int i;
        int pt[2];
        int pt2[2];
        unsigned char xs[256];
        unsigned char zs[256];
        ai->Log_4378C0(id_40, "  Going to send my units to attack targetID=%d at (%f, %f).", target_id_fc,
                       (double)target_x_104, (double)target_y_108);
        f44 = 1;
        t = (T629C5CUnit*)player->Get_410F20(target_id_fc);
        if (t) {
            ai->Log_4378C0(id_40, "        Saving attack memory in infoAI.");
            pt[0] = (int)target_x_104 - 7;
            pt[1] = (int)target_y_108 - 7;
            player->sites_1658.Clamp_564E20(pt);
            pt2[0] = (int)target_x_104 + 7;
            pt2[1] = (int)target_y_108 + 7;
            player->sites_1658.Clamp_564E20(pt2);
            player->sites_1658.Add_5654B0(0, pt[0], pt[1], pt2[0], pt2[1], player->info_f0->id_9c,
                                          OWN570BF0(t)->id_9c, 0, 0, player->info_f0->clock_8c->time_10, -1);
            ai->Log_4378C0(id_40, "      Tasking group to attack targetID=%d.", t->id_04);
            if (f10 > 2) {
                int n;
                if (f10 < 0x100)
                    n = f10;
                else
                    n = 0x100;
                for (i = 0; i < n; i++) {
                    xs[i] = (unsigned char)(int)((TPtList_4A6E60*)pad_04)->GetAt_4A6EE0(i).x;
                    zs[i] = (unsigned char)(int)((TPtList_4A6E60*)pad_04)->GetAt_4A6EE0(i).z;
                }
                Cmd570BF0()->Send1F_43DDF0(units_50, (short)count_f0, (short)n, xs, zs, player->info_f0->id_9c);
            }
            f10 = 0;
            Cmd570BF0()->Cmd02_43D7B0(player->info_f0->id_9c, units_50, count_f0, t->id_04,
                                      OWN570BF0(t)->id_9c, t->world_x_38, t->world_y_alias_3c);
        }
        return 1;
    }
    case 8: {
        int i;
        ai->Log_4378C0(id_40, "  Going to send my units fishing.");
        for (i = 0; i < count_f0; i++) {
            u = (T629C5CUnit*)player->Get_410F20(units_50[i]);
            if (u) {
                ai->Log_4378C0(id_40, "    Checking on Unit #%d:", units_50[i]);
                if (!force && !ai->M_581510(u->id_04)) {
                    ai->Log_4378C0(id_40, "      Unit %d is busy with action=%d, skipping.", units_50[i],
                                   u->Get_52BDA0()->Id_5BF820());
                } else {
                    ai->Log_4378C0(id_40, "      Tasking Unit #%d to fish.", units_50[i]);
                    ai->Assign_57D730(units_50[i], target_id_fc, target_x_104, target_y_108);
                }
            }
        }
        f44 = 1;
        return 1;
    }
    case 9: {
        t = (T629C5CUnit*)player->Get_410F20(target_id_fc);
        if (t) {
            ai->Log_4378C0(id_40, "  Sending my units to trade with Unit #%d.", t->id_04);
            Cmd570BF0()->Cmd02_43D7B0(player->info_f0->id_9c, units_50, count_f0, t->id_04,
                                      OWN570BF0(t)->id_9c, t->world_x_38, t->world_y_alias_3c);
        }
        f44 = 1;
        return 1;
    }
    case 19: {
        ai->Log_4378C0(id_40, "  Going to send my units to GetRelic #%d at (%f, %f).", target_id_fc,
                       (double)target_x_104, (double)target_y_108);
        f44 = 1;
        t = (T629C5CUnit*)player->Get_410F20(target_id_fc);
        if (t)
            Cmd570BF0()->Cmd02_43D7B0(player->info_f0->id_9c, units_50, count_f0, t->id_04,
                                      OWN570BF0(t)->id_9c, t->world_x_38, t->world_y_alias_3c);
        return 1;
    }
    }
    ai->Log_4378C0(id_40, "  Task ID %d (Type %s) doesn't actually need any tasking.", task, TypeName_570710());
    return 0;
#else
    return 0;
#endif
}

// 0x571540 — 0 when any member stands farther from the group target than the
// strategic-number range (sn[23] for type 0x6C, sn[41] otherwise).
MATCH_FUNC(0x571540)
int TacticalAIGroup::Check_571540(TribeTacticalAIModule* ai, C_vt629C5C_Owner* player)
{
    if (type_48 == 0x68)
        return 1;
    for (int i = 0; i < count_f0; i++) {
        RGE_Static_Object* o = player->Get_410F20(units_50[i]);
        if (o) {
            float d = o->Dist_52B510(x_114, y_118, z_11c) - 1.0f;
            if (d < 0.0f)
                d = 0.0f;
            double lim;
            if (type_48 == 0x6c)
                lim = ai->Get_579640(0x17);
            else
                lim = ai->Get_579640(0x29);
            if (d > lim)
                return 0;
        }
    }
    return 1;
}

// The centre copy goes through float args (fld/fstp, not dword moves).
static inline void Target571620(TacticalAIGroup* g, float x, float y, float z) { g->x_114 = x; g->y_118 = y; g->z_11c = z; }
// 0x571620 — reset the task to idle; with a == 1 retarget to the member centre.
// Store order found with hc_order.py.
MATCH_FUNC(0x571620)
void TacticalAIGroup::Reset_571620(char a)
{
    target_id_fc = -1;
    f100 = -1;
    f44 = 0;
    target_x_104 = -1.0f;
    target_y_108 = -1.0f;
    sub_f8 = 1;
    target_z_10c = -1.0f;
    f138 = 0;
    if (a == 1) {
        Target571620(this, f194, f19c, f198);
    }
}

// 0x5716A0 — entry i of the 20-entry +0x13C table (-1 out of range).
MATCH_FUNC(0x5716A0)
int TacticalAIGroup::Get_5716A0(int i)
{
    if (i >= 0 && i < 0x14)
        return f13c[i];
    return -1;
}

// 0x5716C0 — append into the +0x13C table, bounded by its +0x138 count.
MATCH_FUNC(0x5716C0)
int TacticalAIGroup::Add_5716C0(int id)
{
    int n = f138;
    if (n < 19) {
        f13c[n] = id;
        ++f138;
        return 1;
    }
    return 0;
}

// 0x5716F0 — remove an id from the +0x13C table, closing the gap.
MATCH_FUNC(0x5716F0)
void TacticalAIGroup::Drop_5716F0(int id)
{
    for (int i = 0; i < f138; i++) {
        if (f13c[i] == id) {
            int j;
            for (j = i; j < f138 - 1; j++)
                f13c[j] = f13c[j + 1];
            f13c[j] = -1;
            f138--;
            return;
        }
    }
}
