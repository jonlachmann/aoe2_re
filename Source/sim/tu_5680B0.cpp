// tu_5680B0.cpp: TU230b of the original link order (0x5680B0-0x56A880), low confidence; name: placeholder: the candidate-list global object 0x751A28 and the information-AI search 0x568DA0.. (no engine name).
// Classes: nv:0x751A28; split off TU230 in structure pass 3 (one of the 4 missing objects)
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_55FA40.cpp, Source/sim/C_global_751A28.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_global_751A28.cpp
// C_global_751A28 — global object at 0x751A28 (see the header).
#include "Function.hpp"
#include "sim/C_global_751A28.hpp"

extern void* __cdecl sub_5F8F60(int size);   // operator new
extern void __cdecl sub_5F90B0(void* p);     // operator delete

// 0x5680B0 — append a candidate for object o (AI record `rec`): its id, the
// class flags (+0x0C wonders/0x27, +0x08 not a dock/fishing type), its
// distance to pos (+0x18), the summed threat ratio of the n ids (+0x10:
// hp / sum of distance-over-attack terms), the same over the `list` units
// for every id (+0x14) and whether o stands in the first id's zone (+0x1C);
// the min/max of +0x10/+0x14/+0x18 are tracked at +0x00..+0x14.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_55FA40.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_vt621200.hpp"   // folded: Type5680B0
// The 0x52BDA0 unit AI object: slot +0xC0 asks whether it knows id.
class AI5680B0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual int Knows_C0(int id, int a2);   // +0xC0
};
extern float g_61d998;   // 1e-7
extern float g_61e0d4;   // 0.1
static inline RGE_Game_World* W5680B0() { return g_game_6645c4->world_41C; }
// List55FA40::Ref with the grow test inverted (the 0x56A0A0 layout).
static inline int& Ref5680B0(List55FA40* l, int i)
{
    if (i > l->cap - 1) {
        int n = i + 1;
        int nc;
        if (n >= l->cap)
            nc = (l->cap + 32 > n) ? l->cap + 32 : n;
        else
            nc = n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (p) {
            for (int k = 0; k < l->cap && k < nc; k++)
                p[k] = l->data[k];
            sub_5F90B0(l->data);
            l->data = p;
            l->cap = nc;
        }
    }
    return l->data[i];
}
#endif

// 0x5685F0 — score every candidate for the AI: missing objects score 0;
// close-range special cases (wonders 0x3B in regicide-style games, allied
// docks/fishing, sn 0x6A) score 100/99.9; otherwise 25 points per axis by
// the normalised position plus 25 for the +0x1C flag (the y axis reuses the
// x term, as in the original); class 0x1B caps a perfect score at 99.
// local view kept: the object/AI fields used here are not modelled in their headers.
// WIP: (1) scratch regs in the owner-table block (orig edx/al/ecx=ai+pid, ours
// eax/cl/eax; tried a char local, ai[pid + 0x130c] forms); (2) the total
// spill: the original stores tot to the dead `ai` arg slot (fst [esp+0x28])
// and reloads it for the class-0x1B check; ours keeps it in st0 (tried split
// if/goto forms, literal 100.0f, !(tot <)). W5-11: the `tot +=` chain fixed
// the z,x,flag,y summation order (one expression was reassociated).
// W8 ralog: (1) is the colour order: t (prio 62) takes eax before the
// cross-block type_08 temp (prio 32, gets ecx); the original has them swapped.
// Tried a struct-array view (folds the byte compare, 73), a named type local,
// nested class/tot ifs: no change.
// W11: compare on c->total_30 (forwarded, same), block-scoped tot: no change.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_55FA40.hpp"
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627094.hpp"   // folded: Obj5685F0
extern float g_61d990;   // 100.0f
static inline RGE_Game_World* W() { return g_game_6645c4->world_41C; }
#endif

// 0x568840 — order the candidates into +0xD01C: first those scoring >= 100,
// then six passes over the +0x1C / +0x0C / +0x08 flag combinations, each pass
// picking the best remaining total until none qualifies.
#include <string.h>
extern char g_75fa54[0x80];   // per-candidate "already ordered" flags

// ---- from Source/sim/C_cluster_55FA40.cpp
#include "C_cluster_55FA40.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views

// This object is the AI player's +0x1658 sub-object (vtable 0x62983C, ctor
// 0x55B520); 0x55A087 stores its address in the global 0x741F60.

// 0x55B520 — load constructor of the AI player's +0x1658 object (vtable
// 0x62983C, base AI module 0x4107F0): builds the member lists and the +0x300
// byte grid, then reads the saved state from fd, gated on the data file
// version g_6611fc. One-function ctor view (match.py needs the address in the
// class name); field offsets as in C_cluster_55FA40.
// WIP (6128 vs 6127 bytes; EH states, member order, version gates and the
// inlined list adds all line up): (1) frame is 0x130 vs 0x12C, so every local
// slot differs (original: lists n/v/copy at [0x18]/[0x1c]/[0x20], k-loop
// k/n/v [0x24]/[0x14]/[0x2c], d2/d3 [0x2c]/[0x38], buf [0x3c]); (2) slot loop
// (+0xF20): original keeps the &slot.pct_10 cursor in ebx and the slot in edi,
// ours swaps them (pointer-increment loop was worse); (3) [base+idx] operand
// order of the 0x1148/0x1144 clear loop and the +0xF7C read address.
// 2026-12-17 big-WIP wave (152, unchanged): the original's slots show three
// different `n` locals: the 0x1144 k-loop count at [esp+0x14], the six list
// loops' count at [0x18] (value [0x1c], copy [0x20]) and the slot loop's at
// [0x10]; k / the 8- and 40-step down-counters share [0x24]. Block-scoped
// cnt/val in the k-loop alone: 155.
#ifndef MATCHED_NATIVE
#include <string.h>
extern float g_6611fc;
extern char g_659370[];
extern char g_741fa0[];
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
class B_55B520 {                     // AI module base: ctor 0x4107F0, dtor 0x410840
public:
    B_55B520(int a4, int player);
    ~B_55B520();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L_55B520 : List55FA40 {       // id list, dtor 0x40B4C0
    L_55B520() { data = 0; count = 0; limit = 0; cap = 0; }
    ~L_55B520();
};
class G_55B520 {                     // C_vt620BF8 byte grid: ctor 0x473410, dtor 0x4734D0
public:
    G_55B520(int a, int b, int c);
    ~G_55B520();
    void Load_4735E0(int fd);
    char pad_00[0x28];
};
struct V3_55B520 {
    float x, y, z;
    V3_55B520() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Trk_55B520 {                  // 0x34-byte track ring node (0x569DD0)
    int id_0;
    V3_55B520 pos_4;
    int f10, f14, f18;
    V3_55B520 pos_1c;
    int time_28;
    Trk_55B520* next_2c;
    Trk_55B520* prev_30;
    Trk_55B520()
    {
        id_0 = -1;
        pos_4.Set(0, 0, 0);
        f14 = -1;
        f10 = -1;
        f18 = 0;
        pos_1c.Set(0, 0, 0);
        time_28 = 0;
    }
};
class T_55B520 : public B_55B520 {
public:
    T_55B520(int player, int fd);
    void Append_566470(int k, int v);
    void Rebuild_567A50(int player, unsigned int since);
    L_55B520 list_f0;           // +F0
    int f100;                   // +100
    int f104;                   // +104
    int a108[40];               // +108
    int f1a8;                   // +1A8
    int a1ac[8][4];             // +1AC
    int a22c[8][4];             // +22C
    int f2ac, f2b0, f2b4;       // +2AC
    int count_2b8;              // +2B8
    Rec55FA40* recs_2bc;        // +2BC
    L_55B520 list_2c0;          // +2C0
    L_55B520 list_2d0;          // +2D0
    L_55B520 list_2e0;          // +2E0
    L_55B520 list_2f0;          // +2F0
    G_55B520 grid_300;          // +300
    L_55B520 list_328;          // +328
    L_55B520 list_338;          // +338
    int counts_348[750];        // +348
    int count_f00;              // +F00
    int f04[2];                 // +F04
    int f0c[2];                 // +F0C
    int count_f14;              // +F14
    Rec8_55FA40* recs_f18;      // +F18
    int cur_f1c;                // +F1C
    Slot55FA40 slots_f20[2];    // +F20
    int count_f78;              // +F78
    RecF7C_55FA40* recs_f7c;    // +F7C
    int f80;                    // +F80
    char name_f84[0x100];       // +F84
    Cell55FA40 cells_1084[4][4]; // +1084
    int** lists_1144;           // +1144
    int* counts_1148;           // +1148
    Rec18_55FA40* recs_114c[4]; // +114C
    int counts_115c[4];         // +115C
    int caps_116c[4];           // +116C
    int a117c[4];               // +117C
    int a118c[4];               // +118C
    int a119c[4];               // +119C
    int a11ac[4];               // +11AC
    int best_11bc[4];           // +11BC
    int ids_11cc[4];            // +11CC
    int f11dc;                  // +11DC
    int a11e0[11];              // +11E0
    char name_120c[0x100];      // +120C
    char a130c[9];              // +130C
    char a1315[9];              // +1315
    char pad_131e[2];
    int f1320, f1324, f1328, f132c, f1330; // +1320
    int f1334;                  // +1334
    int table_1338[8][0x66];    // +1338
    int arr_1ff8[8];            // +1FF8
    int arr_2018[8];            // +2018
    int arr_2038[8];            // +2038
    int f2058;                  // +2058
    int f205c;                  // +205C
    L_55B520 list_2060;         // +2060
    L_55B520 list_2070;         // +2070
    L_55B520 list_2080;         // +2080
    unsigned int next_2090;     // +2090
    Trk_55B520 tracks_2094;     // +2094
};
// 0x55AE40 — default constructor of the same object (vtable 0x62983C): the
// empty state the 0x55B520 load ctor reads over (500/200/25-entry tables,
// unknown ids -1, random first refresh times). One-function ctor view.
class T_55AE40 : public B_55B520 {
public:
    T_55AE40(int a, int player);
    L_55B520 list_f0;           // +F0
    int f100;                   // +100
    int f104;                   // +104
    int a108[40];               // +108
    int f1a8;                   // +1A8
    int a1ac[8][4];             // +1AC
    int a22c[8][4];             // +22C
    int f2ac, f2b0, f2b4;       // +2AC
    int count_2b8;              // +2B8
    Rec55FA40* recs_2bc;        // +2BC
    L_55B520 list_2c0;          // +2C0
    L_55B520 list_2d0;          // +2D0
    L_55B520 list_2e0;          // +2E0
    L_55B520 list_2f0;          // +2F0
    G_55B520 grid_300;          // +300
    L_55B520 list_328;          // +328
    L_55B520 list_338;          // +338
    int counts_348[750];        // +348
    int count_f00;              // +F00
    int f04[2];                 // +F04
    int f0c[2];                 // +F0C
    int count_f14;              // +F14
    Rec8_55FA40* recs_f18;      // +F18
    int cur_f1c;                // +F1C
    Slot55FA40 slots_f20[2];    // +F20
    int count_f78;              // +F78
    RecF7C_55FA40* recs_f7c;    // +F7C
    int f80;                    // +F80
    char name_f84[0x100];       // +F84
    Cell55FA40 cells_1084[4][4]; // +1084
    int** lists_1144;           // +1144
    int* counts_1148;           // +1148
    Rec18_55FA40* recs_114c[4]; // +114C
    int counts_115c[4];         // +115C
    int caps_116c[4];           // +116C
    int a117c[4];               // +117C
    int a118c[4];               // +118C
    int a119c[4];               // +119C
    int a11ac[4];               // +11AC
    int best_11bc[4];           // +11BC
    int ids_11cc[4];            // +11CC
    int f11dc;                  // +11DC
    int a11e0[11];              // +11E0
    char name_120c[0x100];      // +120C
    char a130c[9];              // +130C
    char a1315[9];              // +1315
    char pad_131e[2];
    int f1320, f1324, f1328, f132c, f1330; // +1320
    int f1334;                  // +1334
    int table_1338[8][0x66];    // +1338
    int arr_1ff8[8];            // +1FF8
    int arr_2018[8];            // +2018
    int arr_2038[8];            // +2038
    int f2058;                  // +2058
    int f205c;                  // +205C
    L_55B520 list_2060;         // +2060
    L_55B520 list_2070;         // +2070
    L_55B520 list_2080;         // +2080
    unsigned int next_2090;     // +2090
    Trk_55B520 tracks_2094;     // +2094
};
#endif

// 0x55CD10 — destructor of the AI player's +0x1658 object (vtable 0x62983C):
// free the +0x1144 lists, and when learning is on (+0xF80 == 1) write the
// learned state (map size, the +0xF7C and +0x2BC records still in use, the
// four +0x114C tables, the +0x2E0 / +0x2F0 lists) to the file named at +0xF84;
// for the human player (or all, world byte +0x216 == 0xFF) dump the +0x11E0
// block to the +0x120C file. Then free the tables; the member lists free
// themselves (inline dtor), the grid via 0x4734D0, the base via 0x410840.
// One-function dtor view (match.py needs the address in the class name).
// local view kept: address-named dtor view of the same object as T_55B520 (the
// member lists need the inline dtor here, the ctor's unwind calls 0x40B4C0).
// WIP, full size (50 byte misses): only scratch registers in the two list
// writes (+0x2E0 / +0x2F0) and the +0x100 load after them. The original stores
// the count then reuses eax for `lea eax, [v]` (ours: lea ecx, store after the
// pushes); from there every inlined Ref/Grow pick is one register on (ralog -l:
// L `v = list_2e0.count` eax, `&v` ecx; the original's lea is not a round-robin
// pick). Tried an inline WriteInt(fd, v) helper, `&(v = count)`, a block local.
// Separate block-scoped loop counters fixed the [base+index] SIB order and a
// local for each freed pointer fixed the free() argument registers.
#ifndef MATCHED_NATIVE
struct ListD55FA40 : List55FA40 {       // id list with the inline dtor (out-of-line copy 0x40B4C0)
    ~ListD55FA40()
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
#include "engine-late/C_vt62D238.hpp"   // folded: DmWorld, PWorld_4A7720, S481AA0World, S574CA0World, World52F510, World5677B0, World569DD0, World_9710, T580BF0World, World_55CD10
struct Res_55CD10 { char pad_00[0x8c]; RGE_Game_World* world_8c; char pad_90[0x9c - 0x90]; int id_9c; };
struct Player_55CD10 { char pad_00[0xf0]; Res_55CD10* res_f0; };
class T_55CD10 : public B_55B520 {
public:
    ~T_55CD10();
    ListD55FA40 list_f0;           // +F0
    Player_55CD10* player_100;  // +100
    int f104;                   // +104
    int a108[40];               // +108
    int f1a8;                   // +1A8
    int a1ac[8][4];             // +1AC
    int a22c[8][4];             // +22C
    int f2ac, f2b0, f2b4;       // +2AC
    int count_2b8;              // +2B8
    Rec55FA40* recs_2bc;        // +2BC
    ListD55FA40 list_2c0;          // +2C0
    ListD55FA40 list_2d0;          // +2D0
    ListD55FA40 list_2e0;          // +2E0
    ListD55FA40 list_2f0;          // +2F0
    G_55B520 grid_300;          // +300
    ListD55FA40 list_328;          // +328
    ListD55FA40 list_338;          // +338
    int counts_348[750];        // +348
    int count_f00;              // +F00
    int f04[2];                 // +F04
    int f0c[2];                 // +F0C
    int count_f14;              // +F14
    Rec8_55FA40* recs_f18;      // +F18
    int cur_f1c;                // +F1C
    Slot55FA40 slots_f20[2];    // +F20
    int count_f78;              // +F78
    RecF7C_55FA40* recs_f7c;    // +F7C
    int f80;                    // +F80
    char name_f84[0x100];       // +F84
    Cell55FA40 cells_1084[4][4]; // +1084
    int** lists_1144;           // +1144
    int* counts_1148;           // +1148
    Rec18_55FA40* recs_114c[4]; // +114C
    int counts_115c[4];         // +115C
    int caps_116c[4];           // +116C
    int a117c[4];               // +117C
    int a118c[4];               // +118C
    int a119c[4];               // +119C
    int a11ac[4];               // +11AC
    int best_11bc[4];           // +11BC
    int ids_11cc[4];            // +11CC
    int f11dc;                  // +11DC
    int a11e0[11];              // +11E0
    char name_120c[0x100];      // +120C
    char a130c[9];              // +130C
    char a1315[9];              // +1315
    char pad_131e[2];
    int f1320, f1324, f1328, f132c, f1330; // +1320
    int f1334;                  // +1334
    int table_1338[8][0x66];    // +1338
    int arr_1ff8[8];            // +1FF8
    int arr_2018[8];            // +2018
    int arr_2038[8];            // +2038
    int f2058;                  // +2058
    int f205c;                  // +205C
    ListD55FA40 list_2060;         // +2060
    ListD55FA40 list_2070;         // +2070
    ListD55FA40 list_2080;         // +2080
};
#endif

// 0x55D4E0 — cache the map size (+0x2AC/+0x2B0) and build the AI file
// name at +0x120C from the current player profile (or the default name).
#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "gfx/T464FD0.hpp"
#include <string.h>
extern char g_659384[];
#include "ui/C_vt6213C0.hpp"   // folded: Map55D4E0
#include "engine-late/C_vt62D238.hpp"   // folded: GWorld55D580, World2_55F200, World55D4E0, World55D580, World55F200, World55F850, World5671F0
struct Res55D4E0 { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct Player55D4E0 { char pad_00[0xf0]; Res55D4E0* res_f0; };
#pragma intrinsic(strcpy)
#endif
#ifndef MATCHED_NATIVE
#pragma function(strcpy)
#endif

// 0x55D580 — per-tick update: scan the tiles the player newly explored (the
// last `k` of its +0xAC list) like 0x567440 (sector counts, grid byte, the
// tracked objects; zone 0x80 tiles only for types with +0x6D); clear +0x1320
// when a fresh class-0x3A/7 record of table 0 is near (+0xE <= 8); then the
// timed jobs: 0x567A50 (5 min), 0x567C80 (15 s), 0x55E640 when less than 5%
// is explored (2 min), 0x56A3B0 (15 s).
struct Pt55D580 { int x, y; };
struct Seen55D580 {
    void Get_4AF0B0(Pt55D580** tiles, int* n);
    int Count_4AF0D0();
};
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/C_vt627094.hpp"   // folded: Obj55D580, Obj569F40, Obj5671F0
struct Tile55D580 {
    char pad_00[5];
    unsigned char terrain_5;    // +5
    char pad_06[0xd - 6];
    unsigned char count_d;      // +D
    char pad_0e[0x14 - 0xe];
    RGE_Static_Object** objs_14;        // +14
    char pad_18[0x1c - 0x18];
};
struct MapSize55D580 { int Get_47D9F0(); int GetX_47DA00(); };
struct Map55D580 { char pad_00[0x8e8c]; Tile55D580** rows_8e8c; };
#include "engine-late/C_vt62D238.hpp"   // folded: GWorld55D580, World2_55F200, World55D4E0, World55D580, World55F200, World55F850, World5671F0
struct Own55D580 {
    char pad_00[0x88];
    VisGrid* zones_88;       // +88
    RGE_Game_World* world_8c;      // +8C
    char pad_90[0x9c - 0x90];
    int id_9c;                  // +9C
    char pad_a0[0xac - 0xa0];
    Seen55D580 seen_ac;         // +AC
};
struct Player55D580 { char pad_00[0xf0]; Own55D580* own_f0; };
#ifndef MATCHED_NATIVE
static inline RGE_Game_World* W55D580() { return g_game_6645c4->world_41C; }
#endif
class V55D580 : public C_cluster_55FA40 {
public:
    int Update_55D580(int a1);
};

#include "sim/S55SetBulk.hpp"

// 0x55E710 — find a free spot for object id: walk a square spiral (random
// first direction) out from (x, y) over grid cells that are 0xFF (or 2 for
// kind-0 objects, 0x5606A0), not zone 0xF, accepted by slot +0x134 and in the
// object's own map zone. A spot the object can be placed at (slot +0x1C0) is
// marked 0 and returned; otherwise it is marked 1 and a corner of the least
// used map sector (+0x1084 counts, random tie-break) is returned. 0 (and
// 0x567EB0) when the spiral leaves the map on all four sides.
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt
class Obj55E710 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual int Ok_134(float x, float y);       // +0x134
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc();
    virtual int Place_1c0(Point3i p, float r, int a4, int* out, int a6, int a7, int a8); // +0x1C0
    int id_4;                   // +4
    TRIBE_Master_Combat_Object* type_8;         // +8
    char pad_0c[0x40 - 0xc];
    float z_40;                 // +40
};
struct Own55E710 { char pad_00[0x88]; VisGrid* zones_88; World55FA40* world_8c; };
struct Player55E710 { char pad_00[0xf0]; Own55E710* own_f0; };
class V55E710 : public C_cluster_55FA40 {
public:
    int Spot_55E710(int id, float x, float y, float* outX, float* outY);
};

// 0x55EB60 — pick the best class-k record (+0x114C) for unit o to go for:
// skip done (+0xD) / cooling (+0xC counts down) / recently failed (+0x14,
// 60 s) / excluded ids, mark vanished ones (refreshing the class best when it
// was the best), respect the per-class sn caps on +0xE and the object
// class/garrison rules, then score: +0x8 * 10, -40 near (<= 2) / +40 far
// (> 4), class bonuses, the use count +0x6 / 50 (/ 150 + 200 for busy walls
// and gates) and -25 for damaged buildings; lowest score in o's zone wins.
// Out: x/y of the target, *p3 = its +0x10. Returns its id or -1.
#ifndef MATCHED_NATIVE
struct Obj55EB60 {
    int f0;
    int id_4;                     // +0x04
    TRIBE_Master_Combat_Object* type_8;           // +0x08
    Vt55FA40* owner_c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x44 - 0x40];
    float f44;                    // +0x44
    unsigned char f48;            // +0x48
    char pad_49[0x4f - 0x49];
    unsigned char b4f;            // +0x4F
};
#endif

// 0x55F170 — the build record (0x56C0A0) for the type id's +0x180 key; its
// +4 value or -1.
struct Rec56C0A0 { int f0; int value_4; };
class Types55F170 { public: char pad_00[0x74]; TRIBE_Master_Combat_Object** types_74; };
class Player55F170 { public: char pad_00[0xf0]; Types55F170* f0f0; Rec56C0A0* Find_56C0A0(int key); };

// 0x55F1B0 — the build record (0x56C0A0) for entry id's +0x30 key of the
// civ table (+0xF0 -> +0x8C -> +0x1F4); its +4 value or -1.
struct Item55F1B0 { char pad_00[0x30]; short f30; char pad_32[0x44 - 0x32]; };
struct Tab55F1B0 { Item55F1B0* items; };
struct Civ55F1B0 { char pad_00[0x1f4]; Tab55F1B0* f1f4; };
class Types55F1B0 { public: char pad_00[0x8c]; Civ55F1B0* f8c; };
class Player55F1B0 { public: char pad_00[0xf0]; Types55F1B0* f0f0; Rec56C0A0* Find_56C0A0(int key); };

// 0x55F200 — pick a tile for a new dock-like building near (x, y): over the
// inner map, shore tiles (terrain 1/0x16/0x17) of a water body (0x5EC090)
// with at least attr 0x70 tiles, next to a class-2 tile (0x55F850) and not
// blocked (+0x1030, 0x40C980); score = squared distance + 1000 per listed
// 0x2D object on that body (0x55F5E0, cached per body) + 100000 / nearest
// such object (0x55F700). Prefer the best tile of the biggest free body;
// else the best tile (with a rand()%50 margin). Returns a new 0x40B540 node
// at the tile centre with u's parameters, 0 if none.
#ifndef MATCHED_NATIVE
#include <string.h>
class Node55F200 {
public:
    Node55F200(float x, float y, float z, float a4, float a5, float a6, int type, char* name);
    char pad_00[0x80];
};
class Unit55F200 {
public:
    char* Name_40A0D0();
    int Type_48F970();
    float A_40A110();
    float A_40A120();
    float A_40A130();
};
#include "engine-late/C_zonemap.hpp"   // folded: Grid55F5E0, Water55F200
struct Bodies55F200 { TZoneMapData* Build_5EC5D0(int tbl, int n, int* out); };
struct Tile55F200 { char pad_00[5]; unsigned char terrain_5; char pad_06[0x1c - 6]; };
struct Map55F200 {
    char pad_0000[0x8e8c];
    Tile55F200** rows_8e8c;     // +8E8C
    char pad_8e90[0x8eec - 0x8e90];
    Bodies55F200* bodies_8eec;  // +8EEC
};
struct Ctx55F200 { char pad_00[0x88]; VisGrid* zmap_88; RGE_Game_World* world_8c; };
struct Own55F200 { char pad_00[0x74]; RGE_Master_Static_Object** types_74; char pad_78[0x8c - 0x78]; RGE_Game_World* world_8c; };
struct Block55F200 { int Blocked_40C980(float x, float y); };
struct Player55F200 {
    char pad_00[0xf0];
    Own55F200* own_f0;          // +F0
    char pad_f4[0x1030 - 0xf4];
    Block55F200 block_1030;     // +1030
    char pad_1031[0x40e4 - 0x1031];
    Attr55FA40 attrs;           // +40E4
    char pad_41ec[0x5278 - 0x41ec];
    Ctx55F200* ctx_5278;        // +5278
};
class V55F200 : public C_cluster_55FA40 {
public:
    Node55F200* Dock_55F200(Unit55F200* u, float x, float y, int a4, int a5);
};
#pragma intrinsic(memset)
// WIP (109 diff lines): frame is 4 bytes larger than the original's (which
// shares the int->float temp, fy and the 1000*cnt temp in one slot and fx/d
// in another); loop bounds are `add eax,-2` in the original (ours `sub 2`,
// also with `w - 1 - 1`); the own_f0 loads schedule before the memset there.
// W9 (117): an `int ft` index local puts the types_74/world_8c loads after the
// memset like the original; the tbl_60[ft] load still follows the pushes (a
// whole `tbl_60[..]` local: 119). `add eax,-2` not reproduced by `+ -2`,
// unsigned, `i + 2 < w` (cmp 3), `i + 1 < w - 1`, an inline MaxX() - 1;
// matched originals with `add r,-K` (0x5294D0, 0x4B7170) subtract from a sum.
// Also: cnt spills to [esp+0x50] (orig keeps it in bl), the frame's extra slot.
// logic-check 2026-12-16: fields 1/1, imms 3/3 = codegen: our frame is 4 bytes larger, shifting the 0x40-dword array ([esp+eax+0x54] vs +0x58) and the arg offsets (0x150 vs 0x154); -2/+2 is add -2 vs sub 2
// WIP: blk 71 -> 55 via removing cnt local and reading *c directly; guided on 55 no gain (59 instr differ, was 75; permute: pre/post ++ toggle on loop i; paren around fx-x kept for gain). Left: register/scheduling differences.
// 2026-12-21 wave 3 (blk 55 -> 34): outer bound `i + 2 < w` (frame now the original's size, 0x168 arg
// offsets right); `i < w - 2` and every `w - 2` spelling (+ -2, (-2), unsigned, a -2/b local, w - b - 1)
// give `sub 2`, never the original's `add eax,-2` (both loops and the re-test). Left: that add -2, the
// tbl_60[ft] load before the Build pushes, and fbY loaded before the bestX store.
// 2026-12-21 wave 4 (blk 34 -> 10): the grid width/height read through inline accessors at all four
// sites (scripted lever 2 found h at the edge test: 26; all four: 18). This is the `add eax,-2`: an inline
// accessor's result counts as an already-used value, so `W(zmap) - 2` is `add -2` (the plain field gives
// `sub 2`, every spelling); with it the bounds are the natural `i < W - 2` / `j < H - 2` (10). Left: the
// Build_5EC5D0 head: the original loads tbl_60 and tbl_60[ft] before the &tmp lea/pushes and the
// bestD/fbD stores (named tbl/tv locals, tbl/world accessors, store order: 10-12).
// 2026-12-21 wave 5 (blk 10 -> MATCH): the Build arguments as two locals, `int tv = tbl_60[ft]; int cols =
// tbl_cols_5e;` (both, not either alone): the original's IL evaluates tv, cols, then &tmp.
static inline int W_55F200(VisGrid* g) { return g->w_14; }
static inline int H_55F200(VisGrid* g) { return g->h_18; }
#endif

#include "app/C_vt61D5A8.hpp"
// 0x55F5E0 — how many listed (+0x338) class-0x2D objects stand on a grid cell
// whose byte is v.
#include "engine-late/C_zonemap.hpp"   // folded: Grid55F5E0, Water55F200

// 0x55F850 — whether one of the 8 tiles around (x, y) has terrain byte +5 == v.
struct Tile55F850 { char pad_00[5]; unsigned char b5; char pad_06[0x1c - 6]; };
#include "ui/C_vt6213C0.hpp"   // folded: Map531470, Map531960, Map55F850, T48DA30Map
struct Ctx55F850 { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct Player55F850 { char pad_00[0x5278]; Ctx55F850* ctx_5278; };

// 0x55F910 — lazily cache a value from a global-ish chain, field at 171.

// 0x55F940 — same lazy cache for the second chain value.

// 0x55F9B0 — add a unit object: forward its id, type ids, tile position,
// owner, hit points and three virtual float stats to 0x55FA40.
class Unit55F9B0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b();
    virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b();
    virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b();
    virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46();
    virtual float V11C();                                // +0x11C
    virtual void s48();
    virtual float V124();                                // +0x124
    virtual float V128();                                // +0x128
    int id_4;                     // +0x04
    TRIBE_Master_Combat_Object* type_8;           // +0x08
    RGE_Player* info_c;           // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};

// 0x55FA40 — record (or refresh) object id in the +0x2BC table: a known id
// moves its 0x55A680 category in the per-player counts (0x567AE0) and is
// overwritten; else the first free slot (the table doubles when full) gets it
// and a foreign object goes to 0x567980. +0x24 is the world time, +0x28 the
// object's +0x218 slot. Counts the human's visible objects (sn 0xC9) per
// 0x5675E0 group at +0x11E0. Returns the record.
#ifndef MATCHED_NATIVE
class Obj55FA40V {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c(); virtual void s4d(); virtual void s4e(); virtual void s4f(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s5a(); virtual void s5b(); virtual void s5c(); virtual void s5d(); virtual void s5e(); virtual void s5f(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s6a(); virtual void s6b(); virtual void s6c(); virtual void s6d(); virtual void s6e(); virtual void s6f(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79(); virtual void s7a(); virtual void s7b(); virtual void s7c(); virtual void s7d(); virtual void s7e(); virtual void s7f(); virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85();
    virtual int V218();                                  // +0x218
    int id_4;                     // +0x04
    TRIBE_Master_Combat_Object* type_8;           // +0x08
    Vt55FA40* owner_c;            // +0x0C
};
#endif

#include "C_cluster_55FF90.hpp"

// 0x5603C0 — resolve an object id through the player and run 0x55FF90 on it.
#include "app/C_vt61D5A8.hpp"

// The 0x560660 trio (VA 0x560660/680/6A0, 20 bytes each): compare a word at
// +0x16 of the pointer held at the argument's +8 against three type markers,
// returning int 1/0. The arg arrives on the stack (stdcall, ret 4).
struct S5606 {
    char pad_00[8];
    char* field_8;
};

// 0x5612F0 — walk the upgrade chain from a negative class id (0x560BE0) through
// 0x560E10 and return the last id the player has available, or -1.
#include "C_cluster_560BE0.hpp"

// 0x561340 — find a build spot for unit type `type` (from node u, the saved
// search st, or the explicit type/rad/name): scan the box around the search
// centre in time-budgeted slices (resumable through st), scoring each
// footprint by the 0x7519F0 grid, and return a new 0x80-byte plan node
// (0x40B540) at the best spot; 0 while searching or on failure.
// WIP (full size, structure complete; ~250 loose diff lines, mostly register/
// slot choice): the original keeps `this` in ebx (home [esp+0x20], reloaded
// into ebx after the footprint loop) and u in ebp, and has no zero register;
// ours spills `this` to [esp+0x10] and VC6 hands ebx to the constant 0, which
// shifts every register role and stack slot after it. Block layout now
// matches: the first fail block sits inline after the GetObject test (goto
// chain into the last copy, not one `||` block that VC6 moved to the end),
// and the `Set_565100` arm sets res = 1 and joins the shared
// `st->state_10c = 0; return res;` tail like the original. Also: the 4-int
// distance compare d1-d2 schedules differently (an inline a*a+b*b helper was
// worse). Tried: dropping the `self` copy, box/lo2/hi2 store order (x first
// in source gives the original's y-first order), `best < sum`, `dist -= 10`.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_5502B0.hpp"
#include "app/C_vt61D460.hpp"
// local view kept: C_vt61D380 is embedded by value in C_vt61D384, so the
// 0x40B540 ctor (needed for `new` + its EH frame) can't live on it.
class Node40B540 {
public:
    Node40B540(float x, float y, float z, float a4, float a5, float a6, int type, char* name);
    char pad_00[0x80];
};
extern char g_7519F0;
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
// logic-check 2026-12-16: calls 62/63 = codegen: the original cross-jumps the three name-copy paths into one strncpy (0x5FCB40) call site; ours keeps two
// 2026-12-18 slot wave (blk 467, no change): frame size already equal (0x170); the slot order follows the
// register roles. Original: this in ebx from entry through Category_564F60 (home [esp+0x20]), u loaded into
// ebp before the state==1 test (one piece over all three name paths), tp in edi. Ours (ralog): `this` is
// split to an entry-only piece (ecx), #0 takes ebx over the head, tp ebx, u edi (piece only in the u path,
// reloaded after the shared strncpy). Orig->ours slots: sum 0x10/0x14, this 0x20/0x10, tp 0x2c/0x48,
// cat 0x30/0x34, size 0x34/0x38, r 0x40/0x3c. Arg counts of Blocked_24 and the other calls checked equal.
// Tried: zone as ternary/if-else/`u != 0`, `!st->state_10c`: no gain.

// sub_562550 (VA 0x562550) - member: dword +8 of entry i in the 44-byte table
// at +0xf20, when entry+0 is nonzero and entry+4 >= 1.

// 0x562790 — advance the current slot by one path entry: re-trace it with
// 0x550B60, fold the change into the slot sums and percentage, then move to the
// next entry / slot.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_5502B0.hpp"
struct Map562790 { char pad_00[0x120]; T550B60Obj* obj_120; };
struct Res562790 { char pad_00[0x74]; Map562790* map_74; };
#endif

// 0x563200 — the nearest recorded enemy object (not allied, class 0x2D, or
// 0x54 for a class-0x13 unit) whose 0x49A920 match lies at least 0.1 away.
// WIP: logic/layout match; register allocation differs: the original keeps
// this in edi and u in ebx (reloaded at the loop head), ours swaps them (this
// in ebx, u in edi). Tried pl/owner locals, inline player_100->f0f0, cached
// u->type_8, want as short / if-assign, best/d compare forms, nested ifs;
// Scripts/permute.py (18 rounds): no exact form.
#ifndef MATCHED_NATIVE
#include "sim/C_vt627094.hpp"   // folded: Unit563200
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
struct Obj563200 {
    int f0;
    int id_4;
    RGE_Master_Action_Object* type_8;
    char pad_0c[0x38 - 0xc];
    float x_38;
    float y_3c;
};
class List563200 {
public:
    RGE_Static_Object* Find_49A920(int type, float x, float y, int c, int d, Obj563200* o);
};
#include "ui/C_vt622368.hpp"   // folded: Owner5278_568DA0, Player563200, Player5671F0
#endif

// 0x5633D0 — time-sliced rebuild of the AI's placement map (the global byte
// grid 0x7519F0). st[0] is the phase (0 init, 1 own records, 2 terrain rect,
// 3 +0x338 objects, 4 +0x2BC records, 5 slot paths, 8 done), st[1]/st[3] the
// resume cursors, st[2] the 0x5673D0 pick. Returns 0 when the time budget ran
// out (call again), 1 when finished.
// WIP (full size, logic and switch/jump tables match): batch 44 fixed two things:
// mode-2 cases 0x21 and 7 call 0x473820 (FillRectAt, value 15), not Decay; and
// mode-1 case 7 is `goto m11_7` into mode-11 case 7 (the original's jump table
// points there). The phase-1 jump/tail structure now equals the original's, all
// 130 call targets match. Left (everything after +0x16A is shifted 3 bytes):
// (1) record test: original `lea eax,[ecx+eax*8]; cmp byte [eax+0xd],1`, ours
// `mov cl,[eax+edx*8+0xd]; cmp cl,1` (tried rec pointer/list/index locals, casts);
// loop test edx/eax vs ours eax/edx. (2) frame slots: original w at [esp+0x6c],
// ry [0x28]; ours packs w/ry at [0x20] (tried w/h order, rx inline). (3) phase 0
// `lea eax,[ecx-5]` vs ours `add ecx,-5` (tried `w - 5 < x`, `-5 + w`).
extern char g_7519F0;
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#include "ui/C_cluster_49B030.hpp"
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
extern RGE_Object_Manager* g_object_manager_66db74;
#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)

// 0x565670 — load the learn file (learn\<name><profile>.<player>, or
// learn\default.<player> for a null name): map size, the +0xF7C rectangles
// (0x5654B0) and +0x2BC records (0x55FA40, ids also into +0x2D0), the four
// +0x114C record arrays, then the +0x2E0 and +0x2F0 id lists.
#ifndef MATCHED_NATIVE
extern char g_6593A0[];   // "learn\\default.%d"
extern char g_659390[];   // "learn\\%s%s.%d"
#endif

// 0x567A50 — clear the per-player tables and re-add every record not owned by
// `player` (and, unless since == -1, seen at or after `since`).
#include <string.h>

// 0x565B80 — the nearest recorded non-gaia enemy object (not yet marked in the
// +0x300 grid, in the unit's map zone) for unit id: its tile goes to out and
// the grid cell is set to whether the unit's +0x1C0 test fails there.
#ifndef MATCHED_NATIVE
class Unit565B80 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c(); virtual void s4d(); virtual void s4e(); virtual void s4f(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s5a(); virtual void s5b(); virtual void s5c(); virtual void s5d(); virtual void s5e(); virtual void s5f(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s6a(); virtual void s6b(); virtual void s6c(); virtual void s6d(); virtual void s6e(); virtual void s6f();
    virtual int Test_1C0(Point3i p, float r, int a, int* b, int c, int d, int e);   // +0x1C0
    char Zone_52BEA0();
    char ZoneAt_52BDB0(int x, int y);
    float Dist_52B510(float x, float y, float z);
    int id_4;
    TRIBE_Master_Combat_Object* type_8;
    char pad_0c[0x40 - 0xc];
    float z_40;
};
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_vt620BF8.hpp"
extern char g_7519A0;
extern char g_7519C8;
#endif
// 0x565E30 — landing tile for a transport: around record `id`'s tile (box of
// radius r, clamped) pick the passable tile (terrain 2, explored, same zones as
// unit and target) whose 5x5 neighbourhood is all standable for unit (or
// water/shore 1/0x16/0x17), scoring distance + rand()%(3r) + r if unit can
// path to the record, minus the 0x7519C8/0x7519A0 occupancy shares; the best
// goes to out. 1 if found.
#ifndef MATCHED_NATIVE
class Unit565E30 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c();
    virtual int CanStand_134(float x, float y);                                   // +0x134
    virtual void s4e(); virtual void s4f(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s5a(); virtual void s5b(); virtual void s5c(); virtual void s5d(); virtual void s5e(); virtual void s5f(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s6a(); virtual void s6b(); virtual void s6c(); virtual void s6d(); virtual void s6e(); virtual void s6f(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75();
    virtual int Path_1D8(int* from, int* to, float range, int* res, int a5);   // +0x1D8
    int Spot_52BFB0(int x, int y, int* out, int a4, int a5, int a6);
    char Zone_52BEA0();
    char ZoneAt_52BDB0(int x, int y);
};
struct Tile565E30 { char pad_00[5]; unsigned char terrain_5; char pad_06[0x1c - 6]; };
struct Map565E30 { char pad_00[0x8e8c]; Tile565E30** rows_8e8c; };
#endif

// 0x566A50 — distance to the nearest listed (+0x338) building that o's unit
// class can use (by building class; walls 0x6D only if walls) in o's map zone;
// its id goes to *id (-1 if none).

// 0x567070 — collect into `out` the ids of recorded objects of players 0x18
// accepts that are alive, at most state 2 and whose range (+0x128) reaches
// (x, y).
#ifndef MATCHED_NATIVE
class Unit567070 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual float Range_128();   // +0x128
    float Dist_52B510(float x, float y, int flag);
    int id_4;
    char pad_08[0x30 - 0x8];
    float hp_30;
    char pad_34[0x48 - 0x34];
    unsigned char state_48;
};
#endif

// 0x5671F0 — for unit id: the class-0x2A record (refreshing its tile) whose
// object is idle, accepted by the player's +0x88 map test, in the unit's map
// zone and not excluded by 0x583670, with the smallest distance * (crowding+1).
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"   // folded: Owner5278_568DA0, Player563200, Player5671F0
#include "sim/C_vt629C5C.hpp"
#endif

// 0x5676C0 — the object's footprint: [x-r, y-r] .. [x+r, y+r] for a radius r
// truncated from the type's +0x34; an integral radius ends one tile earlier.
// 0x567440 — scan every map tile: count it in its 4x4 sector cell
// (+0x1084), clear its grid byte (+0x300), feed the tile's objects of the
// tracked type sets to 0x55FF90, and count (+0x11DC) tiles on terrain
// 10/0x13/0xD/0x14 that hold a class-0xF object.
struct Tile567440 {
    char pad_00[5];
    unsigned char terrain_5;    // +5
    char pad_06[0xd - 6];
    unsigned char count_d;      // +D
    char pad_0e[0x14 - 0xe];
    Obj55FA40** objs_14;        // +14
    char pad_18[0x1c - 0x18];
};
struct Map567440 { char pad_00[0x8e8c]; Tile567440** rows_8e8c; };

// 0x5677B0 — object id was hit by other: if it is converting (action
// 0x25A) and other is a real unit, report the conversion target to the sim
// (0x58E080) unless it is busy, a 0x114 or class 0x1B/0x27; then, unless
// other is a class-0x34/0x52/0x6D object or a wall is within 10, stamp the
// world time on every 0x114C record within 6 tiles of id.
struct Act5677B0 { int Type_5BF820(); int Target_412C00(); };
class Obj5677B0 {
public:
    Act5677B0* Act_52BDA0();
    int f0;                     // +0
    int id_4;                   // +4
    TRIBE_Master_Combat_Object* type_8;         // +8
    RGE_Player* info_c;         // +C
    char pad_10[0x38 - 0x10];
    float x_38;                 // +38
    float y_3c;                 // +3C
    char pad_40[0x48 - 0x40];
    char state_48;              // +48
};
struct Sim5677B0 { void Note_58E080(Obj5677B0* o); };
#ifndef MATCHED_NATIVE
static inline RGE_Game_World* W5677B0() { return g_game_6645c4->world_41C; }
#endif

#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
inline RGE_Game_World* World_567BF0() { return g_game_6645c4->world_41C; }
#endif

// 0x567BF0 — fraction of map cells whose grid value is 0xFF or 2.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
class Map567BF0 {
public:
    int W_47D9F0();
    int H_47DA00();
};
#endif
#include "sim/S567BC0.hpp"   // S567BC0 / S567BD0

// 0x567FC0 — List55FA40: is v in the list? (by reference)
// 0x567EB0 — mark every tile of object id's map zone as 2 in the +0x300
// grid, skipping 0xFF cells and terrain 0xF (0x5DDB50).
#ifndef MATCHED_NATIVE
class Map567EB0 { public: int Width_47D9F0(); int Height_47DA00(); };
struct W567EB0 { char pad_00[0x34]; Map567EB0* map_34; };
inline W567EB0* W_567EB0() { return (W567EB0*)g_game_6645c4->world_41C; }
#endif

// 0x568DA0 — pick the next attack site for group g against `player` (-1: any).
// A remembered site (g +0x138 list) the leader can still reach in its zone wins
// at once. Otherwise (unless a search is pending: g flag 6) every live, visible,
// reachable enemy record is scored into the function-local static candidate
// table at 0x751A28 (0x5680B0/0x5685F0/0x568840), with the recent-attack ring
// (+0x2094) as blockers. The candidates are then tried in order (resumable:
// g +0x254, time budget from `start`): a land path (0x4A7CC0), a boat landing
// (slot +0x1CC, terrains 0x16/0x17) or a transport id list (slot +0x1C8).
// *found gets the candidate's +0x1C flag, *ok whether a land path exists.
struct S569BC0 {
    int id_0;                     // +0
    int id_4;                     // +4
    int f8;                       // +8
    int fc;                       // +C
    float f10, f14, f18;          // +10
    int f1c;                      // +1C
    int f20, f24, f28, f2c, f30;  // +20
    void Reset_569BC0();
};
struct S569C00 {
    float min_0, max_4;           // +0
    float min_8, max_c;           // +8
    float min_10, max_14;         // +10
    int cells_18[0x3400];         // +18
    int fd018;                    // +D018
    char pad_d01c[0xe020 - 0xd01c];
    int fe020;                    // +E020
    void Reset_569C00();
};
#ifndef MATCHED_NATIVE
#include "sim/C_global_751A28.hpp"
#include "sim/C_vt629C38.hpp"
#include "ui/C_vt621ECC.hpp"      // TArrPath (0x4A6E60 point list)
#include "engine-late/T5E5CF0Map.hpp"
struct Vec568DA0 { float x, y, z; };
#include "ui/C_vt622368.hpp"   // folded: S412C30Player, T662Player, T53F670Player, Info62A1AC, Owner568DA0
// The 0x52BDA0 unit AI object: slot +0xC0 asks whether it may target id.
class AI568DA0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05();
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d();
    virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual int Knows_C0(int id, int a2);   // +0xC0
};
class Unit568DA0 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8();
    virtual char Seen_FC(void* player);  // +0xFC 0 unseen, 0x80 explored only
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114();
    virtual void v118(); virtual void v11c(); virtual void v120(); virtual void v124();
    virtual float Radius_128();  // +0x128
    virtual void v12c(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140();
    virtual void v144(); virtual void v148(); virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158();
    virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c(); virtual void v170();
    virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18c(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c(); virtual void v1a0();
    virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4(); virtual void v1b8();
    virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual int Path_1C8(int id, float range, int a3, int player, int a5, List55FA40* out);  // +0x1C8 0x48DA30
    virtual int Path_1CC(Point3i tile, float range, int id, int a6, int a7, int a8, int a9, int a10,
                         int a11, TArrPath* path);  // +0x1CC 0x48DC00
    virtual int Line_1D0(int kind, float* x, float* y, TArrPath* path);  // +0x1D0 0x48DCD0
    virtual void v1d4(); virtual void v1d8(); virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void v1ec(); virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214(); virtual void v218();
    virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228(); virtual void v22c(); virtual void v230();
    virtual void v234(); virtual void v238();
    virtual Vec568DA0 Pos_23C();  // +0x23C 0x407CB0
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288();
    virtual int Moving_28C();  // +0x28C 0x48F7F0
    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;           // +0x08
    RGE_Player* info_c;          // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[4];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char f48;            // +0x48
    unsigned char Zone_52BEA0();
    unsigned char ZoneAt_52BDB0(int x, int y);
    AI568DA0* AI_52BDA0();
};
// The +0x5278 game player: slot +0x1C (allied with player p).
// 0x567070 takes the position by value.
class Ai568DA0 { public: void Collect_567070(Vec568DA0 pos, List55FA40* out); };
// Id list of the transport branch (dtor = the 0x569C40 free).
struct Ids568DA0 : List55FA40 {
    Ids568DA0() { data = 0; count = 0; limit = 0; cap = 0; }
    ~Ids568DA0()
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
int __cdecl sub_4A7CC0(Unit568DA0* u, Unit568DA0* t, Vec568DA0 from, Vec568DA0 to, float range,
                       float* len, int a11, int a12, int nblk, Rec751A28* blk, void* path);
extern void __cdecl sub_5FD62D(void (__cdecl* fn)());   // atexit
extern C_global_751A28 g_751a28;    // function-local static of 0x568DA0
extern List55FA40 g_751a18;         // function-local static of 0x568DA0
extern unsigned char g_75fa50;      // their guard bits
extern unsigned int g_6298cc[32];   // bit masks
void Free_569C40();
void M_569C70();
static inline RGE_Game_World* W568DA0() { return g_game_6645c4->world_41C; }
static inline void Clr568DA0(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits &= ~g_6298cc[b]; }
static inline void Set568DA0(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits |= g_6298cc[b]; }
#pragma intrinsic(memset)
#endif
// logic-check 2026-12-16: imms 0/1 = codegen: -0xDBBA0 is our add eax,0xFFF24460 for the original's sub eax,900000
// 2026-12-17 big-WIP wave: `sub eax,900000` still not reproduced: 900000u,
// (unsigned)((int)now - 900000), int now, -900000 + now, unsigned cast of the
// literal all give add -900000.
#ifndef MATCHED_NATIVE
static inline int AcG568DA0_1(TacticalAIGroup* p) { return p->count_f0; }
static inline C_vt629C38_Flags AcG568DA0_2(TacticalAIGroup* p) { return p->flags_1a0; }
static inline int AcG568DA0_7(Unit568DA0* p) { return p->id_4; }
static inline int AcG568DA0_29(C_cluster_55FA40::Track55FA40* p) { return p->f10; }
static inline Player55FA40* AcG568DA0_30(C_cluster_55FA40* p) { return p->player_100; }
#endif
#ifndef MATCHED_NATIVE
#pragma function(memset)
#endif

// 0x569C40 — free the static id list at 0x751A18 (atexit cleanup).
extern List55FA40 g_751a18;

// 0x569C80 — average position of a group of objects (ids[0..n)): all must
// exist and share one zone and water/land kind (0x560620); *all12 stays 1
// only if every type class (+0x16) is 0x12, *first gets the first such id.
struct Vec569C80 {
    float x, y, z;
    void operator+=(const Vec569C80& v) { x += v.x; y += v.y; z += v.z; }
};
class Unit569C80 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238();
    virtual Vec569C80 Pos_23C();  // +0x23C
    int id_4;                     // +4
    TRIBE_Master_Combat_Object* type_8;           // +8
};

// 0x569DD0 — remember an attack: a ring node (+0x2094 sentinel) with the
// object's position, the target's id/class/size (min 4) and position (or -1,
// -1, 5 and the object's position again) and the world time.
#include <new>
struct Vec569DD0 {
    float x, y, z;
    Vec569DD0() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Node569DD0 {
    int id_0;                   // +0
    Vec569DD0 pos_4;            // +4
    int target_10;              // +10
    int class_14;               // +14
    int size_18;                // +18
    Vec569DD0 pos_1c;           // +1C
    int time_28;                // +28
    Node569DD0* next_2c;        // +2C
    Node569DD0* prev_30;        // +30
    Node569DD0()
    {
        id_0 = -1;
        pos_4.Set(0, 0, 0);
        class_14 = -1;
        target_10 = -1;
        size_18 = 0;
        pos_1c.Set(0, 0, 0);
        time_28 = 0;
    }
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class Unit569DD0 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual float Size_128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238();
    virtual Vec569DD0 Pos_23C();  // +0x23C
    int id_4;                     // +0x04
    void* type_8;                 // +0x08
    RGE_Player* info_c;           // +0x0C
};

// 0x56A0A0 — the best listed (+0x2060) target for self: drop entries that
// are gone, dead (+0x30 == 0) or busy (+0x48 > 2); class-4 units only take
// class-0x34 targets that are not crowded (0x56A720); score = cost (0x582960)
// - 10 * distance - hit points / 5. Returns its id, -1 if none.
class Obj56A0A0 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128();
    virtual float V_12c();      // +0x12C
    int id_4;                   // +4
    TRIBE_Master_Combat_Object* type_8;         // +8
    char pad_0c[0x30 - 0xc];
    float hp_30;                // +30
    char pad_34[0x48 - 0x34];
    unsigned char state_48;     // +48
};
#include "sim/C_vt629C5C.hpp"
// The out-of-line-growing form of List55FA40::Ref (0x440A20).
static inline int& RefR56A0A0(List55FA40* l, int i)
{
    if (i > l->cap - 1)
        l->Resize_440A20(i + 1);
    return l->data[i];
}
static inline int& RefA56A0A0(List55FA40* l, int i)
{
    if (i > l->cap - 1) {
        int n = i + 1;
        int nc;
        if (n >= l->cap)
            nc = (l->cap + 32 > n) ? l->cap + 32 : n;
        else
            nc = n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (p) {
            for (int j = 0; j < l->cap && j < nc; j++) p[j] = l->data[j];
            sub_5F90B0(l->data);
            l->data = p;
            l->cap = nc;
        }
    }
    return l->data[i];
}

// 0x56A720 — whether another listed (+0x2060) object with state 2 (+0x48)
// stands within its own size + 1 of object id.
class Obj56A720 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124();
    virtual float Size_128();   // +0x128
    char pad_04[0x48 - 4];
    char state_48;              // +48
};

#undef MAP_5633D0
#pragma function(memset)
#pragma intrinsic(strcpy)

// ---- functions defined below that earlier ones call
void Free_569C40();
void M_569C70();

// WIP: logic complete, instruction stream nearly identical; left: two frame-slot
// swaps (loop 1: orig counter [esp+0x14] and d in the dead pos home, ours the
// reverse; loop 2: d/i swapped), the esi/edi reloads after loop 1 sit in each
// arm of the sum test in the original, and one jcc chain after loop 2. Tried a
// function-scope d, pad scan 0..63 (no effect), permute.py 6x60 (87 lines).
WIP_FUNC(0x5680B0)
void C_global_751A28::Add_5680B0(int* ids, int n, List55FA40* list, float* pos, int zone,
                                 RGE_Action_Object* o, int rec)
{
#ifndef MATCHED_NATIVE
    if (!ids)
        return;
    if (n <= 0)
        return;
    if (!o)
        return;
    if (count_d018 >= 0x400)
        return;
    cands_18[count_d018].id_0 = o->id_04;
    cands_18[count_d018].id_4 = rec;
    if (o->master_08->cls_16 == 0x1b || o->master_08->cls_16 == 0x27)
        cands_18[count_d018].flag_c = 1;
    else
        cands_18[count_d018].flag_c = 0;
    RGE_Master_Static_Object* t = o->master_08;
    if ((t->cls_16 == 3 || t->cls_16 == 0x31)
        && (t->id_10 == 0x46 || t->id_10 == 0x232 || t->id_10 == 0x248 || t->id_10 == 0x67
            || t->id_10 == 0x32 || t->id_10 == 0xd1 || t->id_10 == 0x44))
        cands_18[count_d018].f8 = 0;
    else
        cands_18[count_d018].f8 = 1;
    cands_18[count_d018].z_18 = o->Dist_52B510(pos[0], pos[2], 0);
    if (cands_18[count_d018].z_18 < minz_10)
        minz_10 = cands_18[count_d018].z_18;
    if (cands_18[count_d018].z_18 > maxz_14)
        maxz_14 = cands_18[count_d018].z_18;
    RGE_Action_Object* first = 0;
    float sum = 0;
    int i;
    for (i = 0; i < n; i++) {
        RGE_Action_Object* u = W5680B0()->GetObject_5EA420(ids[i]);
        if (!u)
            continue;
        if (!first)
            first = u;
        float d = o->Get_4747F0((int)u);
        if (d <= g_61d998 && ((AI5680B0*)u->AI_52BDA0())->Knows_C0(o->id_04, 0) == 1)
            sum += o->hp_30 * 0.1f;
        else
            sum += d / u->Get_474800();
    }
    if (sum < g_61d998)
        cands_18[count_d018].x_10 = 3.4028235e+38f;
    else
        cands_18[count_d018].x_10 = o->hp_30 / sum;
    if (cands_18[count_d018].x_10 < minx_00)
        minx_00 = cands_18[count_d018].x_10;
    if (cands_18[count_d018].x_10 > maxx_04)
        maxx_04 = cands_18[count_d018].x_10;
    cands_18[count_d018].y_14 = 0;
    for (i = 0; i < n; i++) {
        RGE_Action_Object* u = W5680B0()->GetObject_5EA420(ids[i]);
        if (!u)
            continue;
        float s = 0;
        for (int j = 0; j < list->count; j++) {
            RGE_Action_Object* v = W5680B0()->GetObject_5EA420(Ref5680B0(list, j));
            if (!v || !v->AI_52BDA0())
                continue;
            float d = u->Get_4747F0((int)v);
            if (d <= g_61d998 && ((AI5680B0*)v->AI_52BDA0())->Knows_C0(u->id_04, 0) == 1)
                s += u->hp_30 * 0.1f;
            else
                s += d / v->Get_474800();
        }
        if (s < g_61d998) {
            cands_18[count_d018].y_14 = 3.4028235e+38f;
            break;
        }
        cands_18[count_d018].y_14 += u->hp_30 / s;
    }
    if (cands_18[count_d018].y_14 < g_61d998 && list->count <= 0)
        cands_18[count_d018].y_14 = 3.4028235e+38f;
    if (cands_18[count_d018].y_14 < miny_08)
        miny_08 = cands_18[count_d018].y_14;
    if (cands_18[count_d018].y_14 > maxy_0c)
        maxy_0c = cands_18[count_d018].y_14;
    if (first) {
        if ((unsigned char)first->Sound_52BDB0((int)o->world_x_38, (int)o->world_y_3c) != zone)
            cands_18[count_d018].f1c = 0;
        else
            cands_18[count_d018].f1c = 1;
    } else
        cands_18[count_d018].f1c = 0;
    count_d018++;
#endif
}

#ifndef MATCHED_NATIVE
// WIP: 29 instructions differ (was 31; permute: ternary for sflag_2c = f1c == 1 ? 25.0f : 0). Left: tot stays on x87 instead of spilling to dead ai slot + colour order.
// guided search 2026-12-17: blk 26 -> 22 via L229: ternary `c->f1c == 1 ? 25.0f : 0` -> if/else of two statements
// 2026-12-21 wave 3 (22 -> 6): the +0x1315 test indexes ai->a1315[player] (C_cluster_55FA40 header array)
// instead of the t pointer: (1) fixed. Left: (2) tot kept on x87 across the class-0x1B test (orig: fst to the dead
// ai arg slot, reload); 6 tail spellings (nested if, !(<), goto next, master local, else goto) no change.
// 2026-12-21 wave 4: `c->total_30 = 0;` gives the same `mov [esi+0x20],eax` as the old int-cast store.
// tot still stays on x87: tot = total re-read, chained `c->total_30 = tot = ...`, a float* to total,
// tot also assigned in the 0/100/99 paths, compare spellings, inline accessors at every member read: 6.
WIP_FUNC(0x5685F0)
void C_global_751A28::Score_5685F0(C_cluster_55FA40* ai)
{
    int i = 0;
    TRIBE_Game* g = g_game_6645c4;
    float dx = maxx_04 - minx_00;
    float dy = maxy_0c - miny_08;
    float dz = maxz_14 - minz_10;
    float tot;
    if (count_d018 <= 0)
        return;
    do {
        Cand751A28* c = &cands_18[i];
        RGE_Static_Object* o = W()->GetObject_5EA420(c->id_0);
        if (!o) {
            c->total_30 = 0;
            goto next;
        }
        if (c->x_10 < 3.4028235e+38f) {
            if (g->Get_5BB150() == 1 && o->master_08->cls_16 == 0x3b) {
                c->total_30 = 100.0f;
                goto next;
            }
            char* t = (char*)ai + o->owner_0c->player_id;
            if (t[0x130c] == 1 && (o->master_08->cls_16 == 0x2b || o->master_08->id_10 == 0x68)) {
                Rec55FA40* r = ai->Find_55F970(c->id_4);
                if (r && r->f28 == 1)
                    c->total_30 = 100.0f;
                else
                    c->total_30 = 99.9f;
                goto next;
            }
            if (ai->a1315[o->owner_0c->player_id] == 1 && o->master_08->id_10 == 0x114) {
                c->total_30 = 100.0f;
                goto next;
            }
            if (o->master_08->id_10 == 0x68 && ai->player_100->attrs.Get_579640(0x6a) == 1) {
                c->total_30 = 100.0f;
                goto next;
            }
        }
        if (dx < 1e-07f)
            c->sx_20 = 25.0f;
        else
            c->sx_20 = 25.0f - (c->x_10 - minx_00) / dx * 25.0f;
        if (dy < 1e-07f)
            c->sy_24 = 25.0f;
        else
            c->sy_24 = 25.0f - (c->x_10 - minx_00) / dx * 25.0f;
        if (dz < 1e-07f)
            c->sz_28 = 25.0f;
        else
            c->sz_28 = 25.0f - (c->z_18 - minz_10) / dz * 25.0f;
        if (c->f1c == 1)
            c->sflag_2c = 25.0f;
        else
            c->sflag_2c = 0;
        tot = c->sz_28;
        tot += c->sx_20;
        tot += c->sflag_2c;
        tot += c->sy_24;
        c->total_30 = tot;
        if (o->master_08->cls_16 == 0x1b && tot >= g_61d990)
            c->total_30 = 99.0f;
next:
        i++;
    } while (i < count_d018);
}
#endif

#pragma intrinsic(memset)
MATCH_FUNC(0x568840)
void C_global_751A28::Order_568840(C_cluster_55FA40* ai)
{
    int j = 0;
    memset(g_75fa54, 0, sizeof(g_75fa54));
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->total_30 < 100.0f)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 1 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 1 || c->f8 == 1)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 0 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 1 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 1 || c->f8 == 1)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 0 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
}
#pragma function(memset)
#pragma function(memset)

// 0x568C30 — append a record, growing to 10 / doubling when full.
MATCH_FUNC(0x568C30)
int C_global_751A28::Add_568C30(int a, int b, int c, int d)
{
    if (count_e020 >= cap_e024 || cap_e024 == 0) {
        if (cap_e024 == 0 && !Grow_568CF0(10))
            return 0;
        if (!Grow_568CF0(cap_e024 * 2))
            return 0;
    }
    recs_e01c[count_e020].a = a;
    recs_e01c[count_e020].b = b;
    recs_e01c[count_e020].c = c;
    recs_e01c[count_e020].d = d;
    count_e020++;
    return 1;
}

// 0x568CF0 — grow the record array to n entries (copying the live ones).
MATCH_FUNC(0x568CF0)
int C_global_751A28::Grow_568CF0(int n)
{
    if (n > 0 && cap_e024 < n) {
        Rec751A28* p = (Rec751A28*)sub_5F8F60(n * 16);
        if (p) {
            int i = 0;
            if (recs_e01c) {
                for (; i < count_e020; i++)
                    p[i] = recs_e01c[i];
                sub_5F90B0(recs_e01c);
            }
            recs_e01c = p;
            cap_e024 = n;
            return 1;
        }
    }
    return 0;
}

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma intrinsic(memset)
#pragma function(strcpy)
// 2026-12-21 wave 6 (200 -> 150: g->count_f0, g->flags_1a0, o->id_4, t->f10 and one player_100 read through inline accessors at one site each; E5's accgreedy).
WIP_FUNC(0x568DA0)   // 3599 vs 3611 B, logic complete; from +0x600 (track ring, candidate loop) only frame offsets and `add eax,-900000` (orig `sub eax,900000`; every spelling tried gives add); before that register roles: orig keeps g in esi only up to the static init (reloaded after), the 0x400 counter and j in ebp and no zero/one constant registers, and `this` in ebx across the shore x-loop (hit byte in memory); ours g in ebp, zero const in esi, hit in bl (tried: static as real C++ statics, j/x/y/o scopes, hit types, loop forms, permute 6x40)
Rec55FA40* C_cluster_55FA40::Find_568DA0(int player, TacticalAIGroup* g, unsigned int start, int* found,
                                         int otherZone, int boat, int* ok)
{
#ifndef MATCHED_NATIVE
    if (!g)
        return 0;
    if (!g->units_50 || g->count_f0 <= 0) {
        Clr568DA0(&g->flags_1a0, 6);
        return 0;
    }
    Unit568DA0* leader = (Unit568DA0*)player_100->Get_410F20(g->NthUnit_570AA0(0));
    if (!leader)
        goto fail;
    if (!(g_75fa50 & 1)) {
        g_75fa50 |= 1;
        S569BC0* c = (S569BC0*)g_751a28.cands_18;
        for (int cn = 0x400; cn; cn--, c++)
            c->Reset_569BC0();
        ((S569C00*)&g_751a28)->Reset_569C00();
        sub_5FD62D(M_569C70);
    }
    if (!((AcG568DA0_2(g).bits & g_6298cc[6]) > 0)) {
        int zone = -1;
        int first = -1;
        int water = 1;
        int all12 = 0;
        Vec568DA0 sum;
        sum.x = 0;
        sum.y = 0;
        sum.z = 0;
        if (!Center_569C80(g->units_50, g->count_f0, &water, &zone, (Vec569C80*)&sum, &all12, &first))
            goto fail;
        Unit568DA0* u12 = (Unit568DA0*)W568DA0()->GetObject_5EA420(first);
        int j = g->f138;
        if (j > 0) {
            for (j--; j >= 0; j--) {
                Unit568DA0* o = (Unit568DA0*)player_100->Get_410F20(g->Get_5716A0(j));
                if (o && leader->ZoneAt_52BDB0((int)o->x_38, (int)o->y_3c) == zone
                    && sub_4A7CC0(leader, o, leader->Pos_23C(), o->Pos_23C(), 0, 0, -1, -1, 0, 0, 0) == 1) {
                    *found = 1;
                    *ok = 0;
                    if (j == g->f138 - 1)
                        g->f138 = 0;
                    Clr568DA0(&g->flags_1a0, 6);
                    return Find_55F970(o->id_4);
                }
            }
        }
        g_751a28.miny_08 = 3.402823466e+38f;
        g_751a28.minx_00 = 3.402823466e+38f;
        g_751a28.minz_10 = 3.402823466e+38f;
        g_751a28.maxy_0c = -1.0f;
        g_751a28.maxx_04 = -1.0f;
        g_751a28.maxz_14 = -1.0f;
        memset(g_751a28.cands_18, 0, sizeof(g_751a28.cands_18));
        g_751a28.count_d018 = 0;
        g_751a28.count_e020 = 0;
        for (int i = 0; i < count_2b8; i++) {
            Rec55FA40* r = &recs_2bc[i];
            if (r->id_0 == -1)
                continue;
            if (r->b_b != player && player != -1)
                continue;
            Unit568DA0* o = (Unit568DA0*)player_100->Get_410F20(r->id_0);
            if (!o)
                continue;
            if (o->info_c->b_a2 == 2)
                continue;
            if (((RGE_Player*)AcG568DA0_30(this)->ctx_5278)->IsSelf_4AAEE0(o->info_c->player_id) == 1)
                continue;
            if (o->f48 > 2)
                continue;
            if (o->hp_30 == 0.0f)
                continue;
            if (o->type_8->type_04 != 0x50) {
                char seen = o->Seen_FC(player_100->f0f0);
                if (!seen)
                    continue;
                if (seen == (char)0x80 && !o->type_8->fog_visibility_6d)
                    continue;
                if (o->Moving_28C() == 1)
                    continue;
            }
            if (water == 1) {
                if (IsType_560620((Obj55FA40*)o) == 1)
                    continue;
                if (o->type_8->type_04 == 0x2d)
                    continue;
            }
            if (!water && !IsType_560620((Obj55FA40*)o) && o->type_8->id_10 != 0x2d) {
                if (o->type_8->cls_16 != 0x1b)
                    continue;
                char hit = 0;
                RGE_Map* map = W568DA0()->map_34;
                for (int x = (int)o->x_38 - 3; x <= (int)o->x_38 + 3 && !hit; x++) {
                    if (x >= 0 && x < map->width) {
                        for (int y = (int)o->y_3c - 3; y <= (int)o->y_3c + 3; y++) {
                            if (y >= 0 && y < map->height) {
                                if (leader->ZoneAt_52BDB0(x, y) == leader->Zone_52BEA0()) {
                                    hit = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (!hit)
                    continue;
            }
            if (otherZone == 1 && water == 1 && o->Zone_52BEA0() == zone)
                continue;
            if (all12 == 1 && u12 && u12->AI_52BDA0() && !u12->AI_52BDA0()->Knows_C0(AcG568DA0_7(o), 1))
                continue;
            if (!(g_75fa50 & 2)) {
                g_75fa50 |= 2;
                g_751a18.data = 0;
                g_751a18.count = 0;
                g_751a18.limit = 0;
                g_751a18.cap = 0;
                sub_5FD62D(Free_569C40);
            }
            ((Ai568DA0*)this)->Collect_567070(o->Pos_23C(), &g_751a18);
            g_751a28.Add_5680B0(g->units_50, AcG568DA0_1(g), &g_751a18, &sum.x, zone, (RGE_Action_Object*)o, i);
        }
        g_751a28.Score_5685F0(this);
        g_751a28.Order_568840(this);
        if (g_751a28.count_d018 <= 0)
            goto fail;
        for (Track55FA40* t = tracks_2094.next_2c; t != &tracks_2094; t = t->next_2c) {
            if (t->f14 == player) {
                unsigned int now = W568DA0()->world_time_10;
                if (now <= 900000 || (unsigned int)t->time_28 >= now - 900000) {
                    RGE_Action_Object* tg = W568DA0()->GetObject_5EA420(AcG568DA0_29(t));
                    if (tg && M_5605B0((Obj55FA40*)tg)) {
                        int x = (int)t->pos_1c[0];
                        int r = t->f18;
                        int x0 = x - r;
                        int y = (int)t->pos_1c[2];
                        int y0 = y - r;
                        int x1 = x + r;
                        int y1 = r + y;
                        g_751a28.Add_568C30(x0, y0, x1, y1);
                    }
                }
            }
        }
    }
    {
        float best = 16.0f;
        for (int k = 0; k < g->count_f0; k++) {
            Unit568DA0* u = (Unit568DA0*)W568DA0()->GetObject_5EA420(g->units_50[k]);
            if (u && u->Radius_128() < best)
                best = u->Radius_128();
        }
        int from = (g->flags_1a0.bits & g_6298cc[6]) > 0 ? g->f254 : 0;
        for (int n = from; n < g_751a28.count_d018; n++) {
            if (n > from && timeGetTime() - start >= player_100->f0f0->world_8c->budget_118) {
                Set568DA0(&g->flags_1a0, 6);
                g->f254 = n;
                return 0;
            }
            Unit568DA0* o = (Unit568DA0*)W568DA0()->GetObject_5EA420(
                g_751a28.cands_18[g_751a28.order_d01c[n]].id_0);
            if (!o)
                continue;
            g->f10 = 0;
            if (sub_4A7CC0(leader, o, leader->Pos_23C(), o->Pos_23C(), best, 0, -1, -1,
                           g_751a28.count_e020, g_751a28.recs_e01c, g->pad_04) == 1) {
                *found = g_751a28.cands_18[g_751a28.order_d01c[n]].f1c;
                *ok = 0;
                Clr568DA0(&g->flags_1a0, 6);
                g->f254 = 0;
                recs_2bc[g_751a28.cands_18[g_751a28.order_d01c[n]].id_4].f10++;
                return &recs_2bc[g_751a28.cands_18[g_751a28.order_d01c[n]].id_4];
            }
            g->f10 = 0;
            if (boat == 1) {
                Point3i tile;
                tile.x = (int)o->x_38;
                tile.y = (int)o->y_3c;
                tile.z = (int)o->z_40;
                TArrPath path(-1);
                if (leader->Path_1CC(tile, best, o->id_4, 0, 1, 0x16, 0x17, -1, -1, &path) == 1) {
                    *found = g_751a28.cands_18[g_751a28.order_d01c[n]].f1c;
                    *ok = 1;
                    if (*found) {
                        float lx, ly;
                        if (!leader->Line_1D0(1, &lx, &ly, &path) && !leader->Line_1D0(0x16, &lx, &ly, &path)
                            && !leader->Line_1D0(0x17, &lx, &ly, &path)
                            && sub_4A7CC0(leader, o, leader->Pos_23C(), o->Pos_23C(), best, 0, -1, -1, 0, 0,
                                          g->pad_04))
                            *ok = 0;
                    }
                    Clr568DA0(&g->flags_1a0, 6);
                    g->f254 = 0;
                    recs_2bc[g_751a28.cands_18[g_751a28.order_d01c[n]].id_4].f10++;
                    return &recs_2bc[g_751a28.cands_18[g_751a28.order_d01c[n]].id_4];
                }
            }
            Ids568DA0 ids;
            if (g_751a28.cands_18[g_751a28.order_d01c[n]].f1c == 1
                && leader->Path_1C8(o->id_4, best, 0, o->info_c->player_id, 0x1b, &ids) == 1) {
                g->f138 = 0;
                for (int m = 0; m < ids.count; m++) {
                    Unit568DA0* u = (Unit568DA0*)player_100->Get_410F20(ids.Ref(m));
                    if (u) {
                        M_5603C0(u->id_4);
                        g->Add_5716C0(u->id_4);
                    }
                }
                g->Add_5716C0(o->id_4);
                *found = g_751a28.cands_18[g_751a28.order_d01c[n]].f1c;
                *ok = 0;
                Clr568DA0(&g->flags_1a0, 6);
                g->f254 = 0;
                return Find_55F970(g->Get_5716A0(0));
            }
        }
        Clr568DA0(&g->flags_1a0, 6);
        g->f254 = 0;
        return 0;
    }
fail:
    Clr568DA0(&g->flags_1a0, 6);
    return 0;
#else
    return 0;
#endif
}
#undef MAP_5633D0
#pragma function(memset)
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x569BC0 — reset a 0x34-byte AI record: ids -1, bounds FLT_MAX, counters 0.
// local view kept: a separate 0x34-byte record, not the cluster object (owner class unknown)
MATCH_FUNC(0x569BC0)
void S569BC0::Reset_569BC0()
{
    id_4 = -1;
    id_0 = -1;
    fc = 0;
    f1c = 0;
    f18 = 3.402823466e+38f;
    f14 = 3.402823466e+38f;
    f10 = 3.402823466e+38f;
    f30 = 0;
    f2c = 0;
    f28 = 0;
    f24 = 0;
    f20 = 0;
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x569C00 — reset a map-sized influence record: three (FLT_MAX, -1) pairs,
// the 0x3400-entry table and two counters.
#pragma intrinsic(memset)
MATCH_FUNC(0x569C00)
void S569C00::Reset_569C00()
{
    min_8 = 3.402823466e+38f;
    min_0 = 3.402823466e+38f;
    min_10 = 3.402823466e+38f;
    max_c = -1.0f;
    max_4 = -1.0f;
    max_14 = -1.0f;
    memset(cells_18, 0, sizeof(cells_18));
    fd018 = 0;
    fe020 = 0;
}
#pragma function(memset)
#undef MAP_5633D0
#pragma function(memset)
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
MATCH_FUNC(0x569C40)
void Free_569C40()
{
    if (g_751a18.data) {
        sub_5F90B0(g_751a18.data);
        g_751a18.data = 0;
    }
    g_751a18.count = 0;
    g_751a18.limit = 0;
    g_751a18.cap = 0;
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x569C70 — empty static helper of this TU (bare ret, no code/data refs;
// follows the 0x569C40 static-table cleanup).
MATCH_FUNC(0x569C70)
void M_569C70()
{
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
MATCH_FUNC(0x569C80)
int C_cluster_55FA40::Center_569C80(int* ids, int n, int* water, int* zone, Vec569C80* sum, int* all12, int* first)
{
#ifndef MATCHED_NATIVE
    sum->x = 0;
    sum->y = 0;
    sum->z = 0;
    *all12 = 1;
    for (int i = 0; i < n; i++) {
        Unit569C80* o = (Unit569C80*)player_100->Get_410F20(ids[i]);
        if (!o)
            return 0;
        int z = (unsigned char)((Obj55FA40*)o)->Zone_52BEA0();
        int t = IsType_560620((Obj55FA40*)o);
        if (i == 0) {
            *zone = z;
            *water = t == 0;
        } else {
            if (z != *zone)
                return 0;
            if (t == 1) {
                if (*water == 1)
                    return 0;
            } else if (t == 0) {
                if (*water == 0)
                    return 0;
            }
        }
        *sum += o->Pos_23C();
        if (o->type_8->cls_16 == 0x12 && *first == -1)
            *first = o->id_4;
        if (o->type_8->cls_16 != 0x12)
            *all12 = 0;
    }
    sum->x /= n;
    sum->y /= n;
    sum->z /= n;
    return 1;
#else
    return 0;
#endif
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
MATCH_FUNC(0x569DD0)
void C_cluster_55FA40::Track_569DD0(int id, int targetId)
{
#ifndef MATCHED_NATIVE
    Unit569DD0* o = ((Unit569DD0*)World_567BF0()->GetObject_5EA420(id));
    Unit569DD0* t = ((Unit569DD0*)World_567BF0()->GetObject_5EA420(targetId));
    if (!o)
        return;
    void* p = sub_5F8F60(sizeof(Node569DD0));
    if (!p)
        return;
    Node569DD0* n = new (p) Node569DD0;
    n->id_0 = id;
    n->pos_4 = o->Pos_23C();
    if (t) {
        n->target_10 = t->id_4;
        n->class_14 = t->info_c->player_id;
        n->size_18 = (int)t->Size_128();
        if (n->size_18 < 4)
            n->size_18 = 4;
        n->pos_1c = t->Pos_23C();
    } else {
        n->target_10 = -1;
        n->class_14 = -1;
        n->size_18 = 5;
        n->pos_1c = o->Pos_23C();
    }
    n->time_28 = World_567BF0()->world_time_10;
    n->next_2c = (Node569DD0*)&this->tracks_2094;
    n->prev_30 = ((Node569DD0*)&this->tracks_2094)->prev_30;
    ((Node569DD0*)&this->tracks_2094)->prev_30->next_2c = n;
    ((Node569DD0*)&this->tracks_2094)->prev_30 = n;
#endif
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x569F40 — the nearest listed (+0x338) class-0x68 object to (x, y) whose
// hit points (+0x30) exceed a fifth of its type's maximum (+0x2A); -1 if none.
MATCH_FUNC(0x569F40)
int C_cluster_55FA40::Nearest_569F40(float x, float y)
{
#ifndef MATCHED_NATIVE
    float bestD = 3.402823466e+38f;
    int best = -1;
    for (int i = 0; i < list_338.count; i++) {
        RGE_Static_Object* o = (RGE_Static_Object*)player_100->f0f0->world_8c->Find_5EA420(list_338.Ref(i));
        if (o && o->master_08->id_10 == 0x68 && o->master_08->hit_points_2a * 0.2f < o->hp_30) {
            float d = o->Dist_52B510(x, y, 0);
            if (best == -1 || d < bestD) {
                bestD = d;
                best = o->id_04;
            }
        }
    }
    return best;
#else
    return -1;
#endif
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
MATCH_FUNC(0x56A0A0)
int C_cluster_55FA40::Pick_56A0A0(Obj56A0A0* self)
{
#ifndef MATCHED_NATIVE
    if (!self)
        return -1;
    int best = -1;
    float bestS = -3.402823466e+38f;
    char c4 = self->type_8->cls_16 == 4;
    for (int i = 0; i < list_2060.count; i++) {
        Obj56A0A0* o = (Obj56A0A0*)player_100->f0f0->world_8c->Find_5EA420(RefA56A0A0(&list_2060, i));
        if (!o) {
            list_2060.Remove(RefR56A0A0(&list_2060, i));
            i--;
            continue;
        }
        if (o->state_48 > 2 || o->hp_30 == 0.0f) {
            list_2060.Remove(list_2060.Ref(i));
            i--;
            continue;
        }
        if (c4) {
            if (o->type_8->cls_16 != 0x34)
                continue;
            if (o->V_12c() < 1e-7f)
                continue;
            if (Crowded_56A720(o->id_4))
                continue;
        }
        float cost = (float)((TribeTacticalAIModule*)&player_100->attrs)->Cost_582960(o->type_8->id_10);
        float s = cost - ((Unit55FA40*)self)->Dist_52B460((Obj55FA40*)o) * 10.0f - o->hp_30 * 0.2f;
        if (s > bestS) {
            bestS = s;
            best = o->id_4;
        }
    }
    return best;
#else
    return -1;
#endif
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x56A3B0 — rebuild the three candidate lists from the record table (only
// while the player still has its 0x6D unit) and push the next refresh 15 s out.
MATCH_FUNC(0x56A3B0)
void C_cluster_55FA40::Refresh_56A3B0()
{
    list_2060.Clear();
    list_2080.Clear();
    list_2070.Clear();
    if (player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1)) {
        for (int i = 0; i < count_2b8; i++) {
            int id = recs_2bc[i].id_0;
            if (id != -1) {
                Obj55FA40* o = player_100->f0f0->world_8c->Find_5EA420(id);
                if (o)
                    FilterCandidate_56A470(o);
            }
        }
    }
    next_2090 += 15000;
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// Filter a candidate object (within attr 0x4a range of the 0x6d unit) into one
// of the three id lists.
MATCH_FUNC(0x56A470)
void C_cluster_55FA40::FilterCandidate_56A470(Obj55FA40* o)
{
    if (!o)
        return;
    int t = o->info_c->player_id;
    if (t == 0 && o->type_8->id_10 != 0x7e)
        return;
    if (player_100->f0f0->Check_1c(t))
        return;
    Unit55FA40* u = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!u)
        return;
    float d = u->Dist_52B460(o);
    if (player_100->attrs.Get_579640(0x4a) < d)
        return;
    if (M_5605B0(o)) {
        list_2060.AddInline(o->id_4);
        return;
    }
    if (M_5606A0(o))
        list_2070.Add(o->id_4);
    else
        list_2080.AddInline(o->id_4);
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
MATCH_FUNC(0x56A720)
char C_cluster_55FA40::Crowded_56A720(int id)
{
    Obj55FA40* o = player_100->f0f0->world_8c->Find_5EA420(id);
    if (!o)
        return 0;
    for (int i = 0; i < list_2060.count; i++) {
        int k = list_2060.Ref(i);
        if (k == id)
            continue;
        Obj56A720* q = (Obj56A720*)player_100->f0f0->world_8c->Find_5EA420(k);
        if (q && q->state_48 == 2) {
            float d = ((Unit55FA40*)q)->Dist_52B460(o);
            if (q->Size_128() + 1.0f > d)
                return 1;
        }
    }
    return 0;
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)
