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

#ifndef MATCHED_NATIVE

// Declarations for the 0x58AAA0 packet-dispatch arms (all thiscall callees
// that pop their single argument; only call shapes matter here).
class T58AAA0Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void Vt_14(void* c);                 // +0x14 arm (kind 108)
    void Do100_58AD40(void* c);
    void Do101_58AEC0(void* c);
    void Do102_58B050(void* c);
    void Do105_58B360(void* c);
    void Do104_58BA00(void* c);
    void Do103_58BA90(void* c);
    void Do004_58ACE0(void* c);
    void Do106_58BE60(void* c);
    void Do107_58BEA0(void* c);
    void Do109_58C2F0(void* c);
    void Do110_58C330(void* c);
    void Do116_58C3C0(void* c);
    void Do117_58C420(void* c);
    void Do118_58CB30(void* c);
    void Do119_58CBB0(void* c);
    void Do111_58CC30(void* c);
    void Do114_58CF80(void* c);
    void Do115_58D040(void* c);
    void Do120_58D160(void* c);
    void Do121_58D270(void* c);
    void Do122_58D3C0(void* c);
    void Do123_58D400(void* c);
    void Do124_58D440(void* c);
    void Do125_58D470(void* c);
    void Do126_58D4E0(void* c);
    void Do127_58D850(void* c);
    void Do128_58D8B0(void* c);
    void Def_43A750(void* c);
};

// 0x58AAA0 — vtable 0x62AAE0 packet dispatch: kind byte at +0 selects the
// executor; kind-4 is the switch base and 0x7C the range. Case bodies are in
// body-address order (100,101,102,105,104,103,4,106,107,108,vtable,109,110,
// 116,117,118,119,111,114,115,120..128) then the default relay.
MATCH_FUNC(0x58AAA0)
void C_vt62AAE0::M_58AAA0(void* c)
{
    unsigned char kind = *(unsigned char*)c;
    T58AAA0Vt* t = (T58AAA0Vt*)this;
    switch (kind) {
    case 100: t->Do100_58AD40(c); return;
    case 101: t->Do101_58AEC0(c); return;
    case 102: t->Do102_58B050(c); return;
    case 105: t->Do105_58B360(c); return;
    case 104: t->Do104_58BA00(c); return;
    case 103: t->Do103_58BA90(c); return;
    case 4:   t->Do004_58ACE0(c); return;
    case 106: t->Do106_58BE60(c); return;
    case 107: t->Do107_58BEA0(c); return;
    case 108: t->Vt_14(c); return;
    case 109: t->Do109_58C2F0(c); return;
    case 110: t->Do110_58C330(c); return;
    case 116: t->Do116_58C3C0(c); return;
    case 117: t->Do117_58C420(c); return;
    case 118: t->Do118_58CB30(c); return;
    case 119: t->Do119_58CBB0(c); return;
    case 111: t->Do111_58CC30(c); return;
    case 114: t->Do114_58CF80(c); return;
    case 115: t->Do115_58D040(c); return;
    case 120: t->Do120_58D160(c); return;
    case 121: t->Do121_58D270(c); return;
    case 122: t->Do122_58D3C0(c); return;
    case 123: t->Do123_58D400(c); return;
    case 124: t->Do124_58D440(c); return;
    case 125: t->Do125_58D470(c); return;
    case 126: t->Do126_58D4E0(c); return;
    case 127: t->Do127_58D850(c); return;
    case 128: t->Do128_58D8B0(c); return;
    default:  t->Def_43A750(c); return;
    }
}

#endif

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
