#include "C_vt61D890.hpp"
#include "ui/C_cluster_494560.hpp"   // TPtList_4A6E60

// Family at 0x412BE0: a pair of "active" fields at +0x28/+0x30 with a saved
// copy at +0x50/+0x54. Each setter first snapshots the active value into the
// saved slot, then stores the new value.

// ---- 0x412C30: unit-AI update(time) (slot of UnitAIModule; S412C30AI is a view of
// this). The catalog cuts it at 0x412D99 (361 bytes); the real body runs to
// 0x4132B7 plus two switch tables (0x4132B8/0x4132D8).
extern int g_6642E0;
extern int g_6642E4;
extern int g_6642E8;
extern int g_6642EC;

void* __cdecl sub_5F8F60(int);
extern void __cdecl sub_5F90B0(void* p);

struct S412C30E24 { char pad[0x24]; };
struct S412C30E18 { char pad[0x18]; };
struct S412C30List {
    int* data;    // +0
    int count;    // +4
    int limit;    // +8
    int cap;      // +C
    int& At(int i)
    {
        int n = i + 1;
        if (i > cap - 1) {
            int nc;
            if (n < cap) nc = n;
            else nc = (cap + 32 > n) ? cap + 32 : n;
            int* p = (int*)sub_5F8F60(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
                sub_5F90B0(data);
                data = p;
                cap = nc;
            }
        }
        return data[i];
    }
    void Remove(int v)
    {
        int i;
        for (i = 0; i < cap; i++)
            if (data[i] == v) break;
        if (i < cap) {
            for (; i < cap - 1; i++)
                data[i] = data[i + 1];
            count--;
            if (count < 0) count = 0;
        }
    }
};
class S412C30Grp { public: int F_46E810(int a); int F_46E890(); char pad_00[0xf4]; int field_f4; char pad_f8[0x244]; int field_33c; };
class S412C30Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: S412C30World, S417A40World, S418930List, T662World
#include "ui/C_vt622368.hpp"   // folded: S412C30Player, T662Player, T53F670Player, Info62A1AC, Owner568DA0
#include "ui/C_vt620E50.hpp"   // folded: M61C524, S412C30Master
class S412C30AIx { public: int F_412C00(); };
class S412C30Obj {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014();
    virtual void u_018(); virtual void u_01C(); virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C();
    virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C(); virtual void u_040(); virtual void u_044();
    virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074();
    virtual void u_078(); virtual float V_7C(int a1, int a2, float f); virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C();
    virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C(); virtual void u_0A0(); virtual void u_0A4();
    virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4();
    virtual void u_0D8(); virtual void u_0DC(); virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC();
    virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC(); virtual void u_100(); virtual char V_104();
    virtual void V_108(int f); virtual float V_10C(S412C30Obj* o, RGE_Player* owner, S412C30Obj* o2); virtual void u_110(); virtual void u_114(); virtual void u_118(); virtual void u_11C();
    virtual void u_120(); virtual void u_124(); virtual float V_128(); virtual void u_12C(); virtual void u_130(); virtual void u_134();
    virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C();
    virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164();
    virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C();
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194();
    virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC();
    virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC(); virtual void u_1C0(); virtual void u_1C4();
    virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual unsigned char V_1E0();
    S412C30AIx* Act_52BDA0();
    float Dist_52B460(S412C30Obj* o);
    int id_04;                       // +0x04
    RGE_Master_Combat_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x20];
    float r_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[5];
    unsigned char class_4e;          // +0x4e
    char pad_4f[0x29];
    int group_78;                    // +0x78
};

// local view kept: second layout of UnitAIModule (unit view S412C30Obj, not reconciled with S413Obj); used by WIP 0x412C30.
class S412C30AI {
public:
    virtual void a_000(); virtual void a_004(); virtual void a_008(); virtual void a_00C(); virtual void a_010(); virtual void a_014();
    virtual void a_018(); virtual void a_01C(); virtual void V_20(float x, float y, int f); virtual void a_024(); virtual void a_028(); virtual int V_2C(int o);
    virtual void a_030(); virtual void a_034(); virtual void a_038(); virtual void a_03C(); virtual void a_040(); virtual void a_044();
    virtual void a_048(); virtual void a_04C(); virtual void a_050(); virtual void V_54(int a); virtual void a_058(); virtual void a_05C();
    virtual void a_060(); virtual void a_064(); virtual void a_068(); virtual void a_06C(); virtual void a_070(); virtual void a_074();
    virtual void a_078(); virtual void a_07C(); virtual void a_080(); virtual void a_084(); virtual void a_088(); virtual int V_8C(float x, float y, float z, float r, int a, int b);
    virtual void a_090(); virtual void a_094(); virtual void a_098(); virtual void a_09C(); virtual void a_0A0(); virtual void a_0A4();
    virtual void a_0A8(); virtual void a_0AC(); virtual void a_0B0(); virtual void a_0B4(); virtual void a_0B8(); virtual void a_0BC();
    virtual void a_0C0(); virtual void a_0C4(); virtual void a_0C8(); virtual void a_0CC(); virtual int V_D0(struct S412C30E24* e, int i); virtual int V_D4(struct S412C30E18* e, unsigned long t);
    virtual int V_D8(int a); virtual void V_DC();
    int Update_412C30(unsigned long time);
    void F_416D20();
    void F_416EE0();
    void F_419190();
    void F_419700(unsigned long t);
    S412C30Obj* Lookup_419790(int id);

    S412C30Obj* unit_04;             // +0x04
    char pad_08[8];
    int num_10;                      // +0x10
    char pad_14[4];
    S412C30E24* list_18;             // +0x18
    int num_1c;                      // +0x1c
    char pad_20[4];
    S412C30E18* list_24;             // +0x24
    int order_28;                    // +0x28
    int field_2c;                    // +0x2c
    int field_30;                    // +0x30
    int target_34;                   // +0x34
    char pad_38[4];
    float tx_3c, ty_40, tz_44;       // +0x3c
    char pad_48[8];
    int field_50;                    // +0x50
    char pad_54[0x48];
    S412C30List ids_9c;              // +0x9c
    char pad_ac[0x88];
    unsigned long t_134;             // +0x134
    unsigned long t_138;             // +0x138
    unsigned long t_13c;             // +0x13c
    unsigned long t_140;             // +0x140
    unsigned long t_144;             // +0x144
    unsigned long t_148;             // +0x148
    float px_14c, py_150, pz_154;    // +0x14c
    char pad_158[0x10];
    char mode_168;                   // +0x168
    char pad_169[3];
    float hx_16c, hy_170;            // +0x16c
    float timer_174;                 // +0x174
    char pad_178[0x14];
    int field_18c;                   // +0x18c
};

// ---- 0x413350..0x417690: unit-AI slots (UnitAIModule is a view of UnitAIModule) ----
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(unsigned seed);
extern int g_77224C[5];
extern unsigned int g_61D804;
struct S413Rec { int id; unsigned char val_4; unsigned char kind_5; char pad_6[2]; };
extern S413Rec* g_772260[5];
extern int* g_77227c[5];
extern int g_77225C;
extern int* g_772270;            // 8-byte rows (id at +0, value at +4), indexed i*2
#include "engine-late/C_occgrid.hpp"   // g_occ_grid_772278 unit occupancy grid
extern OccGrid* g_occ_grid_772278;
struct S413Note { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
struct S413Ord { int f_0; int type_4; int f_8; int id_c; int f_10; float x_14, y_18, z_1c, r_20; };
class RGE_Action_Object;
class S413Grp { public: int F_46E810(int a); int F_46C770(int id, int b); void F_46FA60(int id, int a, int caller, int b, int c); char pad_00[0xf4]; int field_f4; };
struct S413MapDim { char pad_00[8]; int w_8; int h_c; };
// Memory record (0x34 bytes) of the unit AI's +0x60 ring (sentinel + count).
#include "sim/S4199Rec.hpp"
extern int __cdecl Classify_411C30(int id, int kind);
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "app/C_vt61CE24.hpp"   // folded: S413Obj

// 0x411F80 / 0x411F60 — the AI-object destructor pair. The real body must be a
// compiler-generated C++ destructor to carry the EH frame (fs:[0] chain, state
// var 0 -> -1) and the vptr store before the field frees; a plain function cannot.
// T_411F80 is a local view of the same object (vtable 0x61D890), named with the
// dtor address so match.py finds ??1T_411F80. Excluded natively so the local
// vtable/dummy slots don't affect the native layout or link.
#ifndef MATCHED_NATIVE
struct S9CArray {
    int* data_00;                     // +0x00
    int count_04;                     // +0x04
    int field_08;                     // +0x08
    int cap_0c;                       // +0x0c
    ~S9CArray()
    {
        if (data_00 != 0) {
            sub_5F90B0(data_00);
            data_00 = 0;
        }
        count_04 = 0;
        field_08 = 0;
        cap_0c = 0;
    }
};
class T_411F80 {
public:
    virtual void V0();                // +0x00 vptr (compiler-stored in the dtor)
    RGE_Action_Object* unit_04;                // +0x04
    char pad_08[0x18 - 0x08];
    void* f_18;                       // +0x18
    char pad_1c[0x24 - 0x1c];
    void* f_24;                       // +0x24
    char pad_28[0x9c - 0x28];
    S9CArray arr_9c;                  // +0x9c
    char pad_ac[0x160 - 0xac];
    void* f_160;                      // +0x160
    char pad_164[0x180 - 0x164];
    TPtList_4A6E60* f_180;            // +0x180
    char pad_184[0x194 - 0x184];
    int nent_194;                     // +0x194
    int field_198;                    // +0x198
    void* ent_19c;                    // +0x19c
    ~T_411F80();
};

#endif

// 0x412080 — slot +0x04: save the unit AI to fd (0x4BEBD0 writes): the
// scalar state, the order (+0x18) and notify (+0x24) lists, the +0x9C ids,
// the path list (0x4A7370) when present, the +0x60 memory ring and the +0x19C
// event pairs.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int len);

// 0x412530 — load the unit AI from fd (0x4BE980 reads), the
// mirror of 0x412080 with data-version gates: the scalar state, the order and
// notify lists (re-added through 0x419310 / 0x4195B0), the +0x9C ids (added
// once each), an obsolete 0x1C8-byte record before g_61d98c, the path list
// (new 0x4A6E60, then 0x4A7440) when present, the +0x60 memory ring (rebuilt
// through 0x419EB0), and the later fields with their defaults.
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
extern float g_6611fc;
extern float g_61d98c, g_61d988, g_61d984, g_61d980, g_61d97c, g_61d978, g_61d974;
#include "app/S4116E0_4116E0.hpp"
class T412530 : public UnitAIModule {
public:
    void Load_412530(int fd);
};
#endif

// 0x413810 — pick a target near pt: score the remembered enemies (+0x60 ring,
// last 60 s) per class, feed the current target, the given ids and the
// g_772260 rows (classes 4..2, or 4..0 for a computer player) through the
// static scorer, then try the best few (keep the current target, the nearest
// attacker, or the top 3 by score). -1 when nothing qualifies.
#pragma intrinsic(memset)
#include "app/C_global_662C70.hpp"
class T662Obj;
class T413810Act {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual int V_C0(int id, int f);       // +0xC0
};
static inline RGE_Game_World* W413810() { return g_game_6645c4->world_41C; }

// 0x414310 / 0x4145D0 — the unit AI's static target scorer (0x662C70, used
// only by 0x413810): Add() records one candidate (up to 128) and the min/max
// ranges, Score() turns them into weighted scores (10 / 75 / 10 + 5 bonus).
class T662AI;
class T662Obj;
#include "types/game/M401930.h"
class T662Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();                 // +0x118
    virtual float V_11C();                 // +0x11C
    virtual float V_120(T662Obj* from);    // +0x120
    virtual float V_124();                 // +0x124
    virtual float V_128();                 // +0x128

    T662AI* AI_52BDA0();
    RGE_Player* Owner() { return owner_0c; }
    int id_04;                       // +0x04
    M401930* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[0x30 - 0x10];
    float f_30;                      // +0x30
};
class T662AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual int V_C0(int id, int f);       // +0xC0
    int Target_412C00();
};
extern const float g_61D880;   // 5.0
extern const float g_61D884;   // 10.0
extern const float g_61D888;   // 75.0
extern const float g_61D88C;   // 10.0
#include "app/C_global_662C70.hpp"   // static target scorer (was view C_global_662C70)

// 0x414720 — rank the scored records into sorted_146c (best total first,
// used flags in the 128-byte table 0x662BF0): flagged ones first when
// `flagged`, then (for players whose +4 is 1) live ones, then non-type-0x31,
// then type-0x31 targets, then the flagged ones last when not `flagged`.
// WIP: second ranking loop (V_128 test) swaps esi/edi (i vs record pointer)
// and the following loops' scratch registers rotate from it; everything
// else matches (n-before-memset order from permute.py).
// W8-6 ralog: loop 2's i gets prio 92 vs the record-pointer temp 88 (loops 3/4:
// temp 96, i 88). No o local, bv/best store order: same 65.
// W9-3: function-scope i / best / bv: same 65; explicit r++ record pointer: 74.
// 2026-12-21 wave 4 (22 -> MATCH): the world read through the file's W413810() getter at all
// three GetObject sites (acc2.py; first site alone 8, the others alone 18).
extern unsigned char g_662BF0[0x80];

// 0x415160 — search the tile-object map around the unit (or around object
// `id` when it shares the unit's zone) for up to 30 candidates of class a1,
// phases 0..3 widening the search; the first the unit accepts (slot +0x1BC)
// is returned with its distance byte in *out, else -1.
// WIP: register roles swapped (orig edi=this/ebx=cur, ours ebx=this/edi=cur),
// orig spills o to a slot, and keeps the inner k<30 test on loop entry (VC6
// drops it here: tried while/do/goto forms).
// W9-3: ours duplicates the k<30 test onto the back edge (do-form below, same 87).
// ralog: cur (prio 58) avoids ebx because the ids SR-pointer temp (prio -8) can
// only use ebx (+600); orig cur=ebx, SR=edi. `cur == t` flip: same 87.
struct S415Rec { int id_0; unsigned char dist_4; };
#include "engine-late/C_objlists.hpp"   // unit owner +0x164 tile-object lists

// 0x4153F0 — pick an explore tile: scan the box (unit radius + 3, or 7
// around the +0x3C target for order 0x2DA) for unexplored, same-zone,
// passable tiles (optionally not yet visited), nearest to the unit (plus the
// target), with a random 0..2 slack; move there (unit slot +0x1C0).
// WIP: frame slots rotated (orig best 0x20 / x 0x24 / y 0x28; ours 0x24/0x28/0x20)
// and the target-distance block keeps a = x - tx in ebx (orig spills it to x's slot).
// W8-6 ralog: a (prio 240, w=40) is coloured before the split y piece (176) and
// takes ebx; the orig spills a. `a = x; a -= tx` changes nothing (50).
// W9-3: named tx/ty + `(x-tx)*(x-tx)+d+(y-ty)*(y-ty)` -> 7: only diff left is the
// The distance term keeps the tx_3c/ty_40 int casts inline, so C2 spills tx
// across the ty ftol instead of hoisting the dx difference before the call.
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt

// 0x416100 — move to (x, y, z): clamp the point to the map, try up to five
// random nudges (+-0..3 tiles) until the unit's slot +0x134 accepts it, then
// order slot +0x17C and remember it (0x262, 0x416D50).
struct M416100 { char pad_00[8]; int w_08; int h_0c; };

#include <math.h>
// Inline world getter (0x416610/0x419B20: keeps the original eax/ecx/edx rotation).
static inline RGE_Game_World* W419B20(RGE_Action_Object* u) { return u->owner_0c->world_8c; }

// 0x416610 — slot +0xA0: flee from the tracked +0x9C objects (or from id when
// none): sum the offsets to them; a civilian with a tracked class-0x16 object
// and no id first calls the nearby band-0 units to attack it (their AI slot
// +0xA0); then move 2 * speed (10 for a class-0x14 human player unit) the
// other way, random when the sum is ~0, or toward the +0x16C home when it's
// more than 5 away in mode 1 (slot +0x98).
extern int g_772250[5];
#include "sim/T586330Row.hpp"
extern T586330Row* g_772264[5];
class T416610Act { public: int Get_5BF820(); };

// 0x417250 — call for help against object `id`: every idle, uncommitted,
// allied unit of the two neighbour classes within 3 tiles whose AI accepts
// the target (slot +0x4C) and that can reach it (slot +0x1BC) is ordered to
// attack it (AI slot +0x58).
class S417250Get { public: int Get_5BF820(); int GetCurrentPanel_49F620(); };

// ---- 0x417A40: unit-AI notify handler (processNotify(event, time)) ----
// View types for this body (offsets from the asm); S417A40AI is a view of
// UnitAIModule itself. The catalog cuts this function at 0x4181C7 (1927 bytes);
// the real body runs to 0x418781 plus the switch tables (0x418784/0x4187B0).
struct S417A40Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
class S417A40Obj;
class S417A40Grp { public: int F_46E810(int a); char pad_00[0xf4]; int field_f4; char pad_f8[0x244]; int field_33c; };
class S417A40Act {
public:
    virtual void a_0(); virtual void a_4(); virtual void a_8(); virtual void a_C(); virtual void a_10(); virtual void a_14(); virtual void a_18(); virtual void a_1C();
    virtual void a_20(); virtual void a_24(); virtual void a_28(); virtual void a_2C(); virtual void a_30(); virtual void a_34(); virtual void a_38(); virtual void a_3C();
    virtual void a_40(); virtual void a_44(); virtual void a_48(); virtual void a_4C(); virtual void a_50(); virtual void a_54(); virtual void a_58(); virtual void a_5C();
    virtual void a_60(); virtual void a_64(); virtual void a_68(); virtual void a_6C(); virtual void a_70(); virtual void a_74(); virtual void a_78(); virtual void a_7C();
    virtual void a_80(); virtual void a_84(); virtual void a_88(); virtual void a_8C(); virtual void a_90(); virtual void a_94(); virtual void a_98(); virtual void a_9C();
    virtual void a_A0(); virtual void a_A4(); virtual void a_A8(); virtual void a_AC(); virtual void a_B0(); virtual void a_B4(); virtual void a_B8(); virtual void a_BC();
    virtual int V_C0(int id, int f);   // +0xC0
};
class S417A40Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104();
    virtual void V_108(int f);   // +0x108
    virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();   // +0x118
    virtual void u_11C();
    virtual float V_120(S417A40Obj* o);   // +0x120
    virtual float V_124();   // +0x124
    virtual float V_128();   // +0x128
    virtual void u_12C(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148();
    virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164(); virtual void u_168();
    virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8();
    virtual void u_1AC(); virtual void u_1B0();
    virtual void V_1B4();   // +0x1B4
    virtual void u_1B8();
    virtual int V_1BC(int id, float range, int a, int b, int c, int d);   // +0x1BC
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8(); virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual void u_200(); virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C();
    virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual Point3i Pos_23C(float r, int a, int b, int* ids, int n, char f1, char f2);   // +0x23C
    S417A40Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x20];
    float f_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c;                // +0x38
    char pad_40[0x38];
    int field_78;                    // +0x78
};
class S417A40AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18();
    virtual void V_1C(S417A40Notify* n);   // +0x1C
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int id, int a, int b, int c, int d, int e);   // +0x3C
    virtual int V_40(int id, int a, int b, int c);   // +0x40
    virtual int V_44(int* a, int* b, int f);   // +0x44
    virtual void m_48(); virtual void m_4C(); virtual void m_50();
    virtual void V_54(int f);   // +0x54
    virtual int V_58(int id, int f);   // +0x58
    virtual void m_5C(); virtual void m_60();
    virtual int V_64(int id, int f);   // +0x64
    virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78();
    virtual int V_7C(int a, int b, int f);   // +0x7C
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float range, int a, int b);   // +0x8C
    virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual int V_A0(int a, int b);   // +0xA0
    virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8();
    virtual int V_BC(int id);   // +0xBC
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4();
    virtual int V_D8(int a);   // +0xD8
    void F_412BF0(int v);
    void F_413580(S417A40Notify* n);
    int F_413810(Point3i p);
    void F_4156B0(int a, int b);
    void F_416D20();
    void F_417250(int id);
    void F_419700(unsigned long t);
    S417A40Obj* Lookup_419790(int id);
    void F_419820();

    S417A40Obj* unit_04;             // +0x04
    char pad_08[8];
    int field_10;                    // +0x10
    char pad_14[0x14];
    int order_28;                    // +0x28
    int field_2c;                    // +0x2c
    int field_30;                    // +0x30
    int target_34;                   // +0x34
    int field_38;                    // +0x38
    float tx_3c, ty_40, tz_44;       // +0x3c
    float range_48;                  // +0x48
    char pad_4c[4];
    int field_50;                    // +0x50
    char pad_54[8];
    int field_5c;                    // +0x5c
    char pad_60[0x3c];
    int* arr_9c;                     // +0x9c
    int num_a0;                      // +0xa0
    char pad_a4[4];
    int max_a8;                      // +0xa8
    char pad_ac[0xc0];
    float hx_16c, hy_170;            // +0x16c
    char pad_174[0x18];
    int field_18c;                   // +0x18c

    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1) {
            int need = num_a0 + 1;
            int size;
            if (need < max_a8) size = need;
            else size = max_a8 + 32 > need ? max_a8 + 32 : need;
            int* p = new int[size];
            if (p != 0) {
                for (int i = 0; i < max_a8 && i < size; i++)
                    p[i] = arr_9c[i];
                delete[] arr_9c;
                arr_9c = p;
                max_a8 = size;
            }
        }
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
    void Remove(int v) {
        int i;
        for (i = 0; i < max_a8; i++)
            if (arr_9c[i] == v) break;
        if (i < max_a8) {
            for (; i < max_a8 - 1; i++)
                arr_9c[i] = arr_9c[i + 1];
            num_a0--;
            if (num_a0 < 0) num_a0 = 0;
        }
    }
};

// WIP: same blocks/statements as the original; remaining diff: frame 0x2c vs 0x30
// (original has one extra unused slot at +0x24), notify ptr in ebx vs edi / -1 cached
// in edi vs ebx, and VC6 tail-merge placement in cases 0x1F9/0x1FA/0x1FB (original
// keeps the shared F_416D20+V_54(1)+V_1C block inside 0x1F9; ours lands at the end).
// W9-3: the default label IS that 0x1F9 block in the original (`ja 0x8c7`); ours keeps
// the last copy. `break` instead of `return 2` on the default (573), on the 0x1F9 arm
// (510), on every return 2 in the switch (573): no. Busy/grp definition order: same;
// orig puts `caller` (&caller) in n's dead param home and busy in its own slot,
// ours the reverse.
// WIP: 277 instructions differ (was 327; permute: return->break branch ending at switch return 2, decl reorder sx/sy, pads; rejected candidate 275 that moved caller=n->caller_0 past Pos_23C(&caller), restored caller before call; cleaned blank/pad2). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 85/84 = codegen: the original keeps a second inline `0x48F970(); test; jne` copy (+0x951), ours cross-jumps to the copy at +0x84B
// WIP: 260 instructions differ (was 277; permute: temp tmp1 = n->caller_0 kept for gain; repaired invalid caller/tgt swap and restored neutral decl/paren/comm). Left: register/scheduling differences.
// big-WIP wave 2026-12-17: pickwhatif --scan best 252 (no rr phase lever); the 0x1F9 shared-tail placement and the arg-load order of the V_8C/V_1BC calls are what is left besides colours.
// 2026-12-21 wave 6 (223 -> 213): accgreedy: unit_04 through an accessor at three sites (the
// grp F_46E810(1) test, the tgtAct V_C0 id and the 0x1FB Get_48F970 test).
static inline S417A40Obj* U417A40(S417A40AI* p) { return p->unit_04; }

// ---- 0x418930 (vtable slot +0xDC): unit-AI order/target update ----
// View types for this one body; offsets come from the asm. S418930AI is a
// view of UnitAIModule itself (vptr, +0x04 unit, order state at +0x28..+0x4C,
// leash/home data at +0x169..+0x188); fold it into the class once the other
// slots of 0x61D890 are reconstructed. The two Pos_23C views exist because the
// original calls slot +0x23C on the unit with 1 arg and with 7 args (two
// different derived interfaces at the same slot).

class S418930Act { public: virtual void A0(); virtual void A4(); virtual void A8(); virtual void AC();
  virtual void A10(); virtual void A14(); virtual void A18(); virtual void A1C(); virtual void A20();
  virtual void A24(); virtual void A28(); virtual void A2C(); virtual void A30(); virtual void A34();
  virtual int Find_38(int a); };
class S418930Obj;
class S418930ObjB {
public:
    virtual void B_0(); virtual void B_4(); virtual void B_8(); virtual void B_C(); virtual void B_10(); virtual void B_14(); virtual void B_18(); virtual void B_1C();
    virtual void B_20(); virtual void B_24(); virtual void B_28(); virtual void B_2C(); virtual void B_30(); virtual void B_34(); virtual void B_38(); virtual void B_3C();
    virtual void B_40(); virtual void B_44(); virtual void B_48(); virtual void B_4C(); virtual void B_50(); virtual void B_54(); virtual void B_58(); virtual void B_5C();
    virtual void B_60(); virtual void B_64(); virtual void B_68(); virtual void B_6C(); virtual void B_70(); virtual void B_74(); virtual void B_78(); virtual void B_7C();
    virtual void B_80(); virtual void B_84(); virtual void B_88(); virtual void B_8C(); virtual void B_90(); virtual void B_94(); virtual void B_98(); virtual void B_9C();
    virtual void B_A0(); virtual void B_A4(); virtual void B_A8(); virtual void B_AC(); virtual void B_B0(); virtual void B_B4(); virtual void B_B8(); virtual void B_BC();
    virtual void B_C0(); virtual void B_C4(); virtual void B_C8(); virtual void B_CC(); virtual void B_D0(); virtual void B_D4(); virtual void B_D8(); virtual void B_DC();
    virtual void B_E0(); virtual void B_E4(); virtual void B_E8(); virtual void B_EC(); virtual void B_F0(); virtual void B_F4(); virtual void B_F8(); virtual void B_FC();
    virtual void B_100(); virtual void B_104(); virtual void B_108(); virtual void B_10C(); virtual void B_110(); virtual void B_114(); virtual void B_118(); virtual void B_11C();
    virtual void B_120(); virtual void B_124(); virtual void B_128(); virtual void B_12C(); virtual void B_130(); virtual void B_134(); virtual void B_138(); virtual void B_13C();
    virtual void B_140(); virtual void B_144(); virtual void B_148(); virtual void B_14C(); virtual void B_150(); virtual void B_154(); virtual void B_158(); virtual void B_15C();
    virtual void B_160(); virtual void B_164(); virtual void B_168(); virtual void B_16C(); virtual void B_170(); virtual void B_174(); virtual void B_178(); virtual void B_17C();
    virtual void B_180(); virtual void B_184(); virtual void B_188(); virtual void B_18C(); virtual void B_190(); virtual void B_194(); virtual void B_198(); virtual void B_19C();
    virtual void B_1A0(); virtual void B_1A4(); virtual void B_1A8(); virtual void B_1AC(); virtual void B_1B0(); virtual void B_1B4(); virtual void B_1B8(); virtual void B_1BC();
    virtual void B_1C0(); virtual void B_1C4(); virtual void B_1C8(); virtual void B_1CC(); virtual void B_1D0(); virtual void B_1D4(); virtual void B_1D8(); virtual void B_1DC();
    virtual void B_1E0(); virtual void B_1E4(); virtual void B_1E8(); virtual void B_1EC(); virtual void B_1F0(); virtual void B_1F4(); virtual void B_1F8(); virtual void B_1FC();
    virtual void B_200(); virtual void B_204(); virtual void B_208(); virtual void B_20C(); virtual void B_210(); virtual void B_214(); virtual void B_218(); virtual void B_21C();
    virtual void B_220(); virtual void B_224(); virtual void B_228(); virtual void B_22C(); virtual void B_230(); virtual void B_234(); virtual void B_238();
    virtual Point3i Pos_23C();   // +0x23C
};
class S418930Obj {
public:
    virtual void O_0(); virtual void O_4(); virtual void O_8(); virtual void O_C(); virtual void O_10(); virtual void O_14(); virtual void O_18(); virtual void O_1C();
    virtual void O_20(); virtual void O_24(); virtual void O_28(); virtual void O_2C(); virtual void O_30(); virtual void O_34(); virtual void O_38(); virtual void O_3C();
    virtual void O_40(); virtual void O_44(); virtual void O_48(); virtual void O_4C(); virtual void O_50(); virtual void O_54(); virtual void O_58(); virtual void O_5C();
    virtual void O_60(); virtual void O_64(); virtual void O_68(); virtual void O_6C(); virtual void O_70(); virtual void O_74(); virtual void O_78(); virtual void O_7C();
    virtual void O_80(); virtual void O_84(); virtual void O_88(); virtual void O_8C(); virtual void O_90(); virtual void O_94(); virtual void O_98(); virtual void O_9C();
    virtual void O_A0(); virtual void O_A4(); virtual void O_A8(); virtual void O_AC(); virtual void O_B0(); virtual void O_B4(); virtual void O_B8(); virtual void O_BC();
    virtual void O_C0(); virtual void O_C4(); virtual void O_C8(); virtual void O_CC(); virtual void O_D0(); virtual void O_D4(); virtual void O_D8(); virtual void O_DC();
    virtual void O_E0(); virtual void O_E4(); virtual void O_E8(); virtual void O_EC(); virtual void O_F0(); virtual void O_F4(); virtual void O_F8(); virtual void O_FC();
    virtual void O_100(); virtual void O_104(); virtual void O_108(); virtual void O_10C(); virtual void O_110(); virtual void O_114(); virtual void O_118(); virtual void O_11C();
    virtual void O_120(); virtual void O_124();
    virtual float V_128();   // +0x128
    virtual void O_12C(); virtual void O_130(); virtual void O_134();
    virtual int V_138();   // +0x138
    virtual void O_13C(); virtual void O_140(); virtual void O_144(); virtual void O_148(); virtual void O_14C();
    virtual unsigned char V_150();   // +0x150
    virtual void O_154(); virtual void O_158(); virtual void O_15C(); virtual void O_160(); virtual void O_164(); virtual void O_168(); virtual void O_16C(); virtual void O_170();
    virtual void O_174(); virtual void O_178(); virtual void O_17C(); virtual void O_180(); virtual void O_184(); virtual void O_188(); virtual void O_18C(); virtual void O_190();
    virtual void O_194(); virtual void O_198(); virtual void O_19C(); virtual void O_1A0(); virtual void O_1A4(); virtual void O_1A8(); virtual void O_1AC(); virtual void O_1B0();
    virtual void O_1B4(); virtual void O_1B8();
    virtual int V_1BC(int id, float range, int a, int b, int c, int d);   // +0x1BC
    virtual int V_1C0(Point3i pt, float range, int a, int b, int c, int d, int e);   // +0x1C0
    virtual void O_1C4(); virtual void O_1C8(); virtual void O_1CC(); virtual void O_1D0(); virtual void O_1D4(); virtual void O_1D8(); virtual void O_1DC(); virtual void O_1E0();
    virtual void O_1E4(); virtual void O_1E8(); virtual void O_1EC(); virtual void O_1F0(); virtual void O_1F4(); virtual void O_1F8(); virtual void O_1FC(); virtual void O_200();
    virtual void O_204(); virtual void O_208(); virtual void O_20C(); virtual void O_210(); virtual void O_214(); virtual void O_218(); virtual void O_21C(); virtual void O_220();
    virtual void O_224(); virtual void O_228(); virtual void O_22C(); virtual void O_230(); virtual void O_234(); virtual void O_238();
    virtual Point3i Pos_23C(float r, int a, int b, int c, int d, char f1, char f2);   // +0x23C
    virtual void O_240(); virtual void O_244();
    virtual int V_248(int k);   // +0x248
    float Dist_52B460(S418930Obj* o);
    float Dist_52B510(float x, float y, float z);
    S418930Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x28];
    float x_38, y_38, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[0x2f];
    int field_78;                    // +0x78
};
class S418930Grp { public: int F_46E810(int a); int F_46C770(int id, int b); char pad_00[0xf4]; int field_f4; };
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class S418930Map { public: float F_4A71D0(Point3i p); };

// local view kept: second layout of UnitAIModule (unit view S418930Obj, not reconciled with S413Obj); used by 0x418930.
class S418930AI {
public:
    virtual void M_0(); virtual void M_4(); virtual void M_8(); virtual void M_C(); virtual void M_10(); virtual void M_14(); virtual void M_18(); virtual void M_1C();
    virtual void V_20(float x, float y, int f);   // +0x20
    virtual void M_24(); virtual void M_28(); virtual void M_2C(); virtual void M_30(); virtual void M_34(); virtual void M_38(); virtual void M_3C(); virtual void M_40();
    virtual void M_44(); virtual void M_48(); virtual void M_4C(); virtual void M_50();
    virtual void V_54(int f);   // +0x54
    virtual int V_58(int id, int f);   // +0x58
    virtual void M_5C(); virtual void M_60(); virtual void M_64(); virtual void M_68(); virtual void M_6C(); virtual void M_70(); virtual void M_74(); virtual void M_78();
    virtual void M_7C(); virtual void M_80(); virtual void M_84(); virtual void M_88();
    virtual void V_8C(float x, float y, float z, float range, int a, int b);   // +0x8C
    virtual void V_90(int id, float range, int a);   // +0x90
    virtual void M_94(); virtual void M_98(); virtual void M_9C(); virtual void M_A0(); virtual void M_A4(); virtual void M_A8(); virtual void M_AC(); virtual void M_B0();
    virtual void M_B4(); virtual void M_B8(); virtual void M_BC(); virtual void M_C0(); virtual void M_C4(); virtual void M_C8(); virtual void M_CC(); virtual void M_D0();
    virtual void M_D4();
    virtual int V_D8(int a);   // +0xD8
    virtual void M_DC();
    virtual int V_E0();   // +0xE0
    void F_416D20();
    void F_416E90(int ms);
    void F_4174F0();
    int F_413810(Point3i p);
    int F_419810();
    void F_419850();
    void F_419850_alias();           // also 0x419850 (identical body, linker-folded)

    S418930Obj* unit_04;             // +0x04
    char pad_08[0x20];
    int order_28;                    // +0x28
    char pad_2c[4];
    int field_30;                    // +0x30
    int target_34;                   // +0x34
    char pad_38[4];
    float tx_3c, ty_40, tz_44;       // +0x3c
    float range_48;                  // +0x48
    int field_4c;                    // +0x4c
    char pad_50[0x48];
    unsigned int last_98;            // +0x98
    char pad_9c[0xcd];
    char mode_169;                   // +0x169
    char pad_16a[2];
    float hx_16c, hy_170;            // +0x16c
    char pad_174[0xc];
    S418930Map* map_180;             // +0x180
    char pad_184[4];
    unsigned int interval_188;       // +0x188

    int CurOrder() { if (order_28 != -1) return order_28; if (field_30 != -1) return field_30 + 100; return -1; }
};

// 0x4197C0 — cdecl vtable slot +0x48 (implicit `this` arrives on the stack):
// format (fmt,val) into a 0x400 buffer through the CRT va helper 0x5FD11E, then,
// when the +0x04 unit is non-null, forward the buffer through its cdecl slot
// +0x16C (the implicit unit pointer is pushed as the first stack argument).
extern void __cdecl sub_5FD11E(char* buf, char* fmt, void* args);

MATCH_FUNC(0x5A4790)
int UnitAIModule::M_5A4790(int unused)
{
    (void)unused;
    return -1;
}
