// tu_49A160.cpp: TU115 of the original link order (0x49A160-0x49AD80), low confidence; name: placeholder.
// Classes: vt:0x621ECC nv:0x49A240
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_49A240.cpp, Source/ui/C_vt621ECC.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt621ECC.cpp
// C_vt621ECC — growable pointer array (vtable 0x621ECC): items +0x04, count
// +0x08, capacity +0x0C, grow step +0x10, locked flag +0x14. Each item keeps
// a back-pointer to its slot at +0x58 (refreshed on swap-remove). The
// per-item virtual call 0x49A670 is matched below (C_vt621ECC view).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"

extern void __cdecl sub_4BE980(PTRINT fd, void* buf, int n);   // read
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
extern float g_save_version_6611fc;                                      // save-file version

// authoritative class/struct views now in C_vt621ECC.hpp
#include "C_vt621ECC.hpp"

// 0x49A3A0 — slot 0: load one item of master-object type `kind` from fd
// (byte-identical to 0x499E70: the type's load ctor with (fd, arg, 1)).
#ifndef MATCHED_NATIVE
#include "sim/C_vt627094.hpp"   // RGE_Static_Object
#include "sim/C_vt627094_526920.hpp"        // type 10
#include "app/T_41A160.hpp"                 // type 20
#include "gfx/C_vt6205D0_Ctor_45D110.hpp"   // type 25
#include "ui/C_vt621A28_Ctor_48C0B0.hpp"    // type 30
#include "ui/C_vt621518_487970.hpp"         // type 60
#include "app/T_407D50.hpp"                 // type 40
#include "game/C_vt61E328_4347F0.hpp"       // type 50
#endif

// sub_49A670 (VA 0x49A670) - member: over the array at +4 (count +8), calls
// virtual slot 0x2c on every element.
class T49A670 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual bool Vt_9();
    virtual void Vt_10();
    virtual void Vat_2c();
};

// 0x49A6A0 — sweep the +4 array: elements whose slot +0x24 says done are
// released through slot +0x08 (which removes them, so the index steps back);
// every 91 elements redraw the mouse pointer (0x48B5B0).
#include "ui/C_mouseptr.hpp"
#include "globals.hpp"

// ---- from Source/ui/C_cluster_49A240.cpp
#include "C_cluster_49A240.hpp"
#include "vtable.h"

#ifndef MATCHED_NATIVE

class S49A240Obj {
public:
    virtual void Delete_00(int flags);   // +0x00
};

#endif

// 0x49A160 — constructor: cap slots, grow step.
MATCH_FUNC(0x49A160)
C_vt621ECC* C_vt621ECC::Ctor_49A160(int cap, int grow)
{
    SET_VTABLE(this, 621ECC);
    cap_C = cap;
    grow_10 = grow;
    items_4 = (TArrItem**)new_5F8F60(cap * 4);
    count_8 = 0;
    locked_14 = 0;
    return this;
}

// 0x49A1A0 — load: capacity and grow step (save version >= 10.98), then the
// items, each led by a nonzero kind byte, through slot 0.
MATCH_FUNC(0x49A1A0)
void C_vt621ECC::Load_49A1A0(int fd, PTRINT arg)
{
    if (g_save_version_6611fc >= 10.98f) {
        sub_4BE980(fd, &cap_C, 4);
        sub_4BE980(fd, &grow_10, 4);
        if (items_4)
            free_5F90B0(items_4);
        items_4 = (TArrItem**)new_5F8F60(cap_C * 4);
        locked_14 = 0;
    }
    count_8 = 0;
    while (1) {
        unsigned char kind;
        sub_4BE980(fd, &kind, 1);
        if (kind == 0)
            break;
        ((TArrLoader*)this)->LoadItem_0(kind, fd, arg);
    }
}

#ifndef MATCHED_NATIVE
// 0x49A240 — destructor shape: write the literal 0x621ECC vtable, clear the
// owned objects, then free the array itself.
MATCH_FUNC(0x49A240)
void C_cluster_49A240::D_49A240()
{
    *(int*)this = 0x621ECC;
    Clear_49AC40();
    free_5F90B0(items_04);
}
#endif

// 0x49A260 — append (growing when full); returns the item's slot.
MATCH_FUNC(0x49A260)
TArrItem** C_vt621ECC::Add_49A260(TArrItem* p)
{
    if (count_8 == cap_C)
        Grow_49A290();
    TArrItem** s = &items_4[count_8];
    *s = p;
    count_8++;
    return s;
}

// 0x49A290 — grow by the step, moving the slot back-pointers along.
MATCH_FUNC(0x49A290)
void C_vt621ECC::Grow_49A290()
{
    int cap = grow_10 + cap_C;
    TArrItem** n = (TArrItem**)new_5F8F60(cap * 4);
    for (int i = 0; i < count_8; i++) {
        TArrItem* p = items_4[i];
        n[i] = p;
        if (p->slot_58 == &items_4[i])
            p->slot_58 = &n[i];
    }
    free_5F90B0(items_4);
    items_4 = n;
    cap_C = cap;
}

// 0x49A310 — swap-remove an item, by its slot when given, else by search;
// does nothing while locked.
MATCH_FUNC(0x49A310)
void C_vt621ECC::Remove_49A310(TArrItem* p, TArrItem** slot)
{
    if (locked_14)
        return;
    if (slot) {
        int i = slot - items_4;
        if (i < --count_8) {
            items_4[i] = items_4[count_8];
            items_4[i]->slot_58 = &items_4[i];
        }
        return;
    }
    for (int i = 0; i < count_8; i++) {
        if (items_4[i] == p) {
            if (i < --count_8) {
                items_4[i] = items_4[count_8];
                items_4[i]->slot_58 = &items_4[i];
            }
            return;
        }
    }
}

MATCH_FUNC(0x49A3A0)
void C_vt621ECC::LoadItem_49A3A0(unsigned char kind, int fd, int a3)
{
#ifndef MATCHED_NATIVE
    switch (kind) {
    case 10:
        new C_vt627094_526920(fd, a3, 1);
        break;
    case 20:
        new T_41A160(fd, a3, 1);
        break;
    case 25:
        new C_vt6205D0_Ctor_45D110(fd, a3, 1);
        break;
    case 30:
        new C_vt621A28_Ctor_48C0B0(fd, a3, 1);
        break;
    case 60:
        new C_vt621518_487970(fd, a3, 1);
        break;
    case 40:
        new T_407D50(fd, a3, 1);
        break;
    case 50:
        new C_vt61E328_4347F0(fd, a3, 1);
    }
#else
    (void)kind; (void)fd; (void)a3;
#endif
}

// 0x49A610 — save: capacity, grow step, every item (slot 0x30), a 0 end byte.
MATCH_FUNC(0x49A610)
void C_vt621ECC::Save_49A610(int fd)
{
    unsigned char end = 0;
    sub_4BEBD0(fd, &cap_C, 4);
    sub_4BEBD0(fd, &grow_10, 4);
    for (int i = 0; i < count_8; i++)
        ((TArrSaver*)items_4[i])->Save_30(fd);
    sub_4BEBD0(fd, &end, 1);
}

MATCH_FUNC(0x49A670)
void C_vt621ECC::M_49A670()
{
    for (int i = 0; i < count_8; i++)
        (*(T49A670 ***)&items_4)[i]->Vat_2c();
}

MATCH_FUNC(0x49A6A0)
void C_vt621ECC::SweepDead_49A6A0()
{
    int n = 0;
    for (int i = 0; i < count_8; i++) {
        T49A670* o = (*(T49A670 ***)&items_4)[i];
        if (o->Vt_9()) {
            o->Vt_2();
            i--;
        }
        if (++n > 90) {
            n = 0;
            if (g_mouse_pointer_66db7c)
                g_mouse_pointer_66db7c->Poll_48B5B0();
        }
    }
}

// 0x49A6F0 — like 0x49A920 for either of two types, skipping items the ref
// unit has no path to (path result other than 0/1).
MATCH_FUNC(0x49A6F0)
TArrItem* C_vt621ECC::NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner, unsigned char owner, TArrUnitRef* ref)
{
    int zone;
    if (ref && x > -1.0f && y > -1.0f)
        zone = (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u->info_8->id_10 != type1 && u->info_8->id_10 != type2)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f && y == -1.0f)
            return u;
        if (zone > -1 && (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
            continue;
        if (ref) {
            TArrPathMap* map = ((TArrPathRes*)ref->player_c->world_8c->obj_74)->Map_487370(ref->info_8);
            if (map) {
                TArrPath path(-1);
                int r = map->FindPath_483F00(&path, ref->x_38, ref->y_3c, u->x_38, u->y_3c,
                                              u->info_8->radius_x_34 + ref->info_8->radius_x_34, 0, 0, 0, 0);
                if (r != 0 && r != 1)
                    continue;
            }
        }
        float dx = x - u->x_38;
        float dy = y - u->y_3c;
        float d = dy * dy + dx * dx;
        if (bestD == -1.0f || bestD > d) {
            bestD = d;
            best = u;
        }
    }
    return best;
}

// 0x49A920 — the item of `type` (and owner, when byOwner) nearest to (x,y),
// only those in ref's zone at (x,y) when ref is given; x or y == -1 takes
// the first match.
MATCH_FUNC(0x49A920)
TArrItem* C_vt621ECC::Nearest_49A920(int type, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref)
{
    int zone;
    if (x > -1.0f && y > -1.0f && ref)
        zone = (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u->info_8->id_10 != type)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f || y == -1.0f)
            return u;
        if (zone > -1 && (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
            continue;
        float dx = x - u->x_38;
        float dy = y - u->y_3c;
        float d = dy * dy + dx * dx;
        if (bestD == -1.0f || bestD > d) {
            bestD = d;
            best = u;
        }
    }
    return best;
}

// 0x49AA90 — the item with this id, or 0.
MATCH_FUNC(0x49AA90)
TArrItem* C_vt621ECC::Find_49AA90(int id)
{
    for (int i = 0; i < count_8; i++)
        if (items_4[i]->id_4 == id)
            return items_4[i];
    return 0;
}

// 0x49AAD0 — as 0x49A920 but matching the object class (+0x16) and
// skipping empty slots.
MATCH_FUNC(0x49AAD0)
TArrItem* C_vt621ECC::NearestOfClass_49AAD0(int cls, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref)
{
    int zone;
    if (x > -1.0f && y > -1.0f && ref)
        zone = (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u == 0)
            continue;
        if (u->info_8->cls_16 != cls)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f || y == -1.0f)
            return u;
        if (zone > -1 && (unsigned char)((RGE_Static_Object*)ref)->Sound_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
            continue;
        float dx = x - u->x_38;
        float dy = y - u->y_3c;
        float d = dy * dy + dx * dx;
        if (bestD == -1.0f || bestD > d) {
            bestD = d;
            best = u;
        }
    }
    return best;
}

#ifndef MATCHED_NATIVE
// 0x49AC40 — mark clearing, delete every non-null owned object through its
// slot-0 deleting destructor with flag 1, then drop the flag and the count.
MATCH_FUNC(0x49AC40)
void C_cluster_49A240::Clear_49AC40()
{
    flag_14 = 1;
    for (int i = 0; i < count_08; i++) {
        S49A240Obj* o = (S49A240Obj*)items_04[i];
        if (o != 0)
            o->Delete_00(1);
    }
    flag_14 = 0;
    count_08 = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x49AC80 — collect the owned units matching master id (+0x10) or type
// (+0x16) / class (+0x94), owner state +0x48 and the tile rect (all -1 =
// any) into out (may be null); returns the count.
MATCH_FUNC(0x49AC80)
int C_cluster_49A240::Collect_49AC80(int id, int type, int player, int x0, int y0, int x1, int y1, int cls, RGE_Action_Object** out)
{
    int n = 0;
    for (int i = 0; i < count_08; i++) {
        RGE_Action_Object* u = (RGE_Action_Object*)items_04[i];
        if (player >= 0 && u->state_48 != player)
            continue;
        if (id >= 0 && u->master_08->id_10 != id)
            continue;
        if (id < 0 && type >= 0 && u->master_08->cls_16 != type)
            continue;
        if (id < 0 && type < 0 && cls >= 0 && u->master_08->combat_level_94 != cls)
            continue;
        if (x0 >= 0) {
            int x = (int)u->world_x_38;
            if (x < x0)
                continue;
            int y = (int)u->world_y_alias_3c;
            if (y < y0 || x > x1 || y > y1)
                continue;
        }
        if (out)
            out[n] = u;
        n++;
    }
    return n;
}
#endif
