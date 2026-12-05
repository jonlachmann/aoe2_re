#include "C_vt62AAE0.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td58aa90 {
public:
    void Other_58aa90();
};
class Sd58AA70 {
public:
    Sd58AA70* D_58AA70(int flags);
};
MATCH_FUNC(0x58AA70)
Sd58AA70* Sd58AA70::D_58AA70(int flags)
{
    ((Td58aa90*)this)->Other_58aa90();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x58AA90)
void C_vt62AAE0::M_58AA90()
{
    ((T43A3F0*)this)->Init_43A3F0();
}

// 0x58BA90 — execute command 0x67 (misc, sub-kind at +1): 0 diplomacy
// stance (float +8 -> 4/3/2) with notify 8, 1 game speed, 2 player slot
// +0x78, 4 set the game's +0x9DC, 5 player 0x4AD420 (+0x16C6 table), 6
// world 0x5CD1C0, 8 sync error (temp screen + save "syncerr%d.gam"), 9
// player +0x1BFC and cancel its type-0x50 units' +0x1EE (notify 0x7D), 10
// player 0x5A3810(3, g_62aadc), 11 player AI settings (+0x16C4.. by +4).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_vt622368.hpp"
extern int g_6645b4;
extern int g_62aadc;
extern char g_662be0[];
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
class T58BA90Screen {
public:
    T58BA90Screen(char* name, char* a, int b, int c, int d);   // 0x51CFE0
    char pad_00[0x840];
};
class T58BA90World {
public:
    void M_5CD1C0(short a, short b);
    void M_5CF810();
    void M_5E5160(int v);
    void M_5EA9D0();
    char pad_00[0x4c];
    C_vt622368** players_4c;      // +0x4C
    char pad_50[0x94 - 0x50];
    short player_94;              // +0x94
    char pad_96[0x198 - 0x96];
    int f198;                     // +0x198
};
#endif
MATCH_FUNC(0x58BA90)
void C_vt62AAE0::Do67_58BA90(T62AAE0Cmd67* c)
{
#ifndef MATCHED_NATIVE
    switch ((unsigned char)c->sub) {
    case 5: {
        T58BA90World* w = (T58BA90World*)(T62AAE0World*)world_4;
        if (w->f198 == 0) {
            w->players_4c[c->a]->M_4AD420((char)c->b);
            ((T58BA90World*)(T62AAE0World*)world_4)->M_5CF810();
        }
        break;
    }
    case 0: {
        T58BA90World* w = (T58BA90World*)(T62AAE0World*)world_4;
        if (w->f198 == 0) {
            char st;
            switch ((unsigned char)(int)c->f8) {
            case 0:
                st = 4;
                break;
            case 1:
                st = 3;
                break;
            case 3:
                st = 2;
                break;
            default:
                goto done;
            }
            C_vt622368* p = w->players_4c[c->a];
            if (p->stance_16c6[c->b] != st) {
                p->M_5A47A0(c->b, st);
                g_6645c4->Notify_40(8, c->a, c->b, c->c, 0);
                ((T58BA90World*)(T62AAE0World*)world_4)->M_5EA9D0();
            }
            ((T58BA90World*)(T62AAE0World*)world_4)->M_5CF810();
        }
        break;
    }
    case 1:
        ((T58BA90World*)(T62AAE0World*)world_4)->M_5E5160(c->i8);
        if (g_6645c4->Get9A9_4217B0())
            g_6645c4->Set108C_421CE0(c->i8);
        else
            g_6645c4->Set9CC_421CD0(c->i8);
        break;
    case 8: {
        g_6645b4 = 1;
        new T58BA90Screen("Temp Screen", g_662be0, 0, -1, 0);
        g_66EA48.M_49F770("Temp Screen", 0);
        g_6645c4->M_5B1560(1);
        char buf[260];
        sub_5FCE14(buf, "syncerr%d.gam", g_664520->M_42D470());
        g_6645c4->M_5B5860(buf, 0);
        T58BA90World* w = (T58BA90World*)(T62AAE0World*)world_4;
        w->players_4c[w->player_94]->M_4ACBA0();
        g_6645c4->M_5B8800();
        break;
    }
    case 2:
        ((C_vt622368_VT*)((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a])->V78(c->b, c->i8, 0);
        break;
    case 4:
        if (g_6645c4->Get9AE_421800())
            g_6645c4->field_9DC = c->a;
        break;
    case 6:
        ((T58BA90World*)(T62AAE0World*)world_4)->M_5CD1C0(c->a, (unsigned char)c->b);
        break;
    case 9: {
        ((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a]->f1bfc = (char)c->b;
        S622368List* l = ((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a]->list_78;
        for (int i = 0; i < l->count; i++) {
            S622368Item* u = l->items[i];
            if (u->type_8->type == 0x50 && u->notify_1ee != -1) {
                g_6645c4->Notify_40(0x7d, u->owner_c->player_id, u->notify_1ee, 0, 0);
                u->notify_1ee = -1;
            }
        }
        break;
    }
    case 10:
        ((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a]->M_5A3810(3, g_62aadc);
        ((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a]->M_5A3F60();
        break;
    case 11: {
        C_vt622368* p = ((T58BA90World*)(T62AAE0World*)world_4)->players_4c[c->a];
        switch (c->b) {
        case 1:
            p->stance_16c4 = (char)c->c;
            break;
        case 2:
            p->stance_16c5 = (char)c->c;
            break;
        case 3:
            p->f1020 = (unsigned char)c->c;
            break;
        case 4:
            p->f1024 = (unsigned char)c->c;
            break;
        case 5:
            p->f1028 = (char)c->c;
            break;
        }
        break;
    }
    }
done:;
#endif
}
