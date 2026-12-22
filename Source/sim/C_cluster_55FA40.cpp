#include "C_cluster_55FA40.hpp"
#include "crt/crt_callees.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "crt/win32_imports.hpp"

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
void __cdecl sub_4BE980(int fd, void* buf, int n);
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
int __cdecl sub_4BE7E0(int a1, int a2, int a3);           // open
int __cdecl sub_4BE860(int a1);                           // close
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n); // write
struct ListD55FA40 : List55FA40 {       // id list with the inline dtor (out-of-line copy 0x40B4C0)
    ~ListD55FA40()
    {
        if (data) {
            free_5F90B0(data);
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
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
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

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n); // write (also declared above, inside #ifndef MATCHED_NATIVE)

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
// WIP: logic from the asm (jump table 0,1,3,2 decoded), first draft. Left:
// register roles (orig: i ebp, this esi, i*24 ebx, o/t edi, then rr ebp and
// score esi; ours keeps this in ebp all along), the ty-branch Get(0xEC) call is
// tail-merged into the switch's shared call in ours, and VC6 threads the
// class-0x21 tests into the `> 5` check (the original re-tests).
// WIP: 222 instructions differ (was 233; permute: temp tmp1=t->id_4, parens around t->type_8->f16, swapped best after *x/*y stores; cleaned parens; kept tmp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 1/1 = codegen: frame size (0x24 vs ours 0x20)
// WIP: 195 instructions differ (was 222; permute: parens around t->y_3c kept for gain). Left: register/scheduling differences.
// guided search 2026-12-17: blk 190 -> 176 via L1718 goto fail -> `return -1;`
// 2026-12-21 wave 3 (176 -> 175): permuter parens around t->y_3c removed.
// 2026-12-21 wave 5 (175 -> 158): the ZoneAt row as an `unsigned char ry` local (scripted argument-local
// sweep; an int local 174). Left: register/scheduling differences throughout.
// 2026-12-21 wave 6 (139 -> 138): the lim attribute read's player_100 through an accessor (accgreedy).
// 2026-12-21 wave 6 (158 -> 139): the first class test and the `!= 7` test re-read t->type_8->cls_16
// instead of the c2 copy (copysub sweep + a greedy over the 13 c2 sites).
static inline Player55FA40* AcG55EB60_29(C_cluster_55FA40* p) { return p->player_100; }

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
#endif
// logic-check 2026-12-16: calls 62/63 = codegen: the original cross-jumps the three name-copy paths into one strncpy (0x5FCB40) call site; ours keeps two
// 2026-12-18 slot wave (blk 467, no change): frame size already equal (0x170); the slot order follows the
// register roles. Original: this in ebx from entry through Category_564F60 (home [esp+0x20]), u loaded into
// ebp before the state==1 test (one piece over all three name paths), tp in edi. Ours (ralog): `this` is
// split to an entry-only piece (ecx), #0 takes ebx over the head, tp ebx, u edi (piece only in the u path,
// reloaded after the shared strncpy). Orig->ours slots: sum 0x10/0x14, this 0x20/0x10, tp 0x2c/0x48,
// cat 0x30/0x34, size 0x34/0x38, r 0x40/0x3c. Arg counts of Blocked_24 and the other calls checked equal.
// Tried: zone as ternary/if-else/`u != 0`, `!st->state_10c`: no gain.
#ifndef MATCHED_NATIVE
static inline int AcG561340_3(Place55FA40* p) { return p->state_10c; }
static inline Vt55FA40* AcG561340_11(Player55FA40* p) { return p->f0f0; }
static inline int AcG561340_15(Place55FA40* p) { return p->cx_130; }
#endif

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
#include "ui/C_cluster_49B030.hpp"
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
// WIP: 291 instructions differ (was 352; permute: if->ternary Fill_473500, field ptr fp1=&o->type_8, temp tmp1 id_0, do-while->while(1)+break, split reassigned y into y_s1/y_s1_s1; cleaned tmp1, dead restore, ternary parens and formatting; kept fp1 and y_s1 init for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/4 = codegen: 0x5050505-style values are our switch tables past the body end; -5 is add ecx,-5 vs lea [ecx-5]; -2 is `and ~1; inc` vs `and 2; dec` for the same +-1 step; call targets identical in order
static inline Rec55FA40* Recs_5633D0(C_cluster_55FA40* p) { return p->recs_2bc; }

// 0x565670 — load the learn file (learn\<name><profile>.<player>, or
// learn\default.<player> for a null name): map size, the +0xF7C rectangles
// (0x5654B0) and +0x2BC records (0x55FA40, ids also into +0x2D0), the four
// +0x114C record arrays, then the +0x2E0 and +0x2F0 id lists.
#ifndef MATCHED_NATIVE
extern int __cdecl sub_4BE760(char* path, int mode);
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
#ifndef MATCHED_NATIVE
inline World55FA40* World_566A50() { return (World55FA40*)g_game_6645c4->world_41C; }
#endif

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

int __cdecl sub_55A680(short type, short cls);   // defined below
// 0x567980 — count one object into the per-player tables (by class column)
// and the three per-player totals.
int __cdecl sub_55A680(short a, short b);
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
inline RGE_Game_World* W_567EB0() { return g_game_6645c4->world_41C; }
#endif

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
int __cdecl sub_4A7CC0(Unit568DA0* u, Unit568DA0* t, Vec568DA0 from, Vec568DA0 to, float range,
                       float* len, int a11, int a12, int nblk, Rec751A28* blk, void* path);
extern C_global_751A28 g_751a28;    // function-local static of 0x568DA0
extern List55FA40 g_751a18;         // function-local static of 0x568DA0
extern unsigned char g_75fa50;      // their guard bits
extern unsigned int g_6298cc[32];   // bit masks
void Free_569C40();
void M_569C70();
static inline RGE_Game_World* W568DA0() { return g_game_6645c4->world_41C; }
static inline void Clr568DA0(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits &= ~g_6298cc[b]; }
static inline void Set568DA0(C_vt629C38_Flags* f, int b) { if (b >= 0 && b < 32) f->bits |= g_6298cc[b]; }
static inline int Test568DA0(C_vt629C38_Flags* f, int b) { return (f->bits & g_6298cc[b]) > 0; }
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
void Free_569C40();   // moved to Source/sim/tu_5680B0.cpp

void M_569C70();   // moved to Source/sim/tu_5680B0.cpp

// 0x569DD0 — remember an attack: a ring node (+0x2094 sentinel) with the
// object's position, the target's id/class/size (min 4) and position (or -1,
// -1, 5 and the object's position again) and the world time.
#include <new>
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
extern "C" long __cdecl _ftol(float);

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
        int* p = (int*)new_5F8F60(nc * 4);
        if (p) {
            for (int j = 0; j < l->cap && j < nc; j++) p[j] = l->data[j];
            free_5F90B0(l->data);
            l->data = p;
            l->cap = nc;
        }
    }
    return l->data[i];
}

#pragma intrinsic(strcpy)
// 0x55A680 — map a unit type (or, for classes 4 / 0x27, the class) to its
// column in the per-player tables (0x567B50); -1 if untracked.
MATCH_FUNC(0x55A680)
int __cdecl sub_55A680(short type, short cls)
{
    if (type == 0x53 || cls == 4)
        return 101;
    if (type == 0x1e7 || cls == 0x27)
        return 10;
    switch (type) {
    case 0xc:
        return 1;
    case 0x4:
        return 28;
    case 0x6:
        return 31;
    case 0x5:
        return 32;
    case 0x7:
        return 34;
    case 0x8:
        return 60;
    case 0xb:
        return 62;
    case 0xd:
        return 76;
    case 0x11:
        return 81;
    case 0x52:
        return 4;
    case 0x2d:
        return 6;
    case 0x32:
        return 7;
    case 0x46:
        return 12;
    case 0x44:
        return 16;
    case 0x48:
        return 19;
    case 0x31:
        return 20;
    case 0x4f:
        return 25;
    case 0x27:
        return 29;
    case 0x18:
        return 30;
    case 0x4d:
        return 36;
    case 0x4b:
        return 37;
    case 0x4a:
        return 38;
    case 0x28:
        return 43;
    case 0x49:
        return 44;
    case 0x29:
        return 58;
    case 0x2e:
        return 59;
    case 0x19:
        return 64;
    case 0x15:
        return 83;
    case 0x23:
        return 85;
    case 0x24:
        return 86;
    case 0x26:
        return 97;
    case 0x54:
        return 15;
    case 0x57:
        return 0;
    case 0x67:
        return 2;
    case 0xec:
        return 3;
    case 0x68:
        return 5;
    case 0xc7:
        return 8;
    case 0x9b:
        return 9;
    case 0xea:
        return 11;
    case 0xeb:
        return 13;
    case 0x65:
        return 21;
    case 0x75:
        return 22;
    case 0x6d:
        return 23;
    case 0xd1:
        return 24;
    case 0x114:
        return 26;
    case 0x5d:
        return 40;
    case 0x119:
        return 65;
    case 0xef:
        return 67;
    case 0xe8:
        return 68;
    case 0x7d:
        return 69;
    case 0xfa:
        return 80;
    case 0x80:
        return 84;
    case 0x118:
        return 89;
    case 0x117:
        return 91;
    case 0x11a:
        return 61;
    case 0x166:
        return 39;
    case 0x1d9:
        return 41;
    case 0x2a: case 0x14b:
        return 66;
    case 0x123:
        return 63;
    case 0x1a4:
        return 70;
    case 0x1ba:
        return 77;
    case 0x1a6:
        return 87;
    case 0x149:
        return 94;
    case 0x11b:
        return 95;
    case 0x14a:
        return 96;
    case 0x1c0:
        return 100;
    case 0x1da:
        return 33;
    case 0x1e7:
        return 10;
    case 0x1ec:
        return 27;
    case 0x212:
        return 50;
    case 0x213:
        return 55;
    case 0x216:
        return 57;
    case 0x20f:
        return 71;
    case 0x215:
        return 73;
    case 0x214:
        return 74;
    case 0x211:
        return 75;
    case 0x21b:
        return 78;
    case 0x210:
        return 79;
    case 0x21e:
        return 88;
    case 0x232:
        return 14;
    case 0x248:
        return 17;
    case 0x256:
        return 18;
    case 0x237:
        return 35;
    case 0x2b4:
        return 42;
    case 0x2b6:
        return 45;
    case 0x229:
        return 46;
    case 0x22f:
        return 47;
    case 0x22b:
        return 48;
    case 0x22d:
        return 49;
    case 0x22c:
        return 51;
    case 0x231:
        return 52;
    case 0x230:
        return 53;
    case 0x22a:
        return 54;
    case 0x22e:
        return 56;
    case 0x2b3:
        return 72;
    case 0x221:
        return 82;
    case 0x226:
        return 90;
    case 0x24c:
        return 92;
    case 0x224:
        return 93;
    case 0x222:
        return 98;
    case 0x239:
        return 99;
    }
    return -1;
}

#pragma intrinsic(memset)

MATCH_FUNC(0x567FC0)
int List55FA40::Contains_567FC0(const int& v)
{
    for (int k = 0; k < count && k < cap; k++)
        if (data[k] == v)
            return 1;
    return 0;
}

// 0x568000 — List55FA40: append v unless present; 1 if added.
MATCH_FUNC(0x568000)
int List55FA40::AddUnique_568000(int v)
{
    if (Contains(v))
        return 0;
    if (count > cap - 1)
        Grow(count + 1);
    data[count] = v;
    count++;
    return 1;
}
