// C_vt6288B8 — see C_vt6288B8.hpp.
#include "C_vt6288B8.hpp"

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
// version (g_6611fc). WIP: VC6 tail-duplicates the EH epilogue into the
// 10.53 read branch (orig jumps to one shared epilogue) and stores the else
// defaults f50,f54,w4c (orig w4c first); tried all 24 store orders, swapped
// arms, inline Reset() helper, permute.py --pragmas: no change.
extern float g_6611fc;
int __cdecl sub_4BE980(int file, void* buf, int len);
class C_vt6288B8_5431C0 : public T409600Action {
public:
    C_vt6288B8_5431C0(int file, int unit);
};
WIP_FUNC(0x5431C0)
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

extern void __stdcall sub_409600(int a1, int a2);
// 0x5433C0 — five-argument constructor wrapper with constant defaults +0x40..+0x54.
extern char g_vt_6288B8f;
class Sc5433C0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    short word_4c;               // +0x4c
    char pad_4e[2];
    float field_50;               // +0x50
    float field_54;               // +0x54
    Sc5433C0* Init_5433C0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x5433C0)
Sc5433C0* Sc5433C0::Init_5433C0(int a1, int a2, int a3, int a4, int a5)
{
    // Store order found by hill-climbing over all 12 stores (VC6's scheduler
    // reorders `this` stores freely; source order only steers it).
    sub_409600(a1, 1);
    this->field_44 = 0;
    this->field_30 = a2;
    *(void**)this = &g_vt_6288B8f;
    this->type_04 = 0x6e;
    this->word_4c = 0;
    this->field_50 = -1.0f;
    this->field_54 = -1.0f;
    this->field_48 = -1;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = -1;
    return this;
}

// 0x543420 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 / +0x4C
// (2 bytes) / +0x50 / +0x54 / +0x48.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt6288B8_543420 : public TActView {
public:
    int f40;                      // +0x40
    int f44;                      // +0x44
    int f48;                      // +0x48
    short f4c;                    // +0x4C
    short pad_4e;
    int f50;                      // +0x50
    int f54;                      // +0x54
    void Save_543420(int file);
    int M_544990();
};
MATCH_FUNC(0x543420)
void C_vt6288B8_543420::Save_543420(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 4);
    sub_4BEBD0(file, &f4c, 2);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &f54, 4);
    sub_4BEBD0(file, &f48, 4);
}

// 0x543480 — slot 7 (sub-action finished): keep the unit's task in step;
// on success re-target a same-owner work object (state 8), else state 4/3.
MATCH_FUNC(0x543480)
void C_vt6288B8::Done_543480(unsigned char ok)
{
    if (unit_08->task_4c != type_30->id_14)
        unit_08->SetTask_88(type_30->id_14, 0);
    if (ok) {
        T6288B8Unit* t = target_10;
        if (t) {
            T6288B8Unit* r = t;
            if (t->master_08->kind_04 == 0x50 && t->parent_1c4)
                r = t->parent_1c4;
            T6288B8Unit* u = unit_08;
            if (t->owner_0c == u->owner_0c
                && (r->master_08->id_10 == u->master_08->work_id_108
                    || r->master_08->id_10 == u->master_08->work_id_10a)
                && u->work_44 > 0.0f) {
                M_58(t);
                M_54(0);
                x_20 = -1.0f;
                y_24 = -1.0f;
                z_28 = -1.0f;
                Vat_5C(8);
            } else
                Vat_5C(4);
        } else
            Vat_5C(3);
    } else
        Vat_5C(3);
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
WIP_FUNC(0x543560)
void C_vt6288B8::SetState_543560(unsigned char s)
{
    T6288B8MoveObj* mv;
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        if (f40 == 10) {
            if (!((T6288B8Player*)unit_08->owner_0c)->M_48F970()) {
                Vat_5C(2);
                return;
            }
            Vat_5C(1);
            return;
        }
        if (target2_14)
            unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, target2_14->id_04);
        else if (unit_08->master_08->work_id_108 == -1)
            unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, -1);
        else {
            T6288B8Unit* o = ((T6288B8Player*)unit_08->owner_0c)->arr_78->Find_49A6F0(
                unit_08->master_08->work_id_108, unit_08->master_08->work_id_10a,
                unit_08->x_38, unit_08->y_3c, 1, 2, unit_08);
            if (o)
                unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, o->id_04);
            else
                unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x265, f40, 0);
        }
        unit_08->Gfx_40(Value_547F20());
        timer_2c = -10.0f;
        return;
    case 2:
        unit_08->Gfx_40(Value_547F20());
        M_54(0);
        M_58(0);
        timer_2c = 0;
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        return;
    case 11:
    case 15: {
        timer_2c = 0;
        T6288B8MovePt* a = new T6288B8MovePt(unit_08, x_20, y_24, z_28, type_30->range_24, M_544960());
        if (!a) {
            Vat_5C(0xd);
            return;
        }
        a->f3d = 1;
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 4: {
        timer_2c = 0;
        T6288B8Unit* t;
        t = target_10;
        if (!t) {
            Vat_5C(0xd);
            return;
        }
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        float range;
        range = type_30->range_24;
        if (t->state_48 <= 2) {
            if (t->master_08->id_10 != 0x252 || t->owner_0c != unit_08->owner_0c) {
                Vat_5C(0xc);
                return;
            }
            range = 1.5f;
        }
        mv = new T6288B8MoveObj(unit_08, target_10, range, M_544960());
        goto queue;
    }
    case 12: {
        timer_2c = 0;
        T6288B8Attack* a = new T6288B8Attack(unit_08, target_10, M_544960(), type_30->f38, 0,
            unit_08->master_08->f134, unit_08->master_08->f158,
            unit_08->master_08->w144, unit_08->master_08->w14a);
        if (!a) {
            Vat_5C(0xd);
            return;
        }
        a->f3d = 1;
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6: {
        T6288B8Unit* t = target_10;
        if (t && t->master_08->id_10 == 0x252 && t->state_48 <= 2) {
            if (t->owner_0c != unit_08->owner_0c) {
                Vat_5C(0xc);
                return;
            }
            T6288B8Unit* o;
            if (f48 != -1)
                o = (T6288B8Unit*)((T6288B8Player*)unit_08->owner_0c)->world_8c->Find_5EA420(f48);
            else
                o = ((T6288B8Player*)t->owner_0c)->arr_78->Find_49A6F0(0x6d, 0x44, t->x_38, t->y_3c, 1, 2, 0);
            if (!o) {
                Vat_5C(0xc);
                return;
            }
            f48 = o->id_04;
            float d = target_10->Dist_52B460(o);
            if (d <= 3.0f) {
                Vat_5C(0xc);
                return;
            }
            if (f44) {
                Vat_5C(0xa);
                return;
            }
            if (d >= 30.0f) {
                Vat_5C(0xc);
                return;
            }
            if (!target_10->Busy_D8() && target_10->Value_13C() == -1.0f)
                target_10->Notify_A8(o, o->x_38, o->y_3c, o->z_40);
            else
                f44 = 1;
            if (!f44) {
                f44 = 1;
                Collect_544AE0((T544AE0Unit*)target_10, (T544AE0Unit*)o);
            }
            Vat_5C(0xa);
            return;
        }
        if (t && t->master_08->id_10 == 0x252) {
            T6288B8Unit* u = unit_08;
            float dx = u->x_38 - t->x_38;
            float dy = u->y_3c - t->y_3c;
            if (dx < 0.0f)
                dx = -dx;
            if (dy < 0.0f)
                dy = -dy;
            dx = dx - (t->master_08->size_34 + u->master_08->size_34);
            dy = dy - (t->master_08->size_38 + u->master_08->size_38);
            if (dx < 0.0f)
                dx = 0.0f;
            if (dy < 0.0f)
                dy = 0.0f;
            if (sqrt(dy * dy + dx * dx) > type_30->range_24 + 0.1f) {
                Vat_5C(4);
                return;
            }
        }
        timer_2c = 0;
        unit_08->Gfx_40(M_544960());
        return;
    }
    case 10: {
        T6288B8Unit* t = target_10;
        w4c = 0;
        f50 = t->x_38;
        f54 = t->y_3c;
        unit_08->Turn_2F0(t, 0, 0);
        T6288B8Unit* u = unit_08;
        short id = u->master_08->id_10;
        if (id == 0x250)
            u->Gfx_40(((T6288B8Player*)u->owner_0c)->world_8c->gfx_44->f35bc);
        else if (id == 0x24e)
            u->Gfx_40(((T6288B8Player*)u->owner_0c)->world_8c->gfx_44->f35b4);
        timer_2c = -1.0f;
        return;
    }
    case 7:
        timer_2c = 0;
        if (unit_08->task_4c != type_30->id_14)
            unit_08->SetTask_88(type_30->id_14, 0);
        unit_08->Gfx_40(type_30->gfx_3c);
        if (type_30->snd_44)
            type_30->snd_44->Play_51FF10(1, 0, 0, -1, -1);
        return;
    case 8: {
        T6288B8Unit* u;
        u = unit_08;
        if (u->work_44 > 0.0f) {
            if (!target2_14) {
                if (u->master_08->work_id_108 != -1) {
                    M_58(((T6288B8Player*)u->owner_0c)->arr_78->Find_49A6F0(
                        u->master_08->work_id_108, u->master_08->work_id_10a, u->x_38, u->y_3c, 1, 2, u));
                    if (!target2_14)
                        M_58(((T6288B8Player*)unit_08->owner_0c)->arr_78->Find_49A6F0(
                            unit_08->master_08->work_id_108, unit_08->master_08->work_id_10a,
                            unit_08->x_38, unit_08->y_3c, 1, 2, 0));
                } else
                    M_58(0);
            }
            if (target2_14) {
                mv = new T6288B8MoveObj(unit_08, target2_14, type_30->range_24, M_544960());
            queue:
                if (!mv) {
                    Vat_5C(0xd);
                    return;
                }
                mv->f3d = 1;
                actions_34->M_405F00(mv);
                mv->SetByte_409E10(1);
                return;
            }
            unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x203, 0x265, 0, 0);
            if (!((T6288B8Player*)unit_08->owner_0c)->M_48F970()) {
                Vat_5C(2);
                return;
            }
            Vat_5C(1);
            return;
        }
        if (target_10 && !(target_10->work_44 > 0.0f))
            M_54(0);
        Vat_5C(3);
        return;
    }
    case 1:
    case 13:
    case 14:
        timer_2c = 0;
        unit_08->Gfx_40(Value_547F20());
        break;
    }
}
#endif

// 0x544960 — the type's +0x40 value while the unit works on this task with a
// positive work rate, else its +0x34 value.
MATCH_FUNC(0x544960)
int C_vt6288B8::M_544960()
{
    T6288B8Type* t = type_30;
    if (t->id_14 != -1 && t->id_14 == unit_08->task_4c
        && (int)unit_08->work_44 > 0 && t->f40)
        return t->f40;
    return t->f34;
}

// 0x544990 — vtable +0x2C: code 1 when the player's 0x48F970 is set, else 2.
MATCH_FUNC(0x544990)
int C_vt6288B8_543420::M_544990()
{
    if (!unit_08->player_0c->M_48F970()) {
        SetCode_5C(2);
        return 1;
    }
    SetCode_5C(1);
    return 1;
}

// 0x5449D0 — vtable +0x30: a drop site of the unit's player accepting the
// unit type's +0x108/+0x10A resources while carrying (code 8 via slot
// +0x58); another object to work (code 4); else move to the point (0xF).
class U5449D0Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x108 - 0x12];
    short drop_108;               // +0x108
    short drop_10a;               // +0x10A
};
class U5449D0Obj {
public:
    char pad_00[8];
    U5449D0Master* master_08;     // +0x08
    void* player_0c;              // +0x0C
    char pad_10[0x44 - 0x10];
    float carry_44;               // +0x44
};
class C_vt6288B8_5449D0 : public TActView {
public:
    int M_5449D0(U5449D0Obj* o, float x, float y, float z);
};
MATCH_FUNC(0x5449D0)
int C_vt6288B8_5449D0::M_5449D0(U5449D0Obj* o, float x, float y, float z)
{
    if (o) {
        U5449D0Obj* u = (U5449D0Obj*)unit_08;
        if (o->player_0c == u->player_0c
            && (o->master_08->id_10 == u->master_08->drop_108 || o->master_08->id_10 == u->master_08->drop_10a)
            && u->carry_44 > 0.0f) {
            SetTarget_54(0);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
            *(int*)((char*)this + 0x2c) = 0;
            SetTarget2_58((TActUnit*)o);
            SetCode_5C(8);
            return 1;
        }
        SetTarget_54((TActUnit*)o);
        SetTarget2_58(0);
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xf);
    return 1;
}

// 0x544AB0 — slot 21 (set target): base 0x409AD0, then reset the counters.
MATCH_FUNC(0x544AB0)
void C_vt6288B8::SetTarget_544AB0(T6288B8Unit* t)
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
class T544AE0Master { public: char pad_00[0x10]; short id_10; };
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
struct T544AE0World { char pad_00[0x34]; T544AE0Map* map_34; };
class T544AE0Vis { public: char Get_5DDB50(int x, int y); };
struct T544AE0Owner {
    char pad_00[0x88];
    T544AE0Vis* vis_88;           // +0x88
    T544AE0World* world_8c;       // +0x8C
};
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
    T544AE0Master* master_08;     // +0x08
    T544AE0Owner* owner_0c;       // +0x0C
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
    T544AE0Map* map = u->owner_0c->world_8c->map_34;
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
            if (((T544AE0Owner*)unit_08->owner_0c)->vis_88->Get_5DDB50(i, j) != 0xf)
                continue;
            T544AE0Tile* tile = &map->rows_8e8c[j][i];
            for (int k = 0; k < tile->count_0d; k++) {
                T544AE0Unit* o = tile->list_14[k];
                if (o->master_08->id_10 == 0x252
                    && o->owner_0c == unit_08->owner_0c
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
