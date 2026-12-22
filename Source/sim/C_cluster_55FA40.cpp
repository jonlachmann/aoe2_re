#include "C_cluster_55FA40.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views

// This object is the AI player's +0x1658 sub-object (vtable 0x62983C, ctor
// 0x55B520); 0x55A087 stores its address in the global 0x741F60.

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
extern int __cdecl sub_5FCA45();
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
// The two dead locals plus the lp/rp field pointers set the C2 symbol ids that
// order the SIB base/index of the +0x1144 and +0x2BC clear loops
// (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x55AE40)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
T_55AE40::T_55AE40(int a, int player)
    : B_55B520(a, player), f100(0), f104(-1), f1a8(-1), f2ac(-1), f2b0(-1), f2b4(0),
      count_2b8(500), grid_300(0xff, 0xff, 0xff), count_f14(200), count_f78(25), f80(0),
      f11dc(0), f1320(0), f1324(0), f1328(0), f132c(0), f1330(0)
{
    int i;
    int j;
    int pad0 = 0, pad1 = 0;  // symbol-id padding: SIB order (docs/matching.md)
    strcpy(name_120c, g_659370);
    for (i = 0; i < 40; i++)
        a108[i] = -1;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 4; j++) {
            a1ac[i][j] = 0;
            a22c[i][j] = 0;
        }
    lists_1144 = (int**)operator new(0x10);
    counts_1148 = (int*)operator new(0x10);
    int*** lp = &lists_1144;
    for (i = 0; i < 4; i++) {
        i[counts_1148] = 0;
        i[*lp] = 0;
    }
    for (i = 0; i < 11; i++)
        a11e0[i] = 0;
    for (i = 0; i < 4; i++) {
        a117c[i] = 0;
        a118c[i] = 1;
        a119c[i] = 1;
        a11ac[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        best_11bc[i] = -1;
        ids_11cc[i] = -1;
    }
    Rec55FA40** rp = &recs_2bc;
    recs_2bc = new Rec55FA40[count_2b8];
    if (recs_2bc) {
        for (i = 0; i < count_2b8; i++) {
            (*rp)[i].id_0 = -1;
            (*rp)[i].cls_4 = -1;
            (*rp)[i].f6 = -1;
            (*rp)[i].x_8 = 0;
            (*rp)[i].y_9 = 0;
            (*rp)[i].z_a = 0;
            (*rp)[i].b_b = 0;
            (*rp)[i].f_c = 0;
            (*rp)[i].f10 = 0;
            (*rp)[i].f14 = 0;
            (*rp)[i].f18 = 0;
            (*rp)[i].f1c = 0;
            (*rp)[i].f20 = 0;
            (*rp)[i].time_24 = -1;
        }
    }
    recs_f18 = new Rec8_55FA40[count_f14];
    if (recs_f18) {
        for (i = 0; i < count_f14; i++) {
            recs_f18[i].id_0 = -1;
            recs_f18[i].b_5 = 0;
            recs_f18[i].b_6 = 0;
            recs_f18[i].kind_4 = 0;
        }
    }
    cur_f1c = 0;
    for (i = 0; i < 2; i++) {
        slots_f20[i].flag_0 = 0;
        slots_f20[i].count_4 = 0;
        slots_f20[i].value_8 = 0;
        slots_f20[i].f_c = 0;
        slots_f20[i].pct_10 = 0;
        slots_f20[i].total_14 = 0;
        slots_f20[i].sum_18 = 0;
        slots_f20[i].sum_1c = 0;
        slots_f20[i].cur_20 = 0;
        slots_f20[i].f24 = 0;
        slots_f20[i].entries_28 = 0;
    }
    recs_f7c = new RecF7C_55FA40[count_f78];
    if (recs_f7c) {
        for (i = 0; i < count_f78; i++) {
            recs_f7c[i].id_0 = -1;
            recs_f7c[i].id_0 = -1;
            recs_f7c[i].x0_5 = 0;
            recs_f7c[i].y0_6 = 0;
            recs_f7c[i].x1_7 = 0;
            recs_f7c[i].y1_8 = 0;
            recs_f7c[i].player_9 = 0xff;
            recs_f7c[i].kind_a = 0xff;
            recs_f7c[i].f_c = 0;
            recs_f7c[i].f_e = 0;
            recs_f7c[i].f14 = -1;
        }
    }
    for (i = 0; i < 750; i++)
        counts_348[i] = 0;
    count_f00 = 0;
    f04[0] = -1;
    f04[1] = -1;
    f0c[0] = -1;
    f0c[1] = -1;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            cells_1084[i][j].f0 = 0;
            cells_1084[i][j].own_4 = 0;
            cells_1084[i][j].own_8 = 0;
        }
    for (i = 0; i < 4; i++) {
        recs_114c[i] = 0;
        caps_116c[i] = 0;
        counts_115c[i] = 0;
    }
    memset(a130c, 0, 9);
    memset(a1315, 0, 9);
    memset(table_1338, 0, sizeof(table_1338));
    memset(arr_1ff8, 0, sizeof(arr_1ff8));
    memset(arr_2018, 0, sizeof(arr_2018));
    memset(arr_2038, 0, sizeof(arr_2038));
    f1334 = sub_5FCA45() * 150000 / 0x7fff;
    f2058 = sub_5FCA45() * 60000 / 0x7fff;
    f205c = sub_5FCA45() * 7500 / 0x7fff;
    next_2090 = sub_5FCA45() * 7500 / 0x7fff;
    tracks_2094.next_2c = &tracks_2094;
    tracks_2094.prev_30 = &tracks_2094;
}
#pragma function(memset)
#endif
// 0x55B520 SIB note: both stores of the +0x1148/+0x1144 clear loop want the
// table base first; the 0x55AE40 recipe (named field pointers whose symbol ids
// are 3..7 mod 8, docs/matching.md "SIB base/index order") applies. Not done:
// this body also has a 4-byte frame and register-role diff in the recs loop.
// logic-check 2026-12-16: imms 2/2 = codegen: frame size only (sub/add esp 0x12C/0x138 vs ours 0x130/0x13C)
// Slot wave 2026-12-18 (157 -> 117, frame 0x12C now right): the old-version
// skip reads one `int d[2]` twice (orig has one 8-byte slot, not d2+d3); the
// k-loop, slot loop and six list loops each own block-scoped count/value
// locals (orig slots differ per loop). Left: slot order of the 8-counter/k
// (orig 0x24, ours 0x28), list n/v/copy (0x18/0x1c/0x20 vs 0x20/?/0x18),
// track-loop n (orig 0x14, shared with the k-loop count), slot-loop regs.
// 2026-12-21 wave 6 (117 -> 69): `T_55B520* self = this;` and the count_f14 read target as
// `&self->count_f14` (B5's accx5 self mode; a greedy self-> pass over the other read targets: no more).
WIP_FUNC(0x55B520)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
T_55B520::T_55B520(int player, int fd)
    : B_55B520(0, player), f100(0), grid_300(0xff, 0xff, 0xff), f80(0), f11dc(0), f1320(0),
      f1324(0), f1328(0), f132c(0), f1330(0)
{
    T_55B520* self = this;
    int i;
    int j;
    int k;
    int n;
    strcpy(name_120c, g_659370);
    sub_4BE980(fd, &f104, 4);
    sub_4BE980(fd, &f1a8, 4);
    for (i = 0; i < 40; i++)
        sub_4BE980(fd, &a108[i], 4);
    for (i = 0; i < 8; i++)
        for (j = 0; j < 4; j++) {
            sub_4BE980(fd, &a1ac[i][j], 4);
            sub_4BE980(fd, &a22c[i][j], 4);
        }
    lists_1144 = (int**)operator new(0x10);
    counts_1148 = (int*)operator new(0x10);
    for (i = 0; i < 4; i++) {
        i[counts_1148] = 0;
        i[lists_1144] = 0;
    }
    for (i = 0; i < 11; i++)
        a11e0[i] = 0;
    for (i = 0; i < 4; i++) {
        a117c[i] = 0;
        a118c[i] = 1;
        a119c[i] = 1;
        a11ac[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        best_11bc[i] = -1;
        ids_11cc[i] = -1;
    }
    for (k = 0; k < 4; k++) {
        int kn;
        sub_4BE980(fd, &kn, 4);
        for (i = 0; i < kn; i++) {
            int kv;
            sub_4BE980(fd, &kv, 4);
            Append_566470(k, kv);
        }
    }
    sub_4BE980(fd, &f2ac, 4);
    sub_4BE980(fd, &f2b0, 4);
    sub_4BE980(fd, &f2b4, 4);
    sub_4BE980(fd, &count_2b8, 4);
    recs_2bc = new Rec55FA40[count_2b8];
    if (!recs_2bc)
        return;
    for (i = 0; i < count_2b8; i++) {
        if (g_6611fc > 10.99f) {
            sub_4BE980(fd, &recs_2bc[i].id_0, 4);
            sub_4BE980(fd, &recs_2bc[i].cls_4, 2);
            sub_4BE980(fd, &recs_2bc[i].f6, 2);
            sub_4BE980(fd, &recs_2bc[i].x_8, 1);
            sub_4BE980(fd, &recs_2bc[i].y_9, 1);
            sub_4BE980(fd, &recs_2bc[i].z_a, 1);
            sub_4BE980(fd, &recs_2bc[i].b_b, 1);
            sub_4BE980(fd, &recs_2bc[i].f_c, 2);
            sub_4BE980(fd, &recs_2bc[i].f10, 4);
            sub_4BE980(fd, &recs_2bc[i].f14, 1);
            sub_4BE980(fd, &recs_2bc[i].f18, 4);
            sub_4BE980(fd, &recs_2bc[i].f1c, 4);
            sub_4BE980(fd, &recs_2bc[i].f20, 4);
            sub_4BE980(fd, &recs_2bc[i].time_24, 4);
            if (g_6611fc > 11.18f)
                sub_4BE980(fd, &recs_2bc[i].f28, 4);
            else
                recs_2bc[i].f28 = 0;
        } else {
            sub_4BE980(fd, &recs_2bc[i], 0x24);
        }
    }
    sub_4BE980(fd, &self->count_f14, 4);
    recs_f18 = new Rec8_55FA40[count_f14];
    if (!recs_f18)
        return;
    for (i = 0; i < count_f14; i++)
        sub_4BE980(fd, &recs_f18[i], 8);
    cur_f1c = 0;
    if (g_6611fc >= 10.7f) {
        for (k = 0; k < 2; k++) {
            Slot55FA40* s = &slots_f20[k];
            int cnt;
            if (g_6611fc >= 11.22f)
                sub_4BE980(fd, &s->flag_0, 4);
            else
                s->flag_0 = 1;
            sub_4BE980(fd, &cnt, 4);
            s->count_4 = cnt;
            if (cnt < 1)
                s->flag_0 = 0;
            if (g_6611fc >= 11.2f) {
                sub_4BE980(fd, &s->value_8, 4);
                sub_4BE980(fd, &s->pct_10, 4);
                sub_4BE980(fd, &s->total_14, 4);
                if (g_6611fc >= 11.34f)
                    sub_4BE980(fd, &s->sum_18, 4);
                else
                    s->sum_18 = 0;
                sub_4BE980(fd, &s->sum_1c, 4);
            } else {
                s->value_8 = 0;
                s->pct_10 = 0;
                s->total_14 = 0;
                s->sum_18 = 0;
                s->sum_1c = 0;
            }
            if (g_6611fc >= 11.29f) {
                sub_4BE980(fd, &s->cur_20, 4);
                sub_4BE980(fd, &s->f24, 4);
            } else {
                s->cur_20 = 0;
                s->f24 = 0;
            }
            if (cnt < 1) {
                s->entries_28 = 0;
            } else {
                s->entries_28 = new Entry55FA40[cnt];
                for (j = 0; j < cnt; j++) {
                    Entry55FA40* e = &slots_f20[k].entries_28[j];
                    if (g_6611fc >= 10.78f)
                        sub_4BE980(fd, &e->flag_0, 4);
                    sub_4BE980(fd, &e->f4, 4);
                    if (g_6611fc >= 10.78f)
                        sub_4BE980(fd, &e->count_8, 4);
                    sub_4BE980(fd, &e->len_c, 4);
                    if (g_6611fc >= 11.34f)
                        sub_4BE980(fd, &e->last_10, 4);
                    else
                        e->last_10 = 0;
                    if (g_6611fc >= 11.29f)
                        sub_4BE980(fd, &e->last_14, 4);
                    else
                        e->last_14 = 0;
                    sub_4BE980(fd, &e->x0_18, 8);
                    sub_4BE980(fd, &e->x1_20, 8);
                    s->value_8 += e->count_8;
                    s->total_14 += e->len_c;
                    s->sum_18 += e->last_10;
                    s->sum_1c += e->last_14;
                }
                s->pct_10 = 100 - (s->sum_18 + s->sum_1c) * 100 / s->total_14;
            }
            s->f_c = 0;
            for (j = 0; j < s->count_4; j++)
                if (s->entries_28[j].len_c > 3 && s->entries_28[j].flag_0 == 0)
                    s->f_c++;
        }
    } else {
        for (k = 0; k < 2; k++) {
            slots_f20[k].flag_0 = 0;
            slots_f20[k].count_4 = 0;
            slots_f20[k].value_8 = 0;
            slots_f20[k].f_c = 0;
            slots_f20[k].pct_10 = 0;
            slots_f20[k].total_14 = 0;
            slots_f20[k].sum_18 = 0;
            slots_f20[k].sum_1c = 0;
            slots_f20[k].cur_20 = 0;
            slots_f20[k].f24 = 0;
            slots_f20[k].entries_28 = 0;
        }
    }
    sub_4BE980(fd, &count_f78, 4);
    recs_f7c = new RecF7C_55FA40[count_f78];
    if (!recs_f7c)
        return;
    for (i = 0; i < count_f78; i++)
        sub_4BE980(fd, &i[recs_f7c], 0x18);
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_2c0.AddInline(lv);
        }
    }
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_2d0.AddInline(lv);
        }
    }
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_2e0.AddInline(lv);
        }
    }
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_2f0.AddInline(lv);
        }
    }
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_338.AddInline(lv);
        }
    }
    {
        int ln;
        sub_4BE980(fd, &ln, 4);
        for (i = 0; i < ln; i++) {
            int lv;
            sub_4BE980(fd, &lv, 4);
            list_328.AddInline(lv);
        }
    }
    for (i = 0; i < 750; i++)
        sub_4BE980(fd, &counts_348[i], 4);
    sub_4BE980(fd, &count_f00, 4);
    grid_300.Load_4735E0(fd);
    sub_4BE980(fd, f04, 8);
    sub_4BE980(fd, f0c, 8);
    if (g_6611fc < 10.78f) {
        int dummy;
        int d[2];
        sub_4BE980(fd, &dummy, 4);
        for (i = 0; i < 4; i++) {
            sub_4BE980(fd, d, 8);
            sub_4BE980(fd, d, 8);
        }
    }
    sub_4BE980(fd, &f80, 4);
    int len;
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_f84, len);
    name_f84[len] = 0;
    if (g_6611fc < 11.25f) {
        char buf[256];
        sub_4BE980(fd, buf, 0xff);
    }
    sub_4BE980(fd, cells_1084, 0xc0);
    sub_4BE980(fd, caps_116c, 0x10);
    sub_4BE980(fd, counts_115c, 0x10);
    for (k = 0; k < 4; k++) {
        if (caps_116c[k]) {
            recs_114c[k] = new Rec18_55FA40[caps_116c[k]];
            if (g_6611fc < 10.91f)
                sub_4BE980(fd, recs_114c[k], caps_116c[k] * 0x14);
            for (i = 0; i < caps_116c[k]; i++) {
                if (g_6611fc > 10.9f) {
                    sub_4BE980(fd, &recs_114c[k][i].id_0, 4);
                    sub_4BE980(fd, &recs_114c[k][i].x_4, 1);
                    sub_4BE980(fd, &recs_114c[k][i].y_5, 1);
                    sub_4BE980(fd, &recs_114c[k][i].b_6, 1);
                    sub_4BE980(fd, &recs_114c[k][i].f8, 4);
                    sub_4BE980(fd, &recs_114c[k][i].b_c, 1);
                    sub_4BE980(fd, &recs_114c[k][i].b_d, 1);
                    sub_4BE980(fd, &recs_114c[k][i].f_e, 1);
                    sub_4BE980(fd, &recs_114c[k][i].kind_f, 1);
                    sub_4BE980(fd, &recs_114c[k][i].id_10, 4);
                    sub_4BE980(fd, &recs_114c[k][i].f14, 4);
                } else {
                    recs_114c[k][i].f14 = -1;
                }
            }
        } else {
            recs_114c[k] = 0;
        }
    }
    sub_4BE980(fd, a117c, 0x40);
    sub_4BE980(fd, best_11bc, 0x10);
    sub_4BE980(fd, ids_11cc, 0x10);
    sub_4BE980(fd, &f11dc, 4);
    if (g_6611fc < 10.85f)
        sub_4BE980(fd, g_741fa0, 0xfa00);
    if (g_6611fc >= 10.9f) {
        sub_4BE980(fd, a130c, 9);
        sub_4BE980(fd, a1315, 9);
    } else {
        memset(a130c, 0, 9);
        memset(a1315, 0, 9);
    }
    if (g_6611fc >= 10.94f) {
        sub_4BE980(fd, &f1320, 4);
        sub_4BE980(fd, &f1324, 4);
        sub_4BE980(fd, &f1328, 4);
        sub_4BE980(fd, &f132c, 4);
    } else {
        f1320 = 0;
        f1324 = 0;
        f1328 = 0;
        f132c = 0;
    }
    if (g_6611fc >= 10.95f)
        sub_4BE980(fd, &f1330, 4);
    else
        f1330 = 0;
    unsigned int t = g_game_6645c4->world_41C->world_time_10;
    if (g_6611fc > 10.99f) {
        sub_4BE980(fd, &f1334, 4);
        sub_4BE980(fd, table_1338, 0xcc0);
        if (g_6611fc >= 11.09f) {
            sub_4BE980(fd, arr_1ff8, 0x20);
            if (g_6611fc >= 11.21f)
                sub_4BE980(fd, arr_2018, 0x20);
            sub_4BE980(fd, arr_2038, 0x20);
        }
    } else {
        f1334 = t - (t < (unsigned)(sub_5FCA45() * 150000) / 0x7fff
                        ? t : (unsigned)(sub_5FCA45() * 150000) / 0x7fff);
        Rebuild_567A50(player, -1);
    }
    if (g_6611fc > 11.07f)
        sub_4BE980(fd, &f2058, 4);
    else
        f2058 = t - (t < (unsigned)(sub_5FCA45() * 60000) / 0x7fff
                        ? t : (unsigned)(sub_5FCA45() * 60000) / 0x7fff);
    if (g_6611fc > 11.09f)
        sub_4BE980(fd, &f205c, 4);
    else
        f2058 = t - (t < (unsigned)(sub_5FCA45() * 7500) / 0x7fff
                        ? t : (unsigned)(sub_5FCA45() * 7500) / 0x7fff);
    next_2090 = t - (t < (unsigned)(sub_5FCA45() * 7500) / 0x7fff
                        ? t : (unsigned)(sub_5FCA45() * 7500) / 0x7fff);
    tracks_2094.next_2c = &tracks_2094;
    tracks_2094.prev_30 = &tracks_2094;
    if (g_6611fc >= 11.16f) {
        n = 0;
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++) {
            Trk_55B520* p = new Trk_55B520;
            if (p) {
                sub_4BE980(fd, &p->id_0, 4);
                sub_4BE980(fd, &p->pos_4, 0xc);
                sub_4BE980(fd, &p->f10, 4);
                sub_4BE980(fd, &p->f14, 4);
                sub_4BE980(fd, &p->time_28, 4);
                if (g_6611fc >= 11.17f) {
                    sub_4BE980(fd, &p->f18, 4);
                    sub_4BE980(fd, &p->pos_1c, 0xc);
                } else {
                    p->f18 = 10;
                    p->pos_1c = p->pos_4;
                }
                p->next_2c = &tracks_2094;
                p->prev_30 = tracks_2094.prev_30;
                tracks_2094.prev_30->next_2c = p;
                tracks_2094.prev_30 = p;
            }
        }
    }
}
#pragma function(memset)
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
// W8: first divergence +0x2FA: the `v = list_2e0.count` store is scheduled after the pushes
// (orig before the lea, which then reuses eax); the extra pick rotates eax/ecx/edx for the rest.
// Tried an int* store, `&(v = ...)`, n for the counts: no change.
// W9: a block-scoped `int c` for the count: 65 (frame +4); pad scan: flat.
// WIP: 16 instructions differ (was 39; permute: split list count/Ref stores through named temps cnt2e0/ref2e0/cnt2f0/ref2f0). Left: first divergence +0x2FA scheduling of the v = list_2e0.count store and extra pick.
WIP_FUNC(0x55CD10)
T_55CD10::~T_55CD10()
{
    for (int i1 = 0; i1 < 4; i1++) {
        int* l = lists_1144[i1];
        sub_5F90B0(l);
    }
    {
        void* p = lists_1144;
        sub_5F90B0(p);
    }
    {
        void* p = counts_1148;
        sub_5F90B0(p);
    }
    if (f80 == 1) {
        int fd = sub_4BE7E0((int)name_f84, 0x8301, 0x180);
        if (fd != -1) {
            int n;
            int v;
            sub_4BEBD0(fd, &f2ac, 4);
            sub_4BEBD0(fd, &f2b0, 4);
            n = 0;
            for (int i2 = 0; i2 < count_f78; i2++)
                if (recs_f7c[i2].id_0 != -1)
                    n++;
            sub_4BEBD0(fd, &n, 4);
            for (int i3 = 0; i3 < count_f78; i3++)
                if (recs_f7c[i3].id_0 != -1)
                    sub_4BEBD0(fd, &recs_f7c[i3], 0x18);
            n = 0;
            for (int i4 = 0; i4 < count_2b8; i4++)
                if (recs_2bc[i4].id_0 != -1)
                    n++;
            sub_4BEBD0(fd, &n, 4);
            for (int i5 = 0; i5 < count_2b8; i5++) {
                if (recs_2bc[i5].id_0 != -1) {
                    sub_4BEBD0(fd, &recs_2bc[i5].id_0, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].cls_4, 2);
                    sub_4BEBD0(fd, &recs_2bc[i5].f6, 2);
                    sub_4BEBD0(fd, &recs_2bc[i5].x_8, 1);
                    sub_4BEBD0(fd, &recs_2bc[i5].y_9, 1);
                    sub_4BEBD0(fd, &recs_2bc[i5].z_a, 1);
                    sub_4BEBD0(fd, &recs_2bc[i5].b_b, 1);
                    sub_4BEBD0(fd, &recs_2bc[i5].f_c, 2);
                    sub_4BEBD0(fd, &recs_2bc[i5].f10, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].f14, 1);
                    sub_4BEBD0(fd, &recs_2bc[i5].f18, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].f1c, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].f20, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].time_24, 4);
                    sub_4BEBD0(fd, &recs_2bc[i5].f28, 4);
                }
            }
            for (int i6 = 0; i6 < 4; i6++) {
                sub_4BEBD0(fd, &caps_116c[i6], 4);
                sub_4BEBD0(fd, &counts_115c[i6], 4);
                if (caps_116c[i6])
                    sub_4BEBD0(fd, recs_114c[i6], caps_116c[i6] * 0x18);
            }
            int cnt2e0 = list_2e0.count;
            v = cnt2e0;
            sub_4BEBD0(fd, &v, 4);
            for (int i7 = 0; i7 < list_2e0.count; i7++) {
                int ref2e0 = list_2e0.Ref(i7);
                v = ref2e0;
                sub_4BEBD0(fd, &v, 4);
            }
            int cnt2f0 = list_2f0.count;
            v = cnt2f0;
            sub_4BEBD0(fd, &v, 4);
            for (int i8 = 0; i8 < list_2f0.count; i8++) {
                int ref2f0 = list_2f0.Ref(i8);
                v = ref2f0;
                sub_4BEBD0(fd, &v, 4);
            }
            sub_4BE860(fd);
        }
    }
    Res_55CD10* r = player_100->res_f0;
    if (((TRIBE_World*)r->world_8c)->field_216 == r->id_9c || ((TRIBE_World*)r->world_8c)->field_216 == 0xff) {
        int fd2 = sub_4BE7E0((int)name_120c, 0x8301, 0x180);
        if (fd2 != -1) {
            sub_4BEBD0(fd2, a11e0, 0x2c);
            sub_4BE860(fd2);
        }
    }
    if (recs_2bc)
        sub_5F90B0(recs_2bc);
    if (recs_f18)
        sub_5F90B0(recs_f18);
    if (recs_f7c)
        sub_5F90B0(recs_f7c);
    for (int i9 = 0; i9 < 4; i9++) {
        if (recs_114c[i9]) {
            sub_5F90B0(recs_114c[i9]);
            recs_114c[i9] = 0;
        }
    }
}
#endif

// 0x55D4E0 — cache the map size (+0x2AC/+0x2B0) and build the AI file
// name at +0x120C from the current player profile (or the default name).
#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "gfx/T464FD0.hpp"
#include <string.h>
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern char g_659370[];
extern char g_659384[];
#include "ui/C_vt6213C0.hpp"   // folded: Map55D4E0
#include "engine-late/C_vt62D238.hpp"   // folded: GWorld55D580, World2_55F200, World55D4E0, World55D580, World55F200, World55F850, World5671F0
struct Res55D4E0 { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct Player55D4E0 { char pad_00[0xf0]; Res55D4E0* res_f0; };
#pragma intrinsic(strcpy)
#endif
MATCH_FUNC(0x55D4E0)
int C_cluster_55FA40::Init_55D4E0()
{
#ifndef MATCHED_NATIVE
    RGE_Map* m = ((Player55D4E0*)player_100)->res_f0->world_8c->map_34;
    width_2ac = m->width;
    height_2b0 = m->height;
    RGE_Game_Info* prof = g_game_6645c4->playerProfile_1C;
    if (prof->Other_464FD0()) {
        sub_5FCE14(name_120c, g_659384, prof->Other_464FD0());
        return 1;
    }
    strcpy(name_120c, g_659370);
#endif
    return 1;
}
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
// WIP: 22 instructions differ (was 45; manual: made 0x567C80 a C_cluster_55FA40
// method so the call passes this in ecx (was missing mov ecx,ebp), and wrote
// the j-loop condition through recs_114c[0][j] directly so b_d loads before
// the row address lea). Left: x and the x*0x1C row temp swap esi/edi (ralog:
// temp prio 266 beats x 260 in the loop-head block, one more x use there would
// flip it), and the loop-end tiles/i load order.
// Earlier: W9 `int cx = x*4/width` local made the cell index evaluate x-first
// (fixed y/y*4 roles and the idiv order), y-first reads, unsigned char terrain,
// tiles->x args.
// blk-near 2026-12-18: 1 try + guided_search (no improvement), best blk 22 (baseline), no drop.
// Tried moving Tile55D580* t = &map->rows_8e8c[y][x] before terrain and reading t->terrain_5 -> 124; guided_search 22 -> 22.
// 2026-12-21 MATCH: `i++, tiles++` in the for increment (i loads before tiles at the loop end) and an
// `int cy` local for the cell row: one more range in the cells block (prio.sh N 7 -> 8) moves the x*0x1C
// temp's live-through term -14 -> -16 and x's use +28 -> +32; both 264, x wins the tie and takes esi.
MATCH_FUNC(0x55D580)
int V55D580::Update_55D580(int a1)
{
#ifndef MATCHED_NATIVE
    Pt55D580* tiles;
    int n;
    Player55D580* pl = (Player55D580*)player_100;
    pl->own_f0->seen_ac.Get_4AF0B0(&tiles, &n);
    int k = ((Player55D580*)player_100)->own_f0->seen_ac.Count_4AF0D0();
    VisGrid* zones = ((Player55D580*)player_100)->own_f0->zones_88;
    Map55D580* map = ((Map55D580*)((Player55D580*)player_100)->own_f0->world_8c->map_34);
    if (k > 0) {
        for (int i = n - k; i < n; i++, tiles++) {
            int x = tiles->x;
            int y = tiles->y;
            char zone = zones->Get_5DDB50(x, y);
            int terrain = map->rows_8e8c[y][x].terrain_5;
            if (width_2ac != -1) {
                int cx = x * 4 / width_2ac;
                int cy = y * 4 / height_2b0;
                cells_1084[cx][cy].f0++;
            }
            grid_300.Set_4736C0(x, y, 0);
            Tile55D580* t = &map->rows_8e8c[y][x];
            int c = 0;
            for (int j = 0; j < t->count_d; j++) {
                RGE_Static_Object* o = t->objs_14[j];
                if (zone == (char)0x80 && !o->master_08->fog_visibility_6d)
                    continue;
                int type = o->master_08->cls_16;
                if (IsType_5603F0(type) == 1)
                    NoteObject_55FF90((Obj55FA40*)o, 0);
                if (type == 0xf)
                    c++;
            }
            if (c > 0 && (terrain == 10 || terrain == 0x13 || terrain == 0xd || terrain == 0x14)) {
                f1330 = 1;
                f11dc++;
            }
        }
    }
    f1320 = 1;
    for (int j = 0; j < counts_115c[0]; j++) {
        Rec18_55FA40* r = &recs_114c[0][j];
        if (recs_114c[0][j].b_d == 1 || recs_114c[0][j].b_c)
            continue;
        if (r->f14 != -1 && W55D580()->world_time_10 - r->f14 < 60000)
            continue;
        RGE_Static_Object* o = W55D580()->GetObject_5EA420(r->id_0);
        if (!o)
            continue;
        short cls = o->master_08->cls_16;
        if ((cls == 0x3a || cls == 7) && recs_114c[0][j].f_e <= 8)
            f1320 = 0;
    }
    unsigned int t = W55D580()->world_time_10;
    if (t - f1334 > 300000) {
        if (t < 1200000)
            Rebuild_567A50(player_100->f0f0->id_9c, 0);
        else
            Rebuild_567A50(player_100->f0f0->id_9c, t - 1200000);
        f1334 = t;
    }
    if (t - f205c > 15000) {
        sub_567C80();
        f205c = t;
    }
    if (t - f2058 > 120000) {
        if (Explored_567BF0() < 0.05f) {
            RGE_Game_World* w = W55D580();
            Mark_55E640(0, 0, ((MapSize55D580*)w->map_34)->Get_47D9F0(), ((MapSize55D580*)w->map_34)->GetX_47DA00());
        }
        f2058 = t;
    }
    if (t - next_2090 > 15000)
        Refresh_56A3B0();
#endif
    return 1;
}

#include "sim/S55SetBulk.hpp"

MATCH_FUNC(0x55D910)
void S55SetBulk::SetInt_55D910(int v)
{
    *(int*)((char*)this + 0x100) = v;
}

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n); // write (also declared above, inside #ifndef MATCHED_NATIVE)

// 0x55D920 — save: the counterpart of the 0x55B520 load ctor (same field
// order, the newest-version branch of every field), written with 0x4BEBD0.
// Matched with Scripts/permute (Rule 2: split the first list_2c0 loop
// counter into i2, then i = i2 after the loop).
MATCH_FUNC(0x55D920)
int C_cluster_55FA40::Save_55D920(int fd)
{
    int i;
    int j;
    int k;
    int v;
    sub_4BEBD0(fd, &f104, 4);
    sub_4BEBD0(fd, &f1a8, 4);
    for (i = 0; i < 40; i++)
        sub_4BEBD0(fd, &a108[i], 4);
    for (i = 0; i < 8; i++)
        for (j = 0; j < 4; j++) {
            sub_4BEBD0(fd, &a1ac[i][j], 4);
            sub_4BEBD0(fd, &a22c[i][j], 4);
        }
    for (k = 0; k < 4; k++) {
        int w = counts_1148[k];
        sub_4BEBD0(fd, &w, 4);
        for (i = 0; i < counts_1148[k]; i++) {
            w = lists_1144[k][i];
            sub_4BEBD0(fd, &w, 4);
        }
    }
    sub_4BEBD0(fd, &width_2ac, 4);
    sub_4BEBD0(fd, &height_2b0, 4);
    sub_4BEBD0(fd, &f2b4, 4);
    sub_4BEBD0(fd, &count_2b8, 4);
    for (i = 0; i < count_2b8; i++) {
        sub_4BEBD0(fd, &recs_2bc[i].id_0, 4);
        sub_4BEBD0(fd, &recs_2bc[i].cls_4, 2);
        sub_4BEBD0(fd, &recs_2bc[i].f6, 2);
        sub_4BEBD0(fd, &recs_2bc[i].x_8, 1);
        sub_4BEBD0(fd, &recs_2bc[i].y_9, 1);
        sub_4BEBD0(fd, &recs_2bc[i].z_a, 1);
        sub_4BEBD0(fd, &recs_2bc[i].b_b, 1);
        sub_4BEBD0(fd, &recs_2bc[i].f_c, 2);
        sub_4BEBD0(fd, &recs_2bc[i].f10, 4);
        sub_4BEBD0(fd, &recs_2bc[i].f14, 1);
        sub_4BEBD0(fd, &recs_2bc[i].f18, 4);
        sub_4BEBD0(fd, &recs_2bc[i].f1c, 4);
        sub_4BEBD0(fd, &recs_2bc[i].f20, 4);
        sub_4BEBD0(fd, &recs_2bc[i].time_24, 4);
        sub_4BEBD0(fd, &recs_2bc[i].f28, 4);
    }
    sub_4BEBD0(fd, &count_f14, 4);
    for (i = 0; i < count_f14; i++)
        sub_4BEBD0(fd, &recs_f18[i], 8);
    for (k = 0; k < 2; k++) {
        sub_4BEBD0(fd, &slots_f20[k].flag_0, 4);
        sub_4BEBD0(fd, &slots_f20[k].count_4, 4);
        sub_4BEBD0(fd, &slots_f20[k].value_8, 4);
        sub_4BEBD0(fd, &slots_f20[k].pct_10, 4);
        sub_4BEBD0(fd, &slots_f20[k].total_14, 4);
        sub_4BEBD0(fd, &slots_f20[k].sum_18, 4);
        sub_4BEBD0(fd, &slots_f20[k].sum_1c, 4);
        sub_4BEBD0(fd, &slots_f20[k].cur_20, 4);
        sub_4BEBD0(fd, &slots_f20[k].f24, 4);
        if (slots_f20[k].count_4)
            sub_4BEBD0(fd, slots_f20[k].entries_28, slots_f20[k].count_4 * 0x28);
    }
    sub_4BEBD0(fd, &count_f78, 4);
    for (i = 0; i < count_f78; i++)
        sub_4BEBD0(fd, &recs_f7c[i], 0x18);
    v = list_2c0.count;
    sub_4BEBD0(fd, &v, 4);
    int i2 = i;
    for (i2 = 0; i2 < list_2c0.count; i2++) {
        v = list_2c0.Ref(i2);
        sub_4BEBD0(fd, &v, 4);
    }
    i = i2;
    v = list_2d0.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_2d0.count; i++) {
        v = list_2d0.Ref(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_2e0.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_2e0.count; i++) {
        v = list_2e0.Ref(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_2f0.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_2f0.count; i++) {
        v = list_2f0.Ref(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_338.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_338.count; i++) {
        v = list_338.Ref(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_328.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_328.count; i++) {
        v = list_328.Ref(i);
        sub_4BEBD0(fd, &v, 4);
    }
    for (i = 0; i < 750; i++)
        sub_4BEBD0(fd, &counts_348[i], 4);
    sub_4BEBD0(fd, &count_f00, 4);
    grid_300.Save_473540(fd);
    sub_4BEBD0(fd, last_f04, 8);
    sub_4BEBD0(fd, prev_f0c, 8);
    sub_4BEBD0(fd, &f80, 4);
    v = strlen(name_f84);
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, name_f84, strlen(name_f84));
    sub_4BEBD0(fd, cells_1084, 0xc0);
    for (k = 0; k < 4; k++)
        if (caps_116c[k] && !recs_114c[k])
            caps_116c[k] = 0;
    sub_4BEBD0(fd, caps_116c, 0x10);
    sub_4BEBD0(fd, counts_115c, 0x10);
    for (k = 0; k < 4; k++) {
        for (i = 0; i < caps_116c[k]; i++) {
            sub_4BEBD0(fd, &recs_114c[k][i].id_0, 4);
            sub_4BEBD0(fd, &recs_114c[k][i].x_4, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].y_5, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].b_6, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].f8, 4);
            sub_4BEBD0(fd, &recs_114c[k][i].b_c, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].b_d, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].f_e, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].kind_f, 1);
            sub_4BEBD0(fd, &recs_114c[k][i].id_10, 4);
            sub_4BEBD0(fd, &recs_114c[k][i].f14, 4);
        }
    }
    sub_4BEBD0(fd, a117c, 0x40);
    sub_4BEBD0(fd, best_11bc, 0x10);
    sub_4BEBD0(fd, ids_11cc, 0x10);
    sub_4BEBD0(fd, &f11dc, 4);
    sub_4BEBD0(fd, a130c, 9);
    sub_4BEBD0(fd, a1315, 9);
    sub_4BEBD0(fd, &f1320, 4);
    sub_4BEBD0(fd, &flag_1324, 4);
    sub_4BEBD0(fd, &flag_1328, 4);
    sub_4BEBD0(fd, &flag_132c, 4);
    sub_4BEBD0(fd, &f1330, 4);
    sub_4BEBD0(fd, &f1334, 4);
    sub_4BEBD0(fd, table_1338, 0xcc0);
    sub_4BEBD0(fd, arr_1ff8, 0x20);
    sub_4BEBD0(fd, arr_2018, 0x20);
    sub_4BEBD0(fd, arr_2038, 0x20);
    sub_4BEBD0(fd, &f2058, 4);
    sub_4BEBD0(fd, &f205c, 4);
    int n = 0;
    Track55FA40* p;
    for (p = tracks_2094.next_2c; p != &tracks_2094; p = p->next_2c)
        n++;
    sub_4BEBD0(fd, &n, 4);
    for (p = tracks_2094.next_2c; p != &tracks_2094; p = p->next_2c) {
        sub_4BEBD0(fd, &p->id_0, 4);
        sub_4BEBD0(fd, p->pos_4, 0xc);
        sub_4BEBD0(fd, &p->f10, 4);
        sub_4BEBD0(fd, &p->f14, 4);
        sub_4BEBD0(fd, &p->time_28, 4);
        sub_4BEBD0(fd, &p->f18, 4);
        sub_4BEBD0(fd, p->pos_1c, 0xc);
    }
    return 1;
}

// 0x55E640 — mark the clamped tile rectangle (x0,y0)-(x1,y1) as 2 in the
// +0x300 grid, skipping 0xFF cells and terrain 0xF (0x5DDB50).
MATCH_FUNC(0x55E640)
void C_cluster_55FA40::Mark_55E640(int x0, int y0, int x1, int y1)
{
    int lo[2];
    int hi[2];
    lo[0] = x0;
    lo[1] = y0;
    Clamp_564E20(lo);
    hi[0] = x1;
    hi[1] = y1;
    Clamp_564E20(hi);
    VisGrid* map = player_100->f0f0->map_88;
    for (int x = lo[0]; x <= hi[0]; x++) {
        for (int y = lo[1]; y <= hi[1]; y++) {
            if (grid_300.Get_473690(x, y) != 0xff && map->Get_5DDB50(x, y) != 0xf)
                grid_300.Set_4736C0(x, y, 2);
        }
    }
}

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
// WIP: logic complete (jump table decoded: 0 y+1, 1 x+1, 2 y-1, 3 x-1);
// frame layout differs: the original's frame is 4 bytes larger and reuses
// dead param homes (left flag / best in y's, dir%4 / i in x's, j in id's);
// the sector search keeps best in memory with ebp walking +0x1088 (ours: best
// in ebp, a cell pointer in ebx). W9 listing: ours puts cx/cy in the x/y
// homes (orig: own slots at entry-8/-4, left in y's, dir%4 in x's); cx/cy or
// flags declared first, block-scoped flags, pad scan: no change.
// WIP: 117 instructions differ (was 125; permute: reordered best/bx/by declarations, swapped bx/by computations in best arm). Left: frame layout/register differences.
// WIP: 115 instructions differ (was 117; permute: pre/post -- on cx, parens around o->type_8->f2c, comm swap bx multiplication, swapped best=v and by computation; cleaned pads; kept f2c parens because removing loses gain). Left: register/scheduling differences.
// logic-check 2026-12-16: fields 0/1, imms 2/1 = codegen: the 4x4 rec walk uses ebp = base+0x1088 ([ebp-4]/[ebp]) in the original, ebx = base+0x1084 ([ebx]/[ebx+4]) in ours; 0x38/0x34 is frame size; the 6/7-push call is the same ftol with a store scheduled before it
// 2026-12-18 slot wave: frame fixed (0x38): cx/cy are one {x,y} struct (an aggregate gets its own slot
// pair at the top, not a dead param home), Place_1c0 writes a separate `res` (the 0x3c slot), bx/by start
// at 0, v built in three statements (f0 loaded before the rand call). blk 109 -> 21. MATCH: Place_1c0
// (slot +0x1C0) takes 7 arguments, not 8 (same as Test_1C0 at 0x565B80): the `push ecx` after `push -1`
// is the float slot (fstp [esp+0xc]), not a type_8 argument.
MATCH_FUNC(0x55E710)
int V55E710::Spot_55E710(int id, float x, float y, float* outX, float* outY)
{
#ifndef MATCHED_NATIVE
    Own55E710* own = ((Player55E710*)player_100)->own_f0;
    VisGrid* zones = own->zones_88;
    Obj55E710* o = (Obj55E710*)own->world_8c->Find_5EA420(id);
    if (!o)
        return 0;
    int kind = M_5606A0((Obj55FA40*)o);
    char zone = ((Obj55FA40*)o)->Zone_52BEA0();
    int dir = sub_5FCA45() % 4;
    int len = 0;
    struct { int x, y; } c;
    c.x = (int)x;
    c.y = (int)y;
    int left = 0, right = 0, top = 0, bottom = 0;
    while (!left || !right || !top || !bottom) {
        len++;
        for (int k = 0; k < 2; k++) {
            dir = (dir + 1) % 4;
            for (int s = 0; s < len; s++) {
                switch (dir) {
                case 0:
                    c.y++;
                    break;
                case 1:
                    c.x++;
                    break;
                case 2:
                    c.y--;
                    break;
                case 3:
                    --c.x;
                    break;
                }
                if (c.x < 0) {
                    left = 1;
                    continue;
                }
                if (c.x >= width_2ac) {
                    right = 1;
                    continue;
                }
                if (c.y < 0) {
                    top = 1;
                    continue;
                }
                if (c.y >= height_2b0) {
                    bottom = 1;
                    continue;
                }
                char g = (char)grid_300.Get_473690(c.x, c.y);
                if (zones->Get_5DDB50(c.x, c.y) == 0xf)
                    continue;
                if (kind == 1) {
                    if (g != (char)0xff)
                        continue;
                } else if (kind == 0) {
                    if (g != (char)0xff && g != 2)
                        continue;
                }
                if (!o->Ok_134((float)c.x, (float)c.y))
                    continue;
                if (((Obj55FA40*)o)->ZoneAt_52BDB0(c.x, c.y) != zone)
                    continue;
                int res;
                Point3i p;
                p.x = c.x;
                p.y = c.y;
                p.z = (int)o->z_40;
                if (!o->Place_1c0(p, o->type_8->line_of_sight_2c - 1.0f, -1, &res, -1, -1, 0)) {
                    grid_300.Set_4736C0(c.x, c.y, 1);
                    int bx = 0, by = 0;
                    int best = -1;
                    for (int i = 0; i < 4; i++) {
                        for (int j = 0; j < 4; j++) {
                            int v = cells_1084[i][j].f0;
                            v += sub_5FCA45() % 100;
                            v += cells_1084[i][j].own_4 * 25;
                            if (best == -1 || best > v) {
                                best = v;
                                bx = i * width_2ac / 4;
                                by = height_2b0 * j / 4;
                            }
                        }
                    }
                    int ex = width_2ac / 4 + bx - 1;
                    int ey = height_2b0 / 4 + by - 1;
                    int r = sub_5FCA45() % 4;
                    if (r == 0) {
                        c.x = bx;
                        c.y = by;
                    } else if (r == 1) {
                        c.x = bx;
                        c.y = ey;
                    } else if (r == 2) {
                        c.x = ex;
                        c.y = ey;
                    } else {
                        c.x = ex;
                        c.y = by;
                    }
                } else
                    grid_300.Set_4736C0(c.x, c.y, 0);
                *outX = (float)c.x;
                *outY = (float)c.y;
                return 1;
            }
        }
    }
    MarkZone_567EB0(id);
#endif
    return 0;
}

MATCH_FUNC(0x55EAD0)
int C_cluster_55FA40::IsSet_55EAD0(int x, int y)
{
    if (x >= 0 && y >= 0 && x < width_2ac && y < height_2b0
        && grid_300.Get_473690(x, y) != 0xff)
        return 1;
    return 0;
}

MATCH_FUNC(0x55EB20)
void C_cluster_55FA40::Clear_55EB20(int x, int y)
{
    if (x < 0 || y < 0 || x >= width_2ac || y >= height_2b0)
        return;
    grid_300.Set_4736C0(x, y, 0);
}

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
WIP_FUNC(0x55EB60)
int C_cluster_55FA40::Pick_55EB60(int k, Obj55FA40* o, float* x, float* y, int* p3, int* skip,
                                  int nskip)
{
#ifndef MATCHED_NATIVE
    char zone;
    int ty;
    Rec18_55FA40* best;
    int bestScore;
    int flag;
    int i;
    *p3 = -1;
    if (!o)
        return -1;
    zone = o->Zone_52BEA0();
    ty = IsType_560620(o);
    best = 0;
    bestScore = -1;
    flag = 0;
    for (i = 0; i < counts_115c[k]; i++) {
        if (recs_114c[k][i].b_d == 1)
            continue;
        if (recs_114c[k][i].b_c) {
            if (!recs_114c[k][i].b_d)
                recs_114c[k][i].b_c--;
            continue;
        }
        if (recs_114c[k][i].f14 != -1 && g_game_6645c4->world_41C->world_time_10 - recs_114c[k][i].f14 < 60000)
            continue;
        {
        for (int j = 0; j < nskip; j++)
            if (skip[j] == recs_114c[k][i].id_0)
                goto next;
        Obj55EB60* t = (Obj55EB60*)g_game_6645c4->world_41C->GetObject_5EA420(recs_114c[k][i].id_0);
        if (!t) {
            recs_114c[k][i].b_d = 1;
            if (ids_11cc[k] == recs_114c[k][i].id_0)
                flag = 1;
            continue;
        }
        int lim = -1;
        if (ty)
            lim = AcG55EB60_29(this)->attrs.Get_579640(0xec);
        else {
            switch (k) {
            case 0:
                if (t->type_8->cls_16 == 9 || t->type_8->cls_16 == 0xa)
                    lim = player_100->attrs.Get_579640(0xeb);
                else
                    lim = player_100->attrs.Get_579640(0xea);
                break;
            case 1:
                lim = player_100->attrs.Get_579640(0xe9);
                break;
            case 3:
                lim = player_100->attrs.Get_579640(0xed);
                break;
            case 2:
                lim = player_100->attrs.Get_579640(0xee);
                break;
            }
        }
        if (lim != -1 && recs_114c[k][i].f_e > lim)
            continue;
        if (ty == 1) {
            if (t->type_8->cls_16 != 5 && t->type_8->cls_16 != 0x1f && t->type_8->cls_16 != 0x21)
                continue;
        } else if (ty == 0) {
            if (t->type_8->cls_16 == 5 || t->type_8->cls_16 == 0x1f)
                continue;
        }
        short tid = t->type_8->id_10;
        if (tid == 0x32) {
            if (t->owner_c->id_9c != player_100->f0f0->id_9c)
                continue;
            if (t->f48 != 2)
                continue;
            if (t->b4f > 0)
                continue;
            int tmp1 = t->id_4;
            if (((List55FA40*)((char*)this + 0xf0))->Contains(tmp1))
                continue;
        }
        if (k == 1) {
            if (t->b4f > 1)
                continue;
        } else if (k == 3 || k == 2) {
            if (t->b4f > 4)
                continue;
        }
        if (t->type_8->cls_16 == 7 && t->b4f > 3)
            continue;
        if (tid == 0x30 && t->f48 == 2
            && player_100->attrs.CountNear_581020(t) < player_100->attrs.Get_579640(0xcc))
            continue;
        if (t->type_8->id_10 == 0x30 && t->f48 > 2 && t->b4f > 7)
            continue;
        if (t->type_8->cls_16 == 0x3a) {
            if (t->b4f > 3)
                continue;
            if (player_100->f0f0->map_88->Get_5DDB50((int)t->x_38, (int)t->y_3c) != 0xf)
                continue;
        }
        short c2 = t->type_8->cls_16;
        if (t->type_8->cls_16 == 9 && t->b4f > 3)
            continue;
        if (c2 == 0x21 && t->b4f > 2)
            continue;
        if ((c2 == 5 || c2 == 0x1f || c2 == 0x21) && t->b4f > 5)
            continue;
        Rec18_55FA40* rr = &recs_114c[k][i];
        int score = rr->f8 * 10;
        float dx = o->x_38 - t->x_38;
        float dy = o->y_3c - t->y_3c;
        float d = (float)sqrt(dy * dy + dx * dx);
        if (d <= 2.0f)
            score -= 40;
        else if (d > 4.0f)
            score += 40;
        if (c2 == 0x3a)
            score -= 100;
        else if (c2 == 7)
            score -= 75;
        else if (c2 == 0x21) {
            if (ty)
                score += 50;
            else
                score -= 50;
        } else if (t->type_8->id_10 == 0x32)
            score -= 50;
        if (t->type_8->cls_16 != 7 && c2 != 0x3a)
            score += (unsigned char)rr->b_6 / 50;
        else {
            score += (unsigned char)rr->b_6 / 150;
            if (t->b4f > 2)
                score += 200;
        }
        if ((c2 == 9 || c2 == 0xa) && t->f48 > 2 && t->f44 > 25.0f)
            score -= 25;
        if (best && score >= bestScore)
            continue;
        if (c2 != 0x21 || ty == 1) {
            unsigned char ry = rr->y_5;
            if (o->ZoneAt_52BDB0(rr->x_4, ry) != zone)
                continue;
        }
        bestScore = score;
        *x = t->x_38;
        *y = t->y_3c;
        best = &recs_114c[k][i];
        }
next:;
    }
    if (flag == 1)
        Best_566F80(k);
    if (best) {
        best->b_6++;
        *p3 = best->id_10;
        return best->id_0;
    }
fail:
    return -1;
#else
    return -1;
#endif
}

MATCH_FUNC(0x55F0E0)
int C_cluster_55FA40::Count_55F0E0(int b, int type)
{
    int n = 0;
    for (int i = 0; i < count_2b8; i++) {
        int id = recs_2bc[i].id_0;
        if (id != -1) {
            Obj55FA40* o = player_100->ctx_5278->world_8c->Find_5EA420(id);
            if (o && o->info_c->player_id == type && (b == -1 || b == recs_2bc[i].b_b))
                n++;
        }
    }
    return n;
}

// 0x55F170 — the build record (0x56C0A0) for the type id's +0x180 key; its
// +4 value or -1.
struct Rec56C0A0 { int f0; int value_4; };
class Types55F170 { public: char pad_00[0x74]; TRIBE_Master_Combat_Object** types_74; };
class Player55F170 { public: char pad_00[0xf0]; Types55F170* f0f0; Rec56C0A0* Find_56C0A0(int key); };
MATCH_FUNC(0x55F170)
int C_cluster_55FA40::Find_55F170(int id)
{
#ifndef MATCHED_NATIVE
    Player55F170* p = (Player55F170*)player_100;
    Rec56C0A0* r = p->Find_56C0A0(p->f0f0->types_74[id]->f180);
    if (!r)
        return -1;
    return r->value_4;
#else
    return -1;
#endif
}

// 0x55F1B0 — the build record (0x56C0A0) for entry id's +0x30 key of the
// civ table (+0xF0 -> +0x8C -> +0x1F4); its +4 value or -1.
struct Item55F1B0 { char pad_00[0x30]; short f30; char pad_32[0x44 - 0x32]; };
struct Tab55F1B0 { Item55F1B0* items; };
struct Civ55F1B0 { char pad_00[0x1f4]; Tab55F1B0* f1f4; };
class Types55F1B0 { public: char pad_00[0x8c]; Civ55F1B0* f8c; };
class Player55F1B0 { public: char pad_00[0xf0]; Types55F1B0* f0f0; Rec56C0A0* Find_56C0A0(int key); };
MATCH_FUNC(0x55F1B0)
int C_cluster_55FA40::Find_55F1B0(int id)
{
#ifndef MATCHED_NATIVE
    Player55F1B0* p = (Player55F1B0*)player_100;
    int key = p->f0f0->f8c->f1f4->items[id].f30;
    Rec56C0A0* r = p->Find_56C0A0(key);
    if (!r)
        return -1;
    return r->value_4;
#else
    return -1;
#endif
}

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
extern int __cdecl sub_5FCA45();                                       // rand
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
MATCH_FUNC(0x55F200)
Node55F200* V55F200::Dock_55F200(Unit55F200* u, float x, float y, int a4, int a5)
{
    VisGrid* zmap = ((Player55F200*)player_100)->ctx_5278->zmap_88;
    Map55F200* map = ((Map55F200*)((Player55F200*)player_100)->ctx_5278->world_8c->map_34);
    unsigned char seen[256];
    memset(seen, 0xff, sizeof(seen));
    int bestX = -1;
    int bestY = -1;
    int maxN = -1;
    int fbX = -1;
    int fbY = -1;
    float bestD = -1.0f;
    float fbD = 3.402823466e+38f;
    int tmp;
    int ft = ((Player55F200*)player_100)->own_f0->types_74[0x13]->terrain_table_6E;
    int tv = ((int*)((Player55F200*)player_100)->own_f0->world_8c->tbl_60)[ft];
    int cols = ((Player55F200*)player_100)->own_f0->world_8c->tbl_cols_5e;
    TZoneMapData* water = map->bodies_8eec->Build_5EC5D0(tv, cols, &tmp);
    int r = sub_5FCA45() % 50;
    for (int i = 1; i < W_55F200(zmap) - 2; i++) {
        for (int j = 1; j < H_55F200(zmap) - 2; j++) {
            if (!zmap->Get_5DDB50(i, j))
                continue;
            if (i - 1 < 0 || j + 1 - 2 < 0 || i + 1 > W_55F200(zmap) - 1 || j + 1 > H_55F200(zmap) - 1)
                continue;
            unsigned char t = map->rows_8e8c[j][i].terrain_5;
            if (t != 1 && t != 0x17 && t != 0x16)
                continue;
            unsigned char body = water->Get_5EC090(i, j);
            int n = water->Count_5EC1F0(body);
            if (n < player_100->attrs.Get_579640(0x70))
                continue;
            if (!Near_55F850(i, j, 2))
                continue;
            float fy = (float)j;
            float fx = (float)i;
            if (((Player55F200*)player_100)->block_1030.Blocked_40C980(fx + 0.5f, fy + 0.5f))
                continue;
            float dx = (fx - x);
            float dy = fy - y;
            float d = dy * dy + dx * dx;
            unsigned char* c = &seen[body];
            if (*c == 0xff)
                *c = (unsigned char)Count_55F5E0(body, (TZoneMapData*)water);
            if (*c > 0)
                d += *c * 1000;
            if (n > maxN && !*c)
                maxN = n;
            int nd = Nearest_55F700(i, j);
            float s;
            if (nd != -1)
                s = 100000 / nd + d;
            else
                s = d;
            if (n == maxN && s < fbD) {
                fbD = s;
                fbX = i;
                fbY = j;
            }
            if (bestX == -1 || s < r + bestD) {
                bestD = s;
                bestX = i;
                bestY = j;
            }
        }
    }
    if (fbX != -1) {
        bestX = fbX;
        bestY = fbY;
    }
    if (bestX == -1)
        return 0;
    return new Node55F200((float)bestX + 0.5f, (float)bestY + 0.5f, 0, u->A_40A110(), u->A_40A120(),
                          u->A_40A130(), u->Type_48F970(), u->Name_40A0D0());
}
#pragma function(memset)
#endif

#include "app/C_vt61D5A8.hpp"
// 0x55F5E0 — how many listed (+0x338) class-0x2D objects stand on a grid cell
// whose byte is v.
#include "engine-late/C_zonemap.hpp"   // folded: Grid55F5E0, Water55F200
MATCH_FUNC(0x55F5E0)
int C_cluster_55FA40::Count_55F5E0(int v, TZoneMapData* grid)
{
#ifndef MATCHED_NATIVE
    int n = 0;
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (o && o->type_8->id_10 == 0x2d) {
            unsigned char c = grid->Get_5EC090((int)o->x_38, (int)o->y_3c);
            if (c == v)
                n++;
        }
    }
    return n;
#else
    return 0;
#endif
}

// 0x55F700 — the smallest nonzero tile distance from (x, y) to a listed
// (+0x338) class-0x2D object; -1 if none.
MATCH_FUNC(0x55F700)
int C_cluster_55FA40::Nearest_55F700(int x, int y)
{
#ifndef MATCHED_NATIVE
    int best = -1;
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (o && o->type_8->id_10 == 0x2d) {
            int dx = x - (int)o->x_38;
            int dy = y - (int)o->y_3c;
            int d = (int)sqrt((double)(dx * dx + dy * dy));
            if (d) {
                if (best == -1 || best > d)
                    best = d;
            }
        }
    }
    return best;
#else
    return -1;
#endif
}

// 0x55F850 — whether one of the 8 tiles around (x, y) has terrain byte +5 == v.
struct Tile55F850 { char pad_00[5]; unsigned char b5; char pad_06[0x1c - 6]; };
#include "ui/C_vt6213C0.hpp"   // folded: Map531470, Map531960, Map55F850, T48DA30Map
struct Ctx55F850 { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct Player55F850 { char pad_00[0x5278]; Ctx55F850* ctx_5278; };
MATCH_FUNC(0x55F850)
int C_cluster_55FA40::Near_55F850(int x, int y, int v)
{
#ifndef MATCHED_NATIVE
    RGE_Map* m = ((RGE_Map*)((Player55F850*)player_100)->ctx_5278->world_8c->map_34);
    int cx = x;
    int cy = y;
    for (int i = 0; i < 8; i++) {
        switch (i) {
        case 0: cx = x - 1; cy = y - 1; break;
        case 1: case 2: cx++; break;
        case 3: case 4: cy++; break;
        case 5: case 6: cx--; break;
        case 7: cy--; break;
        }
        if (cx >= 0 && cy >= 0 && cx <= m->width - 1 && cy <= m->height - 1 && ((Tile55F850**)m->rows)[cy][cx].b5 == v)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

// 0x55F910 — lazily cache a value from a global-ish chain, field at 171.

MATCH_FUNC(0x55F910)
int C_cluster_55FA40::Get_55F910()
{
    if (this->width_2ac == -1)
        this->width_2ac = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->player_100 + 21112) + 140) + 52) + 8);
    return this->width_2ac;
}

// 0x55F940 — same lazy cache for the second chain value.

MATCH_FUNC(0x55F940)
int C_cluster_55FA40::Get_55F940()
{
    if (this->height_2b0 == -1)
        this->height_2b0 = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->player_100 + 21112) + 140) + 52) + 12);
    return this->height_2b0;
}

// 0x55F970 — find the +0x2BC record whose id matches; -1 or no rows -> null.
MATCH_FUNC(0x55F970)
Rec55FA40* C_cluster_55FA40::Find_55F970(int id)
{
    if (id == -1)
        return 0;
    int n = count_2b8;
    for (int i = 0; i < n; i++) {
        if (recs_2bc[i].id_0 == id)
            return &recs_2bc[i];
    }
    return 0;
}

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
MATCH_FUNC(0x55F9B0)
int C_cluster_55FA40::Add_55F9B0(void* obj)
{
#ifndef MATCHED_NATIVE
    Unit55F9B0* o = (Unit55F9B0*)obj;
    if (!o)
        return 0;
    TRIBE_Master_Combat_Object* t = o->type_8;
    return Add_55FA40(o->id_4, t->id_10, t->cls_16, (int)o->x_38, (int)o->y_3c, (int)o->z_40,
        (char)o->info_c->player_id, (int)o->hp_30, 0, 0, o->V124(), o->V11C(), o->V128(), o);
#else
    return 0;
#endif
}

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
MATCH_FUNC(0x55FA40)
int C_cluster_55FA40::Add_55FA40(int id, short type, short cls, unsigned char x, unsigned char y,
                                 unsigned char z, char player, short hp, int a9, char a10,
                                 float a11, float a12, float a13, void* obj)
{
#ifndef MATCHED_NATIVE
    Obj55FA40V* o = (Obj55FA40V*)obj;
    FilterCandidate_56A470((Obj55FA40*)obj);
    int i;
    int free = -1;
    for (i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].id_0 == id) {
            int oc = sub_55A680(recs_2bc[i].cls_4, recs_2bc[i].f6);
            int nc = sub_55A680(type, cls);
            if (oc != nc) {
                Bump_567AE0((unsigned char)player, oc, 0);
                Bump_567AE0((unsigned char)player, nc, 1);
            }
            recs_2bc[i].id_0 = id;
            recs_2bc[i].cls_4 = type;
            recs_2bc[i].f6 = cls;
            recs_2bc[i].x_8 = x;
            recs_2bc[i].y_9 = y;
            recs_2bc[i].z_a = z;
            recs_2bc[i].b_b = player;
            recs_2bc[i].f_c = hp;
            recs_2bc[i].f10 = a9;
            recs_2bc[i].f14 = a10;
            recs_2bc[i].f18 = a11;
            recs_2bc[i].f1c = a12;
            recs_2bc[i].f20 = a13;
            recs_2bc[i].time_24 = g_game_6645c4->world_41C->world_time_10;
            if (o->V218() > 0)
                recs_2bc[i].f28 = 1;
            else
                recs_2bc[i].f28 = 0;
            return (int)&recs_2bc[i];
        }
        if (recs_2bc[i].id_0 == -1 && free == -1)
            free = i;
    }
    if (o) {
        int human = ((TRIBE_World*)((Player_55CD10*)player_100)->res_f0->world_8c)->field_216;
        if (player_100->attrs.Get_579640(0xc9) == 1
            && (human == player_100->f0f0->id_9c || human == 0xff)
            && o->owner_c->id_9c > 0 && !o->owner_c->Active_48F970()
            && g_game_6645c4->Get9A9_4217B0() == 1) {
            int g = Group_5675E0((Obj55FA40*)obj);
            if (g != -1)
                a11e0[g]++;
        }
    }
    if (free == -1) {
        Rec55FA40* p = (Rec55FA40*)sub_5F8F60(count_2b8 * 2 * sizeof(Rec55FA40));
        if (!p)
            return 0;
        for (i = 0; i < count_2b8; i++) {
            p[i].id_0 = recs_2bc[i].id_0;
            p[i].cls_4 = recs_2bc[i].cls_4;
            p[i].f6 = recs_2bc[i].f6;
            p[i].x_8 = recs_2bc[i].x_8;
            p[i].y_9 = recs_2bc[i].y_9;
            p[i].z_a = recs_2bc[i].z_a;
            p[i].b_b = recs_2bc[i].b_b;
            p[i].f_c = recs_2bc[i].f_c;
            p[i].f10 = recs_2bc[i].f10;
            p[i].f14 = recs_2bc[i].f14;
            p[i].f18 = recs_2bc[i].f18;
            p[i].f1c = recs_2bc[i].f1c;
            p[i].f20 = recs_2bc[i].f20;
            p[i].time_24 = recs_2bc[i].time_24;
            p[i].f28 = recs_2bc[i].f28;
        }
        for (; i < count_2b8 * 2; i++) {
            p[i].id_0 = -1;
            p[i].cls_4 = -1;
            p[i].f6 = -1;
            p[i].x_8 = 0;
            p[i].y_9 = 0;
            p[i].z_a = 0;
            p[i].b_b = 0;
            p[i].f_c = 0;
            p[i].f10 = 0;
            p[i].f14 = 0;
            p[i].f18 = 0;
            p[i].f1c = 0;
            p[i].f20 = 0;
            p[i].time_24 = -1;
            p[i].f28 = 0;
        }
        sub_5F90B0(recs_2bc);
        recs_2bc = p;
        free = count_2b8;
        count_2b8 *= 2;
    }
    recs_2bc[free].id_0 = id;
    recs_2bc[free].cls_4 = type;
    recs_2bc[free].f6 = cls;
    recs_2bc[free].x_8 = x;
    recs_2bc[free].y_9 = y;
    recs_2bc[free].z_a = z;
    recs_2bc[free].b_b = player;
    recs_2bc[free].f_c = hp;
    recs_2bc[free].f10 = a9;
    recs_2bc[free].f14 = a10;
    recs_2bc[free].f18 = a11;
    recs_2bc[free].f1c = a12;
    recs_2bc[free].f20 = a13;
    recs_2bc[free].time_24 = g_game_6645c4->world_41C->world_time_10;
    if (o->V218() > 0)
        recs_2bc[free].f28 = 1;
    else
        recs_2bc[free].f28 = 0;
    if ((unsigned char)player != player_100->f0f0->id_9c)
        Add_567980(id);
    return (int)&recs_2bc[free];
#else
    return 0;
#endif
}

#include "C_cluster_55FF90.hpp"
// 0x55FF90 — take note of an object: (for a carried unit, its carrier) record
// it in the id lists by type class, optionally forward it to allied AIs, and
// add it to the record table.
MATCH_FUNC(0x55FF90)
int C_cluster_55FA40::NoteObject_55FF90(Obj55FA40* o, int flag)
{
    if (!o || o->id_4 < 0)
        return 0;
    int type = o->type_8->cls_16;
    if (!IsType_5603F0(type))
        return 0;
    Obj55FA40* p = o;
    if (o->kind_4e == 0x50) {
        if (o->f1c4)
            p = o->f1c4;
        if (p->b_21d)
            return 0;
    }
    World55FA40* w = player_100->f0f0->world_8c;
    int owner = p->info_c->player_id;
    if (!flag && owner > 0 && player_100->f0f0->Check_18(owner) && w->count_48 > 3 &&
        player_100->attrs.Get_579640(0xc2) == 1) {
        for (int i = 1; i < w->count_48; i++) {
            if (i == player_100->f0f0->id_9c)
                continue;
            Vt55FA40* pl = w->players_4c[i];
            if (pl->Active_48F970() && player_100->f0f0->Check_1c(i) &&
                pl->Check_1c(player_100->f0f0->id_9c))
                ((C_cluster_55FA40*)(pl->ai_1068 + 0x1658))->NoteObject_55FF90(p, 1);
        }
    }
    int added = Note_562F20(p);
    list_2c0.AddInline(p->id_4);
    if (IsType_560430(type) == 1) {
        list_2d0.AddInline(p->id_4);
    } else if (p->type_8->id_10 != 0x7e && IsType_560520(type) == 1) {
        RecordBuilding_566500(p);
    } else if (((C_cluster_55FF90*)this)->M_560590(type) == 1) {
        list_2e0.AddInline(p->id_4);
    }
    if (IsType_560430(type) == 1 || added == 1)
        Add_55F9B0(p);
    return 1;
}

// 0x5603C0 — resolve an object id through the player and run 0x55FF90 on it.
#include "app/C_vt61D5A8.hpp"
MATCH_FUNC(0x5603C0)
int C_cluster_55FA40::M_5603C0(int id)
{
    Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    return NoteObject_55FF90(o, 0);
}

// 0x5603F0 — object-type class test: any of the three type sets.
MATCH_FUNC(0x5603F0)
int C_cluster_55FA40::IsType_5603F0(int type)
{
    if (IsType_560430(type) || IsType_560520(type) || ((C_cluster_55FF90*)this)->M_560590(type))
        return 1;
    return 0;
}

MATCH_FUNC(0x560430)
int C_cluster_55FA40::IsType_560430(int type)
{
    return type == 0 || type == 3 || type == 4 || type == 0x18 || type == 0x15 || type == 6 ||
        type == 0x19 || type == 0x11 || type == 0x1a || type == 0xc || type == 0x23 || type == 0x17 ||
        type == 0x24 || type == 0x1c || type == 0x12 || type == 0xd || type == 2 || type == 0x14 ||
        type == 0x1b || type == 0x16 || type == 0x2c || type == 0x2e || type == 0x2b || type == 0x2d ||
        type == 0x2f || type == 0x32 || type == 0x33 || type == 0x35 || type == 0x36 || type == 0x37 ||
        type == 0x39 || type == 0x38 || type == 0x34 || type == 0x31 || type == 0x3b || type == 0xa;
}

MATCH_FUNC(0x560520)
int C_cluster_55FA40::IsType_560520(int type)
{
    switch (type) {
    case 5: case 7: case 8: case 9: case 10: case 15: case 29: case 31: case 32: case 33:
    case 49: case 58:
        return 1;
    }
    return 0;
}

// 0x5605B0 — the object's type class (+0x16) is one of 3/27/39/49/52.
MATCH_FUNC(0x5605B0)
int C_cluster_55FA40::M_5605B0(Obj55FA40* o)
{
    switch (o->type_8->cls_16) {
    case 3: case 27: case 39: case 49: case 52:
        return 1;
    }
    return 0;
}

// 0x560620 — the object's type class (+0x16) is one of 0x15/2/0x14/0x16/0x35.
MATCH_FUNC(0x560620)
int C_cluster_55FA40::IsType_560620(Obj55FA40* o)
{
    short t = o->type_8->cls_16;
    if (t == 0x15 || t == 2 || t == 0x14 || t == 0x16 || t == 0x35)
        return 1;
    return 0;
}

// The 0x560660 trio (VA 0x560660/680/6A0, 20 bytes each): compare a word at
// +0x16 of the pointer held at the argument's +8 against three type markers,
// returning int 1/0. The arg arrives on the stack (stdcall, ret 4).
struct S5606 {
    char pad_00[8];
    char* field_8;
};
MATCH_FUNC(0x560660)
int __stdcall sub_560660(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x1B;
}

MATCH_FUNC(0x560680)
int __stdcall sub_560680(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x27;
}

MATCH_FUNC(0x5606A0)
int __stdcall sub_5606A0(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 4;
}

// 0x5606C0 — map a unit id to its negative upgrade-line class id (inverse of
// 0x560BE0), -1 if none.
MATCH_FUNC(0x5606C0)
int C_cluster_55FA40::Class_5606C0(int id)
{
    switch (id) {
    case 0x6: case 0x7:
        return -297;
    case 0x75: case 0x9b:
        return -399;
    case 0x4f: case 0xea: case 0xeb:
        return -398;
    case 0x5d: case 0x166:
        return -295;
    case 0x149: case 0x14a:
        return -288;
    case 0x4: case 0x18: case 0x1ec:
        return -299;
    case 0x27: case 0x1da:
        return -298;
    case 0x4a: case 0x4b: case 0x4d: case 0x1d9: case 0x237:
        return -296;
    case 0x20f: case 0x210:
        return -294;
    case 0x211: case 0x214:
        return -293;
    case 0x15: case 0x1ba: case 0x21b:
        return -292;
    case 0x23: case 0x1a6: case 0x224:
        return -291;
    case 0x118: case 0x226: case 0x24c:
        return -290;
    case 0x117: case 0x21e:
        return -289;
    case 0x26: case 0x11b: case 0x239:
        return -287;
    case 0x1c0: case 0x222:
        return -286;
    case 0x1a4: case 0x2b3:
        return -285;
    case 0xfa: case 0x215:
        return -284;
    case 0x2b4: case 0x2b6:
        return -283;
    case 0x28: case 0x229:
        return -282;
    case 0x49: case 0x22f:
        return -281;
    case 0x29: case 0x22b:
        return -280;
    case 0x2e: case 0x22d:
        return -279;
    case 0x8: case 0x212:
        return -278;
    case 0x11a: case 0x22c:
        return -277;
    case 0xb: case 0x231:
        return -276;
    case 0x123: case 0x230:
        return -275;
    case 0x19: case 0x22a:
        return -274;
    case 0x119: case 0x213:
        return -273;
    case 0xef: case 0x22e:
        return -272;
    case 0xe8: case 0x216:
        return -271;
    default:
        return -1;

    }
}

// Unit-id upgrade map (id -> successor id, -1 if none). Called on the global
// instance at 0x741F60.
// logic-check 2026-12-17: immediates flags are false positives; original
// +0x7/+0x83/+0xbc/+0xf6/+0x1c0 and ours +0x5f/+0x69/+0x97/+0x1a4/+0x211/
// +0x21b are switch compare-tree span bounds, not case results; case set and
// returned ids match.
// WIP: same cases/bodies/tables, but VC6 builds a different compare tree: the
// original roots at 0x15 (left = [4..0xB] table, right = 0x1BA then 0xE8 over
// tables [0x18..0x9B]/[0xEA..0x1A6]/[0x1C0..0x2B6]); ours roots at 0xE8 and
// merges [4..0x9B] into one table. Source case order doesn't move it; filling
// table gaps with explicit -1 cases (all 16 per-table combos) didn't either.
// Original index tables show an explicit -1 case group (own index, default's
// address): 0x9B; 0xEB/0x14A/0x166; 0x1DA,0x1EC,0x210,0x212-0x216,0x21E,0x222,
// 0x224,0x229-0x231,0x237,0x239,0x24C,0x2B3,0x2B6 (plus 0x1BA in the tree).
// Writing that whole group moves the root to 0x21A (worse); not solved.
// Bucket SWITCH (docs/wip_analysis.md).
WIP_FUNC(0x560E10)
int C_cluster_55FA40::Map_560E10(int id)
{
    switch (id) {
    case 0x4:
        return 0x18;
    case 0x7:
        return 0x6;
    case 0x8:
        return 0x212;
    case 0xb:
        return 0x231;
    case 0x15:
        return 0x1ba;
    case 0x75:
        return 0x9b;
    case 0x4f:
        return 0xea;
    case 0x18:
        return 0x1ec;
    case 0x27:
        return 0x1da;
    case 0x4a:
        return 0x4b;
    case 0x4b:
        return 0x4d;
    case 0x4d:
        return 0x1d9;
    case 0x5d:
        return 0x166;
    case 0x23:
        return 0x1a6;
    case 0x26:
        return 0x11b;
    case 0x28:
        return 0x229;
    case 0x49:
        return 0x22f;
    case 0x29:
        return 0x22b;
    case 0x2e:
        return 0x22d;
    case 0x19:
        return 0x22a;
    case 0xe8:
        return 0x216;
    case 0xea:
        return 0xeb;
    case 0x1a6:
        return 0x224;
    case 0x118:
        return 0x226;
    case 0x117:
        return 0x21e;
    case 0x149:
        return 0x14a;
    case 0x11b:
        return 0x239;
    case 0x1a4:
        return 0x2b3;
    case 0xfa:
        return 0x215;
    case 0x11a:
        return 0x22c;
    case 0x123:
        return 0x230;
    case 0x119:
        return 0x213;
    case 0xef:
        return 0x22e;
    case 0x1d9:
        return 0x237;
    case 0x20f:
        return 0x210;
    case 0x211:
        return 0x214;
    case 0x21b:
        return 0x15;
    case 0x226:
        return 0x24c;
    case 0x1c0:
        return 0x222;
    case 0x2b4:
        return 0x2b6;
    case 0x9b:
    case 0x1ba:
    case 0x2b6:
        return -1;
    }
    return -1;
}

// 0x5612F0 — walk the upgrade chain from a negative class id (0x560BE0) through
// 0x560E10 and return the last id the player has available, or -1.
#include "C_cluster_560BE0.hpp"
MATCH_FUNC(0x5612F0)
int C_cluster_55FA40::Upgrade_5612F0(int id)
{
    int best = -1;
    for (int i = ((C_cluster_560BE0*)this)->Map_560BE0(id); i != -1; i = Map_560E10(i))
        if (player_100->f0f0->M_4AB180(i))
            best = i;
    return best;
}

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
extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);       // strncpy
extern int __cdecl sub_5FCA45();                                       // rand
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
// 2026-12-21 wave 6 (467 -> 423: st->state_10c, player_100->f0f0 and one st->cx_130 read through inline accessors at one site each; E5's accgreedy).
WIP_FUNC(0x561340)
Node40B540* C_cluster_55FA40::Place_561340(T5502B0Node* u, int a2, int type, float rad, char* name,
                                          int lo, int hi, int cx, int cy, Place55FA40* st,
                                          unsigned int start)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Attr55FA40* ai = &player_100->attrs;
    Node40B540* res;
    RGE_Action_Object* tgt;
    int v;
    if (ai->list_f8.count <= 0)
        goto fail0;
    if ((v = ai->list_f8.Ref(0)) < 0)
        goto fail0;
    if ((tgt = g_game_6645c4->world_41C->GetObject_5EA420(v)) == 0) {
fail0:
        st->state_10c = 0;
        return 0;
    }
    if (AcG561340_3(st) == 0)
        st->step_158 = 0;
    int tp;
    float r;
    char nm[256];
    if (st->state_10c == 1) {
        tp = st->type_0;
        r = st->rad_4;
        sub_5FCB40(nm, st->name_8, 0xff);
    } else if (u) {
        tp = u->Type_48F970();
        r = u->X_40A110();
        sub_5FCB40(nm, u->Name_40A0D0(), 0xff);
    } else {
        tp = type;
        r = rad;
        sub_5FCB40(nm, name, 0xff);
    }
    int size = (int)r;
    char odd = size % 2 == 1;
    int minScore = size * size * 60;
    Obj55FA40Type* t = AcG561340_11(player_100)->types_74[tp];
    if (!t) {
        st->state_10c = 0;
        return 0;
    }
    int cat = Category_564F60(tp);
    if (cat == -1) {
        st->state_10c = 0;
        return 0;
    }
    int zone = 0;
    if (u)
        zone = *(int*)((char*)u + 0xb0);
    if (st->state_10c == 0) {
        st->zone_128 = -1;
        Obj55FA40* tc = (Obj55FA40*)player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
        Obj55FA40* fixed = player_100->Get_410F20(st->a2_108);
        int px, py;
        if (tc) {
            px = (int)tc->x_38;
            py = (int)tc->y_3c;
        } else {
            if (!fixed)
                fixed = (Obj55FA40*)tgt;
            px = (int)fixed->x_38;
            py = (int)fixed->y_3c;
        }
        if (zone == 0) {
            if (!u && st->state_10c != 1) {
                st->cx_130 = cx;
                st->cy_134 = cy;
            } else {
                st->cx_130 = px;
                st->cy_134 = py;
            }
            if (tc)
                st->zone_12c = (unsigned char)tc->Zone_52BEA0();
            else
                st->zone_12c = (unsigned char)((Obj55FA40*)tgt)->Zone_52BEA0();
        } else {
            st->zone_128 = ((DiplomacyAIModule*)player_100->rules_1348)->M_40CFE0();
            if (st->zone_128 < 0) {
                st->state_10c = 0;
                return 0;
            }
            Obj55FA40* best = 0;
            float bestD = 3.4028235e38f;
            for (int i = 0; i < count_2b8; i++) {
                if (recs_2bc[i].id_0 != -1 && recs_2bc[i].b_b == st->zone_128) {
                    Obj55FA40* o = player_100->Get_410F20(recs_2bc[i].id_0);
                    if (o && o->f48 <= 2 && M_5605B0(o)) {
                        float dx = o->x_38 - px;
                        float dy = o->y_3c - py;
                        float d = dx * dx + dy * dy;
                        if (d >= 900.0f) {
                            if (o->type_8->id_10 == 0x6d) {
                                best = o;
                                break;
                            }
                            if (d < bestD) {
                                bestD = d;
                                best = o;
                            }
                        }
                    }
                }
            }
            if (!best) {
                st->state_10c = 0;
                return 0;
            }
            st->zone_12c = (unsigned char)best->Zone_52BEA0();
            if (tc && (unsigned char)tc->Zone_52BEA0() == st->zone_12c) {
                float dx = best->x_38 - px;
                float dy = best->y_3c - py;
                float k = 15.0f / (float)sqrt(dx * dx + dy * dy);
                dx *= k;
                dy = k * dy;
                st->cx_130 = (int)(best->x_38 - dx);
                st->cy_134 = (int)(best->y_3c - dy);
            } else {
                st->cx_130 = (int)best->x_38;
                st->cy_134 = (int)best->y_3c;
            }
        }
        if (!u && st->state_10c != 1) {
            st->zone_12c = (unsigned char)((Obj55FA40*)tgt)->ZoneAt_52BDB0(cx, cy);
        } else if (zone == 0) {
            switch (cat) {
            case 1: case 11:
                lo = 7;
                hi = player_100->attrs.Get_579640(0x56);
                break;
            case 2:
                lo = 4;
                hi = player_100->attrs.Get_579640(0x57);
                break;
            case 12:
                lo = player_100->attrs.Get_579640(0x4a);
                hi = player_100->attrs.Get_579640(0x4a) << 1;
                break;
            case 3: case 4:
                lo = player_100->attrs.Get_579640(0x49);
                hi = player_100->attrs.Get_579640(0x4a);
                break;
            default:
                lo = 4;
                hi = player_100->attrs.Get_579640(0x4a);
                break;
            }
        } else {
            lo = 0;
            hi = 0x14;
        }
        if (lo >= hi) {
            st->state_10c = 0;
            return 0;
        }
        st->box_138[0][0] = st->cx_130 - hi;
        st->box_138[0][1] = st->cy_134 - hi;
        Clamp_564E20(st->box_138[0]);
        st->box_138[1][0] = st->cx_130 + hi;
        st->box_138[1][1] = st->cy_134 + hi;
        Clamp_564E20(st->box_138[1]);
        st->box_138[2][0] = st->cx_130 - lo;
        st->box_138[2][1] = st->cy_134 - lo;
        Clamp_564E20(st->box_138[2]);
        st->box_138[3][0] = st->cx_130 + lo;
        st->box_138[3][1] = st->cy_134 + lo;
        Clamp_564E20(st->box_138[3]);
    }
    if (u && st->state_10c == 0) {
        Rec8_55FA40* rec = Find_565350(tp);
        if (rec) {
            if (cat == 4) {
                prev_f0c[0] = last_f04[0];
                prev_f0c[1] = last_f04[1];
                last_f04[0] = (unsigned char)rec->b_5;
                last_f04[1] = (unsigned char)rec->b_6;
            }
            if (odd)
                res = new Node40B540((float)(unsigned char)rec->b_5 + 0.5f, (float)(unsigned char)rec->b_6 + 0.5f,
                                     1.0f, r, r, 1.0f, tp, nm);
            else
                res = new Node40B540((float)(unsigned char)rec->b_5, (float)(unsigned char)rec->b_6,
                                     1.0f, r, r, 1.0f, tp, nm);
            rec->kind_4 = 1;
            st->state_10c = 0;
            return res;
        }
    }

    unsigned int budget;
    budget = player_100->f0f0->world_8c->budget_118;
    int rnd;
    int bestX, bestY, best;
    int x, y;
    if (st->state_10c == 0) {
        int n = player_100->attrs.Get_579640(0xa8);
        if (n > 0)
            rnd = sub_5FCA45() % n;
        else
            rnd = 0;
        x = st->box_138[0][0];
        bestX = -1;
        bestY = -1;
        best = -1;
    } else {
        rnd = st->rnd_120;
        bestY = st->bestY_114;
        bestX = st->bestX_110;
        x = st->x_11c;
        best = st->best_118;
    }
    if (st->step_158 != 8) {
        int lo2[2];
        int hi2[2];
        lo2[0] = st->box_138[0][0] - 2;
        lo2[1] = st->box_138[0][1] - 2;
        Clamp_564E20(lo2);
        hi2[0] = st->box_138[1][0] + 2;
        hi2[1] = st->box_138[1][1] + 2;
        Clamp_564E20(hi2);
        if (!Paint_5633D0(tp, x, &st->cx_130, lo2, hi2, zone, start, budget, &st->step_158)) {
            st->type_0 = tp;
            sub_5FCB40(st->name_8, nm, 0xff);
            st->rad_4 = r;
            st->a2_108 = a2;
            st->bestX_110 = bestX;
            st->bestY_114 = bestY;
            st->best_118 = best;
            st->state_10c = 1;
            st->x_11c = x;
            st->rnd_120 = rnd;
            st->u_124 = (int)u;
            return 0;
        }
    }
    int inner;
    inner = 0;
    if (cat == 4 || cat == 3 || cat == 0xc)
        inner = 1;
    int first;
    first = 1;
    for (; x <= st->box_138[1][0]; x++) {
        if (!first) {
            if (timeGetTime() - start >= budget) {
                st->type_0 = tp;
                sub_5FCB40(st->name_8, nm, 0xff);
                st->rad_4 = r;
                st->bestX_110 = bestX;
                st->a2_108 = a2;
                st->bestY_114 = bestY;
                st->rnd_120 = rnd;
                st->state_10c = 1;
                st->best_118 = best;
                st->x_11c = x;
                st->u_124 = (int)u;
                return 0;
            }
        } else
            first = 0;
        for (y = st->box_138[0][1]; y <= st->box_138[1][1]; y++) {
            if (inner == 1 && st->box_138[2][0] <= x && x <= st->box_138[3][0]
                && st->box_138[2][1] <= y && y <= st->box_138[3][1])
                continue;
            int h = size / 2;
            int a[2];
            int b[2];
            if (odd) {
                switch (cat) {
                case 4: case 6: case 8: case 12:
                    a[0] = x - h;
                    a[1] = y - h;
                    b[0] = h + x;
                    b[1] = h + y;
                    break;
                default:
                    a[0] = x - h - 1;
                    a[1] = y - h - 1;
                    b[0] = h + x + 1;
                    b[1] = h + y + 1;
                    break;
                }
            } else {
                switch (cat) {
                case 4: case 6: case 8: case 12:
                    a[0] = x - h;
                    a[1] = y - h;
                    b[0] = h + x - 1;
                    b[1] = h + y - 1;
                    break;
                default:
                    a[0] = x - h - 1;
                    a[1] = y - h - 1;
                    b[0] = h + x;
                    b[1] = h + y;
                    break;
                }
            }
            if (Clamp_564E20(a) == 1)
                continue;
            if (Clamp_564E20(b) == 1)
                continue;
            int sum = 0;
            int blocked = 0;
            for (int i = a[0]; i <= b[0] && !blocked; i++)
                for (int j = a[1]; j <= b[1] && !blocked; j++) {
                    int c = ((Grid55FA40*)&g_7519F0)->Get_473690(i, j);
                    if (c == 0xff)
                        blocked = 1;
                    else
                        sum += c;
                }
            if (blocked == 1)
                continue;
            if (cat == 4) {
                int pt[2];
                pt[0] = x;
                pt[1] = y;
                if (last_f04[0] != -1 && !Near_564EA0(last_f04, pt, 0))
                    sum /= 2;
                int d = Dir_564EF0(last_f04, pt);
                if (d % 2 == 1)
                    sum *= 3;
                if (Dir_564EF0(prev_f0c, last_f04) == d)
                    sum *= 3;
                int ady = abs(last_f04[1] - st->cy_134);
                int adx = abs(last_f04[0] - st->cx_130);
                if (ady < adx) {
                    if (d == 1 || d == 5)
                        sum *= 3;
                } else if (ady > adx) {
                    if (d == 3 || d == 7)
                        sum *= 3;
                }
            } else {
                if (cat == 1 || cat == 2 || cat == 0xb) {
                    if (Within_5653E0(tp, x, y, 10) == 1)
                        sum /= 10;
                } else if (cat != 6 && cat != 0xa && cat != 8) {
                    if (Within_5653E0(tp, x, y, size) == 1)
                        sum /= 10;
                }
                if (cat == 1 || cat == 2 || cat == 0xb) {
                    int dx = x - AcG561340_15(st);
                    int dy = y - st->cy_134;
                    int dist = (int)sqrt((float)(dy * dy + dx * dx));
                    dist -= 10;
                    if (dist > 0) {
                        int s = sum - dist / 5;
                        if (s > minScore)
                            sum = s;
                    }
                }
            }
            char tie = 0;
            if (best == sum) {
                float ax = (float)(st->cx_130 - x);
                float ay = (float)(st->cy_134 - y);
                float d1 = ax * ax + ay * ay;
                float bx = (float)(st->cx_130 - bestX);
                float by = (float)(st->cy_134 - bestY);
                float diff = d1 - (bx * bx + by * by);
                if (diff > -2.0f && diff < 2.0f)
                    tie = sub_5FCA45() % 2 != 0;
                else if (diff < 0.0f)
                    tie = 1;
            }
            if (best == -1 || best < sum || (best == sum && tie)) {
                if (!Has_565390(st->type_0, x, y)) {
                    int hit = -1;
                    if (!t->Blocked_24(player_100->f0f0, (float)x + 0.5f, (float)y + 0.5f, &hit,
                                       1, 1, 1, 1, 1, 1, 0, 0)) {
                        bestX = x;
                        bestY = y;
                        best = sum;
                    }
                }
            }
        }
    }
    if (best == -1) {
        if (cat == 4) {
            prev_f0c[0] = last_f04[0];
            prev_f0c[1] = last_f04[1];
            last_f04[0] = -1;
            last_f04[1] = -1;
        }
        st->state_10c = 0;
        return 0;
    }
    if (cat == 4) {
        prev_f0c[0] = last_f04[0];
        prev_f0c[1] = last_f04[1];
        last_f04[0] = bestX;
        last_f04[1] = bestY;
    }
    if (!u && st->state_10c != 1) {
        Set_565100(tp, bestX, bestY, 0);
        res = (Node40B540*)1;
    } else if (odd)
        res = new Node40B540((float)bestX + 0.5f, (float)bestY + 0.5f, 1.0f, r, r, 1.0f, tp, nm);
    else
        res = new Node40B540((float)bestX, (float)bestY, 1.0f, r, r, 1.0f, tp, nm);
    st->state_10c = 0;
    return res;
#endif
}

// 0x562520 — mark slot i of the +0xF20 table when its count is positive.
MATCH_FUNC(0x562520)
void C_cluster_55FA40::SetSlot_562520(int i)
{
    if (slots_f20[i].count_4 >= 1)
        slots_f20[i].flag_0 = 1;
}

// sub_562550 (VA 0x562550) - member: dword +8 of entry i in the 44-byte table
// at +0xf20, when entry+0 is nonzero and entry+4 >= 1.

MATCH_FUNC(0x562550)
int C_cluster_55FA40::M_562550(int i)
{
    Slot55FA40* e = &slots_f20[i];
    if (e->flag_0 == 0 || e->count_4 < 1)
        return 0;
    return e->value_8;
}

// 0x562580 — percentage of slot i (100 when the slot is unset or empty).
MATCH_FUNC(0x562580)
int C_cluster_55FA40::Pct_562580(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->pct_10;
    return 100;
}

// 0x5625B0 — sum_18 as a percentage of total_14 for slot i (0 when unset).
MATCH_FUNC(0x5625B0)
int C_cluster_55FA40::Ratio_5625B0(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->sum_18 * 100 / s->total_14;
    return 0;
}

// 0x5625F0 — sum_18 + sum_1c of slot i (0 when unset).
MATCH_FUNC(0x5625F0)
int C_cluster_55FA40::Sum_5625F0(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->sum_1c + s->sum_18;
    return 0;
}

// 0x562620 — reset slot k and fill its path entries from a node list (the
// nodes are freed as they are consumed).
// WIP: logic/stores match; register allocation differs: the original keeps n in
// ebp for the whole loop and spills `next` to [esp+0x1C] across the free; ours
// spills n and keeps `next` in ebp (then RMW-free `total_14 +=`). Tried i/n at
// function scope, while-loop, `if (!nd) break`, cur/next swap, next at top.
// Sweep 2 (no change): next defined at the loop-body top, `nd && i < n`,
// `n <= 0`, total_14 += e->len_c, cur = nd; nd = next; free(cur).
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// 2026-12-20 cleaned-types wave: 27 -> 23 with `fl` (the open-byte compare sits before the
// f4/count stores in the original) and one `len` load for len_c/last_10/total_14 (the original
// loads +0 once). Left: n (ralog prio 64, ebp) is spilled in the loop and ebp goes to next and the
// x1_10 CSE temp; the original keeps n in ebp, re-reads x1_10 and does `add [esi+0x14], edx`.
// Tried x1 >= x0, cur/next swap, s->count_4 bound, s->entries_28[i], an x0 local: 25-86.
// 2026-12-21 (23 -> 18): the ends are copied as (x, y) records (XY55FA40): the original re-reads x1_10 in
// each arm (`cmp edx,[ecx+0x10]`, no CSE temp) and adds len with `add [esi+0x14],edx`; scalar copies
// CSE'd x1 into ebp. Left: n spilled at its def and the entry offset in ebp (original: n in ebp, offset
// in [esp+0x20]).
// 2026-12-21 wave 3: prioscan: forcing n to 50..90 gives MATCH. prio.sh pass 0: n (lr 9e7cf8) is 49 and ties
// with the offset IV temp (49, tie 104 > n's 11) that takes ebp, so n is split (pre-loop piece 64 in pass 1,
// loop piece spilled). The two differ only in blk4 (IV init, N=2: IV +4, n -2) and blk7 (loop body, N=11:
// IV +44, n -22): one range fewer in blk7, or one more n reference before the loop, would flip it. Tried
// loop/guard spellings, alloc size forms, i at function scope: no change.
// 2026-12-21 wave 6 (18 -> MATCH): the open-byte compare written as the flag store itself, first
// (`e->flag_0 = nd->open_4 == 0;` before the f4/count stores, no `fl` local): one live range fewer in the
// loop body block (N 11 -> 10), so n outranks the offset IV and keeps ebp like the original.
MATCH_FUNC(0x562620)
void C_cluster_55FA40::Init_562620(int k, PathList55FA40* h)
{
#ifndef MATCHED_NATIVE
    if (k < 0 || k >= 2)
        return;
    Slot55FA40* s = &slots_f20[k];
    s->flag_0 = 0;
    s->count_4 = 0;
    s->value_8 = 0;
    s->f_c = 0;
    s->pct_10 = 0;
    s->total_14 = 0;
    s->sum_18 = 0;
    s->sum_1c = 0;
    s->cur_20 = 0;
    s->f24 = 0;
    s->entries_28 = 0;
    int n = h->count_0;
    if (n < 1)
        return;
    s->count_4 = n;
    s->entries_28 = (Entry55FA40*)sub_5F8F60(n * sizeof(Entry55FA40));
    PathNode55FA40* nd = h->first_4;
    for (int i = 0; i < n && nd; i++) {
        Entry55FA40* e = &slots_f20[k].entries_28[i];
        e->flag_0 = nd->open_4 == 0;
        e->f4 = -1;
        e->count_8 = 0;
        int len = nd->len_0;
        e->len_c = len;
        e->last_10 = len;
        e->last_14 = 0;
        s->total_14 += len;
        if (e->len_c > 3 && e->flag_0 == 0)
            s->f_c++;
        if (nd->x0_8 <= nd->x1_10) {
            e->p0_18 = nd->p0_8;
            e->p1_20 = nd->p1_10;
        } else {
            e->p0_18 = nd->p1_10;
            e->p1_20 = nd->p0_8;
        }
        PathNode55FA40* next = nd->next_18;
        sub_5F90B0(nd);
        nd = next;
    }
    h->first_4 = 0;
    s->sum_18 = s->total_14;
    s->sum_1c = 0;
    s->pct_10 = 100 - (s->sum_1c + s->sum_18) * 100 / s->total_14;
#endif
}

// 0x562790 — advance the current slot by one path entry: re-trace it with
// 0x550B60, fold the change into the slot sums and percentage, then move to the
// next entry / slot.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_5502B0.hpp"
struct Map562790 { char pad_00[0x120]; T550B60Obj* obj_120; };
struct Res562790 { char pad_00[0x74]; Map562790* map_74; };
#endif
MATCH_FUNC(0x562790)
void C_cluster_55FA40::Step_562790()
{
#ifndef MATCHED_NATIVE
    int out[2];
    Slot55FA40* s = &slots_f20[cur_f1c];
    if (s->flag_0 && s->count_4 >= 1) {
        Entry55FA40* e = &s->entries_28[s->cur_20];
        ((T6296A0List*)((char*)player_100 + 0x1030))->Line_550B60(
            ((Res562790*)player_100->f0f0)->map_74->obj_120, e->x0_18, e->y0_1c, e->x1_20, e->y1_24, out);
        if (out[1] > 0 && e->count_8 > 0) {
            e->count_8--;
            s->value_8--;
        }
        s->sum_18 += out[0] - e->last_10;
        s->sum_1c += out[1] - e->last_14;
        e->last_10 = out[0];
        e->last_14 = out[1];
        s->pct_10 = 100 - (s->sum_1c + s->sum_18) * 100 / s->total_14;
        if (++s->cur_20 >= s->count_4) {
            s->cur_20 = 0;
            if (++cur_f1c >= 2)
                cur_f1c = 0;
        }
        return;
    }
    if (++cur_f1c >= 2)
        cur_f1c = 0;
#endif
}

// 0x5628D0 — first path entry of slot k with no last_10 but some last_14.
MATCH_FUNC(0x5628D0)
Entry55FA40* C_cluster_55FA40::Open_5628D0(int k)
{
    if (k < 0 || k >= 2)
        return 0;
    Slot55FA40* s = &slots_f20[k];
    if (!s->flag_0 || s->count_4 < 1)
        return 0;
    for (int i = 0; i < s->count_4; i++) {
        Entry55FA40* e = &s->entries_28[i];
        if (e->last_10 <= 0 && e->last_14 >= 1)
            return e;
    }
    return 0;
}

// 0x562920 — pick the first usable path entry of slot k (f4 set, count_8 not
// positive, long enough): its index and midpoint (nudged by half a tile for
// even lengths); optionally take it. Returns a facing id, -1 if none, 0 if the
// slot is unset.
MATCH_FUNC(0x562920)
int C_cluster_55FA40::Pick_562920(int k, int* idx, float* x, float* y, int take)
{
    if (k < 0 || k >= 2)
        return 0;
    Slot55FA40* s = &slots_f20[k];
    if (!s->flag_0 || s->count_4 < 1)
        return 0;
    for (int i = 0; i < s->count_4; i++) {
        Entry55FA40* e = &s->entries_28[i];
        if (e->f4 == -1 || e->count_8 > 0)
            continue;
        if (e->len_c < 4 && s->f_c > 3)
            continue;
        if (e->len_c < 3)
            continue;
        *idx = i;
        *x = (e->x0_18 + e->x1_20) * 0.5f;
        *y = (e->y0_1c + e->y1_24) * 0.5f;
        if (take) {
            e->count_8++;
            s->value_8++;
        }
        int even = e->len_c % 2 != 1;
        if (e->x0_18 == e->x1_20) {
            *x += 0.5f;
            if (even)
                *y += 0.5f;
            return 0x1ea;
        }
        if (e->y0_1c == e->y1_24) {
            if (even)
                *x += 0.5f;
            *y += 0.5f;
            return 0x1e7;
        }
        if (e->y0_1c <= e->y1_24) {
            if (even) {
                *x += 0.5f;
                *y += 0.5f;
            }
            return 0x299;
        }
        if (even) {
            *x += 0.5f;
            *y += 0.5f;
            return 0x2a1;
        }
        *x += 1.0f;
        return 0x2a1;
    }
    return -1;
}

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
// W8: ralog: dx (prio 180) coalesces with the x byte held across _ftol and takes edi, so this
// drops to ebx; the original keeps the bytes in ebx and dx in ecx. A shared byte local `c`
// and an inline Sq() helper: no change. W9: shared `int t` for both bytes,
// `t -= ftol` as dx: no change; pad scan 0..63: flat (not symbol-sensitive).
// 2026-12-20: `int x = r->x_8;` / `int y` locals, `d = dx*dx; d += dy*dy`, squaring in place:
// all 46 (the x byte still coalesces with dx across the ftol call).
// 2026-12-21 wave 6 (46 -> MATCH): no dx/dy locals: each difference written out twice in the squares
// (C1 CSEs them; the named locals made dx a live range that coalesced with the x byte), both read
// through `recs_2bc[i]` (r->x_8 there: 10). Found by the unmove/unname sweep plus a 2x2x2 cross product.
MATCH_FUNC(0x563200)
Rec55FA40* C_cluster_55FA40::Nearest_563200(int id)
{
#ifndef MATCHED_NATIVE
    Obj563200* u = (Obj563200*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (!u)
        return 0;
    Rec55FA40* best = 0;
    int bestd = 1000;
    int want = u->type_8->cls_16 == 0x13 ? 0x54 : 0x2d;
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].id_0 == -1)
            continue;
        int owner = recs_2bc[i].b_b;
        RGE_Player* pl = (RGE_Player*)player_100->f0f0;
        if (owner == pl->player_id)
            continue;
        if (pl->Stance_4AD440(owner) == 3)
            continue;
        if (recs_2bc[i].cls_4 != want)
            continue;
        Obj563200* o = (Obj563200*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        RGE_Static_Object* m = ((List563200*)((RGE_Player*)player_100->f0f0)->list_78)->Find_49A920(
            o->type_8->id_10, o->x_38, o->y_3c, 1, 2, o);
        if (!m)
            continue;
        if (m->Get_41A0A0(o->x_38, o->y_3c, u->type_8->work_rate_104, u->type_8->speed) < 0.1f)
            continue;
        Rec55FA40* r = &recs_2bc[i];
        int d = (recs_2bc[i].x_8 - (int)u->x_38) * (recs_2bc[i].x_8 - (int)u->x_38)
            + (recs_2bc[i].y_9 - (int)u->y_3c) * (recs_2bc[i].y_9 - (int)u->y_3c);
        if (!best || d < bestd) {
            best = r;
            bestd = d;
        }
    }
    return best;
#else
    return 0;
#endif
}

// 0x562AD0 — take in an object: stamp its record with the owner, add the id
// to +0x328 (and, when 0x5605B0 accepts it, to +0x338 with the 0x566E60
// slot refresh for key unit types), then count it by unit type.
MATCH_FUNC(0x562AD0)
void C_cluster_55FA40::Add_562AD0(Obj55FA40* o)
{
    if (!o || o->id_4 < 0)
        return;
    Rec55FA40* r = Find_55F970(o->id_4);
    if (r)
        r->b_b = (unsigned char)o->info_c->player_id;
    list_328.AddInline(o->id_4);
    if (M_5605B0(o) == 1) {
        list_338.AddInline(o->id_4);
        short t = o->type_8->id_10;
        if (t == 0x6d) {
            RefreshNearest_566E60(0);
            RefreshNearest_566E60(1);
            RefreshNearest_566E60(3);
            RefreshNearest_566E60(2);
        } else if (t == 0x248) {
            RefreshNearest_566E60(3);
            RefreshNearest_566E60(2);
        } else if (t == 0x44 || t == 0x2d) {
            RefreshNearest_566E60(0);
        } else if (t == 0x232) {
            RefreshNearest_566E60(1);
        }
        if (o->type_8->id_10 == 0x32)
            RecordBuilding_566500(o);
        count_f00++;
    }
    counts_348[o->type_8->id_10]++;
}

// 0x562D50 — forget an object id: drop it from both id lists, stamp its record
// with the owner, refresh the 0x566E60 slots for key unit classes and update
// the per-class counts.
MATCH_FUNC(0x562D50)
void C_cluster_55FA40::Remove_562D50(int id)
{
    list_338.Remove(id);
    list_328.Remove(id);
    Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (!o)
        return;
    Rec55FA40* r = Find_55F970(id);
    if (r)
        r->b_b = (unsigned char)o->info_c->player_id;
    short t = o->type_8->id_10;
    if (t == 0x6d) {
        RefreshNearest_566E60(0);
        RefreshNearest_566E60(1);
        RefreshNearest_566E60(3);
        RefreshNearest_566E60(2);
    } else if (t == 0x248) {
        RefreshNearest_566E60(3);
        RefreshNearest_566E60(2);
    } else if (t == 0x44) {
        RefreshNearest_566E60(0);
    } else if (t == 0x232) {
        RefreshNearest_566E60(1);
    }
    if (M_560680(o) == 1)
        Nop_408650(o->f24c);
    counts_348[o->type_8->id_10]--;
    if (M_5605B0(o) == 1)
        count_f00--;
}

MATCH_FUNC(0x562EE0)
int C_cluster_55FA40::Get_562EE0(int index)
{
    if (index < 0 || index >= 0x28)
        return -1;
    return *(int*)((char*)this + 0x108 + index * 4);
}

MATCH_FUNC(0x562F00)
void C_cluster_55FA40::Set_562F00(int index, int value)
{
    if (index >= 0 && index < 0x28)
        *(int*)((char*)this + 0x108 + index * 4) = value;
}

// 0x562F20 — note a new object in the +0x2F0 list when it is of interest:
// class 0x2A always; own types 0x2D/0x6D and type 0x9F, or unit classes
// 7/8/0x20, when the matching AI setting (+0x40E4) is positive.
// WIP: logic and layout match; only VC6's cross-jumping differs: our 0x2D case
// merges its whole Add (search loop + append) into the 0x2A path, the original
// keeps the 0x2D/0x6D search loops separate and merges only the append tail.
// Tried: if/else vs early-return 0x2A test, inner default, decl order.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W9 (jumps.sh): the original cross-jumps the 0x6D/0x2D loop-exit grow checks
// into 0x9F's copy (their loops `jmp`/`jge` to it); ours keeps all three; the
// 4-pred join gets no @J comparison at all. Pad scan: flat.
// guided search 2026-12-17: blk 14 -> 2 via L3583 break -> `return 0;` (the statement after the switch); L3589 break -> `return 0;` (the statement after the switch); L3617 `return 0;` -> goto the one at L3620
// Left (2026-12-17): only the inner switch's case 0x20 test: original `sub ecx,0x18; jne default`
// (falls into 0x20), ours `je`; case order, inner default break/goto/none: no change.
WIP_FUNC(0x562F20)
int C_cluster_55FA40::Note_562F20(Obj55FA40* o)
{
    int cls = o->type_8->cls_16;
    int owner = o->info_c->player_id;
    if (cls != 0x2a) {
        switch (o->type_8->id_10) {
        case 0x2d:
            if (owner == player_100->f0f0->id_9c && player_100->attrs.Get_579640(0x46) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            return 0;
        case 0x6d:
            if (owner == player_100->f0f0->id_9c && player_100->attrs.Get_579640(0x38) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            return 0;
        case 0x9f:
            if (player_100->attrs.Get_579640(0x37) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            break;
        default:
            switch (cls) {
            case 7:
                if (player_100->attrs.Get_579640(0x34) > 0) {
                    list_2f0.AddUnique_568000(o->id_4);
                    return 1;
                }
                break;
            case 8:
                if (player_100->attrs.Get_579640(0x33) > 0) {
                    list_2f0.AddNew(o->id_4);
                    return 1;
                }
                break;
            case 0x20:
                if (player_100->attrs.Get_579640(0x32) > 0) {
                    list_2f0.AddNew(o->id_4);
                    return 1;
                }
                break;
            default:
                goto gs_j327;
            }
        }
        gs_j327:
        return 0;
    }
    list_2f0.Add(o->id_4);
    return 1;
}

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
// WIP: 291 instructions differ (was 352; permute: if->ternary Fill_473500, field ptr fp1=&o->type_8, temp tmp1 id_0, do-while->while(1)+break, split reassigned y into y_s1/y_s1_s1; cleaned tmp1, dead restore, ternary parens and formatting; kept fp1 and y_s1 init for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/4 = codegen: 0x5050505-style values are our switch tables past the body end; -5 is add ecx,-5 vs lea [ecx-5]; -2 is `and ~1; inc` vs `and 2; dec` for the same +-1 step; call targets identical in order
static inline Rec55FA40* Recs_5633D0(C_cluster_55FA40* p) { return p->recs_2bc; }
// 2026-12-21 wave 6 (190 -> 137): the ally test's record read through the Recs_5633D0 accessor (B5's
// accx5 this-member mode, third of three recs_2bc sites; the second too: 219).
// 2026-12-21 wave 6 (234 -> 190): the border test re-reads width_2ac (`x > width_2ac - 5`) instead of
// the w copy (copysub sweep; the same for h or the loop bounds is worse).
WIP_FUNC(0x5633D0)
int C_cluster_55FA40::Paint_5633D0(int mode, int a2, void* a3, int* lo, int* hi, int full,
                                   unsigned int start, unsigned int budget, int* st)
{
#ifndef MATCHED_NATIVE
    int w = width_2ac;
    int h = height_2b0;
    if (st[0] == 0) {
        mode == 3 || mode == 12 ? MAP_5633D0.Fill_473500(100) : MAP_5633D0.Fill_473500(60);
        MAP_5633D0.Set_473AA0(0xff);
        if (mode == 3 || mode == 12 || mode == 4 || mode == 0) {
            for (int x = 0; x < w; x++)
                for (int y = 0; y < h; y++)
                    if (x < 5 || x > width_2ac - 5 || y < 5 || y > h - 5)
                        MAP_5633D0.Lower_473930(x, y, 0x3c);
        }
        st[0] = 1;
        st[1] = -1;
        if (timeGetTime() - start >= budget)
            return 0;
    }
    if (st[0] == 1) {
        if (st[1] == -1) {
            st[2] = (mode == 1) ? Pick_5673D0() : -1;
            st[1] = 0;
            st[3] = 0;
        }
        for (; st[1] < 4; st[3] = 0, st[1]++) {
            if (st[1] == 1 && mode != 2 && mode != 1 && mode != 11 && mode != 9)
                continue;
            for (; st[3] < counts_115c[st[1]]; st[3]++) {
                Rec18_55FA40* r = &recs_114c[st[1]][st[3]];
                if (r->b_d == 1)
                    continue;
                int id = r->id_0;
                Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(id);
                if (!o)
                    continue;
                int pt[2];
                int pt2[2];
                int c[2];
                float rx = o->type_8->radius_x_34;
                float ry = o->type_8->radius_y_38;
                pt[0] = (int)(o->x_38 - rx - 0.5f);
                pt[1] = (int)(o->y_3c - ry - 0.5f);
                Clamp_564E20(pt);
                pt2[0] = (int)(ry + o->x_38 + 0.5f);
                pt2[1] = (int)(ry + o->y_3c + 0.5f);
                Clamp_564E20(pt2);
                c[0] = (int)o->x_38;
                c[1] = (int)o->y_3c;
                Clamp_564E20(c);
                MAP_5633D0.Set_4736C0(c[0], c[1], 0xff);
                if (mode == 1) {
                    TRIBE_Master_Combat_Object** fp1 = &o->type_8;
                    switch ((*fp1)->cls_16) {
                    case 8:
                    case 0x20: {
                        unsigned char k = 1;
                        if ((st[2] == 3 && (*fp1)->cls_16 == 0x20) || (st[2] == 2 && (*fp1)->cls_16 == 8))
                            k = 2;
                        pt[0]--; pt[1]--;
                        Clamp_564E20(pt);
                        pt2[0]++; pt2[1]++;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], k << 3);
                        pt[0] -= 3; pt[1] -= 3;
                        Clamp_564E20(pt);
                        pt2[0] += 3; pt2[1] += 3;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], k << 2);
                        pt[0] -= 5; pt[1] -= 5;
                        Clamp_564E20(pt);
                        pt2[0] += 5; pt2[1] += 5;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], k << 1);
                        break;
                    }
                    case 15:
                        pt[0]--; pt[1]--;
                        Clamp_564E20(pt);
                        pt2[0]++; pt2[1]++;
                        Clamp_564E20(pt2);
                        MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 0x80);
                        break;
                    case 7:
                        goto m11_7;
                    }
                } else if (mode == 2) {
                    TRIBE_Master_Combat_Object* t = o->type_8;
                    switch (t->cls_16) {
                    case 8:
                    case 0x20:
                        pt[0] -= 3; pt[1] -= 3;
                        Clamp_564E20(pt);
                        pt2[0] += 3; pt2[1] += 3;
                        Clamp_564E20(pt2);
                        MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 0x80);
                        break;
                    case 9:
                    case 10:
                        if (player_100->f0f0->f9fc > 0) {
                            pt[0] -= 5; pt[1] -= 5;
                            Clamp_564E20(pt);
                            pt2[0] += 5; pt2[1] += 5;
                            Clamp_564E20(pt2);
                            MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 5);
                        }
                        break;
                    case 0x21:
                        if (t->id_10 == 0x7e || t->id_10 == 0x59)
                            break;
                        pt[0] -= 3; pt[1] -= 3;
                        Clamp_564E20(pt);
                        pt2[0] += 3; pt2[1] += 3;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 15);
                        break;
                    case 7:
                        pt[0]--; pt[1]--;
                        Clamp_564E20(pt);
                        pt2[0]++; pt2[1]++;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 15);
                        pt[0] -= 2; pt[1] -= 2;
                        Clamp_564E20(pt);
                        pt2[0] += 2; pt2[1] += 2;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 15);
                        break;
                    case 15:
                        pt[0]--; pt[1]--;
                        Clamp_564E20(pt);
                        pt2[0]++; pt2[1]++;
                        Clamp_564E20(pt2);
                        MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 5);
                        break;
                    }
                } else if (mode == 11) {
                    switch (o->type_8->cls_16) {
                    case 8:
                    case 0x20:
                        pt[0] -= 3; pt[1] -= 3;
                        Clamp_564E20(pt);
                        pt2[0] += 3; pt2[1] += 3;
                        Clamp_564E20(pt2);
                        MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 0x80);
                        break;
                    case 7:
                    m11_7:
                        pt[0] -= 5; pt[1] -= 5;
                        Clamp_564E20(pt);
                        pt2[0] += 5; pt2[1] += 5;
                        Clamp_564E20(pt2);
                        MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 0x80);
                        break;
                    case 15:
                        pt[0]--; pt[1]--;
                        Clamp_564E20(pt);
                        pt2[0]++; pt2[1]++;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 0xc);
                        pt[0] -= 3; pt[1] -= 3;
                        Clamp_564E20(pt);
                        pt2[0] += 3; pt2[1] += 3;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 4);
                        pt[0] -= 5; pt[1] -= 5;
                        Clamp_564E20(pt);
                        pt2[0] += 5; pt2[1] += 5;
                        Clamp_564E20(pt2);
                        MAP_5633D0.FillRectAt_473820(pt[0], pt[1], pt2[0], pt2[1], 1);
                        break;
                    }
                } else {
                    if (o->type_8->cls_16 != 15) {
                        pt[0] -= 2; pt[1] -= 2;
                        Clamp_564E20(pt);
                        pt2[0] += 2; pt2[1] += 2;
                        Clamp_564E20(pt2);
                    }
                    MAP_5633D0.Decay_4739A0(pt[0], pt[1], pt2[0], pt2[1], 5);
                }
                if (timeGetTime() - start >= budget) {
                    st[3]++;
                    return 0;
                }
            }
        }
        st[0] = 2;
        st[1] = lo[0];
        if (timeGetTime() - start >= budget)
            return 0;
    }
    if (st[0] == 2) {
        Map55FA40* map = player_100->f0f0->world_8c->map_34;
        for (; st[1] <= hi[0]; st[1]++) {
            for (int y = lo[1]; y <= hi[1]; y++) {
                unsigned char t = map->Terrain_481740((short)st[1], (short)y);
                if (g_object_manager_66db74->rows_1C[y][st[1]] & 0x4003)
                    MAP_5633D0.Set_4736C0(st[1], y, 0xff);
                if (mode != 2 && mode != 3 && mode != 7) {
                    if (t == 1 || (t > 0x15 && t <= 0x17)) {
                        int a[2];
                        int b[2];
                        a[1] = y - 3;
                        a[0] = st[1] - 3;
                        b[0] = st[1] + 3;
                        b[1] = y + 3;
                        Clamp_564E20(a);
                        Clamp_564E20(b);
                        MAP_5633D0.Set_4736C0(st[1], y, 0xff);
                        MAP_5633D0.Decay_4739A0(a[0], a[1], b[0], b[1], 10);
                    }
                }
                if (mode == 3 || mode == 0)
                    MAP_5633D0.Raise_4737A0(st[1], y, map->rows_8e8c[y][st[1]].f6);
            }
            if (timeGetTime() - start >= budget) {
                st[1]++;
                return 0;
            }
        }
        for (int i = 0; i < count_f78; i++) {
            if (recs_f7c[i].id_0 == -1)
                continue;
            if (recs_f7c[i].kind_a != player_100->f0f0->id_9c)
                continue;
            int a[2];
            int b[2];
            a[0] = recs_f7c[i].x0_5 - 4;
            a[1] = recs_f7c[i].y0_6 - 4;
            Clamp_564E20(a);
            b[0] = recs_f7c[i].x1_7 + 4;
            b[1] = recs_f7c[i].y1_8 + 4;
            Clamp_564E20(b);
            if (mode == 3 || mode == 4)
                MAP_5633D0.FillRectAt_473820(a[0], a[1], b[0], b[1], 1);
            else if (g_game_6645c4->world_41C->world_time_10 - recs_f7c[i].time_10 < 300000)
                MAP_5633D0.Decay_4739A0(a[0], a[1], b[0], b[1], 0x10);
        }
        st[0] = 3;
        if (timeGetTime() - start >= budget)
            return 0;
    }
    if (st[0] == 3) {
        if (mode == 1 || mode == 2 || mode == 11 || mode == 12 || mode == 3 || mode == 4 ||
            mode == 0 || mode == 5 || mode == 6 || mode == 10 || mode == 8 || mode == 9) {
            for (int i = 0; i < list_338.count; i++) {
                Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
                if (!o)
                    continue;
                int cat = Category_564F60(o->type_8->id_10);
                int p[2];
                int q[2];
                Bounds_5676C0(o, cat, mode, p, q);
                if (cat == 9 && mode != 8 && mode != 6) {
                    p[0] -= 3; p[1] -= 3;
                    q[0] += 3; q[1] += 3;
                }
                Clamp_564E20(p);
                Clamp_564E20(q);
                MAP_5633D0.FillRect_473710(p[0], p[1], q[0], q[1], 0xff);
                if (mode == 3 || mode == 12 || mode == 0) {
                    float r;
                    if (cat == 3)
                        r = ((RGE_Action_Object*)o)->F_474800();
                    else
                        r = o->type_8->line_of_sight_2c;
                    if (mode != 3 && mode != 12)
                        r *= 0.5f;
                    if (cat == 9)
                        r *= 0.5f;
                    if (cat != 3 && mode != 12 && r >= 6.0f)
                        r = 6.0f;
                    int d = (int)r;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    if (mode == 0) {
                        if (cat == 3)
                            MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], 10);
                        else
                            MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 10);
                    } else if (mode == 3) {
                        if (cat == 3) {
                            MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 10);
                            float e = r * 0.5f;
                            MAP_5633D0.Decay_4739A0((int)(u[0] + e), (int)(u[1] + e),
                                                    (int)(v[0] - e), (int)(v[1] - e), 10);
                        }
                    } else if (mode == 12) {
                        MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 0x14);
                    } else {
                        MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 10);
                    }
                } else if (mode == 1 || mode == 2 || mode == 11) {
                    float r = o->type_8->line_of_sight_2c;
                    if (r >= 6.0f)
                        r = 6.0f;
                    if (cat == 9)
                        r *= 0.5f;
                    else if (cat == 1 || cat == 2 || cat == 11)
                        r = 5.0f;
                    int d = (int)r;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 10);
                } else if (mode == 9) {
                    float r = o->type_8->line_of_sight_2c;
                    if (r >= 6.0f)
                        r = 6.0f;
                    if (cat == 1 || cat == 2 || cat == 11)
                        r = 5.0f;
                    int d = (int)r;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 10);
                } else if (mode == 5) {
                    float r = o->type_8->line_of_sight_2c;
                    if (r >= 6.0f)
                        r = 6.0f;
                    if (cat == 9)
                        r *= 0.25f;
                    int d = (int)r * 2;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.Decay_4739A0(u[0], u[1], v[0], v[1], 0x3c);
                } else if (mode == 8) {
                    if (cat == 9 || cat == 2 || cat == 8) {
                        float r = o->type_8->line_of_sight_2c;
                        if (r >= 6.0f)
                            r = 6.0f;
                        unsigned char val = 0x3c;
                        switch (cat) {
                        case 9:
                            val = 0xf0;
                            break;
                        case 8:
                            val = 0x3c;
                            break;
                        case 2:
                            val = 0x78;
                            break;
                        }
                        int d = (int)r;
                        int u[2];
                        int v[2];
                        u[0] = p[0] - d;
                        u[1] = p[1] - d;
                        Clamp_564E20(u);
                        v[0] = d + q[0];
                        v[1] = d + q[1];
                        Clamp_564E20(v);
                        MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                        int e = d / 2;
                        u[0] = p[0] - e;
                        u[1] = p[1] - e;
                        Clamp_564E20(u);
                        v[0] = e + q[0];
                        v[1] = e + q[1];
                        Clamp_564E20(v);
                        MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                        d = d / 3;
                        u[0] = p[0] - d;
                        u[1] = p[1] - d;
                        Clamp_564E20(u);
                        v[0] = d + q[0];
                        v[1] = d + q[1];
                        Clamp_564E20(v);
                        MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                    }
                } else if (mode == 6) {
                    float r = o->type_8->line_of_sight_2c;
                    if (r >= 6.0f)
                        r = 6.0f;
                    unsigned char val = 0x3c;
                    switch (cat) {
                    case 9:
                        val = 0xf0;
                        break;
                    case 3:
                    case 12:
                        val = 0xb4;
                        break;
                    case 2:
                    case 8:
                    case 10:
                        val = 0x78;
                        break;
                    }
                    int d = (int)r;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                    int e = d / 2;
                    u[0] = p[0] - e;
                    u[1] = p[1] - e;
                    Clamp_564E20(u);
                    v[0] = e + q[0];
                    v[1] = e + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                    d = d / 3;
                    u[0] = p[0] - d;
                    u[1] = p[1] - d;
                    Clamp_564E20(u);
                    v[0] = d + q[0];
                    v[1] = d + q[1];
                    Clamp_564E20(v);
                    MAP_5633D0.FillRectAt_473820(u[0], u[1], v[0], v[1], val);
                }
            }
        }
        st[0] = 4;
        if (timeGetTime() - start >= budget)
            return 0;
    }
    if (st[0] == 4) {
        for (int i = 0; i < count_2b8; i++) {
            if (recs_2bc[i].id_0 == -1)
                continue;
            Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
            if (!o)
                continue;
            if (o->f48 > 2)
                continue;
            if (!M_5605B0(o))
                continue;
            int ally = player_100->f0f0->Check_1c(Recs_5633D0(this)[i].b_b);
            int cat = Category_564F60(o->type_8->id_10);
            int p[2];
            int q[2];
            Bounds_5676C0(o, cat, -1, p, q);
            if (full) {
                if (!ally) {
                    int d = (int)o->type_8->line_of_sight_2c;
                    int u[2];
                    int v[2];
                    u[0] = p[0] - d - 2;
                    u[1] = p[1] - d - 2;
                    Clamp_564E20(u);
                    v[0] = q[0] + d + 2;
                    v[1] = q[1] + d + 2;
                    Clamp_564E20(v);
                    MAP_5633D0.FillRect_473710(u[0], u[1], v[0], v[1], 0xff);
                    continue;
                }
            } else if (!ally && (cat == 3 || cat == 9 || o->type_8->id_10 == 0x52)) {
                float r = ((RGE_Action_Object*)o)->F_474800();
                p[0] = (int)(p[0] - r + 0.5f);
                p[1] = (int)(p[1] - r + 0.5f);
                q[0] = (int)(q[0] + r + 0.5f);
                q[1] = (int)(q[1] + r + 0.5f);
            }
            MAP_5633D0.FillRect_473710(p[0], p[1], q[0], q[1], 0xff);
        }
        st[0] = 5;
        if (timeGetTime() - start >= budget)
            return 0;
    }
    if (st[0] == 5) {
        if (mode) {
            for (int k = 0; k < 2; k++) {
                if (!slots_f20[k].flag_0)
                    continue;
                for (int j = 0; j < slots_f20[k].count_4; j++) {
                    Entry55FA40* e = &slots_f20[k].entries_28[j];
                    int x = e->x0_18;
                    int x1 = e->x1_20;
                    if (x != x1 && e->y0_1c != e->y1_24) {
                        int y = e->y0_1c;
                        int dx = (x >= x1) ? -1 : 1;
                        int dy = (y >= e->y1_24) ? -1 : 1;
                        x -= dx;
                        y -= dy;
                        int y_s1 = y;
                        int y_s1_s1 = y_s1;
                        while (1) {
                            x += dx;
                            y_s1_s1 += dy;
                            MAP_5633D0.Set_4736C0(x, y_s1_s1, 0xff);
                        if (!(x != e->x1_20)) break;
                        }
                    } else {
                        MAP_5633D0.FillRect_473710(x, e->y0_1c, x1, e->y1_24, 0xff);
                    }
                }
            }
        } else {
            player_100->attrs.Paint_580290(&MAP_5633D0);
        }
        st[0] = 8;
    }
    return 1;
#else
    return 0;
#endif
}

// 0x564E20 — clamp a map point into [0,width) x [0,height); 1 if it moved.
MATCH_FUNC(0x564E20)
int C_cluster_55FA40::Clamp_564E20(int* pt)
{
    int r = 0;
    if (pt[0] < 0) {
        pt[0] = 0;
        r = 1;
    } else if (pt[0] >= width_2ac) {
        pt[0] = width_2ac - 1;
        r = 1;
    }
    if (pt[1] < 0) {
        pt[1] = 0;
        return 1;
    }
    if (pt[1] >= height_2b0) {
        pt[1] = height_2b0 - 1;
        r = 1;
    }
    return r;
}


MATCH_FUNC(0x564E80)
int C_cluster_55FA40::Scale_564E80(int n)
{
    if (n <= 1)
        return 2;
    return n * n;
}

// 0x564EA0 — are a and b neighbours (mode 0: 4-connected, 1: 8-connected)?
MATCH_FUNC(0x564EA0)
int C_cluster_55FA40::Near_564EA0(int* a, int* b, int mode)
{
    int dx = b[0] - a[0];
    int dy = b[1] - a[1];
    int d = dx * dx + dy * dy;
    if (mode == 0) {
        if (d > 1)
            return 0;
    } else if (mode == 1) {
        if (d > 2)
            return 0;
    }
    return 1;
}

// 0x564EF0 — compass direction (0..7) from a to b.
MATCH_FUNC(0x564EF0)
int C_cluster_55FA40::Dir_564EF0(int* a, int* b)
{
    int dx = b[0] - a[0];
    int dy = b[1] - a[1];
    if (dx == 0)
        return dy < 0 ? 1 : 5;
    if (dy == 0)
        return dx < 0 ? 7 : 3;
    if (dx < 0)
        return dy < 0 ? 0 : 6;
    return dy < 0 ? 2 : 4;
}

// 0x564F60 — map a unit class id to a small category index (default 5).
MATCH_FUNC(0x564F60)
int C_cluster_55FA40::Category_564F60(int cls)
{
    switch (cls) {
    case 68:
        return 2;
    case 70:
        return 10;
    case 45:
        return 7;
    case 50:
        return 8;
    case 0x6d:
        return 9;
    case 79: case 234: case 235: case 236:
        return 3;
    case 72: case 117: case 155:
        return 4;
    case 0x114:
        return 6;
    case 84: case 103:
        return 5;
    default:
        return 5;
    case 0x256:
        return 12;
    case 0x248:
        return 1;
    case 0x232:
        return 11;
    }
}

// 0x565100 — set the kind of record (id, b5, b6) in the +0xF18 table: update
// it in place, else take the first free (id -1) entry, else double the table.
MATCH_FUNC(0x565100)
void C_cluster_55FA40::Set_565100(int id, char b5, char b6, char kind)
{
    int i;
    int found = -1;
    for (i = 0; i < count_f14; i++) {
        if (recs_f18[i].id_0 == id && recs_f18[i].b_5 == b5 && recs_f18[i].b_6 == b6) {
            recs_f18[i].kind_4 = kind;
            return;
        }
        if (found == -1 && recs_f18[i].id_0 == -1)
            found = i;
    }
    if (found == -1) {
        Rec8_55FA40* p = (Rec8_55FA40*)sub_5F8F60(count_f14 * 2 * sizeof(Rec8_55FA40));
        if (!p)
            return;
        for (i = 0; i < count_f14; i++) {
            p[i].id_0 = recs_f18[i].id_0;
            p[i].b_5 = recs_f18[i].b_5;
            p[i].b_6 = recs_f18[i].b_6;
            p[i].kind_4 = recs_f18[i].kind_4;
        }
        for (; i < count_f14 * 2; i++) {
            p[i].id_0 = -1;
            p[i].b_5 = 0;
            p[i].b_6 = 0;
            p[i].kind_4 = kind;
        }
        sub_5F90B0(recs_f18);
        recs_f18 = p;
        p[count_f14].id_0 = id;
        recs_f18[count_f14].b_5 = b5;
        recs_f18[count_f14].b_6 = b6;
        recs_f18[count_f14].kind_4 = kind;
        count_f14 *= 2;
    } else {
        recs_f18[found].id_0 = id;
        recs_f18[found].b_5 = b5;
        recs_f18[found].b_6 = b6;
        recs_f18[found].kind_4 = kind;
    }
}

// 0x5652C0 — set the kind of record (id, b5, b6); kind 3 frees the entry.
MATCH_FUNC(0x5652C0)
void C_cluster_55FA40::Update_5652C0(int id, char b5, char b6, char kind)
{
    for (int i = 0; i < count_f14; i++) {
        if (recs_f18[i].id_0 == id && recs_f18[i].b_5 == b5 && recs_f18[i].b_6 == b6) {
            if (kind != 3) {
                recs_f18[i].kind_4 = kind;
                return;
            }
            recs_f18[i].id_0 = -1;
            recs_f18[i].b_5 = 0;
            recs_f18[i].b_6 = 0;
            recs_f18[i].kind_4 = 3;
            return;
        }
    }
}

// 0x565350 — the first kind-0 record for id in the +0xF18 table, or 0.
MATCH_FUNC(0x565350)
Rec8_55FA40* C_cluster_55FA40::Find_565350(int id)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 0)
            return &recs_f18[i];
    return 0;
}

// 0x565390 — is there a kind-2 record for (id, b5, b6) in the +0xF18 table?
MATCH_FUNC(0x565390)
int C_cluster_55FA40::Has_565390(int id, char b5, char b6)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 2 && recs_f18[i].b_5 == b5 &&
            recs_f18[i].b_6 == b6)
            return 1;
    return 0;
}

// 0x5653E0 — is there a kind-1 record for id within r tiles of (x, y)?
MATCH_FUNC(0x5653E0)
int C_cluster_55FA40::Within_5653E0(int id, unsigned char x, unsigned char y, int r)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 1 &&
            (unsigned char)recs_f18[i].b_5 - r <= x && (unsigned char)recs_f18[i].b_5 + r >= x &&
            (unsigned char)recs_f18[i].b_6 - r <= y && (unsigned char)recs_f18[i].b_6 + r >= y)
            return 1;
    return 0;
}

// 0x565470 — add a +0xF7C record for the single tile (x, y).
MATCH_FUNC(0x565470)
int C_cluster_55FA40::AddTile_565470(unsigned char b4, unsigned char x, unsigned char y,
                                    unsigned char player, unsigned char kind, short fc,
                                    unsigned char fe, unsigned int time, int f14)
{
    return Add_5654B0(b4, x, y, x, y, player, kind, fc, fe, time, f14);
}

// 0x5654B0 — count the record in the 4x4 map-sector grid at +0x1084 (own
// kind or own player; the sector is computed from x0+x1 for both axes), then
// store it in a free +0xF7C slot (or the one with the latest +0x10 time).
// Returns the slot or -1.
MATCH_FUNC(0x5654B0)
int C_cluster_55FA40::Add_5654B0(unsigned char b4, unsigned char x0, unsigned char y0,
                                unsigned char x1, unsigned char y1, unsigned char player,
                                unsigned char kind, short fc, unsigned char fe,
                                unsigned int time, int f14)
{
    int w = width_2ac;
    if (w > 0) {
        int h = height_2b0;
        if (h > 0) {
            int s = (x0 + x1) * 4;
            int cx = s / w / 2;
            int cy = s / h / 2;
            if (cx > 4)
                cx = 3;
            if (cy > 4)
                cy = 3;
            int me = player_100->f0f0->id_9c;
            if (kind == me)
                cells_1084[cx][cy].own_4++;
            else if (player == me)
                cells_1084[cx][cy].own_8++;
        }
    }
    int best = -1;
    int i;
    for (i = 0; i < count_f78; i++) {
        if (recs_f7c[i].id_0 == -1) {
            best = i;
            break;
        }
        if (best == -1 || recs_f7c[best].time_10 < recs_f7c[i].time_10)
            best = i;
    }
    if (best != -1) {
        recs_f7c[best].id_0 = i;
        recs_f7c[best].b_4 = b4;
        recs_f7c[best].x0_5 = x0;
        recs_f7c[best].y0_6 = y0;
        recs_f7c[best].x1_7 = x1;
        recs_f7c[best].y1_8 = y1;
        recs_f7c[best].player_9 = player;
        recs_f7c[best].kind_a = kind;
        recs_f7c[best].f_c = fc;
        recs_f7c[best].f_e = fe;
        recs_f7c[best].time_10 = time;
        recs_f7c[best].f14 = f14;
    }
    return best;
}

// 0x565670 — load the learn file (learn\<name><profile>.<player>, or
// learn\default.<player> for a null name): map size, the +0xF7C rectangles
// (0x5654B0) and +0x2BC records (0x55FA40, ids also into +0x2D0), the four
// +0x114C record arrays, then the +0x2E0 and +0x2F0 id lists.
#ifndef MATCHED_NATIVE
extern int __cdecl sub_4BE760(char* path, int mode);
extern char g_6593A0[];   // "learn\\default.%d"
extern char g_659390[];   // "learn\\%s%s.%d"
#endif
MATCH_FUNC(0x565670)
void C_cluster_55FA40::Learn_565670(char* name)
{
#ifndef MATCHED_NATIVE
    if (!name)
        sub_5FCE14(name_f84, g_6593A0, player_100->f0f0->id_9c);
    else {
        RGE_Game_Info* prof = g_game_6645c4->playerProfile_1C;
        sub_5FCE14(name_f84, g_659390, name, prof->Other_464FD0(), player_100->f0f0->id_9c);
    }
    int i;
    int n;
    int m;
    int v;
    int fd = sub_4BE760(name_f84, 0x8000);
    if (fd == -1)
        return;
    sub_4BE980(fd, &width_2ac, 4);
    sub_4BE980(fd, &height_2b0, 4);
    sub_4BE980(fd, &n, 4);
    for (int i0 = 0; i0 < n; i0++) {
        RecF7C_55FA40 r;
        sub_4BE980(fd, &r, 0x18);
        Add_5654B0(r.b_4, r.x0_5, r.y0_6, r.x1_7, r.y1_8, r.player_9, r.kind_a, r.f_c, r.f_e,
                   r.time_10, r.f14);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        Rec55FA40 r;
        sub_4BE980(fd, &r, 0x2c);
        Add_55FA40(r.id_0, r.cls_4, r.f6, r.x_8, r.y_9, r.z_a, r.b_b, r.f_c, r.f10, r.f14, r.f18,
                   r.f1c, r.f20, 0);
        list_2d0.AddInline(r.id_0);
    }
    for (int k = 0; k < 4; k++) {
        sub_4BE980(fd, &caps_116c[k], 4);
        sub_4BE980(fd, &counts_115c[k], 4);
        recs_114c[k] = (Rec18_55FA40*)sub_5F8F60(caps_116c[k] * 0x18);
        sub_4BE980(fd, recs_114c[k], caps_116c[k] * 0x18);
    }
    sub_4BE980(fd, &m, 4);
    for (i = 0; i < m; i++) {
        sub_4BE980(fd, &v, 4);
        list_2e0.AddInline(v);
    }
    sub_4BE980(fd, &m, 4);
    for (i = 0; i < m; i++) {
        sub_4BE980(fd, &v, 4);
        list_2f0.AddInline(v);
    }
    sub_4BE860(fd);
#endif
}

// 0x567A50 — clear the per-player tables and re-add every record not owned by
// `player` (and, unless since == -1, seen at or after `since`).
#include <string.h>
#pragma intrinsic(memset)
MATCH_FUNC(0x567A50)
void C_cluster_55FA40::Rebuild_567A50(int player, unsigned int since)
{
    memset(table_1338, 0, sizeof(table_1338));
    memset(arr_1ff8, 0, sizeof(arr_1ff8));
    memset(arr_2018, 0, sizeof(arr_2018));
    memset(arr_2038, 0, sizeof(arr_2038));
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].id_0 != -1 && recs_2bc[i].b_b != player &&
            (since == (unsigned int)-1 || recs_2bc[i].time_24 >= since))
            Add_567980(recs_2bc[i].id_0);
    }
}
#pragma function(memset)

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

MATCH_FUNC(0x565B70)
void C_cluster_55FA40::SetInt_565B70(int v)
{
    this->f80 = v;
}

MATCH_FUNC(0x565B80)
int C_cluster_55FA40::Target_565B80(int id, int* out)
{
#ifndef MATCHED_NATIVE
    Unit565B80* u = (Unit565B80*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (id) {
        char zone = u->Zone_52BEA0();
        Rec55FA40* best = 0;
        int bestd = -1;
        for (int i = 0; i < count_2b8; i++) {
            if (recs_2bc[i].id_0 == -1)
                continue;
            if (recs_2bc[i].b_b == player_100->f0f0->id_9c)
                continue;
            if (!recs_2bc[i].b_b)
                continue;
            if (IsSet_55EAD0(recs_2bc[i].x_8, recs_2bc[i].y_9) == 1)
                continue;
            if (u->ZoneAt_52BDB0(recs_2bc[i].x_8, recs_2bc[i].y_9) != zone)
                continue;
            int d = (int)u->Dist_52B510(recs_2bc[i].x_8, recs_2bc[i].y_9, recs_2bc[i].z_a);
            if (!best || bestd > d) {
                best = &recs_2bc[i];
                bestd = d;
            }
        }
        if (best) {
            out[0] = best->x_8;
            out[1] = best->y_9;
            Point3i p;
            p.x = out[0];
            p.y = out[1];
            p.z = (int)u->z_40;
            int tmp;
            if (!u->Test_1C0(p, u->type_8->line_of_sight_2c - 1.0f, -1, &tmp, -1, -1, 0))
                grid_300.Set_4736C0(out[0], out[1], 1);
            else {
                grid_300.Set_4736C0(out[0], out[1], 0);
                return 1;
            }
        }
    }
    return 0;
#else
    return 0;
#endif
}

// 0x565D70 — count +0x2BC records of `player` (-1: any player 0x18 accepts)
// within r tiles of (x, y).
MATCH_FUNC(0x565D70)
int C_cluster_55FA40::CountNear_565D70(int player, int x, int y, int r)
{
    int r2 = r * r;
    int n = 0;
    for (int i = 0; i < count_2b8; i++) {
        if (player != -1) {
            if (recs_2bc[i].b_b != player)
                continue;
        } else if (!player_100->f0f0->Check_18(recs_2bc[i].b_b))
            continue;
        int dx = recs_2bc[i].x_8 - x;
        int dy = recs_2bc[i].y_9 - y;
        if (dy * dy + dx * dx <= r2)
            n++;
    }
    return n;
}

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
// WIP: instruction stream matches modulo frame offsets (one rnd/P store pair
// scheduled before `mov eax,[ecx]`); the original frame is 0x14 bigger: it puts
// no local in a dead param home, ours puts zu/zt/tt/i/a in the x/y/id/unit/
// target homes. Tried C89 top declarations, block-scoped arrays, a by-value
// point param; W9 pad scan 0..63: flat (not symbol-sensitive).
WIP_FUNC(0x565E30)
int C_cluster_55FA40::Land_565E30(int x, int y, int* out, int id, int r, int unit, int target)
{
#ifndef MATCHED_NATIVE
    char zu;
    char zt;
    int m1;
    int m2;
    int best;
    VisGrid* vis;
    Map565E30* map;
    unsigned char tt;
    int ok;
    unsigned char k;
    int d;
    int rnd;
    int pen;
    int pen1;
    int pen2;
    int score;
    int i;
    int j;
    int a;
    int b;
    int p[2];
    int lo[2];
    int hi[2];
    int c[2];
    int q0[2];
    int q1[2];
    int P[2];
    int res;
    Rec55FA40* rec;
    Unit565E30* t;
    Unit565E30* u;
    rec = Find_55F970(id);
    if (!rec)
        goto fail;
    t = (Unit565E30*)((C_vt61D5A8*)player_100)->Get_410F20(target);
    if (!t)
        goto fail;
    u = (Unit565E30*)((C_vt61D5A8*)player_100)->Get_410F20(unit);
    if (!u)
        goto fail;
    p[0] = x;
    p[1] = y;
    u->Spot_52BFB0(x, y, p, 2, 0, 4);
    zu = u->ZoneAt_52BDB0(p[0], p[1]);
    zt = t->Zone_52BEA0();
    m1 = Paint_5662B0(rec->b_b, rec->x_8, rec->y_9);
    m2 = Paint_5663C0(rec->b_b, rec->x_8, rec->y_9);
    lo[0] = rec->x_8 - r;
    lo[1] = rec->y_9 - r;
    Clamp_564E20(lo);
    hi[0] = rec->x_8 + r;
    hi[1] = rec->y_9 + r;
    Clamp_564E20(hi);
    c[0] = rec->x_8;
    c[1] = rec->y_9;
    Clamp_564E20(c);
    best = -1;
    vis = player_100->f0f0->map_88;
    map = (Map565E30*)(World55FA40*)player_100->ctx_5278->world_8c->map_34;
    for (i = lo[0]; i <= hi[0]; i++) {
        for (j = lo[1]; j <= hi[1]; j++) {
            tt = map->rows_8e8c[j][i].terrain_5;
            if (!vis->Get_5DDB50(i, j))
                continue;
            if (tt != 2)
                continue;
            if (u->ZoneAt_52BDB0(i, j) != zu)
                continue;
            if (t->ZoneAt_52BDB0(i, j) != zt)
                continue;
            q0[0] = i - 2;
            q0[1] = j - 2;
            Clamp_564E20(q0);
            q1[0] = i + 2;
            q1[1] = j + 2;
            Clamp_564E20(q1);
            ok = 1;
            for (a = q0[0]; a <= q1[0] && ok; a++) {
                for (b = q0[1]; b <= q1[1] && ok; b++) {
                    k = map->rows_8e8c[b][a].terrain_5;
                    if (k != 1 && k != 0x16 && k != 0x17 && !u->CanStand_134((float)a, (float)b))
                        ok = 0;
                }
            }
            if (!ok)
                continue;
            d = (int)sqrt((double)((rec->x_8 - i) * (rec->x_8 - i) + (rec->y_9 - j) * (rec->y_9 - j)));
            rnd = sub_5FCA45() % (r * 3);
            P[0] = i;
            P[1] = j;
            pen = u->Path_1D8(P, c, 1.0f, &res, 1) == 1 ? r : 0;
            pen1 = m1 > 0 ? -(((Grid55FA40*)&g_7519C8)->Get_473690(i, j) * r / m1) : 0;
            pen2 = m2 > 0 ? -(((Grid55FA40*)&g_7519A0)->Get_473690(i, j) * r / m2) : 0;
            score = pen2 + pen1 + pen + rnd + d;
            if (best == -1 || best < score) {
                best = score;
                out[0] = i;
                out[1] = j;
            }
        }
    }
    if (best != -1)
        return 1;
fail:
    return 0;
#else
    return 0;
#endif
}

// 0x5662B0 — paint the footprints of `player`'s recorded objects into the
// global byte grid 0x7519C8 (origin x0, y0); returns the grid maximum.
MATCH_FUNC(0x5662B0)
int C_cluster_55FA40::Paint_5662B0(int player, int x0, int y0)
{
#ifndef MATCHED_NATIVE
    C_vt620BF8* g = (C_vt620BF8*)&g_7519C8;
    g->Fill_473500(0);
    g->SetOrigin_41ADB0(x0, y0);
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].b_b != player)
            continue;
        Unit55F9B0* o = (Unit55F9B0*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        int r = (int)o->type_8->line_of_sight_2c;
        int x = (int)o->x_38;
        int x1 = x - r;
        int x2 = x + r;
        int y = (int)o->y_3c;
        int y1 = y - r;
        int y2 = y + r;
        g->FillRectAt_473820(x1, y1, x2, y2, o->V124() > 0.0f ? 5 : 1);
    }
    return g->Max_473AB0();
#else
    return 0;
#endif
}

// 0x5663C0 — paint the kind-`kind` +0xF7C rectangles of this AI's player into
// the global byte grid 0x7519A0 (origin x0, y0); returns the grid maximum.
MATCH_FUNC(0x5663C0)
int C_cluster_55FA40::Paint_5663C0(int kind, int x0, int y0)
{
#ifndef MATCHED_NATIVE
    C_vt620BF8* g = (C_vt620BF8*)&g_7519A0;
    g->Fill_473500(0);
    g->SetOrigin_41ADB0(x0, y0);
    for (int i = 0; i < count_f78; i++) {
        if (recs_f7c[i].kind_a == kind && recs_f7c[i].player_9 == player_100->f0f0->id_9c)
            g->FillRectAt_473820(recs_f7c[i].x0_5, recs_f7c[i].y0_6, recs_f7c[i].x1_7, recs_f7c[i].y1_8, 1);
    }
    return g->Max_473AB0();
#else
    return 0;
#endif
}

// 0x566470 — append v to id array k (reallocating it one larger).
MATCH_FUNC(0x566470)
void C_cluster_55FA40::Append_566470(int k, int v)
{
    int* p = (int*)sub_5F8F60(counts_1148[k] * 4 + 4);
    int i;
    for (i = 0; i < counts_1148[k]; i++)
        p[i] = lists_1144[k][i];
    p[i] = v;
    if (lists_1144[k])
        sub_5F90B0(lists_1144[k]);
    lists_1144[k] = p;
    counts_1148[k]++;
}

// 0x566500 — record a building of a tracked class (k: 0 other, 1 class 0xF,
// 2 class 8, 3 class 0x20) in the +0x114C arrays (grown x2, from 100) with
// its tile, the distance/id of the nearest usable drop site (0x566A50) and
// the per-class best; a new record also flags +0x1324..+0x132C when it is
// near the town center (sn[0x56]/sn[0x57]).
// WIP: only the found-record path: orig keeps (int)d in edi and turns i into
// i*24 in ebp; ours puts i*24 in edi and spills (int)d. Tried shared d/id/di
// locals, di + di, inline Upd/Best helpers.
// W9: ralog: the i*24 temp (prio 78) takes edi before i (53, ebp) and di
// spills; a `goto found` tail after the switch (54, frame -4); pad scan: flat.
// close2: Rule 1 split of the found-path `||` best update (32: no cross-jump
// back because of the return), split in the new path (12), di + di, one i for
// the copy loops and the search loop: no hit. The found-path di is a split
// piece (prio 28) vs the i*24 temp (78) and i (53).
WIP_FUNC(0x566500)
int C_cluster_55FA40::RecordBuilding_566500(Obj55FA40* o)
{
#ifndef MATCHED_NATIVE
    int k;
    short cls = o->type_8->cls_16;
    if (cls == 0xf)
        k = 1;
    else if (cls == 8)
        k = 2;
    else
        k = (cls == 0x20) ? 3 : 0;
    if (counts_115c[k] == caps_116c[k] || !recs_114c[k]) {
        int nc;
        if (!caps_116c[k])
            nc = 100;
        else
            nc = caps_116c[k] * 2;
        Rec18_55FA40* p = (Rec18_55FA40*)sub_5F8F60(nc * sizeof(Rec18_55FA40));
        if (!p)
            return 0;
        int j = 0;
        for (; recs_114c[k] && j < caps_116c[k]; j++) {
            p[j].id_0 = recs_114c[k][j].id_0;
            p[j].x_4 = recs_114c[k][j].x_4;
            p[j].y_5 = recs_114c[k][j].y_5;
            p[j].b_6 = recs_114c[k][j].b_6;
            p[j].f8 = recs_114c[k][j].f8;
            p[j].b_c = recs_114c[k][j].b_c;
            p[j].b_d = recs_114c[k][j].b_d;
            p[j].f_e = recs_114c[k][j].f_e;
            p[j].kind_f = recs_114c[k][j].kind_f;
            p[j].id_10 = recs_114c[k][j].id_10;
            p[j].f14 = recs_114c[k][j].f14;
        }
        for (; j < nc; j++) {
            p[j].id_0 = -1;
            p[j].x_4 = 0;
            p[j].y_5 = 0;
            p[j].b_6 = 0;
            p[j].f8 = 0xff;
            p[j].b_c = 0;
            p[j].b_d = 0;
            p[j].f_e = 0xff;
            p[j].kind_f = 0xff;
            p[j].id_10 = -1;
            p[j].f14 = -1;
        }
        if (recs_114c[k])
            sub_5F90B0(recs_114c[k]);
        recs_114c[k] = p;
        caps_116c[k] = nc;
    }
    int i;
    for (i = 0; i < counts_115c[k]; i++) {
        if (recs_114c[k][i].id_0 == o->id_4) {
            int id = -1;
            float d = Nearest_566A50(o, 1, &id);
            if (d > 255.0f)
                d = 255.0f;
            int di = (int)d;
            recs_114c[k][i].f8 = di * 2;
            recs_114c[k][i].id_10 = id;
            recs_114c[k][i].f_e = (unsigned char)(int)d;
            if (di < best_11bc[k] || best_11bc[k] == -1) {
                best_11bc[k] = di;
                ids_11cc[k] = recs_114c[k][i].id_0;
            }
            return 1;
        }
    }
    recs_114c[k][counts_115c[k]].id_0 = o->id_4;
    recs_114c[k][counts_115c[k]].x_4 = (unsigned char)(int)o->x_38;
    recs_114c[k][counts_115c[k]].y_5 = (unsigned char)(int)o->y_3c;
    recs_114c[k][counts_115c[k]].b_6 = 0;
    recs_114c[k][counts_115c[k]].b_c = 0;
    recs_114c[k][counts_115c[k]].b_d = 0;
    recs_114c[k][counts_115c[k]].kind_f = (unsigned char)k;
    int id = -1;
    float d = Nearest_566A50(o, 1, &id);
    if (d > 255.0f)
        d = 255.0f;
    recs_114c[k][counts_115c[k]].f_e = (unsigned char)(int)d;
    recs_114c[k][counts_115c[k]].id_10 = id;
    int di = (int)d;
    recs_114c[k][counts_115c[k]].f8 = di * 2;
    recs_114c[k][counts_115c[k]].f14 = -1;
    if (di < best_11bc[k] || best_11bc[k] == -1) {
        best_11bc[k] = di;
        ids_11cc[k] = recs_114c[k][counts_115c[k]].id_0;
    }
    counts_115c[k]++;
    Unit55FA40* tc = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    switch (k) {
    case 3:
        if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x56))
            flag_1328 = 1;
        break;
    case 2:
        if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x56))
            flag_132c = 1;
        break;
    case 0:
        if (o->type_8->cls_16 == 7) {
            if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x57))
                flag_1324 = 1;
        }
        break;
    }
#endif
    return 1;
}

// 0x566A50 — distance to the nearest listed (+0x338) building that o's unit
// class can use (by building class; walls 0x6D only if walls) in o's map zone;
// its id goes to *id (-1 if none).
#ifndef MATCHED_NATIVE
inline World55FA40* World_566A50() { return (World55FA40*)g_game_6645c4->world_41C; }
#endif
MATCH_FUNC(0x566A50)
float C_cluster_55FA40::Nearest_566A50(Obj55FA40* o, int walls, int* id)
{
#ifndef MATCHED_NATIVE
    float best = 3.4028235e38f;
    *id = -1;
    char zone = o->Zone_52BEA0();
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* t = World_566A50()->Find_5EA420(list_338.Ref(i));
        if (!t)
            continue;
        int type = t->type_8->id_10;
        if (type == 0x6d && !walls)
            continue;
        short cls = o->type_8->cls_16;
        switch (cls) {
        case 7: case 9: case 10: case 33: case 49: case 58:
            if (type != 0x44 && type != 0x6d)
                continue;
            break;
        case 5: case 31:
            if (type != 0x2d)
                continue;
            break;
        case 15:
            if (type != 0x232 && type != 0x6d)
                continue;
            break;
        case 8: case 32:
            if (type != 0x248 && type != 0x6d)
                continue;
            break;
        default:
            continue;
        }
        if (cls != 0x21 && o->ZoneAt_52BDB0((int)t->x_38, (int)t->y_3c) != zone)
            continue;
        float dx = t->x_38 - o->x_38;
        float dy = t->y_3c - o->y_3c;
        float d = dx * dx + dy * dy;
        if (d < best) {
            best = d;
            *id = t->id_4;
        }
    }
    return (float)sqrt(best);
#else
    return 0;
#endif
}

// 0x566C80 — the nearest listed (+0x338) building in u's map zone whose class
// suits u's +0x4C kind (0/15-17: 0x44, 1: 0x232, 2/3: 0x248; walls 0x6D always).
MATCH_FUNC(0x566C80)
Obj55FA40* C_cluster_55FA40::Nearest_566C80(Obj55FA40* u)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* best = 0;
    float bestd = 1000.0f;
    char zone = u->Zone_52BEA0();
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (!o)
            continue;
        if (u->ZoneAt_52BDB0((int)o->x_38, (int)o->y_3c) != zone)
            continue;
        int type = o->type_8->id_10;
        switch (u->f4c) {
        case 0: case 15: case 16: case 17:
            if (type != 0x44 && type != 0x6d)
                continue;
            break;
        case 1:
            if (type != 0x232 && type != 0x6d)
                continue;
            break;
        case 2: case 3:
            if (type != 0x248 && type != 0x6d)
                continue;
            break;
        case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        default:
            continue;
        }
        float dx = o->x_38 - u->x_38;
        float dy = o->y_3c - u->y_3c;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (!best || d < bestd) {
            bestd = d;
            best = o;
        }
    }
    return best;
#else
    return 0;
#endif
}

// 0x566E60 — per-class nearest-target refresh: reset the class k best/id
// slots, walk the +0x114C record array (0x18 stride) for active entries with
// an object whose self-class the nearest-building search can use, clamp the
// distance at 255.0, store the doubled truncated value at +8 and the truncated
// distance/id at +0xE/+0x10, keep the smallest distance/id, and mark the best
// slot -1 when nothing qualified.
// Every access indexes recs_114c[k][i] directly (the original re-reads the
// array pointer after each store); a record pointer local gave a frame.
MATCH_FUNC(0x566E60)
void C_cluster_55FA40::RefreshNearest_566E60(int k)
{
    best_11bc[k] = 0x7fffffff;
    ids_11cc[k] = -1;
    for (int i = 0; i < counts_115c[k]; i++)
    {
        if (recs_114c[k][i].b_d == 1)
            continue;
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(recs_114c[k][i].id_0);
        if (!o)
            continue;
        int id = -1;
        float d = Nearest_566A50(o, 1, &id);
        if (d > 255.0f)
            d = 255.0f;
        recs_114c[k][i].f8 = (int)d * 2;
        recs_114c[k][i].f_e = (unsigned char)d;
        recs_114c[k][i].id_10 = id;
        if (recs_114c[k][i].f_e < best_11bc[k])
        {
            best_11bc[k] = recs_114c[k][i].f_e;
            ids_11cc[k] = recs_114c[k][i].id_0;
        }
    }
    if (best_11bc[k] == 0x7fffffff)
        best_11bc[k] = -1;
}

// 0x566F80 — recompute the best (smallest f_e) unflagged record of class k.
MATCH_FUNC(0x566F80)
void C_cluster_55FA40::Best_566F80(int k)
{
    best_11bc[k] = 0x7fffffff;
    ids_11cc[k] = -1;
    for (int i = 0; i < counts_115c[k]; i++) {
        if (recs_114c[k][i].b_d != 1 && recs_114c[k][i].f_e < best_11bc[k]) {
            best_11bc[k] = recs_114c[k][i].f_e;
            ids_11cc[k] = recs_114c[k][i].id_0;
        }
    }
    if (best_11bc[k] == 0x7fffffff)
        best_11bc[k] = -1;
}

// 0x567020 — set b_c of record id in class k's array; 1 if found.
MATCH_FUNC(0x567020)
int C_cluster_55FA40::Mark_567020(int k, int id, char v)
{
    for (int i = 0; i < counts_115c[k]; i++)
        if (recs_114c[k][i].id_0 == id) {
            recs_114c[k][i].b_c = v;
            return 1;
        }
    return 0;
}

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
MATCH_FUNC(0x567070)
void C_cluster_55FA40::Collect_567070(float x, float z, float y, List55FA40* out)
{
#ifndef MATCHED_NATIVE
    out->count = 0;
    for (int i = 0; i < count_2b8; i++) {
        if (!player_100->f0f0->Check_18(recs_2bc[i].b_b))
            continue;
        Unit567070* o = (Unit567070*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        if (o->state_48 > 2)
            continue;
        if (o->hp_30 < 1e-7f)
            continue;
        float d = o->Dist_52B510(x, y, 0);
        if (o->Range_128() < d)
            continue;
        out->AddInline(o->id_4);
    }
#endif
}

// 0x5671F0 — for unit id: the class-0x2A record (refreshing its tile) whose
// object is idle, accepted by the player's +0x88 map test, in the unit's map
// zone and not excluded by 0x583670, with the smallest distance * (crowding+1).
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"   // folded: Owner5278_568DA0, Player563200, Player5671F0
#include "sim/C_vt629C5C.hpp"
#endif
MATCH_FUNC(0x5671F0)
Rec55FA40* C_cluster_55FA40::Pick_5671F0(int id)
{
#ifndef MATCHED_NATIVE
    RGE_Static_Object* t = ((RGE_Player*)player_100->f0f0)->world_8c->GetObject_5EA420(id);
    if (!t)
        return 0;
    Rec55FA40* best = 0;
    int bestd = -1;
    VisGrid* map = ((VisGrid*)((RGE_Player*)player_100->f0f0)->visible_88);
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].f6 != 0x2a)
            continue;
        RGE_Static_Object* o = ((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        if (o->object_state_48 > 2)
            continue;
        int x = (int)o->world_x_38;
        int y = (int)o->world_y_3c;
        if (!map->Get_5DDB50(x, y))
            continue;
        if (((int)o->inside_obj_20))
            continue;
        recs_2bc[i].x_8 = (unsigned char)(int)o->world_x_38;
        recs_2bc[i].y_9 = (unsigned char)(int)o->world_y_3c;
        recs_2bc[i].z_a = (unsigned char)(int)o->world_z_40;
        int n = CountNear_565D70(-1, x, y, 5) + 1;
        int d = (int)t->Dist_52B460(o) * n;
        if (best && d >= bestd)
            continue;
        char zone = t->Sound_52BEA0();
        if (zone != t->Sound_52BDB0((int)o->world_x_38, (int)o->world_y_3c))
            continue;
        if (((TribeTacticalAIModule*)&player_100->attrs)->Contains_583670(o->id_04))
            continue;
        best = &recs_2bc[i];
        bestd = d;
    }
    return best;
#else
    return 0;
#endif
}

// 0x5673D0 — class 3 or 2 when its best distance exceeds AI setting 0xA6/0xA5, else -1.
MATCH_FUNC(0x5673D0)
int C_cluster_55FA40::Pick_5673D0()
{
    if (best_11bc[3] != -1 && best_11bc[3] > player_100->attrs.Get_579640(0xa6))
        return 3;
    if (best_11bc[2] != -1 && best_11bc[2] > player_100->attrs.Get_579640(0xa5))
        return 2;
    return -1;
}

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
MATCH_FUNC(0x567440)
void C_cluster_55FA40::Scan_567440()
{
    Map567440* map = (Map567440*)player_100->f0f0->world_8c->map_34;
    for (int x = 0; x < width_2ac; x++) {
        for (int y = 0; y < height_2b0; y++) {
            int terrain = map->rows_8e8c[y][x].terrain_5;
            if (width_2ac != -1)
                cells_1084[x * 4 / width_2ac][y * 4 / height_2b0].f0++;
            grid_300.Set_4736C0(x, y, 0);
            Tile567440* t = &map->rows_8e8c[y][x];
            int n = 0;
            for (int i = 0; i < t->count_d; i++) {
                Obj55FA40* o = t->objs_14[i];
                int type = o->type_8->cls_16;
                if (IsType_5603F0(type) == 1)
                    NoteObject_55FF90(o, 0);
                if (type == 0xf)
                    n++;
            }
            if (n > 0 && (terrain == 10 || terrain == 0x13 || terrain == 0xd || terrain == 0x14))
                f11dc++;
        }
    }
}

// 0x5675E0 — map the object's unit class (+0x16) to an AI group index.
MATCH_FUNC(0x5675E0)
int C_cluster_55FA40::Group_5675E0(Obj55FA40* o)
{
    int c = o->type_8->cls_16;
    if (c == 0x12 || c == 0x2b)
        return 5;
    if (c == 0x1c || c == 0x2e)
        return 3;
    if (c == 0xd || c == 0x36 || c == 0x37)
        return 4;
    if (c == 0xc || c == 0x39)
        return 2;
    if (c == 0x23 || c == 0x2f)
        return 7;
    if (c == 0x32)
        return 0;
    if (c == 6 || c == 0x2d || c == 0x38)
        return 1;
    if (c == 0 || c == 0x24 || c == 0x17 || c == 0x1a || c == 0x2c)
        return 6;
    if (c == 0x16 || c == 0x35)
        return 8;
    return -1;
}

MATCH_FUNC(0x5676C0)
void C_cluster_55FA40::Bounds_5676C0(Obj55FA40* o, int a2, int a3, int* lo, int* hi)
{
    float rad = o->type_8->radius_x_34;
    int r = (int)rad;
    if (rad != (float)r) {
        lo[0] = (int)o->x_38 - r;
        lo[1] = (int)o->y_3c - r;
        hi[0] = (int)o->x_38 + r;
        hi[1] = (int)o->y_3c + r;
    } else {
        lo[0] = (int)o->x_38 - r;
        lo[1] = (int)o->y_3c - r;
        hi[0] = (int)o->x_38 + r - 1;
        hi[1] = (int)o->y_3c + r - 1;
    }
}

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
MATCH_FUNC(0x5677B0)
void C_cluster_55FA40::Hit_5677B0(int id, int other)
{
#ifndef MATCHED_NATIVE
    if (id < 0)
        return;
    Obj5677B0* o = ((Obj5677B0*)W5677B0()->GetObject_5EA420(id));
    if (!o)
        return;
    if (!o->Act_52BDA0())
        return;
    Obj5677B0* t = ((Obj5677B0*)W5677B0()->GetObject_5EA420(other));
    if (o->Act_52BDA0()->Type_5BF820() == 0x25a && t && t->info_c->player_id) {
        Obj5677B0* u = (Obj5677B0*)player_100->f0f0->world_8c->Find_5EA420(o->Act_52BDA0()->Target_412C00());
        if (u && u->state_48 == 0 && u->type_8->id_10 != 0x114 && u->type_8->cls_16 != 0x1b
            && u->type_8->cls_16 != 0x27)
            ((Sim5677B0*)W5677B0()->sim_68)->Note_58E080(u);
    }
    int x = (int)o->x_38;
    int y = (int)o->y_3c;
    if (!t || (t->type_8->cls_16 != 0x34 && t->type_8->id_10 != 0x52 && t->type_8->id_10 != 0x6d)) {
        Unit55FA40* w = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
        if (w && w->Dist_52B460((Obj55FA40*)o) <= 10.0f)
            return;
    }
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < counts_115c[k]; i++) {
            int dx = x - recs_114c[k][i].x_4;
            int dy = y - recs_114c[k][i].y_5;
            if (dy * dy + dx * dx <= 36)
                recs_114c[k][i].f14 = W5677B0()->world_time_10;
        }
    }
#endif
}

// 0x567980 — count one object into the per-player tables (by class column)
// and the three per-player totals.
int __cdecl sub_55A680(short a, short b);
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
inline RGE_Game_World* World_567BF0() { return g_game_6645c4->world_41C; }
#endif
MATCH_FUNC(0x567770)
void C_cluster_55FA40::Set_567770(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)(this->a130c + index) = value;
}

MATCH_FUNC(0x567790)
void C_cluster_55FA40::Set_567790(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)(this->a1315 + index) = value;
}

MATCH_FUNC(0x567980)
void C_cluster_55FA40::Add_567980(int id)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(id);
    if (!o)
        return;
    int col = sub_55A680(o->type_8->id_10, o->type_8->cls_16);
    if (col < 0)
        return;
    Bump_567AE0(o->info_c->player_id, col, 1);
    if (M_5605B0(o)) {
        arr_2018[o->info_c->player_id - 1]++;
        if (M_560680(o))
            return;
        if (M_560660(o))
            return;
        arr_1ff8[o->info_c->player_id - 1]++;
    } else {
        arr_2038[o->info_c->player_id - 1]++;
    }
#endif
}

// 0x567AE0 — increment (inc != 0) or decrement a per-player table cell.
MATCH_FUNC(0x567AE0)
void C_cluster_55FA40::Bump_567AE0(int player, int col, char inc)
{
    if (player >= 1 && player <= 8 && col >= 0) {
        if (inc)
            table_1338[player - 1][col]++;
        else
            table_1338[player - 1][col]--;
    }
}

// 0x567B50 — per-player table lookup (player 1..8, column 0..0x66), -1 if out of range.
MATCH_FUNC(0x567B50)
int C_cluster_55FA40::Get_567B50(int player, int col)
{
    if (player >= 1 && player <= 8 && col >= 0 && col <= 0x66)
        return table_1338[player - 1][col];
    return -1;
}

// 0x567B90 — 0x567B50 with the column mapped from a unit class by 0x55A680.
MATCH_FUNC(0x567B90)
int C_cluster_55FA40::Get_567B90(int player, int cls)
{
    return Get_567B50(player, sub_55A680(cls, -1));
}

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
MATCH_FUNC(0x567BC0)
int S567BC0::Get_567BC0(int index)
{
    return *(int*)((char*)this + 0x1ff4 + index * 4);
}

MATCH_FUNC(0x567BD0)
int S567BD0::Get_567BD0(int index)
{
    return *(int*)((char*)this + 0x2014 + index * 4);
}

MATCH_FUNC(0x567BE0)
int C_cluster_55FA40::Get_567BE0(int index)
{
    return *(int*)((char*)this + 0x2034 + index * 4);
}

MATCH_FUNC(0x567BF0)
float C_cluster_55FA40::Explored_567BF0()
{
#ifndef MATCHED_NATIVE
    int w = ((Map567BF0*)World_567BF0()->map_34)->W_47D9F0();
    int h = ((Map567BF0*)World_567BF0()->map_34)->H_47DA00();
    int n = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int v = grid_300.Get_473690(x, y);
            if (v == 0xff || v == 2)
                n++;
        }
    return (float)n / (w * h);
#else
    return 0.0f;
#endif
}

// 0x567C90 — raise the three "target in range" flags: any live, unclaimed
// record object of list 0 (type class 7) / 2 / 3 within attr 0x57/0x56 of the
// player's 0x6D unit (or any, when that unit is gone).
MATCH_FUNC(0x567C90)
void C_cluster_55FA40::Check_567C90()
{
#ifndef MATCHED_NATIVE
    Unit55FA40* u = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!flag_1324) {
        for (int i = 0; i < counts_115c[0]; i++) {
            if (recs_114c[0][i].b_d != 1 && recs_114c[0][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[0][i].id_0);
                if (o && o->type_8->cls_16 == 7) {
                    if (!u) {
                        flag_1324 = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x57) > d) {
                        flag_1324 = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!flag_132c) {
        for (int i = 0; i < counts_115c[2]; i++) {
            if (recs_114c[2][i].b_d != 1 && recs_114c[2][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[2][i].id_0);
                if (o) {
                    if (!u) {
                        flag_132c = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x56) > d) {
                        flag_132c = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!flag_1328) {
        for (int i = 0; i < counts_115c[3]; i++) {
            if (recs_114c[3][i].b_d != 1 && recs_114c[3][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[3][i].id_0);
                if (o) {
                    if (!u) {
                        flag_1328 = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x56) > d) {
                        flag_1328 = 1;
                        break;
                    }
                }
            }
        }
    }
#endif
}

// 0x567FC0 — List55FA40: is v in the list? (by reference)
// 0x567EB0 — mark every tile of object id's map zone as 2 in the +0x300
// grid, skipping 0xFF cells and terrain 0xF (0x5DDB50).
#ifndef MATCHED_NATIVE
class Map567EB0 { public: int Width_47D9F0(); int Height_47DA00(); };
struct W567EB0 { char pad_00[0x34]; Map567EB0* map_34; };
inline W567EB0* W_567EB0() { return (W567EB0*)g_game_6645c4->world_41C; }
#endif
// The world getter returns a view with a typed map_34 and the body spells
// `W_567EB0()->map_34->Width()` (a map getter put the chain in other regs).
MATCH_FUNC(0x567EB0)
void C_cluster_55FA40::MarkZone_567EB0(int id)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* o = player_100->f0f0->world_8c->Find_5EA420(id);
    if (!o)
        return;
    char zone = o->Zone_52BEA0();
    VisGrid* map = player_100->f0f0->map_88;
    for (int x = 0; x < W_567EB0()->map_34->Width_47D9F0(); x++) {
        for (int y = 0; y < W_567EB0()->map_34->Height_47DA00(); y++) {
            if (o->ZoneAt_52BDB0(x, y) == zone && grid_300.Get_473690(x, y) != 0xff
                && map->Get_5DDB50(x, y) != 0xf)
                grid_300.Set_4736C0(x, y, 2);
        }
    }
#endif
}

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
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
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
#ifndef MATCHED_NATIVE
#pragma function(memset)
#endif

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

// 0x569C40 — free the static id list at 0x751A18 (atexit cleanup).
extern List55FA40 g_751a18;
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

// 0x569C70 — empty static helper of this TU (bare ret, no code/data refs;
// follows the 0x569C40 static-table cleanup).
MATCH_FUNC(0x569C70)
void M_569C70()
{
}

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
extern "C" long __cdecl _ftol(float);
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

// 0x56F940 — List55FA40: element i, growing the storage to fit it.
MATCH_FUNC(0x56F940)
int* List55FA40::At_56F940(int i)
{
    if (i > cap - 1)
        Grow(i + 1);
    return &data[i];
}
