// tribestrategyaimodule.cpp: TU234 of the original link order (0x56DEA0-0x56F9C0), medium confidence; name: inferred: core vt:0x629B74 TribeStrategyAIModule.
// Classes: vt:0x629B74; TribeStrategyAIModule
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_55FA40.cpp, Source/sim/C_vt629B74.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt629B74.cpp
// TribeStrategyAIModule — "Strategy AI" module (0x56DEA0..0x56F470).
#include "C_vt629B74.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

extern int g_75fad4;              // the script being loaded is "RandomGame"
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern void* __cdecl sub_5FCE01(char* name, char* mode);           // fopen
extern int __cdecl sub_5FCD00(void* f);                            // fclose
typedef int (__cdecl *Sprintf3_629B74)(char*, char*, char*);
typedef int (__cdecl *Sprintf4_629B74)(char*, char*, char*, char*);

extern void __cdecl sub_5F90B0(void* p);

// 0x56DEA0 — vtable-0x629B74 constructor: base 0x411980 (a1, a2), then the
// AI module defaults: owning AI 0 / level -1, the four -1 ids and two -1
// amounts, zero change counter, the three empty 0x10-byte strategic-number
// lists, the 0x368 strategic-number table ctor (0x56C630), the three -1 float
// triples, vtable store, two empty name/script strings ("" = 0x662be0), then
// zeroed shorts/ints at +0x734..+0x73C. Returns this.
//
// The EH frame has no state stores: the unwind map holds only the base dtor
// and the first two lists (states 0..2), i.e. the front end opened states for
// a dead call in each list's inline ctor that the optimizer then dropped, and
// the 0x56C630 member ctor is nothrow. Guest-only (base/member ctors carry no
// address in their names).
extern char g_662be0[];   // the shared empty string
#ifndef MATCHED_NATIVE
class B56DEA0 {                  // 0x61D6C8 base module: ctor 0x411980, dtor 0x4119D0
public:
    B56DEA0(int a, int id);
    ~B56DEA0();
    void* vtbl_00;
    char pad_04[0xf0 - 4];
};
struct I4_56DEA0 { int v[4]; I4_56DEA0() { v[0] = -1; v[1] = -1; v[2] = -1; v[3] = -1; } };
struct L56DEA0 : List55FA40 {
    L56DEA0() { if (0) sub_5F90B0(0); data = 0; count = 0; limit = 0; cap = 0; }
    ~L56DEA0();                    // 0x40B4C0
};
struct S56DEA0 {
    __declspec(nothrow) S56DEA0(); // 0x56C630
    ~S56DEA0();                    // 0x56CB50
    char pad[0x3c0];
};
class C_vt629B74_56DEA0 : public B56DEA0 {
public:
    Ai629B74* ai_f0;               // +0xF0
    int f0f4;                      // +0xF4
    char name_f8[0x101];           // +0xF8
    char file_1f9[0x101];          // +0x1F9
    char pad_2fa[2];
    I4_56DEA0 f2fc;                // +0x2FC
    float f30c[3];                 // +0x30C
    int f318;                      // +0x318
    float f31c[3];                 // +0x31C
    int f328;                      // +0x328
    int f32c;                      // +0x32C
    int f330;                      // +0x330
    int f334;                      // +0x334
    L56DEA0 sns_338;               // +0x338
    L56DEA0 set_348;               // +0x348
    L56DEA0 rest_358;              // +0x358
    S56DEA0 sn_368;                // +0x368
    int f728;                      // +0x728
    Rules629B74* rules_72c;        // +0x72C
    int ctx_730;                   // +0x730
    short f734;                    // +0x734
    short f736;                    // +0x736
    int f738;                      // +0x738
    int failed_73c;                // +0x73C
    C_vt629B74_56DEA0(int a1, int a2);
};
#endif

class Td56e4f0 {
public:
    void Other_56e4f0();
};

// 0x56E030 — load ctor (from the AI player's 0x56AC30): base 0x411980 (0, id),
// empty lists, the strategic-number table (0x56C630), then the module state
// from the save file; the three number lists are rebuilt through their Add
// paths (the first two inline, the third via 0x440A20).
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern char g_662be0[];
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class B56E030 {
public:
    B56E030(int a, int id);        // 0x411980
    ~B56E030();                    // 0x4119D0
    void* vtbl_00;
    char pad_04[0xf0 - 4];
};
struct L56E030 : List55FA40 {
    L56E030() { data = 0; count = 0; limit = 0; cap = 0; }
    ~L56E030();                    // 0x40B4C0
};
struct S56E030 {
    __declspec(nothrow) S56E030(); // 0x56C630
    ~S56E030();                    // 0x56CB50
    char pad[0x3c0];
};
class C_vt629B74_56E030 : public B56E030 {
public:
    Ai629B74* ai_f0;               // +0xF0
    int f0f4;                      // +0xF4
    char name_f8[0x101];           // +0xF8
    char file_1f9[0x101];          // +0x1F9
    char pad_2fa[2];
    int f2fc[4];                   // +0x2FC
    float f30c[3];                 // +0x30C
    int f318;                      // +0x318
    float f31c[3];                 // +0x31C
    int f328;                      // +0x328
    int f32c;                      // +0x32C
    int f330;                      // +0x330
    int f334;                      // +0x334
    L56E030 sns_338;               // +0x338
    L56E030 set_348;               // +0x348
    L56E030 rest_358;              // +0x358
    S56E030 sn_368;                // +0x368
    int f728;                      // +0x728
    Rules629B74* rules_72c;        // +0x72C
    int ctx_730;                   // +0x730
    short f734;                    // +0x734
    short f736;                    // +0x736
    int f738;                      // +0x738
    int failed_73c;                // +0x73C
    int SetNames_56F350(char* name, int setFile, char* file);
    C_vt629B74_56E030(int id, int fd);
};
#endif

// 0x56E4F0 — destructor: the +0x368 sub-module (0x56CB50), the three
// buffers at +0x358/+0x348/+0x338, then the 0x61D6C8 base dtor (0x4119D0).
// local view kept: dtor views need the address in the class name.
class B56E4F0 { public: virtual void v0(); ~B56E4F0(); };
struct Buf56E4F0 {
    void* p; int n, cap, f0c;
    ~Buf56E4F0() { if (p) { sub_5F90B0(p); p = 0; } n = 0; cap = 0; f0c = 0; }
};
class Mod56E4F0 { public: __declspec(nothrow) ~Mod56E4F0(); };
class C_vt629B74_56E4F0 : public B56E4F0 {
public:
    char pad_04[0x338 - 4];
    Buf56E4F0 buf_338;            // +0x338
    Buf56E4F0 buf_348;            // +0x348
    Buf56E4F0 buf_358;            // +0x358
    Mod56E4F0 mod_368;            // +0x368
    ~C_vt629B74_56E4F0();
};

// 0x56E5E0 — vtable +0x30 update: every tick refresh the victory-condition
// targets (first node of the player's condition list) and re-split the
// strategic numbers when the condition kind changed; retry one accepted
// number (0x4364F0) and re-apply the marked ones; select this AI for the
// rule globals; then run the .per rules (timed into +0x738), or, after a
// failed parse, show the "AI Script Error" box once.
// WIP: full size; one register choice differs. In the inlined Grow of
// rest_358.AddInline the original computes cap+32 in place (add ecx,0x20;
// cmp ecx,eax; mov ebx,ecx), ours coalesces it (lea ebx,[ecx+0x20]): 2 bytes
// short from +0x27C on, the rest is identical. Tried: 4 Grow spellings in a
// local copy, AddInline expanded by hand + permute.py (6x40, no gain).
// Batch 48 (ralog): cap+32 is an optimizer temp (k=0x3, prio 16, row 40) with
// only a copy preference for nc's ebx (own ebx-1; nc is coloured first), so it
// takes ebx; the orig's `add ecx,0x20` means it got cap's dying ecx instead. 12
// spellings of the ternary in a local AddInline copy (temp locals, if/else,
// `t += 32`, inline Max helpers, swapped compares) all keep the lea.
// W5-11: 9 more Grow forms in a local AddInline (nc=cap+32 then `if (nc <= n)`,
// cap copied to a local and `c += 32`, goto, reversed ternaries): lea or
// `add eax`, never the original's in-place `add ecx`. (0x56E030's opposite
// case was its EH state store, not Grow; this body has no EH frame.)
#include "engine-late/C_cluster_5C30C0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt622060.hpp"
class EJ_Player552;
void SetPlayer_55A060(EJ_Player552* p);
void __cdecl sub_54FCF0(char* ai);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
typedef int (__cdecl *Sprintf10_629B74)(char*, char*, char*, char*, int, char*, char*, char*, int, char*);
typedef int (__cdecl *Sprintf8_629B74)(char*, char*, char*, char*, int, char*, char*, char*);
// List55FA40::Ref with the original's [index + data] address order (the
// second sns_338 read in the 0x56CBD0 loop).
static inline int& Ref_56E5E0(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Grow(i + 1);
    return *(i + l.data);
}

// 0x56EF40 — save: the module fields, the strategy name (length + bytes) and
// the three strategic-number lists (count, then each entry).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
static inline int& Ref_56EF40(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Grow(i + 1);
    return *(i + l.data);
}
static inline int& At2_56EF40(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Resize_440A20(i + 1);
    return l.data[i];
}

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
#include "engine-late/C_vt62D238.hpp"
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
extern void __cdecl sub_5FD62D(void (__cdecl* fn)());   // atexit
extern C_global_751A28 g_751a28;    // function-local static of 0x568DA0
extern List55FA40 g_751a18;         // function-local static of 0x568DA0
extern unsigned char g_75fa50;      // their guard bits
extern unsigned int g_6298cc[32];   // bit masks
#endif
// logic-check 2026-12-16: imms 0/1 = codegen: -0xDBBA0 is our add eax,0xFFF24460 for the original's sub eax,900000
// 2026-12-17 big-WIP wave: `sub eax,900000` still not reproduced: 900000u,
// (unsigned)((int)now - 900000), int now, -900000 + now, unsigned cast of the
// literal all give add -900000.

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

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x56DEA0)
C_vt629B74_56DEA0::C_vt629B74_56DEA0(int a1, int a2)
    : B56DEA0(a1, a2), ai_f0(0), f0f4(-1), f32c(-1), f330(-1), f334(0)
{
    f30c[0] = -1.0f;
    f30c[1] = -1.0f;
    f30c[2] = -1.0f;
    f31c[0] = -1.0f;
    f31c[1] = -1.0f;
    f31c[2] = -1.0f;
    f728 = 0;
    vtbl_00 = (void*)0x629b74;
    strcpy(name_f8, g_662be0);
    strcpy(file_1f9, g_662be0);
    f734 = 0;
    f736 = 0;
    f738 = 0;
    failed_73c = 0;
}
#endif

MATCH_FUNC(0x56E010)
TribeStrategyAIModule* TribeStrategyAIModule::D_56E010(int flags)
{
    ((Td56e4f0*)this)->Other_56e4f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// The 0x56C630 member ctor is nothrow: the original stores no EH state before
// it, and that dropped state store also fixes the zero/&f728 register roles
// and the inlined Grow's `lea edi,[edx+0x20]`.
MATCH_FUNC(0x56E030)
C_vt629B74_56E030::C_vt629B74_56E030(int id, int fd)
    : B56E030(0, id), ai_f0(0)
{
    f728 = 0;
    vtbl_00 = (void*)0x629b74;
    sub_4BE980(fd, &f0f4, 4);
    sub_4BE980(fd, &f2fc[0], 4);
    sub_4BE980(fd, &f2fc[2], 4);
    sub_4BE980(fd, &f2fc[3], 4);
    sub_4BE980(fd, f30c, 16);
    sub_4BE980(fd, f31c, 16);
    sub_4BE980(fd, &f32c, 4);
    sub_4BE980(fd, &f330, 4);
    sub_4BE980(fd, &f334, 4);
    if (g_6611fc >= 1.5f)
        sub_4BE980(fd, &f728, 4);
    int v;
    sub_4BE980(fd, &v, 4);
    sub_4BE980(fd, name_f8, v);
    name_f8[v] = 0;
    SetNames_56F350(name_f8, 0, 0);
    strcpy(file_1f9, g_662be0);
    int cnt;
    int i;
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        sns_338.AddInline(v);
    }
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        set_348.AddInline(v);
    }
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        rest_358.Add(v);
    }
    if (g_6611fc >= 9.71f)
        sub_4BE980(fd, &ctx_730, 4);
    f734 = 0;
    f736 = 0;
    f738 = 0;
    failed_73c = 0;
}
#endif

MATCH_FUNC(0x56E4F0)
C_vt629B74_56E4F0::~C_vt629B74_56E4F0()
{
}

WIP_FUNC(0x56E5E0)
int TribeStrategyAIModule::Update_56E5E0(int a1)
{
    char file[16];
    char player[16];
    char line[16];
    char err[256];
    char title[32];
    char msg[256];
    if (++this->f334 >= 0) {
        this->f334 = 0;
        int kind = 0xb;
        ScoreNode5C30C0* n = this->ai_f0->player_f0->score->Node_5D17B0(0);
        if (n) {
            kind = n->type;
            if (n->obj_28) {
                this->f2fc[0] = n->obj_28->id_04;
                this->f2fc[1] = n->obj_28->master_08->id_10;
            }
            if (n->obj_24) {
                this->f2fc[2] = n->obj_24->id_04;
                this->f2fc[3] = n->obj_24->master_08->id_10;
            }
            this->f30c[0] = n->x0;
            this->f30c[1] = n->y0;
            this->f30c[2] = 1.0f;
            this->f31c[0] = n->x1;
            this->f31c[1] = n->y1;
            this->f31c[2] = 1.0f;
            this->amount_32c = n->amount_1c;
            this->amount_330 = n->amount_20;
        }
        if (kind != this->f0f4)
            Refresh_56F470(kind);
    }
    int pick = -1;
    int best = 101;
    for (int i = 0; i < this->set_348.count; i++) {
        int score = 0;
        if (score < best) {
            pick = this->set_348.Ref(i);
            best = score;
        }
    }
    if (pick != -1 && this->sn_368.M_4364F0(this->ai_f0->player_5278, pick) == 1) {
        this->set_348.Remove(pick);
        this->rest_358.AddInline(pick);
    }
    for (int k = 0; k < this->sns_338.count; k++) {
        if (this->sn_368.Check_56CB60(this->ai_f0->player_5278, this->sns_338.Ref(k)) == -1)
            this->sn_368.Apply_56CBD0(this->ai_f0->player_5278, this->f0f4, Ref_56E5E0(this->sns_338, k));
    }
    SetPlayer_55A060((EJ_Player552*)this->ai_f0->player_5278);
    sub_54FCF0((char*)this->ai_f0->player_5278);
    if (this->rules_72c) {
        if (this->failed_73c) {
            this->failed_73c = 0;
            TEasy_Panel* panel = (TEasy_Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (!panel)
                return 1;
            switch (this->err_8c8) {
            case 0: strcpy(err, "ERR2012: Constant Already Defined"); break;
            case 1: strcpy(err, "ERR5001: File open failed"); break;
            case 2: strcpy(err, "ERR5002: File read failed"); break;
            case 3: strcpy(err, "ERR2005: Invalid identifier"); break;
            case 4: strcpy(err, "ERR2003: Invalid keyword"); break;
            case 5: strcpy(err, "ERR3001: Invalid preprocessor directive"); break;
            case 6: strcpy(err, "ERR6001: List full"); break;
            case 7: strcpy(err, "ERR2008: Missing arrow"); break;
            case 8: strcpy(err, "ERR2011: Missing closing parenthesis"); break;
            case 9: strcpy(err, "ERR2010: Missing closing quote"); break;
            case 10: strcpy(err, "ERR3006: Missing #end-if"); break;
            case 11: strcpy(err, "ERR2006: Missing file name"); break;
            case 12: strcpy(err, "ERR2004: Missing identifier"); break;
            case 13: strcpy(err, "ERR2002: Missing keyword"); break;
            case 14: strcpy(err, "ERR2007: Missing left-hand side (LHS) of the rule"); break;
            case 15: strcpy(err, "ERR2001: Missing opening parenthesis"); break;
            case 16: strcpy(err, "ERR3002: Missing preprocessor symbol"); break;
            case 17: strcpy(err, "ERR2009: Missing right-hand side (RHS) of the rule"); break;
            case 18: strcpy(err, "ERR8001: No rules"); break;
            case 19: strcpy(err, "ERR3003: Preprocessor nesting too deep"); break;
            case 20: strcpy(err, "ERR6002: Rule too long"); break;
            case 21: strcpy(err, "ERR6003: String table full"); break;
            case 22: strcpy(err, "ERR9000: Undocumented error"); break;
            case 23: strcpy(err, "ERR3004: Unexpected #else"); break;
            case 24: strcpy(err, "ERR3005: Unexpected #end-if"); break;
            case 26: strcpy(err, "ERR2013: Unexpected end-of-file"); break;
            default: strcpy(err, "ERR9001: Unexpected error"); break;
            }
            strcpy(title, "AI Script Error");
            strcpy(player, "Player");
            strcpy(file, "File");
            strcpy(line, "Line");
            if (this->line_844 != -1)
                ((Sprintf10_629B74)sub_5FCE14)(msg,
                    "                                           %s\n\n    %s %d\n    %s  %s.per\n    %s %d: %s",
                    title, player, this->ai_f0->player_5278->id_9c, file, this->f740, line, this->line_844, err);
            else
                ((Sprintf8_629B74)sub_5FCE14)(msg,
                    "                                           %s\n\n    %s %d\n    %s  %s.per\n    %s",
                    title, player, this->ai_f0->player_5278->id_9c, file, this->f740, err);
            if (this->text_848[0]) {
                strcat(msg, ": ");
                strcat(msg, this->text_848);
            }
            panel->MessageBox_4A5D40(msg, (int)(long)"OKDialog", 0x1c2, 0xb4, 0);
            return 1;
        }
        if (!this->ai_f0->player_5278->state_a2) {
            unsigned long t = timeGetTime();
            this->rules_72c->Run_40E530(this->ctx_730, &this->f734);
            this->f738 = timeGetTime() - t;
        }
    }
    return 1;
}

// 0x56EEF0 — attach the AI player; take the world rule engine and, unless
// noScript, open a rule context for it.
MATCH_FUNC(0x56EEF0)
void TribeStrategyAIModule::SetAi_56EEF0(Ai629B74* ai, int noScript)
{
    this->ai_f0 = ai;
    this->rules_72c = ai->player_5278->world_8c->rules_1f8;
    if (this->rules_72c && !noScript)
        this->ctx_730 = this->rules_72c->New_40ED90(1000);
}

MATCH_FUNC(0x56EF40)
int TribeStrategyAIModule::Save_56EF40(int fd)
{
    int v;
    char buf[260];
    int i;
    sub_4BEBD0(fd, &f0f4, 4);
    sub_4BEBD0(fd, &f2fc[0], 4);
    sub_4BEBD0(fd, &f2fc[2], 4);
    sub_4BEBD0(fd, &f2fc[3], 4);
    sub_4BEBD0(fd, f30c, 16);
    sub_4BEBD0(fd, f31c, 16);
    sub_4BEBD0(fd, &amount_32c, 4);
    sub_4BEBD0(fd, &amount_330, 4);
    sub_4BEBD0(fd, &f334, 4);
    sub_4BEBD0(fd, &f728, 4);
    strcpy(buf, name_f8);
    v = strlen(buf);
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    v = sns_338.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < sns_338.count; i++) {
        v = At2_56EF40(sns_338, i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = set_348.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < set_348.count; i++) {
        v = Ref_56EF40(set_348, i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = rest_358.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < rest_358.count; i++) {
        v = Ref_56EF40(rest_358, i);
        sub_4BEBD0(fd, &v, 4);
    }
    sub_4BEBD0(fd, &ctx_730, 4);
    return 1;
}

MATCH_FUNC(0x56F2D0)
char* TribeStrategyAIModule::Get_56F2D0()
{
    return this->name_f8;
}

// 0x56F2E0 — rule-engine file resolver: "<ai dir><name>.per" if it opens
// (not for RandomGame), else "data\load\<name>.per".
MATCH_FUNC(0x56F2E0)
char* __cdecl TribeStrategyAIModule::Resolve_56F2E0(char* out, char* name)
{
#ifndef MATCHED_NATIVE
    if (g_75fad4 == 0) {
        ((Sprintf4_629B74)sub_5FCE14)(out, "%s%s.per",
            g_game_6645c4->progInfo_24->dir_156c, name);
        void* f = sub_5FCE01(out, "rb");
        if (f) {
            sub_5FCD00(f);
            return out;
        }
    }
    ((Sprintf3_629B74)sub_5FCE14)(out, "data\\load\\%s.per", name);
#endif
    return out;
}

// 0x56F350 — set the script name (if setFile) and the strategy name; 1 if a
// non-empty strategy name was given.
MATCH_FUNC(0x56F350)
int TribeStrategyAIModule::SetNames_56F350(char* name, int setFile, char* file)
{
    if (setFile) {
        strncpy(this->file_1f9, file, 0x100);
        this->file_1f9[0x100] = 0;
    }
    if (name && *name) {
        strncpy(this->name_f8, name, 0xff);
        return 1;
    }
    return 0;
}

// 0x56F3B0 — parse the .per script into the rule context; on failure free
// the context and flag it. 1 unless the parse failed.
#pragma intrinsic(strcmp)
MATCH_FUNC(0x56F3B0)
int TribeStrategyAIModule::Load_56F3B0()
{
    this->failed_73c = 0;
    if (this->file_1f9[0] == 0)
        return 1;
    g_75fad4 = strcmp(this->file_1f9, "RandomGame") == 0;
    if (this->rules_72c->Parse_40EEA0(this->ctx_730, this->file_1f9, Resolve_56F2E0, this->f740) == 0) {
        this->rules_72c->Free_40EE00(this->ctx_730);
        this->failed_73c = 1;
        return 0;
    }
    return 1;
}
#pragma function(strcmp)

#pragma function(strcmp)
// 0x56F470 — rebuild the strategic-number lists: the fixed set to check, then
// split the ones 0x56CB60 marks (-2) by whether 0x56CBD0 accepts them.
MATCH_FUNC(0x56F470)
void TribeStrategyAIModule::Refresh_56F470(int arg)
{
    this->f0f4 = arg;
    this->sns_338.Clear();
    this->sns_338.AddNew(1);
    this->sns_338.AddNew(2);
    this->sns_338.AddNew(0xc);
    this->sns_338.AddNew(0xd);
    this->sns_338.AddNew(0xe);
    this->sns_338.AddNew(0x10);
    this->sns_338.AddNew(0x11);
    this->sns_338.AddNew(0x12);
    this->sns_338.AddNew(0x15);
    this->sns_338.AddNew(0x16);
    this->sns_338.AddNew(0x17);
    this->sns_338.AddNew(0x18);
    this->sns_338.AddNew(0x19);
    this->sns_338.AddUnique_568000(0x1a);
    this->sns_338.AddUnique_568000(0x1b);
    this->sns_338.AddUnique_568000(0x1c);
    this->sns_338.AddUnique_568000(0x1d);
    this->sns_338.AddUnique_568000(0x1e);
    this->sns_338.AddUnique_568000(0x1f);
    this->sns_338.AddUnique_568000(0x20);
    this->sns_338.AddUnique_568000(0x21);
    this->sns_338.AddUnique_568000(0x22);
    this->sns_338.AddUnique_568000(0x23);
    this->sns_338.AddUnique_568000(0x24);
    this->sns_338.AddUnique_568000(0x25);
    this->sns_338.AddUnique_568000(0x26);
    this->sns_338.AddUnique_568000(0x27);
    this->sns_338.AddUnique_568000(0x28);
    this->sns_338.AddUnique_568000(0x29);
    this->sns_338.AddUnique_568000(0x2a);
    this->sns_338.AddUnique_568000(0x2b);
    this->sns_338.AddUnique_568000(0x2c);
    this->sns_338.AddUnique_568000(0x2d);
    this->sns_338.AddUnique_568000(0x2e);
    this->sns_338.AddUnique_568000(0x2f);
    this->sns_338.AddUnique_568000(0x30);
    this->sns_338.AddUnique_568000(0x31);
    for (int i = 0; i < this->sns_338.count; i++) {
        C_vt629B70* sn = &this->sn_368;
        if (sn->Check_56CB60(this->ai_f0->player_5278, *this->sns_338.At_56F940(i)) == -2) {
            if (sn->Apply_56CBD0(this->ai_f0->player_5278, this->f0f4, *this->sns_338.At_56F940(i)) == 1)
                this->set_348.AddUnique_568000(*this->sns_338.At_56F940(i));
            else
                this->rest_358.AddUnique_568000(*this->sns_338.At_56F940(i));
        }
    }
}
#pragma intrinsic(strcmp)

#define MAP_5633D0 (*(Grid55FA40*)&g_7519F0)
#pragma function(strcpy)
// 0x56F940 — List55FA40: element i, growing the storage to fit it.
MATCH_FUNC(0x56F940)
int* List55FA40::At_56F940(int i)
{
    if (i > cap - 1)
        Grow(i + 1);
    return &data[i];
}
#undef MAP_5633D0
#pragma intrinsic(strcpy)
