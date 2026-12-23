#include "ptrint.h"
#include "C_vt6296A0.hpp"
#include "crt/crt_callees.hpp"

// 0x550900 — constructor: base 0x40B6B0(a1, a2) (T_40B6B0,
// app/C_vt61D384.hpp), clear +0x314, vtable (stored explicitly: the base is
// not polymorphic).
#ifndef MATCHED_NATIVE
#include "app/C_vt61D384.hpp"
class C_vt6296A0_550900 : public T_40B6B0 {
public:
    int f314;                     // +0x314
    C_vt6296A0_550900(int a1, int a2);
};
#endif

// Scalar deleting destructor wrappers.

// 0x550950 — load constructor: base 0x40B7D0(a1, fd) (T_40B7D0,
// app/C_vt61D384.hpp), clear +0x314, vtable (the base is not polymorphic, so
// the vptr is stored explicitly).
#ifndef MATCHED_NATIVE
class C_vt6296A0_550950 : public T_40B7D0 {
public:
    int f314;                     // +0x314
    C_vt6296A0_550950(int a1, int fd);
};
#endif

#include "sim/C_cluster_5502B0.hpp"

// 0x5509A0 — 1 unless the area (+0x2FC/+0x300 inside +0x308/+0x30C) is valid
// and some pending node matches the unit's type (or its tile, for type -1).
// The original builds an unused local node (0x40B4F0 / 0x40B5E0, EH state 0).
#ifndef MATCHED_NATIVE
extern int g_664558;
class T5509A0Tmp {
public:
    T5509A0Tmp();                 // 0x40B4F0
    ~T5509A0Tmp();                // 0x40B5E0
    char pad_00[0x6c];
    T5509A0Tmp* next_6c;          // +0x6C
    T5509A0Tmp* prev_70;          // +0x70
    char pad_74[0x80 - 0x74];
};
#endif
#include "sim/S55SetBulk.hpp"
#include "vtable.h"

// 0x550B60 — walk the tiles from (x0, y0) to (x1, y1) one step per axis and
// count the object's slot +0x24 path results: out[0] = 5s, out[1] = 0s.
class T550B60Obj {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual unsigned char Path_24(T5502B0Diplo* d, float x, float y, int a, int b, char c, int e, int f, int g, int h, int i, int j);
    char pad_04[0x6c - 4];
    char f6c;                     // +0x6C
};

// 0x550C70 — pick a build spot for node `u`: walls (0x2D) go straight to the
// +0x178 list; the listed types and the no-plan case ask the AI info
// (0x561340). Otherwise copy the planned nodes of u's type (or -1) at u's tile
// whose footprint is free (zone 0x52BDB0, unit slot +0x134) into a temporary
// list, pick the lowest 0x40B640 (type 0x48: by a margin of 5), place it
// (0x40C8E0) and return a copy.
// WIP: only diff is a register swap: original this=ebp (spilled to [esp+0x30],
// loop x shares ebp) and u=ebx (loop y1 shares ebx); ours swaps them (this
// spill at [esp+0x24], obj at [esp+0x30]). Tried: permute.py (6x60, no gain),
// decl order/scope of obj/zone/n/tmp/x/y/count/best, operand order of x1/y1,
// extra uses of u/this in the loop (no flip).
#ifndef MATCHED_NATIVE
class T550C70Item {
public:
    T550C70Item();                       // 0x40B4F0
    T550C70Item(T5502B0Node* n);         // 0x40B5A0
    virtual ~T550C70Item();              // 0x40B5E0
    void SetIndex_5BE8D0(PTRINT type);
    char pad_04[0x6c - 4];
    T550C70Item* next_6c;                // +0x6C
    T550C70Item* prev_70;                // +0x70
    char pad_74[0x80 - 0x74];
};
#include "sim/C_vt627094.hpp"   // folded: T550C70Zone
#define V550C70(n) virtual void v550c70_##n();
class T550C70Unit {
public:
    V550C70(00) V550C70(01) V550C70(02) V550C70(03) V550C70(04) V550C70(05) V550C70(06) V550C70(07)
    V550C70(08) V550C70(09) V550C70(0a) V550C70(0b) V550C70(0c) V550C70(0d) V550C70(0e) V550C70(0f)
    V550C70(10) V550C70(11) V550C70(12) V550C70(13) V550C70(14) V550C70(15) V550C70(16) V550C70(17)
    V550C70(18) V550C70(19) V550C70(1a) V550C70(1b) V550C70(1c) V550C70(1d) V550C70(1e) V550C70(1f)
    V550C70(20) V550C70(21) V550C70(22) V550C70(23) V550C70(24) V550C70(25) V550C70(26) V550C70(27)
    V550C70(28) V550C70(29) V550C70(2a) V550C70(2b) V550C70(2c) V550C70(2d) V550C70(2e) V550C70(2f)
    V550C70(30) V550C70(31) V550C70(32) V550C70(33) V550C70(34) V550C70(35) V550C70(36) V550C70(37)
    V550C70(38) V550C70(39) V550C70(3a) V550C70(3b) V550C70(3c) V550C70(3d) V550C70(3e) V550C70(3f)
    V550C70(40) V550C70(41) V550C70(42) V550C70(43) V550C70(44) V550C70(45) V550C70(46) V550C70(47)
    V550C70(48) V550C70(49) V550C70(4a) V550C70(4b) V550C70(4c)
    virtual int CanPlace_134(float x, float y);  // +0x134
};
class T550C70Ai {
public:
    T550C70Unit* Find_410F40(int, int, int, int, int, int, int, int, int, int);
    RGE_Static_Object* Get_410F20(PTRINT key);
};
class T550C70Info {
public:
    T5502B0Node* Place_561340(T5502B0Node* u, int a2, int a3, float rad, PTRINT a5, int a6, int a7,
                              int a8, int a9, PTRINT a10, int a11);
};
#endif
static inline int W_550C70(T6296A0List* p) { return p->f308; }

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x550900)
C_vt6296A0_550900::C_vt6296A0_550900(int a1, int a2)
    : T_40B6B0(a1, a2)
{
    f314 = 0;
    vtbl_00 = (void*)0x6296a0;
}
#endif

MATCH_FUNC(0x550930)
TribeConstructionAIModule* TribeConstructionAIModule::D_550930(int flags)
{
    Init_550980();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x550950)
C_vt6296A0_550950::C_vt6296A0_550950(int a1, int fd)
    : T_40B7D0(a1, fd)
{
    f314 = 0;
    vtbl_00 = (void*)0x6296a0;
}
#endif

MATCH_FUNC(0x550980)
void TribeConstructionAIModule::Init_550980()
{
    SET_VTABLE(this, 6296A0);
    ((T40BCE0*)this)->Init_40BCE0();
}

MATCH_FUNC(0x550990)
void S55SetBulk::SetInt_550990(PTRINT v)
{
    *(int*)((char*)this + 0x314) = v;
}

MATCH_FUNC(0x5509A0)
int T6296A0List::M_5509A0(T5502B0Node* u)
{
#ifndef MATCHED_NATIVE
    if (f2fc > 0.0 && f300 > 0.0 && f308 > f2fc && f30c > f300) {
        if (u->Type_48F970() == 0x2d)
            return 1;
        if (g_664558 == 1)
            return 1;
        if (!f_f0)
            return 1;
        T5509A0Tmp tmp;
        tmp.next_6c = &tmp;
        tmp.prev_70 = &tmp;
        for (T5502B0Node* n = sentinel_f4.next_6c; n != &sentinel_f4 && n; n = n->next_6c) {
            if (n->Type_48F970() == u->Type_48F970()
                || (n->X_40A110() == u->X_40A110() && n->Y_40A120() == u->Y_40A120() && n->Type_48F970() == -1)) {
                if (!n->M_40B630() && !n->M_40A310())
                    return 1;
            }
        }
        return 0;
    }
#endif
    return 1;
}

MATCH_FUNC(0x550B60)
void T6296A0List::Line_550B60(T550B60Obj* o, int x0, int y0, int x1, int y1, int* out)
{
#ifndef MATCHED_NATIVE
    int dx, dy;
    if (x0 == x1)
        dx = 0;
    else
        dx = (x1 > x0) ? 1 : -1;
    if (y0 == y1)
        dy = 0;
    else
        dy = (y1 > y0) ? 1 : -1;
    int x = x0;
    int y = y0;
    out[0] = 0;
    out[1] = 0;
    for (;;) {
        float fy = (float)y + 0.5f;
        float fx = (float)x + 0.5f;
        int r = o->Path_24(ai_314->diplo_f0, fx, fy, 0, 1, o->f6c, 0, 1, 1, 1, 0, 0);
        if (r == 5)
            out[0]++;
        else if (r == 0)
            out[1]++;
        if (x == x1 && y == y1)
            break;
        x += dx;
        y += dy;
    }
#endif
}

// 2026-12-21 wave 6 (66 -> 4): the inner bounds test reads f308 through an inline accessor (B5's accx5
// this-member mode, second of two sites; f30c too: 66). Left: two frame slots swapped ([esp+0x24]/[0x30]).
// 2026-12-22 wave 9 (4 -> MATCH): the type test wraps the rest of the loop body (`if (type matches) {..}`
// instead of `if (!match) continue;`, B8's cwgreedy): the slot tie of this/obj follows the block walk.
MATCH_FUNC(0x550C70)
T5502B0Node* T6296A0List::M_550C70(T5502B0Node* u, int a2, PTRINT a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    if (f2fc > 0.0 && f300 > 0.0 && f308 > f2fc && f30c > f300) {
        if (u->Type_48F970() == 0x2d) {
            T551330Node* n = AddNode_551330((PTRINT)u);
            if (n)
                return (T5502B0Node*)new T550C70Item(n);
            return 0;
        }
        if (u->Type_48F970() == 0x232 || u->Type_48F970() == 0x248 || u->Type_48F970() == 0x44
            || u->Type_48F970() == 0x4f || u->Type_48F970() == 0xea || u->Type_48F970() == 0xeb
            || u->Type_48F970() == 0xec || u->Type_48F970() == 0x48 || u->Type_48F970() == 0x75
            || u->Type_48F970() == 0x9b || g_664558 == 1 || !f_f0)
            return ((T550C70Info*)ai_314->info_1658)->Place_561340(u, a2, -1, 0, 0, -1, -1, -1, -1, a3, a4);
        T550C70Unit* obj = ((T550C70Ai*)ai_314)->Find_410F40(-1, -1, 4, -1, -1, -1, -1, -1, -1, -1);
        if (!obj)
            return 0;
        RGE_Static_Object* zone = ((T550C70Ai*)ai_314)->Get_410F20(a2);
        char z = 0;
        if (zone)
            z = zone->Sound_52BEA0();
        T550C70Item tmp;
        tmp.next_6c = &tmp;
        tmp.prev_70 = &tmp;
        int count = 0;
        int best = -1;
        for (T5502B0Node* n = sentinel_f4.next_6c; n != &sentinel_f4; n = n->next_6c) {
            if (!n)
                break;
            if (n->Type_48F970() == u->Type_48F970() || n->Type_48F970() == -1) {
                if (n->X_40A110() != u->X_40A110())
                    continue;
                if (n->Y_40A120() != u->Y_40A120())
                    continue;
                if (n->M_40B630() == 1)
                    continue;
                if (n->M_40A310() == 1)
                    continue;
                int x0 = (int)(n->X_40A0E0() - n->X_40A110());
                int y0 = (int)(n->Y_40A0F0() - n->Y_40A120());
                int x1 = (int)n->X_40A110() + x0;
                int y1 = (int)n->Y_40A120() + y0;
                if (x0 < 0 || y0 < 0 || x1 >= W_550C70(this) || y1 >= f30c)
                    continue;
                for (int x = x0; x < x1; x++) {
                    for (int y = y0; y < y1; y++) {
                        if (zone && zone->Sound_52BDB0(x, y) != z)
                            goto next;
                        if (!obj->CanPlace_134((float)x + 0.5f, (float)y + 0.5f))
                            goto next;
                    }
                }
                {
                    T550C70Item* c = new T550C70Item(n);
                    c->next_6c = &tmp;
                    c->prev_70 = tmp.prev_70;
                    tmp.prev_70->next_6c = c;
                    tmp.prev_70 = c;
                    count++;
                    if (best == -1 || best > n->M_40B640())
                        best = n->M_40B640();
                }
            next:;
            }
        }
        if (best >= 2 || best == -1) {
            T5502B0Node* r = ((T550C70Info*)ai_314->info_1658)->Place_561340(u, a2, -1, 0, 0, -1, -1, -1, -1, a3, a4);
            if (r)
                return r;
        }
        if (!count) {
            f310 = 5;
            return 0;
        }
        T550C70Item* pick = tmp.next_6c;
        T550C70Item* it = pick->next_6c;
        if (u->Type_48F970() == 0x48) {
            for (; it != &tmp && it; it = it->next_6c) {
                if (((T5502B0Node*)pick)->M_40B640() > ((T5502B0Node*)it)->M_40B640() + 5)
                    pick = it;
            }
        } else {
            for (; it != &tmp && it; it = it->next_6c)
                pick = (T550C70Item*)Lower_551450((T5502B0Node*)pick, (T5502B0Node*)it);
        }
        T5502B0Node* placed = Find_40C8E0(((T5502B0Node*)pick)->X_40A0E0(), ((T5502B0Node*)pick)->Y_40A0F0());
        placed->SetInt_40B650(1);
        placed->Inc_40B670();
        placed->SetInt_43A090(u->Id_47DA00());
        f310 = 0;
        T550C70Item* res = new T550C70Item(placed);
        res->SetIndex_5BE8D0(u->Type_48F970());
        for (T550C70Item* d = tmp.next_6c; d != &tmp && d; ) {
            T550C70Item* nx = d->next_6c;
            delete d;
            d = nx;
        }
        return (T5502B0Node*)res;
    }
    return ((T550C70Info*)ai_314->info_1658)->Place_561340(u, a2, -1, 0, 0, -1, -1, -1, -1, a3, a4);
#else
    return 0;
#endif
}

// 0x551330 — create a node for `a` over the area (+0x2FC, +0x300) and append
// it to the +0x178 list; +0x310 = 5 when the info object refused.
MATCH_FUNC(0x551330)
T551330Node* T6296A0List::AddNode_551330(PTRINT a)
{
#ifndef MATCHED_NATIVE
    T551330Node* n = ((T5502B0Info*)ai_314->info_1658)->Dock_55F200(a, f2fc, f300, 1, 2);
    if (n) {
        n->next_6c = &sentinel_178;
        T551330Node* t = tail_1e8;
        n->prev_70 = t;
        t->next_6c = n;
        tail_1e8 = n;
        count_174++;
        f310 = 0;
        return n;
    }
    f310 = 5;
#endif
    return 0;
}

// 0x5513B0 — a unit was placed: notify the first node of its type at its
// tile (0x40B660) and record the placement in the AI info (0x565100).
MATCH_FUNC(0x5513B0)
void T6296A0List::UnitPlaced_5513B0(T5502B0Unit* u, int a)
{
#ifndef MATCHED_NATIVE
    for (T5502B0Node* n = sentinel_f4.next_6c; n != &sentinel_f4 && n; n = n->next_6c) {
        if (n->Type_48F970() == u->type_8->id_10 && n->X_40A0E0() == u->x_38 && n->Y_40A0F0() == u->y_3c) {
            n->SetInt_40B660(a);
            break;
        }
    }
    ((T5502B0Info*)ai_314->info_1658)->M_565100(u->type_8->id_10, (int)u->x_38, (int)u->y_3c, 1);
#endif
}

// 0x551450 — the node with the lower 0x40B640 value (b on a tie).
MATCH_FUNC(0x551450)
T5502B0Node* T6296A0List::Lower_551450(T5502B0Node* a, T5502B0Node* b)
{
    if (a->M_40B640() > b->M_40B640())
        return b;
    return a;
}
