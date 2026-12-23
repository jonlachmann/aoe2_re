#include "ptrint.h"
#include "C_vt62AA3C.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "S62AExpert.hpp"
#include "sim/S589AF0.hpp"
#include "vtable.h"

// 0x58A160 — load the record table from fd: free the old one (0x58A2F0),
// read the short count, then per entry a short kind, build the record
// through slot 0 (0x58A350) and let it load itself (0x589B70).
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);

#endif

// 0x58A350 — mode 1 allocates a 0x4C object and calls 589AF0(arg); other modes
// return 0. The ctor 589AF0 reads a word arg and inits the object fields.
class S58A350 {
public:
    S58A350(short arg);
    char pad_00[sizeof(RGE_Task)];
};


// 0x58A130 — ctor: vptr 0x62AA3C, clear +4 / +8 (S58A130 in C_vt62AA3C.hpp).
MATCH_FUNC(0x58A130)
S58A130* S58A130::Init_58A130()
{
    SET_VTABLE(this, 62AA3C);
    field_8 = 0;
    field_4 = 0;
    return this;
}

// 0x58A150 — install the vtable at 0x62AA3C and forward to 0x58A2F0.
MATCH_FUNC(0x58A150)
void RGE_Task_List::Dtor_58A150()
{
    *(void**)this = (void*)0x62AA3C;
    Free_58A2F0();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x58A160)
void RGE_Task_List::Load_58A160(int fd, void** a, void** b)
{
    if (recs_04)
        Free_58A2F0();
    sub_4BE980(fd, &count_08, 2);
    if (count_08 > 0) {
        recs_04 = (RGE_Task**)calloc_5F8FF0(count_08, sizeof(void*));
        for (short i = 0; i < count_08; i++) {
            int kind;
            sub_4BE980(fd, &kind, 2);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->Load_589B70(fd, a, b);
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x58A200 — text form of 0x58A160: "%hd" count, then per entry a "%hd"
// kind, slot 0 builds the record and 0x589D90 reads it.
MATCH_FUNC(0x58A200)
void RGE_Task_List::LoadText_58A200(void* f, void** a, void** b)
{
    if (recs_04)
        Free_58A2F0();
    fscanf_5FE1FC(f, "%hd", &count_08);
    if (count_08 > 0) {
        recs_04 = (RGE_Task**)calloc_5F8FF0(count_08, sizeof(void*));
        for (short i = 0; i < count_08; i++) {
            int kind;
            fscanf_5FE1FC(f, "%hd", &kind);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->LoadText_589D90(f, a, b);
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x58A2B0 — write the short count, then each record (0x589F20).
MATCH_FUNC(0x58A2B0)
void RGE_Task_List::Save_58A2B0(int fd)
{
    sub_4BEBD0(fd, &count_08, 2);
    for (short i = 0; i < count_08; i++)
        recs_04[i]->Save_589F20(fd);
}
#endif

// 0x58A2F0 — delete every record, free the table, clear the count.
MATCH_FUNC(0x58A2F0)
void RGE_Task_List::Free_58A2F0()
{
    if (recs_04) {
        for (short i = 0; i < count_08; i++) {
            if (recs_04[i]) {
                delete recs_04[i];
                recs_04[i] = 0;
            }
        }
        free_5F90B0(recs_04);
        recs_04 = 0;
    }
    count_08 = 0;
}

MATCH_FUNC(0x58A350)
void* RGE_Task_List::MakeTask_58A350(short mode, int arg)
{
    if (mode != 1)
        return 0;
    return new S58A350(arg);
}

#ifndef MATCHED_NATIVE
// 0x58A3C0 — the record for an action on obj (unwrapping a class-0x50
// object to its +0x1C4 target): weak-unit records (+0x0C) first, then by obj
// type (+0x0A), then by obj class (+0x08), each passing slot +0x0C; else the
// first record for the terrain at (x, y). id -1 matches any record id.
MATCH_FUNC(0x58A3C0)
RGE_Task* RGE_Task_List::Find_58A3C0(RGE_Action_Object* who, PTRINT a2, RGE_Action_Object* obj, float x, float y, int a6, short id, int mode)
{
    if (!count_08 || mode == 2)
        return 0;
    if (obj) {
        if (obj->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)obj)->host_1c4)
            obj = ((TRIBE_Building_Object*)obj)->host_1c4;
        if (obj) {
            if (obj->object_state_48 < 3 && obj->master_08->combat_level_94 > 0) {
                for (int i = 0; i < count_08; i++) {
                    RGE_Task* r = recs_04[i];
                    if (r->weak_0c > 0 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                        return r;
                }
            }
            for (int i = 0; i < count_08; i++) {
                RGE_Task* r = recs_04[i];
                if (r->type_0a == obj->master_08->id_10 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                    return r;
            }
            for (int j = 0; j < count_08; j++) {
                RGE_Task* r = recs_04[j];
                if (r->class_08 == obj->master_08->cls_16 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                    return r;
            }
        }
    }
    if (x != -1.0f && y != -1.0f) {
        short tx = (short)x;
        short ty = (short)y;
        RGE_Map* map = who->owner_0c->world_8c->map_34;
        if (tx >= 0 && tx < map->width && ty >= 0 && ty < map->height) {
            short t = map->TerrainAt_481740(tx, ty);
            for (int i = 0; i < count_08; i++) {
                RGE_Task* r = recs_04[i];
                if (r->terrain_0e == t && (id == -1 || id == r->id_06))
                    return r;
            }
        }
    }
    return 0;
}
#endif

MATCH_FUNC(0x58A5C0)
bool __stdcall RGE_Task_List::M_58A5C0(char* p)
{
    return *(short*)(p + 6) == 7;
}

#ifndef MATCHED_NATIVE
// 0x58A5E0 — slot +0x0C: whether record r applies to obj for who. Kind 1
// own units, 2 enemies (0x4AD440), 3 gaia, 4 own/allied/gaia, 5 enemies or
// flagged gaia types, 6 anyone else; ids 3/0x6A never; +0x11 needs a live
// +0x4C target. Never the unit itself.
MATCH_FUNC(0x58A5E0)
int RGE_Task_List::Accepts_58A5E0(RGE_Task* r, RGE_Action_Object* who, RGE_Action_Object* obj)
{
    if (r->live_11 == 1 && (obj->attribute_type_held_4c == -1 || obj->attribute_amount_held_44 <= 0.0f))
        return 0;
    short id = r->id_06;
    if (id == 3)
        return 0;
    if (id == 0x6a)
        return 0;
    switch (r->kind_10) {
    case 1:
        if (((TRIBE_Player*)obj->owner_0c) != ((TRIBE_Player*)who->owner_0c))
            return 0;
        break;
    case 2:
        if (((TRIBE_Player*)obj->owner_0c) == ((TRIBE_Player*)who->owner_0c) || !obj->owner_0c->player_id
            || !who->owner_0c->Stance_4AD440(obj->owner_0c->player_id))
            return 0;
        break;
    case 3:
        if (obj->owner_0c->player_id)
            return 0;
        break;
    case 4:
        if (((TRIBE_Player*)obj->owner_0c) == ((TRIBE_Player*)who->owner_0c))
            return 1;
        if (obj->owner_0c->player_id && who->owner_0c->IsSelf_4AAEE0(obj->owner_0c->player_id)
            && obj->owner_0c->IsSelf_4AAEE0(who->owner_0c->player_id))
            return 1;
        return obj->owner_0c->player_id == 0;
    case 5:
        if (((TRIBE_Player*)obj->owner_0c) != ((TRIBE_Player*)who->owner_0c)
            && (!obj->owner_0c->player_id || who->owner_0c->Stance_4AD440(obj->owner_0c->player_id))
            && (obj->owner_0c->player_id || who->master_08->combat_level_94))
            break;
        return 0;
    case 6:
        if (((TRIBE_Player*)obj->owner_0c) == ((TRIBE_Player*)who->owner_0c))
            return 0;
        break;
    }
    return who != obj;
}
#endif

#ifdef MATCHED_NATIVE
// 0x4378C0 is one shared empty body in the original.
RGE_Task::~RGE_Task() {}
#endif
