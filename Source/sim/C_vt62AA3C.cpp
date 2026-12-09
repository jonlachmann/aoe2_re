#include "C_vt62AA3C.hpp"
#include "S62AExpert.hpp"

// 0x58A130 — ctor: vptr 0x62AA3C, clear +4 / +8 (S58A130 in C_vt62AA3C.hpp).
MATCH_FUNC(0x58A130)
S58A130* S58A130::Init_58A130()
{
    vtbl_0 = 0x62aa3c;
    field_8 = 0;
    field_4 = 0;
    return this;
}

// 0x58A150 — install the vtable at 0x62AA3C and forward to 0x58A2F0.
extern void sub_58A2F0();
class S58A150 {
public:
    void M_58A150();
};
MATCH_FUNC(0x58A150)
void S58A150::M_58A150()
{
    *(void**)this = (void*)0x62AA3C;
    sub_58A2F0();
}

// 0x58A160 — load the record table from fd: free the old one (0x58A2F0),
// read the short count, then per entry a short kind, build the record
// through slot 0 (0x58A350) and let it load itself (0x589B70).
// VC6-only view of the object (vtable 0x62AA3C, table +0x04, count +0x08).
#ifndef MATCHED_NATIVE
class T58A160Rec {
public:
    ~T58A160Rec();                                    // 0x4378C0 (empty)
    void Load_589B70(int fd, int a, int b);
    void LoadText_589D90(void* f, int a, int b);
    void Save_589F20(int fd);
    char pad_00[6];
    short id_06;              // +0x06
    short class_08;           // +0x08
    short type_0a;            // +0x0A
    unsigned char f0c;        // +0x0C
    char pad_0d;
    short terrain_0e;         // +0x0E
    unsigned char kind_10;    // +0x10 target relation
    unsigned char f11;        // +0x11
};
void __cdecl sub_4BE980(int fd, char* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
extern int __cdecl sub_5F8FF0(int n, int size);
extern void __cdecl sub_5F90B0(void* p);
class T58A160 {
public:
    virtual T58A160Rec* Make_00(int kind, short i);   // 0x58A350
    virtual void v_04(); virtual void v_08();
    virtual int Accepts_58A5E0(T58A160Rec* r, S62AUnit* who, S62AUnit* obj);   // +0x0C
    T58A160Rec* Find_58A3C0(S62AUnit* who, int a2, S62AUnit* obj, float x, float y, int a6, short id, int mode);
    void Free_58A2F0();
    void Load_58A160(int fd, int a, int b);
    void LoadText_58A200(void* f, int a, int b);
    void Save_58A2B0(int fd);
    T58A160Rec** recs_04;     // +0x04
    short count_08;           // +0x08
};
MATCH_FUNC(0x58A160)
void T58A160::Load_58A160(int fd, int a, int b)
{
    if (recs_04)
        Free_58A2F0();
    sub_4BE980(fd, (char*)&count_08, 2);
    if (count_08 > 0) {
        recs_04 = (T58A160Rec**)sub_5F8FF0(count_08, 4);
        for (short i = 0; i < count_08; i++) {
            int kind;
            sub_4BE980(fd, (char*)&kind, 2);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->Load_589B70(fd, a, b);
        }
    }
}

// 0x58A200 — text form of 0x58A160: "%hd" count, then per entry a "%hd"
// kind, slot 0 builds the record and 0x589D90 reads it.
MATCH_FUNC(0x58A200)
void T58A160::LoadText_58A200(void* f, int a, int b)
{
    if (recs_04)
        Free_58A2F0();
    fscanf_5FE1FC(f, "%hd", &count_08);
    if (count_08 > 0) {
        recs_04 = (T58A160Rec**)sub_5F8FF0(count_08, 4);
        for (short i = 0; i < count_08; i++) {
            int kind;
            fscanf_5FE1FC(f, "%hd", &kind);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->LoadText_589D90(f, a, b);
        }
    }
}

// 0x58A2B0 — write the short count, then each record (0x589F20).
MATCH_FUNC(0x58A2B0)
void T58A160::Save_58A2B0(int fd)
{
    sub_4BEBD0(fd, &count_08, 2);
    for (short i = 0; i < count_08; i++)
        recs_04[i]->Save_589F20(fd);
}

// 0x58A2F0 — delete every record, free the table, clear the count.
MATCH_FUNC(0x58A2F0)
void T58A160::Free_58A2F0()
{
    if (recs_04) {
        for (short i = 0; i < count_08; i++) {
            if (recs_04[i]) {
                delete recs_04[i];
                recs_04[i] = 0;
            }
        }
        sub_5F90B0(recs_04);
        recs_04 = 0;
    }
    count_08 = 0;
}
// 0x58A3C0 — the record for an action on obj (unwrapping a class-0x50
// object to its +0x1C4 target): weak-unit records (+0x0C) first, then by obj
// type (+0x0A), then by obj class (+0x08), each passing slot +0x0C; else the
// first record for the terrain at (x, y). id -1 matches any record id.
MATCH_FUNC(0x58A3C0)
T58A160Rec* T58A160::Find_58A3C0(S62AUnit* who, int a2, S62AUnit* obj, float x, float y, int a6, short id, int mode)
{
    if (!count_08 || mode == 2)
        return 0;
    if (obj) {
        if (obj->type_08->f04 == 0x50 && obj->f1c4)
            obj = obj->f1c4;
        if (obj) {
            if (obj->f48 < 3 && obj->type_08->f94 > 0) {
                for (int i = 0; i < count_08; i++) {
                    T58A160Rec* r = recs_04[i];
                    if (r->f0c > 0 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                        return r;
                }
            }
            for (int i = 0; i < count_08; i++) {
                T58A160Rec* r = recs_04[i];
                if (r->type_0a == obj->type_08->id_10 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                    return r;
            }
            for (int j = 0; j < count_08; j++) {
                T58A160Rec* r = recs_04[j];
                if (r->class_08 == obj->type_08->class_16 && Accepts_58A5E0(r, who, obj) && (id == -1 || id == r->id_06))
                    return r;
            }
        }
    }
    if (x != -1.0f && y != -1.0f) {
        short tx = (short)x;
        short ty = (short)y;
        S62ATerrain* map = who->owner_0c->world_8c->map_34;
        if (tx >= 0 && tx < map->w_8 && ty >= 0 && ty < map->h_c) {
            short t = map->Terrain_481740(tx, ty);
            for (int i = 0; i < count_08; i++) {
                T58A160Rec* r = recs_04[i];
                if (r->terrain_0e == t && (id == -1 || id == r->id_06))
                    return r;
            }
        }
    }
    return 0;
}

// 0x58A5E0 — slot +0x0C: whether record r applies to obj for who. Kind 1
// own units, 2 enemies (0x4AD440), 3 gaia, 4 own/allied/gaia, 5 enemies or
// flagged gaia types, 6 anyone else; ids 3/0x6A never; +0x11 needs a live
// +0x4C target. Never the unit itself.
MATCH_FUNC(0x58A5E0)
int T58A160::Accepts_58A5E0(T58A160Rec* r, S62AUnit* who, S62AUnit* obj)
{
    if (r->f11 == 1 && (obj->f4c == -1 || obj->f44 <= 0.0f))
        return 0;
    short id = r->id_06;
    if (id == 3)
        return 0;
    if (id == 0x6a)
        return 0;
    switch (r->kind_10) {
    case 1:
        if (obj->owner_0c != who->owner_0c)
            return 0;
        break;
    case 2:
        if (obj->owner_0c == who->owner_0c || !obj->owner_0c->id_9c
            || !who->owner_0c->M_4AD440(obj->owner_0c->id_9c))
            return 0;
        break;
    case 3:
        if (obj->owner_0c->id_9c)
            return 0;
        break;
    case 4:
        if (obj->owner_0c == who->owner_0c)
            return 1;
        if (obj->owner_0c->id_9c && who->owner_0c->Ally_1C(obj->owner_0c->id_9c)
            && obj->owner_0c->Ally_1C(who->owner_0c->id_9c))
            return 1;
        return obj->owner_0c->id_9c == 0;
    case 5:
        if (obj->owner_0c != who->owner_0c
            && (!obj->owner_0c->id_9c || who->owner_0c->M_4AD440(obj->owner_0c->id_9c))
            && (obj->owner_0c->id_9c || who->type_08->f94))
            break;
        return 0;
    case 6:
        if (obj->owner_0c == who->owner_0c)
            return 0;
        break;
    }
    return who != obj;
}
#endif

// 0x58A350 — mode 1 allocates a 0x4C object and calls 589AF0(arg); other modes
// return 0. The ctor 589AF0 reads a word arg and inits the object fields.
class S58A350 {
public:
    S58A350(short arg);
    char pad_00[0x4c];
};

MATCH_FUNC(0x58A350)
void* C_vt62AA3C::Vt_58A350(short mode, int arg)
{
    if (mode != 1)
        return 0;
    return new S58A350(arg);
}

MATCH_FUNC(0x58A5C0)
bool __stdcall C_vt62AA3C::M_58A5C0(char* p)
{
    return *(short*)(p + 6) == 7;
}
