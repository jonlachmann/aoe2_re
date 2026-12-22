// unitaimodule.cpp: TU035 of the original link order (0x411D20-0x419FA0), low confidence; name: inferred: core vt:0x61D890 UnitAIModule.
// Classes: vt:0x61D890 nv:0x413450 nv:0x417250 nv:0x416ED0 nv:0x419310; unit AI module (UnitAIModule in AoK naming; not in the binary)
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_416ED0.cpp, Source/app/C_vt61D890.cpp, Source/app/C_vt62A628.cpp, Source/sim/C_cluster_411D20.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_cluster_411D20.cpp
#include "sim/C_cluster_411D20.hpp"

extern int __cdecl sub_5FCA45();

class S411MasterUnit {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    char pad_18[0x2c - 0x18];
    float f_2c;                   // +0x2C
};

class S411CtorUnit {
public:
    char pad_00[8];
    S411MasterUnit* master_08;    // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c;             // +0x38
};

struct T411Rec8 { int f_0, f_4; };

// ---- from Source/app/C_vt61D890.cpp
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

#pragma function(memset)

// ---- from Source/app/C_vt62A628.cpp
#include "C_vt62A628.hpp"
#include "C_vt61D890.hpp"

#include "../sim/C_cluster_411D20.hpp"
#include "../sim/S62AExpert.hpp"
#include "C_vt61D890.hpp"

// C_vt62A628 — AI expert-family class (vtable 0x62A628, base C_cluster_411D20).

#ifndef MATCHED_NATIVE
// VC6-only vtable view of the +0x04 unit object: slot +0x4C takes one
// pointer. (The native build omits these slot bodies like the ctor.)
#include "app/C_vt61CE24.hpp"   // folded: SGHit_4E43A0, VtU588830

class C_vt62A628_588330 : public C_cluster_411D20 {
public:
    C_vt62A628_588330(int a, int b);
    virtual void vslot_00();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual void vslot_3();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void V_1C(S62ANote* n);      // slot +0x1C
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual int vslot_3C(int a, int b, int c, int d, int e, int* f);   // slot +0x3C
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual int vslot_54(int a);         // slot +0x54
    virtual void vslot_22();
    virtual void vslot_23();
    virtual void vslot_24();
    virtual void vslot_25();
    virtual void vslot_26();
    virtual void vslot_27();
    virtual void vslot_28();
    virtual void vslot_29();
    virtual void vslot_30();
    virtual void vslot_31();
    virtual void vslot_32();
    virtual void vslot_33();
    virtual void vslot_34();
    virtual void vslot_35();
    virtual void vslot_36();
    virtual void vslot_37();
    virtual void vslot_38();
    virtual void vslot_39();
    virtual void vslot_40();
    virtual void vslot_41();
    virtual void vslot_42();
    virtual void vslot_43();
    virtual void vslot_44();
    virtual void vslot_45();
    virtual void vslot_46();
    virtual void vslot_47();
    virtual void vslot_48();
    virtual void vslot_49();
    virtual void vslot_50();
    virtual void vslot_51();
    virtual void vslot_52();
    virtual void vslot_53();
    virtual int M_588830(int a1);        // slot +0xD8 (body: C_vt62A628::M_588830)
    virtual int M_588890();              // slot +0xDC (body: C_vt62A628::M_588890)
    int Notify_588560(S62ANote* n, unsigned long t);   // slot 53
};

#endif

// ---- from Source/app/C_cluster_416ED0.cpp
// C_cluster_416ED0 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// 0x416ED0 — stdcall call with a constant zero argument.
extern void __stdcall sub_419700(int a1);


#ifndef MATCHED_NATIVE
// 0x411D20 ctor. The stores before the 0x61D890 vptr store are member inits
// (mem-init list; list_9c via S411List's inline ctor).
// WIP: one store left: the EH this-save `mov [esp+0x10], esi` is scheduled
// after the ring_60 ctor stores in the original (0xA6), ours after its two
// S4199Vec ctors (0x86). Window 1 is full (81 nodes, limit 80). Tried
// S4199Rec ctor via an inline Init(), ring_60 in the base part (worse).
// W5: re-checked: window 1 still 81 nodes FULL; no change tried that keeps
// every store (each of the 81 nodes appears in the original too).
WIP_FUNC(0x411D20)
C_cluster_411D20::C_cluster_411D20(int a, int b)
    : C_cluster_411D20Base(a, b),
      field_98((unsigned int)sub_5FCA45() % 500u),
      field_12c(0), field_130(0), field_134(0), period_13c(3000), field_140(0), field_144(0),
      field_148(1000), field_15c(1.0f), types_160(0), count_164(0), f168(0), f169(3),
      field_16c(((S411CtorUnit*)a)->x_38), field_170(((S411CtorUnit*)a)->y_3c), field_174(0), f178(0),
      field_17c(-1), field_180(0), field_184(0), field_18c(-1), f190(0), field_194(0), field_198(0),
      field_19c(0)
{
    S411CtorUnit* u = (S411CtorUnit*)a;
    if (a != 0) {
        field_0c = u->master_08->class_16;
        field_15c = u->master_08->f_2c;
    }

    field_18 = new int[field_14 * 9];
    field_24 = (int*)new T411Rec8[field_20 * 3];
    field_14c = -1.0f;
    field_150 = -1.0f;
    field_154 = -1.0f;
    ring_60.prev_2c = &ring_60;
    ring_60.next_30 = &ring_60;
    field_94 = 0;
    ResetTimer_416E60();
    F_416E90_416E90(1000);
}
#endif

#ifndef MATCHED_NATIVE
// 0x411F60 — scalar deleting destructor: run the complete dtor, free this when
// the low bit of the delete flag is set, and return this.
MATCH_FUNC(0x411F60)
UnitAIModule* UnitAIModule::DeletingDtor_411F60(int flags)
{
    ((T_411F80*)this)->~T_411F80();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#endif

#ifndef MATCHED_NATIVE
// 0x411F80 — complete destructor: free the +0x18/+0x24/+0x160/+0x180/+0x19C
// buffers (clearing the +0x180 point list through its +0x4A6ED0 thunk), clear the
// +0x194/+0x198 event counts and the +0x8c ring via 419F20, then free +0x9C and
// zero its +0xA0/+0xA4/+0xA8 counts.
// The view's virtual V0 makes the compiler store the vptr first (an explicit
// vtbl_00 store was scheduled after the EH state store).
MATCH_FUNC(0x411F80)
T_411F80::~T_411F80()
{
    if (f_18 != 0) {
        sub_5F90B0(f_18);
        f_18 = 0;
    }
    if (f_24 != 0) {
        sub_5F90B0(f_24);
        f_24 = 0;
    }
    if (f_160 != 0) {
        sub_5F90B0(f_160);
        f_160 = 0;
    }
    TPtList_4A6E60* list = f_180;
    if (list != 0) {
        list->ClearThunk_4A6ED0();
        sub_5F90B0(list);
        f_180 = 0;
    }
    if (ent_19c != 0) {
        sub_5F90B0(ent_19c);
        ent_19c = 0;
    }
    nent_194 = 0;
    field_198 = 0;
    ((UnitAIModule*)this)->ClearRing_419F20();
    unit_04 = 0;
}
#endif

MATCH_FUNC(0x412080)
void UnitAIModule::Save_412080(int fd)
{
    sub_4BEBD0(fd, &field_08, 4);
    sub_4BEBD0(fd, &order_28, 4);
    sub_4BEBD0(fd, &field_2c, 4);
    sub_4BEBD0(fd, &action_30, 4);
    sub_4BEBD0(fd, &target_34, 4);
    sub_4BEBD0(fd, &targetType_38, 4);
    sub_4BEBD0(fd, &tx_3c, 4);
    sub_4BEBD0(fd, &ty_40, 4);
    sub_4BEBD0(fd, &tz_44, 4);
    sub_4BEBD0(fd, &range_48, 4);
    sub_4BEBD0(fd, &prevAction_54, 4);
    sub_4BEBD0(fd, &prevOrder_50, 4);
    sub_4BEBD0(fd, &prevTarget_58, 4);
    sub_4BEBD0(fd, &prevTargetType_5C, 4);
    sub_4BEBD0(fd, &t_130, 4);
    sub_4BEBD0(fd, &field_134, 4);
    sub_4BEBD0(fd, &period_13c, 4);
    sub_4BEBD0(fd, &timer_138, 4);
    sub_4BEBD0(fd, &field_140, 4);
    sub_4BEBD0(fd, &field_144, 4);
    sub_4BEBD0(fd, &field_148, 4);
    sub_4BEBD0(fd, &field_4c, 4);
    sub_4BEBD0(fd, &field_15c, 4);
    sub_4BEBD0(fd, blk_14c, 0x10);
    int i;
    sub_4BEBD0(fd, &norders_10, 4);
    for (i = 0; i < norders_10; i++)
        sub_4BEBD0(fd, &orders_18[i], 0x24);
    sub_4BEBD0(fd, &nnotes_1C, 4);
    for (i = 0; i < nnotes_1C; i++)
        sub_4BEBD0(fd, &notes_24[i], 0x18);
    int v = num_a0;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < num_a0; i++) {
        v = At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    sub_4BEBD0(fd, &mode_168, 1);
    sub_4BEBD0(fd, &stance_169, 1);
    sub_4BEBD0(fd, &hx_16c, 4);
    sub_4BEBD0(fd, &hy_170, 4);
    sub_4BEBD0(fd, &timer_174, 4);
    sub_4BEBD0(fd, &flag_178, 1);
    sub_4BEBD0(fd, &field_17c, 4);
    int has = 0;
    if (path_180 != 0)
        has = 1;
    sub_4BEBD0(fd, &has, 4);
    if (has == 1)
        path_180->Save_4A7370(fd);
    sub_4BEBD0(fd, &field_184, 4);
    sub_4BEBD0(fd, &nring_94, 4);
    for (S4199Rec* r = ring_60.prev_2c; r != &ring_60; r = r->prev_2c) {
        sub_4BEBD0(fd, &r->f_0, 4);
        sub_4BEBD0(fd, &r->f_4, 4);
        sub_4BEBD0(fd, &r->time_8, 4);
        sub_4BEBD0(fd, &r->pos_c, 0xc);
        sub_4BEBD0(fd, &r->target_18, 4);
        sub_4BEBD0(fd, &r->class_1c, 4);
        sub_4BEBD0(fd, &r->pos_20, 0xc);
    }
    sub_4BEBD0(fd, &field_98, 4);
    sub_4BEBD0(fd, &field_188, 4);
    sub_4BEBD0(fd, &nevents_194, 4);
    for (i = 0; i < nevents_194; i++) {
        sub_4BEBD0(fd, &events_19C[i].a, 4);
        sub_4BEBD0(fd, &events_19C[i].t, 4);
    }
    sub_4BEBD0(fd, &field_18c, 4);
    sub_4BEBD0(fd, &flag_190, 1);
}

#ifndef MATCHED_NATIVE
// logic-check 2026-12-17: +0x10/+0x14 field flags are false positives; ours
// writes those offsets on the record pointer, original writes [ebx+4]/[ebx+8]
// through ebx=rec+0xc, both reaching the same fields.
// WIP (logic checked against the asm): the new'd S4199Rec* in the ring loop
// outranks fd (ralog prio 802 vs 669), so fd gets edi and the loop vars esi
// (original: fd esi, ring/loop vars edi); frame 0x20C vs 0x210 (3 slots short:
// original slots 0xC..0x2C, buf 0x30, record 0x54); field_98 = 0 reuses a zero
// register. Tried: `continue` on a null record, a second pointer local.
// W9-3: also shrink-wrapped push/pop ebx matches; the only lever left is r's
// priority (802, short dense range) vs fd (669); not attempted further (park).
// 2026-12-21 wave 6 (225 -> 201): the record ctor zeroes pos_c through the sub-object
// (S4199Rec.hpp: the body's y/z stores use the member-init ebx base) and the event count
// is a function-scope local (its own slot at [esp+0xc]: frame 0x210 like the original).
// Left: r ($T new, prio 706) still outranks fd (669) and takes esi; raforce `_fd$=720`
// gives 107 (all registers); then frame slots (nnotes/old share [0x18], has at [0x2c] in
// the original) and the inlined AddUnique picks. Declaration order: no effect (120 perms);
// count locals block-scoped: 210-226.
WIP_FUNC(0x412530)
void T412530::Load_412530(int fd)
{
    int norders, nnotes, nids;
    char buf[0x24];
    int ne;
    sub_4BE980(fd, &field_08, 4);
    sub_4BE980(fd, &order_28, 4);
    sub_4BE980(fd, &field_2c, 4);
    sub_4BE980(fd, &action_30, 4);
    sub_4BE980(fd, &target_34, 4);
    sub_4BE980(fd, &targetType_38, 4);
    sub_4BE980(fd, &tx_3c, 4);
    sub_4BE980(fd, &ty_40, 4);
    sub_4BE980(fd, &tz_44, 4);
    sub_4BE980(fd, &range_48, 4);
    sub_4BE980(fd, &prevAction_54, 4);
    sub_4BE980(fd, &prevOrder_50, 4);
    sub_4BE980(fd, &prevTarget_58, 4);
    sub_4BE980(fd, &prevTargetType_5C, 4);
    sub_4BE980(fd, &t_130, 4);
    sub_4BE980(fd, &field_134, 4);
    sub_4BE980(fd, &period_13c, 4);
    sub_4BE980(fd, &timer_138, 4);
    sub_4BE980(fd, &field_140, 4);
    sub_4BE980(fd, &field_144, 4);
    sub_4BE980(fd, &field_148, 4);
    sub_4BE980(fd, &field_4c, 4);
    sub_4BE980(fd, &field_15c, 4);
    sub_4BE980(fd, blk_14c, 0x10);
    sub_4BE980(fd, &norders, 4);
    {
        for (int i = 0; i < norders; i++) {
            sub_4BE980(fd, buf, 0x24);
            AddOrderRecord_419310((S413Ord*)buf, 0);
        }
    }
    sub_4BE980(fd, &nnotes, 4);
    {
        for (int i = 0; i < nnotes; i++) {
            sub_4BE980(fd, buf, 0x18);
            AddNoteRecord_4195B0((S413Note*)buf);
        }
    }
    sub_4BE980(fd, &nids, 4);
    {
        for (int i = 0; i < nids; i++) {
            int v;
            sub_4BE980(fd, &v, 4);
            AddUnique(v);
        }
    }
    if (g_6611fc < g_61d98c) {
        int old;
        sub_4BE980(fd, &old, 4);
        if (old == 1) {
            S4116E0_4116E0 rec;
            rec.Load_411760(fd);
        }
    }
    sub_4BE980(fd, &mode_168, 1);
    sub_4BE980(fd, &stance_169, 1);
    sub_4BE980(fd, &hx_16c, 4);
    sub_4BE980(fd, &hy_170, 4);
    sub_4BE980(fd, &timer_174, 4);
    sub_4BE980(fd, &flag_178, 1);
    sub_4BE980(fd, &field_17c, 4);
    {
        int has = 0;
        sub_4BE980(fd, &has, 4);
        if (has == 1) {
            path_180 = new TPtList_4A6E60(-1);
            if (path_180 != 0)
                path_180->Load_4A7440(fd);
        }
    }
    sub_4BE980(fd, &field_184, 4);
    ClearRing_419F20();
    if (g_6611fc >= g_61d988) {
        int n;
        sub_4BE980(fd, &n, 4);
        for (int i = 0; i < n; i++) {
            S4199Rec* r = new S4199Rec;
            if (r != 0) {
                sub_4BE980(fd, &r->f_0, 4);
                sub_4BE980(fd, &r->f_4, 4);
                sub_4BE980(fd, &r->time_8, 4);
                sub_4BE980(fd, &r->pos_c, 0xc);
                sub_4BE980(fd, &r->target_18, 4);
                if (g_6611fc >= g_61d984)
                    sub_4BE980(fd, &r->class_1c, 4);
                else
                    r->class_1c = -1;
                sub_4BE980(fd, &r->pos_20, 0xc);
                F_419EB0(r);
            }
        }
    }
    if (g_6611fc >= g_61d984)
        sub_4BE980(fd, &field_98, 4);
    else
        field_98 = 0;
    if (g_6611fc >= g_61d980)
        sub_4BE980(fd, &field_188, 4);
    else
        F_416E90_416E90(1000);
    if (g_6611fc >= g_61d97c) {
        sub_4BE980(fd, &ne, 4);
        for (int i = 0; i < ne; i++) {
            int a, t;
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &t, 4);
            AddEvent_419200(a, t);
        }
    }
    if (g_6611fc >= g_61d978)
        sub_4BE980(fd, &field_18c, 4);
    else
        field_18c = -1;
    if (g_6611fc >= g_61d974)
        sub_4BE980(fd, &flag_190, 1);
    else
        flag_190 = 0;
}
#endif

MATCH_FUNC(0x412BC0)
int UnitAIModule::Get_412BC0()
{
    return unit_04->owner_int_0c;
}

MATCH_FUNC(0x412BD0)
int UnitAIModule::Order_412BD0()
{
    return this->order_28;
}

MATCH_FUNC(0x412BE0)
void UnitAIModule::SetOrder_412BE0(int v)
{
    prevOrder_50 = order_28;
    order_28 = v;
}

MATCH_FUNC(0x412BF0)
void UnitAIModule::SetAction_412BF0(int v)
{
    prevAction_54 = action_30;
    action_30 = v;
}

MATCH_FUNC(0x412C00)
int UnitAIModule::Target_412C00()
{
    return this->target_34;
}

MATCH_FUNC(0x412C10)
int UnitAIModule::TargetType_412C10()
{
    return this->targetType_38;
}

MATCH_FUNC(0x412C20)
int UnitAIModule::PrevTargetType_412C20()
{
    return this->prevTargetType_5C;
}

// WIP: whole body (to 0x4132B7) matches except one scheduling slot in the removal
// path's inlined At(i): original emits `lea eax,[ebp+1]` (n=i+1) after the
// `cmp ebp,cap-1; jle`, ours before it. Sinking n into the if makes VC6 reload i
// from [esp+0x10] instead (tried ~20 shapes).
// W5-01: a separate At2 for the Remove call (n inside the if, no n, a Grow
// helper, `n > cap` test): all reload i (`mov eax,[esp+0x10]; inc eax`).
WIP_FUNC(0x412C30)
int S412C30AI::Update_412C30(unsigned long time)
{
    g_6642E0 = 0;
    g_6642E4 = 0;
    g_6642E8 = 0;
    g_6642EC = 0;
    timer_174 += unit_04->owner_0c->world_8c->delta_sec_a8;
    field_18c = -1;
    if (unit_04->state_48 > 2)
        return 0;
    F_419190();
    int st = unit_04->V_1E0();
    if (target_34 != -1) {
        S412C30Obj* obj = Lookup_419790(target_34);
        if (obj == 0) {
            int o = field_30;
            target_34 = -1;
            if (o == 0x258) {
                F_416D20();
                V_54(1);
                t_134 = t_13c;
            }
        } else {
            if (unit_04->state_48 == 2 && obj->state_48 > 2 && obj->class_4e != 0x50 &&
                V_2C(field_30) == 1) {
                mode_168 = 0;
                if (field_30 == 0x258) {
                    if (V_D8(0) == 5) {
                        if (V_8C(tx_3c, ty_40, tz_44, unit_04->V_128(), 1, 0) == 0) {
                            F_416D20();
                            V_54(1);
                        } else {
                            field_50 = order_28;
                            order_28 = -1;
                            field_2c = -1;
                        }
                    } else {
                        field_50 = order_28;
                        order_28 = -1;
                        field_2c = -1;
                    }
                } else {
                    F_416D20();
                    V_54(1);
                }
            }
            if (unit_04->owner_0c->Get_48F970() == 1 && field_2c != -1 && field_2c < 100 &&
                order_28 == 0x262) {
                int v = (int)(100.0f / unit_04->Dist_52B460(obj));
                if (v > 99)
                    v = 99;
                field_2c = v;
            }
        }
    }

    if (ids_9c.count == 0 && unit_04->V_104()) {
        unit_04->V_108(0);
    } else {
        for (int i = 0; i < ids_9c.count; i++) {
            S412C30Obj* o = Lookup_419790(ids_9c.At(i));
            if (o == 0 || o->Act_52BDA0() == 0 || o->state_48 > 2 ||
                o->Act_52BDA0()->F_412C00() != unit_04->id_04) {
                ids_9c.Remove(ids_9c.At(i));
                break;
            }
        }
    }

    px_14c = unit_04->x_38;
    py_150 = unit_04->y_3c;
    pz_154 = unit_04->z_40;
    S412C30Grp* grp = 0;
    if (unit_04->group_78 != -1)
        grp = ((S412C30Grp*)unit_04->owner_0c->world_8c->FindEffect_5EB0F0(unit_04->group_78));
    if (order_28 != -1 || (grp != 0 && (grp->field_33c != -1 || grp->field_f4 == 1))) {
        hx_16c = unit_04->x_38;
        hy_170 = unit_04->y_3c;
    }

    t_134 += time;
    t_140 += time;
    t_144 += time;
    int r = 2;
    for (int j = 0; j < num_1c; j++) {
        r = V_D4(&list_24[j], time);
        if (r == 4) {
            F_419700(time);
            return 0;
        }
        if (r == 3 || r == 13)
            break;
    }
    F_419700(time);

    if (st == 0) {
        switch (field_30) {
        case 0x258: case 0x261: case 0x262: case 0x265: case 0x269: case 0x26b: case 0x26c:
            field_30 = -1;
            break;
        }
    }
    if (order_28 != -1 && st == 0) {
        switch (order_28) {
        case 0x269: case 0x2bc: case 0x2c5: case 0x2c6: case 0x2c9: case 0x2cf: case 0x2d0:
            F_416D20();
            order_28 = -1;
            break;
        }
    }
    if (unit_04->state_48 > 2)
        return 0;
    if (field_30 == -1 && r != 13 && st == 0) {
        for (int k = 0; k < num_10; k++) {
            if (V_D0(&list_18[k], k) == 1)
                break;
        }
    }
    V_DC();

    if ((st != 1 || unit_04->master_08->cls_16 != 0x14) && t_134 > t_138 && field_30 == -1 &&
        (target_34 == -1 || unit_04->owner_0c->player_id == 0) &&
        (grp == 0 || grp->F_46E810(0) == 1)) {
        t_134 = 0;
        V_D8(1);
    } else if (field_30 == 0x263 || order_28 == 0x2c7 || (grp != 0 && grp->F_46E890() == 1)) {
        if (t_140 > 2000) {
            t_140 = 0;
            V_D8(1);
        }
    } else if ((field_30 != -1 || target_34 != -1) && unit_04->owner_0c->player_id > 0) {
        t_134 = 0;
    }

    if (unit_04->owner_0c->Get_48F970() == 1 && t_144 > t_148)
        F_416EE0();
    return 1;
}

MATCH_FUNC(0x413350)
int UnitAIModule::F_413350_413350(int a1, int a2, int a3, int a4, float a5, float a6, float a7, float a8, int a9, int a10, int a11)
{
    if (unit_04->object_state_48 > 2)
        return 0;
    if (a9 == 0) {
        AddOrder_419350(a1, a2, a3, a4, a5, a6, a7, a8, a10, a11);
        return 1;
    }
    if (a10 == 1)
        AddOrder_419350(unit_04->id_04, order_28, target_34, -1, tx_3c, ty_40, tz_44, range_48, 1, field_2c);
    AddOrder_419350(a1, a2, a3, a4, a5, a6, a7, a8, 1, a11);
    if (a2 != 0x2d9) {
        F_416D20();
        V_54(1);
    }
    F_419700(0);
    V_D0(orders_18, 0);
    return 1;
}

MATCH_FUNC(0x413450)
int UnitAIModule::F_413450_413450(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (unit_04->object_state_48 != 2)
        return 0;
    if (a3 == 0x2bb) {
        if (!Contains(a1))
            return 0;
    } else if (a3 == 0x1fb) {
        if (a4 != action_30)
            return 0;
    } else if (a3 == 0x1fa && a4 == 0x262 && action_30 != a4 && action_30 != 0x268) {
        return 1;
    }
    return AddNote_4195E0(a1, a2, a3, a4, a5, a6);
}

// 0x413510 — slot +0x1C: forward a notify record's six dwords to the class's
// own slot +0x18 (0x413540).
MATCH_FUNC(0x413510)
void UnitAIModule::ForwardNotify_413510(S413Note* n)
{
    Notify_18(n->caller_0, n->recip_4, n->type_8, n->p1_c, n->p2_10, n->p3_14);
}

// 0x413540 — slot +0x18: forward the six notify dwords to the owning player's
// Notify_11C slot; always returns 1.
MATCH_FUNC(0x413540)
int UnitAIModule::Notify_413540(int caller, int recip, int type, int p1, int p2, int p3)
{
    unit_04->owner_0c->Notify_4AE900(caller, recip, type, p1, p2, p3);
    return 1;
}

// 0x413580 — forward attack/convert notes (types 500 / 527) to the unit's group.
MATCH_FUNC(0x413580)
void UnitAIModule::NotifyGroup_413580(S413Note* n)
{
    int g = unit_04->group_id_78;
    if (g == -1)
        return;
    S413Grp* grp = ((S413Grp*)unit_04->owner_0c->world_8c->FindEffect_5EB0F0(g));
    if (grp == 0)
        return;
    switch (n->type_8) {
    case 500:
    case 527:
        grp->F_46FA60(unit_04->id_04, 0, n->caller_0, 0, 0);
    }
}

// One srand exit (goto done / fall-through) keeps seed's priority low enough
// that it stays in its frame slot; VC6 tail-duplicates the exit per path.
MATCH_FUNC(0x4135D0)
void UnitAIModule::F_4135D0_4135D0(float x, float y, char f)
{
    int seed = rand_5FCA45();
    if (g_6642E4 != 1) {
        g_6642E4 = 1;
        if (cols_160 != 0) {
            if (order_28 == 0x2bd && field_4c != -1) {
                RGE_Action_Object* obj = Lookup_419790(field_4c);
                if (obj != 0 && obj->AI_52BDA0() != 0) {
                    g_6642E8 = g_occ_grid_772278->Gather_5DD0B0((int)obj->world_x_38, (int)obj->world_y_3c, (int)obj->master_08->line_of_sight_2c,
                                                       obj->owner_0c->player_id, cols_160, ncols_164, unit_04->owner_0c->stance_d8);
                    goto done;
                }
            }
            int range = (int)unit_04->Get_408BC0();
            int r2 = (int)unit_04->master_08->line_of_sight_2c + 1;
            if (range < r2)
                range = r2;
            g_6642E8 = g_occ_grid_772278->Gather_5DD0B0((int)x, (int)y, range, unit_04->owner_0c->player_id, cols_160, ncols_164,
                                               unit_04->owner_0c->stance_d8);
            if (g_77225C > 0) {
                flag_178 = 1;
                if (f == 1) {
                    if (timer_174 > 10.0f)
                        unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x210, 0, 0, 0);
                    timer_174 = 0;
                }
            } else {
                flag_178 = 0;
            }
        }
    }
done:
    srand_5FCA3B(seed);
}

// 0x413790 — slot +0x24: 1 when the argument is one of the notify types
// 7/9/10/15/8/0x20; 0 otherwise.
MATCH_FUNC(0x413790)
int UnitAIModule::F_413790_413790(int a)
{
    if (a == 7 || a == 9 || a == 0xa || a == 0xf || a == 8 || a == 0x20)
        return 1;
    return 0;
}

MATCH_FUNC(0x4137C0)
int UnitAIModule::F_4137C0_4137C0(int a)
{
    if (mode_168 == 1 || a == 0x258 || a == 0x259 || a == 0x25b || a == 0x25c || a == 0x26a || a == 0x264)
        return 1;
    return 0;
}

#pragma intrinsic(memset)
MATCH_FUNC(0x413810)
int UnitAIModule::PickTarget_413810(Vector3 pt, float range, char noCur, char check, int* ids, int nids, char allTypes,
                         char keep)
{
    RGE_Action_Object* cur;
    float maxr;
    float myRange;
    float w[12];
    int curClass;
    int lo;
    int pass;
    int i;
    int k;
    char wall;
    char slot;
    char siege;
    char flag;
    char found;
    int best;
    S4199Rec* r;
    RGE_Action_Object* o;

    V_20(pt.x, pt.z, 1);
    maxr = F_414AD0_414AD0();
    cur = 0;
    if (target_34 != -1) {
        cur = unit_04->owner_0c->world_8c->GetObject_5EA420(target_34);
        if (cur != 0 && unit_04->owner_0c->IsSelf_4AAEE0(cur->owner_0c->player_id) == 1)
            cur = 0;
    }
    memset(w, 0, sizeof(w));
    for (r = ring_60.prev_2c; r != &ring_60; r = r->prev_2c) {
        unsigned age = unit_04->owner_0c->world_8c->world_time_10 - r->time_8;
        if (age > 60000)
            break;
        if (r->class_1c != -1)
            w[r->class_1c] += (float)(60000 - age) * 0.000016666667f;
    }
    static C_global_662C70 s;
    s.Reset();
    wall = 0;
    if ((targetType_38 == 0x1b || prevTargetType_5C == 0x1b || targetType_38 == 0x27 || prevTargetType_5C == 0x27) && order_28 == 0x2bc)
        wall = 1;
    slot = 1;
    if (V_C8(-1) == 0)
        slot = 0;
    myRange = unit_04->F_474800();
    curClass = -1;
    if (cur != 0) {
        float d = unit_04->Dist_52B460(cur);
        if (d <= unit_04->F_474800() || unit_04->Get_48E2D0() > 0.0f) {
            s.Add_414310((T662Obj*)unit_04, (T662Obj*)cur, d,
                         Classify_411C30(cur->master_08->id_10, cur->master_08->cls_16));
            if (!noCur && d <= range && cur->Get_48E2D0() > 0.0f)
                curClass = Classify_411C30(cur->master_08->id_10, cur->master_08->cls_16);
        }
    }
    if (nids > 0 && ids != 0) {
        for (i = 0; i < nids; i++) {
            if (ids[i] == target_34)
                continue;
            o = W413810()->GetObject_5EA420(ids[i]);
            if (o == 0 || !AcceptsTarget_4C(o))
                continue;
            float d = unit_04->Dist_52B460(o);
            s.Add_414310((T662Obj*)unit_04, (T662Obj*)o, d,
                         Classify_411C30(o->master_08->id_10, o->master_08->cls_16));
        }
    }
    siege = 0;
    {
        short t = unit_04->master_08->cls_16;
        if (t == 0x15 || t == 2 || t == 0x14 || t == 0x16 || t == 0x35)
            siege = 1;
    }
    lo = 2;
    if (unit_04->owner_0c->Get_48F970() == 1)
        lo = 0;
    for (pass = 4; pass >= lo; pass--) {
        if (s.count_1468 >= 0x80)
            break;
        for (i = 0; i < g_77224C[pass]; i++) {
            if (s.count_1468 >= 0x80)
                break;
            int pid = g_772260[pass][i].id;
            if (pid == target_34)
                continue;
            for (k = 0; k < nids; k++)
                if (ids[k] == pid)
                    break;
            if (k < nids)
                continue;
            for (k = 0; k < nevents_194; k++)
                if (events_19C[k].a == pid)
                    break;
            if (k < nevents_194)
                continue;
            o = unit_04->owner_0c->world_8c->GetObject_5EA420(pid);
            if (o == 0 || o->AI_52BDA0() == 0 || o->object_state_48 > 2)
                continue;
            if (unit_04->owner_0c->IsSelf_4AAEE0(o->owner_0c->player_id) == 1)
                continue;
            if (((int)o->inside_obj_20) != 0 || !AcceptsTarget_4C(o))
                continue;
            if (pass == 3 && !V_50(o->master_08->cls_16))
                continue;
            if (!wall) {
                short t = o->master_08->cls_16;
                if (t == 0x1b || t == 0x27)
                    continue;
            }
            if (!allTypes) {
                short t = o->master_08->cls_16;
                if (t == 3 || t == 0x1b || t == 0x34 || t == 0x27 || t == 0x33 || t == 0x36)
                    continue;
            }
            if (unit_04->owner_0c->Get_48F970() == 1 && o->master_08->cls_16 == 0xa
                && o->master_08->id_10 != 0x7e)
                continue;
            if (unit_04->owner_0c->Get_48F970() == 1 && unit_04->master_08->cls_16 != 0x34
                && unit_04->master_08->id_10 != 0x52) {
                short t = o->master_08->cls_16;
                if ((t == 0x15 || t == 2 || t == 0x14 || t == 0x16 || t == 0x35) && !siege)
                    continue;
            }
            float d = unit_04->Dist_52B460(o);
            if (d < unit_04->Slot_12C())
                continue;
            if (d > unit_04->F_474800() && unit_04->Get_48E2D0() == 0.0f)
                continue;
            if (!slot && d > myRange)
                continue;
            if (range > 0.0f && d > range)
                continue;
            if (maxr < d)
                continue;
            k = Classify_411C30(o->master_08->id_10, o->master_08->cls_16);
            if (curClass != -1 && k != curClass)
                continue;
            s.Add_414310((T662Obj*)unit_04, (T662Obj*)o, d, k);
        }
    }
    if (s.count_1468 <= 0)
        return -1;
    if (s.count_1468 == 1 && s.recs_68[0].id_0 == target_34)
        return target_34;
    s.Score_4145D0(w);
    flag = 1;
    {
        short t = unit_04->master_08->id_10;
        if (t == 0x23 || t == 0x1a6 || t == 0x224 || t == 0x1a4 || t == 0x2b3) {
            s.Sort_414720((T662Obj*)unit_04, 0);
            flag = 0;
        } else
            s.Sort_414720((T662Obj*)unit_04, 1);
    }
    found = 0;
    if (s.n_24 < 5 && cur != 0) {
        if (((cur->Get_48E2D0() < 0.0000001f && s.n_24 == 0) || cur->Get_48E2D0() > 0.0f) && !noCur) {
            if (cur->Sum_436B50() > 0.0f
                || (cur->AI_52BDA0() != 0
                    && ((T413810Act*)cur->AI_52BDA0())->V_C0(unit_04->id_04, 1) == 1)
                || s.n_28 <= 0) {
                if (!check || unit_04->Path_48D820(cur->id_04, unit_04->F_474800(), 0, -1, -1, 0) == 1)
                    return cur->id_04;
                found = 1;
            }
        }
    }
    for (i = 0; i < s.count_1468 && i < 3; i++) {
        int id1 = s.recs_68[s.sorted_146c[i]].id_0;
        if (s.recs_68[s.sorted_146c[i]].flag_4 == 0 && s.n_24 > 0 && flag == 1)
            continue;
        if (unit_04->Path_48D8D0(id1, unit_04->F_474800(), 0) == 1)
            return id1;
    }
    best = -1;
    if (!noCur && s.n_24 > 5) {
        best = s.bestId_64;
        if (!check || unit_04->Path_48D820(s.bestId_64, unit_04->F_474800(), 0, -1, -1, found) == 1)
            return s.bestId_64;
        found = 1;
    }
    if (keep == 1 && s.recs_68[s.sorted_146c[0]].id_0 == target_34)
        return target_34;
    if (!check)
        return s.recs_68[s.sorted_146c[0]].id_0;
    for (int j = 0; j < s.count_1468 && j < 3; j++) {
        int id3 = s.recs_68[s.sorted_146c[j]].id_0;
        if (id3 != best && unit_04->Path_48D820(id3, unit_04->F_474800(), 0, -1, -1, found) == 1)
            return id3;
        k = 5000;
        if (!s.recs_68[s.sorted_146c[j]].flag_4)
            k = 10000;
        AddEvent_419200(id3, W413810()->world_time_10 + k);
        found = 1;
    }
    return -1;
}
#pragma function(memset)
#pragma function(memset)

MATCH_FUNC(0x414300)
void M_414300()
{
}

// 0x414310 — record one candidate target of src at distance dist.
MATCH_FUNC(0x414310)
void C_global_662C70::Add_414310(T662Obj* src, T662Obj* tgt, float dist, int idx)
{
    if (src == 0 || src->AI_52BDA0() == 0 || tgt == 0 || tgt->AI_52BDA0() == 0)
        return;
    if (count_1468 >= 0x80)
        return;
    recs_68[count_1468].id_0 = tgt->id_04;
    recs_68[count_1468].dist_c = dist;
    if (idx != -1)
        hits_30[idx]++;
    if (tgt->id_04 != src->AI_52BDA0()->Target_412C00())
        n_20++;
    if (tgt->V_118() > 0.0f) {
        recs_68[count_1468].flag_4 = 1;
        if (dist < best_60) {
            best_60 = dist;
            bestId_64 = tgt->id_04;
        }
        n_24++;
    } else
        recs_68[count_1468].flag_4 = 0;
    if (tgt->V_124() > 0.0f || tgt->AI_52BDA0()->V_C0(src->id_04, 1) == 1)
        n_28++;
    if (src->V_128() >= dist)
        n_2c++;
    if (dist < minD_00)
        minD_00 = dist;
    if (dist > maxD_04)
        maxD_04 = dist;
    float r = tgt->V_120(src);
    if (r <= 0.0000001f) {
        if (src->AI_52BDA0()->V_C0(tgt->id_04, 0) == 1)
            recs_68[count_1468].a_8 = 5.0f;
        else
            recs_68[count_1468].a_8 = 3.4028235e38f;
    } else
        recs_68[count_1468].a_8 = tgt->f_30 / r / src->V_11C();
    if (recs_68[count_1468].a_8 < minA_08)
        minA_08 = recs_68[count_1468].a_8;
    if (recs_68[count_1468].a_8 > maxA_0c)
        maxA_0c = recs_68[count_1468].a_8;
    if (src->AI_52BDA0()->Target_412C00() == tgt->id_04)
        recs_68[count_1468].s4_20 = g_61D880;
    else
        recs_68[count_1468].s4_20 = 0.0f;
    if (tgt->V_118() > 0.0f) {
        if (dist < minD2_10)
            minD2_10 = dist;
        if (dist > maxD2_14)
            maxD2_14 = dist;
        if (recs_68[count_1468].a_8 < minA2_18)
            minA2_18 = recs_68[count_1468].a_8;
        if (recs_68[count_1468].a_8 > maxA2_1c)
            maxA2_1c = recs_68[count_1468].a_8;
    }
    count_1468++;
}

// 0x4145D0 — score every record against the ranges (w = per-class weights).
MATCH_FUNC(0x4145D0)
void C_global_662C70::Score_4145D0(float* w)
{
    float dA = maxA_0c - minA_08;
    float dD = maxD_04 - minD_00;
    float dA2 = maxA2_1c - minA2_18;
    float dD2 = maxD2_14 - minD2_10;
    for (int i = 0; i < count_1468; i++) {
        if (recs_68[i].flag_4 == 1) {
            if (dA2 < 0.0000001f)
                recs_68[i].s1_14 = g_61D884;
            else
                recs_68[i].s1_14 = g_61D884 - (recs_68[i].a_8 - minA2_18) / dA2 * g_61D884;
            if (dD2 < 0.0000001f)
                recs_68[i].s2_18 = g_61D888;
            else
                recs_68[i].s2_18 = g_61D888 - (recs_68[i].dist_c - minD2_10) / dD2 * g_61D888;
        } else {
            if (dA < 0.0000001f)
                recs_68[i].s1_14 = g_61D884;
            else
                recs_68[i].s1_14 = g_61D884 - (recs_68[i].a_8 - minA_08) / dA * g_61D884;
            if (dD < 0.0000001f)
                recs_68[i].s2_18 = g_61D888;
            else
                recs_68[i].s2_18 = g_61D888 - (recs_68[i].dist_c - minD_00) / dD * g_61D888;
        }
        if (recs_68[i].idx_10 != -1)
            recs_68[i].s3_1c = g_61D88C * w[recs_68[i].idx_10];
        else
            recs_68[i].s3_1c = 0.0f;
        recs_68[i].total_24 = recs_68[i].s4_20 + recs_68[i].s1_14 + recs_68[i].s3_1c + recs_68[i].s2_18;
    }
}

#pragma intrinsic(memset)
MATCH_FUNC(0x414720)
void C_global_662C70::Sort_414720(T662Obj* u, char flagged)
{
    int n = 0;
    memset(g_662BF0, 0, sizeof(g_662BF0));
    if (flagged == 1) {
        for (; n < n_24; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || !recs_68[i].flag_4)
                    continue;
                if (bv < recs_68[i].total_24 || best == -1) {
                    bv = recs_68[i].total_24;
                    best = i;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
    if (u->Owner()->Get_48F970() == 1) {
        for (; n < count_1468; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                    continue;
                T662Obj* o = ((T662Obj*)W413810()->GetObject_5EA420(recs_68[i].id_0));
                if (o->V_128() < 0.0000001f)
                    continue;
                if (recs_68[i].total_24 > bv || best == -1) {
                    best = i;
                    bv = recs_68[i].total_24;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
    for (; n < count_1468; n++) {
        int best = -1;
        float bv = 0.0f;
        for (int i = 0; i < count_1468; i++) {
            if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                continue;
            T662Obj* o = ((T662Obj*)W413810()->GetObject_5EA420(recs_68[i].id_0));
            if (o->master_08->class_16 == 0x31)
                continue;
            if (recs_68[i].total_24 > bv || best == -1) {
                best = i;
                bv = recs_68[i].total_24;
            }
        }
        if (best == -1)
            break;
        sorted_146c[n] = best;
        g_662BF0[best] = 1;
    }
    for (; n < count_1468; n++) {
        int best = -1;
        float bv = 0.0f;
        for (int i = 0; i < count_1468; i++) {
            if (g_662BF0[i] == 1 || recs_68[i].flag_4 == 1)
                continue;
            T662Obj* o = ((T662Obj*)W413810()->GetObject_5EA420(recs_68[i].id_0));
            if (o->master_08->class_16 != 0x31)
                continue;
            if (recs_68[i].total_24 > bv || best == -1) {
                best = i;
                bv = recs_68[i].total_24;
            }
        }
        if (best == -1)
            break;
        sorted_146c[n] = best;
        g_662BF0[best] = 1;
    }
    if (flagged == 0) {
        for (; n < n_24; n++) {
            int best = -1;
            float bv = 0.0f;
            for (int i = 0; i < count_1468; i++) {
                if (g_662BF0[i] == 1 || !recs_68[i].flag_4)
                    continue;
                if (bv < recs_68[i].total_24 || best == -1) {
                    bv = recs_68[i].total_24;
                    best = i;
                }
            }
            if (best == -1)
                break;
            sorted_146c[n] = best;
            g_662BF0[best] = 1;
        }
    }
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x414AD0)
float UnitAIModule::F_414AD0_414AD0()
{
    int n = unit_04->owner_0c->world_8c->Get194_5EA3A0();
    if (unit_04->owner_0c->Get_48F970() == 0 || n < 3)
        return unit_04->master_08->line_of_sight_2c + unit_04->master_08->line_of_sight_2c;
    int pct = 100;
    if (g_game_6645c4->Get928_421760() == 1) {
        if (n == 3 && unit_04->owner_0c->f1024 != 100)
            pct = unit_04->owner_0c->f1024;
        else if (n == 4 && unit_04->owner_0c->f1020 != 100)
            pct = unit_04->owner_0c->f1020;
        if (pct > 100) pct = 100;
        else if (pct < 0) pct = 0;
    } else if (n == 3) {
        pct = 75;
    } else if (n == 4) {
        pct = 50;
    }
    float r = pct * unit_04->master_08->line_of_sight_2c * 0.01f;
    if (r < 1.0f)
        return 1.0f;
    return r;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x414BD0 — slot +0x34 twin: reset the unit position, then scan g_77225C rows and
// for each live object compute the unit's V_10C/V_7C distance pair, keeping the
// first/nearest row id (bestRec) by that distance. The out pointer receives the
// best distance; the winner row id is returned.
MATCH_FUNC(0x414BD0)
int UnitAIModule::F_414BD0(float* out)
{
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    float best = 0;
    int bestRec = -1;
    for (int i = 0; i < g_77225C; i++) {
        S412C30Obj* o = (S412C30Obj*)Lookup_419790(g_772270[i * 2]);
        if (o != 0) {
            float d = ((S412C30Obj*)unit_04)->V_7C(o->master_08->attack_count_128, ((int)(TMasterAttack*)o->master_08->attacks_12c),
                                    ((S412C30Obj*)unit_04)->V_10C(o, o->owner_0c, o));
            if (bestRec == -1 || d > best) {
                best = d;
                bestRec = g_772270[i * 2];
            }
        }
    }
    if (out != 0)
        *out = best;
    return bestRec;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x414CA0 — slot +0x34: reset the unit position, then scan g_77225C rows of the
// g_772270 pair table, keeping the first/nearest row id (bestRec) by the object's
// +0x30 range. When the out pointer is non-null the best range goes there; the
// winner row id is returned.
MATCH_FUNC(0x414CA0)
int UnitAIModule::F_414CA0(float* out)
{
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    float best = 0;
    int bestRec = -1;
    for (int i = 0; i < g_77225C; i++) {
        S412C30Obj* o = (S412C30Obj*)Lookup_419790(g_772270[i * 2]);
        if (o != 0) {
            if (bestRec == -1 || o->r_30 < best) {
                best = o->r_30;
                bestRec = g_772270[i * 2];
            }
        }
    }
    if (out != 0)
        *out = best;
    return bestRec;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x414D30 — slot +0x38: walk the +0x9C id array (count +0xA0, cap +0xA8) with
// the At(n) grow accessor; for each id ask the unit's owner world for the object,
// compute Dist_52B460, and keep the first/nearest id by that distance. The out
// pointer receives the best distance; the winner id is returned.
// The first At() goes through a `self` pointer local: that changes the symbol
// ids C2 hashes when it orders the commutative add, giving the original
// [off+arr] SIB order (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x414D30)
int UnitAIModule::NearestTracked_414D30(float* out)
{
    UnitAIModule* self = this;
    int bestId = -1;
    float best = 0;
    for (int i = 0; i < num_a0; i++) {
        int id = self->At(i);
        RGE_Player* owner = unit_04->owner_0c;
        RGE_Game_World* world = owner->world_8c;
        RGE_Action_Object* o = world->GetObject_5EA420(id);
        if (o == 0)
            continue;
        float d = unit_04->Dist_52B460(o);
        if (bestId != -1 && !(d < best))
            continue;
        bestId = At(i);
        best = d;
    }
    if (out != 0)
        *out = best;
    return bestId;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x414F00)
int UnitAIModule::F_414F00_414F00(int type, int side, int state, int id, int hp, int* val)
{
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    int bestId = -1;
    float best = -1.0f;
    int seen[9];
    for (int k = 0; k < 9; k++)
        seen[k] = 0;
    for (int i = 0; i <= 4; i++) {
        for (int j = 0; j < g_77224C[i]; j++) {
            seen[g_772260[i][j].kind_5] = 1;
            if (unit_04->id_04 == g_772260[i][j].id)
                continue;
            RGE_Action_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(g_772260[i][j].id);
            if (obj == 0 || obj->object_state_48 >= 7)
                continue;
            if (side == 0) {
                if (i != 2 && i != 1) continue;
            } else if (side == 2) {
                if (i != 4) continue;
            } else if (side == 3) {
                if (i != 1) continue;
            } else if (side == 1) {
                if (i != 3) continue;
            }
            if (type != -1 && obj->master_08->cls_16 != type)
                continue;
            if (id != -1 && obj->master_08->id_10 != id)
                continue;
            if (state != -1 && obj->object_state_48 != state)
                continue;
            if (hp != -1 && obj->worker_num_4f >= hp)
                continue;
            if (state == 0 && obj->master_08->id_10 == 0x32 && obj->worker_num_4f > 0)
                continue;
            if (type == 0x3a) {
                if (unit_04->owner_0c != obj->owner_0c && obj->object_state_48 == 2)
                    continue;
                if (obj->Get_407BB0() != -1.0f && obj->CurActionType_408C00() == 0x6b)
                    continue;
                if (unit_04->Path_48D820(obj->id_04, 0, 0, -1, -1, 0) == 0)
                    continue;
            }
            if (bestId == -1 || g_772260[i][j].val_4 < best) {
                bestId = g_772260[i][j].id;
                best = g_772260[i][j].val_4;
            }
        }
    }
    g_6642EC = 0;
    for (int m = 1; m < 9; m++)
        if (seen[m] == 1)
            g_6642EC++;
    if (val != 0)
        *val = (int)best;
    return bestId;
}
#pragma function(memset)

#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// 2026-12-21 wave 5: the permuter's fp1 slot pointer removed (unit_04->object_state_48 read in place): 56, same.
// WIP: 56 instructions differ (was 60; permute: field pointer fp1 = &unit_04->state_48, do-while->while(1)+break, ternary->if for phase, ++n; cleaned formatting/parens). Left: remaining register/scheduling differences.
// logic-check 2026-12-16: imms 0x1b0 vs 0x1ac = codegen: frame size, ours one dword slot fewer
// blk-near 2026-12-18: 3 tries + guided_search baseline --force no gain (blk 56);
// swapped cur/t decl order (69), function-scope o (56), removed fp1 local (56).
// slot wave 2026-12-18 (56, unchanged): the missing frame dword is o's spill;
// orig keeps t in eax from `t == cur` into `t->master_08`, so dist takes edx and
// o is spilled around that block. `master->f_2c + 10.0f < dist` gets the eax
// reuse but fld-before-fild (58); master/float locals, cur==t, cur->master_08,
// nesting, (float) cast all 56.
enum { kSymPad415160_0, kSymPad415160_1, kSymPad415160_2, kSymPad415160_3, kSymPad415160_4, kSymPad415160_5, kSymPad415160_6, kSymPad415160_7, kSymPad415160_8, kSymPad415160_9, kSymPad415160_10, kSymPad415160_11, kSymPad415160_12, kSymPad415160_13, kSymPad415160_14, kSymPad415160_15, kSymPad415160_16, kSymPad415160_17, kSymPad415160_18, kSymPad415160_19 };
WIP_FUNC(0x415160)
int UnitAIModule::FindNearbyOfClass_415160(int kind, int id, int maxv, int* out)
{
    int ids[100];
    int phase = 2;
    RGE_Action_Object* cur = unit_04;
    RGE_Action_Object* t = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
    if (id != -1 && t != 0 && (unsigned char)t->Sound_52BEA0() == (unsigned char)unit_04->Sound_52BEA0())
    {
        cur = t;
        phase = 0;
    }
    if (maxv == -1)
    {
        if (phase == 0)
            phase = 1;
        else if (phase == 2)
            phase = 3;
    }
    int n = 0;
    int k = 0;
    char again = 0;
    while (phase <= 3 && n < 100 && k < 30)
    {
        while (1) {
            if (k >= 30)
                break;
            S415Rec* r = (S415Rec*)((C_objlists*)unit_04->owner_0c->map_164)->Nearest_5DD750(
                (int)cur->world_x_38, (int)cur->world_y_3c, (unsigned char)cur->Sound_52BEA0(), kind, ids, n);
            if (r == 0)
                goto done;
            RGE_Action_Object* o = Lookup_419790(r->id_0);
            if (o == 0)
            {
                ids[n] = r->id_0;
                ++n;
            }
            else
            {
                if (unit_04 == cur && r->dist_4 > unit_04->master_08->line_of_sight_2c + 5.0f)
                    goto done;
                if (t == cur && r->dist_4 > t->master_08->line_of_sight_2c + 10.0f)
                    goto done;
                if (unit_04->object_state_48 >= 2 &&
                    (maxv == -1 || (phase != 0 && phase != 2) || o->worker_num_4f < maxv))
                {
                    if (unit_04->Path_48D820(r->id_0, 0, 0, -1, -1, again) == 1)
                    {
                        if (out != 0)
                            *out = r->dist_4;
                        return r->id_0;
                    }
                    again = 1;
                }
                ids[n] = r->id_0;
                n++;
                k++;
            }
            if (!(n < 100)) break;
        }
    done:
        if (phase == 0)
            phase = 1;
        else if (phase == 1)
        {
            cur = unit_04;
            if (maxv == -1) phase = 3; else phase = 2;
        }
        else if (phase == 2)
            phase = 3;
        else if (phase == 3)
            phase = 4;
    }
    return -1;
}
#endif
#pragma function(memset)

#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4153F0)
int UnitAIModule::PickExploreTile_4153F0(int* outx, int* outy, int checkVisited)
{
    if (order_28 != 0x2c1 || *(int*)&tx_3c == (int)0xbf800000 || *(int*)&ty_40 == (int)0xbf800000)
    {
    RGE_Action_Object* u = unit_04;
    int best = -1;
    int ux = (int)u->world_x_38;
    int uy = (int)u->world_y_3c;
    int r = (int)u->master_08->line_of_sight_2c + 3;
    float fr = (float)r;
    int x0 = (int)(u->world_x_38 - fr);
    int x1 = (int)(u->world_x_38 + fr);
    int y0 = (int)(u->world_y_3c - fr);
    int y1 = (int)(u->world_y_3c + fr);
    if (order_28 == 0x2da)
    {
        int tx = (int)tx_3c;
        x0 = tx - 7;
        x1 = tx + 7;
        int ty = (int)ty_40;
        y0 = ty - 7;
        y1 = ty + 7;
    }
    RGE_Player* pl = u->owner_0c;
    S413MapDim* map = ((S413MapDim*)pl->world_8c->map_34);
    int f88 = ((int)pl->visible_88);
    if (x0 < 0)
        x0 = 0;
    if (x1 > map->w_8 - 1)
        x1 = map->w_8 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 > map->h_c - 1)
        y1 = map->h_c - 1;
    int slack = rand_5FCA45() % 3;
    unsigned char zone = unit_04->Sound_52BEA0();
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            if (F_416E20(f88, x, y))
                continue;
            if (zone != (unsigned char)unit_04->Sound_52BDB0(x, y))
                continue;
            if (!unit_04->CanStand_48D580((float)x, (float)y))
                continue;
            if (checkVisited && WasVisited_415700(x, y))
                continue;
            int d = (x - ux) * (x - ux) + (y - uy) * (y - uy);
            if (*(int*)&tx_3c != (int)0xbf800000)
            {
                d = (x - (int)tx_3c) * (x - (int)tx_3c) + d + (y - (int)ty_40) * (y - (int)ty_40);
            }
            if (best == -1 || slack + best > d)
            {
                best = d;
                *outx = x;
                *outy = y;
            }
        }
    }
    if (best != -1)
    {
        RGE_Action_Object* w = unit_04;
        Point3i v;
        v.x = *outx;
        v.y = *outy;
        v.z = (int)w->world_z_40;
        return w->Path_48D790(v, w->master_08->line_of_sight_2c - 1.0f, -1, 0, -1, -1, 0);
    }
    }
    return 0;
}
#endif
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4156B0 — append an (x, y) position pair to the 8-entry +0xAC ring
// (wrapping to 0 at 8) and bump the +0x12C count; always returns 1.
MATCH_FUNC(0x4156B0)
int UnitAIModule::AddVisited_4156B0(int a1, int a2)
{
    if (nvisited_12C >= 8)
        nvisited_12C = 0;
    visited_AC[nvisited_12C].x = a1;
    visited_AC[nvisited_12C].y = a2;
    nvisited_12C++;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415700 — scan the +0xAC position ring for an exact (x, y) pair; 1 when
// found, 0 otherwise.
MATCH_FUNC(0x415700)
int UnitAIModule::WasVisited_415700(int a1, int a2)
{
    for (int i = 0; i < nvisited_12C; i++) {
        if (visited_AC[i].x == a1 && visited_AC[i].y == a2)
            return 1;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x415750)
int UnitAIModule::M_415750(int unused)
{
    (void)unused;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x415760)
int UnitAIModule::F_415760_415760(int a)
{
    prevAction_54 = action_30;
    if (a == 0 || action_30 + 100 == order_28 || order_28 == 0x2c7) {
        prevOrder_50 = order_28;
        order_28 = -1;
        field_2c = -1;
        if (unit_04->master_08->cls_16 != 0x12) {
            hx_16c = unit_04->world_x_38;
            hy_170 = unit_04->world_y_3c;
        }
    }
    unit_04->Slot_1B4();
    action_30 = -1;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4157E0 — gate on a2, look up object a1; fail when it misses or slot
// +0x4C(o) answers 0; else unit V_178(a1,a2)==1 arms 0x258 and targets a1 at
// the found object's +0x38/+0x3C/+0x40, returning 1; 0 otherwise.
MATCH_FUNC(0x4157E0)
int UnitAIModule::F_4157E0(int a1, int a2)
{
    if (a2 != 0 || action_30 == -1) {
        RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
        if (o != 0 && AcceptsTarget_4C(o)) {
            if (unit_04->Slot_178(a1, a2) == 1) {
                SetAction_412BF0(0x258);
                F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
                return 1;
            }
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415870 — fail early when target_34 equals a1; look up object a1 and fail
// when it misses or V_4C(o) answers 0. When a live order exists, pull the unit
// range V_128 and require the unit V_1BC(a1, range, 0,-1,-1,0) to be non-zero.
// Then V_178(a1,1)==1 arms 0x258 and targets a1 at the object's +0x38/+0x3C/
// +0x40, returning 1; 0 otherwise.
MATCH_FUNC(0x415870)
int UnitAIModule::F_415870(int a1)
{
    if (target_34 != a1) {
        RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
        if (o != 0 && AcceptsTarget_4C(o)) {
            if (action_30 == -1 || unit_04->Path_48D820(a1, unit_04->F_474800(), 0, -1, -1, 0) != 0) {
                if (unit_04->Slot_178(a1, 1) == 1) {
                    SetAction_412BF0(0x258);
                    F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415920 — gate on a2 and order 0x265; re-arm +0x54(1), require the unit
// V_18C(a1,a2)==1, then arm 0x265 and set the target via 0x416DA0: a1 at the
// world object's +0x38/+0x3C/+0x40 with its master type when the lookup hits,
// else a1 with -1/no position. Returns 1; 0 on a failed gate.
MATCH_FUNC(0x415920)
int UnitAIModule::F_415920(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x265) {
        V_54(1);
        if (unit_04->Slot_18C(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x265);
            if (o == 0) {
                SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
                return 1;
            }
            SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4159D0 — gate on a2 and order 0x25C; require the unit V_194(a1,a2)==1,
// then arm 0x25C and set the target via 0x416DA0: a1 at the world object's
// +0x38/+0x3C/+0x40 with its master type when the lookup hits, else a1 with
// -1/no position. Returns 1; 0 on a failed gate.
// The success block is an inline helper (Target_4159D0): that boundary gives
// the original's late `push edi` (saved only on the success path).
MATCH_FUNC(0x4159D0)
inline int UnitAIModule::Target_4159D0(int a1, int order)
{
    RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
    SetAction_412BF0(order);
    if (o == 0) {
        SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
        return 1;
    }
    SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
    return 1;
}
int UnitAIModule::F_4159D0(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x25c) {
        if (unit_04->Slot_194(a1, a2) == 1)
            return Target_4159D0(a1, 0x25c);
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415A70 — gate on a2 and arm 0x25b; require unit slot +0x90(a1,a2)==1, then
// target a1 at the world object with the object's type/x/y/z, return 1; 0 on a
// failed gate. Same shape as the 4159D0 family.
// Matched with the same inline Target_4159D0 helper as 0x4159D0.
MATCH_FUNC(0x415A70)
int UnitAIModule::F_415A70(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x25b) {
        if (unit_04->Slot_090(a1, a2) == 1)
            return Target_4159D0(a1, 0x25b);
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415B10 — gate on a2 and order != 0x261; ask unit slot +0x190(a1,a2) for 1,
// arm 0x261, then target a1 with the world object's type/x/y/z, or (-1,0,0,0)
// when the lookup misses. Returns 1; 0 on a failed gate.
MATCH_FUNC(0x415B10)
int UnitAIModule::F_415B10(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x261) {
        if (unit_04->Slot_190(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x261);
            if (o == 0)
                SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
            else
                SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415BB0 — same wrapper for order 0x26a and unit slot +0x198.
MATCH_FUNC(0x415BB0)
int UnitAIModule::F_415BB0(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x26a) {
        if (unit_04->Slot_198(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x26a);
            if (o == 0)
                SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
            else
                SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415C50 — same wrapper for order 0x25a and unit slot +0x19C.
MATCH_FUNC(0x415C50)
int UnitAIModule::F_415C50(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x25a) {
        if (unit_04->Slot_19C(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x25a);
            if (o == 0)
                SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
            else
                SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415CF0 — same wrapper for order 0x267 and unit slot +0x1A0.
MATCH_FUNC(0x415CF0)
int UnitAIModule::F_415CF0(int a1, int a2)
{
    if (a2 != 0 || action_30 != 0x267) {
        if (unit_04->Slot_1A0(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x267);
            if (o == 0)
                SetTarget_416DA0(a1, -1, 0.0f, 0.0f, 0.0f);
            else
                SetTarget_416DA0(a1, o->master_08->cls_16, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415D90 — slot +0x7C: ask the unit's +0x1A4 slot with (a1,a2,a3); when it
// answers 1 arm the +0x30 order to 0x25D and pass (float a1, float a2, 1.0f)
// through 0x416D50, else 0. a3==0 with a live (non -1) order fails early.
MATCH_FUNC(0x415D90)
int UnitAIModule::F_415D90_415D90(int a1, int a2, int a3)
{
    if (a3 != 0 || action_30 == -1) {
        if (unit_04->Slot_1A4(a1, a2, a3) == 1) {
            SetAction_412BF0(0x25d);
            F_416D50(-1, (float)a1, (float)a2, 1.0f);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415E00 — gate on a2==0 && field_30 != -1, ask unit V_1A8(a1,a2) for 1,
// then arm 0x269 and target object a1 with -1/-1/-1; else 0.
MATCH_FUNC(0x415E00)
int UnitAIModule::F_415E00(int a1, int a2)
{
    if (a2 != 0 || action_30 == -1) {
        if (unit_04->Slot_1A8(a1, a2) == 1) {
            SetAction_412BF0(0x269);
            F_416D50(a1, -1.0f, -1.0f, -1.0f);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415E60 — same gate on a4, ask unit V_1B0(a1,a2,a3,a4) for 1, arm 0x266
// and target no object (-1) at (a1,a2,a3); else 0.
MATCH_FUNC(0x415E60)
int UnitAIModule::F_415E60(float a1, float a2, float a3, int a4)
{
    if (a4 != 0 || action_30 == -1) {
        if (unit_04->Slot_1B0(a1, a2, a3, a4) == 1) {
            SetAction_412BF0(0x266);
            F_416D50(-1, a1, a2, a3);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415ED0 — gate on a1 and a live order; require unit V_1AC(a1,a2,a3,z) == 1,
// arm 0x26d and target unit_04->id_04 at the unit itself (or (-1,0,0,0) when the
// unit pointer is null). Returns 1; 0 on a failed gate.
MATCH_FUNC(0x415ED0)
int UnitAIModule::F_415ED0(int a1, float a2, float a3)
{
    if (a1 != 0 || action_30 == -1) {
        if (unit_04->Slot_1AC(a1, a2, a3, unit_04->world_z_40) == 1) {
            RGE_Action_Object* obj = unit_04;
            SetAction_412BF0(0x26d);
            if (obj == 0)
                SetTarget_416DA0(unit_04->id_04, -1, 0.0f, 0.0f, 0.0f);
            else
                SetTarget_416DA0(unit_04->id_04, obj->master_08->cls_16, obj->world_x_38, obj->world_y_3c, obj->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x415F70 — same gate on a2, ask unit V_184(a1,a2) for 1, then arm 0x262 and
// target a1 either at origin (when the world lookup misses) or at the found
// object's +0x38/+0x3C/+0x40; else 0.
MATCH_FUNC(0x415F70)
int UnitAIModule::F_415F70(int a1, int a2)
{
    if (a2 != 0 || action_30 == -1) {
        if (unit_04->Slot_184(a1, a2) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x262);
            if (o == 0)
                F_416D50(a1, 0.0f, 0.0f, 0.0f);
            else
                F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416000 — gate on a3 and a live order; ask unit V_180(a1,a2,a3) for 1, arm
// 0x262, then target a1 either at origin (world lookup miss) or at the found
// object's +0x38/+0x3C/+0x40. Returns 1; 0 on a failed gate.
MATCH_FUNC(0x416000)
int UnitAIModule::F_416000(int a1, int a2, int a3)
{
    if (a3 != 0 || action_30 == -1) {
        if (unit_04->Attack_436240(a1, a2, a3) == 1) {
            RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
            SetAction_412BF0(0x262);
            if (o == 0)
                F_416D50(a1, 0.0f, 0.0f, 0.0f);
            else
                F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x416090)
int UnitAIModule::F_416090_416090(float x, float y, float z, int a4, int a5, int a6)
{
    if (a5 != 0 || action_30 == -1) {
        if (unit_04->M_407C30(x, y, z, *(float*)&a4, a5, a6) == 1) {
            SetAction_412BF0(0x262);
            F_416D50(-1, x, y, z);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x416100)
int UnitAIModule::MoveTo_416100(float x, float y, float z, int a4)
{
    if (a4 == 0 && action_30 != -1)
        return 0;
    if (x < 0.0f)
        x = 0.0f;
    else if (x >= ((M416100*)unit_04->owner_0c->world_8c->map_34)->w_08)
        x = ((M416100*)unit_04->owner_0c->world_8c->map_34)->w_08 - 1.0f;
    if (y < 0.0f)
        y = 0.0f;
    else if (y >= ((M416100*)unit_04->owner_0c->world_8c->map_34)->h_0c)
        y = ((M416100*)unit_04->owner_0c->world_8c->map_34)->h_0c - 1.0f;
    for (int i = 0; i < 5; i++) {
        if (unit_04->CanStand_48D580(x, y) == 1)
            break;
        if (rand_5FCA45() % 2)
            x += rand_5FCA45() % 4;
        else
            x -= rand_5FCA45() % 4;
        if (rand_5FCA45() % 2)
            y += rand_5FCA45() % 4;
        else
            y -= rand_5FCA45() % 4;
        if (x < 0.0f)
            x = 0.0f;
        else if (x >= ((M416100*)unit_04->owner_0c->world_8c->map_34)->w_08)
            x = ((M416100*)unit_04->owner_0c->world_8c->map_34)->w_08 - 1.0f;
        if (y < 0.0f)
            y = 0.0f;
        else if (y >= ((M416100*)unit_04->owner_0c->world_8c->map_34)->h_0c)
            y = ((M416100*)unit_04->owner_0c->world_8c->map_34)->h_0c - 1.0f;
    }
    if (unit_04->M_407C30(x, y, z, 0, a4, 0) == 1) {
        SetAction_412BF0(0x262);
        F_416D50(-1, x, y, z);
        return 1;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416360 — slot +0x9C: move next to (x, y): clamp to the map, try the tile
// under the point, then walk the 8 tiles 2 apart around it (a closer one is
// skipped with the next step unless a4) until unit slot +0x1C0 accepts one;
// then order slot +0x17C there and remember it (0x262, 0x416D50).
// WIP: RA only (same length -1 byte): orig this=ebp, pos.x=esi, pos.y=edi,
// u/i=ebx; ours this=esi (prio 87 vs pos 85), pos.x=ebx, u/i=ebp. Tried: i/d
// order, case-0 fallthrough (worse layout), for-loop, no u local, permute.
// W9-3 ralog: this prio 87 is coloured before pos.x/pos.y (85) and u (80), so it
// takes esi; the orig needs this last (ebp). Pure register rename (89 lines).
// Matched with Scripts/permute (parenthesised width subtraction, duplicated merged switch case bodies, swapped 0.5f + pos.x).
MATCH_FUNC(0x416360)
int UnitAIModule::MoveNear_416360(float x, float y, float z, int a4, int a5)
{
    if (a5 == 0 && action_30 != -1)
        return 0;
    if (x < 0.0f)
        x = 0.0f;
    else if (x >= ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->w_8)
        x = (((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->w_8 - 1.0f);
    if (y < 0.0f)
        y = 0.0f;
    else if (y >= ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->h_c)
        y = ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->h_c - 1.0f;
    Point3i pos;
    pos.x = (int)x;
    pos.y = (int)y;
    RGE_Action_Object* u = unit_04;
    pos.z = (int)u->world_z_40;
    if (u->Path_48D790(pos, 0.0f, -1, 0, -1, -1, 0) == 0) {
        int i = -1;
        float d = unit_04->Dist_52B510(x, y, unit_04->world_z_40);
        while (1) {
            i++;
            switch (i) {
            case 0: pos.x -= 2; pos.y -= 2; break;
            case 1: pos.x += 2; break; case 2: pos.x += 2; break;
            case 3: pos.y += 2; break; case 4: pos.y += 2; break;
            case 5: pos.x -= 2; break; case 6: pos.x -= 2; break;
            case 7: pos.y -= 2; break;
            default: return 0;
            }
            if (pos.x < 0)
                pos.x = 0;
            else if (pos.x >= ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->w_8)
                pos.x = ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->w_8 - 1;
            if (pos.y < 0)
                pos.y = 0;
            else if (pos.y >= ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->h_c)
                pos.y = ((S413MapDim*)unit_04->owner_0c->world_8c->map_34)->h_c - 1;
            if (a4 == 0 && unit_04->Dist_52B510(0.5f + pos.x, pos.y + 0.5f, unit_04->world_z_40) < d) {
                i++;
                continue;
            }
            if (unit_04->Path_48D790(pos, 0.0f, -1, 0, -1, -1, 0) == 1)
                break;
        }
    }
    if (unit_04->M_407C30(pos.x + 0.5f, pos.y + 0.5f, z, 0, a5, 0) == 1) {
        SetAction_412BF0(0x262);
        F_416D50(-1, x, y, z);
        return 1;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// The first loop reads the id through a named field pointer `pa` (symbol id 7,
// so its [pa] hash beats the strength-reduced offset): the original
// [arr+off] SIB order (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x416610)
int UnitAIModule::Flee_416610(int a, int id)
{
    if ((stance_169 == 2 || stance_169 == 3) && unit_04->owner_0c->player_id != 0)
        return 0;
    if (a == 0 && action_30 != -1)
        return 0;
    char flag = 0;
    int lead = -1;
    float sx = 0.0f;
    int** pa = &arr_9c;
    float sy = 0.0f;
    for (int i = 0; i < num_a0; i++) {
        At(i);
        int v = *(int*)((char*)*pa + i * 4);
        RGE_Action_Object* o = W419B20(unit_04)->GetObject_5EA420(v);
        if (o != 0) {
            sx += o->world_x_38 - unit_04->world_x_38;
            sy += o->world_y_3c - unit_04->world_y_3c;
            if (o->master_08->cls_16 == 0x16) {
                flag = 1;
                if (lead == -1)
                    lead = o->id_04;
            }
        }
    }
    if (num_a0 == 0 && id != unit_04->id_04) {
        RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
        if (o != 0) {
            sx += o->world_x_38 - unit_04->world_x_38;
            sy += o->world_y_3c - unit_04->world_y_3c;
        }
    }
    int type = unit_04->master_08->cls_16;
    if (unit_04->owner_0c->Get_48F970() == 1 && unit_04->Get_48E2D0() > 0.0f && type != 0x15 && type != 2 &&
        type != 0x14 && type != 0x16 && type != 0x35 && type != 3 && type != 0x34 && type != 0x1b &&
        type != 0x27 && type != 0x36 && flag == 1 && id == -1) {
        V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
        for (int j = 0; j < g_772250[0]; j++) {
            int oid = g_772264[0][j].id;
            if (unit_04->id_04 != oid) {
                RGE_Action_Object* p = Lookup_419790(oid);
                if (p != 0) {
                    int t = p->master_08->cls_16;
                    if (p->AI_52BDA0() != 0 && p->object_state_48 <= 2 && !(p->Get_48E2D0() < 1e-7f) && t != 3 &&
                        t != 0x34 && t != 0x1b && t != 0x27 && t != 0x36 &&
                        ((T416610Act*)p->AI_52BDA0())->Get_5BF820() == -1 && !p->HasAction_4089C0())
                        ((UnitAIModule*)p->AI_52BDA0())->Flee_A0(1, lead);
                }
            }
        }
    }
    float r = unit_04->Get_48E2D0() * 2.0f;
    if (unit_04->owner_0c->Get_48F970() == 1 && unit_04->master_08->cls_16 == 0x14)
        r = 10.0f;
    float len = (float)sqrt(sx * sx + sy * sy);
    if (len < 1e-7f) {
        sx = rand_5FCA45() * 6.1037019e-05f - 1.0f;
        sy = rand_5FCA45() * 6.1037019e-05f - 1.0f;
        len = (float)sqrt(sx * sx + sy * sy);
    }
    float nx = sx / len;
    float x = -(nx * r);
    x += unit_04->world_x_38;
    float ny = sy / len;
    float y = -(ny * r);
    y += unit_04->world_y_3c;
    if (unit_04->owner_0c->player_id != 0 && stance_169 == 1 && unit_04->group_id_78 == -1) {
        float ddx = hx_16c - x;
        float ddy = hy_170 - y;
        if ((float)sqrt(ddx * ddx + ddy * ddy) > 5.0f) {
            x = nx * -5.0f;
            x += hx_16c;
            y = ny * -5.0f;
            y += hy_170;
        }
    }
    return V_98(x, y, unit_04->world_z_40, 1);
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416AC0 — gate on a3 and a live order; fail early when the world lookup for
// a1 misses. Arm 0x264, target a1 at the object's +0x38/+0x3C/+0x40, store
// a2 into +0x48 range, and when the unit distance to the object differs from
// that range ask this's +0x90 slot (target_34, range, 1). Returns 1/0.
// The range is re-read into a local after the distance call (the original
// reloads +0x48 into the dead a3 slot for the compare and the call).
MATCH_FUNC(0x416AC0)
int UnitAIModule::F_416AC0(int a1, float a2, int a3)
{
    if (a3 == 0 && action_30 != -1)
        return 0;
    RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
    if (o == 0)
        return 0;
    SetAction_412BF0(0x264);
    F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
    range_48 = a2;
    float d = unit_04->Dist_52B460(o);
    float r = range_48;
    if (d > r)
        V_90(target_34, r, 1);
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416B60 — gate on a3 and a live order; fail early when the world lookup for
// a1 misses. Arm 0x259, target a1 at the object's +0x38/+0x3C/+0x40, store a1
// into +0x4c and a2 into +0x48 range, return 1; 0 on a failed gate.
MATCH_FUNC(0x416B60)
int UnitAIModule::F_416B60(int a1, float a2, int a3)
{
    if (a3 == 0 && action_30 != -1)
        return 0;
    RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(a1);
    if (o == 0)
        return 0;
    SetAction_412BF0(0x259);
    F_416D50(a1, o->world_x_38, o->world_y_3c, o->world_z_40);
    field_4c = a1;
    range_48 = a2;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416BE0 — gate on a4 and a live order. Arm 0x259 and target no object (-1)
// at (a1, a2, unit z); then clear +0x4c and store a3 into +0x48 range. Returns
// 1; 0 on a failed gate.
MATCH_FUNC(0x416BE0)
int UnitAIModule::F_416BE0(float a1, float a2, float a3, int a4)
{
    if (a4 == 0 && action_30 != -1)
        return 0;
    SetAction_412BF0(0x259);
    F_416D50(-1, a1, a2, unit_04->world_z_40);
    field_4c = -1;
    range_48 = a3;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416C40 — gate on a4 and a live order; require unit V_178(a1,a4)==1, then
// arm 0x26e and target a1 at (a2,a3,1.0f). Returns 1; 0 on a failed gate.
MATCH_FUNC(0x416C40)
int UnitAIModule::F_416C40(int a1, int a2, int a3, int a4)
{
    if (a4 != 0 || action_30 == -1) {
        if (unit_04->Slot_178(a1, a4) == 1) {
            SetAction_412BF0(0x26e);
            F_416D50(a1, (float)a2, (float)a3, 1.0f);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416CB0 — gate on a3 and a live order; require unit slot +0x1A4(a1,a2,a3)==1,
// then arm 0x26f and target -1 at (float a2, float a3, 1.0f). Returns 1; 0 on a
// failed gate.
MATCH_FUNC(0x416CB0)
int UnitAIModule::F_416CB0(int a1, int a2, int a3)
{
    if (a3 != 0 || action_30 == -1) {
        if (unit_04->Slot_1A4(a1, a2, a3) == 1) {
            SetAction_412BF0(0x26f);
            F_416D50(-1, (float)a1, (float)a2, 1.0f);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

// 0x416D20 / 0x416D50 — unit-AI (UnitAIModule) target snapshot/reset and set.
MATCH_FUNC(0x416D20)
void UnitAIModule::F_416D20()
{
    if (target_34 == -1)
        return;
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = -1;
    targetType_38 = -1;
    tx_3c = -1.0f;
    ty_40 = -1.0f;
    tz_44 = -1.0f;
}

// Snapshot the current target, then aim at object `id` at (x, y, z); the
// +0x38 slot takes the object's master type word when it exists.
MATCH_FUNC(0x416D50)
void UnitAIModule::F_416D50(int id, float x, float y, float z)
{
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = id;
    tx_3c = x;
    ty_40 = y;
    tz_44 = z;
    RGE_Action_Object* o = ((RGE_Static_Object*)unit_04)->owner_0c->world_8c->GetObject_5EA420(id);
    if (o != 0)
        targetType_38 = o->master_08->cls_16;
}

#pragma intrinsic(memset)
// 0x416DA0 — save the old target_34/field_38 pair into +0x58/+0x5c, then store
// the five arguments into +0x34/+0x38/+0x3C/+0x40/+0x44. Real owner is this
// class: 415920/4159D0 call it as a this-call.
MATCH_FUNC(0x416DA0)
void UnitAIModule::SetTarget_416DA0(int a1, int a2, float a3, float a4, float a5)
{
    int old34 = target_34;
    int old38 = targetType_38;
    prevTarget_58 = old34;
    prevTargetType_5C = old38;
    target_34 = a1;
    targetType_38 = a2;
    tx_3c = a3;
    ty_40 = a4;
    tz_44 = a5;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416DE0 — scan the +0x160 column-id array (count +0x164) for v; 1 when
// found, 0 otherwise.
MATCH_FUNC(0x416DE0)
int UnitAIModule::F_416DE0(int v)
{
    for (int i = 0; i < ncols_164; i++) {
        if (cols_160[i] == v)
            return 1;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416E20 — relation flags for (x, y) from the g_77227c[y][x] table; 0xF when
// the +0x124 mask matches, 0x80 when the +0x120 mask matches, else 0.
// Returns unsigned char (the original masks with `and edx, 0x80`, not -0x80).
MATCH_FUNC(0x416E20)
unsigned char UnitAIModule::F_416E20(int a, int x, int y)
{
    int v = g_77227c[y][x];
    if (unit_04->owner_0c->mask_124 & v)
        return 0xf;
    if (unit_04->owner_0c->mask_120 & v)
        return 0x80;
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x416E60 — re-arm the +0x138 timer with a random delay in [3p/4, 5p/4)
// of the +0x13C period.
MATCH_FUNC(0x416E60)
void UnitAIModule::ResetTimer_416E60()
{
    timer_138 = rand_5FCA45() % (period_13c >> 1) + (period_13c * 3 >> 2);
}
#pragma function(memset)

#pragma intrinsic(memset)
// Random delay in [3t/4, 5t/4) (t at least 1000) for the +0x188 timer.
MATCH_FUNC(0x416E90)
void UnitAIModule::F_416E90_416E90(unsigned int t)
{
    if (t < 1000)
        t = 1000;
    field_188 = rand_5FCA45() % (t >> 1) + (t * 3 >> 2);
}
#pragma function(memset)

MATCH_FUNC(0x416ED0)
void __cdecl sub_416ED0()
{
    sub_419700(0);
}

#pragma intrinsic(memset)
// Re-announce (notify 0x20D) every tracked object: all of list 0 that is not
// type 0xF, then lists 4..n (n = 2 with 0x48F970 set, else 3) in states 0..2.
// The rand() state is saved around it and the +0x148 timer re-armed.
MATCH_FUNC(0x416EE0)
void UnitAIModule::F_416EE0_416EE0()
{
    int i, j;
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    int seed = rand_5FCA45();
    int me = unit_04->id_04;
    int player = unit_04->owner_0c->player_id;
    RGE_Game_World* world = unit_04->owner_0c->world_8c;
    for (j = 0; j < g_77224C[0]; j++) {
        RGE_Action_Object* obj = world->GetObject_5EA420(g_772260[0][j].id);
        if (obj != 0 && obj->master_08->cls_16 != 0xf)
            unit_04->owner_0c->Notify_4AE900(me, player, 0x20d, obj->id_04, 0, 0);
    }
    int n = unit_04->owner_0c->Get_48F970() ? 2 : 3;
    for (i = 4; i >= n; i--) {
        for (j = 0; j < g_77224C[i]; j++) {
            RGE_Action_Object* obj = world->GetObject_5EA420(g_772260[i][j].id);
            if (obj != 0 && obj->object_state_48 <= 2)
                unit_04->owner_0c->Notify_4AE900(me, player, 0x20d, obj->id_04, 0, 0);
        }
    }
    srand_5FCA3B(seed);
    field_144 = 0;
    field_148 = rand_5FCA45() % 1000 + 4000;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x417040 — collect up to `max` candidate target ids into ids[*count..]:
// player 0 = the gaia list (row 0, type 10 only), else rows 4..2 filtered by
// owner (-1 = any; row 3 also by V_50(type)), skipping ids already listed.
MATCH_FUNC(0x417040)
void UnitAIModule::CollectTargets_417040(int player, int* ids, int* count, int max)
{
    RGE_Game_World* w = unit_04->owner_0c->world_8c;
    if (ids == 0 || *count >= max)
        return;
    int start = *count;
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    if (player == 0) {
        for (int i = 0; i < g_77224C[0]; i++) {
            RGE_Action_Object* o = w->GetObject_5EA420(g_772260[0][i].id);
            if (o == 0 || o->object_state_48 > 2 || o->master_08->cls_16 != 10)
                continue;
            if (start > 0) {
                int j;
                for (j = 0; j < *count; j++)
                    if (ids[j] == g_772260[0][i].id)
                        break;
                if (j < *count)
                    continue;
            }
            ids[*count] = g_772260[0][i].id;
            if (++*count >= max)
                return;
        }
        return;
    }
    for (int k = 4; k > 1; k--) {
        for (int i = 0; i < g_77224C[k]; i++) {
            RGE_Action_Object* o = w->GetObject_5EA420(g_772260[k][i].id);
            if (o == 0 || o->object_state_48 > 2)
                continue;
            if (player != -1 && o->owner_0c->player_id != player)
                continue;
            if (k == 3 && !V_50(o->master_08->cls_16))
                continue;
            if (start > 0) {
                int j;
                for (j = 0; j < *count; j++)
                    if (ids[j] == g_772260[k][i].id)
                        break;
                if (j < *count)
                    continue;
            }
            ids[*count] = g_772260[k][i].id;
            if (++*count >= max)
                return;
        }
    }
}
#pragma function(memset)

#pragma intrinsic(memset)
// Head home (+0x16C/+0x170) when away from it.
// 0x417220 — scan the +0x18 order list (count +0x10) for a record whose
// +0x04 type equals a1; 1 when found, 0 otherwise.
MATCH_FUNC(0x417220)
int UnitAIModule::HasOrderType_417220(int a1)
{
    for (int i = 0; i < norders_10; i++) {
        if (orders_18[i].type_4 == a1)
            return 1;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x417250)
void UnitAIModule::CallForHelp_417250(int id)
{
    RGE_Action_Object* t = Lookup_419790(id);
    if (t == 0)
        return;
    V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
    for (int i = 1; i <= 2; i++) {
        for (int j = 0; j < g_77224C[i]; j++) {
            if (unit_04->id_04 == g_772260[i][j].id)
                continue;
            RGE_Action_Object* o = Lookup_419790(g_772260[i][j].id);
            if (o == 0 || o->AI_52BDA0() == 0 || o->owner_0c == 0 || o->object_state_48 > 2)
                continue;
            short type = o->master_08->cls_16;
            if (type == 1 || type == 3 || type == 0x15 || type == 0x12 || type == 0x14 ||
                type == 2 || type == 0x1b || type == 0x27 || type == 0x13)
                continue;
            if (o->AI_52BDA0() && !((UnitAIModule*)o->AI_52BDA0())->AcceptsTarget_4C(t))
                continue;
            if (t->owner_0c->player_id != 0 && type == 4)
                continue;
            if (o->owner_0c->player_id != unit_04->owner_0c->player_id &&
                !o->owner_0c->IsSelf_4AAEE0(unit_04->owner_0c->player_id))
                continue;
            if (unit_04->Dist_52B460(o) > 3.0f)
                continue;
            if (((S417250Get*)o->AI_52BDA0())->Get_5BF820() != -1)
                continue;
            if (o->HasAction_4089C0() == 1)
                continue;
            if (((UnitAIModule*)o->AI_52BDA0())->Order_412BD0() != -1)
                continue;
            if (((S417250Get*)o->AI_52BDA0())->GetCurrentPanel_49F620() > 0)
                continue;
            if (((UnitAIModule*)o->AI_52BDA0())->Target_412C00() != -1)
                continue;
            if (o->Path_48D820(id, o->F_474800(), 0, -1, -1, 0))
                ((UnitAIModule*)o->AI_52BDA0())->Attack_58(id, 1);
        }
    }
}
#endif
#pragma function(memset)

#ifndef MATCHED_NATIVE
// 0x4174A0 — method_001: store the stance byte and the unit's x/y as the
// +0x16C/+0x170 floats, then on stance 3 with either of the two town
// coordinates call slot +0x54(1) and reset the snapshot.
MATCH_FUNC(0x4174A0)
void UnitAIModule::SetStance_4174A0(char a1)
{
    stance_169 = a1;
    RGE_Action_Object* u = unit_04;
    hx_16c = u->world_x_38;
    hy_170 = u->world_y_3c;
    if (a1 == 3 && (order_28 == 0x2bc || action_30 == 0x258)) {
        V_54(1);
        F_416D20();
    }
}
#endif

#pragma intrinsic(memset)
MATCH_FUNC(0x4174F0)
int UnitAIModule::F_4174F0_4174F0()
{
    if (unit_04->Dist_52B510(hx_16c, hy_170, unit_04->world_z_40) > 1.0f) {
        // 4th argument is really the float 1.0f (V_17C's view types it int).
        if (unit_04->M_407C30(hx_16c, hy_170, unit_04->world_z_40, 1.0f, 1, 0) == 1) {
            SetAction_412BF0(0x262);
            return 1;
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x417560 — slot +0xC4: return one of the five cached name strings by index
// (0..3), or the shared default address for anything larger.
MATCH_FUNC(0x417560)
char* UnitAIModule::Name_417560(int a1)
{
    switch (a1) {
    case 0: return (char*)0x64d338;
    case 1: return (char*)0x64d4a4;
    case 2: return (char*)0x64d498;
    case 3: return (char*)0x64d48c;
    default: return (char*)0x64d074;
    }
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4175B0 — returns 1 only when flag_178 == 1, the +0xa0 entry count is 0
// and field_30 is -1; 0 otherwise.
MATCH_FUNC(0x4175B0)
int UnitAIModule::F_4175B0()
{
    if (flag_178 == 1 && num_a0 == 0 && action_30 == -1)
        return 1;
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x4175E0)
int UnitAIModule::F_4175E0_4175E0(int id)
{
    if (g_game_6645c4->world_41C->GetObject_5EA420(id) == 0 && id != -1)
        return 0;
    if (unit_04->group_id_78 != -1) {
        S413Grp* grp = ((S413Grp*)unit_04->owner_0c->world_8c->FindEffect_5EB0F0(unit_04->group_id_78));
        if (grp != 0) {
            if (grp->F_46E810(1) == 0)
                return 0;
            if (grp->field_f4 != 0)
                return grp->F_46C770(unit_04->id_04, id);
            return 1;
        }
    }
    if (order_28 == -1 && stance_169 != 0 && stance_169 != 1)
        return 0;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x417690)
int UnitAIModule::F_417690_417690(S413Ord* o, int idx)
{
    int r = 0;
    switch (o->type_4) {
    case 0x2c2:
        F_416D20();
        V_54(1);
        r = 1;
        goto done;
    case 0x2bc:
        r = Attack_58(o->id_c, 1);
        break;
    case 0x2d9:
        r = V_5C(o->id_c);
        break;
    case 0x2bd:
        if (unit_04->master_08->id_10 == 0x80)
            goto out;
        if (o->id_c != -1)
            r = V_A8(o->id_c, o->r_20, 1);
        else
            r = V_AC(o->x_14, o->y_18, o->r_20, 1);
        break;
    case 0x2ce:
        r = V_70(o->id_c, 1);
        break;
    case 0x2d1:
        r = V_84(1, o->x_14, o->y_18);
        break;
    case 0x2d2:
        r = V_B0(o->id_c, (int)o->x_14, (int)o->y_18, 1);
        break;
    case 0x2d3:
        r = V_B4((int)o->x_14, (int)o->y_18, 1);
        break;
    case 0x2c1:
        r = V_7C((int)o->x_14, (int)o->y_18, 1);
        break;
    case 0x2da:
        r = V_7C((int)o->x_14, (int)o->y_18, 1);
        SetAction_412BF0(0x276);
        break;
    case 0x2be:
        r = V_74(o->id_c, 1);
        break;
    case 0x2c6:
    case 0x2d4:
        r = V_8C(o->x_14, o->y_18, o->z_1c, o->r_20, 1, 0);
        break;
    case 0x2c8:
        r = V_A4(o->id_c, o->r_20, 1);
        break;
    case 0x2cd:
        r = V_80(o->id_c, 1);
        break;
    case 0x2ca:
        r = V_88(o->x_14, o->y_18, o->z_1c, 1);
        break;
    case 0x2bf:
        r = V_6C(o->id_c, 1);
        break;
    case 0x2c0:
        r = V_68(o->id_c, 1);
        break;
    case 0x2d8:
        r = 1;
        action_30 = 0x274;
        order_28 = 0x2d8;
        goto done;
    case 0x2c5:
        r = V_64(o->id_c, 1);
        break;
    case 0x2c9:
        r = V_60(o->id_c, 1);
        break;
    case 0x2c7:
        r = 0;
        goto out;
    case 0x2c3:
        r = Flee_A0(1, -1);
        break;
    default:
        goto out;
    }
    if (r == 1) {
done:
        int t = o->type_4;
        if (t == 0x2c2) {
            order_28 = -1;
            field_2c = -1;
        } else {
            if (t == 0x2d9)
                order_28 = 0x2bc;
            else if (t == 0x2bc && unit_04->master_08->id_10 == 0x7d) {
                order_28 = -1;
                target_34 = -1;
            } else
                order_28 = t;
            field_2c = o->f_8;
        }
    }
out:
    if (idx >= 0 && idx < norders_10 && orders_18 != 0) {
        for (int j = idx; j < norders_10 - 1; j++) {
            orders_18[j].f_0 = orders_18[j + 1].f_0;
            orders_18[j].type_4 = orders_18[j + 1].type_4;
            orders_18[j].f_8 = orders_18[j + 1].f_8;
            orders_18[j].id_c = orders_18[j + 1].id_c;
            orders_18[j].f_10 = orders_18[j + 1].f_10;
            orders_18[j].x_14 = orders_18[j + 1].x_14;
            orders_18[j].y_18 = orders_18[j + 1].y_18;
            orders_18[j].z_1c = orders_18[j + 1].z_1c;
        }
        norders_10--;
    }
    return r == 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
WIP_FUNC(0x417A40)
int UnitAIModule::Notify_417A40(S417A40Notify* n, unsigned long time)
{
    S417A40AI* self = (S417A40AI*)this;
    int caller;
    int busy = 0;
    S417A40Grp* grp = 0;
    if (self->unit_04->field_78 != -1) {
        grp = ((S417A40Grp*)self->unit_04->owner_0c->world_8c->FindEffect_5EB0F0(self->unit_04->field_78));
        if (grp != 0 && (grp->F_46E810(0) == 0 || grp->field_f4 == 1))
            busy = 1;
    }
    S417A40Obj* tgt = 0;
    if (self->target_34 > -1)
        tgt = ((S417A40Obj*)self->unit_04->owner_0c->world_8c->GetObject_5EA420(self->target_34));

    switch (n->type_8) {
    case 500:
    case 527: {
        int already = self->Contains(n->caller_0);
        self->V_1C(n);
        self->F_413580(n);
        self->unit_04->owner_0c->Notify_4AE900(self->unit_04->id_04, self->unit_04->id_04, 0x201, n->caller_0, 0, 0);
        self->AddUnique(n->caller_0);
        self->unit_04->V_108(1);
        if (n->p2_10 <= 0) {
            self->unit_04->owner_0c->Notify_4AE900(self->unit_04->id_04, self->unit_04->id_04, 0x209, n->caller_0, 0, 0);
            self->F_419700(time);
            return 4;
        }
        S417A40Obj* obj = self->Lookup_419790(n->caller_0);
        if (obj == 0)
            break;
        if (self->unit_04->owner_0c->IsSelf_4AAEE0(obj->owner_0c->player_id) == 1)
            break;
        if (!already && self->unit_04->owner_0c->Get_48F970() == 0 && self->target_34 != n->caller_0 && !busy)
            self->F_417250(n->caller_0);
        if (self->field_30 == 600 && self->target_34 == n->caller_0)
            break;
        if (self->order_28 != -1 && self->order_28 != 0x2C7 && self->unit_04->owner_0c->Get_48F970() == 0)
            break;
        if (grp != 0 && U417A40(self)->owner_0c->Get_48F970() == 0 && grp->F_46E810(1) == 0)
            break;
        if (self->unit_04->owner_0c->Get_48F970() == 1 && self->order_28 == 0x2C1 && obj->owner_0c->player_id != 0)
            break;
        caller = n->caller_0;
        if (self->field_18c == -1)
            self->field_18c = self->F_413810(tgt != 0 ? tgt->Pos_23C(0, 0, 0, &caller, 1, 1, 0)
                                                      : self->unit_04->Pos_23C(0, 0, 0, &caller, 1, 1, 0));
        if (self->field_18c == -1 && self->target_34 == -1 && self->order_28 == -1 && self->field_30 == -1) {
            if (self->unit_04->V_118() < 0.0000001f)
                break;
            return self->V_A0(1, -1) == 1 ? 3 : 2;
        }
        if (self->field_18c != n->caller_0)
            break;
        int tmp1 = n->caller_0;
        int r = self->unit_04->V_1BC(tmp1, self->unit_04->V_128(), 0, -1, -1, 0);
        if (tgt == 0) {
            if (r == 1) {
                if (self->order_28 == 0x2C7)
                    self->F_419820();
                if (self->V_58(n->caller_0, 1) == 1)
                    self->order_28 = -1;
                return 3;
            }
            if (self->field_30 != 0x262)
                self->V_A0(1, -1);
            return 3;
        }
        if (r == 0)
            break;
        short t = tgt->master_08->cls_16;
        if ((t == 3 || t == 0x1B || t == 0x34) && self->unit_04->owner_0c->Get_48F970() == 0) {
            if (self->order_28 == 0x2C7)
                self->F_419820();
            if (self->V_58(n->caller_0, 1) == 1)
                self->order_28 = -1;
            return 3;
        }
        if (self->unit_04->owner_0c->Get_48F970() != 1)
            break;
        if (tgt->master_08->id_10 == 0x114)
            break;
        if (tgt->master_08->cls_16 == 0x34 && obj->master_08->cls_16 == 0x34)
            break;
        if (obj->master_08->type == 0x3C)
            break;
        if (obj->master_08->cls_16 == 0x34) {
            short ut = self->unit_04->master_08->cls_16;
            if (ut != 0xD && ut != 0x36 && ut != 0x16)
                break;
        }
        char tgtAct = tgt->Act_52BDA0() != 0 && tgt->Act_52BDA0()->V_C0(U417A40(self)->id_04, 1) != 0;
        if ((tgt->V_124() == 0.0f || self->unit_04->V_120(tgt) == 0.0f) && !tgtAct && r == 1) {
            if (self->order_28 == 0x2C7)
                self->F_419820();
            if (self->V_58(n->caller_0, 1) == 1)
                self->order_28 = -1;
        }
        float d1 = tgt->V_120(self->unit_04);
        float q1;
        if (d1 > 0.0f)
            q1 = tgt->f_30 / d1;
        else
            q1 = 25000.0f;
        char objAct = obj->Act_52BDA0() != 0 && obj->Act_52BDA0()->V_C0(self->unit_04->id_04, 1) != 0;
        float d2 = obj->V_120(self->unit_04);
        float q2;
        if (d2 > 0.0f)
            q2 = obj->f_30 / d2;
        else
            q2 = 25000.0f;
        if (tgtAct)
            break;
        if (!(q2 < q1) && !objAct)
            break;
        if (r != 1)
            break;
        if (self->order_28 == 0x2C7)
            self->F_419820();
        if (self->V_58(n->caller_0, 1) == 1) {
            self->order_28 = -1;
            return 2;
        }
        break;
    }
    case 0x1FA:
        if (self->order_28 != -1 || (grp != 0 && grp->field_33c != -1)) {
            self->hx_16c = self->unit_04->x_38;
            self->hy_170 = self->unit_04->y_3c;
        }
        if (self->order_28 == 0x2BC && n->p1_c == 600) {
            int k = self->V_D8(0);
            if (k == 6)
                return 0xD;
            if (k == 5) {
                self->F_416D20();
                self->V_54(0);
                return 2;
            }
        } else if ((self->order_28 != -1 && self->field_30 == n->p1_c && self->field_30 + 100 == self->order_28)
                   || (self->order_28 == -1 && self->field_30 == n->p1_c)) {
            self->F_416D20();
            self->V_54(1);
            break;
        } else if (self->order_28 == 0x2D4 && n->p1_c == 0x262) {
            self->F_416D20();
            self->V_54(0);
            return 2;
        } else if (self->order_28 == 0x2BD && n->p1_c == 0x262) {
            self->F_412BF0(-1);
            return 2;
        } else if (n->p1_c == 600) {
            self->F_416D20();
            self->V_54(1);
            return 2;
        }
        break;
    case 0x1F9:
        if (self->order_28 == 0x2DA)
            self->unit_04->owner_0c->Notify_4AE900(self->unit_04->id_04, self->unit_04->id_04, 0x211, 0, 0, 0);
        if (self->order_28 != -1 || (grp != 0 && grp->field_33c != -1)) {
            self->hx_16c = self->unit_04->x_38;
            self->hy_170 = self->unit_04->y_3c;
        }
        if ((self->order_28 == 0x2BC || self->field_30 == 600) && n->p1_c == 600) {
            int k = self->V_D8(0);
            if (k == 5) {
                if (self->unit_04->owner_0c->Get_48F970() != 0
                    && self->V_8C(self->tx_3c, self->ty_40, self->tz_44, self->range_48 + 2.0f, 1, 0) != 0) {
                    self->field_50 = self->order_28;
                    self->order_28 = -1;
                    self->field_2c = -1;
                    return 2;
                }
                self->F_416D20();
                self->V_54(1);
                return 2;
            }
            if (k == 6)
                return 0xD;
        } else if ((self->order_28 != -1 && self->field_30 + 100 == self->order_28)
                   || (self->order_28 == -1 && self->field_30 == n->p1_c)) {
            self->F_416D20();
            self->V_54(1);
            self->V_1C(n);
            return 2;
        } else if (self->order_28 == 0x2D4 && n->p1_c == 0x262) {
            self->F_416D20();
            self->V_54(0);
            self->V_1C(n);
            return 2;
        } else if (self->order_28 == 0x2BD && n->p1_c == 0x262) {
            self->F_412BF0(-1);
            return 2;
        } else if (n->p1_c == 600) {
            self->F_416D20();
            self->V_54(1);
            return 2;
        }
        break;
    default:
        self->F_416D20();
        self->V_54(1);
        self->V_1C(n);
        return 2;
    case 0x1FB:
        if (self->order_28 == 0x2BC && n->p1_c == 600) {
            if (self->V_D8(0) == 5) {
                if (U417A40(self)->owner_0c->Get_48F970() != 0
                    && self->V_8C(self->tx_3c, self->ty_40, self->tz_44, self->range_48 + 2.0f, 1, 0) != 0) {
                    self->field_50 = self->order_28;
                    self->order_28 = -1;
                    self->field_2c = -1;
                    return 2;
                }
                self->F_416D20();
                self->V_54(1);
                return 2;
            }
        } else if ((self->order_28 != -1 && self->field_30 + 100 == self->order_28)
                   || (self->order_28 == -1 && self->field_30 == n->p1_c)) {
            self->F_416D20();
            self->V_54(1);
            self->V_1C(n);
            return 2;
        } else if (self->order_28 == 0x2D4 && n->p1_c == 0x262) {
            self->F_416D20();
            self->V_54(0);
            self->V_1C(n);
            return 2;
        } else if (self->order_28 == 0x2BD && n->p1_c == 0x262) {
            self->F_412BF0(-1);
            return 2;
        } else if (n->p1_c == 600) {
            self->F_416D20();
            self->V_54(1);
            return 2;
        }
        break;
    case 0x202: {
        int act = self->field_30;
        if (act == 0x25D || act == 0x26F || act == 0x276) {
            int a, b;
            if (self->V_44(&a, &b, 1) == 1) {
                self->F_4156B0(a, b);
                float sx = self->tx_3c;
                float sy = self->ty_40;
                if (self->V_7C(a, b, 1) == 0) {
                    self->F_416D20();
                    self->V_54(1);
                    self->V_1C(n);
                }
                self->field_30 = act;
                if (act == 0x276) {
                    self->tx_3c = sx;
                    self->ty_40 = sy;
                }
                return 3;
            }
            if (self->order_28 == 0x2DA) {
                self->unit_04->owner_0c->Notify_4AE900(self->unit_04->id_04, self->unit_04->id_04, 0x211, 0, 0, 0);
                self->hx_16c = self->unit_04->x_38;
                self->hy_170 = self->unit_04->y_3c;
            }
        } else {
            if (act != 0x261)
                break;
            int id = self->field_38;
            if (id == -1)
                id = self->field_5c;
            int r = self->V_BC(id);
            if (r != -1)
                r = self->V_40(r, n->p3_14, -1, 0);
            else
                r = self->V_3C(id, -1, -1, -1, -1, 0);
            if (r != -1 && self->V_64(r, 1) == 1)
                return 3;
        }
        self->F_416D20();
        self->V_54(1);
        self->V_1C(n);
        return 2;
    }
    case 0x20B:
        self->unit_04->V_1B4();
        self->F_416D20();
        self->V_54(1);
        self->F_419700(time);
        self->field_10 = 0;
        return 2;
    case 0x1FE:
        self->unit_04->V_1B4();
        self->F_416D20();
        self->V_54(1);
        return 2;
    case 600:
        self->AddUnique(n->caller_0);
        self->unit_04->V_108(1);
        return 2;
    case 0x2BB:
        if (self->Contains(n->caller_0))
            self->Remove(n->caller_0);
        break;
    case 0x1F6: case 0x1F7: case 0x1F8: case 0x1FC: case 0x1FD: case 0x1FF: case 0x200: case 0x203:
    case 0x259: case 0x25A: case 0x25B: case 0x25C: case 0x25D: case 0x25E: case 0x25F: case 0x260:
    case 0x261: case 0x262: case 0x265: case 0x266: case 0x267: case 0x268: case 0x269:
        break;
    }
    return 2;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x418880)
int UnitAIModule::F_418880_418880(int a)
{
    if (a == 1 && V_E0() == 8)
        return 6;
    if (stance_169 == 3) {
        V_20(unit_04->world_x_38, unit_04->world_y_3c, 1);
        return 5;
    }
    int id = ((S418930AI*)this)->F_413810(((S418930Obj*)unit_04)->Pos_23C(0, 1, 1, 0, 0, 1, 0));
    if (id != -1 && Attack_58(id, 1) == 1)
        return 6;
    return 5;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x418930)
int UnitAIModule::Order_418930()
{
    S418930AI* self = (S418930AI*)this;
    S418930Obj* obj;
    float dist;
    float range;

    switch (self->CurOrder()) {
    case 0x2C8: {
        obj = (S418930Obj*)((UnitAIModule*)self)->Lookup_419790(self->target_34);
        if (obj == 0 || obj->state_48 > 2) {
            self->field_4c = -1;
            self->F_416D20();
            self->V_54(1);
            self->order_28 = -1;
            return 9;
        }
        if (((UnitAIModule*)self)->F_416E20(((int)self->unit_04->owner_0c->visible_88), (int)obj->x_38, (int)obj->y_38) != 0xF) {
            self->field_4c = -1;
            self->F_416D20();
            self->V_54(1);
            self->order_28 = -1;
            return 9;
        }
        float tx = self->tx_3c;
        float ty = self->ty_40;
        float dx = obj->x_38 - tx;
        float dy = obj->y_38 - ty;
        if (dx < -1.0 || dx > 1.0 || dy < -1.0 || dy > 1.0) {
            if (self->target_34 != -1) {
                self->tx_3c = obj->x_38;
                self->ty_40 = obj->y_38;
                self->tz_44 = obj->z_40;
                dist = self->unit_04->Dist_52B460(obj);
            } else {
                dist = self->unit_04->Dist_52B510(tx, ty, self->unit_04->z_40);
            }
            range = self->range_48;
            if (dist > range) {
                if (self->target_34 != -1) {
                    self->V_90(self->target_34, range, 1);
                    return 10;
                }
                self->V_8C(self->tx_3c, self->ty_40, self->tz_44, range, 1, 0);
                return 10;
            }
        }
        break;
    }
    case 0x2BD:
        obj = 0;
        if (self->field_4c != -1) {
            obj = (S418930Obj*)((UnitAIModule*)self)->Lookup_419790(self->field_4c);
            if (obj == 0 || !self->unit_04->owner_0c->IsSelf_4AAEE0(obj->owner_0c->player_id)) {
                self->field_4c = -1;
                self->F_416D20();
                self->V_54(1);
                self->order_28 = -1;
                return 9;
            }
            if (self->tx_3c == -1.0f) {
                self->tx_3c = obj->x_38;
                self->ty_40 = obj->y_38;
            }
            if (obj->state_48 > 2 && obj->owner_0c->player_id != 0) {
                self->field_4c = -1;
                self->F_416D20();
                self->V_54(1);
                self->order_28 = -1;
                return 9;
            }
        }
        if (self->field_30 == 600)
            break;
        if (self->field_30 == 0x262 && self->unit_04->V_138() == self->field_4c)
            break;
        if (self->field_4c != -1) {
            self->tx_3c = obj->x_38;
            self->ty_40 = obj->y_38;
            self->tz_44 = obj->z_40;
            dist = self->unit_04->Dist_52B460(obj);
        } else {
            dist = self->unit_04->Dist_52B510(self->tx_3c, self->ty_40, self->unit_04->z_40);
        }
        range = self->range_48;
        if (dist > range + 1.0f) {
            if (self->field_4c != -1) {
                if (self->unit_04->V_1BC(self->field_4c, range, 0, -1, -1, 0) == 1) {
                    self->V_90(self->field_4c, self->range_48, 1);
                    return 10;
                }
            } else {
                Point3i pt;
                pt.x = (int)self->tx_3c;
                pt.y = (int)self->ty_40;
                pt.z = -1;
                if (self->unit_04->V_1C0(pt, range, -1, 0, -1, -1, 0) == 1)
                    self->V_8C(self->tx_3c, self->ty_40, self->tz_44, self->range_48, 1, 0);
            }
            return 10;
        }
        if (obj == 0)
            break;
        if (obj->Act_52BDA0() == 0)
            break;
        {
            int id = obj->Act_52BDA0()->Find_38(0);
            if (id != -1) {
                self->V_58(id, 1);
                return 10;
            }
        }
        if (self->V_D8(0) == 6)
            return 10;
        break;
    }

    if (self->mode_169 == 1 && self->order_28 != 0x2C7 && self->field_30 != 0x263) {
        if (self->F_419810() == 1) {
            if (self->map_180->F_4A71D0(((S418930ObjB*)self->unit_04)->Pos_23C()) > 5.0f) {
                self->V_54(1);
                self->F_416D20();
                self->F_419850();
                return 10;
            }
            return 9;
        }
        if (self->unit_04->Dist_52B510(self->hx_16c, self->hy_170, self->unit_04->z_40) > 5.0f) {
            self->V_54(1);
            self->F_416D20();
            self->F_4174F0();
        }
    }
    if (self->mode_169 == 2 && self->order_28 != 0x2C7 && self->field_30 != 0x263) {
        if (self->F_419810() == 1) {
            if (self->map_180->F_4A71D0(((S418930ObjB*)self->unit_04)->Pos_23C()) > 0.5f) {
                self->V_54(1);
                self->F_416D20();
                self->F_419850_alias();
                return 10;
            }
        } else if (self->unit_04->Dist_52B510(self->hx_16c, self->hy_170, self->unit_04->z_40) > 0.5f) {
            self->V_54(1);
            self->F_416D20();
            self->F_4174F0();
            return 10;
        }
    }

    if (self->unit_04->field_78 != -1) {
        S418930Grp* g = ((S418930Grp*)g_game_6645c4->world_41C->FindEffect_5EB0F0(self->unit_04->field_78));
        if (g != 0 && g->field_f4 == 1 && g->F_46E810(0) == 1
            && g->F_46C770(self->unit_04->id_04, -1) == 0 && self->field_30 != 0x25B) {
            self->V_54(1);
            self->F_416D20();
            return 10;
        }
    }

    unsigned int now = self->unit_04->owner_0c->world_8c->world_time_10;
    if (now - self->last_98 < self->interval_188)
        return 9;
    self->last_98 = now;
    self->F_416E90(1000);
    if (self->unit_04->V_128() > 3.0f && self->order_28 == 0x2BC && self->unit_04->owner_0c->Get_48F970() == 0)
        return 9;

    char flag = 0;
    if (self->target_34 != -1) {
        obj = (S418930Obj*)((UnitAIModule*)self)->Lookup_419790(self->target_34);
        if (obj != 0) {
            if (obj->owner_0c->player_id == 0)
                return 9;
            short t = obj->master_08->cls_16;
            if (t == 3 || t == 0x1B || t == 0x34 || t == 0x27 || t == 0x31) {
                if (self->order_28 == 0x2BC && self->unit_04->owner_0c->Get_48F970() == 0)
                    return 9;
                flag = 1;
            }
            t = obj->master_08->cls_16;
            if (t == 0x33 || t == 0x36) {
                if (self->order_28 == 0x2BC && self->unit_04->owner_0c->Get_48F970() == 0)
                    return 9;
                flag = 1;
            }
        }
    }
    if (self->order_28 != 0x2BC && !flag)
        return 9;
    if (self->unit_04->V_248(9) != 1)
        return 9;
    if (self->target_34 == -1)
        obj = 0;
    else
        obj = (S418930Obj*)((UnitAIModule*)self)->Lookup_419790(self->target_34);
    int k = self->unit_04->V_150();
    char flag2 = 0;
    if (k == 6 || k == 7) {
        flag2 = 1;
        if (flag != 1)
            return 9;
    }
    if (obj != 0)
        self->V_20(obj->x_38, obj->y_38, 1);
    else
        self->V_20(self->unit_04->x_38, self->unit_04->y_38, 1);
    int id;
    if (obj != 0)
        id = self->F_413810(obj->Pos_23C(8.0f, 0, 1, 0, 0, flag, flag2));
    else
        id = self->F_413810(self->unit_04->Pos_23C(0, 0, 1, 0, 0, 1, 0));
    if (id == -1 || id == self->target_34 || self->V_58(id, 1) != 1)
        return 9;
    return 10;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x419120)
int UnitAIModule::F_419120_419120()
{
    if (V_28(prevOrder_50) == 1) {
        int r = V_3C(prevTargetType_5C, -1, -1, -1, -1, 0);
        if (r != -1) {
            switch (prevOrder_50) {
            case 0x2c9:
                return V_60(r, 0) == 1 ? 8 : 7;
            case 0x2c5:
                return V_64(r, 0) == 1 ? 8 : 7;
            }
        }
    }
    return 7;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x419190)
void UnitAIModule::F_419190_419190()
{
    int i = 0;
    while (i < nevents_194) {
        if (events_19C[i].t > g_game_6645c4->world_41C->world_time_10) {
            i++;
        } else {
            for (int j = i; j < nevents_194 - 1; j++)
                events_19C[j] = events_19C[j + 1];
            nevents_194--;
        }
    }
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419200 — append (a, t) to the +0x19C pair list, doubling it (min 10)
// when full; new slots past the old count are filled with (-1, 0).
MATCH_FUNC(0x419200)
int UnitAIModule::AddEvent_419200(int a, int t)
{
    if (nevents_194 >= eventCap_198 || eventCap_198 == 0) {
        int nc = eventCap_198 * 2;
        if (nc <= 0)
            nc = 10;
        S413Ent* p = (S413Ent*)sub_5F8F60(nc * 8);
        if (p == 0)
            return 0;
        int i = 0;
        if (events_19C != 0) {
            for (; i < nevents_194; i++)
                p[i] = events_19C[i];
            sub_5F90B0(events_19C);
        }
        for (; i < eventCap_198; i++) {
            p[i].a = -1;
            p[i].t = 0;
        }
        events_19C = p;
        eventCap_198 = nc;
    }
    events_19C[nevents_194].a = a;
    events_19C[nevents_194].t = t;
    nevents_194++;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419310 — unpack an order record into the 0x419350 call.
MATCH_FUNC(0x419310)
void UnitAIModule::AddOrderRecord_419310(S413Ord* o, int a2)
{
    AddOrder_419350(o->f_0, o->type_4, o->id_c, o->f_10, o->x_14, o->y_18, o->z_1c,
             o->r_20, a2, o->f_8);
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419350 — add an order record (front when a9 and the list isn't empty,
// shifting every record up one; else append), doubling the +0x18 vector
// when it is full.
MATCH_FUNC(0x419350)
int UnitAIModule::AddOrder_419350(int a1, int a2, int a3, int a4, float a5, float a6, float a7, float a8, int a9, int a10)
{
    int i;
    if (orderCap_14 == norders_10) {
        S413Ord* p = (S413Ord*)sub_5F8F60(orderCap_14 * 2 * 0x24);
        if (!p)
            return 0;
        for (i = 0; i < norders_10; i++) {
            p[i].f_0 = orders_18[i].f_0;
            p[i].type_4 = orders_18[i].type_4;
            p[i].f_8 = orders_18[i].f_8;
            p[i].id_c = orders_18[i].id_c;
            p[i].f_10 = orders_18[i].f_10;
            *(int*)&p[i].x_14 = *(int*)&orders_18[i].x_14;
            *(int*)&p[i].y_18 = *(int*)&orders_18[i].y_18;
            *(int*)&p[i].z_1c = *(int*)&orders_18[i].z_1c;
            *(int*)&p[i].r_20 = *(int*)&orders_18[i].r_20;
        }
        if (orders_18)
            sub_5F90B0(orders_18);
        orders_18 = p;
        orderCap_14 *= 2;
    }
    if (a9 && norders_10) {
        for (i = 0; i < norders_10; i++) {
            orders_18[i + 1].f_0 = orders_18[i].f_0;
            orders_18[i + 1].type_4 = orders_18[i].type_4;
            orders_18[i + 1].f_8 = orders_18[i].f_8;
            orders_18[i + 1].id_c = orders_18[i].id_c;
            orders_18[i + 1].f_10 = orders_18[i].f_10;
            *(int*)&orders_18[i + 1].x_14 = *(int*)&orders_18[i].x_14;
            *(int*)&orders_18[i + 1].y_18 = *(int*)&orders_18[i].y_18;
            *(int*)&orders_18[i + 1].z_1c = *(int*)&orders_18[i].z_1c;
            *(int*)&orders_18[i + 1].r_20 = *(int*)&orders_18[i].r_20;
        }
        orders_18[0].f_0 = a1;
        orders_18[0].type_4 = a2;
        orders_18[0].f_8 = a10;
        orders_18[0].id_c = a3;
        orders_18[0].f_10 = a4;
        orders_18[0].x_14 = a5;
        orders_18[0].y_18 = a6;
        orders_18[0].z_1c = a7;
        orders_18[0].r_20 = a8;
        norders_10++;
        return 1;
    }
    orders_18[norders_10].f_0 = a1;
    orders_18[norders_10].type_4 = a2;
    orders_18[norders_10].f_8 = a10;
    orders_18[norders_10].id_c = a3;
    orders_18[norders_10].f_10 = a4;
    orders_18[norders_10].x_14 = a5;
    orders_18[norders_10].y_18 = a6;
    orders_18[norders_10].z_1c = a7;
    orders_18[norders_10].r_20 = a8;
    norders_10++;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4195B0 — unpack a note record into the 0x4195E0 append.
MATCH_FUNC(0x4195B0)
int UnitAIModule::AddNoteRecord_4195B0(S413Note* n)
{
    return AddNote_4195E0(n->caller_0, n->recip_4, n->type_8, n->p1_c, n->p2_10, n->p3_14);
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x4195E0 — grow/append the +0x24 S413Note vector: when count == capacity,
// allocate cap*2 records, copy the live ones, free the old array and double the
// capacity; then write the six distinct arguments into a record and count++.
// The copy uses a struct assignment, which is why the original reloads +0x24.
MATCH_FUNC(0x4195E0)
int UnitAIModule::AddNote_4195E0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (noteCap_20 == nnotes_1C) {
        S413Note* p = new S413Note[noteCap_20 * 2];
        if (!p)
            return 0;
        for (int i = 0; i < nnotes_1C; i++) {
            p[i].caller_0 = notes_24[i].caller_0;
            p[i].recip_4 = notes_24[i].recip_4;
            p[i].type_8 = notes_24[i].type_8;
            p[i].p1_c = notes_24[i].p1_c;
            p[i].p2_10 = notes_24[i].p2_10;
            p[i].p3_14 = notes_24[i].p3_14;
        }
        if (notes_24)
            sub_5F90B0(notes_24);
        notes_24 = p;
        noteCap_20 = noteCap_20 * 2;
    }

    notes_24[nnotes_1C].caller_0 = a1;
    notes_24[nnotes_1C].recip_4 = a2;
    notes_24[nnotes_1C].type_8 = a3;
    notes_24[nnotes_1C].p1_c = a4;
    notes_24[nnotes_1C].p2_10 = a5;
    notes_24[nnotes_1C].p3_14 = a6;
    nnotes_1C++;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x419700)
void UnitAIModule::F_419700_419700(unsigned long t)
{
    for (int i = 0; i < nnotes_1C; i++) {
        if (notes_24[i].type_8 == 0x1fa) {
            int p = notes_24[i].p1_c;
            if ((p != 0x262 || action_30 == p || action_30 == 0x268) && order_28 == -1 && action_30 == p) {
                F_416D20();
                V_54(1);
                break;
            }
        }
    }
    nnotes_1C = 0;
    t_130 = t;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x419790)
RGE_Action_Object* UnitAIModule::Lookup_419790(int id)
{
    RGE_Action_Object* unit = unit_04;
    if (unit != 0) {
        RGE_Player* owner = unit->owner_0c;
        if (owner != 0) {
            RGE_Game_World* world = owner->world_8c;
            if (world != 0)
                return world->GetObject_5EA420(id);
        }
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x4197C0)
void __cdecl UnitAIModule::Log_4197C0(char* fmt, int val)
{
    char buf[0x400];
    if (unit_04 != 0) {
        sub_5FD11E(buf, fmt, &val);
        unit_04->Log_16C(buf);
    }
}
#pragma function(memset)

#pragma intrinsic(memset)
MATCH_FUNC(0x419810)
bool UnitAIModule::HasPath_419810()
{
    return path_180 != 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419820 — fetch the unit's current path list (+0x180, index into +0x184).
MATCH_FUNC(0x419820)
int UnitAIModule::CurrentPath_419820()
{
    path_180 = ((TPtList_4A6E60*)unit_04->CopyPath_48E5C0(&field_184));
    return path_180 != 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419850 — replay the stored path: every point as a waypoint (V_1EC),
// then move to the last one (V_17C) and set the order (0x2C7 / 0x263).
// WIP: the original recomputes n - 1 for each of the three GetAt(n - 1)
// calls (lea, lea, dec in place); VC6 here CSEs it into one register.
// Tried int/unsigned n, n + -1, --n in the x arg (hoisted), count re-reads,
// n = count - 1, an inline Last(list, n) helper (worse). W8-6: reusing the
// loop counter `i = count` for the last point: same 37.
// WIP: 21 instructions differ (was 37; permute: parenthesised GetAt(n - 1).z). Left: original recomputes n - 1 for each GetAt call; VC6 CSEs it into one register.
// 2026-12-21 wave 3: n - 1 spellings mixed per call (n - 1u, (unsigned)n - 1, n - (char)1,
// ~0 + n, n - 1L), an inline Last(list, n) helper at 1..3 sites, without the z parens: 21..41.
// The parens are against the binary (orig pushes z as an int copy) but score better (21 vs 37).
WIP_FUNC(0x419850)
int UnitAIModule::ReplayPath_419850()
{
    if (path_180 == 0)
        return 0;
    unit_04->ResetWaypoints_407C90();
    for (int i = 0; i < path_180->count_0c; i++)
        unit_04->AddWaypoint_48E370(path_180->GetAt_4A6EE0(i).x, path_180->GetAt_4A6EE0(i).z,
                       path_180->GetAt_4A6EE0(i).y);
    int n = path_180->count_0c;
    unit_04->M_407C30(path_180->GetAt_4A6EE0(n - 1).x, (path_180->GetAt_4A6EE0(n - 1).z),
                   path_180->GetAt_4A6EE0(n - 1).y, 0, 1, 0);
    order_28 = 0x2c7;
    action_30 = 0x263;
    field_140 = 0;
    return 1;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419960 — whether the path list carries any of the 0x61D804 flag bits.
MATCH_FUNC(0x419960)
int UnitAIModule::PathHasFlags_419960()
{
    if (path_180 != 0 && (g_61D804 & path_180->flags_20.v) > 0)
        return 1;
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419980 — free the path list and clear its index.
MATCH_FUNC(0x419980)
void UnitAIModule::FreePath_419980()
{
    TPtList_4A6E60* p = path_180;
    if (p != 0) {
        p->ClearThunk_4A6ED0();
        sub_5F90B0(p);
        path_180 = 0;
    }
    field_184 = 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// Remember an event about object `target` (max 8; when full the oldest record
// from 0x419EE0 is recycled).
MATCH_FUNC(0x4199C0)
bool UnitAIModule::F_4199C0_4199C0(int a1, int a2, S4199Vec pos, int target, S4199Vec pos2)
{
    if (target < 0)
        return false;
    RGE_Action_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(target);
    if (obj == 0)
        return false;
    S4199Rec* r;
    if (nring_94 >= 8) {
        r = F_419EE0();
        if (r != 0)
            r->Reset();
    } else
        r = new S4199Rec;
    if (r == 0)
        return false;
    r->f_0 = a1;
    r->f_4 = a2;
    r->time_8 = unit_04->owner_0c->world_8c->world_time_10;
    r->pos_c = pos;
    r->target_18 = target;
    r->class_1c = Classify_411C30(obj->master_08->id_10, obj->master_08->cls_16);
    r->pos_20 = pos2;
    F_419E80_419E80(r);
    return true;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419B20 — back away from object id: skip when the unit can't move or id
// is the unit itself / unknown / (unless f) beyond 0.9 * r; queue a 0x2BC
// order (slot +0x10), sum the offsets to id and every tracked +0x9C object
// except the target, and move d = max(r - dist, 1.5) the other way (slot
// +0x9C). If that fails and the order was queued, drop the first order.
// The world getter must be an inline helper (eax/ecx/edx rotation in the loop).
MATCH_FUNC(0x419B20)
int UnitAIModule::BackAway_419B20(int id, float r, int f)
{
    if (unit_04->Get_48E2D0() == 0.0f)
        return 0;
    if (id == unit_04->id_04)
        return 0;
    RGE_Action_Object* o = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
    if (o == 0)
        return 0;
    if (f == 0 && unit_04->Dist_52B460(o) >= r * 0.9f)
        return 0;
    float d = r - unit_04->Dist_52B460(o);
    if (d < 1.5f)
        d = 1.5f;
    float dy;
    float dx = o->world_x_38 - unit_04->world_x_38;
    dy = o->world_y_3c - unit_04->world_y_3c;
    int res = V_10(unit_04->id_04, 0x2bc, target_34, -1, tx_3c, ty_40, tz_44, range_48, 0, 1, field_2c);
    for (int i = 0; i < num_a0; i++) {
        if (At(i) != target_34) {
            RGE_Action_Object* p = W419B20(unit_04)->GetObject_5EA420(At(i));
            if (p != 0) {
                dx += p->world_x_38 - unit_04->world_x_38;
                dy += p->world_y_3c - unit_04->world_y_3c;
            }
        }
    }
    float len = (float)sqrt(dx * dx + dy * dy);
    float nx = -(dx / len * d);
    nx += unit_04->world_x_38;
    float ny = -(dy / len * d);
    ny += unit_04->world_y_3c;
    if (MoveNear_9C(nx, ny, unit_04->world_z_40, 0, 1) == 1)
        return 1;
    if (res != 0 && norders_10 > 0 && orders_18 != 0) {
        for (int j = 0; j < norders_10 - 1; j++) {
            orders_18[j].f_0 = orders_18[j + 1].f_0;
            orders_18[j].type_4 = orders_18[j + 1].type_4;
            orders_18[j].f_8 = orders_18[j + 1].f_8;
            orders_18[j].id_c = orders_18[j + 1].id_c;
            orders_18[j].f_10 = orders_18[j + 1].f_10;
            orders_18[j].x_14 = orders_18[j + 1].x_14;
            orders_18[j].y_18 = orders_18[j + 1].y_18;
            orders_18[j].z_1c = orders_18[j + 1].z_1c;
        }
        norders_10--;
    }
    return 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// Append a record at the ring's tail.
MATCH_FUNC(0x419E80)
bool UnitAIModule::F_419E80_419E80(S4199Rec* r)
{
    r->next_30 = &ring_60;
    r->prev_2c = ring_60.prev_2c;
    r->prev_2c->next_30 = r;
    ring_60.prev_2c = r;
    nring_94++;
    return true;
}
#pragma function(memset)

#pragma intrinsic(memset)
// Insert a record at the ring's head.
MATCH_FUNC(0x419EB0)
bool UnitAIModule::F_419EB0(S4199Rec* r)
{
    r->prev_2c = &ring_60;
    r->next_30 = ring_60.next_30;
    r->next_30->prev_2c = r;
    ring_60.next_30 = r;
    nring_94++;
    return true;
}
#pragma function(memset)

#pragma intrinsic(memset)
// Unlink and return the head record (0 when the ring is empty).
MATCH_FUNC(0x419EE0)
S4199Rec* UnitAIModule::F_419EE0()
{
    S4199Rec* p = ring_60.next_30;
    if (p == &ring_60)
        return 0;
    p->next_30->prev_2c = p->prev_2c;
    p->prev_2c->next_30 = p->next_30;
    p->prev_2c = p;
    p->next_30 = p;
    nring_94--;
    return p;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419F20 — clear the event ring: walk sentinel.prev_2c to the sentinel freeing
// every node through its stored +0x2C link, then reset the head/tail links and count.
MATCH_FUNC(0x419F20)
void UnitAIModule::ClearRing_419F20()
{
    S4199Rec* sent = &ring_60;
    S4199Rec* p = ring_60.prev_2c;
    while (p != sent) {
        S4199Rec* next = p->prev_2c;
        sub_5F90B0(p);
        p = next;
    }
    ring_60.prev_2c = sent;
    ring_60.next_30 = sent;
    nring_94 = 0;
}
#pragma function(memset)

#pragma intrinsic(memset)
// 0x419F60 — the +0x0C value of the first order record (+0x18, +0x10 count)
// that has one and belongs to this unit; -1 when none.
MATCH_FUNC(0x419F60)
int UnitAIModule::F_419F60()
{
    for (int i = 0; i < norders_10; i++)
        if (orders_18[i].id_c >= 0 && orders_18[i].f_0 == unit_04->id_04)
            return orders_18[i].id_c;
    return -1;
}
#pragma function(memset)
