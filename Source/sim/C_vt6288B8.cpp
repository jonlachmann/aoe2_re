// C_vt6288B8 — see C_vt6288B8.hpp.
#include "C_vt6288B8.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

// 0x543310 — ctor (unit, type, target): base action 0x409600(unit, 1),
// vptr 0x6288B8, code 0x6E; aims at a live target's position.
#ifndef MATCHED_NATIVE
class T543310Master { public: char pad_00[0x16]; short w16; };
class T543310Target {
public:
    char pad_00[8];
    T543310Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[4];
    unsigned char state_48;       // +0x48
};
class T409600Action {
public:
    T409600Action(void* unit, int a2);
    T409600Action(int file, int unit, int a3);
    ~T409600Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    void* unit_08;                // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    void* type_30;                // +0x30
    char pad_34[0x40 - 0x34];
    int f40;                      // +0x40
    int f44;                      // +0x44
    int f48;                      // +0x48
    short w4c;                    // +0x4C
    short pad_4e;
    float f50;                    // +0x50
    float f54;                    // +0x54
};
class C_vt6288B8_543310 : public T409600Action {
public:
    C_vt6288B8_543310(void* unit, void* type, T543310Target* target);
    void SetTarget_544AB0(T543310Target* t);
};
// 0x5431C0 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x6288B8, code 0x6E; the +0x44..+0x54 block depends on the data
// version (g_6611fc). Matches only when another function is compiled before
// it in the TU (as the first function VC6 gives the 10.53 read branch its own
// EH epilogue): that is the class's empty destructor below, which the linker
// folded (ICF) into the shared action-dtor jmp (cf. 0x540780 / ??_G 0x403DC0,
// vtable slot 0), so it has no address of its own.
extern float g_6611fc;
int __cdecl sub_4BE980(int file, void* buf, int len);
class C_vt6288B8_Dtor : public T409600Action {
public:
    ~C_vt6288B8_Dtor();
};
C_vt6288B8_Dtor::~C_vt6288B8_Dtor()
{
}
class C_vt6288B8_5431C0 : public T409600Action {
public:
    C_vt6288B8_5431C0(int file, int unit);
};
MATCH_FUNC(0x5431C0)
C_vt6288B8_5431C0::C_vt6288B8_5431C0(int file, int unit)
    : T409600Action(file, unit, 1)
{
    code_04 = 0x6e;
    sub_4BE980(file, &f40, 4);
    if (g_6611fc >= 10.56f)
        sub_4BE980(file, &f44, 4);
    else if (g_6611fc >= 10.53f) {
        unsigned char b;
        sub_4BE980(file, &b, 1);
        f44 = b;
    } else if (g_6611fc >= 10.31f)
        sub_4BE980(file, &f44, 4);
    else
        f44 = 0;
    if (g_6611fc >= 10.53f) {
        sub_4BE980(file, &w4c, 2);
        sub_4BE980(file, &f50, 4);
        sub_4BE980(file, &f54, 4);
        sub_4BE980(file, &f48, 4);
    } else {
        w4c = 0;
        f50 = -1.0f;
        f54 = -1.0f;
        f48 = -1;
    }
}

MATCH_FUNC(0x543310)
C_vt6288B8_543310::C_vt6288B8_543310(void* unit, void* type, T543310Target* target)
    : T409600Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x6e;
    f44 = 0;
    w4c = 0;
    f50 = -1.0f;
    f54 = -1.0f;
    f48 = -1;
    SetTarget_544AB0(target);
    if (target && target->state_48 < 7) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        f40 = target->master_08->w16;
    }
}
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x5433C0 — five-argument constructor wrapper with constant defaults +0x40..+0x54.
extern char g_vt_6288B8f;
MATCH_FUNC(0x5433C0)
C_vt6288B8* C_vt6288B8::Init_5433C0(int a1, S589AF0* a2, float a3, float a4, float a5)
{
    // Store order found by hill-climbing over all 12 stores (VC6's scheduler
    // reorders `this` stores freely; source order only steers it).
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->f44 = 0;
    this->task_30 = (S589AF0*)(a2);
    *(void**)this = &g_vt_6288B8f;
    this->actionType_04 = 0x6e;
    this->w4c = 0;
    this->f50 = -1.0f;
    this->f54 = -1.0f;
    this->f48 = -1;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    this->f40 = -1;
    return this;
}

// 0x543420 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 / +0x4C
// (2 bytes) / +0x50 / +0x54 / +0x48.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x543420)
void C_vt6288B8::Save_543420(int file)
{
    ((Ta4098D0*)this)->Save_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 4);
    sub_4BEBD0(file, &w4c, 2);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &f54, 4);
    sub_4BEBD0(file, &f48, 4);
}

// 0x543480 — slot 7 (sub-action finished): keep the unit's task in step;
// on success re-target a same-owner work object (state 8), else state 4/3.
MATCH_FUNC(0x543480)
void C_vt6288B8::Done_543480(unsigned char ok)
{
    if (actor_08->attribute_type_held_4c != task_30->resIn_14)
        actor_08->Set_52B330(task_30->resIn_14, 0);
    if (ok) {
        C_vt61CE24* t = ((C_vt61CE24*)target_10);
        if (t) {
            C_vt61CE24* r = t;
            if (((T6288B8Master*)t->master_08)->kind_04 == 0x50 && ((C_vt627428*)t)->field_1c4)
                r = ((C_vt627428*)t)->field_1c4;
            C_vt61CE24* u = actor_08;
            if (((void*)t->owner_0c) == ((void*)u->owner_0c)
                && (((T6288B8Master*)r->master_08)->id_10 == ((T6288B8Master*)u->master_08)->work_id_108
                    || ((T6288B8Master*)r->master_08)->id_10 == ((T6288B8Master*)u->master_08)->work_id_10a)
                && u->attribute_amount_held_44 > 0.0f) {
                SetTarget2_409B50(t);
                SetTarget_402960(0);
                targetX_20 = -1.0f;
                targetY_24 = -1.0f;
                targetZ_28 = -1.0f;
                SetState_4015F0(8);
            } else
                SetState_4015F0(4);
        } else
            SetState_4015F0(3);
    } else
        SetState_4015F0(3);
}

#ifndef MATCHED_NATIVE
#include <math.h>
// 0x543560 — vtable +0x5C set state: clear the sub-actions, then per state
// queue a move/attack sub-action (11/15 to the point, 4/8 to the target or the
// drop site, 12 attack), notify/animate (2, 3, 7, 10) or check the 0x252
// group target (6).
// WIP (cases 3/2/11 byte-identical, rest full shape): tail merging and one
// constant register differ. (a) The orig keeps case 4's Vat(0xC) copy and
// cross-jumps case 6's three into it; SP5 leaves case 6's copies inline and
// sends case 4's to one of them (a goto label in case 4 gets laid in case 6).
// (b) The orig holds 0x252 in ecx and re-reads t->master_08->id_10 for case
// 6's second test (no jump threading); ours caches the id in cx and threads
// the first test's failure straight to the default. (c) goto queue: case 4
// shares case 8's new/check tail as in the orig, but the arg loads for the
// 0x407460 ctor come out target-first.
// W11: (b) fixed by re-reading `t = target_10;` before case 6's second test
// (VC6 does not thread on the reloaded value): 269 -> 260. Left: (a) and (c);
// jumps.sh shows case 4's fail copy (L272) merging into case 6's first copy.
// WIP: 123 instructions differ (was 156; permute: if->ternary Note_170 call, return->break in case 6/10, comm swap owner !=, parens around range/size/f48, temp tmp1 o->y_3c; cleaned ternary parens and f48 paren; kept range/size parens and tmp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 66/70 = codegen: the original cross-jumps repeated `slot +0x5C(0xC/0xD)` fail returns and the `+0x3D = 1, 0x405F00, 0x409E10` tail into shared blocks; ours keeps copies; call targets otherwise in the same order
WIP_FUNC(0x543560)
void C_vt6288B8::SetState_543560(unsigned char s)
{
    T6288B8MoveObj* mv;
    ((T6288B8List*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        if (f40 == 10) {
            if (!((T6288B8Player*)actor_08->owner_0c)->M_48F970()) {
                SetState_4015F0(2);
                return;
            }
            SetState_4015F0(1);
            return;
        }
        if (target2_14)
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x265, f40, target2_14->id_04);
        else if (((T6288B8Master*)actor_08->master_08)->work_id_108 == -1)
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x265, f40, -1);
        else {
            C_vt61CE24* o = ((T6288B8Player*)actor_08->owner_0c)->arr_78->Find_49A6F0(
                ((T6288B8Master*)actor_08->master_08)->work_id_108, ((T6288B8Master*)actor_08->master_08)->work_id_10a,
                actor_08->world_x_38, actor_08->world_y_3c, 1, 2, actor_08);
            o ? actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x265, f40, o->id_04) : actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x265, f40, 0);
        }
        actor_08->SetGraphic_52A380(Value_547F20());
        timer_2C = -10.0f;
        return;
    case 2:
        actor_08->SetGraphic_52A380(Value_547F20());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        timer_2C = 0;
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 11:
    case 15: {
        timer_2C = 0;
        T6288B8MovePt* a = new T6288B8MovePt(actor_08, targetX_20, targetY_24, targetZ_28, task_30->workRange_24, M_544960());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->f3d = 1;
        a->SetByte_409E10(1);
        ((T6288B8List*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        timer_2C = 0;
        C_vt61CE24* t;
        t = ((C_vt61CE24*)target_10);
        if (!t) {
            SetState_4015F0(0xd);
            return;
        }
        targetX_20 = t->world_x_38;
        targetY_24 = t->world_y_3c;
        targetZ_28 = t->world_z_40;
        float range;
        range = (task_30->workRange_24);
        if (t->object_state_48 <= 2) {
            if (((T6288B8Master*)t->master_08)->id_10 != 0x252 || ((void*)actor_08->owner_0c) != ((void*)t->owner_0c)) {
                SetState_4015F0(0xc);
                return;
            }
            range = 1.5f;
        }
        mv = new T6288B8MoveObj(actor_08, ((C_vt61CE24*)target_10), range, M_544960());
        goto queue;
    }
    case 12: {
        timer_2C = 0;
        T6288B8Attack* a = new T6288B8Attack(actor_08, ((C_vt61CE24*)target_10), M_544960(), ((int)task_30->procGfx_38), 0,
            ((T6288B8Master*)actor_08->master_08)->f134, *(float*)&((T6288B8Master*)actor_08->master_08)->f158,
            ((T6288B8Master*)actor_08->master_08)->w144, ((T6288B8Master*)actor_08->master_08)->w14a);
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->f3d = 1;
        ((T6288B8List*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6: {
        C_vt61CE24* t = ((C_vt61CE24*)target_10);
        if (t && ((T6288B8Master*)t->master_08)->id_10 == 0x252 && t->object_state_48 <= 2) {
            if (((void*)t->owner_0c) != ((void*)actor_08->owner_0c)) {
                SetState_4015F0(0xc);
                break;
            }
            C_vt61CE24* o;
            if (f48 != -1)
                o = (C_vt61CE24*)((T6288B8Player*)actor_08->owner_0c)->world_8c->GetObject_5EA420(f48);
            else
                o = ((T6288B8Player*)t->owner_0c)->arr_78->Find_49A6F0(0x6d, 0x44, t->world_x_38, t->world_y_3c, 1, 2, 0);
            if (!o) {
                SetState_4015F0(0xc);
                return;
            }
            f48 = o->id_04;
            float d = ((C_vt61CE24*)target_10)->Dist_52B460(o);
            if (d <= 3.0f) {
                SetState_4015F0(0xc);
                return;
            }
            if (f44) {
                SetState_4015F0(0xa);
                return;
            }
            if (d >= 30.0f) {
                SetState_4015F0(0xc);
                return;
            }
            float tmp1 = o->world_y_3c;
            if (!((C_vt61CE24*)target_10)->ActionTarget_408A90() && ((C_vt61CE24*)target_10)->Get_407BB0() == -1.0f)
                ((C_vt61CE24*)target_10)->MoveTo_408200(o, o->world_x_38, tmp1, o->world_z_40);
            else
                f44 = 1;
            if (!f44) {
                f44 = 1;
                Collect_544AE0((T544AE0Unit*)target_10, (T544AE0Unit*)o);
            }
            SetState_4015F0(0xa);
            return;
        }
        t = ((C_vt61CE24*)target_10);
        if (t && ((T6288B8Master*)t->master_08)->id_10 == 0x252) {
            C_vt61CE24* u = actor_08;
            float dx = u->world_x_38 - t->world_x_38;
            float dy = u->world_y_3c - t->world_y_3c;
            if (dx < 0.0f)
                dx = -dx;
            if (dy < 0.0f)
                dy = -dy;
            dx = dx - ((((T6288B8Master*)t->master_08)->size_34) + ((T6288B8Master*)u->master_08)->size_34);
            dy = dy - ((((T6288B8Master*)t->master_08)->size_38) + ((T6288B8Master*)u->master_08)->size_38);
            if (dx < 0.0f)
                dx = 0.0f;
            if (dy < 0.0f)
                dy = 0.0f;
            if (sqrt(dy * dy + dx * dx) > task_30->workRange_24 + 0.1f) {
                SetState_4015F0(4);
                return;
            }
        }
        timer_2C = 0;
        actor_08->SetGraphic_52A380(M_544960());
        return;
    }
    case 10: {
        C_vt61CE24* t = ((C_vt61CE24*)target_10);
        w4c = 0;
        f50 = t->world_x_38;
        f54 = t->world_y_3c;
        actor_08->Turn_48CC70(t, 0, 0);
        C_vt61CE24* u = actor_08;
        short id = ((T6288B8Master*)u->master_08)->id_10;
        if (id == 0x250)
            u->SetGraphic_52A380(((T6288B8Gfx*)((T6288B8Player*)u->owner_0c)->world_8c->sprites_44)->f35bc);
        else if (id == 0x24e)
            u->SetGraphic_52A380(((T6288B8Gfx*)((T6288B8Player*)u->owner_0c)->world_8c->sprites_44)->f35b4);
        timer_2C = -1.0f;
        break;
    }
    case 7:
        timer_2C = 0;
        if (actor_08->attribute_type_held_4c != task_30->resIn_14)
            actor_08->Set_52B330(task_30->resIn_14, 0);
        actor_08->SetGraphic_52A380(((int)task_30->workGfx_3c));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        return;
    case 8: {
        C_vt61CE24* u;
        u = actor_08;
        if (u->attribute_amount_held_44 > 0.0f) {
            if (!target2_14) {
                if (((T6288B8Master*)u->master_08)->work_id_108 != -1) {
                    SetTarget2_409B50(((T6288B8Player*)u->owner_0c)->arr_78->Find_49A6F0(
                        ((T6288B8Master*)u->master_08)->work_id_108, ((T6288B8Master*)u->master_08)->work_id_10a, u->world_x_38, u->world_y_3c, 1, 2, u));
                    if (!target2_14)
                        SetTarget2_409B50(((T6288B8Player*)actor_08->owner_0c)->arr_78->Find_49A6F0(
                            ((T6288B8Master*)actor_08->master_08)->work_id_108, ((T6288B8Master*)actor_08->master_08)->work_id_10a,
                            actor_08->world_x_38, actor_08->world_y_3c, 1, 2, 0));
                } else
                    SetTarget2_409B50(0);
            }
            if (target2_14) {
                mv = new T6288B8MoveObj(actor_08, target2_14, task_30->workRange_24, M_544960());
            queue:
                if (!mv) {
                    SetState_4015F0(0xd);
                    return;
                }
                mv->f3d = 1;
                ((T6288B8List*)subActions_34)->Prepend_405F00(mv);
                mv->SetByte_409E10(1);
                return;
            }
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x265, 0, 0);
            if (!((T6288B8Player*)actor_08->owner_0c)->M_48F970()) {
                SetState_4015F0(2);
                return;
            }
            SetState_4015F0(1);
            return;
        }
        if (target_10 && !(((C_vt61CE24*)target_10)->attribute_amount_held_44 > 0.0f))
            SetTarget_402960(0);
        SetState_4015F0(3);
        return;
    }
    case 1:
    case 13:
    case 14:
        timer_2C = 0;
        actor_08->SetGraphic_52A380(Value_547F20());
        break;
    }
}
#endif

// 0x543ED0 — vtable update (builder/repair-style action): drop vanished or
// dead targets; 3 replays the 0x202 note on a timer; 11/15, 4, 12, 8 react to
// the +0x34 sub-action state; 6 turns to the target (-> 7 while it has work
// left); 10 follows a moving target; 7 transfers work (+0x44) from the target
// to the unit, capped by master +0x84 times the player attribute (type +0x16);
// 8 deposits (player slots +0x78/+0x58), then re-targets via the 0x52BDA0
// group or goes idle (1/2/0xB); 1 returns 1, 13 plays 0x1F9 and returns 3.
// WIP (logic transcribed from the asm, full shape; 1814 of 2551 bytes differ):
// the orig cross-jumps many identical tails (case 11's M_48F970 -> 1/2 tail
// into case 8's, case 12's Vat(3) into case 10, case 4's Vat(0xB) and
// timer=-3/Idle_2EC into case 8's copies) and puts the shared return-0 block
// after case 4's Vat(4); SP5 keeps the copies and puts it after case 7's
// Vat(8). Tried return-0 arms instead of break (worse, 1939).
#ifndef MATCHED_NATIVE
class C_vt62C1E0;
extern C_vt62C1E0* g_6645c4;
#define T543ED0_P4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define T543ED0_P16(p) T543ED0_P4(p##a) T543ED0_P4(p##b) T543ED0_P4(p##c) T543ED0_P4(p##d)
class T543ED0Unit;
class T543ED0Arr { public: T543ED0Unit* Find_49A6F0(int type1, int type2, float x, float y, int a5, int a6, T543ED0Unit* ref); };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T543ED0Player {
public:
    T543ED0_P16(a)
    T543ED0_P4(b0) virtual void b10(); virtual void b11();
    virtual void Score_58(int id, int kind, int n);           // +0x58
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6();
    virtual void Give_78(short kind, float amount, int a3);   // +0x78
    char pad_04[0x78 - 4];
    T543ED0Arr* arr_78;           // +0x78
    char pad_7c[0x8c - 0x7c];
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0xa8 - 0x90];
    float* attr_a8;               // +0xA8
    int M_48F970();
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class T543ED0Group {
public:
    T543ED0_P16(a)
    virtual int Pick_40(int a1, int a2, int a3, int a4);      // +0x40
    T543ED0_P16(b) T543ED0_P4(d0) T543ED0_P4(d1) T543ED0_P4(d2) virtual void dx0(); virtual void dx1();
    virtual int Slot_BC(int v);                               // +0xBC
    int TargetType_412C10();
    int PrevTargetType_412C20();
};
class T543ED0Unit {
public:
    virtual void u000(); virtual void u004(); virtual void u008(); virtual void u00c();
    virtual void u010(); virtual void u014(); virtual void u018(); virtual void u01c();
    virtual void u020(); virtual void u024(); virtual void u028(); virtual void u02c();
    virtual void u030(); virtual void u034(); virtual void u038(); virtual void u03c();
    virtual void Gfx_40(int g);  // +0x40
    virtual void u044(); virtual void u048(); virtual void u04c(); virtual void u050();
    virtual void u054(); virtual void u058(); virtual void u05c(); virtual void u060();
    virtual void u064(); virtual void u068(); virtual void u06c(); virtual void u070();
    virtual void u074(); virtual void u078(); virtual void u07c(); virtual void u080();
    virtual void u084();
    virtual void SetTask_88(short id, int a2);  // +0x88
    virtual void Work_8C(float v, int a2, int a3);  // +0x8C
    virtual void u090(); virtual void u094(); virtual void u098(); virtual void u09c();
    virtual void u0a0(); virtual void u0a4(); virtual void u0a8(); virtual void u0ac();
    virtual void u0b0(); virtual void u0b4(); virtual void u0b8(); virtual void u0bc();
    virtual void u0c0(); virtual void u0c4(); virtual void u0c8(); virtual void u0cc();
    virtual void u0d0(); virtual void u0d4();
    virtual int Busy_D8();  // +0xD8
    virtual void u0dc(); virtual void u0e0(); virtual void u0e4(); virtual void u0e8();
    virtual void u0ec(); virtual void u0f0(); virtual void u0f4(); virtual void u0f8();
    virtual void u0fc(); virtual void u100(); virtual void u104(); virtual void u108();
    virtual void u10c(); virtual void u110(); virtual void u114(); virtual void u118();
    virtual void u11c(); virtual void u120(); virtual void u124(); virtual void u128();
    virtual void u12c(); virtual void u130(); virtual void u134(); virtual void u138();
    virtual float Value_13C();  // +0x13C
    virtual void u140(); virtual void u144(); virtual void u148(); virtual void u14c();
    virtual void u150(); virtual void u154(); virtual void u158(); virtual void u15c();
    virtual void u160(); virtual void u164(); virtual void u168(); virtual void u16c();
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
    virtual void Idle_2EC();  // +0x2EC
    virtual char Turn_2F0(T543ED0Unit* t, float x, float y);  // +0x2F0
    int id_04;                    // +0x04
    C_vt620C7C* master_08;     // +0x08
    T543ED0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float work_44;                // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[3];
    short task_4c;                // +0x4C
    float Dist_52B460(T543ED0Unit* o);
    T543ED0Group* Group_52BDA0();
};
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T543ED0List {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned char State_10();
};
class C_vt6288B8_543ED0 {
public:
    T543ED0_P4(v0) T543ED0_P4(v1) T543ED0_P4(v2) virtual void v30();
    virtual void Move_34(T543ED0Unit* o, float x, float y, float z); // +0x34
    virtual void v38(); virtual void v3c(); T543ED0_P4(v4) virtual void v50();
    virtual void SetTarget_54(int v);                    // +0x54
    virtual void SetTarget2_58(T543ED0Unit* target);      // +0x58
    virtual void SetState_5C(int v);                  // +0x5C set state
    int pad_04;
    T543ED0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T543ED0Unit* target_10;       // +0x10
    T543ED0Unit* target2_14;      // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2C
    S589AF0* type_30;         // +0x30
    T543ED0List* actions_34;      // +0x34
    char pad_38[0x40 - 0x38];
    int f40;                      // +0x40
    int f44;                      // +0x44
    int f48;                      // +0x48
    short w4c;                    // +0x4C
    char pad_4e[2];
    float f50;                    // +0x50
    float f54;                    // +0x54
    unsigned char Update_543ED0();
};
// W11 (369, 2768 vs 2551 bytes): cross-jumping only. Ours has 30 SetState
// (+0x5C) call sites vs 24 and 38 vs 34 rets; the shared exit block follows
// case 7's SetState(8) in ours but case 4's timer SetState(4) in the orig;
// the orig keeps the late case 8 `SetState(1)/SetState(2)` chain copies and
// sends case 11/15's into them (ours: L894 -> L659). Not yet attempted.
// WIP: 101 instructions differ (was 140; permute: expanded timer_2c += to assignment, duplicated merged case body for case 4; cleaned pad). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 92/95 = codegen: the original cross-jumps repeated `slot +0x5C(n); return 0` exits into shared blocks; ours keeps copies (branch senses inverted, same values)
// big-WIP 2026-12-17: 101 -> 39. Case 6: the original loads `this`'s vptr once
// before the work_44 test (both arms picked edx, then head-merged). That needs
// the SetTarget arm first with its own SetState(3) copy, so the rr cursor puts
// the SetState(7) vptr on edx too (pickdiff/pickwhatif). Left: case 11/15's
// SetState(2) copies (0x210, 0x25C) the original sends into case 8's chain.
// blk-near 2026-12-18: 2 tries + guided_search baseline --force no gain (blk 61);
// moved case 11/15 after case 8 (82), swapped before case 4 (61), direct return 0
// in case 11/15 SetState(2) arms (112).
WIP_FUNC(0x543ED0)
unsigned char C_vt6288B8_543ED0::Update_543ED0()
{
    if (target_id_18 != -1 && !unit_08->owner_0c->world_8c->GetObject_5EA420(target_id_18))
        SetTarget_54(0);
    if (target2_id_1c != -1 && !unit_08->owner_0c->world_8c->GetObject_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    switch (state_0c) {
    case 3:
        if (timer_2c < 0.0) {
            T543ED0Unit* u = unit_08;
            timer_2c += u->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = -10.0f;
                if (target2_14)
                    u->Note_170(u->id_04, u->id_04, 0x202, 0x265, f40, target2_14->id_04);
                else if (u->master_08->drop_site_108 == -1)
                    u->Note_170(u->id_04, u->id_04, 0x202, 0x265, f40, -1);
                else {
                    T543ED0Unit* o = u->owner_0c->arr_78->Find_49A6F0(
                        u->master_08->drop_site_108, u->master_08->drop_site2_10A,
                        u->x_38, u->y_3c, 1, 2, u);
                    if (o)
                        unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, o->id_04);
                    else
                        unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, 0);
                }
            }
        }
        break;
    case 11:
    case 15:
        switch (actions_34->State_10()) {
        case 4:
            SetTarget_54(0);
            if (state_0c == 11)
                SetState_5C(0xb);
            else
                SetState_5C(0xf);
            break;
        case 1:
        case 2:
        case 5:
            if (state_0c == 11)
                SetState_5C(3);
            else if (unit_08->owner_0c->M_48F970())
                SetState_5C(1);
            else
                SetState_5C(2);
            break;
        case 3:
            if (unit_08->owner_0c->M_48F970() == 1)
                SetState_5C(0xd);
            else if (state_0c == 11)
                SetState_5C(3);
            else
                SetState_5C(2);
            break;
        }
        break;
    case 4:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0f) {
                timer_2c = 0;
                if (f40 == 10)
                    SetState_5C(4);
                else
                    SetState_5C(0xb);
            }
            break;
        }
        switch (actions_34->State_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 3:
            if (unit_08->owner_0c->M_48F970() == 1)
                SetState_5C(0xd);
            else {
                timer_2c = -3.0f;
                unit_08->Idle_2EC();
            }
            break;
        case 1:
        case 2:
            SetState_5C(6);
            break;
        }
        break;
    case 12:
        switch (actions_34->State_10()) {
        case 3:
            SetState_5C(3);
            break;
        case 4:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 1:
        case 2:
        case 5:
            if (target_10)
                SetState_5C(4);
            else
                SetState_5C(3);
            break;
        }
        break;
    case 6: {
        T543ED0Unit* t = target_10;
        if (!t) {
            SetState_5C(3);
            break;
        }
        if (unit_08->Turn_2F0(t, 0, 0)) {
            if (!(target_10->work_44 > 0.0f)) {
                SetTarget_54(0);
                SetState_5C(3);
                break;
            }
            SetState_5C(7);
            break;
        }
        SetState_5C(3);
        break;
    }
    case 10: {
        T543ED0Unit* t = target_10;
        if (!t) {
            SetState_5C(3);
            break;
        }
        if (!t->Busy_D8() && target_10->Value_13C() == -1.0f) {
            SetState_5C(0xc);
            break;
        }
        timer_2c = timer_2c + unit_08->owner_0c->world_8c->delta_sec_a8;
        if (timer_2c < 0.0f)
            break;
        t = target_10;
        if (t->x_38 == f50 && t->y_3c == f54) {
            SetState_5C(0xc);
            break;
        }
        if (unit_08->Dist_52B460(t) > 1.5f) {
            SetState_5C(4);
            break;
        }
        t = target_10;
        f50 = t->x_38;
        f54 = t->y_3c;
        unit_08->Turn_2F0(t, 0, 0);
        timer_2c = -1.0f;
        break;
    }
    case 7: {
        T543ED0Unit* t = target_10;
        if (!t) {
            if (unit_08->work_44 > 0.0f)
                SetState_5C(8);
            else
                SetState_5C(3);
            break;
        }
        float rate;
        if (*(int*)((char*)g_6645c4 + 0x9dc))
            rate = t->work_44;
        else
            rate = unit_08->owner_0c->world_8c->delta_sec_a8 * unit_08->master_08->work_rate_104 * type_30->workValue1_1c;
        if (rate > t->work_44)
            rate = t->work_44;
        float mult;
        if (type_30->resMult_16 != -1)
            mult = unit_08->owner_0c->attr_a8[type_30->resMult_16];
        else
            mult = 1.0f;
        float cap = (float)unit_08->master_08->resource_capacity_84 * mult;
        float amt = mult * rate;
        float room = cap - unit_08->work_44;
        if (amt > room) {
            float over = amt - room;
            amt = amt - over;
            rate = rate - over / mult;
        }
        t->Work_8C(-rate, 1, 0);
        if (target_10->work_44 < 0.1f) {
            amt = amt + target_10->work_44 + 0.01f;
            target_10->Work_8C(0, 0, 0);
        }
        unit_08->Work_8C(amt, 1, 0);
        T543ED0Unit* u = unit_08;
        float d = (float)fabs(u->work_44 - cap);
        if (u->work_44 < cap && d < 0.1f && target_10->work_44 >= d) {
            target_10->Work_8C(-d, 1, 0);
            unit_08->Work_8C(d, 1, 0);
        }
        if (d < 0.1f || target_10->work_44 <= 0.0f)
            SetState_5C(8);
        break;
    }
    case 8:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetTarget2_58(0);
                SetState_5C(8);
            }
            break;
        }
        switch (actions_34->State_10()) {
        case 3:
        case 4:
            timer_2c = -3.0f;
            unit_08->Idle_2EC();
            break;
        case 5:
            timer_2c = -3.0f;
            unit_08->Idle_2EC();
            break;
        case 1:
        case 2: {
            if (!target2_14) {
                SetState_5C(8);
                break;
            }
            if (unit_08->Dist_52B460(target2_14) > 1.0) {
                timer_2c = -3.0f;
                unit_08->Idle_2EC();
                break;
            }
            if (type_30->depositSnd_48)
                type_30->depositSnd_48->Play_51FF10(1, 0, 0, -1, -1);
            short kind = type_30->resOut_18;
            if (kind == -1)
                kind = unit_08->task_4c;
            unit_08->owner_0c->Give_78(kind, unit_08->work_44, 1);
            T543ED0Unit* u = unit_08;
            T543ED0Player* p = u->owner_0c;
            p->Score_58(u->id_04, kind, (int)u->work_44);
            unit_08->SetTask_88(-1, 0);
            if (target_10) {
                SetTarget2_58(0);
                SetState_5C(4);
                break;
            }
            int r = -1;
            if (unit_08->Group_52BDA0()) {
                if (unit_08->Group_52BDA0()->TargetType_412C10() != -1)
                    r = unit_08->Group_52BDA0()->Slot_BC(unit_08->Group_52BDA0()->TargetType_412C10());
                else if (unit_08->Group_52BDA0()->PrevTargetType_412C20() != -1)
                    r = unit_08->Group_52BDA0()->Slot_BC(unit_08->Group_52BDA0()->PrevTargetType_412C20());
                else
                    r = unit_08->Group_52BDA0()->Slot_BC(f40);
                if (r != -1) {
                    int id;
                    if (r == 0) {
                        if (target2_14)
                            id = unit_08->Group_52BDA0()->Pick_40(0, target2_14->id_04, 2, 0);
                        else
                            id = unit_08->Group_52BDA0()->Pick_40(0, -1, 2, 0);
                    } else {
                        if (target2_14)
                            id = unit_08->Group_52BDA0()->Pick_40(r, target2_14->id_04, -1, 0);
                        else
                            id = unit_08->Group_52BDA0()->Pick_40(r, -1, -1, 0);
                    }
                    if (id != -1) {
                        T543ED0Unit* o = ((T543ED0Unit*)unit_08->owner_0c->world_8c->GetObject_5EA420(id));
                        if (o)
                            Move_34(o, o->x_38, o->y_3c, o->z_40);
                        break;
                    }
                }
            }
            if (unit_08->owner_0c->M_48F970() == 1 && r)
                SetState_5C(1);
            else if (*(int*)&x_20 != 0xbf800000 && *(int*)&y_24 != 0xbf800000)
                SetState_5C(0xb);
            else if (unit_08->owner_0c->M_48F970())
                SetState_5C(1);
            else
                SetState_5C(2);
            break;
        }
        }
        break;
    case 1:
        if (!unit_08->owner_0c->M_48F970())
            SetState_5C(2);
        return 1;
    case 13:
        unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x265, 0, 0);
        return 3;
    }
    return 0;
}
#undef T543ED0_P16
#undef T543ED0_P4
#endif

// 0x544960 — the type's +0x40 value while the unit works on this task with a
// positive work rate, else its +0x34 value.
MATCH_FUNC(0x544960)
int C_vt6288B8::M_544960()
{
    S589AF0* t = task_30;
    if (t->resIn_14 != -1 && t->resIn_14 == actor_08->attribute_type_held_4c
        && (int)actor_08->attribute_amount_held_44 > 0 && ((int)t->carryGfx_40))
        return ((int)t->carryGfx_40);
    return ((int)t->moveGfx_34);
}

// 0x544990 — vtable +0x2C: code 1 when the player's 0x48F970 is set, else 2.
MATCH_FUNC(0x544990)
int C_vt6288B8::Stop_544990()
{
    if (!((T6288B8Player*)actor_08->owner_0c)->M_48F970()) {
        SetState_4015F0(2);
        return 1;
    }
    SetState_4015F0(1);
    return 1;
}

// 0x5449D0 — vtable +0x30: a drop site of the unit's player accepting the
// unit type's +0x108/+0x10A resources while carrying (code 8 via slot
// +0x58); another object to work (code 4); else move to the point (0xF).
#include "types/game/M401930.h"
class U5449D0Obj {
public:
    char pad_00[8];
    M401930* master_08;     // +0x08
    void* player_0c;              // +0x0C
    char pad_10[0x44 - 0x10];
    float carry_44;               // +0x44
};
MATCH_FUNC(0x5449D0)
int C_vt6288B8::Work_5449D0(U5449D0Obj* o, float x, float y, float z)
{
    if (o) {
        U5449D0Obj* u = (U5449D0Obj*)actor_08;
        if (o->player_0c == u->player_0c
            && (o->master_08->id_10 == u->master_08->work_id_108 || o->master_08->id_10 == u->master_08->work_id_10a)
            && u->carry_44 > 0.0f) {
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            *(int*)((char*)this + 0x2c) = 0;
            SetTarget2_409B50((C_vt61CE24*)o);
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((C_vt61CE24*)o);
        SetTarget2_409B50(0);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}

// 0x544AB0 — slot 21 (set target): base 0x409AD0, then reset the counters.
MATCH_FUNC(0x544AB0)
void C_vt6288B8::SetTarget_544AB0(C_vt61CE24* t)
{
    Hook_409AD0(t);
    f44 = 0;
    w4c = 0;
    f50 = -1.0f;
    f54 = -1.0f;
}

// 0x544AE0 — gather up to 16 connected objects of type 0x252 (same owner,
// state 2, idle, slot +0x13C == -1) visible within 3 tiles, recursively,
// telling each one about `origin` (slot +0xA8). Ids go to g_740994[g_7409D4].
#ifndef MATCHED_NATIVE
#include "types/game/M401930.h"
class T544AE0Unit;
struct T544AE0Tile {
    char pad_00[0x0d];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0x0e];
    T544AE0Unit** list_14;        // +0x14
    char pad_18[0x1c - 0x18];
};
struct T544AE0Map {
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T544AE0Tile** rows_8e8c;      // +0x8E8C
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T544AE0Vis { public: char Get_5DDB50(int x, int y); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T544AE0Unit {
public:
    T6288B8_PAD4(a) T6288B8_PAD4(b) T6288B8_PAD4(c) T6288B8_PAD4(d)
    T6288B8_PAD4(e) T6288B8_PAD4(f) T6288B8_PAD4(g) T6288B8_PAD4(h)
    T6288B8_PAD4(i) T6288B8_PAD4(j)
    virtual void k0(); virtual void k1();
    virtual void Notify_A8(T544AE0Unit* o, float x, float y, float z);  // +0xA8
    virtual void k3();
    T6288B8_PAD4(l) T6288B8_PAD4(m)
    virtual void n0(); virtual void n1();
    virtual int Busy_D8();                                         // +0xD8
    virtual void n3();
    T6288B8_PAD4(o) T6288B8_PAD4(p) T6288B8_PAD4(q) T6288B8_PAD4(r)
    T6288B8_PAD4(s)
    virtual void u0(); virtual void u1(); virtual void u2();
    virtual float Value_13C();                                     // +0x13C
    int id_04;                    // +0x04
    M401930* master_08;     // +0x08
    C_vt622368* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[4];
    unsigned char state_48;       // +0x48
};
extern int g_7409D4;
extern int g_740994[16];
static inline int Seen_544AE0(int id)
{
    for (int n = 0; n < g_7409D4; n++)
        if (id == g_740994[n])
            return 1;
    return 0;
}
MATCH_FUNC(0x544AE0)
void C_vt6288B8::Collect_544AE0(T544AE0Unit* u, T544AE0Unit* origin)
{
    if (u == (T544AE0Unit*)target_10)
        g_7409D4 = 0;
    else
        u->Notify_A8(origin, origin->x_38, origin->y_3c, origin->z_40);
    g_740994[g_7409D4++] = u->id_04;
    if (g_7409D4 >= 16)
        return;
    int x = (int)u->x_38;
    int x1 = x + 3;
    int x0 = x - 3;
    int y = (int)u->y_3c;
    int y0 = y - 3;
    int y1 = y + 3;
    T544AE0Map* map = ((T544AE0Map*)u->owner_0c->world_8c->map_34);
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            if (((T544AE0Vis*)actor_08->owner_0c->visible_88)->Get_5DDB50(i, j) != 0xf)
                continue;
            T544AE0Tile* tile = &map->rows_8e8c[j][i];
            for (int k = 0; k < tile->count_0d; k++) {
                T544AE0Unit* o = tile->list_14[k];
                if (o->master_08->id_10 == 0x252
                    && o->owner_0c == ((void*)actor_08->owner_0c)
                    && o->state_48 == 2
                    && !o->Busy_D8()
                    && o->Value_13C() == -1.0f) {
                    if (Seen_544AE0(o->id_04))
                        continue;
                    Collect_544AE0(o, origin);
                    if (g_7409D4 >= 16)
                        return;
                }
            }
        }
    }
}
#endif
