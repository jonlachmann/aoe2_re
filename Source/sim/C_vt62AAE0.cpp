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

// 0x58AD40 — execute command 0x64 (research/train at a building): charge the
// player, clear the object's pending flag, start the order through slot
// +0x36C unless busy; otherwise tell the player (slot +0x16C) it failed.
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

class T58AD40Action { public: void M_412BF0(int v); void M_416DA0(int target, int a, float x, float y, float z); };
class T58AD40Ai;
class T58AD40Unit;
struct T58AD40Tech { char pad_00[0x5a]; char on_5a; char pad_5b[0x180 - 0x5b]; short w180; };
struct T58AD40Type { char pad_00[4]; char kind_4; char pad_5[0x10 - 5]; short w10; };
class T58AD40Ai { public: void M_56C3B0(T58AD40Unit* u); };
class T58AD40Owner {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i)
    virtual void v5a();
    virtual void M_16C(int a, int b, int c, int d);   // +0x16C
    char pad_04[0x74 - 4];
    T58AD40Tech** techs_74;       // +0x74
    char pad_78[0x1068 - 0x78];
    T58AD40Ai* ai_1068;           // +0x1068
};
class T58AD40Unit {
public:
    VD100(a) VD100(b) VD10(c0)
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void Order_36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    char pad_04[8 - 4];
    T58AD40Type* type_8;          // +0x08
    T58AD40Owner* owner_c;        // +0x0C
    char pad_10[0x48 - 0x10];
    char state_48;                // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220
    void M_530AD0(short a, int b);
    T58AD40Action* Get_52BDA0();
};
class T58AD40Player { public: void M_5A3830(short a, int b); };
MATCH_FUNC(0x58AD40)
void C_vt62AAE0::Do64_58AD40(T62AAE0Cmd64* c)
{
#ifndef MATCHED_NATIVE
    M_43E480(c->id, -1, -1.0f, -1.0f);
    ((T58AD40Player*)(T62AAE0Player*)world_4->players_4c[c->player])->M_5A3830(c->a, 0);
    T58AD40Unit* o = (T58AD40Unit*)world_4->Get_5EA420(c->id);
    if (o) {
        o->f220 = 0;
        T58AD40Tech* t = o->owner_c->techs_74[c->a];
        T58AD40Type* ty = o->type_8;
        if (ty->kind_4 == 0x50 && o->state_48 == 2 && t && t->on_5a && t->w180 == ty->w10) {
            short a1, a2, a3;
            o->Order_36C(&a1, &a2, &a3, 0, 0);
            if (a1 != 0x67 && a1 != 0x66 && a1 != 0x7b && a1 != 0x7c && a1 != 0x7d) {
                o->M_530AD0(c->a, 1);
                if (o->Get_52BDA0()) {
                    o->Get_52BDA0()->M_412BF0(0x26c);
                    o->Get_52BDA0()->M_416DA0(c->b, -1, -1.0f, -1.0f, -1.0f);
                }
                if (o->owner_c->ai_1068)
                    o->owner_c->ai_1068->M_56C3B0(o);
                return;
            }
        }
    }
    T58AD40Owner* p = (T58AD40Owner*)(T62AAE0Player*)world_4->players_4c[c->player];
    if (p)
        p->M_16C(0, c->a, c->id, c->b);
#endif
}

// 0x58B050 — execute command 0x66 (build/order with a unit list): charge the
// player, check a usable unit, then queue (slot +0x160) or place the
// building (tech slots +0x24/+0x68) and send the units to it (slot +0xA0).
// Remaining diff: scheduling of the b->b21c store vs the 0x43E710 pushes and
// the final loop's count copy register (ecx vs edx). Tried bid/flag locals,
// &ids[0], pointer-walk loop; an uid=501(jonlachmann) gid=20(staff) groups=20(staff),102(access_bpf),12(everyone),61(localaccounts),79(_appserverusr),80(admin),81(_appserveradm),98(_lpadmin),33(_appstore),100(_lpoperator),204(_developer),250(_analyticsusers),395(com.apple.access_ftp),398(com.apple.access_screensharing),399(com.apple.access_ssh),400(com.apple.access_remote_ae),701(com.apple.sharepoint.group.1) local in the last loop fixed its body.
class T58B050Obj {
public:
    VD10(a) VD10(b) VD10(c) VD10(d)
    virtual void Do_A0(T58B050Obj* b, int x, int y, int z);   // +0xA0
    int id_4;                     // +0x04
    char pad_08[0x21c - 8];
    char b21c;                    // +0x21C
    int M_52C040();
    void M_52C120();
};
class T58B050Player;
class T58B050Tech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual unsigned char Can_24(T58B050Player* p, int x, int y, int* out, int a, int b, int c, int d, int e, int f, int g, int h);
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64();
    virtual T58B050Obj* Make_68(T58B050Player* p, int x, int y, int z, int w);   // +0x68
    char pad_04[0x10 - 4];
    short w10;                    // +0x10
    char pad_12[0x5a - 0x12];
    char b5a;                     // +0x5A
    char pad_5b[0x1f8 - 0x5b];
    short w1f8;                   // +0x1F8
};
class T58B050Player {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h)
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c();
    virtual void Queue_160(int a, int b, int c, int d, int e, int f, int g);   // +0x160
    char pad_04[0x74 - 4];
    T58B050Tech** techs_74;       // +0x74
    char pad_78[0x3aa - 0x78];
    short w3aa;                   // +0x3AA
    char pad_3ac[0x7aa - 0x3ac];
    short w7aa;                   // +0x7AA
    int M_48F970();
    char M_59F980(short type, float f, int a);
    void M_5A3830(short a, int b);
};
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x58B050)
void C_vt62AAE0::Do66_58B050(T62AAE0Cmd66* c)
{
#ifndef MATCHED_NATIVE
    if (c->player > 0)
        ((T58B050Player*)(T62AAE0Player*)world_4->players_4c[c->player])->M_5A3830(c->a4, 0);
    int count = c->count;
    T58B050Player* p = (T58B050Player*)(T62AAE0Player*)world_4->players_4c[c->player];
    if (!p)
        return;
    if (c->a4 == -1)
        return;
    T58B050Tech* t = p->techs_74[c->a4];
    if (!t)
        return;
    if (p->M_48F970() && c->ids[0] == -1) {
        count = 0;
    } else if (count > 0) {
        for (int i = 0; i < count; i++) {
            T58B050Obj* o = Find_43A700(c->ids[i]);
            if (o && !o->M_52C040())
                goto found;
        }
        return;
    }
found:
    if (t->w1f8 != -1) {
        t = p->techs_74[t->w1f8];
        if (!t)
            return;
    }
    if ((t->w10 == 0x26d || t->w10 == 0x6d) && !t->b5a && (p->w7aa > 0 || p->w3aa > 0)) {
        if (count <= 0)
            return;
        T58B050Obj* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(-1, -1, c->a4, c->a5, c->a6, c->a7, o->id_4);
        return;
    }
    int loc;
    unsigned char ok = t->Can_24(p, c->a5, c->a6, &loc, 1, 1, 1, 1, 1, 1, 0, 0);
    if (ok) {
        if (count <= 0)
            return;
        T58B050Obj* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(ok, loc, c->a4, c->a5, c->a6, c->a7, o->id_4);
        return;
    }
    if (!p->M_59F980(t->w10, 1.0f, 0)) {
        if (count <= 0)
            return;
        T58B050Obj* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(0, loc, c->a4, c->a5, c->a6, c->a7, o->id_4);
        return;
    }
    T58B050Obj* b = t->Make_68(p, c->a5, c->a6, 0, c->a7);
    if (b) {
        b->b21c = c->b14;
        M_43E710(c->ids, count, b->id_4, -1.0f, -1.0f);
    }
    for (int k = 0; k < count; k++) {
        int id = c->ids[k];
        T58B050Obj* o = Find_43A700(id);
        if (o && !o->M_52C040()) {
            o->M_52C120();
            o->Do_A0(b, c->a5, c->a6, 0);
        }
    }
#endif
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

extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);

// 0x58D8D0 — command 0x64 (player, object id, a, b); on submit charge the
// player's costs and flag the object (+0x220).
MATCH_FUNC(0x58D8D0)
void C_vt62AAE0::M_58D8D0(int player, int id, int a, int b)
{
    if (id < 0)
        return;
    T62AAE0Cmd64* p = (T62AAE0Cmd64*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->b = b;
    p->id = id;
    p->player = (char)player;
    p->kind = 0x64;
    p->a = (short)a;
    if (Submit_43D4A0(p, 0x10, player)) {
        world_4->players_4c[player]->AddCosts_5A3780(a, 0);
        T62AAE0Obj* o = world_4->Get_5EA420(id);
        if (o)
            o->f220 = 1;
    }
}

// 0x58DB40 — command 0x66 carrying count object ids.
MATCH_FUNC(0x58DB40)
void C_vt62AAE0::M_58DB40(int player, int* ids, int count, int a4, int a5, int a6, int a7)
{
    if (!ids || count < 1)
        return;
    int size = count * 4 + 0x18;
    T62AAE0Cmd66* p = (T62AAE0Cmd66*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < count; i++)
        dst[i] = ids[i];
    p->count = (char)count;
    p->a5 = a5;
    p->kind = 0x66;
    p->a4 = (short)a4;
    p->a6 = a6;
    p->a7 = a7;
    p->player = (char)player;
    if (Submit_43D4A0(p, size, player))
        world_4->players_4c[player]->AddCosts_5A3780(a4, 0);
}

// 0x58E030 — command 0x67 sub-kind 0x0B.
MATCH_FUNC(0x58E030)
void C_vt62AAE0::M_58E030(short a, unsigned char b, short c)
{
    T62AAE0Cmd67* p = (T62AAE0Cmd67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->kind = 0x67;
    p->sub = 0xb;
    p->a = a;
    p->b = b;
    p->c = c;
    Submit_43D4A0(p, 0x10, a);
}
