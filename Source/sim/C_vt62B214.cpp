#include "C_vt62B214.hpp"

extern int __stdcall sub_58A5C0(TlTask62B214* t);   // base task lookup delegate

// The skeleton's own free factory for this class: allocate 0xC and run the
// base init 0x58A130 (vtable 0x62AA3C, +4/+8 cleared), then store the derived
// literal vtable 0x62B214. No caller in the catalog, no `this` read => free
// function; kept in the owning class TU, before 5C2370 in address order.
#include "sim/C_vt62AA3C.hpp"   // S58A130
class TBase598360 {
public:
    int vtbl_0;
    int field_4;
    unsigned short field_8;
    TBase598360() { ((S58A130*)this)->Init_58A130(); }
    ~TBase598360();
};
TBase598360::~TBase598360() {}
class TNew598360 : public TBase598360 {
public:
    TNew598360() { *(int*)this = 0x62b214; }
};
MATCH_FUNC(0x598360)
C_vt62B214* Create_598360()
{
    return (C_vt62B214*)new TNew598360();
}

// Remaining diff is register allocation (~85% of lines equal): the original
// caches this/action/actor/target in esi/di/ebp/ebx at entry and reloads the
// params from their slots later; ours picks other regs per region.
// W11 structure check (code 0xC5E orig vs 0xC36 ours; the rest of the obj size
// is the byte switch table): (1) the first task loop ends `jge post; jmp top`
// with the found block before the post-loop code in the original: an explicit
// latch (`for (i = 0; i < count; ) {... next0: if (++i >= count) break; }`,
// continues as `goto next0`) reproduces it, the 0 store as an immediate and 24
// of the 40 missing bytes, but the diff count rises 518 -> 541 (registers), so
// it is not applied. (2) the original keeps two redundant null tests that ours
// drops: `actor != 0` before the 0x32 block (orig 0x595, all preds know actor
// != 0) and `target != 0` before the 0x252 block (orig 0xBC3; the 0xD block's
// target == 0 edge jumps to it, ours threads it to the Find_58A3C0 tail).
// Dead `&actor` / `&target` takes: dropped, no change.
// WIP: 235 instructions differ (was 268; permute: duplicated merged case bodies for 15/16/18/45/46/50, comm swaps f1c4!=0, owner==actor->owner and f35==4, paren remove v1c condition and paren restore outer; cleaned pads and case label formatting; restored outer paren). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/4 = codegen: all four are our switch table bytes disassembled past the original's body end
// 2026-12-21 (wave 5, 183 -> 177): the permuter's duplicated cls cases merged back (46/50/56 into the
// bits & 2 list, 18/43 into one: 177); merging the s cases 0/15/16/17 costs 21. Left: the original keeps
// actor in ebp and action in di with no zero register (test ebx,ebx); ours has #0 in edi, action in bp.
// The first test's last actor->owner read through an inline accessor (greedy accessor search): 177 -> 175.
static inline TlPlayer62B214* Owner_5C2370(TlUnit62B214* u) { return u->owner; }
WIP_FUNC(0x5C2370)
TlTask62B214* C_vt62B214::GetTask_5C2370(TlUnit62B214* actor, TRIBE_Master_Building_Object* master, TlUnit62B214* target,
                                         int a4, int a5, int a6, short action, int a8)
{
#ifndef MATCHED_NATIVE
    C_vt62B214* self = this;
    int flag = 0;

    if ((a8 == 1 || action == 3) && target != 0
        && (target->owner == actor->owner
            || ((actor->owner->v1c(target->owner->id) && target->owner->v1c(Owner_5C2370(actor)->id))))
        && target->owner->id != 0 && target->state == 2 && target->master->type_04 == 0x50
        && master->type_04 == 0x46) {
        TlUnit62B214* u = target;
        if (target->f1c4 != 0) u = target->f1c4;
        TRIBE_Master_Building_Object* um = u->master;
        if (um->garrison_capacity_30 > 0) {
            for (int i = 0; i < count; i++) {
                TlTask62B214* t = list[i];
                if (t->action_type == 3 && t->f08 == 3 && (action == -1 || action == 3)) {
                    unsigned char bits = um->f200;
                    switch (master->cls_16) {
                    case 0: case 6: case 44: case 45: case 46: case 50: case 56:
                        if (!(bits & 2)) continue;
                        break;
                    case 12: case 36: case 47: case 57:
                        if (!(bits & 4)) continue;
                        break;
                    case 4: case 19: case 59:
                        if (!(bits & 1)) continue;
                        break;
                    case 18: case 43:
                        if (!(bits & 8)) continue;
                        break;
                    default:
                        continue;
                    }
                    short x;
                    int y;
                    int z;
                    u->v36c(&x, &y, &z, 0, 0);
                    if (x == 0x7c || x == 0x7d) return 0;
                    return t;
                }
            }
        }
        if (action == -1 && master->cls_16 == 4) flag = 1;
    }
    if (action == 3 && (target == 0 || target->master->cls_16 != 0x14)) return 0;
    if (a8 == 2) return 0;

    if (target != 0 && target->master->type_04 == 0x50 && 0 != target->f1c4) target = target->f1c4;

    if (actor != 0) {
        if (actor->f4c == 0x39 && target != 0 && target->state == 2
            && target->owner->id == actor->owner->id && target->master->id_10 == 0x6d) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x87) return t;
            }
        }
        if (actor->owner->attributes[95] == 2.0f
            && (actor->master->id_10 == 0x1c0 || actor->master->id_10 == 0x222)
            && target != 0 && target->master->cls_16 == 4
            && actor->owner->v18(target->owner->id)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x87) return t;
            }
        }
        if (actor->owner->attributes[95] == 3.0f
            && (actor->master->id_10 == 0x1c0 || actor->master->id_10 == 0x222)
            && target != 0 && target->master->cls_16 == 3
            && actor->owner->v18(target->owner->id)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x7a) return t;
            }
        }
    }

    short s = actor->f4c;
    if (s != -1 && actor->f44 > 0.0f && target != 0 && target->state == 2
        && target->owner->id == actor->owner->id) {
        int alt = -1;
        int want;
        if (master->cls_16 == 0x15) {
            switch (s) {
            case 9: case 0x11:
                want = 0x2d;
                break;
            default:
                goto skip;
            }
        } else {
            switch (s) {
            case 2: case 3: case 56:
                want = 0x6d; alt = 0x248;
                break;
            case 1:
                want = 0x6d; alt = 0x232;
                break;
            case 0: case 15:
                want = 0x6d; alt = 0x44;
                break;
                case 16:
                want = 0x6d; alt = 0x44;
                break;
                case 17:
                want = 0x6d; alt = 0x44;
                break;
            default:
                goto skip;
            }
        }
        int tid = target->master->id_10;
        if (tid == want || tid == alt) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->f14 == s && (t->action_type == 5 || t->action_type == 0x6e || t->action_type == 0x6f)
                    && (action == -1 || action == t->action_type))
                    return t;
            }
        }
        if (tid == want || tid == alt) return 0;
    }
skip:
    if (target != 0) {
        if (actor != 0 && actor->owner == target->owner && target->master->type_04 == 0x50 && target->state == 0) {
            int r1;
            int r2;
            int r3;
            target->v36c(&r1, &r2, &r3, 0, 0);
            if ((short)r3 == 100) {
                r1 = 0;
            } else if ((short)r1 == 0x7c || (short)r1 == 0x7d) {
                goto not_bld;
            }
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x65 && (action == -1 || action == 0x65)) return t;
            }
            return 0;
        }
not_bld:
        if (actor != 0 && target->master->id_10 == 0x32) {
            int found = 0;
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 5 && t->f0a == 0x32 && (action == -1 || action == 5)) {
                    if (actor->vd8() == target || !target->f4f) return t;
                    found = 1;
                }
            }
            if ((found || actor->master->cls_16 == 4) && action == -1) return 0;
        }
        if ((target->owner == actor->owner
             || (actor->owner->v1c(target->owner->id) && target->owner->v1c(actor->owner->id)))
            && target->state < 3 && target->master->cls_16 == 0x14) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 3 && t->f08 == 0x14 && (action == -1 || action == 3)) return t;
            }
            if (action == 3) return 0;
            if (action == -1) flag = 1;
        }
        if (target->state < 3 && (target->master->id_10 == 0x2d || target->master->id_10 == 0x54)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x6f
                    && (t->f0a == target->master->id_10 || t->f08 == target->master->cls_16)
                    && (action == -1 || action == 0x6f))
                    return t;
            }
        }
        if (actor != 0
            && (target->owner == actor->owner || target->owner->id == 0
                || actor->owner->v1c(target->owner->id))) {
            TRIBE_Master_Building_Object* m = target->master;
            if ((m->type_04 == 0x50 || m->cls_16 == 0x14 || m->cls_16 == 0x15
                 || m->cls_16 == 0x16 || m->cls_16 == 2 || m->cls_16 == 0x35
                 || m->cls_16 == 0xd || m->cls_16 == 0x33 || m->cls_16 == 0x36
                 || m->cls_16 == 0x37)
                && m->hit_points_2a > target->hp && target->state < 3) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x6a && (t->f08 == -1 || t->f08 == 0)
                        && (action == -1 || action == 0x6a))
                        return t;
                }
            }
        }
    }
    if (flag) return 0;

    if (actor != 0) {
        short mc = master->cls_16;
        if (mc == 0x12) {
            if (target != 0) {
            if (target->owner != actor->owner && target->state < 3 && target->owner->id > 0
                && !actor->owner->v1c(target->owner->id)) {
                short g = target->master->cls_16;
                if (g != 1 && g != 0x2a && g != 0x3a && g != 0xe && target->master->id_10 != 0x32) {
                    for (int i = 0; i < self->count; i++) {
                        TlTask62B214* t = self->list[i];
                        if (t->action_type == 0x68 && (action == -1 || action == 0x68)) return t;
                    }
                    return 0;
                }
            }
            if (target->master->cls_16 == 0x2a) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x84 && (action == -1 || action == 0x84)) return t;
                }
            }
            if (target->owner == actor->owner || actor->owner->v1c(target->owner->id)) {
                TRIBE_Master_Building_Object* m = target->master;
                if (m->hit_points_2a > target->hp && target->state < 3) {
                    short g = m->cls_16;
                    if (g != 0x15 && g != 2 && g != 0x14 && g != 0x16 && g != 0x35 && g != 0x33
                        && g != 0x36 && g != 0xd && g != 0x37 && g != 1 && g != 0x1b && g != 0x34
                        && g != 0x27 && g != 3) {
                        for (int i = 0; i < self->count; i++) {
                            TlTask62B214* t = self->list[i];
                            if (t->action_type == 0x69 && (action == -1 || action == 0x69)) return t;
                        }
                        return 0;
                    }
                }
            }
            }
            return 0;
        }
        if (mc == 0x35 && target != 0 && target->owner != actor->owner && target->state < 3
            && target->owner->id > 0 && !actor->owner->v1c(target->owner->id)) {
            short g = target->master->cls_16;
            if (g == 2 || g == 0x14 || g == 0x15 || g == 0x16 || g == 0x35) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x68 && (action == -1 || action == 0x68)) return t;
                }
                return 0;
            }
        }
        if (target != 0 && target->state < 3
            && (target->owner == actor->owner || actor->owner->v1c(target->owner->id)
                || target->master->cls_16 == 1)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0xd) return (action == t->action_type) ? t : 0;
            }
        }
        if (target != 0 && target->master->id_10 == 0x252 && actor->master->cls_16 == 4) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x6e && t->f0a == 0x252 && (action == -1 || action == 0x6e)) return t;
            }
            return 0;
        }
    }
    return Find_58A3C0(actor, master, target, a4, a5, a6, -1, 0);
#else
    return 0;
#endif
}

// 0x5C3070 — slot 2 task lookup: a task whose +6 type word is 0x68 asks for
// the base target lookup (returns 1); otherwise delegate to 0x58A5C0.
MATCH_FUNC(0x5C3070)
int C_vt62B214::Check_5C3070(TlTask62B214* t)
{
    if (t->action_type == 0x68)
        return 1;
    return sub_58A5C0(t);
}
