#include "C_vt628528.hpp"

// 0x540C10 / 0x540CA0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628528, code 0x6C; +0x40 = one flag byte per
// player (calloc of the world's player count).
#ifndef MATCHED_NATIVE
int __cdecl sub_5F8FF0(int n, int size);
int __cdecl sub_4BE980(int file, void* buf, int len);
class T540C10World { public: char pad_00[0x48]; short players_48; };
class T540C10Owner { public: char pad_00[0x8c]; T540C10World* world_8c; };
class T540C10Unit { public: char pad_00[0xc]; T540C10Owner* owner_0c; };
class T540C10Action {
public:
    T540C10Action(int file, int unit, int a3);
    T540C10Action(int unit, int a2);
    ~T540C10Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    T540C10Unit* unit_08;         // +0x08
    char pad_0c[0x30 - 0x0c];
    int type_30;                  // +0x30
    char pad_34[0x40 - 0x34];
    char* seen_40;                // +0x40
};
class C_vt628528_540C10 : public T540C10Action {
public:
    C_vt628528_540C10(int file, int unit);
};
MATCH_FUNC(0x540C10)
C_vt628528_540C10::C_vt628528_540C10(int file, int unit)
    : T540C10Action(file, unit, 1)
{
    code_04 = 0x6c;
    seen_40 = (char*)sub_5F8FF0(unit_08->owner_0c->world_8c->players_48, 1);
    sub_4BE980(file, seen_40, unit_08->owner_0c->world_8c->players_48);
}

class C_vt628528_540CA0 : public T540C10Action {
public:
    C_vt628528_540CA0(int unit, int type, int target);
};
MATCH_FUNC(0x540CA0)
C_vt628528_540CA0::C_vt628528_540CA0(int unit, int type, int target)
    : T540C10Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x6c;
    Hook_409AD0(target);
    seen_40 = (char*)sub_5F8FF0(unit_08->owner_0c->world_8c->players_48, 1);
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x540D30 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628528f;
extern int __cdecl sub_5F8FF0(int a1, int a2);
class Sc540D30 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[2];
    void* field_08;               // +8
    char pad_0c[0x14];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    Sc540D30* Init_540D30(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x540D30)
Sc540D30* Sc540D30::Init_540D30(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    this->field_20 = a3;
    *(void**)this = &g_vt_628528f;
    this->type_04 = 0x6c;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = sub_5F8FF0(*(short*)((char*)*(int*)((char*)*(int*)((char*)this->field_08 + 0xc) + 0x8c) + 0x48), 1);
    return this;
}

// 0x540D90 — vtable +0x14 save: base 0x4098D0, then the per-player flags.
#ifndef MATCHED_NATIVE
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x540D90)
void C_vt628528::Save_540D90(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, seen_40, (*(T540C10Unit **)&unit_08)->owner_0c->world_8c->players_48);
}
#endif

MATCH_FUNC(0x540DD0)
void C_vt628528::M_540DD0(unsigned char v)
{
    if (v != 0)
        Vat_5c(6);
}

MATCH_FUNC(0x540DF0)
void C_vt628528::M_540DF0(unsigned char v)
{
    field_0C = v;
    if (v == 10)
        field_2C = 3.0f;
}

// 0x540E70 — tell every other player that has objects within the unit's
// sight box (once per player, flag in +0x40) about the unit (slot +0x1C of
// the player's +0x74 -> +0x288 object).
#ifndef MATCHED_NATIVE
class T540E70Notify {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual void Seen_1C(class T540E70Owner* who, float x, float y, float z);  // +0x1C
};
class T540E70Info { public: char pad_00[0x288]; T540E70Notify* notify_288; };
class T540E70Owner {
public:
    char pad_00[0x74];
    T540E70Info* info_74;         // +0x74
    char pad_78[0x8c - 0x78];
    struct T540E70World* world_8c; // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T628528Unit;
struct T540E70Tile {
    char pad_00[0x0d];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0x0e];
    T628528Unit** list_14;        // +0x14
    char pad_18[0x1c - 0x18];
};
struct T540E70Map {
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T540E70Tile** rows_8e8c;      // +0x8E8C
};
struct T540E70World { char pad_00[0x34]; T540E70Map* map_34; char pad_38[0xa8 - 0x38]; float tick_a8; };
class T540E70Master { public: char pad_00[0x34]; float rx_34, ry_38; };
class T628528Unit {
public:
    char pad_00[8];
    T540E70Master* master_08;     // +0x08
    T540E70Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
// 0x540E10 — vtable update: state 1 done; state 6 reveals then goes to 10;
// state 10 counts +0x2C down by the world tick and returns to 6 at zero.
MATCH_FUNC(0x540E10)
char C_vt628528::Update_540E10()
{
    switch (field_0C) {
    case 1:
        return 1;
    case 6:
        Reveal_540E70();
        Vat_5c(10);
        break;
    case 10:
        field_2C -= unit_08->owner_0c->world_8c->tick_a8;
        if (field_2C <= 0.0)
            Vat_5c(6);
        break;
    }
    return 0;
}

MATCH_FUNC(0x540E70)
void C_vt628528::Reveal_540E70()
{
    T628528Unit* u = unit_08;
    T540E70Master* m = u->master_08;
    short x0 = (short)(int)(u->x_38 - 1.0f - m->rx_34);
    short y0 = (short)(int)(u->y_3c - 1.0f - m->ry_38);
    short x1 = (short)(int)(unit_08->x_38 + m->rx_34 + 1.0f);
    short y1 = (short)(int)(m->ry_38 + u->y_3c + 1.0f);
    T540E70Map* map = u->owner_0c->world_8c->map_34;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    for (short y = y0; y <= y1; y++) {
        for (short x = x0; x <= x1; x++) {
            T540E70Tile* tile = &map->rows_8e8c[y][x];
            for (int k = 0; k < tile->count_0d; k++) {
                T628528Unit* o = tile->list_14[k];
                if (o->owner_0c != unit_08->owner_0c) {
                    char* p = &seen_40[o->owner_0c->id_9c];
                    if (!*p) {
                        *p = 1;
                        o->owner_0c->info_74->notify_288->Seen_1C(o->owner_0c, o->x_38, o->y_3c, o->z_40);
                    }
                }
            }
        }
    }
}
#endif
