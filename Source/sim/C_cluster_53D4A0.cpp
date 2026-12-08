// C_cluster_53D4A0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>


// 0x53D4A0 — three-argument wrapper reading the field at +8.
class T53Obj;
class T53Plr;
class S53D4A0 {
public:
    char pad_00[8];
    int field_08;                 // +8
    void M_53D4A0(int a1);
    void M_53D4C0(T53Obj* a1, T53Plr* a2, int a3);   // thiscall callee (0x53D4C0 keeps ecx)
};
MATCH_FUNC(0x53D4A0)
void S53D4A0::M_53D4A0(int a1)
{
    M_53D4C0((T53Obj*)this->field_08, (T53Plr*)a1, 1);
}

#ifndef MATCHED_NATIVE

class T53Unit;
class T53List;
class T53Vis;
class T53World;
class T53Type;

// Object at arg1: a vtable-bearing unit record.
#define V53(n) virtual void s##n##_();
class T53Obj {
public:
    V53(0) V53(1) V53(2) V53(3)
    V53(4) V53(5) V53(6) V53(7)
    V53(8) V53(9) V53(10) V53(11)
    V53(12) V53(13) V53(14) V53(15)
    V53(16) V53(17) V53(18)
#undef V53
    virtual void s19_(T53Plr* p);        // +0x4C
    // 20..41: no-argument slots
#define V53(n) virtual void s##n##_();
    V53(20) V53(21) V53(22) V53(23)
    V53(24) V53(25) V53(26) V53(27)
    V53(28) V53(29) V53(30) V53(31)
    V53(32) V53(33) V53(34) V53(35)
    V53(36) V53(37) V53(38) V53(39)
    V53(40) V53(41)
#undef V53
    virtual void s42_(T53Unit* place, float x, float y, float z);  // +0xA8
    virtual void s43_();                 // +0xAC
    virtual void s44_();                 // +0xB0

    int id_4;                     // +0x04
    T53Type* type_8;              // +0x08 type record
    T53Plr* owner_c;              // +0x0C player
    char pad_10[0x38 - 0x10];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char b48;            // +0x48
};

class T53Type {
public:
    char pad_00[0x10];
    short type_10;                // +0x10 type id
};

class T53Unit {
public:
    char pad_00[0x38];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
};

class T53List {
public:
    char pad_00[4];
    void** items_4;               // +0x04
    int count_8;                  // +0x08
    T53Unit* NearestReachable_49A6F0(int type1, int type2, float x, float y,
                                     char byOwner, unsigned char owner, void* ref);
};

class T53Vis {
public:
    unsigned char Get_5DDB50(int x, int y);
};

struct T53Tile {
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D
    char pad_e[0x14 - 0xe];
    T53Obj** objs_14;             // +0x14
    char pad_18[0x1c - 0x18];     // tile size 28
};

class T53Map {
public:
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T53Tile** rows_8e8c;          // +0x8E8C
};

class T53World {
public:
    char pad_00[0x34];
    T53Map* map_34;               // +0x34
};

class T53Plr {
public:
    char pad_00[0x78];
    T53List* list_78;             // +0x78
    char pad_7c[0x88 - 0x7c];
    T53Vis* vis_88;               // +0x88
    T53World* world_8c;           // +0x8C
    char pad_90[0x9c - 0x90];
    int pid_9c;                   // +0x9C
    char pad_a0[0x1068 - 0xa0];
    void* ai_1068;                // +0x1068
    int Get_48F970();             // +0x04 folded getter (0x48F970)
};

class T53Flash {
public:
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
};

class T53View5C {
public:
    void M_5C3260(T53Obj* o, int a);
};

class T53AI {
public:
    int M_55FF90(T53Obj* o, int flag);
};

class T53Chat {
public:
    int Add_422A80(const char* from, const char* text, int player, int priv);
};

extern int g_664524;

// 0x53D4C0 — reachable-unit lookup and a 7x7 tile scan for the same type,
// then a recursive notification pass over matching cell objects.
MATCH_FUNC(0x53D4C0)
void S53D4A0::M_53D4C0(T53Obj* a1, T53Plr* a2, int a3)
{
    a1->s44_();
    a1->s19_(a2);
    if (a2->Get_48F970() && a2->ai_1068)
        ((T53AI*)((char*)a2->ai_1068 + 0x1658))->M_55FF90(a1, 0);

    if (a2 == (T53Plr*)g_6645c4->M_41F840()) {
        void* flash = g_6645c4->slot_011();
        if (flash)
            ((T53Flash*)flash)->Flash_5D3AA0(a1->id_4, 0x5dc, 2, 4);
        if (a3 && a1->type_8->type_10 == 0x252) {
            g_6645c4->M_4222C0(0x25, 0, 0);
            void* view = g_6645c4->slot_012();
            if (view)
                ((T53View5C*)view)->M_5C3260(a1, 1);
            if (*(int*)((char*)g_6645c4 + 0xb48) && g_664524)
                ((T53Chat*)g_664524)->Add_422A80(
                    0, g_6645c4->slot08_41C900(0x29129), -1, 1);
        }
    }

    if (a1->type_8->type_10 == 0x252 && a1->owner_c->Get_48F970()) {
        T53Unit* u = a1->owner_c->list_78->NearestReachable_49A6F0(
            0x6d, 0x44, a1->f38, a1->f3c, 1, 2, 0);
        if (u)
            a1->s42_(u, u->f38, u->f3c, u->f40);
    }

    if (a1->type_8->type_10 == 0x252) {
        int x1 = (int)a1->f38 + 3;
        int x0 = (int)a1->f38 - 3;
        int y0 = (int)a1->f3c - 3;
        int y1 = (int)a1->f3c + 3;
        T53Map* map = a1->owner_c->world_8c->map_34;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= map->w_08)
            x1 = map->w_08 - 1;
        if (y1 >= map->h_0c)
            y1 = map->h_0c - 1;
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                if (a1->owner_c->vis_88->Get_5DDB50(x, y) == 0xf) {
                    T53Tile* cell = &map->rows_8e8c[y][x];
                    for (int k = 0; k < cell->count_d; k++) {
                        T53Obj* obj = (T53Obj*)cell->objs_14[k];
                        if (obj->type_8->type_10 != 0x252)
                            continue;
                        if (obj->owner_c->pid_9c != 0)
                            continue;
                        if (obj->b48 != 2)
                            continue;
                        this->M_53D4C0(obj, a2, 0);
                    }
                }
            }
        }
    }
    goto done;
done:;
}

#else

MATCH_FUNC(0x53D4C0)
void S53D4A0::M_53D4C0(T53Obj* a1, T53Plr* a2, int a3)
{
    (void)a1; (void)a2; (void)a3;
}

#endif
