// tribetacticalaimodule.cpp: TU236 of the original link order (0x571760-0x5795F0), low confidence; name: inferred: core vt:0x629C5C TribeTacticalAIModule.
// Classes: vt:0x629C5C nv:0x577200; TribeTacticalAIModule
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/sim/C_cluster_5795E0.cpp, Source/sim/C_vt629C5C.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x5795E0.

// ---- from Source/sim/C_vt629C5C.cpp
// TribeTacticalAIModule — tactical AI module (vtable 0x629C5C). Methods in address order;
// the unit-group class itself lives in sim/C_vt629C38.cpp.
#include "Function.hpp"
#include "matched_mem.h"
#include <math.h>
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"

extern unsigned int g_629bb8[32];   // 0x629BB8 single-bit masks
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

extern void __cdecl sub_5F90B0(void* p);
// 0x571760 — default constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): empty id lists, the group ring and +0xF30 node
// sentinels, zeroed state, -1 strategic numbers and records. One-function
// ctor view with the 0x571B70 layout.
// WIP (full size): the original's unwind map has 18 states (base, 11 lists,
// group, +C98..+CC8, +1054): a dead call in the list ctor reproduces them and
// their scheduler-window markers (W5-11: 31 -> 19 diff lines; ea0..ea8 now in
// place). Left: `or ecx,-1; lea edx,[ebx+0xF30]` one store before +0xD08
// (orig after), the strcpy setup before the node's +0x00 store (orig after
// +0x118), and at the end ours pops edi early and puts +0x1058/+0x1068 before
// the +0x104C/+0x1050 edx stores (sched: edx stores lack the ebp->pop edge).
#ifndef MATCHED_NATIVE
#include <string.h>
extern char g_659c64[];
class B_571760 {                     // AI module base: ctor 0x4119E0, dtor 0x411A30
public:
    B_571760(int a, int b);
    ~B_571760();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L_571760 : T629C5CList {      // id list, dtor 0x40B4C0
    L_571760() { if (0) sub_5F90B0(0); data = 0; count = 0; limit = 0; cap = 0; }
    ~L_571760();
};
class G_571760 {                     // unit group (TacticalAIGroup): ctor 0x56F9C0, dtor 0x56FAF0
public:
    G_571760();
    ~G_571760();
    char pad_00[0x38];
    G_571760* next_38;
    G_571760* prev_3c;
    char pad_40[0x258 - 0x40];
};
struct V3_571760 {
    float x, z, y;
    V3_571760() { x = 0; z = 0; y = 0; }
};
struct N_571760 {                    // 0x124-byte +0xF30 list node
    int f0, f4, f8, fc, f10, f14;
    char name_18[0x100];
    int f118;
    N_571760* next_11c;
    N_571760* prev_120;
    N_571760()
    {
        f0 = 0;
        f4 = -1;
        f8 = 0;
        fc = 0;
        f10 = 0;
        f14 = -1;
        f118 = 0;
        next_11c = this;
        prev_120 = this;
        strcpy(name_18, g_659c64);
        f118 = 0;
    }
};
class T_571760 : public B_571760 {
public:
    T_571760(int a, int b);
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    L_571760 list_f8;           // +F8
    L_571760 list_108;          // +108
    L_571760 list_118;          // +118
    L_571760 list_128;          // +128
    L_571760 list_138;          // +138
    L_571760 list_148;          // +148
    L_571760 list_158;          // +158
    L_571760 list_168;          // +168
    L_571760 list_178;          // +178
    L_571760 list_188;          // +188
    L_571760 list_198;          // +198
    int sn_1a8[0xef];           // +1A8
    T629C5CRec recs_564[50];    // +564
    int recCount_a14;           // +A14
    int fa18;                   // +A18
    G_571760 groups_a1c;        // +A1C
    int next_group_id_c74;      // +C74
    int group_count_c78;        // +C78
    int fc7c;                   // +C7C
    int fc80;                   // +C80
    int fc84, fc88, fc8c, fc90, fc94; // +C84
    L_571760 list_c98;          // +C98
    L_571760 list_ca8;          // +CA8
    L_571760 list_cb8;          // +CB8
    L_571760 list_cc8;          // +CC8
    int fcd8[4];                // +CD8
    int fce8[4];                // +CE8
    int fcf8[4];                // +CF8
    int fd08;                   // +D08
    int step_d0c;               // +D0C
    int fd10[4];                // +D10
    int fd20[4];                // +D20
    int fd30;                   // +D30
    int fd34;                   // +D34
    int fd38[0x5a];             // +D38 (+E44 cleared)
    int fea0, fea4, fea8;       // +EA0
    int feac, feb0, feb4, feb8, febc, fec0, fec4, fec8, fecc; // +EAC
    int fed0[11];               // +ED0 (+EF8 cleared)
    int fefc[9];                // +EFC
    struct Q_571760 { int a, b, c, d; Q_571760() { a = -1; b = -1; c = 0; d = 0; } } ff20; // +F20
    N_571760 nodes_f30;         // +F30
    L_571760 list_1054;         // +1054
    L_571760 list_1064;         // +1064
    int f1074;                  // +1074
    V3_571760 pos_1078;         // +1078
    int f1084, f1088, f108c;    // +1084
    int f1090, f1094;           // +1090
    int f1098, f109c;           // +1098
};
#endif

class Td573360 {
public:
    void Other_573360();
};

// 0x571B70 — load constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): builds the id lists, the group ring sentinel
// (+0xA1C) and the +0xF30 node sentinel, then reads the saved state from fd,
// gated on the data file version g_6611fc. One-function ctor view (match.py
// needs the address in the class name); offsets as in TribeTacticalAIModule.
// WIP (39 bytes, all in the member-init prologue): the original hoists
// `or ecx,-1; lea edx,[ebx+0xF30]` right after the +0xD08 store (ours after
// +0xD30 / +0xD34), and schedules the inline strcpy setup (`mov edi,0x659C64;
// xor eax,eax`) after the node's +0x118 store (ours before its +0x00 store).
// Tried: node ctor statement orders (15), SetName helper, structs with inline
// ctors over +0xD08/+0xD30/+0xEA0/+0xEAC/+0xD30..+0xF2C (only +0xF20 helped).
// (close2) alias log (c2.py raw alog): +0xD08..+0xD34 sit at the boundary of
// this's 31 tracked locations (bit 31 = chained). Taking one later this-store
// off the list (a pointer local for +0x1090) fixes +0xD30, two (+0x1090 and
// +0x1094) fix +0xD0C but move `or ecx,-1` above +0xD08 (pos_1078 through an
// inline Zero() takes three off). The original seems to want +0xD08 chained
// and +0xD0C not, which no count gives here; the node strcpy setup is unchanged.
#ifndef MATCHED_NATIVE
#include <string.h>
extern float g_6611fc;
void __cdecl sub_4BE980(int fd, void* buf, int n);
class B_571B70 {                     // AI module base: ctor 0x4119E0, dtor 0x411A30
public:
    B_571B70(int a4, int player);
    ~B_571B70();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L_571B70 : T629C5CList {      // id list, dtor 0x40B4C0
    L_571B70() { data = 0; count = 0; limit = 0; cap = 0; }
    ~L_571B70();
};
class G_571B70 {                     // unit group (TacticalAIGroup): ctor 0x56F9C0, dtor 0x56FAF0
public:
    G_571B70();
    ~G_571B70();
    void Load_56FB00(int fd);
    char pad_00[0x38];
    G_571B70* next_38;
    G_571B70* prev_3c;
    char pad_40[0x258 - 0x40];
};
struct V3_571B70 {
    float x, z, y;
    V3_571B70() { x = 0; z = 0; y = 0; }
};
struct N_571B70 {                    // 0x124-byte +0xF30 list node
    int f0, f4, f8, fc, f10, f14;
    char name_18[0x100];
    int f118;
    N_571B70* next_11c;
    N_571B70* prev_120;
    N_571B70()
    {
        f0 = 0;
        f4 = -1;
        f8 = 0;
        fc = 0;
        f10 = 0;
        f14 = -1;
        f118 = 0;
        next_11c = this;
        prev_120 = this;
        strcpy(name_18, g_659c64);
        f118 = 0;
    }
};
class T_571B70 : public B_571B70 {
public:
    T_571B70(int player, int fd);
    G_571B70* NewGroup_57FC20(int numbered);
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    L_571B70 list_f8;           // +F8
    L_571B70 list_108;          // +108
    L_571B70 list_118;          // +118
    L_571B70 list_128;          // +128
    L_571B70 list_138;          // +138
    L_571B70 list_148;          // +148
    L_571B70 list_158;          // +158
    L_571B70 list_168;          // +168
    L_571B70 list_178;          // +178
    L_571B70 list_188;          // +188
    L_571B70 list_198;          // +198
    int sn_1a8[0xef];           // +1A8
    T629C5CRec recs_564[50];    // +564
    int recCount_a14;           // +A14
    int fa18;                   // +A18
    G_571B70 groups_a1c;        // +A1C
    int next_group_id_c74;      // +C74
    int group_count_c78;        // +C78
    int fc7c;                   // +C7C
    int fc80;                   // +C80
    int fc84, fc88, fc8c, fc90, fc94; // +C84
    L_571B70 list_c98;          // +C98
    L_571B70 list_ca8;          // +CA8
    L_571B70 list_cb8;          // +CB8
    L_571B70 list_cc8;          // +CC8
    int fcd8[4];                // +CD8
    int fce8[4];                // +CE8
    int fcf8[4];                // +CF8
    int fd08;                   // +D08
    int step_d0c;               // +D0C
    int fd10[4];                // +D10
    int fd20[4];                // +D20
    int fd30;                   // +D30
    int fd34;                   // +D34
    int fd38[0x5a];             // +D38 (+E44 cleared again)
    int fea0, fea4, fea8;       // +EA0
    int feac, feb0, feb4, feb8, febc, fec0, fec4, fec8, fecc; // +EAC
    int fed0[11];               // +ED0 (+EF8 cleared again)
    int fefc[9];                // +EFC
    struct Q_571B70 { int a, b, c, d; Q_571B70() { a = -1; b = -1; c = 0; d = 0; } } ff20; // +F20
    N_571B70 nodes_f30;         // +F30
    L_571B70 list_1054;         // +1054
    L_571B70 list_1064;         // +1064
    int f1074;                  // +1074
    V3_571B70 pos_1078;         // +1078
    int f1084, f1088, f108c;    // +1084
    int f1090, f1094;           // +1090
    int f1098, f109c;           // +1098
};
#endif

// 0x573360 — destructor of the tactical AI module: disband every group
// (0x57FD30), free the +0xF30 nodes (0x582100); the member lists free
// themselves (inline dtor; past the inline budget VC6 calls the out-of-line
// copy 0x40B4C0), the group sentinel via 0x56FAF0, the base via 0x411A30.
// One-function dtor view (match.py needs the address in the class name).
#ifndef MATCHED_NATIVE
class B_573360 {                     // AI module base: dtor 0x411A30
public:
    ~B_573360();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct LD573360 : T629C5CList {      // id list, inline dtor (out-of-line copy 0x40B4C0)
    ~LD573360()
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
struct LO573360 : T629C5CList {      // the same list where VC6 called the out-of-line copy
    ~LO573360();                     // 0x40B4C0
};
class G_573360 {                     // unit group (TacticalAIGroup), dtor 0x56FAF0
public:
    ~G_573360();
    char pad_00[0x258];
};
class T_573360 : public B_573360 {
public:
    ~T_573360();
    int DisbandType_57FD30(int type);
    void FreeNodes_582100();
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    LO573360 list_f8;           // +F8
    LO573360 list_108;          // +108
    LO573360 list_118;          // +118
    LO573360 list_128;          // +128
    LD573360 list_138;          // +138
    LD573360 list_148;          // +148
    LD573360 list_158;          // +158
    LD573360 list_168;          // +168
    LD573360 list_178;          // +178
    LD573360 list_188;          // +188
    LD573360 list_198;          // +198
    char pad_1a8[0xa1c - 0x1a8];
    G_573360 groups_a1c;        // +A1C
    char pad_c74[0xc98 - 0xc74];
    LD573360 list_c98;          // +C98
    LD573360 list_ca8;          // +CA8
    LD573360 list_cb8;          // +CB8
    LD573360 list_cc8;          // +CC8
    char pad_cd8[0x1054 - 0xcd8];
    LD573360 list_1054;         // +1054
    LD573360 list_1064;         // +1064
    char pad_1074[0x10a0 - 0x1074];
};
#endif

// 0x573CC0 — every 10 s: drop dead entries from +0x1054 and flag +0x1074
// when one is near a 0x6D target; then update every group.
// The world getter is an inline call (fixes the GetObject_5EA420 load order).
static inline RGE_Game_World* W573CC0() { return g_game_6645c4->world_41C; }

// 0x574CA0 — per-tick AI state machine (step +0xD0C, 20 states) run under a
// time slice; same object as S576120 below (0x576120 is state 2). Caller
// 0x573C78 (vt 0x629C5C class). Inline vector At(k - 1) with k = i + 1
// reproduces the original i/i+1 induction pair; the ternary grow shape and
// At returning by value are what make the global register split match.
// WIP: 1983/1983 bytes, one SIB byte off: inline At's data[i] read gives
// [edx+ecx] where the original has [ecx+edx] (0x574F98, case 11 loop).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

#include "app/C_vt61D5A8.hpp"   // folded: S574CA0Game, T410BA0
#include "ui/C_vt621200.hpp"   // folded: T575660Type, S574CA0Type
struct S574CA0Obj {
    char pad_00[4];
    int id_4;
    RGE_Master_Static_Object* type_8;
    char pad_0c[0x38 - 0x0c];
    float x_38;
    float y_3c;
    char pad_40[0x48 - 0x40];
    char state_48;
};
struct S574CA0Sub104 { int Next_54FED0(int a1); };
struct S574CA0Sub1030 { int M_550C70(int a1, int a2, void* a3, unsigned long a4, int a5); };
struct S574CA0Sub1658 { void Step_562790(); };
struct S574CA0IntVec {
    int* data;
    int count;
    int pad_08;
    int cap;
    int At(int i)
    {
        if (i > cap - 1) {
            int need = i + 1;
            int nc;
            if (need < cap)
                nc = need;
            else
                nc = (cap + 32 > need) ? cap + 32 : need;
            int* p = (int*)operator new(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++)
                    p[j] = data[j];
                operator delete(data);
                data = p;
                cap = nc;
            }
        }
        return data[i];
    }
};
struct S574CA0Player {
    char pad_00[0xf0];
    C_vt61D5A8* game_f0;
    char pad_f4[0x104 - 0xf4];
    S574CA0Sub104 sub_104;
    char pad_105[0x1030 - 0x105];
    S574CA0Sub1030 sub_1030;
    char pad_1031[0x1658 - 0x1031];
    S574CA0Sub1658 sub_1658;
    char pad_1659[0x1990 - 0x1659];
    S574CA0IntVec ids_1990;
    int Count_410E10(int type);
    int Find_410F40(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
    S574CA0Obj* Find_4111E0(int a1, int a2, int a3);
};

struct S574CA0Pt { int x; int y; };

class S574CA0 {
public:
    char pad_00[0xf4];
    S574CA0Player* player_f4;          // 0xf4
    char pad_f8[4];
    int fc;                         // 0xfc
    char pad_100[0x11c - 0x100];
    int f11c;                       // 0x11c
    char pad_120[0x13c - 0x120];
    int f13c;                       // 0x13c
    char pad_140[0x19c - 0x140];
    int f19c;                       // 0x19c
    char pad_1a0[0x1b8 - 0x1a0];
    int limit_1b8;                  // 0x1b8
    char pad_1bc[0x548 - 0x1bc];
    int f548;                       // 0x548
    char pad_54c[0xd0c - 0x54c];
    int step_d0c;                   // 0xd0c
    char pad_d10[0xd30 - 0xd10];
    int fd30;                       // 0xd30
    int fd34;                       // 0xd34
    char d38[0xe40 - 0xd38];        // 0xd38
    int fe40;                       // 0xe40
    int fe44;                       // 0xe44
    char pad_e48[0xe5c - 0xe48];
    int fe5c;                       // 0xe5c
    char pad_e60[0xea0 - 0xe60];
    int fea0;                       // 0xea0
    int fea4;                       // 0xea4
    int fea8;                       // 0xea8
    char pad_eac[0xeb4 - 0xeac];
    int time_eb4;                   // 0xeb4
    char pad_eb8[0xf20 - 0xeb8];
    unsigned long last_f20;         // 0xf20
    int avg_f24;                    // 0xf24
    int n_f28;                      // 0xf28
    int sum_f2c;                    // 0xf2c

    int Update_574CA0();
    void Plan_575F30();
    void Update_576120(unsigned long start, unsigned long slice);
    void Gatherers_5767F0();
    void Update_576B40(unsigned long start, unsigned long slice);
    void Update_576DB0(unsigned long start, unsigned long slice);
    void Scan_577D20();
    void Scan_577E20();
    void Groups_5787C0();
    void Prune_579070();
    int Nearest_57B7B0(S574CA0Pt* pt);
    int Build_57C4D0(int a1, int a2, int a3, unsigned long a4);
    int M_57C830(int idx, S574CA0Obj* obj);
    void Order_57CB10(int idx, S574CA0Obj* obj);
    void Regroup_57DE40();
    void Assign_57E250();
    void Regroup_57E780();
    void Fill_57EDF0();
    int M_580BA0();
    void Rebalance_581070();
    void Rally_581F10();
    bool M_582250(unsigned long start, unsigned long slice);
    void M_582D30();
    int CountTraders_583510(int* out);
    void Garrison_583930();
    char pad_f30[0x1084 - 0xf30];
    int f1084;
    int f1088;
    int f108c;
};

// 0x573F60 — save the module state to fd (mirror of the 0x571B70 load ctor).
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

static inline void SetGroupTile(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}

// 0x576120 — owner unknown (called only from 0x574CA0; same object as the
// TribeTacticalAIModule getters: +0xF8/+0x108 int arrays, +0xA14/+0xA18, +0xEA0 cursor).
// Catalog size 1579 is short: the body runs to 0x5767E1 (1729 bytes).
// WIP (fd: grow ternary + k=i+1/At(k-1) fixed the Contains ebp/edx swap). Remaining:
// (1) at +0x16C the original pushes ebx (id) for Add_580A20 after mov ecx,edi,
// ours pushes ecx (oid) before it; (2) at +0x390 the original builds k=i+1 in
// eax, spills it to [esp+0x10] and reloads ecx from there after result++; ours
// keeps it in ecx (4 bytes shorter, so everything after shifts).
void* __cdecl S576120_new_5F8F60(int);
void __cdecl S576120_delete_5F90B0(void*);

struct S576120Arr {
    int* data;   // +0
    int count;   // +4
    int limit;   // +8
    int cap;     // +C
    int Resize_440A20(int n);
    int Grow(int n) {
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)S576120_new_5F8F60(nc * 4);
        if (!p) return 0;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        S576120_delete_5F90B0(data);
        data = p;
        cap = nc;
        return 1;
    }
    int& operator[](int i) { if (i > cap - 1) Resize_440A20(i + 1); return data[i]; }
    int& At(int i) { if (i > cap - 1) Grow(i + 1); return data[i]; }
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int AddUnique(int v) {
        if (Contains(v)) return 0;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
        return 1;
    }
    void Remove(int v) {
        int k;
        for (k = 0; k < cap; k++)
            if (data[k] == v) break;
        if (k < cap) {
            while (k < cap - 1) {
                data[k] = data[k + 1];
                k++;
            }
            count--;
            if (count < 0)
                count = 0;
        }
    }
};

struct S576120Obj {
    char pad_00[4];
    int f4;        // +4
    char pad_08[0x30];
    float f38, f3c; // +38
    char pad_40[4];
    float f44;     // +44
};

struct S576120Pt { int x, y; };

struct S576120Find {
    S576120Obj* Find_410F40(int, int, int, int, int, int, int, int, int, int);
};

class S576120 {
public:
    char pad_00[0xf4];
    S576120Find* f4_;      // +F4
    S576120Arr a;          // +F8
    S576120Arr b;          // +108
    char pad_118[0xa14 - 0x118];
    int a14;               // +A14
    int a18;               // +A18
    char pad_a1c[0xcd8 - 0xa1c];
    int types[4];          // +CD8
    char pad_ce8[0xea0 - 0xce8];
    int cur;               // +EA0

    int Pick_57B190(int);
    int PickNear_57B420(int, S576120Pt*, int);
    void Drop_57BE80(int, int);
    void Step_57BAC0();
    void Hit_57BF70(int, int);
    int Try_57C0D0(int, int);
    int Add_580950(int);
    void Add_580A20(int);
    int Update_576120(unsigned long t0, unsigned long limit);
};

#include "sim/C_cluster_55FA40.hpp"   // C_cluster_55FA40::Find_568DA0 (the +0x1658 object)

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt
// local view kept: slots +0x1BC/+0x1C0 (RGE_Action_Object::Path_48D820/48D790) are declared with int
// parameters; these calls pass a float range / a by-value tile point.
class T57C830Path {
public:
#define S57C830(n) virtual void s##n();
#define S57C830x8(n) S57C830(n##0) S57C830(n##1) S57C830(n##2) S57C830(n##3) S57C830(n##4) \
    S57C830(n##5) S57C830(n##6) S57C830(n##7)
    S57C830x8(0) S57C830x8(1) S57C830x8(2) S57C830x8(3) S57C830x8(4) S57C830x8(5) S57C830x8(6)
    S57C830x8(7) S57C830x8(8) S57C830x8(9) S57C830x8(a) S57C830x8(b) S57C830x8(c)
    S57C830(d0) S57C830(d1) S57C830(d2) S57C830(d3) S57C830(d4) S57C830(d5) S57C830(d6)
#undef S57C830x8
#undef S57C830
    virtual int Path_1BC(int id, float r, int a, int b, int c, int d);              // +0x1BC
    virtual int Path_1C0(Point3i p, float r, int a, int b, int c, int d, int e);   // +0x1C0
};
int __cdecl sub_4A7CC0(RGE_Action_Object* a, RGE_Action_Object* b, Vector3 pa, Vector3 pb, float range,
                       int c, int d, int e, int f, int g, int h);
#endif
static inline void SetGroupTarget_5774F0(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}

static inline int Targets_5774F0(T629C5CUnit* o, int id)
{
    return o->Get_52BDA0()->Target_412C00() == id;
}

#ifndef MATCHED_NATIVE
// Local views for 0x577890: the target's unit type (+0x08) and RGE_Action_Object slot +0xFC
// (declared void M_407B50 in the owner header; here it returns the stance byte).
struct T577890Type { char pad_00[4]; unsigned char class_4; char pad_05[0x6d - 5]; char f6d; };
class T577890Slot {
public:
#define S577890(n) virtual void s##n();
#define S577890x8(n) S577890(n##0) S577890(n##1) S577890(n##2) S577890(n##3) S577890(n##4) \
    S577890(n##5) S577890(n##6) S577890(n##7)
    S577890x8(0) S577890x8(1) S577890x8(2) S577890x8(3) S577890x8(4) S577890x8(5) S577890x8(6)
    S577890(70) S577890(71) S577890(72) S577890(73) S577890(74) S577890(75) S577890(76)
#undef S577890x8
#undef S577890
    virtual char Stance_FC(int owner);                                              // +0xFC
};
// The diplomacy test as an inline call (direct: eax/ecx rotation for player/info differs).
static inline int Ally577890(C_vt629C5C_Owner* p, RGE_Action_Object* o)
{
    return p->info_f0->Rel_1c(o->owner_0c->player_id);
}
static inline float Hp577890(RGE_Action_Object* o) { return o->hp_30; }
static inline T577890Type* Type577890(RGE_Action_Object* o) { return (T577890Type*)o->master_08; }
#endif

// Local view of a Get_410F20 result for the class tests of 0x577A90/0x577B30.
#include "types/game/M401930.h"
#include "sim/C_vt627094.hpp"   // folded: T406830, T52AF30Sub, T5409A0Obj, Tg403250, A405710, T52AF50Self, T577A90Obj, T57CCA0Obj
static inline RGE_Game_World* W577A90() { return g_game_6645c4->world_41C; }
static inline RGE_Action_Object* Obj577A90(int id) { return W577A90()->GetObject_5EA420(id); }

// 0x577A90 — task 0x13: a member of class 0x2B moves the group to task
// 0x14; otherwise disband once the +0xFC target is gone or has no +0x20.
static inline int Has2B_577B30(TribeTacticalAIModule* ai, T629C5CGroup* g)
{
    for (int i = 0; i < g->count_f0; i++) {
        RGE_Static_Object* o = ai->player_f4->Get_410F20(g->units_50[i]);
        if (o && o->master_08->cls_16 == 0x2b)
            return 1;
    }
    return 0;
}

// Local views for the candidate scans (0x577D20/0x577E20).
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T577D20Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    int Owner_52BDA0();
};
struct T577D20World { char pad_00[0x8c]; RGE_Game_World* objects_8c; };
struct T577D20Site { int f0; short s4; };
class T577D20Sites { public: T577D20Site* Find_5671F0(int id); };
struct T577D20Player {
    char pad_00[0x1658];
    T577D20Sites sites_1658;      // +0x1658
    char pad_1659[0x5278 - 0x1659];
    T577D20World* world_5278;     // +0x5278
};

#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
// The tile is taken from three by-value copies of the centre (x, then z, then y: sic).
static inline void Set577F10(C_vt629C38_Flags* f, int bit) { f->bits |= g_629bb8[bit]; }
static inline Vector3 Centre_577F10(T629C5CGroup* g) { return *(Vector3*)&g->f194; }

#ifndef MATCHED_NATIVE
// Point list used as path output (TPtList_4A6E60, 0x34 bytes).
class T5782D0Pts {
public:
    T5782D0Pts(int id);           // 0x4A6E60
    ~T5782D0Pts();                // 0x4A6ED0
    char pad_00[0x34];
};
// RGE_Action_Object slots +0x1CC/+0x1D0 (Path_48DC00/Line_48DCD0) with the tile point by value.
class T5782D0Path : public T57C830Path {
public:
    virtual void s1c4();
    virtual void s1c8();
    virtual int Path_1CC(Point3i p, int a, int owner, int c, int d, int e, int f, int g, int h,
                         T5782D0Pts* pts);                                          // +0x1CC
    virtual int Line_1D0(int a, float* x, float* y, T5782D0Pts* pts);              // +0x1D0
};
#endif
static inline void Wait5782D0(T629C5CGroup* g, unsigned int t) { g->sub_f8 = 1; g->time_130 = t; }
static inline void WaitB5782D0(T629C5CGroup* g, unsigned int t) { g->time_130 = t; g->sub_f8 = 1; }

// 0x578600 — point an idle 0x6D/0x6A group at the nearest recorded enemy
// (0x563200) its first unit can reach (0x4A7CC0) and start task 9.
int __cdecl sub_4A7CC0(RGE_Action_Object* a, RGE_Action_Object* b, Vector3 pa, Vector3 pb, float range,
                       int c, int d, int e, int f, int g, int h);

// 0x5787C0 — group task driver. Pass 1: idle (task 0/1) attack groups that
// are full, gathered (0x571540) and flagged start their attack task (0x69 ->
// 8, 0x6A -> 9, 0x68 -> 1); the others regroup (task 7). Pass 2: busy groups
// that have no target yet pick one (0x69: up to 5 candidates from 0x55EB60
// the leader can reach; 0x6A: nearest recorded enemy site it can path to);
// task 6 groups re-check their target; tasks 8/9 drop a lost or captured
// (0x581510) target and 9 re-aims at a closer site.
// WIP: full size, all blocks and calls in place (norm diff ~240 of 600 lines,
// mostly register/slot choice). Open: (1) pass 1 lays the 0x69/0x6A/0x68
// state block before the regroup (task 7) call, the original after it (no
// if/else/goto/inline-helper spelling changed it); (2) the original keeps
// 9 in ebp for pass 1 and per-block zero registers in pass 2 (found = ebp,
// xor ebx/ebp before the NthUnit(0) pushes) where ours registers 1 (ebx) and
// -1 (ebp) for the whole pass; (3) after `g->sub_f8 = 6` the original
// reloads sub_f8 for the 0x570BF0 call (ours pushes 6; a volatile read
// reproduces it, so something in the original defeats store forwarding);
// (4) frame 0x68 vs 0x70 (two dword slots missing).
extern unsigned int g_629cf8;   // 0x629CF8 group-ready flag mask
// logic-check 2026-12-16: imms 1/0 = codegen: frame size (0x70 vs ours 0x68)
// 2026-12-21 wave 3 (158 -> 122): the Pick_55EB60 a/b out-params are floats (header said int*).
// 2026-12-21 wave 3 (122 -> 98): (3) fixed: `g->sub_f8 = 6` through an inline setter; C2 then reloads sub_f8
// for the 0x570BF0 call like the original (the store and the load no longer share a base expression).
// Pass-1 tail shapes (continue/if-ok/switch) unchanged at 98.
// 2026-12-21 wave 6 (98 -> 96): the task-8 target id named before the Get_410F20 call (argloc sweep).
static inline void SetSub_5787C0(T629C5CGroup* h, int v) { h->sub_f8 = v; }
static inline int AcG5787C0_10(TacticalAIGroup* p) { return p->f_fc; }
static inline C_vt629C5C_Owner* AcG5787C0_31(TribeTacticalAIModule* p) { return p->player_f4; }

// Local views for 0x57B7B0.
class T57B7B0Action { public: int Id_412BD0(); };
class T57B7B0Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    char pad_0c[0x40 - 0x0c];
    float z_40;                   // +0x40
    float f44;                    // +0x44
    T57B7B0Action* Owner_52BDA0();
    float Dist_52B510(float x, float y, float z);
};

static inline int ContainsRef(T629C5CList& l, const int& v)
{
    for (int k = 0; k < l.count && k < l.cap; k++)
        if (l.data[k] == v)
            return 1;
    return 0;
}

// 0x579070 — prune the unit lists: idle +0xF8 units (speed 0, hp > 0, not
// busy, state <= 2) not yet in +0xCC8 get a site through 0x566C80 (notify
// slot +0x40 and remember them in +0xCC8) or order 0x64; those whose
// action 0x2BC lost its target get order 0x64 too. Dead or action-less
// units leave +0xF8/+0x118/+0x138 (0x575C20). Groups 0x68 in task 10 reset
// when their partner group is gone, else promote the partner from 0xE to
// 0xD once its leader holds units.
#include "sim/C_vt627094.hpp"   // folded: T579070F, T579070U
#include "ui/T49AD80List.hpp"

typedef void (__cdecl *FnLog579600)(void* self, const char* fmt, int id);

// 0x579640 — 239-entry bounded dword table.
#include "sim/S579640.hpp"

// 0x579AF0 — notification handler: site flags (0x6C..0x6E, 0x72/0x73), dropsite
// recheck (0x68), retarget a building's attacker (0x88) and the big "unit id was
// attacked by other" case 0x201: remember the victim, update diplomacy toward
// the attacker's player, send the nearest defence group or, failing that, every
// candidate in +0xCB8 that can reach the attacker (time-boxed by world +0x24).
// Notes: the accessors are macros (inline helpers exhaust VC6's inline budget here
// and the list AddUnique/Grow stop inlining); case 0x88 written before 0x201 in
// source (body order puts it after) fixes its register rotation.
#ifndef MATCHED_NATIVE
// local view kept: unit-AI (+0x6C) vtable slots +0x4C/+0xC0 are not modelled in a header.
class T579AF0Act {
public:
#define S579AF0(n) virtual void s##n();
    S579AF0(00) S579AF0(01) S579AF0(02) S579AF0(03) S579AF0(04) S579AF0(05) S579AF0(06)
    S579AF0(07) S579AF0(08) S579AF0(09) S579AF0(0a) S579AF0(0b) S579AF0(0c) S579AF0(0d)
    S579AF0(0e) S579AF0(0f) S579AF0(10) S579AF0(11) S579AF0(12)
    virtual int Can_4C(RGE_Action_Object* t);                                   // +0x4C
    S579AF0(14) S579AF0(15) S579AF0(16) S579AF0(17) S579AF0(18) S579AF0(19) S579AF0(1a)
    S579AF0(1b) S579AF0(1c) S579AF0(1d) S579AF0(1e) S579AF0(1f) S579AF0(20) S579AF0(21)
    S579AF0(22) S579AF0(23) S579AF0(24) S579AF0(25) S579AF0(26) S579AF0(27) S579AF0(28)
    S579AF0(29) S579AF0(2a) S579AF0(2b) S579AF0(2c) S579AF0(2d) S579AF0(2e) S579AF0(2f)
#undef S579AF0
    virtual int M_C0(int id, int a);                                     // +0xC0
};
#define Own579AF0(o) ((C_vt629C5C_World*)(o)->owner_int_0c)
#define Type579AF0(o) ((RGE_Master_Static_Object*)(o)->master_08)
#define Act579AF0(o) (((T629C5CUnit*)(o))->Get_52BDA0())
#endif
#undef Own579AF0
#undef Type579AF0
#undef Act579AF0

// 0x57BA60 — is unit id's current action of the given kind?
struct T57BA60Retask { char pad_00[0x8c]; C_vt629C5C_Clock* objects_8c; };

// Same object as S576120 / S574CA0 (Update_576120 calls Step_57BAC0 and
// Try_57C0D0 on its this). Kept as its own struct so the shared S576120 layout is
// not disturbed. ents[] at +0x564 is a table of (unit id, slot 0..3, ...);
// counts/want at +0xCE8/+0xCF8 are per-slot current and target totals.
struct S57BAC0Ord {
    int Kind_5BF820();
    int Val_412C00();
    int Order_412BD0();
    int Get_5BFA50();
};
#define S57BAC0_V4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
struct S57BAC0Obj {
    S57BAC0_V4(0) S57BAC0_V4(1) S57BAC0_V4(2) S57BAC0_V4(3) S57BAC0_V4(4) S57BAC0_V4(5) S57BAC0_V4(6)
    S57BAC0_V4(7) S57BAC0_V4(8) S57BAC0_V4(9) S57BAC0_V4(10) S57BAC0_V4(11) S57BAC0_V4(12)
    virtual void V13a(); virtual void V13b();
    virtual S57BAC0Obj* Target_d8();
    int f4;                 // +4
    RGE_Master_Static_Object* type_8;    // +8
    char pad_0c[0x44 - 0xc];
    float f44;              // +44
    S57BAC0Ord* Order_52BDA0();
    unsigned char Side_52BEA0();
};
#undef S57BAC0_V4
struct S57BAC0Game { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct S57BAC0Player { char pad_00[0xf0]; S57BAC0Game* game_f0; S57BAC0Obj* Get_410F20(int id); };
struct S57BAC0Pt { int x; int y; };
struct S57BAC0Node {
    char pad_00[0x38];
    S57BAC0Node* next;      // +38
    char pad_3c[4];
    int f40;                // +40
    char pad_44[4];
    int type_48;            // +48
    char pad_4c[0xf8 - 0x4c];
    int owner_f8;           // +F8
    char pad_fc[0x114 - 0xfc];
    float x_114;            // +114
    float y_118;            // +118
    char pad_11c[0x128 - 0x11c];
    int f128;               // +128
    int Id_570AA0(int a);
};
struct S57BAC0Ent { int id; int slot; int f8; int fc; int val; int f14; };
struct S57BAC0Arr {
    int* data; int count; int limit; int cap;
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
};
struct S57BAC0Quad {
    int v[4];
    void Clear() { for (int k = 0; k < 4; k++) v[k] = 0; }
    int Sum() { int s = 0; for (int i = 0; i < 4; i++) s += v[i]; return s; }
};

class S57BAC0 {
public:
    char pad_00[0xf4];
    S57BAC0Player* player_f4;     // +F4
    char pad_f8[0x37c - 0xf8];
    int b37c, b380, b384, b388;   // +37C
    char pad_38c[0x418 - 0x38c];
    int a418, a41c, a420, a424;   // +418
    char pad_428[0x564 - 0x428];
    S57BAC0Ent ents[(0xa14 - 0x564) / 0x18]; // +564
    int a14;                      // +A14
    int a18;                      // +A18
    S57BAC0Node head;             // +A1C
    char pad_b48[0xcc8 - 0xb48];
    S57BAC0Arr known;             // +CC8
    int order[4];                 // +CD8
    S57BAC0Quad counts;                // +CE8
    S57BAC0Quad want;             // +CF8
    char pad_d08[0xec8 - 0xd08];
    int ec8;                      // +EC8
    void Step_57BAC0();
    int Try_57C0D0(int id, unsigned long t0);
    int Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried);
    S57BAC0Node* Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side);
    char Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0);
};

// 0x57C4D0 — place the next build-list node: take one (0x54FED0) if none is
// given, find its spot (0x550C70), pick a builder (nearest when id = -1)
// and, if it can path there (0x4A8010), mark the node started, make the
// builder busy (+0xCC8) and hand the order to the retasker (vtable +0x158).
class T57C4D0Retask {
public:
#define S57C4D0(n) virtual void s##n();
    S57C4D0(00) S57C4D0(01) S57C4D0(02) S57C4D0(03) S57C4D0(04) S57C4D0(05) S57C4D0(06) S57C4D0(07)
    S57C4D0(08) S57C4D0(09) S57C4D0(0a) S57C4D0(0b) S57C4D0(0c) S57C4D0(0d) S57C4D0(0e) S57C4D0(0f)
    S57C4D0(10) S57C4D0(11) S57C4D0(12) S57C4D0(13) S57C4D0(14) S57C4D0(15) S57C4D0(16) S57C4D0(17)
    S57C4D0(18) S57C4D0(19) S57C4D0(1a) S57C4D0(1b) S57C4D0(1c) S57C4D0(1d) S57C4D0(1e) S57C4D0(1f)
    S57C4D0(20) S57C4D0(21) S57C4D0(22) S57C4D0(23) S57C4D0(24) S57C4D0(25) S57C4D0(26) S57C4D0(27)
    S57C4D0(28) S57C4D0(29) S57C4D0(2a) S57C4D0(2b) S57C4D0(2c) S57C4D0(2d) S57C4D0(2e) S57C4D0(2f)
    S57C4D0(30) S57C4D0(31) S57C4D0(32) S57C4D0(33) S57C4D0(34) S57C4D0(35) S57C4D0(36) S57C4D0(37)
    S57C4D0(38) S57C4D0(39) S57C4D0(3a) S57C4D0(3b) S57C4D0(3c) S57C4D0(3d) S57C4D0(3e) S57C4D0(3f)
    S57C4D0(40) S57C4D0(41) S57C4D0(42) S57C4D0(43) S57C4D0(44) S57C4D0(45) S57C4D0(46) S57C4D0(47)
    S57C4D0(48) S57C4D0(49) S57C4D0(4a) S57C4D0(4b) S57C4D0(4c) S57C4D0(4d) S57C4D0(4e) S57C4D0(4f)
    S57C4D0(50) S57C4D0(51) S57C4D0(52) S57C4D0(53) S57C4D0(54) S57C4D0(55)
    virtual void Build_158(int id, int type, float x, float y, int node);   // +0x158
    S57C4D0(57) S57C4D0(58) S57C4D0(59) S57C4D0(5a) S57C4D0(5b) S57C4D0(5c) S57C4D0(5d)
    S57C4D0(5e) S57C4D0(5f) S57C4D0(60) S57C4D0(61)
#undef S57C4D0
    virtual void Assign_188(int id, int b, int c, float x, float y);       // +0x188
};

#ifndef MATCHED_NATIVE
// Local views for 0x57CCA0: the chosen resource object and the retasker's +0x188 slot.
class T57CCA0Retask {
public:
#define S57CCA0(n) virtual void s##n();
#define S57CCA0x8(n) S57CCA0(n##0) S57CCA0(n##1) S57CCA0(n##2) S57CCA0(n##3) S57CCA0(n##4) \
    S57CCA0(n##5) S57CCA0(n##6) S57CCA0(n##7)
    S57CCA0x8(0) S57CCA0x8(1) S57CCA0x8(2) S57CCA0x8(3) S57CCA0x8(4) S57CCA0x8(5)
    S57CCA0x8(6) S57CCA0x8(7) S57CCA0x8(8) S57CCA0x8(9) S57CCA0x8(a) S57CCA0x8(b)
    S57CCA0(c0) S57CCA0(c1)
#undef S57CCA0x8
#undef S57CCA0
    virtual void Gather_188(int id, int target, int owner, float a, float b);          // +0x188
};
#endif

// 0x57D850 — order the unit to (x, y) (0x57BED0) or to attack target
// (order 0x2BC), marking the a/b waypoints (16-byte x/y records) first.
// WIP (parked): only the inlined +0xCC8 Grow differs. Target-local GrowT with
// `int cap32 = l.cap + 32; nc = (cap32 > n) ? cap32 : n;` gets nc=ebx/p=edi and
// only 2 diff: the lea [ecx+0x20] is hoisted before cmp eax,ecx/jl (orig computes
// it after the branch). Moving cap32 into the else branch (block-scoped or
// assigned after the branch) keeps the lea after the branch but swaps roles or
// adds ecx/mov ebx (16 diff, +16 bytes). Tried earlier: p-first decl, split/merged
// helper, store order, cond flips, waypoint loop forms, manual inline, NewCap/Max
// helper, goto/||, inverted test. Shared helper priority forcing (_nc$/_p$) fixes
// target but breaks ~10 TU neighbors.
// prio scan 2026-12-17 (docs/prio_scan.md): nc must fall below the loop piece of p
// (31 -> 23); comparing cap + 32 itself instead of re-reading nc does it (as in
// the matched 0x440A20): 10 -> 3. Left: the original computes cap+32 in the dying
// ecx and copies it (`add ecx,20; cmp; mov ebx,ecx`), ours `lea ebx`; c/ternary/
// += spellings all coalesce the same way.
// 2026-12-21: the line above reads the diff backwards (left = original): the ORIGINAL is
// `lea ebx,[ecx+0x20]; cmp ebx,eax; jg; mov ebx,eax` and ours (this form) the add ecx/mov ebx copy.
// `else { nc = l.cap + 32; if (nc <= n) nc = n; }` gives the original's shape with only nc/p swapped
// (edi/ebx, blk 10): prio nc 31 vs p 23 (prio.sh: loop body block N=3, p +12 / nc -6). The add/copy
// form is kept for its lower number (3). 0x56E5E0 is the real add/copy case.
struct T57D850Pt { float x; float y; int f8; int fc; };

// 0x57DE40 — rebuild the group set: disband empty groups, make a 0x6D
// group per unit in +0xCB8, then grow/shrink the 0x65 groups to
// ceil(candidates / sn[43]) (max sn[42]) and the 0x64 groups to
// ceil(rest / sn[16]) (max sn[36]; size sn[16] + rand % (sn[98] + 1),
// max sn[26]). A busy 0x64 group (flags & g_629d04) stops the shrink.
// Matched with the 0x57E780 shapes: Add copies its argument into a local
// before the Contains call (scratch rotation), the target copy goes through
// an inline float setter (fld/fstp for y/z), each ceil is an inline helper
// whose int parameter gives the spilled fild temp (and the
// count - want*sn subtraction the original recomputes), and the disbanded id
// is read into a local.
#ifndef MATCHED_NATIVE
extern unsigned int g_629d04;
struct T57DE40List : T629C5CList {
    T57DE40List() { data = 0; count = 0; limit = 0; cap = 0; }
    ~T57DE40List() { if (data) sub_5F90B0(data); }
    int Add(int v)
    {
        int t = v;
        if (Contains_567FC0(t) == 1)
            return 0;
        if (count > cap - 1)
            Resize_440A20(count + 1);
        data[count] = t;
        count++;
        return 1;
    }
};
#endif

// Unit-grouping helper object at 0x665660 (0x43EC00/0x43EC20/0x43F460).
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac;
extern unsigned int g_629d04;

// Group deletion goes through the group's virtual deleting destructor (slot 0).
class T57FCD0Del { public: virtual void Delete(int flags); };

#undef Own579AF0
#undef Type579AF0
#undef Act579AF0
#undef S57BAC0_V4

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "app/C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "app/C_vt61D704.hpp"
#include "app/C_vt61D6C8.hpp"
#include "app/C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;

#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int HasActionType_4060B0(int a1);
};

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Prepend_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Append_405F50(int a1);     // unresolved callee at 0x405F50
};

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

#ifndef MATCHED_NATIVE
// 0x407DC0 — unit destructor body: delete the +0x130 action list, then the
// base 0x48C1F0. Real C++ dtor (EH state 0), named by class suffix.
class L407DC0 {
public:
    virtual ~L407DC0();
};
class B407DC0 {
public:
    ~B407DC0();                   // 0x48C1F0
    virtual void V0();
};
class T_407DC0 : public B407DC0 {
public:
    ~T_407DC0();
    char pad_04[0x130 - 4];
    L407DC0* list_130;            // +0x130
};
#endif

extern float g_6611fc;

// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

// 0x408A00 — vtable +0x164: is the unit idle? With a resolved target (+0x78)
// its +0x33C must be -1; else the current action's state (+0x0C) is one of
// 0/1/2/3/13/14, or it is a targetless type 107 action at time -1.
struct T408A00Unit {
    char pad_00[0x33c];
    int field_33c;
};
#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World
struct T408A00Owner {
    char pad_00[0x8c];
    RGE_Game_World* world_8c;
};
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual RGE_Static_Object* V4C();    // +0x4C (the action's target: RGE_Action::Target_409E20)
};
class T408A90List {
public:
    T408A90Entry* CurrentAction_406170();
};

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};

#ifndef MATCHED_NATIVE
// Actions queued by 0x408200 (both 0x44 bytes): 0x407460 move to an object,
// 0x4073F0 move to a point.
class N61CE24MoveObj {
public:
    N61CE24MoveObj(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    char pad_00[0x44];
};
class N61CE24MovePt {
public:
    N61CE24MovePt(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
#endif

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

struct T4080A0Diplo {
    char pad_00[0x70];
    float f70;                    // +0x70
};
struct T4080A0Task {
    char pad_00[6];
    short type_06;                // +0x06
    char pad_08[0x24 - 8];
    float f24;                    // +0x24
};

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
extern double g_621d30;
extern float g_62117c;

// 0x48C430 — vtable load slot (base load of the 0x48C860 save): reset via
// 0x492340, base load 0x41A280, +0x4E = 0x1E, the movement fields, the +0x108
// path chain (each node new'd and loaded through 0x4A6C90, linked in front),
// the +0x10C path and +0x110 mover (presence flags, version >= 10.1), the
// three vectors, +0x114, the +0xD8 record array (grown by 0x48E4F0) and the
// version-gated +0x118/+0x11C/+0x128 fields. Returns 0 when an allocation fails.
struct T48C860Vec {
    float x, y, z;
    T48C860Vec() : x(0), y(0), z(0) {}
};
class T48C860Path {
public:
    char pad_00[4];
    T48C860Path* next_04;         // +0x04
    char pad_08[0x34 - 8];
    T48C860Path();                // 0x4A6930
    void Load_4A6C90(int fd);
    void Save_4A6BF0(void* fd);
};
class T48C860Mover {
public:
    T48C860Vec vel;               // +0x00
    T48C860Vec acc;               // +0x0C
    T48C860Mover();               // 0x4A68A0
};

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;

// 0x48CC70 — vtable +0x2F0: turn toward a unit / point. True when already
// facing it (delta within [c5a4, c588]). With no turn rate (type +0xD0) snap
// to it; else turn one facing step per rate interval of world time.
// Remaining diff (x87 scheduling only): snap path, the original stores +0xB8
// after the < 0 compare (fcom; fst) with no fxch; step path, it computes the
// step once before the d < 0 branch (fsubr/fadd [+0xB8]) and hoists the
// fld +0xB8 shared by the wrap arms. Tried: a double step local, a float
// temp for the snap value, field = field + c / c + field forms.
// W6-3: `double d` fixes the snap-path fxch and the step block shape but turns
// every d compare into `fcom qword` (original: dword), so d is a float the
// original keeps on the x87 stack; (c / n) * d order, float-global compares
// and a double step local before the branch did not close it either.
// W8 (float d): (c/n)*d, a separate d2 for the second Diff, a ternary
// `angle = d < 0 ? angle - c/n : angle + c/n` keep the fxch and the per-arm
// step; float/double step locals spill d to memory. Park.
struct T48CC70Gfx { char pad_00[0x60]; short field_60; };
struct T48CC70Type { char pad_00[0xd0]; float rate_d0; };
struct T48CC70Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
extern float g_61c588;
extern float g_61c5a4;
extern float g_61e158;

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
extern float g_620b10;

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_0c)

#undef UNIT
#undef OWNER

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_object_manager_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map {
public:
    int Mark_49BCA0(RGE_Action_Object* u, char v);
    int Color_49C070(void* p);                          // 0x48D580
    void Set_49C270(unsigned char a, int* b, int c);    // 0x48D580
    void Set_49C2F0(unsigned char on, float v);         // 0x48D580
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     void** hits, int max, int p9, int p10, int p11);
    char pad_00[8];
    int w_08;                     // +0x08 map width
    int h_0c;                     // +0x0C map height
    char pad_10[0x1c - 0x10];
    unsigned int** rows_1c;       // +0x1C per-tile visibility bits
    char pad_20[0x1b8 - 0x20];
    class T48D8D0Obst* obst_1b8;  // +0x1B8 (0x48D8D0)
};
extern T48D550Map* g_object_manager_66db74;

// 0x48D580 — vtable +0x134: can this unit stand at (x, y)? The tile must be
// on the map and visible to the owner; then scan the obstruction map with
// the unit's radius (type +0x34), ignoring the unit itself.
// Remaining diff: the original loads the colour index (type +0x6E) before the
// owner chain +0x0C->+0x8C->+0x60; ours loads the chain first. Tried: a local
// int/short index, *(i + tab), an inline Get(i) on the table holder, an inline
// index getter on the type.
// Sweep 2: caching the player (`pl`) gives the original's registers (index in
// edx, chain in eax; 28 -> 24 diff lines) but VC6 then interleaves the two
// load chains; idx-first locals, inline Get on the owner, idx[tab], byte-
// offset forms and a cached type local do not separate them.
// W8 sched.sh: table chain prio 72 > index chain 70 (one load longer), so any
// source shape with the same IL loads the chain first; inline TabAt(idx, owner)
// is worse. Recommend park.
struct T48D580Owner { char pad_00[0x8c]; RGE_Game_World* f8c; };
extern int g_66dfd4;
extern int g_66e3f4;
extern void* g_66e380[];

// 0x48D680 — vtable +0x130: 0x48D580 with a caller-supplied ignore list
// (ids, n), else just the unit's owner.
// Remaining diff: same as 0x48D580 (the original loads the colour index
// before the owner chain); the rest matches.
// W8: not retried (scheduler priority, see 0x48D580). Park with 0x48D580.
extern int g_66dfcc;
#endif

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48DC00Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// Point list (TPtList_4A6E60, 0x34 bytes) used as path output.
class T48D8D0Pts {
public:
    T48D8D0Pts(int id);           // 0x4A6E60
    ~T48D8D0Pts();                // 0x4A6ED0
    void Len_4A70C0();            // 0x4A70C0 computes +0x18
    Vector3 GetAt_4A6EE0(int i);
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[0x18 - 0x10];
    float len_18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
};
class T48D8D0Obst {
public:
    void Set_494A80(int a1, int* ids, int n, int c);
    int Find_496480(float x0, float y0, float r, float x1, float y1, int id, float a2, int c,
                    T48D8D0Pts* pts, int z0, int a10, int z1, int z2, int one);
};
#include "ui/C_vt622368.hpp"   // folded: T48D8D0Owner
extern int g_66dfc0;

class T48DA30Zone {
public:
    unsigned char Get_5EC090(int x, int y);
    int Check_5EC0B0(int x0, int y0, int x1, int y1, int a5, int a6);
};
class T48DA30Zones {
public:
    void Make_5EC5D0(void* p, int a2, int* out);
    T48DA30Zone* Get_5EC6E0(int id);
};
struct T48DA30Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct T48DA30Out { int f0; int f4; };
class T4A83B0Finder {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Action_Object* u, int a6, int a7,
                              int a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
extern T4A83B0Finder g_66FA50;

extern int g_73e28c;
extern int g_73e290;
extern int g_73e294;

#endif

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48E120Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
class T48E6A0Pts {
public:
    float Dist_4A71D0(Vector3 p);
};
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.
#ifndef MATCHED_NATIVE
class T48E5C0Pts {
public:
    void Copy_4A72F0(T48D8D0Pts* dst);
};
#endif

// 0x48E9F0 — vtable +0x210: world time at the end of the path (sum over all
// path nodes' point coordinates, plus +0x114).
struct T48E9F0Node {
    char pad_00[4];
    T48E9F0Node* next_04;         // +0x04
    char pad_08[0x10 - 8];
    class T48E9F0Pts* pts_10;     // +0x10
    int id_14;                    // +0x14
};
class T48E9F0Pts {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
struct T48E9F0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
struct T48EAE0Flags {
    unsigned int v;
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(int a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
class T48EAE0Path {               // 0x34 bytes
public:
    T48EAE0Path();                // 0x4A6930
    char pad_00[4];
    int f04;                      // +0x04
    int f08;                      // +0x08
    int mode_0c;                  // +0x0C
    T48EAE0Pts* pts_10;           // +0x10
    char pad_14[4];
    int f18;                      // +0x18
    int state_1c;                 // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
    char pad_28[0x34 - 0x28];
    void Reset_4A6990();
    void Set_4A6AC0(T48EAE0Pts* p, int a5, int a1);
    void Set_4A6B10(T48EAE0Pts* p);
    void M_4A6B50(int a, int b);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }

// 0x48F230..0x48F3C0 — vtable +0x260..+0x26C: get/set the position and
// velocity of the +0x110 movement record (allocated on the first non-zero).
class T48F490Path {
public:
    float f[6];
    T48F490Path();                // 0x4A68A0
};

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
struct T48F990Obj {               // object found by the obstruction scan
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Static_Object* master_08;     // +0x08
};
struct T48F990Hit { char pad_00[8]; T48F990Obj* obj_08; };
class T48F990Quad {
public:
    unsigned char FindPath_483F00(T48EAE0Pts* path, float sx, float sy, float gx, float gy,
                                  float r1, float r2, int unused, int nblk, int* blk);
};
class T48F990Quads {
public:
    T48F990Quad* GetQuadtree_487370(RGE_Master_Static_Object* m);
};
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
class T48F990Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r, int target,
                              float* len, int a9, int a10, T48EAE0Pts* path, char a12);
};
extern T48F990Finder g_66fa50;
extern unsigned int g_6219b0;
extern int g_64d4dc;
extern int g_64d4e0;
extern int g_64d4e4;
extern float g_653268;
extern int g_66e3fc;
extern int g_66dfe4[128];
extern int g_66dbc0[256];
extern Vector3 g_66f630;
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((RGE_Game_World*)owner_0c->world_8c)
#define CLS48(o) (((RGE_Master_Static_Object*)(o)->master_08)->cls_16)
static inline RGE_Game_World* W48() { return g_game_6645c4->world_41C; }
struct V48F990 : Vector3 {
    V48F990() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
#undef P48
#undef OW48
#undef CLS48
#endif

#ifndef MATCHED_NATIVE
// 0x4915B0 — push the candidate position *pos out of every unit found by the
// last obstruction scan (g_66e380[0..g_66e3f4)) along the line from the
// unit's position (+0xE4); returns the number of pushes (*pos updated when > 0).
struct T4915B0Node { char pad_00[4]; int id_04; };
struct T4915B0Hit { char pad_00[8]; T4915B0Node* node_08; };
#endif

// Unit type at [this+0x08]: slot +0x58 gives the turn rate.
class T491AA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15();
    virtual float TurnRate();              // +0x58
};

// 0x491CA0 — vtable +0x2B8: movement record speed (+0x08) scaled by the unit
// type's slot +0x48 over slot +0x4C; 0 without a record.
class T491CA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11();
    virtual float V48();          // +0x48
    virtual float V4C();          // +0x4C
};

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Distance from the unit to a point (0x52B510) and the map size behind the
// owner (+0x0C -> +0x8C world -> +0x34 map).
struct T4926B0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
class T4926B0Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20();
    virtual char Blocked_24(int owner, float x, float y, float z, int a5, int a6, int a7,
                            int a8, int a9, int a10, RGE_Action_Object* u, int a12);
};

class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};

class Td532eb0 {
public:
    void Other_532eb0();
};
#include "sim/C_vt627844.hpp"

// sub_5336C0 (VA 0x5336C0) - TRIBE_Combat_Object slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class TRIBE_Combat_Object;
class T5336C0Vt {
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
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void V330(float x, float y, float z, TRIBE_Combat_Object* o, int a, int b);  // +0x330
};

class Td55cd10 {
public:
    void Other_55cd10();
};

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).
#ifndef MATCHED_NATIVE
class B53CBC0 {
public:
    B53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B53CBC0();
    virtual void V0();
    void Init_526E10(int a1, int a2, int a3, int a4, int a5);
};
class T_53CBC0 : public B53CBC0 {
public:
    T_53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);
};
#endif

// 0x5274A0 — vtable +0x234: allocate a growable pointer list (8, step 8).
class T5274A0List {               // 0x14 bytes
public:
    T5274A0List(int n, int grow); // 0x49AD80
    void** items_00;
    int count_04;
    int cap_08;
    int grow_0c;
    char flag_10;
};

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

#ifndef MATCHED_NATIVE
WIP_FUNC(0x571760)
T_571760::T_571760(int a, int b)
    : B_571760(a, b), f0f0(0), f0f4(0), recCount_a14(0), fa18(0),
      next_group_id_c74(0), group_count_c78(0), fc7c(0), fc80(0), fc84(0), fc88(0), fc8c(0),
      fc90(0), fc94(0), fd08(0), step_d0c(0), fd30(0), fd34(0),
      fea0(-1), fea4(-1), fea8(-1), feac(0), feb0(0), feb4(0), feb8(0), febc(0), fec0(0),
      fec4(0), fec8(0), fecc(0), f1074(0), f1084(0), f1088(0),
      f1090(0), f1094(0), f1098(0), f109c(0)
{
    int i;
    for (i = 0; i < 4; i++) {
        fcd8[i] = i;
        fcf8[i] = 0;
        fce8[i] = 0;
        fd10[i] = 0;
        fd20[i] = 0;
    }
    for (i = 0; i < 0xef; i++)
        sn_1a8[i] = -1;
    for (i = 0; i < 9; i++)
        fefc[i] = 0;
    for (i = 0; i < 50; i++) {
        recs_564[i].id = -1;
        recs_564[i].f4 = -1;
        recs_564[i].f8 = -1;
        recs_564[i].fc = -1;
        recs_564[i].f10 = -1;
    }
    groups_a1c.next_38 = &groups_a1c;
    groups_a1c.prev_3c = &groups_a1c;
    fd38[0x43] = 0;
    fed0[10] = 0;
    nodes_f30.next_11c = &nodes_f30;
    nodes_f30.prev_120 = &nodes_f30;
    list_1054.count = 0;
    list_1064.count = 0;
}
#endif

MATCH_FUNC(0x571B50)
TribeTacticalAIModule* TribeTacticalAIModule::D_571B50(int flags)
{
    ((Td573360*)this)->Other_573360();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

WIP_FUNC(0x571B70)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
T_571B70::T_571B70(int player, int fd)
    : B_571B70(0, player), f0f0(0), f0f4(0), fc80(0), fd08(0), step_d0c(0), fd30(0), fd34(0),
      fea0(-1), fea4(-1), fea8(-1), feac(0), feb0(0), feb4(0), feb8(0), febc(0), fec0(0),
      fec4(0), fec8(0), fecc(0), f1074(0),
      f1098(0), f109c(0)
{
    int n;
    int i;
    int v;
    int j;
    groups_a1c.next_38 = &groups_a1c;
    groups_a1c.prev_3c = &groups_a1c;
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_f8.AddUnique(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_108.AddUnique(v);
    }
    sub_4BE980(fd, &recCount_a14, 4);
    sub_4BE980(fd, &fa18, 4);
    if (g_6611fc >= 7.19f) {
        sub_4BE980(fd, recs_564, 0x4b0);
    } else if (g_6611fc >= 7.17f) {
        for (i = 0; i < 50; i++) {
            int t[5];
            sub_4BE980(fd, t, 0x14);
            recs_564[i].id = t[0];
            recs_564[i].f4 = t[1];
            recs_564[i].f8 = t[2];
            recs_564[i].fc = t[3];
            recs_564[i].f10 = t[4];
            recs_564[i].time_14 = 0;
        }
    } else {
        for (i = 0; i < 50; i++) {
            int t[5];
            sub_4BE980(fd, t, 0x10);
            recs_564[i].id = t[0];
            recs_564[i].f4 = t[1];
            recs_564[i].f8 = t[2];
            recs_564[i].fc = t[3];
            recs_564[i].f10 = -1;
            recs_564[i].time_14 = 0;
        }
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_118.AddUnique(v);
    }
    if (g_6611fc >= 2.3f) {
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++) {
            sub_4BE980(fd, &v, 4);
            list_128.AddUnique(v);
        }
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_138.AddUniqueR(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_148.AddUnique(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_158.AddUniqueR(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_168.AddUnique(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_178.AddUniqueR(v);
    }
    if (g_6611fc >= 1.4f) {
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++) {
            sub_4BE980(fd, &v, 4);
            list_188.AddUnique(v);
        }
    }
    if (g_6611fc >= 10.96f) {
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++) {
            sub_4BE980(fd, &v, 4);
            list_198.AddUniqueR(v);
        }
    }
    sub_4BE980(fd, &n, 4);
    for (j = 0; j < n; j++)
        sub_4BE980(fd, &sn_1a8[j], 4);
    for (j = n; j < 0xef; j++)
        sn_1a8[j] = -1;
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_c98.AddUniqueR(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_ca8.AddUnique(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_cb8.AddUniqueR(v);
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        sub_4BE980(fd, &v, 4);
        list_cc8.AddUnique(v);
    }
    for (i = 0; i < 4; i++)
        sub_4BE980(fd, &fce8[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BE980(fd, &fcf8[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BE980(fd, &fcd8[i], 4);
    if (g_6611fc < 11.02f) {
        for (i = 0; i < 4; i++)
            sub_4BE980(fd, &v, 4);
    }
    for (i = 0; i < 4; i++)
        sub_4BE980(fd, &fd10[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BE980(fd, &fd20[i], 4);
    if (g_6611fc < 11.02f) {
        for (i = 0; i < 4; i++)
            sub_4BE980(fd, &v, 4);
    }
    sub_4BE980(fd, &next_group_id_c74, 4);
    sub_4BE980(fd, &group_count_c78, 4);
    for (i = 0; i < group_count_c78; i++) {
        G_571B70* g = NewGroup_57FC20(0);
        if (g)
            g->Load_56FB00(fd);
    }
    sub_4BE980(fd, &fc7c, 4);
    if (g_6611fc >= 2.4f)
        sub_4BE980(fd, &fc80, 4);
    sub_4BE980(fd, &fc84, 4);
    sub_4BE980(fd, &fc88, 4);
    sub_4BE980(fd, &fc8c, 4);
    sub_4BE980(fd, &fc90, 4);
    sub_4BE980(fd, &fc94, 4);
    if (g_6611fc >= 2.2f)
        sub_4BE980(fd, &fd08, 4);
    sub_4BE980(fd, &step_d0c, 4);
    if (g_6611fc >= 6.1f) {
        sub_4BE980(fd, &fd30, 4);
        sub_4BE980(fd, &fd34, 4);
    }
    if (g_6611fc >= 6.2f && g_6611fc < 10.93f) {
        char buf[0x158];
        sub_4BE980(fd, buf, 0x158);
    }
    memset(fd38, 0, 0x168);
    fd38[0x43] = 0;
    if (g_6611fc >= 6.3f)
        sub_4BE980(fd, &fea0, 4);
    if (g_6611fc >= 6.4f) {
        sub_4BE980(fd, &fea4, 4);
        sub_4BE980(fd, &fea8, 4);
    }
    if (g_6611fc >= 6.9f) {
        sub_4BE980(fd, &feac, 4);
        sub_4BE980(fd, &feb0, 4);
    }
    if (g_6611fc >= 6.95f) {
        sub_4BE980(fd, &feb4, 4);
        sub_4BE980(fd, &feb8, 4);
        sub_4BE980(fd, &febc, 4);
    }
    if (g_6611fc >= 7.18f)
        sub_4BE980(fd, &fec0, 4);
    if (g_6611fc >= 6.96f)
        sub_4BE980(fd, &fec8, 4);
    if (g_6611fc >= 6.98f)
        sub_4BE980(fd, &fec4, 4);
    if (g_6611fc >= 6.993f)
        sub_4BE980(fd, &fecc, 4);
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, fed0, 0x2c);
    } else {
        memset(fed0, 0, 0x2c);
    }
    fed0[10] = 0;
    if (g_6611fc >= 7.15f) {
        sub_4BE980(fd, fefc, 0x24);
    } else {
        for (i = 0; i < 9; i++)
            fefc[i] = 0;
    }
    list_1054.count = 0;
    list_1064.count = 0;
    if (g_6611fc >= 10.97f)
        sub_4BE980(fd, &f1074, 4);
    else
        f1074 = 0;
    if (g_6611fc >= 10.99f) {
        sub_4BE980(fd, &pos_1078, 0xc);
    } else {
        pos_1078.x = 0;
        pos_1078.z = 0;
        pos_1078.y = 0;
    }
    if (g_6611fc > 11.11f) {
        sub_4BE980(fd, &f1084, 4);
        sub_4BE980(fd, &f1088, 4);
        sub_4BE980(fd, &f108c, 4);
    } else {
        f1084 = 0;
        f1088 = 0;
        f108c = 0;
    }
    if (g_6611fc > 11.12f)
        sub_4BE980(fd, &f1090, 4);
    else
        f1090 = 0;
    if (g_6611fc > 11.14f)
        sub_4BE980(fd, &f1094, 4);
    else
        f1094 = 0;
}
#pragma function(memset)
#endif
#pragma function(memset)

MATCH_FUNC(0x573360)
#ifndef MATCHED_NATIVE
T_573360::~T_573360()
{
    DisbandType_57FD30(-1);
    FreeNodes_582100();
}
#endif

// 0x573680 — name of the current update step (+0xD0C).
MATCH_FUNC(0x573680)
const char* TribeTacticalAIModule::StepName_573680()
{
    switch (step_d0c) {
    case 0: return "Setup SolGroups";
    case 1: return "Eval CivDist";
    case 2: return "Task Civs";
    case 3: return "Setup BoatGroups";
    case 4: return "Fill BoatGroups";
    case 5: return "Task Boats";
    case 6: return "Fill SolGroups";
    case 7: return "Task IdleSol";
    case 8: return "Task ActSol";
    case 9: return "Check For Enemy Things In My Town";
    case 10: return "Forward Builders";
    case 11: return "Help Build";
    case 12: return "Repair";
    case 13: return "New Builds";
    case 14: return "Open Builds";
    case 15: return "Open Tasks";
    case 16: return "Relic Gathering";
    case 17: return "Gather Defense Units";
    case 18: return "Buildlist Updating";
    default: return "Invalid";
    }
}

// 0x573760 — per-tick diplomacy step: every sn[99] minutes move sn[16]/
// sn[26] by sn[93]/sn[94] (clamped to 0, sn[16] <= sn[26]); pick the target
// (0x40D030) and the ally-to-be (0x40D160) players into +0xC98/+0xCA8 and
// re-set the stance toward every other player, then run 0x574CA0.
MATCH_FUNC(0x573760)
int TribeTacticalAIModule::Update_573760(int unused)
{
    C_vt629C5C_Owner* p = player_f4;
    if (p->info_f0->clock_8c->time_10 - time_c8c > (unsigned int)(Sn(99) * 60000)) {
        if ((Sn(26) += Sn(94)) < 0)
            Sn(26) = 0;
        if ((Sn(16) += Sn(93)) < 0)
            Sn(16) = 0;
        int hi = Sn(26);
        if (Sn(16) > hi)
            Sn(16) = hi;
        if (hi < Sn(16))
            Sn(26) = Sn(16);
        time_c8c = p->info_f0->clock_8c->time_10;
    }
    p->f174c = 0;
    list_1064.Clear();
    if (player_f4->info_f0->clock_8c->time_10 / 1000 >= (unsigned int)Sn(104))
        M_580680(2);
    int target = player_f4->diplo_1348.Pick_40D030(Sn(124), Sn(128), Sn(188), Sn(195));
    int ally = player_f4->diplo_1348.Pick_40D160(Sn(124), Sn(128));
    list_c98.Clear();
    list_c98.AddUnique(target);
    list_ca8.Clear();
    list_ca8.AddUnique(player_f4->info_f0->id_9c);
    if (target != ally)
        list_ca8.AddUnique(ally);
    for (int i = 1; i < player_f4->info_f0->clock_8c->count_48; i++) {
        if (i == player_f4->info_f0->id_9c)
            continue;
        if (i == target) {
            if (player_f4->diplo_1348.M_40D230(i))
                continue;
            if (!player_f4->diplo_1348.M_40CF70(i))
                continue;
            if (player_f4->diplo_1348.Get_40CCC0(i, 0) <= 0x4a)
                continue;
            player_f4->diplo_1348.Nop_408050(i, 3);
        } else if (i == ally) {
            if (player_f4->diplo_1348.M_40D2D0(i))
                continue;
            if (!player_f4->diplo_1348.M_40CF70(i))
                continue;
            if (player_f4->diplo_1348.Get_40CCC0(i, 2) <= 0x4a)
                continue;
            player_f4->diplo_1348.Nop_408050(i, 0);
        } else if (player_f4->diplo_1348.Get_40CCC0(i, 2) > Sn(29) && player_f4->diplo_1348.M_40CF70(i)) {
            if (!player_f4->diplo_1348.M_40D2D0(i))
                player_f4->diplo_1348.Nop_408050(i, 0);
        } else {
            if (!player_f4->diplo_1348.M_40D280(i) && player_f4->diplo_1348.M_40CF70(i))
                player_f4->diplo_1348.Nop_408050(i, 1);
        }
    }
    Update_574CA0();
    list_cc8.Clear();
    return 1;
}

MATCH_FUNC(0x573CC0)
void TribeTacticalAIModule::Refresh_573CC0()
{
#ifndef MATCHED_NATIVE
    unsigned int now = g_game_6645c4->world_41C->world_time_10;
    if (now - time_1094 > 10000) {
        time_1094 = now;
        RGE_Static_Object* tgt = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
        T629C5CList* l = &list_1054;
        f1074 = 0;
        for (int i = 0; i < l->count; i++) {
            RGE_Action_Object* o = W573CC0()->GetObject_5EA420(list_1054.AtG(i));
            if (o && o->Get_52BC80()) {
                if (f1074 == 0 && tgt) {
                    float d = tgt->Dist_52B460(o);
                    if (d < Sn(74) + 4)
                        f1074 = 1;
                }
            } else {
                list_1054.RemoveValue(list_1054.AtG(i));
                i--;
            }
        }
    }
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38)
        g->Update_570150(this);
#endif
}

MATCH_FUNC(0x573F50)
void S57SetBulk::SetInt_573F50(int v)
{
    *(int*)((char*)this + 0xf4) = v;
}

MATCH_FUNC(0x573F60)
int TribeTacticalAIModule::Save_573F60(int fd)
{
    int v;
    int i;
    T629C5CGroup* g;
    v = list_f8.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_f8.count; i++) {
        v = list_f8.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_108.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_108.count; i++) {
        v = list_108.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    sub_4BEBD0(fd, &recCount_a14, 4);
    sub_4BEBD0(fd, &fa18, 4);
    sub_4BEBD0(fd, recs_564, 0x4b0);
    v = list_118.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_118.count; i++) {
        v = list_118.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_128.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_128.count; i++) {
        v = list_128.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_138.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_138.count; i++) {
        v = list_138.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_148.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_148.count; i++) {
        v = list_148.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_158.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_158.count; i++) {
        v = list_158.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_168.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_168.count; i++) {
        v = list_168.At(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_178.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_178.count; i++) {
        v = list_178.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_188.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_188.count; i++) {
        v = list_188.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_198.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_198.count; i++) {
        v = list_198.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = 0xef;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < v; i++)
        sub_4BEBD0(fd, &Sn(i), 4);
    v = list_c98.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_c98.count; i++) {
        v = list_c98.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_ca8.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_ca8.count; i++) {
        v = list_ca8.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_cb8.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_cb8.count; i++) {
        v = list_cb8.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = list_cc8.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < list_cc8.count; i++) {
        v = list_cc8.AtG(i);
        sub_4BEBD0(fd, &v, 4);
    }
    for (i = 0; i < 4; i++)
        sub_4BEBD0(fd, &fce8[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BEBD0(fd, &fce8[4 + i], 4);
    for (i = 0; i < 4; i++)
        sub_4BEBD0(fd, &fcd8[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BEBD0(fd, &fd10[i], 4);
    for (i = 0; i < 4; i++)
        sub_4BEBD0(fd, &fd20[i], 4);
    sub_4BEBD0(fd, &next_group_id_c74, 4);
    sub_4BEBD0(fd, &group_count_c78, 4);
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        g->Save_56FF90(fd);
    }
    sub_4BEBD0(fd, &fc7c, 4);
    sub_4BEBD0(fd, &fc80, 4);
    sub_4BEBD0(fd, &fc84, 4);
    sub_4BEBD0(fd, &fc88, 4);
    sub_4BEBD0(fd, &time_c8c, 4);
    sub_4BEBD0(fd, &fc90, 4);
    sub_4BEBD0(fd, &fc94, 4);
    sub_4BEBD0(fd, &fd08, 4);
    sub_4BEBD0(fd, &step_d0c, 4);
    sub_4BEBD0(fd, &fd30, 4);
    sub_4BEBD0(fd, &fd34, 4);
    sub_4BEBD0(fd, &fea0, 4);
    sub_4BEBD0(fd, &id_ea4, 4);
    sub_4BEBD0(fd, &id_ea8, 4);
    sub_4BEBD0(fd, &feac, 4);
    sub_4BEBD0(fd, &feb0, 4);
    sub_4BEBD0(fd, &feb4, 4);
    sub_4BEBD0(fd, &feb8, 4);
    sub_4BEBD0(fd, &febc, 4);
    sub_4BEBD0(fd, &fec0, 4);
    sub_4BEBD0(fd, &fec8, 4);
    sub_4BEBD0(fd, &time_ec4, 4);
    sub_4BEBD0(fd, &fecc, 4);
    sub_4BEBD0(fd, fed0, 0x2c);
    sub_4BEBD0(fd, fefc, 0x24);
    sub_4BEBD0(fd, &f1074, 4);
    sub_4BEBD0(fd, &x_1078, 0xc);
    sub_4BEBD0(fd, &phase_1084, 4);
    sub_4BEBD0(fd, &idx_1088, 4);
    sub_4BEBD0(fd, &retargeted_108c, 4);
    sub_4BEBD0(fd, &time_1090, 4);
    sub_4BEBD0(fd, &time_1094, 4);
    return 1;
}

// The case-6 tests are written `0 < f13c || 0 < f11c` (compare operand order
// moves the later SIB [ecx+edx] at +0x2F8; Scripts/permute.py).
MATCH_FUNC(0x574CA0)
int S574CA0::Update_574CA0()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    unsigned long slice = player_f4->game_f0->world_8c->scaled_ms_118;
    unsigned long start = timeGetTime();
    unsigned long now = start;
    while (now - start < slice) {
        unsigned long t0 = timeGetTime();
        int advance = 1;
        switch (step_d0c) {
        case 0:
            Regroup_57DE40();
            break;
        case 1:
            if (fc > 0)
                Plan_575F30();
            break;
        case 2:
            if ((g_game_6645c4->world_41C)->world_time_10 > 5000) {
                Update_576120(start, slice);
                if (fea0 != -1)
                    advance = 0;
            }
            break;
        case 3:
            if (f13c > 0)
                Regroup_57E780();
            break;
        case 4:
            if (f13c > 0)
                Fill_57EDF0();
            break;
        case 5:
            if (f13c > 0)
                Groups_5787C0();
            break;
        case 6:
            if (0 < f13c || 0 < f11c || f19c > 0)
                Assign_57E250();
            break;
        case 7:
            if (f13c > 0 || f11c > 0 || f19c > 0) {
                Update_576B40(start, slice);
                if (fea4 != -1)
                    advance = 0;
            }
            break;
        case 8:
            if (f13c > 0 || f11c > 0 || f19c > 0) {
                Update_576DB0(start, slice);
                if (fea8 != -1)
                    advance = 0;
            }
            break;
        case 9:
            if (f1084 == 0) {
                f1084 = 1;
                f1088 = 0;
                f108c = 0;
                M_582D30();
            }
            if (!M_582250(start, slice))
                advance = 0;
            else
                f1084 = 0;
            break;
        case 10:
            Gatherers_5767F0();
            break;
        case 11:
            if ((g_game_6645c4->world_41C)->world_time_10 >= 90000 || M_580BA0()) {
                int n;
                int have = CountTraders_583510(&n);
                int count = player_f4->ids_1990.count;
                for (int i = 0; i < count; i++) {
                    int k = i + 1;
                    if (have >= limit_1b8)
                        break;
                    S574CA0Obj* obj = ((S574CA0Obj*)player_f4->game_f0->world_8c->GetObject_5EA420(player_f4->ids_1990.At(k - 1)));
                    if (obj && obj->state_48 == 0) {
                        int busy = player_f4->Find_410F40(-1, -1, -1, 0x25a, -1, obj->id_4, -1, -1, -1, -1);
                        bool wall = obj->type_8->cls_16 == 0x1b;
                        if (!busy && (!wall || n < 2)) {
                            S574CA0Pt pt;
                            pt.x = (int)obj->x_38;
                            pt.y = (int)obj->y_3c;
                            int idx = Nearest_57B7B0(&pt);
                            if (idx != -1 && M_57C830(idx, obj) == 1) {
                                time_eb4 = player_f4->game_f0->world_8c->world_time_10;
                                if (wall)
                                    n++;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 12:
            if ((g_game_6645c4->world_41C)->world_time_10 >= 90000 || M_580BA0()) {
                if (player_f4->Count_410E10(0x25a) < limit_1b8 || fd30 || fd34) {
                    S574CA0Obj* obj;
                    if (fd34 != 1 || (obj = player_f4->Find_4111E0(3, 0x114, 1)) == 0) {
                        obj = player_f4->Find_4111E0(3, 0x52, 0);
                        if (!obj)
                            obj = player_f4->Find_4111E0(3, 0x68, 0);
                        if (!obj)
                            break;
                    }
                    if (obj->state_48 == 2 &&
                        !player_f4->Find_410F40(-1, -1, -1, 0x26a, -1, obj->id_4, -1, -1, -1, -1)) {
                        S574CA0Pt pt;
                        pt.x = (int)obj->x_38;
                        pt.y = (int)obj->y_3c;
                        int idx = Nearest_57B7B0(&pt);
                        if (idx != -1)
                            Order_57CB10(idx, obj);
                    }
                }
            }
            break;
        case 13:
            if ((g_game_6645c4->world_41C)->world_time_10 >= 90000 || M_580BA0()) {
                if (player_f4->Count_410E10(0x25a) < limit_1b8 || fd30 || fd34) {
                    if (!fd30) {
                        int r = player_f4->sub_104.Next_54FED0(0);
                        if (r && Build_57C4D0(-1, r, 0, start) == 1)
                            time_eb4 = player_f4->game_f0->world_8c->world_time_10;
                    }
                }
            }
            break;
        case 14:
            if (fe44 == 1) {
                int r = player_f4->sub_1030.M_550C70(fe5c, fe40, d38, start, 0);
                if (r && Build_57C4D0(fe40, fe5c, r, start) == 1)
                    time_eb4 = player_f4->game_f0->world_8c->world_time_10;
                if (fe44 == 1)
                    advance = 0;
            }
            break;
        case 15:
            Prune_579070();
            Rebalance_581070();
            Garrison_583930();
            break;
        case 16:
            Scan_577D20();
            Scan_577E20();
            break;
        case 17:
            if (f548 == 1)
                Rally_581F10();
            break;
        case 18:
            player_f4->sub_1658.Step_562790();
            break;
        case 19: {
            unsigned long t = timeGetTime();
            player_f4->game_f0->world_8c->SubMs_5EA290(t - start);
            last_f20 = t - t0;
            sum_f2c += last_f20;
            if (++n_f28 >= 20) {
                avg_f24 = sum_f2c / n_f28;
                sum_f2c = 0;
                n_f28 = 0;
            }
            step_d0c = 0;
            player_f4->game_f0->world_8c->NextPlayer_5EA1F0(3);
            return 1;
        }
        }
        now = timeGetTime();
        last_f20 = now - t0;
        sum_f2c += last_f20;
        if (++n_f28 >= 20) {
            avg_f24 = sum_f2c / 20;
            sum_f2c = 0;
            n_f28 = 0;
        }
        if (advance)
            step_d0c++;
    }
    player_f4->game_f0->world_8c->SubMs_5EA290(timeGetTime() - start);
    return 1;
#endif
}

// 0x5754B0 — when unit id is idle (no action, kind -1), try the eight spots
// around the box (x0,y0)-(x1,y1) two tiles out (corners, edge midpoints) and
// send it to the nearest one it can stand on (0x57BED0).
MATCH_FUNC(0x5754B0)
int TribeTacticalAIModule::MoveBeside_5754B0(int id, float x0, float y0, float x1, float y1)
{
    if (HasAction_57BA60(id, -1) != 1)
        return 0;
    T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!o)
        return 0;
    float bx = -1.0f;
    float by = -1.0f;
    float best = -1.0f;
    float x = -1.0f;
    float y = -1.0f;
    for (int i = 0; i < 8; i++) {
        switch (i) {
        case 0: x = x0 - 2.0f; y = y0 - 2.0f; break;
        case 2: x = x1 + 2.0f; break;
        case 4: y = y1 + 2.0f; break;
        case 1: case 5: x = (x0 + x1) * 0.5f; break;
        case 6: x = x0 - 2.0f; break;
        case 3: case 7: y = (y0 + y1) * 0.5f; break;
        }
        if (o->CanStand_48D580(x, y)) {
            float d = o->Dist_52B510(x, y, o->world_z_40);
            if (best == -1.0f || d < best) {
                best = d;
                bx = x;
                by = y;
            }
        }
    }
    if (best != -1.0f) {
        Order_57BED0(id, bx, by, 1.0f, 100);
        return 1;
    }
    return 0;
}

// 0x575660 — take a new unit into the AI: file its id by unit class into
// +0xF8 (class 4), +0x118 (non-combat classes), +0x198 (class 0x13) or +0x138
// (2/0x14/0x15/0x16/0x35, also sorted into +0x148..+0x178); a class-3
// building records its position at +0x1078 when it is the AI's first town
// center (0x6D) or a dock/etc. within sn[74] of it.
MATCH_FUNC(0x575660)
void TribeTacticalAIModule::Add_575660(T629C5CUnit* u)
{
    if (u->master_08->cls_16 == 4) {
        list_f8.AddUniqueR(u->id_04);
        return;
    }
    if (u->master_08->cls_16 == 0 || u->master_08->cls_16 == 0x18 || u->master_08->cls_16 == 6 || u->master_08->cls_16 == 0x19 || u->master_08->cls_16 == 0x1a || u->master_08->cls_16 == 0xc || u->master_08->cls_16 == 0x23
        || u->master_08->cls_16 == 0x17 || u->master_08->cls_16 == 0x24 || u->master_08->cls_16 == 0x1c || u->master_08->cls_16 == 0x12 || u->master_08->cls_16 == 0xd || u->master_08->cls_16 == 0x2c
        || u->master_08->cls_16 == 0x2e || u->master_08->cls_16 == 0x2d || u->master_08->cls_16 == 0x2f || u->master_08->cls_16 == 0x32 || u->master_08->cls_16 == 0x33 || u->master_08->cls_16 == 0x36
        || u->master_08->cls_16 == 0x37 || u->master_08->cls_16 == 0x39 || u->master_08->cls_16 == 0x38 || u->master_08->cls_16 == 0x2b) {
        list_118.AddUniqueR(u->id_04);
        return;
    }
    if (u->master_08->cls_16 == 0x13) {
        list_198.AddUniqueR(u->id_04);
        return;
    }
    if (u->master_08->cls_16 == 2 || u->master_08->cls_16 == 0x14 || u->master_08->cls_16 == 0x16 || u->master_08->cls_16 == 0x15 || u->master_08->cls_16 == 0x35) {
        list_138.AddUniqueR(u->id_04);
        if (u->master_08->cls_16 == 2)
            list_168.AddUniqueR(u->id_04);
        if (u->master_08->cls_16 == 0x14)
            list_178.AddUnique(u->id_04);
        if (u->master_08->cls_16 == 0x16 || u->master_08->cls_16 == 0x35)
            list_148.AddUniqueR(u->id_04);
        if (u->master_08->cls_16 == 0x15)
            list_158.AddUnique(u->id_04);
        return;
    }
    if (u->master_08->cls_16 == 3) {
        short t = u->master_08->id_10;
        if (t == 0x6d) {
            RGE_Static_Object* tc = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (tc == u || !tc)
                *(Vector3*)&x_1078 = u->Position_407CB0();
        } else if (t == 0x57 || t == 0xc || t == 0x52 || t == 0x68 || t == 0x31 || t == 0x65) {
            RGE_Static_Object* tc = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (tc && u->Dist_52B460(tc) < (float)f2d0)
                *(Vector3*)&x_1078 = u->Position_407CB0();
        }
    }
}

// 0x575C20 — drop a unit from the AI: forget it (0x57DD40), take it out of
// the first of +0xF8 / +0x118 / +0x198 / +0x138 holding it (+0x138 also
// clears it from the first of +0x148..+0x178), then from its group.
MATCH_FUNC(0x575C20)
void TribeTacticalAIModule::Drop_575C20(int id)
{
    Forget_57DD40(id);
    if (list_f8.Contains(id)) {
        list_f8.RemoveValue(id);
    } else if (list_118.Contains(id)) {
        list_118.RemoveValue(id);
    } else if (list_198.Contains(id)) {
        list_198.RemoveValue(id);
    } else if (list_138.Contains(id)) {
        list_138.RemoveValue(id);
        if (list_148.Contains_567FC0(id))
            list_148.Remove_578760(id);
        else if (list_158.Contains_567FC0(id))
            list_158.Remove_578760(id);
        else if (list_168.Contains_567FC0(id))
            list_168.Remove_578760(id);
        else if (list_178.Contains_567FC0(id))
            list_178.Remove_578760(id);
    }
    RemoveUnit_580060(id);
}

// 0x575F30 — split the +0xF8 units into the kept share (+0x110) and the
// released share (+0xA18) from the strategic numbers, then step.
// WIP: 1 scheduling diff left: the spill of n for fimul lands before the
// n>=3 jl (orig: after the fild); ralog: n is a local in eax whose home
// store sits at its def. (W5-11: the n==1 arm's `mov ecx,esi` placement is
// fixed by storing fa18 through a pointer.) Tried local/inline n, double/float
// forms, store orders, `limit = n`, one shared Log/Step tail (if/else-if/else),
// `f *= n`, n re-read as list_f8.count, inline mul/ceil helpers: no change.
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W10: block-scoped re-read of count, copy local m, `n == 1` test: no change.
// W12: no n at all (`(float)Sn(0) * list_f8.count`) still stores the fimul temp at the count load
// before jl: the conversion temp sits at the value's def in our C2; (n), (float)n, n + 0, f *= n,
// assignment-in-condition, block-scoped n, goto small: no change.
WIP_FUNC(0x575F30)
void TribeTacticalAIModule::Plan_575F30()
{
    int pct = (int)(player_f4->info_f0->ratio_88->Ratio_5DDCF0() * 100.0f);
    int sites = player_f4->sites_1658.Count_55F0E0(-1, list_c98.At(0));
    int n = list_f8.count;
    if (n >= 3) {
        float f = (float)Sn(0) * n;
        list_108.limit = (int)ceil(f * 0.01f);
        int e = M_5795E0();
        if (list_108.limit + e > Sn(18))
            list_108.limit = Sn(18) - e;
        if (Sn(3) != -1 && list_108.limit > Sn(3))
            list_108.limit = Sn(3);
        if (pct >= Sn(32) && sites > Sn(145)) {
            if (list_108.limit > Sn(35))
                list_108.limit = Sn(35);
        } else if (pct >= Sn(179)) {
            int h = list_108.limit / 2;
            if (h <= 0)
                h = 0;
            list_108.limit = h;
        }
        if (fec8 == 1)
            list_108.limit = 0;
        int r = list_f8.count - list_108.limit;
        int s5 = Sn(5);
        fa18 = r;
        if (s5 != -1 && r > s5)
            fa18 = s5;
        Log_4378C0();
        Step_57BAC0();
        return;
    }
    if (list_f8.count == 1) {
        int* k0 = &fa18;
        *k0 = 0;
        list_108.limit = 1;
        Log_4378C0();
        Step_57BAC0();
        return;
    }
    int s5 = Sn(5);
    int* keep = &fa18;
    *keep = 1;
    if (s5 != -1 && s5 < 1)
        *keep = s5;
    list_108.limit = list_f8.count - *keep;
    if (Sn(3) != -1 && list_108.limit > Sn(3))
        list_108.limit = Sn(3);
    Log_4378C0();
    Step_57BAC0();
}

// MATCH 2026-12-18: blk-near (guarded while loop form, 24 -> 2; then reloading o->f4 into id
// inside the Contains false block fixed the last Add_580A20 push order, 2 -> 0).
MATCH_FUNC(0x576120)
int S576120::Update_576120(unsigned long t0, unsigned long limit)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int id;
    int i;
    int result;
    S576120Obj* o;

    if (a.count <= 0) {
        cur = -1;
        return 0;
    }
    result = 0;
    if (cur == -1) {
        while (b.count < b.limit) {
            o = f4_->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (o) {
                S576120Pt pt;
                pt.x = (int)o->f38;
                pt.y = (int)o->f3c;
                id = PickNear_57B420(-1, &pt, 0);
            } else
                id = Pick_57B190(-1);
            if (id == -1) {
                if (a18 >= a14)
                    break;
                for (int j = 3; j > -1; j--) {
                    if (id != -1)
                        break;
                    o = f4_->Find_410F40(-1, -1, -1, 0x261, 0x25d, -1, -1, types[j], -1, 0);
                    if (!o)
                        o = f4_->Find_410F40(-1, -1, -1, 0x265, 0x25d, -1, -1, types[j], -1, 0);
                    if (o && o->f44 == 0.0f) {
                        int oid = o->f4;
                        if (!b.Contains(oid)) {
                            id = o->f4;
                            Add_580A20(id);
                        }
                    }
                }
                if (id == -1)
                    break;
            }
            if (!b.AddUnique(id))
                break;
        }
        while (b.count > b.limit && b.count > 0) {
            int v = b[0];
            b.Remove(v);
            Drop_57BE80(v, 100);
        }
        while (a14 < a18) {
            o = f4_->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (o) {
                S576120Pt pt;
                pt.x = (int)o->f38;
                pt.y = (int)o->f3c;
                id = PickNear_57B420(-1, &pt, 0);
            } else
                id = Pick_57B190(-1);
            if (id == -1)
                break;
            if (!Add_580950(id))
                break;
        }
        cur = a[0];
        if (timeGetTime() - t0 >= limit)
            return 0;
    }
    for (i = 0; i < a.count; i++)
        if (cur == a[i])
            break;
    if (i < a.count) {
    while (i < a.count) {
        int k = i + 1;
        result++;
        if (!b.ContainsRef(a.At(k - 1))) {
            if (!Try_57C0D0(a.At(i), t0)) {
                Add_580950(a[i]);
                i++;
                continue;
            }
        } else
            Hit_57BF70(a.At(i), 1);
        Step_57BAC0();
        i++;
        if (i >= a.count)
            break;
        cur = a.At(i);
        if (timeGetTime() - t0 >= limit)
            goto timeout;
    }
    }
    cur = -1;
    return result;
timeout:
    if (i > 0)
        a.At(i - 1);
    return result;
#endif
}

// 0x5767F0 — keep the gatherer groups (type 0x6B) at sn[226] units, then
// send idle ones (in the leader's region) to a free site.
// The f_fc store goes through a pointer: that lifts its scheduler priority
// above the z_a zero-extend `xor edx,edx`, as in the original.
MATCH_FUNC(0x5767F0)
void TribeTacticalAIModule::Gatherers_5767F0()
{
#ifndef MATCHED_NATIVE
    int total = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->type_48 == 0x6b)
            total += g->count_f0;
    }
    if (total < f530) {
        T629C5CGroup* ng = NewGroup_57FC20(1);
        if (!ng)
            return;
        ng->type_48 = 0x6b;
        ng->f_fc = -1;
        ng->f100 = -1;
        ng->sub_f8 = 1;
        ng->f44 = 0;
        for (int i = 0; i < f530 - total; i++) {
            ng->AddUnit_570790(list_f8.At(i));
            list_108.RemoveValue(list_f8.At(i));
        }
        ng->count_f4 = ng->count_f0;
    }
    int pt[2];
    pt[0] = 1;
    pt[1] = 1;
    if (!Near_57FE10(0x68, 1, -1, pt, -1)) {
        if (!Near_57FE10(0x68, 0, -1, pt, -1))
            return;
    }
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->type_48 != 0x6b)
            continue;
        int t = g->sub_f8;
        if (t == 0 || t == 1) {
            T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
            T629C5CUnit* tgt = (T629C5CUnit*)player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (u && tgt) {
                if (u->Sound_52BEA0() != tgt->Sound_52BEA0())
                    continue;
            }
            int found = 1;
            int ok = 0;
            RGE_Game_World* w = g_game_6645c4->world_41C;
            T629C5CSite* r = (T629C5CSite*)((C_cluster_55FA40*)&player_f4->sites_1658)->Find_568DA0(list_c98.At(0), g, w->world_time_10,
                                                               &found, 1, 1, &ok);
            if (!r || found == 1 || !ok)
                continue;
            g->Task_570BF0(this, player_f4, 12, 0);
            g->sub_f8 = 11;
            int* pf = &g->f_fc;
            *pf = r->id_0;
            g->f100 = -1;
            SetGroupTile(g, r->x_8, r->y_9, r->z_a);
            g->f44 = 1;
        } else {
            switch (t) {
            case 14:
                Task_5774F0(g);
                break;
            case 13:
                Task_577200(g);
                break;
            case 11:
                Task_577020(g);
                break;
            }
        }
    }
#endif
}

// 0x576B40 — gather the idle (task 0/1) groups: once enough members arrived
// (or the leader is in a 0x6D target's region) order them and pick the
// group's next task; resumes at +0xEA4 within the time budget.
// The else arm jumps to `check` (not task7): jump threading then turns its
// fall-through into `jmp task7` and keeps the else block before check.
MATCH_FUNC(0x576B40)
void TribeTacticalAIModule::Update_576B40(unsigned int start, unsigned int budget)
{
#ifndef MATCHED_NATIVE
    T629C5CGroup* g = groups_a1c.next_38;
    if (id_ea4 != -1) {
        while (g != &groups_a1c && g && g->id_40 != id_ea4)
            g = g->next_38;
        if (g->id_40 != id_ea4)
            g = groups_a1c.next_38;
    }
    for (; g != &groups_a1c && g;) {
        int t = g->type_48;
        if (t == 0x69 || t == 0x6a || t == 0x68 || (g->sub_f8 != 0 && g->sub_f8 != 1)) {
            g = g->next_38;
            continue;
        }
        int ok;
        if ((unsigned char)g->b134 > 10)
            ok = 1;
        else
            ok = g->Check_571540(this, player_f4);
        T629C5CUnit* u;
        RGE_Static_Object* tgt;
        int a;
        if (g->count_f4 > g->count_f0) {
            u = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
            tgt = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (!u || !tgt)
                goto check;
            a = (unsigned char)u->Sound_52BEA0();
            if (a == (unsigned char)u->Sound_52BDB0((int)tgt->world_x_38, (int)tgt->world_y_3c))
                goto check;
            g->count_f4 = g->count_f0;
        } else if (!ok) {
            goto check;
        }
        {
            for (int k = 0; k < g->count_f0; k++) {
                RGE_Game_World* w = g_game_6645c4->world_41C;
                RGE_Action_Object* o = w->GetObject_5EA420(g->NthUnit_570AA0(k));
                if (o)
                    Order_57BE80(o->id_04, 100);
            }
            t = g->type_48;
            if (t == 0x65 || t == 0x67) {
                g->sub_f8 = 6;
            } else if (t == 0x6d) {
                g->sub_f8 = 9;
            } else if (t == 0x64 || t == 0x66) {
                if (SiteCount_5801A0() == 0 && g->type_48 == 0x66) {
                    g->type_48 = 0x67;
                    g->sub_f8 = 6;
                } else {
                    g->sub_f8 = 2;
                }
            } else if (t == 0x6c) {
                g->sub_f8 = 0x15;
            }
            goto next;
        }
    check:
        if (ok)
            goto next;
        g->Task_570BF0(this, player_f4, 7, 0);
    next:
        g = g->next_38;
        id_ea4 = g->id_40;
        if (timeGetTime() - start >= budget)
            return;
    }
    id_ea4 = -1;
#endif
}

// 0x576DB0 — run the per-group task handlers, resuming at group +0xEA8 and
// stopping once the time budget is spent.
MATCH_FUNC(0x576DB0)
void TribeTacticalAIModule::Update_576DB0(unsigned int start, unsigned int budget)
{
#ifndef MATCHED_NATIVE
    T629C5CGroup* g = groups_a1c.next_38;
    if (id_ea8 != -1) {
        while (g != &groups_a1c && g && g->id_40 != id_ea8)
            g = g->next_38;
        if (!g || g->id_40 != id_ea8) {
            id_ea8 = -1;
            g = groups_a1c.next_38;
        }
    } else {
        g->flags_1a0.Clear_577000(6);
    }
    for (; g != &groups_a1c && g;) {
        int t = g->type_48;
        if (t == 0x69 || t == 0x6a || t == 0x68 || g->sub_f8 == 0 || g->sub_f8 == 1) {
            g = g->next_38;
            continue;
        }
        T629C5CGroup* prev = g->prev_3c;
        if (g->f44 == 0) {
            switch (t) {
            case 0x64:
            case 0x66:
                Task_577F10(g, start);
                break;
            case 0x65:
            case 0x67:
                Recall_578260(g, start);
                break;
            case 0x6c:
                Task_5782D0(g, start);
                break;
            case 0x6d:
                Task_578600(g);
                break;
            }
        } else {
            switch (g->sub_f8) {
            case 11: Task_577020(g); break;
            case 13: Task_577200(g); break;
            case 14: Task_5774F0(g); break;
            case 10: Nop_408650(g); break;
            case 2: Task_577890(g); break;
            case 19: Task_577A90(g); break;
            case 20: Task_577B30(g); break;
            case 6: Retask_577C00(g); break;
            case 18: Task_577C90(g); break;
            case 9: Task_578600(g); break;
            }
        }
        if (prev->next_38 != g)
            return;
        if ((g->flags_1a0.bits & g_629bb8[6]) > 0u)
            return;
        g = g->next_38;
        if (g != &groups_a1c && g) {
            id_ea8 = g->id_40;
            g->flags_1a0.bits &= ~g_629bb8[6];
        } else {
            id_ea8 = -1;
        }
        if (timeGetTime() - start >= budget)
            return;
    }
    id_ea8 = -1;
#endif
}

// 0x577000 — clear one bit (0..31) of the group's flag word.
MATCH_FUNC(0x577000)
void C_vt629C38_Flags::Clear_577000(int bit)
{
    if (bit >= 0 && bit < 0x20)
        bits &= ~g_629bb8[bit];
}

// 0x577020 — task 0x0B: pair the group with a 0x68 transport group (nearest
// own first, +0x128/+0x12C) and load the idle members into its first unit
// (0x57DAC0); task 0x0D once it is full or nothing was sent.
MATCH_FUNC(0x577020)
void TribeTacticalAIModule::Task_577020(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (!g || g->sub_f8 != 0xb)
        return;
    T629C5CGroup* h;
    if (g->f128 == -1) {
        RGE_Static_Object* o = player_f4->Get_410F20(g->NthUnit_570AA0(0));
        if (!o)
            return;
        int pt[2];
        pt[0] = (int)o->world_x_38;
        pt[1] = (int)o->world_y_3c;
        h = Near_57FE10(0x68, 1, -1, pt, -1);
        if (!h)
            h = Near_57FE10(0x68, 0, -1, pt, -1);
        if (h) {
            g->f128 = h->id_40;
            g->f12c = h->type_48;
            h->sub_f8 = 10;
            h->f44 = 1;
            h->f128 = g->id_40;
        }
    } else {
        h = Find_57FDA0(g->f128, -1, -1, -1);
    }
    if (h) {
        RGE_Action_Object* t = (RGE_Action_Object*)player_f4->Get_410F20(h->NthUnit_570AA0(0));
        if (t && t->objects_24 && ((int*)t->objects_24)[1] >= ((unsigned char*)t->master_08)[0x30]) {
            g->sub_f8 = 0xd;
            return;
        }
        int sent = 0;
        if (t) {
            for (int i = 0; i < g->count_f0; i++) {
                T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(i));
                if (o && o->Get_52BDA0() && (void*)o->inside_obj_20 != t
                    && o->Get_52BDA0()->Id_5BF820() == -1) {
                    sent = 1;
                    Order_57DAC0(o->id_04, t->id_04);
                }
            }
            if (sent)
                return;
        }
        g->sub_f8 = 0xd;
        return;
    }
    g->f128 = -1;
    g->f12c = -1;
#endif
}

// pt is function-scope: as an address-taken array there, the h->f104 store may alias it, so
// both filds stay ahead of the SetGroupTile stores (block-scoped: 6 diff).
MATCH_FUNC(0x577200)
void TribeTacticalAIModule::Task_577200(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    int pt[2];
    if (!g || g->sub_f8 != 0xd)
        return;
    T629C5CGroup* h = Find_57FDA0(g->f128, -1, -1, -1);
    RGE_Action_Object* t;
    if (!h)
        goto fail;
    t = (RGE_Action_Object*)player_f4->Get_410F20(h->NthUnit_570AA0(0));
    if (!t) {
fail:
        g->f_fc = -1;
        g->f100 = -1;
        g->f138 = 0;
        g->sub_f8 = 1;
        g->f44 = 0;
    } else {
        int load = t->objects_24 ? ((int*)t->objects_24)[1] : 0;
        if (load >= ((unsigned char*)t->master_08)[0x30])
            g->Split_5708B0(this);
        char zone = -1;
        int ready = 1;
        for (int i = 0; i < g->count_f0; i++) {
            T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(i));
            if (!o || !o->Get_52BDA0())
                continue;
            if (i == 0) {
                int x = (int)g->f104;
                int y = (int)g->f108;
                zone = o->Sound_52BDB0(x, y);
            }
            if (o->inside_obj_20 && o->inside_obj_20->id_04 == t->id_04
                && o->Get_52BDA0()->Id_5BF820() != -1)
                Order_57BE80(o->id_04, 100);
            else if (o->inside_obj_20 && o->inside_obj_20->id_04 != t->id_04)
                g->Remove_5707E0(o->id_04);
            else if (!o->inside_obj_20) {
                ready = 0;
                if (o->Get_52BDA0()->Id_412BD0() != 0x2bc && o->Get_52BDA0()->Id_412BD0() != 0x2cd)
                    Order_57DAC0(o->id_04, t->id_04);
            }
        }
        if (!ready)
            return;
        int x = (int)g->f104;
        int y = (int)g->f108;
        int fc = g->f_fc;
        if (!player_f4->sites_1658.Land_565E30(x, y, pt, fc, 0x1e,
                                               g->NthUnit_570AA0(0), t->id_04)) {
            pt[0] = (int)g->f104;
            pt[1] = (int)g->f108;
        }
        Order_57DBE0(t->id_04, (float)pt[0] + 0.5f, (float)pt[1] + 0.5f);
        SetGroupTile(h, (float)pt[0], (float)pt[1], -1.0f);
        h->sub_f8 = 10;
        h->f100 = (unsigned char)zone;
        g->sub_f8 = 0xe;
        g->Task_570BF0(this, player_f4, 0xf, 1);
    }
#endif
}

// 0x5774F0 — task 0x0E: unload at the landing site; members still aboard
// keep the transport going (0x57DBE0, task 0x0A) while those ashore attack
// the target (0x57D850) or regroup (0x57BE80). Once all are ashore the
// transport is released to a 0x6D dock and the group resumes task 2 / 1.
// Remaining: scratch-register rotation from the owner compare (0x58A: orig eax/edx/ecx, ours
// ecx/eax/edx) on; the id reload for +0x1BC lands in ecx (orig edx); the 3-float target copy
// is interleaved (orig fld z,y,x then fstp). Targets_5774F0 inline fixed the f_fc reload.
// W10: the 3-float copy wants all loads before the stores (C2 sees g->f104.. and
// g->x_114.. as non-aliasing and interleaves); a float* tp = &g->x_114 store with
// tx/ty/tz locals loads x,y first but turns z into an int copy (72). Same open
// pattern as 0x577200's pt -> h tile store.
// WIP: 37 instructions differ (was 50; permute: field pointer fp1 = &g->f10, parens cleanup, removed redundant && parens; rejected tmp1 = g->f128 before null guard).
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 37 (baseline), no drop.
// Tried swap owner/info equality operands (38), reorder ashore/aboard before id decl (37), nested if for owner equality (37); guided_search 37 -> 37.
// 2026-12-20: the original's Order_57D850 re-reads g->f_fc and pushes f104 with mov/push; without
// the (g->f104) parens ours is structurally like the original but 47 (rr phase break at the owner
// compare, pickdiff: one pick fewer between Find_57FDA0 and the compare); `id` there: 35-44.
// 2026-12-21: `float* sp = &g->f104` for the SetGroupTarget args (blk 37 -> 26): C2 can no longer prove the
// source and the +0x114 target apart, so all three loads come first (fld z,y,x then fstp) like the original.
// Left: rr phase at the owner compare (pickdiff: the original one pick fewer between Find_57FDA0 and the
// compare); without the (g->f104) parens the Order_57D850 push is mov/push like the original but 41.
// 2026-12-21 wave 5 (26 -> MATCH): the Find_57FDA0 key as a local (`int key = g->f128;`, scripted
// argument-local sweep: 19), the Order_57D850 f104 without parens (mov/push, 20), and the target id read
// into `id` before the Get_410F20(id) call (the original loads it after the aboard store, into eax).
MATCH_FUNC(0x5774F0)
void TribeTacticalAIModule::Task_5774F0(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (!g || g->sub_f8 != 0xe)
        return;
    int key = g->f128;
    T629C5CGroup* h = Find_57FDA0(key, -1, -1, -1);
    if (!h) {
        g->f_fc = -1;
        g->f100 = -1;
        g->f138 = 0;
        g->sub_f8 = 1;
        g->f44 = 0;
        return;
    }
    T629C5CUnit* t = (T629C5CUnit*)player_f4->Get_410F20(h->NthUnit_570AA0(0));
    if (t && t->Get_52BDA0()
        && t->owner_0c->player_id == player_f4->info_f0->id_9c) {
        int id;
        int ashore = 1;
        int aboard = 1;
        for (int i = 0; i < g->count_f0; i++) {
            T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(i));
            if (!o || !o->Get_52BDA0())
                continue;
            if (o->inside_obj_20) {
                ashore = 0;
                continue;
            }
            aboard = 0;
            id = g->f_fc;
            RGE_Static_Object* tg = player_f4->Get_410F20(id);
            if (g->type_48 == 100 && tg) {
                if (o->Get_52BDA0() && !Targets_5774F0(o, g->f_fc)) {
                    id = g->f_fc;
                    if (((T57C830Path*)o)->Path_1BC(id, o->F_474800(), 0, -1, -1, 0) == 1)
                        Order_57D850(o->id_04, g->f104, g->f108, g->f_fc, -1, 0, 0, -1, 0, 100);
                }
            } else if (o->Get_52BDA0()->Id_412BD0() != 0x2c6)
                Order_57BE80(o->id_04, 100);
        }
        if (aboard == 1 || !aboard && !ashore) {
            if (t->actions_130->State_4060A0() && t->actions_130->Cur_406170()->byte_0c != 2)
                return;
            Order_57DBE0(t->id_04, h->f104 + 0.5f, h->f108 + 0.5f);
            h->sub_f8 = 10;
        } else if (ashore) {
            int* fp1 = &g->f10;
            h->sub_f8 = 1;
            (h->f_fc) = -1;
            h->f100 = -1;
            h->f44 = 0;
            RGE_Static_Object* d = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (d)
                Order_57BED0(t->id_04, d->world_x_38, d->world_y_3c, 1.0f, 0x32);
            g->f128 = -1;
            (*fp1) = 0;
            if (g->type_48 == 100) {
                g->sub_f8 = 2;
                g->Task_570BF0(this, player_f4, 2, 1);
                return;
            }
            float* sp = &g->f104;
            SetGroupTarget_5774F0(g, sp[0], sp[1], sp[2]);
            g->f44 = 0;
            g->sub_f8 = 1;
            g->Task_570BF0(this, player_f4, 1, 1);
        }
        return;
    }
    g->f_fc = -1;
    g->f138 = 0;
    g->f100 = -1;
    g->sub_f8 = 1;
    g->f44 = 0;
#endif
}

// 0x577890 — task 2 (attack): keep attacking the +0xFC target while it lives, is not an
// ally and the leader can reach it (0x4A7CC0); otherwise reset and fall back to task 1.
MATCH_FUNC(0x577890)
void TribeTacticalAIModule::Task_577890(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (!g || g->sub_f8 != 2)
        return;
    RGE_Action_Object* t = (RGE_Action_Object*)player_f4->Get_410F20(g->f_fc);
    if (t && t->state_48 <= 2 && Hp577890(t) > 0.0f && Ally577890(player_f4, t) != 1) {
        RGE_Action_Object* l = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
        if (!l) {
            g->Reset_571620(1);
            return;
        }
        char r = ((T577890Slot*)t)->Stance_FC(l->owner_int_0c);
        if ((r == 0 || (r == (char)0x80 && !Type577890(t)->f6d)) && Type577890(t)->class_4 != 0x50) {
            g->Reset_571620(1);
            return;
        }
        if ((g->flags_1a0.bits & g_629bb8[0]) > 0u) {
            if (!sub_4A7CC0(l, t, l->Position_407CB0(), t->Position_407CB0(), 0.0f, 0, -1, -1, 0, 0, 0)) {
                g->Reset_571620(1);
                return;
            }
            g->sub_f8 = 2;
            g->Task_570BF0(this, player_f4, 2, 1);
        }
        return;
    }
    if (g->f138 > 0) {
        g->Reset_571620(1);
        g->Task_570BF0(this, player_f4, 1, 1);
        g->sub_f8 = 2;
    } else {
        g->Reset_571620(1);
        g->Task_570BF0(this, player_f4, 1, 1);
    }
#endif
}

MATCH_FUNC(0x577A90)
void TribeTacticalAIModule::Task_577A90(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (g && g->sub_f8 == 0x13) {
        if (Has2B_577B30(this, g)) {
            g->sub_f8 = 0x14;
            return;
        }
        RGE_Action_Object* t = Obj577A90(g->f_fc);
        if (!t || t->inside_obj_20)
            Disband_57FCD0(g->id_40);
    }
#endif
}

// 0x577B30 — task 0x14: with a class-0x2B member, target the site nearest
// the leader (task 0x10); without one, disband.
MATCH_FUNC(0x577B30)
void TribeTacticalAIModule::Task_577B30(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (g && g->sub_f8 == 0x14) {
        if (!Has2B_577B30(this, g)) {
            Disband_57FCD0(g->id_40);
            return;
        }
        RGE_Static_Object* l = player_f4->Get_410F20(g->NthUnit_570AA0(0));
        if (l) {
            RGE_Static_Object* s = player_f4->Get_410F20(player_f4->sites_1658.Nearest_569F40(l->world_x_38, l->world_y_3c));
            if (s) {
                g->f_fc = s->id_04;
                g->Task_570BF0(this, player_f4, 0x10, 1);
            }
        }
    }
#endif
}

// 0x577C00 — re-issue task 6 to a group whose bit-0 flag is set once the
// strategic-number delay (sn[76], seconds) has passed since its last task.
MATCH_FUNC(0x577C00)
void TribeTacticalAIModule::Retask_577C00(T629C5CGroup* g)
{
    if (g && g->sub_f8 == 6 && (g->flags_1a0.bits & g_629bb8[0]) > 0u) {
        if ((player_f4->info_f0->clock_8c->time_10 - g->time_130) / 1000 > (unsigned)f2d8) {
            g->sub_f8 = 6;
            g->Task_570BF0(this, player_f4, 6, 1);
            g->time_130 = g_game_6645c4->world_41C->world_time_10;
        }
    }
}

// 0x577C90 — task 0x12: back to idle after 0.5 s once flag 0 is set, or
// after 15 s regardless; clears flag 5.
MATCH_FUNC(0x577C90)
void TribeTacticalAIModule::Task_577C90(T629C5CGroup* g)
{
    if (g && g->sub_f8 == 0x12) {
        unsigned int dt = player_f4->info_f0->clock_8c->time_10 - g->f250;
        if (((g->flags_1a0.bits & g_629bb8[0]) > 0u && dt > 500) || dt > 15000) {
            g->sub_f8 = 1;
            g->Task_570BF0(this, player_f4, 1, 1);
            g->flags_1a0.bits &= ~g_629bb8[5];
        }
    }
}

// 0x577D20 — the first idle class-0x12 candidate that has a site record gets
// its own type 0x6C group (task 1).
MATCH_FUNC(0x577D20)
void TribeTacticalAIModule::Scan_577D20()
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < list_118.count; i++) {
        T577D20Obj* o = ((T577D20Obj*)((T577D20Player*)player_f4)->world_5278->objects_8c->GetObject_5EA420(list_118.At(i)));
        if (o && o->Owner_52BDA0() && o->type_8->cls_16 == 0x12 && M_581510(o->id_4)
            && !FindGroup_5800B0(o->id_4)) {
            int id = o->id_4;
            if (id == -1)
                return;
            T577D20Site* s = ((T577D20Player*)player_f4)->sites_1658.Find_5671F0(id);
            if (!s)
                return;
            T629C5CGroup* g = NewGroup_57FC20(1);
            if (!g)
                return;
            g->type_48 = 0x6c;
            g->count_f4 = 1;
            g->f_fc = s->f0;
            g->f100 = s->s4;
            g->sub_f8 = 1;
            g->f44 = 0;
            g->AddUnit_570790(id);
            return;
        }
    }
#endif
}

// 0x577E20 — the first idle class-0x2B candidate gets its own type 0x6C
// group (task 0x13).
MATCH_FUNC(0x577E20)
void TribeTacticalAIModule::Scan_577E20()
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < list_118.count; i++) {
        T577D20Obj* o = ((T577D20Obj*)((T577D20Player*)player_f4)->world_5278->objects_8c->GetObject_5EA420(list_118.At(i)));
        if (o && o->Owner_52BDA0() && o->type_8->cls_16 == 0x2b && M_581510(o->id_4)
            && !FindGroup_5800B0(o->id_4)) {
            int id = o->id_4;
            if (id == -1)
                return;
            T629C5CGroup* g = NewGroup_57FC20(1);
            if (!g)
                return;
            g->type_48 = 0x6c;
            g->count_f4 = 1;
            g->f_fc = -1;
            g->f100 = -1;
            g->sub_f8 = 0x13;
            g->f44 = 1;
            g->AddUnit_570790(id);
            return;
        }
    }
#endif
}

// 0x577F10 — idle 0x64/0x66 (land/naval attack) groups: pick a target site
// through 0x568DA0 (transport flag from a 0x68 group); none for 5 s -> task
// 0x12 (wander round the centre), else task 2, or 0x0B (wait for transport).
MATCH_FUNC(0x577F10)
void TribeTacticalAIModule::Task_577F10(T629C5CGroup* g, int start)
{
#ifndef MATCHED_NATIVE
    if (!g || (g->type_48 != 0x64 && g->type_48 != 0x66))
        return;
    if (!fd08 && !g->flags_1a0.Test_578230(3))
        return;
    int pt[2];
    pt[0] = 1;
    pt[1] = 1;
    int boat = 0;
    if (Near_57FE10(0x68, 1, -1, pt, -1) || Near_57FE10(0x68, 0, -1, pt, -1))
        boat = 1;
    int found = 1;
    int ok = 0;
    T629C5CSite* r = (T629C5CSite*)((C_cluster_55FA40*)&player_f4->sites_1658)->Find_568DA0(list_c98.At(0), g, start, &found, 0, boat, &ok);
    if (g->flags_1a0.Test_578230(6)) {
        id_ea8 = g->id_40;
        return;
    }
    if (!r) {
        if ((unsigned)(g_game_6645c4->world_41C->world_time_10 - g->time_130) > 5000) {
            if (g->flags_1a0.Test_578230(5))
                *(Vector3*)&g->f244 = *(Vector3*)&g->f194;
            g->f250 = W577A90()->world_time_10;
            g->sub_f8 = 0x12;
            g->Task_570BF0(this, player_f4, 0x12, 1);
            g->f44 = 1;
            g->f_fc = -1;
            g->f100 = -1;
            float z = Centre_577F10(g).y;
            float y = Centre_577F10(g).z;
            float x = Centre_577F10(g).x;
            SetGroupTile(g, x, y, z);
            return;
        }
        g->sub_f8 = 1;
        return;
    }
    Set577F10(&g->flags_1a0, 5);
    if (g->type_48 == 100 && ok == 1) {
        g->Task_570BF0(this, player_f4, 0xc, 0);
        g->sub_f8 = 0xb;
        g->f_fc = r->id_0;
        g->f100 = (short)r->f4;
        SetGroupTile(g, r->x_8, r->y_9, r->z_a);
        g->f44 = 1;
        return;
    }
    g->sub_f8 = 2;
    g->f_fc = r->id_0;
    g->f100 = (short)r->f4;
    SetGroupTile(g, r->x_8, r->y_9, r->z_a);
    g->f44 = 1;
    g->Task_570BF0(this, player_f4, 2, 1);
#endif
}

// 0x578230 — is bit (0..31) set?
MATCH_FUNC(0x578230)
int C_vt629C38_Flags::Test_578230(int bit)
{
    if (bit >= 0 && bit < 0x20 && (bits & g_629bb8[bit]) > 0u)
        return 1;
    return 0;
}

// 0x578260 — send a type 0x65/0x67 group back to task 6.
MATCH_FUNC(0x578260)
void TribeTacticalAIModule::Recall_578260(T629C5CGroup* g, int unused)
{
    if (g && (g->type_48 == 0x65 || g->type_48 == 0x67)) {
        g->sub_f8 = 6;
        g->f_fc = -1;
        g->f100 = -1;
        g->f104 = 0;
        g->f108 = 0;
        g->f10c = 0;
        g->f44 = 1;
        g->Task_570BF0(this, player_f4, 6, 1);
    }
}

// 0x5782D0 — idle 0x6C (ship) groups: target the site from 0x5671F0; in reach
// (0x4A7CC0) -> task 0x13, else path to it and wait for transport (0x0B) or idle.
// WIP (816 bytes, full size), 2 instructions differ. W12: `int id = g->f_fc; if (id == -1)`
// keeps -1 an immediate (the compare no longer joins the idle store's #-1 web that took ebp; 5 -> 2).
// Left: `g->f100 = (short)s->f4` is movsx edx (rr pick, cursor after the f_fc load's ecx); the
// original's movsx eax is a non-rr pick (its next rr pick, the f_fc reload at +0x86, is eax again).
// Tried: goto-shared Disband (no pick), short*/field-pointer reads, sid/sf locals, inline setter
// helpers, id = s->id_0 (9), f100 before f_fc; permute 15 rounds flat.
// Earlier: Wait5782D0/WaitB5782D0 fixed the cross-jumped wait tails; goto idle the block layout.
// pickwhatif 2026-12-17: no single shift; pair +1 at the f100 movsx, -1 at the next pick matches: that pick differs in kind (not rr), not count.
// blk-near 2026-12-18: 1 try, best blk 2 (baseline), no drop.
// Tried block-scoped short temp v = (short)s->f4 for the f100 store (2).
// close-WIP 2026-12-18: reusing `id` (`id = (short)s->f4; g->f100 = id;`, also chained/`start`) gives the original's
// movsx eax (coloured, non-rr) but the next statement's rr picks then lag by one (7): the original has movsx eax AND
// one more rr pick before the f_fc reload. int z local first (4: picks ecx,edx = original phase, wrong order),
// if/else arms (19/2), unit/sites locals (2/6), ushort/short* reads (2), id = s->id_0 forms (9, 11).
WIP_FUNC(0x5782D0)
void TribeTacticalAIModule::Task_5782D0(T629C5CGroup* g, int start)
{
#ifndef MATCHED_NATIVE
    if (!g || g->type_48 != 0x6c)
        return;
    int id = g->f_fc;
    if (id == -1) {
        T629C5CSite* s = player_f4->sites_1658.Find_5671F0(g->NthUnit_570AA0(0));
        if (!s) {
            Disband_57FCD0(g->id_40);
            return;
        }
        g->f_fc = s->id_0;
        g->f100 = (short)s->f4;
    }
    RGE_Action_Object* t = player_f4->retask_5278->objects_8c->GetObject_5EA420(g->f_fc);
    if (!t) {
        Disband_57FCD0(g->id_40);
        return;
    }
    RGE_Static_Object* u = player_f4->Get_410F20(g->NthUnit_570AA0(0));
    if (!u)
        goto idle;
    if (!player_f4->Get_410F20(player_f4->sites_1658.Nearest_569F40(u->world_x_38, u->world_y_3c))) {
idle:
        g->f_fc = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
        return;
    }
    RGE_Action_Object* l = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
    if (!l) {
        Disband_57FCD0(g->id_40);
        return;
    }
    if (!sub_4A7CC0(l, t, l->Position_407CB0(), t->Position_407CB0(), 0.0f, 0, -1, -1, 0, 0, 0)) {
        Point3i pt;
        pt.x = (int)t->world_x_38;
        pt.y = (int)t->world_y_alias_3c;
        pt.z = (int)t->world_z_40;
        T5782D0Pts pts(-1);
        if (!l->Path_48DC00(pt, 0, t->id_04, 0, 1, 0x16, 0x17, -1, -1, &pts)) {
            Wait5782D0(g, player_f4->info_f0->clock_8c->time_10);
        } else {
            float x, y;
            if (l->Line_48DCD0(2, &x, &y, &pts) == 1) {
                g->Task_570BF0(this, player_f4, 0xc, 0);
                g->sub_f8 = 0xb;
                SetGroupTile(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                g->f44 = 1;
            } else {
                WaitB5782D0(g, player_f4->info_f0->clock_8c->time_10);
            }
        }
    } else {
        SetGroupTile(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
        g->sub_f8 = 0x13;
        g->Task_570BF0(this, player_f4, 0x13, 1);
    }
#endif
}

MATCH_FUNC(0x578600)
void TribeTacticalAIModule::Task_578600(T629C5CGroup* g)
{
#ifndef MATCHED_NATIVE
    if (!g)
        return;
    if (g->f_fc != -1 && !M_581510(g->NthUnit_570AA0(0)))
        return;
    if (g->type_48 != 0x6d && g->type_48 != 0x6a)
        return;
    RGE_Action_Object* o = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
    if (!o)
        return;
    T629C5CSite* s = player_f4->sites_1658.Nearest_563200(o->id_04);
    if (!s)
        return;
    RGE_Action_Object* t = W577A90()->GetObject_5EA420(s->id_0);
    if (!t)
        return;
    if (!sub_4A7CC0(o, t, o->Position_407CB0(), t->Position_407CB0(), 0.0f, 0, -1, -1, 0, 0, 0))
        return;
    g->f_fc = t->id_04;
    g->f100 = (short)s->f4;
    SetGroupTile(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
    g->f44 = 1;
    g->Task_570BF0(this, player_f4, 9, 0);
#endif
}

// 0x578760 — remove the first v (searching the whole capacity), closing the gap.
MATCH_FUNC(0x578760)
int T629C5CList::Remove_578760(int v)
{
    int i;
    for (i = 0; i < cap; i++)
        if (data[i] == v)
            break;
    if (i >= cap)
        return 0;
    for (; i < cap - 1; i++)
        data[i] = data[i + 1];
    count--;
    if (count < 0)
        count = 0;
    return 1;
}

// 2026-12-21 wave 6 (96 -> 78: one g->f_fc and two player_f4 reads through inline accessors; E5's accgreedy).
WIP_FUNC(0x5787C0)
void TribeTacticalAIModule::Groups_5787C0()
{
#ifndef MATCHED_NATIVE
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->type_48 == 0x64 || g->type_48 == 0x65 || g->type_48 == 0x66 || g->type_48 == 0x67)
            continue;
        if (g->sub_f8 != 0 && g->sub_f8 != 1)
            continue;
        int ok = g->Check_571540(this, player_f4);
        if (g->count_f4 > g->count_f0 || (!ok && g->count_f0 > 1) || !((g_629cf8 & g->flags_1a0.bits) > 0u)) {
            if (!ok)
                g->Task_570BF0(this, player_f4, 7, 0);
        } else if (g->type_48 == 0x69)
            g->sub_f8 = 8;
        else if (g->type_48 == 0x6a)
            g->sub_f8 = 9;
        else if (g->type_48 == 0x68)
            g->sub_f8 = 1;
    }
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        int type = g->type_48;
        if (type == 0x64 || type == 0x65 || type == 0x66 || type == 0x67 || type == 0x6d)
            continue;
        if (g->sub_f8 == 0 || g->sub_f8 == 1)
            continue;
        if (g->f44 == 0) {
            if (type == 0x69) {
                RGE_Action_Object* o = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
                if (!o) {
                    g->sub_f8 = 1;
                    continue;
                }
                int best = -1;
                int n = 0;
                int far_ = -1;
                int ids[5];
                if (CountPending_581250() > 0) {
                    for (int k = 0; k < 5; k++) {
                        float a = 0;
                        float b = 0;
                        best = AcG5787C0_31(this)->sites_1658.Pick_55EB60(0, o, &a, &b, &far_, ids, n);
                        RGE_Action_Object* t = (RGE_Action_Object*)player_f4->Get_410F20(best);
                        if (best != -1 && t) {
                            if (sub_4A7CC0(o, t, o->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0) == 1)
                                break;
                            ids[n++] = best;
                            best = -1;
                        }
                    }
                }
                RGE_Action_Object* t = (RGE_Action_Object*)player_f4->Get_410F20(best);
                if (best < 0 || !t) {
                    SetSub_5787C0(g, 6);
                    g->Task_570BF0(this, player_f4, g->sub_f8, 0);
                    g->f44 = 1;
                    continue;
                }
                g->f_fc = best;
                g->f100 = t->master_08->id_10;
                SetGroupTile(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                g->f44 = 1;
            } else if (type == 0x6a) {
                RGE_Action_Object* o = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
                if (!o) {
                    g->sub_f8 = 1;
                    continue;
                }
                T629C5CSite* s = player_f4->sites_1658.Nearest_563200(g->NthUnit_570AA0(0));
                if (!s) {
                    SetSub_5787C0(g, 6);
                    g->Task_570BF0(this, player_f4, g->sub_f8, 0);
                    g->f44 = 1;
                    continue;
                }
                Point3i p;
                int hit;
                p.x = s->x_8;
                p.y = s->y_9;
                p.z = s->z_a;
                if (!o->Path_48D790(p, 1.0f, s->id_0, (int)&hit, -1, -1, 0)) {
                    g->sub_f8 = 1;
                    continue;
                }
                g->f_fc = s->id_0;
                g->f100 = (short)s->f4;
                SetGroupTile(g, s->x_8, s->y_9, s->z_a);
                g->f44 = 1;
            }
            g->Task_570BF0(this, player_f4, g->sub_f8, 0);
            continue;
        }
        if (g->sub_f8 == 6) {
            int found = 0;
            if (type == 0x6a && AcG5787C0_31(this)->sites_1658.Nearest_563200(g->NthUnit_570AA0(0)))
                found = 1;
            if (g->type_48 == 0x69) {
                RGE_Action_Object* o = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
                if (CountPending_581250() > 1) {
                    float a = 0;
                    float b = 0;
                    int c = -1;
                    if (player_f4->sites_1658.Pick_55EB60(0, o, &a, &b, &c, 0, 0) != -1)
                        found = 1;
                } else if (o && ((T629C5CUnit*)o)->Get_52BDA0()
                           && ((T629C5CUnit*)o)->Get_52BDA0()->Id_412BD0() != 0x2c1) {
                    SetSub_5787C0(g, 6);
                    g->Task_570BF0(this, player_f4, g->sub_f8, 0);
                    g->f44 = 1;
                }
            }
            if (found == 1) {
                RGE_Static_Object* o = player_f4->Get_410F20(g->NthUnit_570AA0(0));
                if (!o)
                    continue;
                g->f44 = 0;
                g->sub_f8 = 1;
                g->f_fc = -1;
                g->f138 = 0;
                g->f100 = -1;
                g->f104 = -1.0f;
                g->f108 = -1.0f;
                g->f10c = -1.0f;
                SetGroupTarget_5774F0(g, o->world_x_38, o->world_y_3c, o->world_z_40);
                g->Task_570BF0(this, player_f4, g->sub_f8, 0);
                continue;
            }
        }
        if (g->sub_f8 == 8) {
            int fc = g->f_fc;
            if (!player_f4->Get_410F20(fc)) {
                g->f44 = 0;
                g->sub_f8 = 1;
                g->f_fc = -1;
                g->f100 = -1;
                g->f104 = -1.0f;
                g->f108 = -1.0f;
                g->f10c = -1.0f;
                g->f138 = 0;
                continue;
            }
            T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
            if (o && o->Get_52BDA0() && M_581510(o->id_04) == 1) {
                g->f44 = 0;
                g->sub_f8 = 1;
                g->f_fc = -1;
                g->f138 = 0;
                g->f100 = -1;
                g->f104 = -1.0f;
                g->f108 = -1.0f;
                g->f10c = -1.0f;
                g = g->next_38;
            }
        }
        if (g->sub_f8 == 9) {
            if (!player_f4->Get_410F20(AcG5787C0_10(g))) {
                g->f44 = 0;
                g->sub_f8 = 1;
                g->f_fc = -1;
                g->f138 = 0;
                g->f100 = -1;
                g->f104 = -1.0f;
                g->f108 = -1.0f;
                g->f10c = -1.0f;
                continue;
            }
            T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
            if (!o || !o->Get_52BDA0())
                continue;
            if (M_581510(o->id_04) == 1) {
                g->f44 = 0;
                g->sub_f8 = 1;
                g->f_fc = -1;
                g->f138 = 0;
                g->f100 = -1;
                g->f104 = -1.0f;
                g->f108 = -1.0f;
                g->f10c = -1.0f;
                g = g->next_38;
                continue;
            }
            if (!o->HasAction_4089C0())
                continue;
            T629C5CSite* s = player_f4->sites_1658.Nearest_563200(o->id_04);
            if (!s)
                continue;
            if (s->id_0 == g->f_fc)
                continue;
            Point3i p;
            int hit;
            p.x = s->x_8;
            p.y = s->y_9;
            p.z = s->z_a;
            if (!((T57C830Path*)o)->Path_1C0(p, 1.0f, s->id_0, (int)&hit, -1, -1, 0)) {
                g->sub_f8 = 1;
                continue;
            }
            g->f_fc = s->id_0;
            g->f100 = (short)s->f4;
            SetGroupTile(g, s->x_8, s->y_9, s->z_a);
            g->f44 = 1;
            g->Task_570BF0(this, player_f4, g->sub_f8, 1);
        }
    }
#endif
}

MATCH_FUNC(0x579070)
void TribeTacticalAIModule::Prune_579070()
{
    int i;
    for (i = 0; i < list_f8.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_f8.At(i)))
            continue;
        if (o->Get_407C70() == 0.0 && o->attribute_amount_held_44 > 0.0f && !o->M_48E300() && o->ActionState_408B90() <= 2) {
            RGE_Static_Object* s = player_f4->sites_1658.Site_566C80(o);
            if (s) {
                C_vt629C5C_World* w = player_f4->info_f0;
                w->Notify_40(o, s, s->world_x_38, s->world_y_3c);
                list_cc8.AddUniqueC(list_f8.At(i));
                continue;
            }
            Order_57BE80(list_f8.At(i), 0x64);
        } else if (o->Get_52BDA0()->Id_412BD0() == 0x2bc) {
            RGE_Action_Object* t = (RGE_Action_Object*)player_f4->Get_410F20(o->Get_52BDA0()->Target_412C00());
            if (!t || t->state_48 > 2)
                Order_57BE80(list_f8.At(i), 0x64);
        }
    }
    for (i = 0; i < list_f8.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || o->hp_30 < 1.0f || !o->Get_52BDA0())
            Drop_575C20(list_f8.At(i));
    }
    for (i = 0; i < list_118.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_118.At(i));
        if (!o || o->hp_30 < 1.0f || !o->Get_52BDA0())
            Drop_575C20(list_118.At(i));
    }
    for (i = 0; i < list_138.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_138.At(i));
        if (!o || o->hp_30 < 1.0f || !o->Get_52BDA0())
            Drop_575C20(list_138.At(i));
    }
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->type_48 != 0x68 || g->sub_f8 != 10)
            continue;
        int pid = g->f128;
        T629C5CGroup* h = Find_57FDA0(pid, -1, -1, -1);
        if (g->f128 == -1 || !h) {
            g->sub_f8 = 1;
            g->f_fc = -1;
            g->f100 = -1;
            g->f104 = -1.0f;
            g->f108 = -1.0f;
            g->f10c = -1.0f;
            g->x_114 = -1.0f;
            g->y_118 = -1.0f;
            g->z_11c = -1.0f;
            g->f44 = 0;
            continue;
        }
        RGE_Action_Object* u = (RGE_Action_Object*)player_f4->Get_410F20(g->NthUnit_570AA0(0));
        if (!u || u->ActionState_408B90() != 2 || h->sub_f8 != 0xe)
            continue;
        RGE_Action_Object* l = (RGE_Action_Object*)player_f4->Get_410F20(h->NthUnit_570AA0(0));
        if (l && l->objects_24 && l->objects_24->count_4 > 0)
            h->sub_f8 = 0xd;
    }
}

MATCH_FUNC(0x579580)
int TribeTacticalAIModule::Get_579580()
{
    return this->list_f8.count;
}

MATCH_FUNC(0x579590)
int TribeTacticalAIModule::Get_579590()
{
    return this->list_108.count;
}

MATCH_FUNC(0x5795A0)
int TribeTacticalAIModule::Get_5795A0()
{
    return this->recCount_a14;
}

MATCH_FUNC(0x5795B0)
int TribeTacticalAIModule::Get_5795B0()
{
    return this->list_108.limit;
}

MATCH_FUNC(0x5795C0)
int TribeTacticalAIModule::Get_5795C0()
{
    return this->fa18;
}

MATCH_FUNC(0x5795D0)
int TribeTacticalAIModule::Get_5795D0()
{
    return this->list_118.count;
}
