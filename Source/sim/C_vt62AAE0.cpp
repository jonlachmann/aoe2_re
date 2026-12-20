#include "C_vt62AAE0.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player fields past the RGE_Player's 0x102C


// ---- 0x58A780-0x58A9D0: the taunt/chat sound helper (S58A780, at the game
// object +0x?) and the 0x58AA50 constructor (formerly in sim/free_sim.cpp).
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "C_cluster_520720.hpp"
#include "sim/C_cluster_520CE0.hpp"
// 0x58A780 — copy the 0x6645C4-derived name at +0x1776 into +0x113, then run
// the two +0x58Axxx helpers and return this.
#pragma intrinsic(strcpy)
#include "sim/S58A780.hpp"   // S58A780 / S58SetBulk

MATCH_FUNC(0x58A780)
S58A780* S58A780::Init_58A780(int a1)
{
    int base = g_6645c4->field_24;
    strcpy(name_113, (char*)(base + 0x1776));
    M_58A9D0(a1);
    M_58A7F0(0);
    return this;
}
#pragma function(strcpy)

void sub_58A9A0();

MATCH_FUNC(0x58A7E0)
void sub_58A7E0()
{
    sub_58A9A0();
}

MATCH_FUNC(0x58A7F0)
void S58SetBulk::SetInt_58A7F0(int v)
{
    *(int*)((char*)this + 0x194) = v;
}

#include "ui/C_cluster_4ED280.hpp"

MATCH_FUNC(0x58A800)
int T4ED280Bulk::M_58A800()
{
    return *(int*)((char*)this + 0x194);
}


// 0x58A810 — chat line hook: "!MUTE" / "!NOMUTE" (case-insensitive prefix,
// only when `cmd`) set +0x194; unless muted, a leading number plays taunt n.
extern "C" int __cdecl sub_6000C0(const char* a, const char* b, unsigned int n);
extern "C" int __cdecl sub_5FD067_atoi(const char* s);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" int __cdecl sub_5FEB15(const char* spec, void* fd);
struct T58A8B0Find { unsigned int attrib, t_create, t_access, t_write, size; char name[260]; };
#pragma intrinsic(strlen)
MATCH_FUNC(0x58A810)
int S58A780::Chat_58A810(char* text, char cmd)
{
    if (sub_6000C0(text, "!MUTE", strlen("!MUTE")) == 0 && cmd)
        M_58A7F0(1);
    if (sub_6000C0(text, "!NOMUTE", strlen("!NOMUTE")) == 0 && cmd)
        M_58A7F0(0);
    if (mute_194)
        return 0;
    int n = Num_58A970(text);
    if (n)
        Play_58A8B0(n);
    return n;
}
#pragma function(strlen)

// 0x58A8B0 — play taunt n: find "<name>NN*.mp3" and hand "<name><file>" to the
// sound manager (g_6645C4+0x90: 0x521090 then 0x5215F0).
MATCH_FUNC(0x58A8B0)
int S58A780::Play_58A8B0(int n)
{
    char buf[0x80];
    char spec[0x80];
    T58A8B0Find fd;
    if (mute_194 == 0 && name_113 && n) {
        sub_5FCE14(spec, "%s%.2d*.mp3", name_113, n);
        if (sub_5FEB15(spec, &fd) != -1) {
            sub_5FCE14(buf, "%s%s", name_113, fd.name);
            C_cluster_520CE0* s = g_6645c4->soundManager_90;
            if (s)
                return s->Play_5215F0(s->LoadEx_521090((int)buf, 1, 1, 2));
        }
    }
    return 0;
}

// 0x58A970 — taunt number of a chat line (optional leading '!'); 0 above 999.
MATCH_FUNC(0x58A970)
int S58A780::Num_58A970(char* text)
{
    if (*text == '!')
        text++;
    int n = sub_5FD067_atoi(text);
    if (n == 0)
        return n;
    return n > 999 ? 0 : n;
}

// 0x58A9A0 — delete the four sound objects (dtor 0x520740).
class T58A9A0Snd { public: ~T58A9A0Snd(); };
MATCH_FUNC(0x58A9A0)
void S58A780::Free_58A9A0()
{
    for (int i = 0; i < 4; i++) {
        if (snd_00[i]) {
            delete (T58A9A0Snd*)snd_00[i];
            snd_00[i] = 0;
        }
    }
}

class S58AObj {
public:
    char pad_00[0x20];             // same 0x20 object footprint
    S58AObj(int a1, int a2, int a3);
};
S58AObj::S58AObj(int a1, int a2, int a3)
{
    ((C_cluster_520720*)this)->M_520720(a1, a2, a3);
}
MATCH_FUNC(0x58A9D0)
int S58A780::M_58A9D0(int a1)
{
    for (int i = 0; i < 4; i++)
    {
        S58AObj* p = new S58AObj(a1, 0x659e78, -1);
        *(int*)((char*)this + i * 4) = (int)p;
    }
    return 1;
}

// 0x58AA50 — two-argument constructor wrapper installing vtable 0x62AAE0.
extern char g_vt_62AAE0;
#include "game/C_vt61E8A0.hpp"   // base command object (ctor 0x43A380, dtor 0x43A3F0)
MATCH_FUNC(0x58AA50)
C_vt62AAE0* C_vt62AAE0::Init_58AA50(int a1, int a2)
{
    ((C_vt61E8A0*)this)->Init_43A380((C_vt62D238*)a1, (TCmdComm*)a2);
    *(void**)this = &g_vt_62AAE0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x58AA70)
C_vt62AAE0* C_vt62AAE0::D_58AA70(int flags)
{
    M_58AA90();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x58AA90)
void C_vt62AAE0::M_58AA90()
{
    ((C_vt61E8A0*)this)->Dtor_43A3F0();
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
void C_vt62AAE0::Dispatch_58AAA0(void* c)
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

// 0x58ACE0 — execute command 4 (player-level order at x/y): a tech with
// +0x70 == 1 forces range 9; then the player's slot +0xA4.
struct T62AAE0Cmd04 { char kind; char pad1; short id; unsigned char player; char pad5[3]; float x, y, r; };
struct T58ACE0Tech { char pad_00[0x70]; char b70; };
class T58ACE0Player {
public:
    VD10(a) VD10(b) VD10(c) VD10(d)
    virtual void vA0();
    virtual void Order_A4(int id, float x, float y, float r, int f);   // +0xA4
    char pad_04[0x74 - 4];
    T58ACE0Tech** techs_74;       // +0x74
};
MATCH_FUNC(0x58ACE0)
void C_vt62AAE0::Do04_58ACE0(T62AAE0Cmd04* c)
{
#ifndef MATCHED_NATIVE
    if (((T58ACE0Player*)(T62AAE0Player*)world_4->players_4c[c->player])->techs_74[c->id]->b70 == 1)
        c->r = 9.0f;
    ((T58ACE0Player*)(T62AAE0Player*)world_4->players_4c[c->player])->Order_A4(c->id, c->x, c->y, c->r, 1);
#endif
}

class T58AD40Action { public: void SetAction_412BF0(int v); void SetTarget_416DA0(int target, int a, float x, float y, float z); };
class T58AD40Ai;
class T58AD40Unit;
struct T58AD40Tech { char pad_00[0x5a]; char on_5a; char pad_5b[0x180 - 0x5b]; short w180; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T58AD40Ai { public: void SetSlot_56C3B0(T58AD40Unit* u); };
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
    C_vt621200* type_8;          // +0x08
    T58AD40Owner* owner_c;        // +0x0C
    char pad_10[0x48 - 0x10];
    char state_48;                // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220
    void AddCarried_530AD0(short a, int b);
    T58AD40Action* Get_52BDA0();
};
class T58AD40Player { public: void SubCosts_5A3830(short a, int b); };
MATCH_FUNC(0x58AD40)
void C_vt62AAE0::Do64_58AD40(T62AAE0Cmd64* c)
{
#ifndef MATCHED_NATIVE
    Target_43E480(c->id, -1, -1.0f, -1.0f);
    ((T58AD40Player*)(T62AAE0Player*)world_4->players_4c[c->player])->SubCosts_5A3830(c->a, 0);
    T58AD40Unit* o = (T58AD40Unit*)world_4->Get_5EA420(c->id);
    if (o) {
        o->f220 = 0;
        T58AD40Tech* t = o->owner_c->techs_74[c->a];
        C_vt621200* ty = o->type_8;
        if (ty->type == 0x50 && o->state_48 == 2 && t && t->on_5a && t->w180 == ty->id_10) {
            short a1, a2, a3;
            o->Order_36C(&a1, &a2, &a3, 0, 0);
            if (a1 != 0x67 && a1 != 0x66 && a1 != 0x7b && a1 != 0x7c && a1 != 0x7d) {
                o->AddCarried_530AD0(c->a, 1);
                if (o->Get_52BDA0()) {
                    o->Get_52BDA0()->SetAction_412BF0(0x26c);
                    o->Get_52BDA0()->SetTarget_416DA0(c->b, -1, -1.0f, -1.0f, -1.0f);
                }
                if (o->owner_c->ai_1068)
                    o->owner_c->ai_1068->SetSlot_56C3B0(o);
                return;
            }
        }
    }
    T58AD40Owner* p = (T58AD40Owner*)(T62AAE0Player*)world_4->players_4c[c->player];
    if (p)
        p->M_16C(0, c->a, c->id, c->b);
#endif
}

// 0x58AEC0 — execute command 0x65 (start a queued tech at a building): as
// 0x58AD40 but the tech must be available (+0x102C row) and match the
// world's tech row (+0x1F4), and 0x530A20 starts it; else the player's slot
// +0x178 reports the failure.
struct T58AEC0Avail { char pad_00[4]; short w4; char pad_06[0x10 - 6]; };   // 0x10-byte rows
struct T58AEC0Tech { char pad_00[0x30]; short w30; char pad_32[0x44 - 0x32]; };   // 0x44-byte rows
struct T58AEC0Avails { T58AEC0Avail* rows_0; };
struct T58AEC0Techs { T58AEC0Tech* rows_0; };
struct T58AEC0World { char pad_00[0x1f4]; T58AEC0Techs* techs_1f4; };
class T58AEC0Owner {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i)
    virtual void v_168(); virtual void v_16C(); virtual void v_170(); virtual void v_174();
    virtual void Fail_178(int a, int id, int c, int b);   // +0x178
    char pad_04[0x8c - 4];
    T58AEC0World* world_8c;       // +0x8C
    char pad_90[0x102c - 0x90];
    T58AEC0Avails* avail_102c;    // +0x102C
};
class T58AEC0Unit {
public:
    VD100(a) VD100(b) VD10(c0)
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void Order_36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    char pad_04[8 - 4];
    C_vt621200* type_8;          // +0x08
    T58AEC0Owner* owner_c;        // +0x0C
    char pad_10[0x48 - 0x10];
    char state_48;                // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220
    char M_530A20(int a, int b);
    T58AD40Action* Get_52BDA0();
};
MATCH_FUNC(0x58AEC0)
void C_vt62AAE0::Do65_58AEC0(T62AAE0Cmd64* c)
{
#ifndef MATCHED_NATIVE
    Target_43E480(c->id, -1, -1.0f, -1.0f);
    ((T58AD40Player*)(T62AAE0Player*)world_4->players_4c[c->player])->SubCosts_5A3830(c->a, 1);
    T58AEC0Unit* o = (T58AEC0Unit*)world_4->Get_5EA420(c->id);
    if (o) {
        o->f220 = 0;
        if (o->type_8->type == 0x50 && o->state_48 == 2 && o->owner_c->avail_102c->rows_0[c->a].w4 == 1
            && o->owner_c->world_8c->techs_1f4->rows_0[c->a].w30 == o->type_8->id_10) {
            short a1, a2, a3;
            o->Order_36C(&a1, &a2, &a3, 0, 0);
            if (a1 != 0x67 && a1 != 0x66 && a1 != 0x7b && a1 != 0x7c && a1 != 0x7d && o->M_530A20(c->a, c->b)) {
                if (o->Get_52BDA0()) {
                    o->Get_52BDA0()->SetAction_412BF0(0x26c);
                    o->Get_52BDA0()->SetTarget_416DA0(c->b, -1, -1.0f, -1.0f, -1.0f);
                }
                return;
            }
        }
    }
    T58AEC0Owner* p = (T58AEC0Owner*)(T62AAE0Player*)world_4->players_4c[c->player];
    if (p)
        p->Fail_178(c->a, c->id, -1, c->b);
#endif
}

// 0x58B050 — execute command 0x66 (build/order with a unit list): charge the
// player, check a usable unit, then queue (slot +0x160) or place the
// building (tech slots +0x24/+0x68) and send the units to it (slot +0xA0).
// Remaining diff: scheduling of the b->b21c store vs the 0x43E710 pushes and
// the final loop's count copy register (ecx vs edx). Tried bid/flag locals,
// &ids[0], pointer-walk loop; an `id` local in the last loop fixed its body.
// w11: comma store inside the ids argument: no change (C1 hoists it).
// w8: the original makes one round-robin pick fewer here (the c->ids lea gets
// eax with cl still live); bid/comma/ids-local/char* store forms: no change.
#include "app/C_vt61CE24.hpp"   // folded: T58B050Obj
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
    virtual C_vt61CE24* Make_68(T58B050Player* p, int x, int y, int z, int w);   // +0x68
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
    void SubCosts_5A3830(short a, int b);
};
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// close2: orig picks id_4 edx, count eax, b14 cl, then the ids lea eax (cl
// still live, store after the lea); ours loads b14 first. An inline
// `Tag(b, c)` helper returning c->ids with the store inside, comma stores in
// the count / id_4 / ids arguments, f/id locals: byte-identical (11).
WIP_FUNC(0x58B050)
void C_vt62AAE0::Do66_58B050(T62AAE0Cmd66* c)
{
#ifndef MATCHED_NATIVE
    if (c->player > 0)
        ((T58B050Player*)(T62AAE0Player*)world_4->players_4c[c->player])->SubCosts_5A3830(c->a4, 0);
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
            C_vt61CE24* o = Find_43A700(c->ids[i]);
            if (o && !o->HasGroup_52C040())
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
        C_vt61CE24* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(-1, -1, c->a4, c->a5, c->a6, c->a7, o->id_04);
        return;
    }
    int loc;
    unsigned char ok = t->Can_24(p, c->a5, c->a6, &loc, 1, 1, 1, 1, 1, 1, 0, 0);
    if (ok) {
        if (count <= 0)
            return;
        C_vt61CE24* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(ok, loc, c->a4, c->a5, c->a6, c->a7, o->id_04);
        return;
    }
    if (!p->M_59F980(t->w10, 1.0f, 0)) {
        if (count <= 0)
            return;
        C_vt61CE24* o = Find_43A700(c->ids[0]);
        if (!o)
            return;
        p->Queue_160(0, loc, c->a4, c->a5, c->a6, c->a7, o->id_04);
        return;
    }
    C_vt61CE24* b = t->Make_68(p, c->a5, c->a6, 0, c->a7);
    if (b) {
        ((C_vt627428*)b)->pad_21C = c->b14;
        Target_43E710(c->ids, count, b->id_04, -1.0f, -1.0f);
    }
    for (int k = 0; k < count; k++) {
        int id = c->ids[k];
        C_vt61CE24* o = Find_43A700(id);
        if (o && !o->HasGroup_52C040()) {
            o->Set_52C120();
            o->OrderTask_408060(b, *(float*)&c->a5, *(float*)&c->a6, 0);
        }
    }
#endif
}

// ---- packet executors 0x58B870-0x58D8B0 and senders 0x58D950-0x58E3E0 (formerly
// C_vt62AAE0_exec.cpp); the view class T62AAE0X mirrors C_vt62AAE0 (+0x04 world).
#include "sim/C_vt62C1E0.hpp"   // g_6645c4

#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

struct T62AAE0XTech { char pad_00[0x5a]; char on_5a; char pad_5b[0x180 - 0x5b]; short w180; };
struct T62AAE0XType {
    char pad_00[4]; unsigned char kind_4; char pad_5[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[4];
    short w16;                    // +0x16
    char pad_18[0x30 - 0x18];
    unsigned char b30;            // +0x30
    char pad_31[3];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x200 - 0x3c];
    char b200;                    // +0x200
};
class T62AAE0XObj;
struct T62AAE0XList { T62AAE0XObj** items; int count; };
class T62AAE0XPlayer {
public:
    VD10(a) virtual void b0(); virtual void b1(); virtual void b2();
    virtual void V34(int a, int b, int c, int d, int e, float x, float y, int f, float g, int h, int i, int j);   // +0x34
    VD10(c) VD10(d) virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4();
    virtual void e5(); virtual void e6();
    virtual T62AAE0XObj* VA4(int type, float x, float y, float z, int a);   // +0xA4
    void Add_5A3760(int a, int b);
    T62AAE0XTech** pad_04[0x1c];
    T62AAE0XTech** techs_74;      // +0x74
    class T62AAE0XObst* obs_78;   // +0x78
    char pad_7c[0x9c - 0x7c];
    int f9c;                      // +0x9C
    char pad_a0[0x1bec - 0xa0];
    int f1bec;                    // +0x1BEC
    float f1bf0;                  // +0x1BF0
    float f1bf4;                  // +0x1BF4
    float f1bf8;                  // +0x1BF8
    void List_59E910(void** buf, short* cnt, short type);
    void DiploMessage_5A4840(short a, char b, char c, char d, char e, char f, char g, short h, void* p);
    void M_5A4A60(short a, char b, char c, short d, void* p);
    void Sell_5A4B70(char a);
    void Buy_5A4C50(char a);
    void M_5A5840(int a, T62AAE0XObj* o);
    void AddCosts_5A3780(int a, int b);
    void TownBell_5A38C0(int id);
    void AllClear_5A3C10(int id);
    void Unload_5A3E70(T62AAE0XObj* o);
};
class T62AAE0XObj {
public:
    VD10(a) virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual float V38(float x, float y, float z);     // +0x38
    virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();
    virtual void b5(); virtual void b6(); virtual void b7();
    virtual void V70();                              // +0x70
    virtual void b9();
    VD10(c) VD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6();
    virtual void VE4();                              // +0xE4
    virtual void e8(); virtual void e9();
    VD10(f) VD10(g)
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6();
    virtual char V15C();                             // +0x15C
    virtual void h8(); virtual void h9();
    virtual void v5a(); virtual void v5b(); virtual void v5c();
    virtual void V174(int a, int b, int c, int d);   // +0x174
    VD10(j) virtual void v68();
    virtual void V1A4(int x, int y, int z);          // +0x1A4
    VD10(k0) VD10(k1) VD10(k2) VD10(k3) VD10(k4) VD10(k5) VD10(k6)
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5();
    virtual int V2D8();                              // +0x2D8
    virtual void V2DC(int on);                       // +0x2DC
    VD10(n0)
    virtual void V308(T62AAE0XObj* t, float x, float y, float z, int a, int b);   // +0x308
    virtual void n11(); virtual void n12(); virtual void n13();
    virtual void V318(void* act);                    // +0x318
    virtual void n15(); virtual void n16(); virtual void n17(); virtual void n18(); virtual void n19();
    VD10(n2)
    virtual void V358();                             // +0x358
    virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3();
    virtual void V36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    int id_4;                     // +0x04
    T62AAE0XType* type_8;         // +0x08
    T62AAE0XPlayer* owner_c;      // +0x0C
    char pad_10[0x24 - 0x10];
    struct T62AAE0XList* list_24; // +0x24
    char pad_28[0x36 - 0x28];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    char state_48;                // +0x48
    char pad_49;
    short w4c_pad;                // +0x4A
    short w4c;                    // +0x4C
    char pad_4e[0x78 - 0x4e];
    int group_78;                 // +0x78
    char pad_7c[0x184 - 0x7c];
    char b184;                    // +0x184
    char pad_185[0x1fc - 0x185];
    int f1fc;                     // +0x1FC
    int f200;                     // +0x200
    int f204;                     // +0x204
    char pad_208[4];
    int f20c;                     // +0x20C
    short w210;                   // +0x210
    char pad_212[0x220 - 0x212];
    int f220;                     // +0x220
    int M_52C040();
    void M_52C120();
    void M_52C240(int* a, int* b);
    char M_52B9C0(int a, float* x, float* y, T62AAE0XType* tt, T62AAE0XObj* t, float ox, float oy, float w, float h);
    void SetPos_52B820(float x, float y, float z);
    int M_530460(T62AAE0XObj* u, float x, float y);
    void DropCarriedAt_530E00(int a);
    void AddCarried_530AD0(short a, short b);
    void DropCarried_530CA0(short a, short b);
    void Repair_536CE0(T62AAE0XObj* t);
    void Work_536E80(T62AAE0XObj* t, char a);
    void M_537CD0(int a);
};
class T62AAE0XMap2 { public: char M_481740(int x, int y); };
class T62AAE0XGroup;
class T62AAE0XObst { public: T62AAE0XObj* NearestReachable_49A6F0(int a, int b, float x, float y, int c, int d, T62AAE0XObj* o); };
class T62AAE0XWorld {
public:
    T62AAE0XObj* Get_5EA420(int id);
    int FindGroup_5EB290(int* ids, int n);
    T62AAE0XGroup* Group_5EB0F0(int id);
    T62AAE0XGroup* NewGroup_5EB120(int a);
    int M_5EA2C0(int a, int b, int x, int y, int* p, int c);
    char pad_00[0x34];
    T62AAE0XMap2* map_34;         // +0x34
    char pad_38[0x48 - 0x38];
    short nplayers_48;            // +0x48
    char pad_4a[2];
    T62AAE0XPlayer** players_4c;  // +0x4C
    char pad_50[0x94 - 0x50];
    short player_94;              // +0x94
    char pad_96[0x198 - 0x96];
    int f198;                     // +0x198
};

// The game object (C_vt62C1E0) as these executors use it.
class T62AAE0XMap { public: void TrackSelected_4DF6B0(); };
class T62AAE0XView { public: void AddPing_5C3260(T62AAE0XObj* o, int a); };
class T62AAE0XGame {
public:
    VD10(a) virtual void b0(); virtual void b1();
    virtual T62AAE0XView* V30();                     // +0x30
    virtual void b3(); virtual void b4(); virtual void b5();
    virtual void Notify_40(int msg, int player, int a, int b, int c);   // +0x40
    char pad_04[0x149c - 4];
    T62AAE0XMap* map_149c;        // +0x149C
    int PlaySound_4222C0(int id, int a2, int a3);
    int M_422210(int i);
};
class T62AAE0XCfg { public: int M_422DB0(int i); int GetChatTo_422D70(int i); };
#define g_6645c4X ((T62AAE0XGame*)g_6645c4)   // view of the game object (C_vt62C1E0.hpp)
extern T62AAE0XCfg* g_664524;
extern void __cdecl sub_5F90B0(void* p);

// Packet views (kind byte at +0).
struct T62AAE0XIds {              // count at +1, a player byte at +2, ids at +0xC
    char kind; unsigned char count; unsigned char player; char pad3;
    float f4; float f8; int ids[1];
};

// T62AAE0X (the former view of this class) is folded into C_vt62AAE0; the
// executors below see the world and the objects through these views:
#define world_4x ((T62AAE0XWorld*)(T62AAE0World*)world_4)
#define FindX(id) ((T62AAE0XObj*)Find_43A700(id))

#define PB(o) (*(unsigned char*)(c + (o)))
#define PC(o) (*(char*)(c + (o)))
#define PS(o) (*(short*)(c + (o)))
#define PI(o) (*(int*)(c + (o)))
#define PF(o) (*(float*)(c + (o)))

// 0x58B870 — helper of command 105 (0x58B360, wall/line placement): step
// (dx, dy) from (x, y) up to twice and place building tech t for player p
// where the tile is free (slot +0x24 check, terrain 0x481740, no object of
// class 0x1B/0x0F); the new object goes to *out. Returns 1 if placed.
class T62AAE0XBPlayer { public: char M_59F980(short type, float f, int a); };
class T62AAE0XBTech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual char Can_24(T62AAE0XBPlayer* p, float x, float y, int a, int b, char c, int d, int e, int f, int g, int h, int i);
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64();
    virtual T62AAE0XObj* Make_68(T62AAE0XBPlayer* p, float x, float y, int z, int w);   // +0x68
    char pad_04[0x10 - 4];
    short w10;                    // +0x10
    char pad_12[0x6c - 0x12];
    char b6c;                     // +0x6C
};

// 0x58B360 — command 105 (wall/line placement): send the units toward
// (x0, y0), check one usable unit, then lay the building along the line
// (x0,y0)-(x1,y1) with 0x58B5F0: a diagonal directly, otherwise the longer
// axis first, then the remainder from the corner. Units walk to the first
// placed building (slot +0xA0).
// 0x58B5F0 — place tech t on every tile from (x0,y0) to (x1,y1) (stop when
// unaffordable); unless the +0x04 flag is set, extend the ends with
// 0x58B870 (all 8 directions for a single tile).
extern "C" int __cdecl abs(int);
struct T58B360Cmd {               // command 105 (0x69): count, player, two tiles
    char kind;                    // +0x00
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    unsigned char x0;             // +0x03
    unsigned char y0;             // +0x04
    unsigned char x1;             // +0x05
    unsigned char y1;             // +0x06
    char pad7;
    short tech;                   // +0x08
    short pada;
    int a2;                       // +0x0C
    int ids[1];                   // +0x10
};
#include "sim/C_vt627094.hpp"   // folded: T58B360Obj
class T58B5F0Player : public T62AAE0XBPlayer {
public:
    int M_48F970();
    char pad_00[0x74];
    T62AAE0XBTech** techs_74;     // +0x74
};

MATCH_FUNC(0x58B360)
void C_vt62AAE0::Do105_58B360(T58B360Cmd* c)
{
    int count = c->count;
    int* ids = c->ids;
    Target_43E710(ids, count, -1, (float)c->x0, (float)c->y0);
    T58B5F0Player* p = (T58B5F0Player*)(T62AAE0Player*)world_4->players_4c[c->player];
    if (!p)
        return;
    if (c->tech == -1)
        return;
    T62AAE0XBTech* t = p->techs_74[c->tech];
    if (!t)
        return;
    if (p->M_48F970() && *ids == -1) {
        count = 0;
    } else if (count > 0) {
        for (int i = 0; i < count; i++) {
            C_vt627094* o = (C_vt627094*)Find_43A700(ids[i]);
            if (o && !o->HasGroup_52C040())
                goto found;
        }
        return;
    }
found:
    C_vt627094* out = 0;
    int ady = abs(c->y1 - c->y0);
    int adx = abs(c->x1 - c->x0);
    if (ady == adx) {
        Line_58B5F0(p, t, c->a2, c->x0, c->y0, c->x1, c->y1, (T62AAE0XObj**)&out);
    } else if (ady >= adx) {
        Line_58B5F0(p, t, c->a2, c->x0, c->y0, c->x0, c->y1, (T62AAE0XObj**)&out);
        if (c->x1 > c->x0)
            Line_58B5F0(p, t, c->a2, c->x0 + 1, c->y1, c->x1, c->y1, (T62AAE0XObj**)&out);
        else if (c->x0 > c->x1)
            Line_58B5F0(p, t, c->a2, c->x0 - 1, c->y1, c->x1, c->y1, (T62AAE0XObj**)&out);
    } else {
        Line_58B5F0(p, t, c->a2, c->x0, c->y0, c->x1, c->y0, (T62AAE0XObj**)&out);
        if (c->y1 > c->y0)
            Line_58B5F0(p, t, c->a2, c->x1, c->y0 + 1, c->x1, c->y1, (T62AAE0XObj**)&out);
        else if (c->y0 > c->y1)
            Line_58B5F0(p, t, c->a2, c->x1, c->y0 - 1, c->x1, c->y1, (T62AAE0XObj**)&out);
    }
    if (count > 0 && out) {
        for (int k = 0; k < count; k++) {
            C_vt627094* o = (C_vt627094*)Find_43A700(ids[k]);
            if (o && !o->HasGroup_52C040()) {
                o->Set_52C120();
                o->OrderTask_408060(out, out->world_x_38, out->world_y_3c, 0);
            }
        }
    }
}

MATCH_FUNC(0x58B5F0)
void C_vt62AAE0::Line_58B5F0(T58B5F0Player* p, T62AAE0XBTech* t, int a2, int x0, int y0, int x1, int y1, T62AAE0XObj** out)
{
    int dx, dy;
    if (x0 == x1)
        dx = 0;
    else
        dx = (x1 > x0) ? 1 : -1;
    if (y0 == y1)
        dy = 0;
    else
        dy = (y1 > y0) ? 1 : -1;
    int x = x0;
    int y = y0;
    for (;;) {
        float fx = x + 0.5f;
        float fy = y + 0.5f;
        if (!t->Can_24(p, fx, fy, 0, 1, t->b6c, 0, 1, 1, 1, 0, 0)) {
            if (!p->M_59F980(t->w10, 1.0f, 0))
                break;
            T62AAE0XObj* o = t->Make_68(p, fx, fy, 0, a2);
            if (o && !*out)
                *out = o;
        }
        if (x == x1 && y == y1)
            break;
        x += dx;
        y += dy;
    }
    if (p->M_48F970())
        return;
    if (dx == 0 && dy == 0) {
        Place_58B870(p, t, a2, x0, y0, 1, 1, 1, out);
        Place_58B870(p, t, a2, x0, y0, 1, -1, 1, out);
        Place_58B870(p, t, a2, x0, y0, -1, 1, 1, out);
        Place_58B870(p, t, a2, x0, y0, -1, -1, 1, out);
        Place_58B870(p, t, a2, x0, y0, 1, 0, 1, out);
        Place_58B870(p, t, a2, x0, y0, 0, 1, 1, out);
        Place_58B870(p, t, a2, x0, y0, -1, 0, 1, out);
        Place_58B870(p, t, a2, x0, y0, 0, -1, 1, out);
    } else {
        Place_58B870(p, t, a2, x0, y0, -dx, -dy, 0, out);
        Place_58B870(p, t, a2, x1, y1, dx, dy, 0, out);
    }
}

// (0x58B870, see the note above the T62AAE0XBPlayer view.)
MATCH_FUNC(0x58B870)
int C_vt62AAE0::Place_58B870(T62AAE0XBPlayer* p, T62AAE0XBTech* t, int a2, int x, int y, int dx, int dy, int a7, T62AAE0XObj** out)
{
    if (a7 && world_4x->M_5EA2C0(-1, 0x1b, x - dx, y - dy, &a7, 0) == -1)
        return 0;
    int ok = 0;
    x += dx;
    y += dy;
    for (int i = 0; i < 2; i++) {
        float fx = x + 0.5f;
        float fy = y + 0.5f;
        if (!t->Can_24(p, fx, fy, 0, 1, t->b6c, 0, 1, 1, 1, 0, 0)) {
            x += dx;
            y += dy;
            char k = world_4x->map_34->M_481740(x, y);
            if (k == 1 || k == 2 || world_4x->M_5EA2C0(-1, 0x1b, x, y, &a7, 0) != -1
                || world_4x->M_5EA2C0(-1, 0xf, x, y, &a7, 0) != -1) {
                if (p->M_59F980(t->w10, 1.0f, 0)) {
                    T62AAE0XObj* o = t->Make_68(p, fx, fy, 0, a2);
                    if (o)
                        *out = o;
                    ok = 1;
                }
            }
        }
    }
    return ok;
}

// 0x58BA00 — command 104: move each listed unit (+0xC ids) to (x, y).
MATCH_FUNC(0x58BA00)
void C_vt62AAE0::Do104_58BA00(T62AAE0XIds* c)
{
    int* ids = c->ids;
    if (!world_4x->players_4c[c->player])
        return;
    for (int i = 0; i < c->count; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o) {
            o->M_52C120();
            o->V1A4((int)c->f4, (int)c->f8, 1);
        }
    }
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
#include "engine-late/C_vt62C9CC.hpp"   // C_TribeWorld
extern int g_6645b4;
extern int g_62aadc;
extern char g_662be0[];
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
class T58BA90Screen {
public:
    T58BA90Screen(char* name, char* a, int b, int c, int d);   // 0x51CFE0
    char pad_00[0x840];
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#endif
MATCH_FUNC(0x58BA90)
void C_vt62AAE0::Do67_58BA90(T62AAE0Cmd67* c)
{
#ifndef MATCHED_NATIVE
    switch ((unsigned char)c->sub) {
    case 5: {
        C_vt62D238* w = (C_vt62D238*)(T62AAE0World*)world_4;
        if (w->field_198 == 0) {
            ((C_vt622368**)w->players_4c)[c->a]->ResetStance_4AD420((char)c->b);
            ((C_vt62C9CC*)(T62AAE0World*)world_4)->AutoTeams_5CF810();
        }
        break;
    }
    case 0: {
        C_vt62D238* w = (C_vt62D238*)(T62AAE0World*)world_4;
        if (w->field_198 == 0) {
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
            C_vt622368* p = ((C_vt622368**)w->players_4c)[c->a];
            if ((char)((C_vt62B5A0*)p)->stance_16c6[c->b] != st) {
                p->SetStance_5A47A0(c->b, st);
                g_6645c4X->Notify_40(8, c->a, c->b, c->c, 0);
                ((C_vt62C9CC*)(T62AAE0World*)world_4)->UpdateAllies_5EA9D0();
            }
            ((C_vt62C9CC*)(T62AAE0World*)world_4)->AutoTeams_5CF810();
        }
        break;
    }
    case 1:
        ((C_vt62C9CC*)(T62AAE0World*)world_4)->SetSpeed_5E5160(c->i8);
        if (g_6645c4->Get9A9_4217B0())
            g_6645c4->Set108C_421CE0(*(float*)&c->i8);
        else
            g_6645c4->Set9CC_421CD0(*(float*)&c->i8);
        break;
    case 8: {
        g_6645b4 = 1;
        new T58BA90Screen("Temp Screen", g_662be0, 0, -1, 0);
        g_66EA48.SetCurrentPanel_49F770("Temp Screen", 0);
        g_6645c4->UnregisterPanels_5B1560(1);
        char buf[260];
        sub_5FCE14(buf, "syncerr%d.gam", g_664520->GetMe_42D470());
        g_6645c4->Save_5B5860(buf, 0);
        C_vt62D238* w = (C_vt62D238*)(T62AAE0World*)world_4;
        ((C_vt622368**)w->players_4c)[w->curr_player_94]->SetTwo_4ACBA0();
        g_6645c4->QuitGame_5B8800();
        break;
    }
    case 2:
        ((C_vt622368_VT*)((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a])->V78(c->b, c->i8, 0);
        break;
    case 4:
        if (g_6645c4->Get9AE_421800())
            g_6645c4->field_9DC = c->a;
        break;
    case 6:
        ((C_vt62C9CC*)(T62AAE0World*)world_4)->Cheat_5CD1C0(c->a, (unsigned char)c->b);
        break;
    case 9: {
        ((C_vt62B5A0*)((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a])->f_1bfc = (char)c->b;
        S622368List* l = ((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a]->list_78;
        for (int i = 0; i < l->count; i++) {
            S622368Item* u = l->items[i];
            if (u->type_8->type == 0x50 && u->notify_1ee != -1) {
                g_6645c4X->Notify_40(0x7d, u->owner_c->player_id, u->notify_1ee, 0, 0);
                u->notify_1ee = -1;
            }
        }
        break;
    }
    case 10:
        ((C_vt62B5A0*)((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a])->Sub_5A3810(3, *(float*)&g_62aadc);
        ((C_vt62B5A0*)((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a])->Reveal_5A3F60();
        break;
    case 11: {
        C_vt622368* p = ((C_vt622368**)((C_vt62D238*)(T62AAE0World*)world_4)->players_4c)[c->a];
        switch (c->b) {
        case 1:
            ((C_vt62B5A0*)p)->f_16c4 = (char)c->c;
            break;
        case 2:
            ((C_vt62B5A0*)p)->f_16c5 = (char)c->c;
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

// 0x58BE60 — command 106: object (+4) of a building class owned by the
// player id at +8 runs slot +0x358.
MATCH_FUNC(0x58BE60)
void C_vt62AAE0::Do106_58BE60(unsigned char* c)
{
    T62AAE0XObj* o = world_4x->Get_5EA420(PI(4));
    if (o && o->type_8->kind_4 >= 0x46 && PI(8) == o->owner_c->f9c)
        o->V358();
}

// 0x58BEA0 — command 107: listed units of a few types get slot +0x174.
MATCH_FUNC(0x58BEA0)
void C_vt62AAE0::Do107_58BEA0(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 0xc);
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o) {
            T62AAE0XType* t = o->type_8;
            short id = t->id_10;
            if (id == 0x118 || id == 0x226 || id == 0x24c || id == 0x1a4 || id == 0x24
                || t->w16 == 0x36 || id == 0xec)
                o->V174(PI(4), PI(8), 0, 1);
        }
    }
}

#ifndef MATCHED_NATIVE   // view keeps a raw world pointer at +0x04
// 0x58BF30 — command 108 (vtable 0x62AAE0 slot +0x14): tribute amount of
// resource res from player from to player to; the fee (rate * amount when the
// amount is positive) is charged on top and both are capped by the sender's
// stock. Updates the tribute statistics (0x35/0xAF/0xAB, per-player 0x66../
// 0x9C..), notifies the game (msg 7) and the receiver (slot +0x11C).
// The two fee products take their operand order from inline accessors:
// amt * Rate() loads rate first, Val(have) * rate loads *have first.
extern float g_61c584;
extern double g_61c690;
struct T58BF30Cmd {               // command 108 (0x6C): tribute
    char kind;                    // +0x00
    unsigned char from;           // +0x01
    unsigned char to;             // +0x02
    unsigned char res;            // +0x03
    float amount;                 // +0x04
    float rate;                   // +0x08 tribute fee
};
class T58BF30Player {
public:
    VD10(a) VD10(b) VD10(c)
    virtual void Notify_78(short id, float v, int flag);   // +0x78
    VD10(d) VD10(e) VD10(f) VD10(g)
    virtual void Tribute_11C(int from, int to, int msg, int res, int amount, int a);   // +0x11C
    char pad_04[0xa8 - 4];
    float* attr_a8;               // +0xA8
};
struct T58BF30World { char pad_00[0x4c]; T58BF30Player** players_4c; };
class Cv_58BF30 {
public:
    int vt_00;
    T58BF30World* world_4;        // +0x04
    void Do108_58BF30(T58BF30Cmd* c);
};

static inline float Rate_58BF30(T58BF30Cmd* c) { return c->rate; }
static inline float Val_58BF30(float* p) { return *p; }
MATCH_FUNC(0x58BF30)
void Cv_58BF30::Do108_58BF30(T58BF30Cmd* c)
{
    float tax = 0.0f;
    float amt;
    if (c->amount >= g_61c584)
        amt = c->amount;
    else
        amt = 0.0f;
    if (amt > g_61c690)
        tax = amt * Rate_58BF30(c);
    float* have = &world_4->players_4c[c->from]->attr_a8[c->res];
    if (amt + tax > *have) {
        tax = Val_58BF30(have) * c->rate;
        amt = *have - tax;
    }
    world_4->players_4c[c->to]->Notify_78(c->res, amt, 0);
    world_4->players_4c[c->from]->Notify_78(c->res, -(amt + tax), 0);
    world_4->players_4c[c->from]->Notify_78(0x35, amt, 0);
    world_4->players_4c[c->from]->Notify_78(0xaf, amt + tax, 0);
    switch (c->to) {
    case 1: world_4->players_4c[c->from]->Notify_78(0x66, amt, 0); break;
    case 2: world_4->players_4c[c->from]->Notify_78(0x67, amt, 0); break;
    case 3: world_4->players_4c[c->from]->Notify_78(0x68, amt, 0); break;
    case 4: world_4->players_4c[c->from]->Notify_78(0x69, amt, 0); break;
    case 5: world_4->players_4c[c->from]->Notify_78(0x6a, amt, 0); break;
    case 6: world_4->players_4c[c->from]->Notify_78(0x6b, amt, 0); break;
    case 7: world_4->players_4c[c->from]->Notify_78(0x6c, amt, 0); break;
    case 8: world_4->players_4c[c->from]->Notify_78(0x6d, amt, 0); break;
    }
    world_4->players_4c[c->to]->Notify_78(0xab, amt, 0);
    switch (c->from) {
    case 1: world_4->players_4c[c->to]->Notify_78(0x9c, amt, 0); break;
    case 2: world_4->players_4c[c->to]->Notify_78(0x9d, amt, 0); break;
    case 3: world_4->players_4c[c->to]->Notify_78(0x9e, amt, 0); break;
    case 4: world_4->players_4c[c->to]->Notify_78(0x9f, amt, 0); break;
    case 5: world_4->players_4c[c->to]->Notify_78(0xa0, amt, 0); break;
    case 6: world_4->players_4c[c->to]->Notify_78(0xa1, amt, 0); break;
    case 7: world_4->players_4c[c->to]->Notify_78(0xa2, amt, 0); break;
    case 8: world_4->players_4c[c->to]->Notify_78(0xa3, amt, 0); break;
    }
    g_6645c4X->Notify_40(7, c->from, c->to, c->res, (int)amt);
    world_4->players_4c[c->to]->Tribute_11C(c->from, c->to, 0x20a, c->res, (int)c->amount, 0);
}
#endif

// 0x58C2F0 — command 109: set +0x4C of every listed unit (+8 ids).
MATCH_FUNC(0x58C2F0)
void C_vt62AAE0::Do109_58C2F0(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 8);
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o)
            o->w4c = PS(4);
    }
}

// 0x58C330 — command 110: if any listed unit is free, all free ones get
// target (+4) through 0x536CE0.
MATCH_FUNC(0x58C330)
void C_vt62AAE0::Do110_58C330(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 8);
    T62AAE0XObj* t = FindX(PI(4));
    if (!t)
        return;
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o && !o->M_52C040()) {
            for (int j = 0; j < n; j++) {
                T62AAE0XObj* u = FindX(ids[j]);
                if (u && !u->M_52C040())
                    u->Repair_536CE0(t);
            }
            return;
        }
    }
}

// 0x58C3C0 — command 116: listed units (+0xC) act on target (+4) with +8.
MATCH_FUNC(0x58C3C0)
void C_vt62AAE0::Do116_58C3C0(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 0xc);
    T62AAE0XObj* t = FindX(PI(4));
    if (!t)
        return;
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o)
            o->Work_536E80(t, PC(8));
    }
}

// 0x58C420 — command 117 (unit order: 1 work, 2 move, 3 ?, 4 stance, 6
// garrison-ish): kind 6 needs at least one listed unit with 0x52C040 == 0;
// kind 5 with a target groups the units (0x665660) like 0x43B200 and orders
// each unit with slot +0x308; then every live unit (state 2) gets the
// per-kind action.
class T62AAE0XGroup {
public:
    VD10(a) VD10(b) VD10(c) virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual int Reset_94(int a);                     // +0x94
    char pad_04[0xc4 - 0x4];
    int id_c4;                    // +0xC4
    int field_c8;                 // +0xC8
    int count_d0_pad;             // +0xCC
    int count_d0;                 // +0xD0
    char pad_d4[0xe0 - 0xd4];
    int stamp_e0;                 // +0xE0
    void Add_46BCE0(int id, int a2);
    void Refresh_46CE10(int a);
    void GoNearest_46D390();
    void Order_46E6D0(int order, T62AAE0XObj* target, float x, float y, int a);
    void Link_46B1B0(int* ids, int n);
    void Remove_46BE70(int id);
};
#include "game/C_cluster_43EB70.hpp"   // T43EB70 unit-grouping helper, T6670AC
extern T43EB70 g_665660;          // unit grouping helper
extern T6670AC g_6670ac;
extern int g_669554;              // group order stamp
class T62AAE0XAct548220 { public: T62AAE0XAct548220(T62AAE0XObj* o, int a); char pad[0x48]; };
class T62AAE0XAct54C060 { public: T62AAE0XAct54C060(T62AAE0XObj* o, T62AAE0XObj* t, float x, float y, int a); char pad[0x4c]; };
class T62AAE0XAct544D80 { public: T62AAE0XAct544D80(T62AAE0XObj* o, int a); char pad[0x44]; };
// Remaining diff: register allocation from the top: the original keeps n in
// ebx up to the 0x43ECC0 call and starts the group loop counter there; ours
// spills n after the kind-6 check and hoists `i = 0` into ebx as a zero
// register (target = 0, count = 0, push 0), which reshuffles the rest; the
// per-kind switch below is shape-identical. Tried goto/flag/index forms of
// the kind-6 check, separate or shared loop vars, ids vs c+0x18 for the
// call, permute.py (no gain). W11: no `ids` local at all (c+0x18 in every
// loop) 297 -> 329. ralog: n splits into two webs (prio 22/14) below the
// kind-6 loop; the original keeps n in ebx through the Build call and only
// then zeroes ebx for i (ours: i/zero coalesced into ebx at `target = 0`).
#ifndef MATCHED_NATIVE
// logic-check 2026-12-16: imms 0/1 = codegen: the 5/0x6E argument (0x6E for state 0xF/1/0) is mov ecx,const + push ecx in ours, two push-immediate branches in the original
// 2026-12-17 big-WIP wave: 135 -> 117. The two ternary arguments of the
// default arm (self-or-0 for 0x49A6F0, 0x6E/5 for V308) are two full calls
// each in source: VC6 cross-jumps their common tails, leaving the original's
// `push esi / push 0` and `push 5 / push 0x6e` branch arms (that tail now
// matches). Left: the register story at the top (note above).
// W13: separate target decl/assign (71); guided baseline no gain.
WIP_FUNC(0x58C420)
void C_vt62AAE0::Do117_58C420(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 0x18);
    if (PB(8) == 6) {
        for (int k = 0; k < n; k++) {
            T62AAE0XObj* u = FindX(ids[k]);
            if (u && !u->M_52C040())
                goto go;
        }
        return;
    }
go:
    T62AAE0XObj* target = 0;
    if (PI(4) != -1)
        target = world_4x->Get_5EA420(PI(4));
    if (PB(8) == 5 && target) {
        g_6670ac.count = 0;
        g_665660.Build_43ECC0((int*)(c + 0x18), n, target, target->x_38, target->y_3c, 0);
        int i;
        for (i = 0; i < g_665660.groupCount_A8; i++) {
            int* gids = g_665660.Ids_43EC20(i);
            int gcnt = g_665660.Count_43EC00(i);
            if (gids == 0 || gcnt <= 0)
                continue;
            T62AAE0XGroup* g;
            int gid = world_4x->FindGroup_5EB290(gids, gcnt);
            if (gid != -1) {
                g = world_4x->Group_5EB0F0(gid);
                if (g == 0)
                    continue;
                if (g->count_d0 != gcnt)
                    g = world_4x->NewGroup_5EB120(1);
            } else
                g = world_4x->NewGroup_5EB120(1);
            if (g == 0)
                continue;
            if (g->Reset_94(1) == 1) {
                g->field_c8 = g_665660.field_00;
                for (int k = 0; k < gcnt; k++)
                    g->Add_46BCE0(gids[k], -1);
                g->Refresh_46CE10(0);
                g->GoNearest_46D390();
            }
            if (g_6670ac.count < 40) {
                g_6670ac.ids[g_6670ac.count] = g->id_c4;
                g_6670ac.count++;
            }
            g->stamp_e0 = g_669554;
            g->Order_46E6D0(0x2713, target, target->x_38, target->y_3c, 0);
        }
        for (i = 0; i < g_6670ac.count; i++) {
            T62AAE0XGroup* g = world_4x->Group_5EB0F0(g_6670ac.ids[i]);
            if (g)
                g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
        }
        g_669554++;
        for (int j = 0; j < g_665660.unitCount_04; j++) {
            T62AAE0XObj* u = world_4x->Get_5EA420(g_665660.Unit_43EBB0(j));
            if (u == 0)
                continue;
            if (u->group_78 != -1) {
                T62AAE0XGroup* g = world_4x->Group_5EB0F0(u->group_78);
                if (g)
                    g->Remove_46BE70(u->id_4);
            }
            u->V308(target, target->x_38, target->y_3c, target->z_40, 0, 3);
        }
    }
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (!o || o->state_48 != 2)
            continue;
        int busy = 0;
        if (o->type_8->kind_4 == 0x50) {
            short a, b, d;
            o->V36C(&a, &b, &d, 0, 0);
            if (a == 0x67 || a == 0x66 || a == 0x7b || a == 0x7c || a == 0x7d)
                busy = 1;
        }
        switch (PB(8)) {
        case 1: {
            if (busy)
                break;
            if (o->type_8->id_10 == 0x6d) {
                if (o->list_24 && o->list_24->count > 0) {
                    for (int k = o->list_24->count - 1; k >= 0; k--) {
                        if (!o->M_530460(o->list_24->items[k], -1.0f, -1.0f))
                            break;
                    }
                }
                if (o->list_24 && o->list_24->count > 0) {
                    for (int k = o->list_24->count - 1; k >= 0; k--) {
                        T62AAE0XObj* u = o->list_24->items[k];
                        u->VE4();
                        u->V70();
                    }
                }
            }
            T62AAE0XAct548220* act = new T62AAE0XAct548220(o, PI(0x14));
            if (act)
                o->V318(act);
            if ((o->b36 & 1) && g_6645c4X->map_149c)
                g_6645c4X->map_149c->TrackSelected_4DF6B0();
            break;
        }
        case 2: {
            if (busy)
                break;
            T62AAE0XAct54C060* act;
            if ((PF(0xc) <= 0.0f || PF(0x10) <= 0.0f) && !target)
                act = new T62AAE0XAct54C060(o, target, o->x_38, o->y_3c, PI(0x14));
            else
                act = new T62AAE0XAct54C060(o, target, PF(0xc), PF(0x10), PI(0x14));
            if (act)
                o->V318(act);
            if ((o->b36 & 1) && g_6645c4X->map_149c)
                g_6645c4X->map_149c->TrackSelected_4DF6B0();
            break;
        }
        case 3: {
            if ((busy || o->w4c == 4) && o->f44 >= 45.0f)
                break;
            T62AAE0XAct544D80* act = new T62AAE0XAct544D80(o, PI(0x14));
            if (act)
                o->V318(act);
            break;
        }
        case 4:
            o->DropCarriedAt_530E00(PB(9));
            break;
        case 6: {
            if (o->M_52C040())
                break;
            if (o->f44 <= 0.0f)
                break;
            short w = o->w4c;
            if (w != 0 && w != 1 && w != 2 && w != 3 && w != 0x10 && w != 0xf && w != 0x11)
                break;
            int a = -1;
            int b = -1;
            if (o->type_8->w16 == 0x15) {
                if (w == 9 || w == 0x11)
                    a = 0x2d;
            } else {
                switch (w) {
                case 2: case 3: case 0x38:
                    a = 0x6d; b = 0x248; break;
                case 1:
                    a = 0x6d; b = 0x232; break;
                case 0: case 0xf: case 0x10: case 0x11:
                    a = 0x6d; b = 0x44; break;
                }
            }
            T62AAE0XObj* r;
            if (o->V15C() == 1)
                r = o->owner_c->obs_78->NearestReachable_49A6F0(a, b, o->x_38, o->y_3c, 1, 2, o);
            else
                r = o->owner_c->obs_78->NearestReachable_49A6F0(a, b, o->x_38, o->y_3c, 1, 2, 0);
            if (r) {
                if (o->w4c == 0xf || o->w4c == 1 || o->w4c == 0)
                    o->V308(r, -1.0f, -1.0f, -1.0f, 0, 0x6e);
                else
                    o->V308(r, -1.0f, -1.0f, -1.0f, 0, 5);
            }
            break;
        }
        }
    }
}
#endif

// 0x58CB30 — command 118: player (+1) trade/tribute request, two shapes.
MATCH_FUNC(0x58CB30)
void C_vt62AAE0::Do118_58CB30(unsigned char* c)
{
    T62AAE0XWorld* w = world_4x;
    if (w->f198 == 0) {
        void* e = c + 0xe;
        if (PC(4) == 0)
            w->players_4c[PB(1)]->DiploMessage_5A4840(PB(2), PC(3), PC(5), PC(6), PC(7), PC(8), PC(9), PS(0xa), e);
        else
            w->players_4c[PB(1)]->M_5A4A60(PB(2), PC(3), PC(4), PS(0xa), e);
    }
}

// 0x58CBB0 — command 119: queue (+0xA > 0) or unqueue tech +8 at building +4.
MATCH_FUNC(0x58CBB0)
void C_vt62AAE0::Do119_58CBB0(unsigned char* c)
{
    T62AAE0XObj* o = world_4x->Get_5EA420(PI(4));
    if (!o)
        return;
    T62AAE0XTech* t = o->owner_c->techs_74[PS(8)];
    if (o->state_48 == 2 && t && t->on_5a && t->w180 == o->type_8->id_10) {
        if (PS(0xa) > 0)
            o->AddCarried_530AD0(PS(8), PS(0xa));
        else
            o->DropCarried_530CA0(PS(8), -PS(0xa));
    }
}

// 0x58CC30 — command 111: for each listed unit: a transport/building
// (kind 0x50) ejects the garrisoned units chosen by mode (+0xC: all, by
// player, by id, same type, other type, by class group) to (x, y); mode 3
// on a plain unit unloads object +0x10 next to it; otherwise the unit's
// owner queues an ungarrison order (slot +0x34, 0x2D1).
struct T62AAE0XCmd6F {            // 0x6F unit list order
    char kind; unsigned char count; char pad2[2];
    float x;                      // +0x04
    float y;                      // +0x08
    char mode;                    // +0x0C
    char padd[3];
    int target;                   // +0x10
    int ids[1];                   // +0x14
};
MATCH_FUNC(0x58CC30)
void C_vt62AAE0::Do111_58CC30(unsigned char* cc)
{
    T62AAE0XCmd6F* c = (T62AAE0XCmd6F*)cc;
    int n = c->count;
    int* ids = c->ids;
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (!o)
            continue;
        if (o->type_8->kind_4 == 0x50) {
            T62AAE0XType* tt = 0;
            if (c->mode == 4 || c->mode == 6) {
                T62AAE0XObj* t = world_4x->Get_5EA420(c->target);
                if (t)
                    tt = t->type_8;
            }
            if (!o->list_24)
                continue;
            int j = o->list_24->count - 1;
            while (j >= 0) {
                T62AAE0XObj* u = o->list_24->items[j--];
                if (!u)
                    continue;
                char m = c->mode;
                if (m == 0 || (m == 1 && u->owner_c->f9c == c->target) || (m == 3 && u->id_4 == c->target)
                    || (m == 5 && u->id_4 != c->target))
                    goto act;
                if (m == 4) {
                    if (u->owner_c == o->owner_c && tt
                        && (u->type_8->id_10 == tt->id_10 || (u->type_8->w16 == 4 && tt->w16 == 4)))
                        goto act;
                } else if (m == 6) {
                    if (u->owner_c != o->owner_c || !tt
                        || (u->type_8->id_10 != tt->id_10 && (u->type_8->w16 != 4 || tt->w16 != 4)))
                        goto act;
                } else if (m == 2) {
                    short k = u->type_8->w16;
                    switch (c->target) {
                    case 1:
                        if (k == 4 || k == 0x13)
                            goto act;
                        break;
                    case 6:
                        if (k == 0x12 || k == 0x2a || k == 0x2b)
                            goto act;
                        break;
                    case 2:
                        if (k == 0x32 || k == 6 || k == 0x2d || k == 0x2e || k == 0x38)
                            goto act;
                        break;
                    case 3:
                        if (k == 0xc || k == 0x2f || k == 0x24 || k == 0x39)
                            goto act;
                        break;
                    case 5:
                        if (k == 0 || k == 0x2c)
                            goto act;
                        break;
                    }
                }
                continue;
            act:
                o->M_530460(u, c->x, c->y);
                u->b184 = 0;
            }
        } else if (c->mode == 3) {
            T62AAE0XObj* t = world_4x->Get_5EA420(c->target);
            if (!t)
                continue;
            float x, y;
            if (o->M_52B9C0(-1, &x, &y, t->type_8, t, o->x_38, o->y_3c, o->type_8->f34 + o->type_8->f34,
                    o->type_8->f38 + o->type_8->f38)) {
                t->SetPos_52B820(o->x_38, o->y_3c, o->z_40);
                t->VE4();
                t->V38(x, y, o->z_40);
                t->b184 = 0;
            } else {
                g_6645c4X->Notify_40(0x85, o->owner_c->f9c, t->id_4, 0, 0);
            }
        } else {
            o->M_52C120();
            o->owner_c->V34(o->owner_c->f9c, o->id_4, 0x2d1, o->id_4, o->owner_c->f9c, c->x, c->y, 0, 1.0f, 1, 0, 0x64);
        }
    }
}

// 0x58CF80 — command 114: toggle the object's slot +0x2D8 state, report it
// (strings 0x2B/0x2C) and refresh the map when it is ours.
MATCH_FUNC(0x58CF80)
void C_vt62AAE0::Do114_58CF80(unsigned char* c)
{
    T62AAE0XObj* o = world_4x->Get_5EA420(PI(4));
    if (!o)
        return;
    o->V2DC(o->V2D8() == 0);
    int x, y;
    o->M_52C240(&x, &y);
    if (y > -3000) {
        if (o->V2D8())
            g_6645c4X->PlaySound_4222C0(0x2b, x, y);
        else
            g_6645c4X->PlaySound_4222C0(0x2c, x, y);
    }
    if ((o->b36 & 1) && o->owner_c->f9c == world_4x->player_94 && g_6645c4X->map_149c)
        g_6645c4X->map_149c->TrackSelected_4DF6B0();
}

// 0x58D040 — command 115: flare at an object (+4) or a point (+0x14/+0x18)
// for every flagged player (+8 + i).
struct T62AAE0XCmd73 {            // 0x73 flare
    char kind; char pad1[3];
    int id;                       // +0x04
    char on[0xc];                 // +0x08 per player
    float x;                      // +0x14
    float y;                      // +0x18
    unsigned char player;         // +0x1C
    unsigned char snd;            // +0x1D
};
MATCH_FUNC(0x58D040)
void C_vt62AAE0::Do115_58D040(unsigned char* cc)
{
    T62AAE0XCmd73* c = (T62AAE0XCmd73*)cc;
    T62AAE0XObj* o = 0;
    if (c->id != -1)
        o = world_4x->Get_5EA420(c->id);
    if ((short)c->player == world_4x->player_94)
        g_6645c4X->PlaySound_4222C0(0x18, 0, 0);
    for (int i = 1; i < world_4x->nplayers_48; i++) {
        if (c->on[i]) {
            T62AAE0XObj* r;
            if (o)
                r = world_4x->players_4c[i]->VA4(0x112, o->x_38, o->y_3c, o->z_40, 0);
            else
                r = world_4x->players_4c[i]->VA4(0x112, c->x, c->y, 0, 0);
            if (r && i == world_4x->player_94 && !g_664524->M_422DB0(c->snd)) {
                g_6645c4X->PlaySound_4222C0(0x11, 0, 0);
                T62AAE0XView* v = g_6645c4X->V30();
                if (v)
                    v->AddPing_5C3260(r, 1);
            }
        }
    }
}

// 0x58D160 — command 120: set the gather point (+4 target, +8, +0xC/+0x10
// x/y) of every listed building (+0x14 ids) that can train something.
MATCH_FUNC(0x58D160)
void C_vt62AAE0::Do120_58D160(unsigned char* c)
{
    void* buf;
    short cnt;
    int n = PB(1);
    int* ids = (int*)(c + 0x14);
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o) {
            int ok = 0;
            buf = 0;
            o->owner_c->List_59E910(&buf, &cnt, o->type_8->id_10);
            if (cnt > 0 || (o->type_8->b30 > 0 && o->type_8->b200))
                ok = 1;
            if (buf)
                sub_5F90B0(buf);
            if (ok) {
                o->f200 = PI(0xc);
                o->f204 = PI(0x10);
                o->f20c = PI(4);
                o->w210 = PS(8);
                if (PI(4) == -1 && PI(0xc) == (int)0xbf800000 && PI(0x10) == (int)0xbf800000)
                    o->f1fc = 0;
                else
                    o->f1fc = 1;
            }
        }
    }
}

// 0x58D270 — command 121: place (slot +0xA4, type 0xA2) or move (slot
// +0x38) the owner's marker object to the object's position.
MATCH_FUNC(0x58D270)
void C_vt62AAE0::Do121_58D270(unsigned char* c)
{
    T62AAE0XObj* o = world_4x->Get_5EA420(PI(4));
    if (!o)
        return;
    T62AAE0XPlayer* p = world_4x->players_4c[o->owner_c->f9c];
    if (p->f1bec == 0) {
        T62AAE0XObj* r = p->VA4(0xa2, o->x_38, o->y_3c, o->z_40, 0);
        if (r) {
            world_4x->players_4c[o->owner_c->f9c]->f1bec = r->id_4;
            world_4x->players_4c[o->owner_c->f9c]->f1bf0 = o->x_38;
            world_4x->players_4c[o->owner_c->f9c]->f1bf4 = o->y_3c;
            world_4x->players_4c[o->owner_c->f9c]->f1bf8 = o->z_40;
        }
    } else {
        T62AAE0XObj* r = world_4x->Get_5EA420(p->f1bec);
        if (r) {
            r->V38(o->x_38, o->y_3c, o->z_40);
            world_4x->players_4c[o->owner_c->f9c]->f1bf0 = o->x_38;
            world_4x->players_4c[o->owner_c->f9c]->f1bf4 = o->y_3c;
            world_4x->players_4c[o->owner_c->f9c]->f1bf8 = o->z_40;
        }
    }
}

// 0x58D3C0 — command 122.
MATCH_FUNC(0x58D3C0)
void C_vt62AAE0::Do122_58D3C0(unsigned char* c)
{
    T62AAE0XPlayer* p = world_4x->players_4c[PB(1)];
    if (p) {
        Target_43E480(PI(4), -1, -1.0f, -1.0f);
        p->Sell_5A4B70(PC(2));
    }
}

// 0x58D400 — command 123.
MATCH_FUNC(0x58D400)
void C_vt62AAE0::Do123_58D400(unsigned char* c)
{
    T62AAE0XPlayer* p = world_4x->players_4c[PB(1)];
    if (p) {
        Target_43E480(PI(4), -1, -1.0f, -1.0f);
        p->Buy_5A4C50(PC(2));
    }
}

// 0x58D440 — command 124: the object's owner runs 0x5A5840.
MATCH_FUNC(0x58D440)
void C_vt62AAE0::Do124_58D440(unsigned char* c)
{
    T62AAE0XObj* o = FindX(PI(4));
    if (o)
        o->owner_c->M_5A5840(PI(8), o);
}

// 0x58D470 — command 125: listed units (+0xC) get value +4 via 0x537CD0.
MATCH_FUNC(0x58D470)
void C_vt62AAE0::Do125_58D470(unsigned char* c)
{
    int n = PB(1);
    int* ids = (int*)(c + 0xc);
    if (!world_4x->players_4c[PB(2)] || PS(4) == -1)
        return;
    for (int i = 0; i < n; i++) {
        T62AAE0XObj* o = FindX(ids[i]);
        if (o) {
            o->M_52C120();
            o->M_537CD0(PS(4));
        }
    }
}

// 0x58D4E0 — command 126: a gate (class 0x2B, state 2) is swapped for its
// open/closed counterpart: find a free spot beside it for gaia tech 0x11D
// (four sides, slot +0x24 check), create the mapped type there (slot +0xA4
// of player 0) and retype the gate through slot +0x5C.
class T62AAE0XGTech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual char Can_24(T62AAE0XPlayer* p, float x, float y, int a, int b, char c, int d, int e, int f, int g, int h, int i);
    char pad_04[0x34 - 4];
    float f34;                    // +0x34
    float f38;                    // +0x38
};
class T62AAE0XGObj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58();
    virtual void V5C(T62AAE0XTech* t);               // +0x5C
};
// Remaining diff: two x87 schedule spots (pos-2 `fadd T->f38` issued two
// pushes early; pos-3 `type->f34 + T->f34` loads T first). Tried sum /
// split / temp / double-cast / inline-assign-in-args forms and
// Scripts/permute.py (climb + pragmas): no exact form.
// w8: pos-3 order is the tree-reshape key (operand order invariant to source
// order, accessor, parens, += chain); pos-2 parens/one-expression: no change.
// WIP: 40 instructions differ (was 42; permute: field pointer typePtr = &o->type_8 for the f34/f38 reads). Left: x87 operand order fixed by C2 operand-ordering key.
WIP_FUNC(0x58D4E0)
void C_vt62AAE0::Do126_58D4E0(unsigned char* c)
{
    T62AAE0XObj* o = FindX(PI(4));
    if (!o || o->type_8->w16 != 0x2b || o->state_48 != 2)
        return;
    float x = o->x_38 - o->type_8->f34 - ((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->f34 - 0.01f;
    float y = o->y_3c;
    if (((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->Can_24(world_4x->players_4c[0], x, y, 0, 1, 0, 0, 0, 0, 1, 0, 0)) {
        T62AAE0XType** typePtr = &o->type_8;
        x = o->x_38;
        y = (*typePtr)->f38; y += ((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->f38; y += o->y_3c;
        if (((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->Can_24(world_4x->players_4c[0], x, y, 0, 1, 0, 0, 0, 0, 1, 0, 0)) {
            x = (*typePtr)->f34 + ((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->f34 + o->x_38;
            y = o->y_3c;
            if (((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->Can_24(world_4x->players_4c[0], x, y, 0, 1, 0, 0, 0, 0, 1, 0, 0)) {
                x = o->x_38;
                y = o->y_3c - (*typePtr)->f38 - ((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->f38 - 0.01f;
                if (((T62AAE0XGTech*)world_4x->players_4c[0]->techs_74[0x11d])->Can_24(world_4x->players_4c[0], x, y, 0, 1, 0, 0, 0, 0, 1, 0, 0)) {
                    x = o->x_38;
                    y = o->y_3c;
                }
            }
        }
    }
    switch (o->type_8->id_10) {
    case 0x11e: world_4x->players_4c[0]->VA4(0x11d, x, y, o->z_40, 0); break;
    case 0x12c: world_4x->players_4c[0]->VA4(0x11f, x, y, o->z_40, 0); break;
    case 0x12d: world_4x->players_4c[0]->VA4(0x120, x, y, o->z_40, 0); break;
    case 0x12e: world_4x->players_4c[0]->VA4(0x121, x, y, o->z_40, 0); break;
    case 0x12f: world_4x->players_4c[0]->VA4(0x122, x, y, o->z_40, 0); break;
    case 0x130: world_4x->players_4c[0]->VA4(0x124, x, y, o->z_40, 0); break;
    case 0x131: world_4x->players_4c[0]->VA4(0x126, x, y, o->z_40, 0); break;
    case 0x132: world_4x->players_4c[0]->VA4(0x127, x, y, o->z_40, 0); break;
    case 0x133: world_4x->players_4c[0]->VA4(0x128, x, y, o->z_40, 0); break;
    case 0x134: world_4x->players_4c[0]->VA4(0x129, x, y, o->z_40, 0); break;
    case 0x135: world_4x->players_4c[0]->VA4(0x12a, x, y, o->z_40, 0); break;
    }
    ((T62AAE0XGObj*)o)->V5C(o->owner_c->techs_74[0x7d]);
}

// 0x58D850 — command 127: the object's owner runs 0x5A38C0
// (flag set) or 0x5A3C10; refresh the map view if the object is visible.
MATCH_FUNC(0x58D850)
void C_vt62AAE0::Do127_58D850(unsigned char* c)
{
    T62AAE0XObj* o = FindX(PI(4));
    if (!o)
        return;
    if (PC(8))
        o->owner_c->TownBell_5A38C0(o->id_4);
    else
        o->owner_c->AllClear_5A3C10(o->id_4);
    if ((o->b36 & 1) && g_6645c4X->map_149c)
        g_6645c4X->map_149c->TrackSelected_4DF6B0();
}

// 0x58D8B0 — command 128: the object's owner runs 0x5A3E70 on it.
MATCH_FUNC(0x58D8B0)
void C_vt62AAE0::Do128_58D8B0(unsigned char* c)
{
    T62AAE0XObj* o = FindX(PI(4));
    if (o)
        o->owner_c->Unload_5A3E70(o);
}

extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);

// 0x58D8D0 — command 0x64 (player, object id, a, b); on submit charge the
// player's costs and flag the object (+0x220).
MATCH_FUNC(0x58D8D0)
void C_vt62AAE0::Send100_58D8D0(int player, int id, int a, int b)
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

extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);

// Outgoing packet views (kind byte at +0).
struct T62AAE0XC65 {              // 0x65, 0x10 bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    unsigned char player;         // +0x08
    char pad9;
    short a;                      // +0x0A
    int b;                        // +0x0C
};
struct T62AAE0XC66 {              // 0x66, 0x18 + 4*n bytes
    char kind;
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    char pad3;
    int b;                        // +0x04
    int c;                        // +0x08
    short a;                      // +0x0C
    short pade;
    int f10;                      // +0x10
    char d;                       // +0x14
    char pad15[3];
    int ids[1];                   // +0x18
};
struct T62AAE0XC67 {              // 0x67, 0x10 bytes
    char kind; char sub;
    short a;                      // +0x02
    short b;                      // +0x04
    short pad6;
    int f8;                       // +0x08
    short c;                      // +0x0C
    short pade;
};
struct T62AAE0XC67F {             // 0x67 sub 0: float at +0x08
    char kind; char sub;
    short a; short b; short pad6;
    float f8;
    short c; short pade;
};
struct T62AAE0XC6A {              // 0x6A, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    int player;                   // +0x08
};
struct T62AAE0XC6B {              // 0x6B, 0x0C + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int b;                        // +0x08
    int ids[1];                   // +0x0C
};
struct T62AAE0XC6D {              // 0x6D / 0x6E, 0x08 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int ids[1];                   // +0x08
};
struct T62AAE0XC74 {              // 0x74, 0x0C + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    char c;                       // +0x08
    char pad9[3];
    int ids[1];                   // +0x0C
};

// 0x58D950 — command 0x65 for object o (its owner pays a, flag +0x220).
MATCH_FUNC(0x58D950)
void C_vt62AAE0::Send101_58D950(T62AAE0XObj* o, int a)
{
    if (!o)
        return;
    T62AAE0XC65* p = (T62AAE0XC65*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->id = o->id_4;
    p->player = (unsigned char)o->owner_c->f9c;
    p->kind = 0x65;
    p->a = (short)a;
    p->b = -1;
    if (Submit_43D4A0(p, 0x10, o->owner_c->f9c)) {
        o->owner_c->AddCosts_5A3780(a, 1);
        o->f220 = 1;
    }
}

// 0x58D9D0 — command 0x65 (player, object id, a, b).
MATCH_FUNC(0x58D9D0)
void C_vt62AAE0::Send101_58D9D0(int player, int id, int a, int b)
{
    if (id < 0)
        return;
    T62AAE0XC65* p = (T62AAE0XC65*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->b = b;
    p->id = id;
    p->player = (char)player;
    p->kind = 0x65;
    p->a = (short)a;
    if (Submit_43D4A0(p, 0x10, player)) {
        world_4x->players_4c[player]->AddCosts_5A3780(a, 1);
        T62AAE0XObj* o = world_4x->Get_5EA420(id);
        if (o)
            o->f220 = 1;
    }
}

// 0x58DA50 — command 0x66 for n objects.
MATCH_FUNC(0x58DA50)
void C_vt62AAE0::Send102_58DA50(T62AAE0XObj** objs, short n, int a, int b, int c, char d)
{
    if (!objs || n < 1)
        return;
    int size = n * 4 + 0x18;
    T62AAE0XC66* p = (T62AAE0XC66*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->kind = 0x66;
    p->count = (unsigned char)n;
    p->player = objs[0] ? objs[0]->owner_c->f9c : -1;
    p->b = b;
    p->a = (short)a;
    p->c = c;
    p->f10 = -1;
    p->d = d;
    if (Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0) && objs[0])
        objs[0]->owner_c->AddCosts_5A3780(a, 0);
}

// 0x58DB40 — command 0x66 carrying count object ids.
MATCH_FUNC(0x58DB40)
void C_vt62AAE0::Send102_58DB40(int player, int* ids, int count, int a4, int a5, int a6, int a7)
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

struct T62AAE0XC69 {              // 0x69, 0x10 + 4*n bytes
    char kind;
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    unsigned char b;              // +0x03
    unsigned char c;              // +0x04
    unsigned char d;              // +0x05
    unsigned char e;              // +0x06
    char pad7;
    short a;                      // +0x08
    short pada;
    int f;                        // +0x0C
    int ids[1];                   // +0x10
};

// 0x58DBF0 — command 0x69 for n objects; b..e clamped to 0..255.
MATCH_FUNC(0x58DBF0)
void C_vt62AAE0::Send105_58DBF0(T62AAE0XObj** objs, short n, short a, int b, int c, int d, int e)
{
    if (!objs || n < 1)
        return;
    int size = n * 4 + 0x10;
    T62AAE0XC69* p = (T62AAE0XC69*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    if (b < 0)
        b = 0;
    if (c < 0)
        c = 0;
    if (d < 0)
        d = 0;
    if (e < 0)
        e = 0;
    if (b > 0xff)
        b = 0xff;
    if (c > 0xff)
        c = 0xff;
    if (d > 0xff)
        d = 0xff;
    if (e > 0xff)
        e = 0xff;
    p->kind = 0x69;
    p->count = (unsigned char)n;
    p->player = objs[0] ? objs[0]->owner_c->f9c : -1;
    p->a = a;
    p->b = (unsigned char)b;
    p->c = (unsigned char)c;
    p->d = (unsigned char)d;
    p->e = (unsigned char)e;
    p->f = -1;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

// 0x58DD40 — command 0x69 from raw ids for player; b..e clamped to 0..255.
MATCH_FUNC(0x58DD40)
void C_vt62AAE0::Send105_58DD40(int player, int* ids, int n, short a, int b, int c, int d, int e, int f)
{
    if (!ids || n < 1)
        return;
    int size = n * 4 + 0x10;
    T62AAE0XC69* p = (T62AAE0XC69*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = ids[i];
    if (b < 0)
        b = 0;
    if (c < 0)
        c = 0;
    if (d < 0)
        d = 0;
    if (e < 0)
        e = 0;
    if (b > 0xff)
        b = 0xff;
    if (c > 0xff)
        c = 0xff;
    if (d > 0xff)
        d = 0xff;
    if (e > 0xff)
        e = 0xff;
    p->kind = 0x69;
    p->count = (unsigned char)n;
    p->player = (unsigned char)player;
    p->a = a;
    p->b = (unsigned char)b;
    p->c = (unsigned char)c;
    p->d = (unsigned char)d;
    p->e = (unsigned char)e;
    p->f = f;
    Submit_43D4A0(p, size, player);
}

// 0x58DE30 — command 0x67 sub-kind 5 (skipped while world +0x198 is set).
MATCH_FUNC(0x58DE30)
void C_vt62AAE0::Send103Sub5_58DE30(short a, unsigned char b)
{
    if (world_4x->f198)
        return;
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->f8 = 0;
    p->a = a;
    p->b = b;
    p->kind = 0x67;
    p->sub = 5;
    Submit_43D4A0(p, 0x10, a);
}

// 0x58DE90 — command 0x67 sub-kind 0 (skipped while world +0x198 is set).
MATCH_FUNC(0x58DE90)
void C_vt62AAE0::SendStance_58DE90(short a, short b, short c)
{
    if (world_4x->f198)
        return;
    T62AAE0XC67F* p = (T62AAE0XC67F*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->a = a;
    p->b = b;
    p->f8 = (float)c;
    p->c = c;
    p->kind = 0x67;
    p->sub = 0;
    Submit_43D4A0(p, 0x10, a);
}

// 0x58DF00 — command 0x67 sub-kind 9.
MATCH_FUNC(0x58DF00)
void C_vt62AAE0::Send103Sub9_58DF00(short a, unsigned char b)
{
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->a = a;
    p->b = b;
    p->f8 = 0;
    p->c = 0;
    p->kind = 0x67;
    p->sub = 9;
    Submit_43D4A0(p, 0x10, a);
}

// 0x58DF50 — command 0x67 sub-kind 1.
MATCH_FUNC(0x58DF50)
void C_vt62AAE0::SendSpeed_58DF50(int a)
{
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->f8 = a;
    p->kind = 0x67;
    p->sub = 1;
    Submit_43D4A0(p, 0x10, 0);
}

// 0x58DF90 — command 0x67 sub-kind 4 for a.
MATCH_FUNC(0x58DF90)
void C_vt62AAE0::Send103Sub4_58DF90(short a)
{
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->a = a;
    p->kind = 0x67;
    p->sub = 4;
    Submit_43D4A0(p, 0x10, 0);
}

// 0x58DFD0 — command 0x67 sub-kind 0x0A for player a; once sent, the
// player's 0x5A3760(3, 0x62AADC).
MATCH_FUNC(0x58DFD0)
void C_vt62AAE0::Send103Sub10_58DFD0(short a)
{
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->kind = 0x67;
    p->a = a;
    p->sub = 0xa;
#ifndef MATCHED_NATIVE
    if (Submit_43D4A0(p, 0x10, a))
        world_4x->players_4c[a]->Add_5A3760(3, g_62aadc);
#else
    Submit_43D4A0(p, 0x10, a);
#endif
}

// 0x58E030 — command 0x67 sub-kind 0x0B.
MATCH_FUNC(0x58E030)
void C_vt62AAE0::SendAISettings_58E030(short a, unsigned char b, short c)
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

// 0x58E080 — command 0x6A for object o.
MATCH_FUNC(0x58E080)
void C_vt62AAE0::Send106_58E080(T62AAE0XObj* o)
{
    T62AAE0XC6A* p = (T62AAE0XC6A*)sub_5F8FF0(1, 0xc);
    if (!p)
        return;
    p->kind = 0x6a;
    p->id = o->id_4;
    p->player = o->owner_c->f9c;
    Submit_43D4A0(p, 0xc, o ? o->owner_c->f9c : 0);
}

// 0x58E0E0 — command 0x6B for n objects.
MATCH_FUNC(0x58E0E0)
void C_vt62AAE0::Send107_58E0E0(T62AAE0XObj** objs, short n, int a, int b)
{
    if (!objs || n < 1)
        return;
    int size = n * 4 + 0xc;
    T62AAE0XC6B* p = (T62AAE0XC6B*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->kind = 0x6b;
    p->count = (unsigned char)n;
    p->a = a;
    p->b = b;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

// 0x58E1A0 — command 0x67 sub-kind 6.
MATCH_FUNC(0x58E1A0)
void C_vt62AAE0::Send103Sub6_58E1A0(short a, short b)
{
    T62AAE0XC67* p = (T62AAE0XC67*)sub_5F8FF0(1, 0x10);
    if (!p)
        return;
    p->a = a;
    p->b = b;
    p->kind = 0x67;
    p->sub = 6;
    Submit_43D4A0(p, 0x10, a);
}

struct T62AAE0XC6C {              // 0x6C, 0x0C bytes
    char kind;
    unsigned char a;              // +0x01 player
    unsigned char b;              // +0x02
    unsigned char c;              // +0x03
    int d;                        // +0x04
    int e;                        // +0x08
};
// 0x58E1E0 — command 0x6C for player a (no allocation check).
MATCH_FUNC(0x58E1E0)
void C_vt62AAE0::SendTribute_58E1E0(int a, unsigned char b, unsigned char c, int d, int e)
{
    T62AAE0XC6C* p = (T62AAE0XC6C*)sub_5F8FF0(1, 0xc);
    p->a = a;
    p->b = b;
    p->c = c;
    p->d = d;
    p->kind = 0x6c;
    p->e = e;
    Submit_43D4A0(p, 0xc, a);
}

// 0x58E230 — command 0x6D for n objects.
MATCH_FUNC(0x58E230)
void C_vt62AAE0::Send109_58E230(T62AAE0XObj** objs, short n, int a)
{
    if (!objs || n < 1)
        return;
    int size = n * 4 + 8;
    T62AAE0XC6D* p = (T62AAE0XC6D*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->kind = 0x6d;
    p->count = (unsigned char)n;
    p->a = a;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

// 0x58E2E0 — command 0x6D with one id.
MATCH_FUNC(0x58E2E0)
void C_vt62AAE0::Send109_58E2E0(int a, int player, int b)
{
    T62AAE0XC6D* p = (T62AAE0XC6D*)sub_5F8FF0(1, 0xc);
    int* dst = p->ids;
    if (!p || !dst)
        return;
    dst[0] = a;
    p->a = b;
    p->kind = 0x6d;
    p->count = 1;
    Submit_43D4A0(p, 0xc, player);
}

// 0x58E330 — command 0x6E: n objects and target o.
MATCH_FUNC(0x58E330)
void C_vt62AAE0::Send110_58E330(T62AAE0XObj** objs, short n, T62AAE0XObj* o)
{
    int size = n * 4 + 8;
    if (!objs || n < 1)
        return;
    T62AAE0XC6D* p = (T62AAE0XC6D*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->a = o->id_4;
    p->kind = 0x6e;
    p->count = (unsigned char)n;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

// 0x58E3E0 — command 0x74: n objects, target o and a flag byte.
MATCH_FUNC(0x58E3E0)
void C_vt62AAE0::Send116_58E3E0(T62AAE0XObj** objs, short n, T62AAE0XObj* o, char c)
{
    int size = n * 4 + 0xc;
    if (!objs || n < 1)
        return;
    T62AAE0XC74* p = (T62AAE0XC74*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->id = o->id_4;
    p->kind = 0x74;
    p->count = (unsigned char)n;
    p->c = c;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

struct T62AAE0XC75 {              // 0x75, 0x18 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    char a;                       // +0x08
    char b;                       // +0x09
    char pada[2];
    int c;                        // +0x0C
    int d;                        // +0x10
    int e;                        // +0x14
    int ids[1];                   // +0x18
};
// 0x58E4A0 — command 0x75: n objects, two flag bytes, target o (or -1) and
// three ints.
MATCH_FUNC(0x58E4A0)
void C_vt62AAE0::SendUnitOrder_58E4A0(T62AAE0XObj** objs, short n, char a, char b, T62AAE0XObj* o, int c, int d, int e)
{
    int size = n * 4 + 0x18;
    if (!objs || n < 1)
        return;
    T62AAE0XC75* p = (T62AAE0XC75*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->kind = 0x75;
    p->a = a;
    p->count = (unsigned char)n;
    p->id = !o ? -1 : o->id_4;
    p->b = b;
    p->c = c;
    p->d = d;
    p->e = e;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

struct T62AAE0XC77 {              // 0x77, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    short a;                      // +0x08
    short b;                      // +0x0A
};
// 0x58E590 — command 0x77 for object o with two shorts.
MATCH_FUNC(0x58E590)
void C_vt62AAE0::M_58E590(T62AAE0XObj* o, short a, short b)
{
    T62AAE0XC77* p = (T62AAE0XC77*)sub_5F8FF0(1, 0xc);
    if (!p)
        return;
    p->kind = 0x77;
    p->id = o->id_4;
    p->a = a;
    p->b = b;
    Submit_43D4A0(p, 0xc, o->owner_c->f9c);
}

struct T62AAE0XC6F {              // 0x6F, 0x14 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int b;                        // +0x08
    char c;                       // +0x0C
    char padd[3];
    int d;                        // +0x10
    int ids[1];                   // +0x14
};
// 0x58E5E0 — command 0x6F: n objects, two ints, a byte and an int.
MATCH_FUNC(0x58E5E0)
void C_vt62AAE0::Send111_58E5E0(T62AAE0XObj** objs, short n, int a, int b, char c, int d)
{
    if (!objs || n < 1)
        return;
    int size = n * 4 + 0x14;
    T62AAE0XC6F* p = (T62AAE0XC6F*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->a = a;
    p->b = b;
    p->kind = 0x6f;
    p->count = (unsigned char)n;
    p->c = c;
    p->d = d;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

struct T62AAE0XC72 {              // 0x72 / 0x79 / 0x7E / 0x80, 0x08 bytes
    char kind; char pad1[3];
    int id;                       // +0x04
};
// 0x58E6A0 — command 0x72 for object id (sent as its owner, or player 0).
MATCH_FUNC(0x58E6A0)
void C_vt62AAE0::Send114_58E6A0(int id)
{
    T62AAE0XC72* p = (T62AAE0XC72*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->kind = 0x72;
    p->id = id;
    T62AAE0XObj* o = world_4x->Get_5EA420(id);
    Submit_43D4A0(p, 8, o ? o->owner_c->f9c : 0);
}

// 0x58E700 — command 0x73: flare at object id / (x, y) for every player
// slot (1..8) whose 0x422210 index is set and 0x664524 flags.
// The flag clear is a plain byte loop sharing i with the scan (memset gave
// `lea eax,[esi+9]` and swapped the id/this and i/k registers).
MATCH_FUNC(0x58E700)
void C_vt62AAE0::Send115_58E700(unsigned char player, unsigned char snd, int id, float x, float y)
{
    T62AAE0XCmd73* p = (T62AAE0XCmd73*)sub_5F8FF0(1, 0x20);
    if (!p)
        return;
    p->x = x;
    p->y = y;
    p->kind = 0x73;
    p->id = id;
    p->player = player;
    p->snd = snd;
    int i;
    for (i = 1; i < 9; i++)
        p->on[i] = 0;
    for (i = 1; i < 9; i++) {
        int k = g_6645c4X->M_422210(i);
        if (k > 0 && g_664524->GetChatTo_422D70(i))
            p->on[k] = 1;
    }
    T62AAE0XObj* o = world_4x->Get_5EA420(id);
    Submit_43D4A0(p, 0x20, o ? o->owner_c->f9c : 0);
}

struct T62AAE0XC78 {              // 0x78, 0x14 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    short type;                   // +0x08 target's type id
    short pada;
    int a;                        // +0x0C
    int b;                        // +0x10
    int ids[1];                   // +0x14
};
// 0x58E7D0 — command 0x78: n objects and target id (with its type id).
MATCH_FUNC(0x58E7D0)
void C_vt62AAE0::Send120_58E7D0(T62AAE0XObj** objs, short n, int id, int a, int b)
{
    int size = n * 4 + 0x14;
    if (!objs || n < 1)
        return;
    T62AAE0XC78* p = (T62AAE0XC78*)sub_5F8FF0(1, size);
    int* dst = p->ids;
    if (!p)
        return;
    for (int i = 0; i < n; i++) {
        if (objs[i])
            dst[i] = objs[i]->id_4;
        else
            dst[i] = -1;
    }
    p->kind = 0x78;
    p->count = (unsigned char)n;
    p->id = id;
    p->a = a;
    p->b = b;
    T62AAE0XObj* o = world_4x->Get_5EA420(id);
    if (o)
        p->type = o->type_8->id_10;
    else
        p->type = -1;
    Submit_43D4A0(p, size, objs[0] ? objs[0]->owner_c->f9c : 0);
}

// 0x58E8B0 — command 0x79 for object id (sent as its owner, or player 0).
MATCH_FUNC(0x58E8B0)
void C_vt62AAE0::Send121_58E8B0(int id)
{
    T62AAE0XC72* p = (T62AAE0XC72*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->kind = 0x79;
    p->id = id;
    T62AAE0XObj* o = world_4x->Get_5EA420(id);
    Submit_43D4A0(p, 8, o ? o->owner_c->f9c : 0);
}

struct T62AAE0XC7A {              // 0x7A / 0x7B, 0x08 bytes
    char kind;
    unsigned char a;              // +0x01 player
    unsigned char b;              // +0x02
    char pad3;
    int c;                        // +0x04
};
// 0x58E910 — command 0x7A for player a.
MATCH_FUNC(0x58E910)
void C_vt62AAE0::Send122_58E910(unsigned char a, unsigned char b, int c)
{
    T62AAE0XC7A* p = (T62AAE0XC7A*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->a = a;
    p->b = b;
    p->kind = 0x7a;
    p->c = c;
    Submit_43D4A0(p, 8, a);
}

// 0x58E950 — command 0x7B for player a.
MATCH_FUNC(0x58E950)
void C_vt62AAE0::Send123_58E950(unsigned char a, unsigned char b, int c)
{
    T62AAE0XC7A* p = (T62AAE0XC7A*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->a = a;
    p->b = b;
    p->kind = 0x7b;
    p->c = c;
    Submit_43D4A0(p, 8, a);
}

// 0x58E990 — command 0x7E for object o.
MATCH_FUNC(0x58E990)
void C_vt62AAE0::M_58E990(T62AAE0XObj* o)
{
    if (!o)
        return;
    T62AAE0XC72* p = (T62AAE0XC72*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->kind = 0x7e;
    p->id = o->id_4;
    Submit_43D4A0(p, 8, o->owner_c->f9c);
}

struct T62AAE0XC7F {              // 0x7F, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    char c;                       // +0x08
    char pad9[3];
};
// 0x58E9D0 — command 0x7F for object o with a byte.
MATCH_FUNC(0x58E9D0)
void C_vt62AAE0::Send127_58E9D0(T62AAE0XObj* o, char c)
{
    if (!o)
        return;
    T62AAE0XC7F* p = (T62AAE0XC7F*)sub_5F8FF0(1, 0xc);
    if (!p)
        return;
    p->kind = 0x7f;
    p->id = o->id_4;
    p->c = c;
    Submit_43D4A0(p, 0xc, o->owner_c->f9c);
}

// 0x58EA20 — command 0x80 for object o.
MATCH_FUNC(0x58EA20)
void C_vt62AAE0::Send128_58EA20(T62AAE0XObj* o)
{
    if (!o)
        return;
    T62AAE0XC72* p = (T62AAE0XC72*)sub_5F8FF0(1, 8);
    if (!p)
        return;
    p->kind = 0x80;
    p->id = o->id_4;
    Submit_43D4A0(p, 8, o->owner_c->f9c);
}
