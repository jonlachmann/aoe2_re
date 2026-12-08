// C_vt621ECC — growable pointer array (vtable 0x621ECC): items +0x04, count
// +0x08, capacity +0x0C, grow step +0x10, locked flag +0x14. Each item keeps
// a back-pointer to its slot at +0x58 (refreshed on swap-remove). The
// per-item virtual call 0x49A670 is matched in free_ui.cpp (S49A670).
#include "Function.hpp"

extern void* __cdecl sub_5F8F60(int n);                     // operator new / malloc
extern void __cdecl sub_5F90B0(void* p);                    // free
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
extern float g_6611fc;                                      // save-file version

struct TArrInfo {
    char pad_00[0x10];
    short type_10;                        // +0x10 object type id
    char pad_12[4];
    short class_16;                       // +0x16 object class
    char pad_18[0x34 - 0x18];
    float radius_34;                      // +0x34
};
struct TArrItem {
    char pad_00[4];
    int id_4;                             // +0x04

    TArrInfo* info_8;                     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                           // +0x38
    float y_3c;                           // +0x3C
    char pad_40[8];
    unsigned char owner_48;               // +0x48
    char pad_49[0x58 - 0x49];
    TArrItem** slot_58;                   // +0x58 back-pointer into the array
};
// The reference unit of 0x49A920 (0x52BDB0: the terrain/zone byte at x,y).
class TArrZoneRef {
public:
    unsigned char Zone_52BDB0(int x, int y);
};

// Item saver: virtual slot 0x30 writes the item.
class TArrSaver {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Save_30(int fd);
};
// The array's own slot 0 (0x49A3A0): load one item of the given kind.
class TArrLoader {
public:
    virtual void LoadItem_0(unsigned char kind, int fd, int arg);
};
// The pathing map (0x483F00 path search) and its point-list output.
class TArrPath {
public:
    TArrPath(int id);                     // 0x4A6E60
    ~TArrPath();                          // 0x4A6ED0
    char pad_00[0x34];
};
class TArrPathMap {
public:
    unsigned char FindPath_483F00(TArrPath* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
class TArrPathRes {
public:
    TArrPathMap* Map_487370(TArrInfo* info);
};
struct TArrWorld {
    char pad_00[0x74];
    TArrPathRes* res_74;                  // +0x74
};
struct TArrPlayer {
    char pad_00[0x8c];
    TArrWorld* world_8c;                  // +0x8C
};
// The reference unit of 0x49A6F0.
class TArrUnitRef {
public:
    char pad_00[8];
    TArrInfo* info_8;                     // +0x08
    TArrPlayer* player_c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                           // +0x38
    float y_3c;                           // +0x3C
    unsigned char Zone_52BDB0(int x, int y);
};

class C_vt621ECC {
public:
    void* vtbl_0;                         // +0x00
    TArrItem** items_4;                   // +0x04
    int count_8;                          // +0x08
    int cap_C;                            // +0x0C
    int grow_10;                          // +0x10
    unsigned char locked_14;              // +0x14

    C_vt621ECC* Ctor_49A160(int cap, int grow);
    TArrItem** Add_49A260(TArrItem* p);
    void Load_49A1A0(int fd, int arg);
    void Grow_49A290();
    void Remove_49A310(TArrItem* p, TArrItem** slot);
    void Save_49A610(int fd);
    TArrItem* NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner, unsigned char owner, TArrUnitRef* ref);
    TArrItem* Nearest_49A920(int type, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref);
    TArrItem* Find_49AA90(int id);
    TArrItem* NearestOfClass_49AAD0(int cls, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref);
};

// 0x49A160 — constructor: cap slots, grow step.
MATCH_FUNC(0x49A160)
C_vt621ECC* C_vt621ECC::Ctor_49A160(int cap, int grow)
{
    vtbl_0 = (void*)0x621ecc;
    cap_C = cap;
    grow_10 = grow;
    items_4 = (TArrItem**)sub_5F8F60(cap * 4);
    count_8 = 0;
    locked_14 = 0;
    return this;
}

// 0x49A1A0 — load: capacity and grow step (save version >= 10.98), then the
// items, each led by a nonzero kind byte, through slot 0.
MATCH_FUNC(0x49A1A0)
void C_vt621ECC::Load_49A1A0(int fd, int arg)
{
    if (g_6611fc >= 10.98f) {
        sub_4BE980(fd, &cap_C, 4);
        sub_4BE980(fd, &grow_10, 4);
        if (items_4)
            sub_5F90B0(items_4);
        items_4 = (TArrItem**)sub_5F8F60(cap_C * 4);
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
    TArrItem** n = (TArrItem**)sub_5F8F60(cap * 4);
    for (int i = 0; i < count_8; i++) {
        TArrItem* p = items_4[i];
        n[i] = p;
        if (p->slot_58 == &items_4[i])
            p->slot_58 = &n[i];
    }
    sub_5F90B0(items_4);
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

// 0x49A6F0 — like 0x49A920 for either of two types, skipping items the ref
// unit has no path to (path result other than 0/1).
MATCH_FUNC(0x49A6F0)
TArrItem* C_vt621ECC::NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner, unsigned char owner, TArrUnitRef* ref)
{
    int zone;
    if (ref && x > -1.0f && y > -1.0f)
        zone = ref->Zone_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u->info_8->type_10 != type1 && u->info_8->type_10 != type2)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f && y == -1.0f)
            return u;
        if (zone > -1 && ref->Zone_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
            continue;
        if (ref) {
            TArrPathMap* map = ref->player_c->world_8c->res_74->Map_487370(ref->info_8);
            if (map) {
                TArrPath path(-1);
                int r = map->FindPath_483F00(&path, ref->x_38, ref->y_3c, u->x_38, u->y_3c,
                                              u->info_8->radius_34 + ref->info_8->radius_34, 0, 0, 0, 0);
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
        zone = ref->Zone_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u->info_8->type_10 != type)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f || y == -1.0f)
            return u;
        if (zone > -1 && ref->Zone_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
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
        zone = ref->Zone_52BDB0((int)x, (int)y);
    else
        zone = -1;
    TArrItem* best = 0;
    float bestD = -1.0f;
    for (int i = 0; i < count_8; i++) {
        TArrItem* u = items_4[i];
        if (u == 0)
            continue;
        if (u->info_8->class_16 != cls)
            continue;
        if (byOwner && u->owner_48 != owner)
            continue;
        if (x == -1.0f || y == -1.0f)
            return u;
        if (zone > -1 && ref->Zone_52BDB0((int)u->x_38, (int)u->y_3c) != zone)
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
