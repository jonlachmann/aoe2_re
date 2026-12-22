// tu_4108D0.cpp: TU027 of the original link order (0x4108D0-0x4113A0), medium confidence; name: placeholder.
// Classes: vt:0x61D5A8
// Assembled by Scripts/tu_move.py from Source/app/C_vt61D5A8.cpp, Source/app/C_vt61D604.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D5A8.cpp
#include "C_vt61D5A8.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td410b20 {
public:
    void Other_410b20();
};

// 0x410970 / 0x410B20 — load constructor and destructor. Under VC6 they are
// written on local views with a real base (the AI module base 0x61D608:
// ctor 0x411450, dtor 0x4114F0) and a real id-list member (inline ctor/dtor)
// so the EH states (0 = base, 1 = list) and the compiler vptr stores come out.
// The inlined Add() gives the id its own register (ebp) like the original.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class B410970 {
public:
    B410970(char* name, int id, int player, int a4);   // 0x411450
    ~B410970();                                        // 0x4114F0
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L410970 {
    int* data;    // +0
    int count;    // +4
    int limit;    // +8
    int cap;      // +C
    L410970() { data = 0; count = 0; limit = 0; cap = 0; }
    void Add(int id)
    {
        int found = 0;
        for (int j = 0; j < count && j < cap; j++) {
            if (data[j] == id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if (count > cap - 1) {
                int m = count + 1;
                int nc;
                if (m < cap)
                    nc = m;
                else
                    nc = (cap + 32 > m) ? cap + 32 : m;
                int* p = (int*)sub_5F8F60(nc * 4);
                if (p) {
                    for (int k = 0; k < cap && k < nc; k++)
                        p[k] = data[k];
                    sub_5F90B0(data);
                    data = p;
                    cap = nc;
                }
            }
            data[count] = id;
            count++;
        }
    }
    ~L410970()
    {
        if (data) {
            sub_5F90B0(data);
            data = 0;
        }
        count = 0;
        limit = 0;
        cap = 0;
    }
};
class C_vt61D5A8_410970 : public B410970 {
public:
    virtual void v00();
    C_vt61D5A8_World* world_f0;   // +0xF0
    L410970 ids;                  // +0xF4
    C_vt61D5A8_410970(int player, C_vt61D5A8_World* w, int fd);
};
class C_vt61D5A8_410B20 : public B410970 {
public:
    virtual void v00();
    C_vt61D5A8_World* world_f0;   // +0xF0
    L410970 ids;                  // +0xF4
    ~C_vt61D5A8_410B20();
};

class C_vt61D5A8_4108D0 : public B410970 {
public:
    virtual void v00();
    C_vt61D5A8_World* world_f0;   // +0xF0
    L410970 ids;                  // +0xF4
    C_vt61D5A8_4108D0(int a4, int player, C_vt61D5A8_World* w);
};

// 0x4108D0 — constructor: AI module base (name 0x64D3C4, id 0x3E8), world,
// empty id list.
// The original keeps an EH frame (fs:[0], handler 0x6091A8) with no state
// stores: a dead call inside an inline member-init helper reproduces it (the
// front end opens the EH state, the optimizer drops the call and the stores).
// Without it VC6 SP5 drops the frame (no call after the base ctor).
static inline C_vt61D5A8_World* Id_4108D0(C_vt61D5A8_World* w) { if (0) sub_5F90B0(0); return w; }

#endif

// 0x410BA0 — save: id count, then every id (read through the growing At()).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write

// ---- from Source/app/C_vt61D604.cpp
#include "C_vt61D604.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include <string.h>

extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);   // strncpy
typedef int (__cdecl* Fn5FD11E)(char* buf, char* fmt, void* args); // vsprintf
typedef int (__cdecl* Fn5FD58E_3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5FD58E_5)(void* f, const char* fmt, int a, char* b, char* c);
extern "C" int __cdecl sub_5FD11E(char* buf, char* fmt, void* args);
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
extern "C" int __cdecl sub_5FD481(void* f);

// 0x4114F0 — AI module base teardown: reinstall the 0x61D608 vtable, close
// the shared log file (0x662BE8) when this module opened it (+0x9C), clear
// +0xA0 and reset the named subobject's vtable (0x411420).
extern "C" int __cdecl sub_5FCD00(void* f);   // fclose

extern "C" void* __cdecl sub_5FCE01(char* path, char* mode);   // fopen
extern "C" void __cdecl sub_5FD3A5(int* t);                    // time
extern "C" void* __cdecl sub_5FD245(int* t);                   // localtime
extern "C" char* __cdecl sub_5FD16F(void* tm);                 // asctime
typedef void (__cdecl* FnLog411630_3)(AIModule* m, char* fmt, char* a);
typedef void (__cdecl* FnLog411630_2)(AIModule* m, char* fmt);


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4108D0)
C_vt61D5A8_4108D0::C_vt61D5A8_4108D0(int a4, int player, C_vt61D5A8_World* w)
    : B410970((char*)0x64d3c4, 0x3e8, player, a4), world_f0(Id_4108D0(w))
{
}
#endif

MATCH_FUNC(0x410950)
C_vt61D5A8* C_vt61D5A8::D_410950(int flags)
{
    ((Td410b20*)this)->Other_410b20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x410970)
C_vt61D5A8_410970::C_vt61D5A8_410970(int player, C_vt61D5A8_World* w, int fd)
    : B410970((char*)0x64d3c4, 0x3e8, player, 0), world_f0(w)
{
    int n;
    sub_4BE980(fd, &n, 4);
    for (int i = 0; i < n; i++) {
        int id;
        sub_4BE980(fd, &id, 4);
        ids.Add(id);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x410B20)
C_vt61D5A8_410B20::~C_vt61D5A8_410B20()
{
    world_f0 = 0;
}
#endif

MATCH_FUNC(0x410BA0)
int C_vt61D5A8::Save_410BA0(int fd)
{
    int v = ids.count;
    sub_4BEBD0(fd, &v, 4);
    for (int i = 0; i < ids.count; i++) {
        v = ids.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    return 1;
}

// 0x410CC0 — add the object's id (+0x04) to the list unless it is already
// there. Found flag + At() spelled out: the original re-reads count for the
// store after the grow (an inlined At(count) keeps it in a register).
MATCH_FUNC(0x410CC0)
int C_vt61D5A8::M_410CC0(int obj)
{
    if (!obj)
        return 0;
    int id = ((RGE_Action_Object*)obj)->id_04;
    int found = 0;
    for (int i = 0; i < ids.count && i < ids.cap; i++) {
        if (ids.data[i] == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        if (ids.count > ids.cap - 1) {
            int n = ids.count + 1;
            int nc;
            if (n < ids.cap)
                nc = n;
            else
                nc = (ids.cap + 32 > n) ? ids.cap + 32 : n;
            int* p = (int*)sub_5F8F60(nc * 4);
            if (p) {
                for (int j = 0; j < ids.cap && j < nc; j++)
                    p[j] = ids.data[j];
                sub_5F90B0(ids.data);
                ids.data = p;
                ids.cap = nc;
            }
        }
        ids.data[ids.count] = id;
        ids.count++;
    }
    return 1;
}

// 0x410DA0 — remove an id from the list (searched over the capacity; the
// tail is shifted down, count clamps at 0).
MATCH_FUNC(0x410DA0)
int C_vt61D5A8::M_410DA0(int id)
{
    int i;
    for (i = 0; i < ids.cap; i++) {
        if (ids.data[i] == id)
            break;
    }
    if (i >= ids.cap)
        return 0;
    for (; i < ids.cap - 1; i++)
        ids.data[i] = ids.data[i + 1];
    ids.count--;
    if (ids.count < 0)
        ids.count = 0;
    return 1;
}

// Counts the listed objects owned by `player`.
MATCH_FUNC(0x410E10)
int C_vt61D5A8::Count_410E10(int player)
{
    int n = 0;
    for (int i = 0; i < ids.count; i++) {
        RGE_Action_Object* o = world_f0->objects_8c->GetObject_5EA420(ids.At(i));
        if (o && o->AI_52BDA0() && ((C_vt61D5A8_Player*)o->AI_52BDA0())->Id_5BF820() == player)
            n++;
    }
    return n;
}

// 0x410F20 — resolve an object id through the world at +0xF0.
MATCH_FUNC(0x410F20)
RGE_Action_Object* C_vt61D5A8::Get_410F20(int id)
{
    return world_f0->objects_8c->GetObject_5EA420(id);
}

// First listed object matching every filter that isn't -1 (arg 8 unused).
MATCH_FUNC(0x410F40)
RGE_Action_Object* C_vt61D5A8::Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                        int g2, int unused, int b48, int f44)
{
    for (int i = 0; i < ids.count; i++) {
        RGE_Action_Object* o = world_f0->objects_8c->GetObject_5EA420(ids.At(i));
        if (!o || !o->AI_52BDA0()) continue;
        if (id != -1 && o->id_04 != id) continue;
        if (t10 != -1 && o->master_08->id_10 != t10) continue;
        if (t16 != -1 && o->master_08->cls_16 != t16) continue;
        if (player != -1 && ((C_vt61D5A8_Player*)o->AI_52BDA0())->Id_5BF820() != player) continue;
        // The block-scoped copy of v loads it before the inlined At(); a
        // direct `V50(ids.At(i), v)` swaps the SIB base/index of the load.
        if (v != -1) { int vv = v; if (!V50(ids.At(i), vv)) continue; }
        if (g1 != -1 && ((C_vt61D5A8_Player*)o->AI_52BDA0())->Target_412C00() != g1) continue;
        if (g2 != -1 && ((C_vt61D5A8_Player*)o->AI_52BDA0())->TargetType_412C10() != g2) continue;
        if (b48 != -1 && o->object_state_48 != b48) continue;
        if (f44 != -1 && (float)f44 < o->attribute_amount_held_44) continue;
        return o;
    }
    return 0;
}

// 0x4111C0 — log the AI-module diagnostic string and return -1.
MATCH_FUNC(0x4111C0)
int AIModule::M_4111C0(int a1)
{
    Log_411630(this, (char*)0x64d3d8, a1);
    return -1;
}

// Most damaged (percent of max hp lost) listed object of type `t16`.
MATCH_FUNC(0x4111E0)
RGE_Action_Object* C_vt61D5A8::Best_4111E0(int t16, int t10, int all)
{
    RGE_Action_Object* best = 0;
    int bestScore = 0;
    for (int i = 0; i < ids.count; i++) {
        RGE_Action_Object* o = world_f0->objects_8c->GetObject_5EA420(ids.At(i));
        if (!o || !o->AI_52BDA0() || !o->object_state_48) continue;
        if (o->type_4e == 0x50 && ((TRIBE_Building_Object*)o)->field_1c4) o = ((TRIBE_Building_Object*)o)->field_1c4;
        if (!all && o->Get_52BC80()) continue;
        if (o->master_08->cls_16 != t16) continue;
        if (!((float)o->master_08->hit_points_2a > o->hp_30)) continue;
        if (o->M_407B40() != 1) continue;
        if (t10 != -1 && t10 != o->master_08->id_10) continue;
        if (o->field_68) continue;
        int hp = o->master_08->hit_points_2a;
        int score = (int)(hp - o->hp_30) * 100 / hp;
        if (score > bestScore) { best = o; bestScore = score; }
    }
    return best;
}
