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

class Td573360 {
public:
    void Other_573360();
};
MATCH_FUNC(0x571B50)
TribeTacticalAIModule* TribeTacticalAIModule::D_571B50(int flags)
{
    ((Td573360*)this)->Other_573360();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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
extern char g_659c64[];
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

// 0x573CC0 — every 10 s: drop dead entries from +0x1054 and flag +0x1074
// when one is near a 0x6D target; then update every group.
// The world getter is an inline call (fixes the GetObject_5EA420 load order).
static inline RGE_Game_World* W573CC0() { return g_game_6645c4->world_41C; }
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

static inline void SetGroupTile(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}

static inline void SetGroupDest(T629C5CGroup* g, int obj, int b, float x, float y, float z)
{
    g->f_fc = obj;
    g->f100 = b;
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
#ifndef MATCHED_NATIVE
#endif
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

#include "sim/C_cluster_55FA40.hpp"   // C_cluster_55FA40::Find_568DA0 (the +0x1658 object)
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

// 0x577200 — task 0x0D: load the members into the paired transport's first
// unit (0x57DAC0, splitting the group when it is full); once all are aboard
// send the transport to a landing site near the target (0x565E30) and start
// task 0x0F (group task 0x0E, transport task 0x0A).
// g->f_fc is read into a local (`int fc`) before the Land_565E30 args; fail block via goto.
static inline void Abort_577200(T629C5CGroup* g)
{
    g->f_fc = -1;
    g->f100 = -1;
    g->f138 = 0;
    g->sub_f8 = 1;
    g->f44 = 0;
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

#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
// The tile is taken from three by-value copies of the centre (x, then z, then y: sic).
static inline void Set577F10(C_vt629C38_Flags* f, int bit) { f->bits |= g_629bb8[bit]; }
static inline Vector3 Centre_577F10(T629C5CGroup* g) { return *(Vector3*)&g->f194; }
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

// 0x578600 — point an idle 0x6D/0x6A group at the nearest recorded enemy
// (0x563200) its first unit can reach (0x4A7CC0) and start task 9.
int __cdecl sub_4A7CC0(RGE_Action_Object* a, RGE_Action_Object* b, Vector3 pa, Vector3 pb, float range,
                       int c, int d, int e, int f, int g, int h);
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

MATCH_FUNC(0x5795F0)
int TribeTacticalAIModule::Get_5795F0()
{
    return this->list_148.count;
}

// 0x579600 — take a unit off its task: forget it and order it idle (0x64).
extern "C" void __cdecl sub_411630(void* self, const char* fmt, ...);
typedef void (__cdecl *FnLog579600)(void* self, const char* fmt, int id);
MATCH_FUNC(0x579600)
void TribeTacticalAIModule::Detask_579600(int id)
{
    if (id == -1) {
        ((FnLog579600)sub_411630)(this, "ERROR DETASKING Unit #%d!", id);
        return;
    }
    Forget_57DD40(id);
    Order_57BE80(id, 100);
}

// 0x579640 — 239-entry bounded dword table.
#include "sim/S579640.hpp"

MATCH_FUNC(0x579640)
int S579640::Get_579640(int a2)
{
    if (a2 < 0 || a2 >= 0xEF)
        return -1;
    return this->values[a2];
}

// 0x579660 — set strategic number i (0..238) to v. Positive counts/timers
// of the listed numbers are scaled (or raised) by the world difficulty;
// percentages are clamped to 0..100 and a few numbers to their maxima.
MATCH_FUNC(0x579660)
void TribeTacticalAIModule::SetSn_579660(int i, int v)
{
    if (i < 0 || i >= 0xef)
        return;
    Sn(i) = v;
    if (v > 0
        && (i == 0x10 || i == 0x1a || i == 0x3b || i == 0x3c || i == 0x24 || i == 0x3a
            || i == 0x68 || i == 0x13 || i == 0x14 || i == 0xe3 || i == 0xe4)
        && Sn(0xe5) != 1) {
        float fa = 1.0f;          // 0x24, 0x3A
        float fb = 1.0f;          // 0x10, 0x1A, 0x3B, 0x3C
        float fc = 1.0f;          // 0x13, 0x14
        int add = 0;              // 0x68
        float fd = 1.0f;          // 0xE3, 0xE4
        switch (player_f4->info_f0->clock_8c->Difficulty_5EA3A0()) {
        case 1:
            if (g_game_6645c4->Get928_421760() == 1) {
                fb = 0.8f;
                fa = 0.8f;
                fc = 0.8f;
            }
            break;
        case 2:
            fb = 0.75f;
            fa = 0.6f;
            fc = 0.6f;
            add = g_game_6645c4->Get928_421760() == 1 ? 600 : 240;
            fd = 0.75f;
            break;
        case 3:
            fb = 0.5f;
            fa = 0.4f;
            fc = 0.4f;
            add = g_game_6645c4->Get928_421760() == 1 ? 1200 : 900;
            fd = 0.5f;
            break;
        case 4:
            fb = 0.25f;
            fa = 0.2f;
            fc = 0.2f;
            add = g_game_6645c4->Get928_421760() == 1 ? 1800 : 1260;
            fd = 0.25f;
            break;
        }
        switch (i) {
        case 0x24: case 0x3a:
            Sn(i) = (int)((float)Sn(i) * fa);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x10: case 0x1a: case 0x3b: case 0x3c:
            Sn(i) = (int)((float)Sn(i) * fb);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x13: case 0x14:
            Sn(i) = (int)((float)Sn(i) * fc);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        case 0x68:
            Sn(i) += add;
            break;
        case 0xe3: case 0xe4:
            Sn(i) = (int)((float)Sn(i) * fd);
            if (Sn(i) == 0)
                Sn(i) = 1;
            break;
        }
    }
    if (i == 0x56 || i == 0x57)
        player_f4->sites_1658.Check_567C90();
    if (i == 0x75 || i == 0x78 || i == 0x77 || i == 0x76 || i == 0x9c || i == 0x9d || i == 0x9e
        || i == 0x9f) {
        if (Sn(i) < 0)
            Sn(i) = 0;
        else if (Sn(i) > 100)
            Sn(i) = 100;
    }
    if (i == 0x14) {
        if (Sn(0x14) > 50)
            Sn(0x14) = 50;
    } else if (i == 0x69) {
        player_f4->sites_1658.SetInt_565B70(v);
    } else {
        if ((i == 0x2b || i == 0x2c) && Sn(i) > 0)
            Sn(i) = 1;
        if (i == 0xe6) {
            if (Sn(0xe6) > 30)
                Sn(0xe6) = 30;
        } else if (i == 0xcc) {
            if (Sn(0xcc) > 8)
                Sn(0xcc) = 8;
        }
    }
}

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
MATCH_FUNC(0x579AF0)
void TribeTacticalAIModule::Notify_579AF0(int id, int a2, int kind, int other, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    RGE_Action_Object* o = player_f4->retask_5278->objects_8c->GetObject_5EA420(id);
    if (kind != 0x72 && kind != 0x73 && kind != 0x6d && kind != 0x6e && kind != 0x6c
        && kind != 0x88 && kind != 0x68 && !o)
        return;
    unsigned int t0 = timeGetTime();
    switch (kind) {
    case 0x6d:
        player_f4->sites_1658.Set_567790(id, 1);
        return;
    case 0x6e:
        player_f4->sites_1658.Set_567790(id, 0);
        return;
    case 0x6c:
        player_f4->sites_1658.NoteObject_55FF90(W577A90()->GetObject_5EA420(other), 0);
        return;
    case 0x68:
        Scatter_583DD0(other);
        return;
    case 0x72:
        player_f4->sites_1658.Set_567770(id, 1);
        return;
    case 0x88: {
        RGE_Action_Object* b = player_f4->info_f0->clock_8c->GetObject_5EA420(other);
        if (b && Own579AF0(b)->id_9c == player_f4->info_f0->id_9c && Act579AF0(b)) {
            RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(Act579AF0(b)->Target_412C00());
            if (t)
                player_f4->info_f0->clock_8c->cmd_68->Send106_58E080(t);
        }
        return;
    }
    case 0x201: {
        RGE_Action_Object* att = player_f4->retask_5278->objects_8c->GetObject_5EA420(other);
        RGE_Action_Object* victim = player_f4->retask_5278->objects_8c->GetObject_5EA420(id);
        if (!att)
            return;
        if (Own579AF0(att)->id_9c == player_f4->info_f0->id_9c)
            return;
        if (Type579AF0(att)->type_04 == 0x3c)
            return;
        if (!victim)
            return;
        int vid = victim->id_04;
        if (list_1064.Contains(vid))
            return;
        list_1064.AddUnique(vid);
        list_1054.AddUnique(victim->id_04);
        T629C5CGroup* g = FindGroup_5800B0(victim->id_04);
        if (Sn(231) && g && (g->type_48 == 0x64 || g->type_48 == 0x66) && g->sub_f8 == 2)
            return;
        if (g && (g->type_48 == 0x65 || g->type_48 == 0x67))
            return;
        if (Own579AF0(att)->id_9c) {
            if ((list_f8.Contains(id) && !list_108.Contains(id))
                || (Act579AF0(victim) && Act579AF0(victim)->Id_412BD0() != 0x2c1)) {
                if (player_f4->info_f0->clock_8c->Difficulty_5EA3A0() == 3)
                    Sn(104) -= 2;
                else if (player_f4->info_f0->clock_8c->Difficulty_5EA3A0() == 4)
                    Sn(104)--;
                else
                    ((TribeTacticalAIModule*)((char*)player_f4 + 0x40e4))->M_580680(3);
            }
        }
        fefc[Own579AF0(att)->id_9c]++;
        if (!Own579AF0(att)->M_48F970() && Own579AF0(att)->id_9c) {
            if (player_f4->info_f0->Rel_1c(Own579AF0(att)->id_9c) == 1
                && fefc[Own579AF0(att)->id_9c] >= Sn(221) && Sn(215) == 1) {
                player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 1);
                player_f4->diplo_1348.Set_40CE70(Own579AF0(att)->id_9c, 0, 0x64);
                player_f4->diplo_1348.Nop_408050(Own579AF0(att)->id_9c, 3);
                player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 0);
            } else {
                player_f4->diplo_1348.Add_40CD50(Own579AF0(att)->id_9c, 2, Sn(178));
                player_f4->diplo_1348.Add_40CD50(Own579AF0(att)->id_9c, 0, Sn(178));
            }
        } else if (player_f4->info_f0->Rel_1c(Own579AF0(att)->id_9c) == 1
                   && player_f4->info_f0->clock_8c->players_4c[Own579AF0(att)->id_9c]->Rel_18(
                          player_f4->info_f0->id_9c) == 1) {
            player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 1);
            player_f4->diplo_1348.Set_40CE70(Own579AF0(att)->id_9c, 0, 0x64);
            player_f4->diplo_1348.Nop_408050(Own579AF0(att)->id_9c, 3);
            player_f4->diplo_1348.Set_40CFB0(Own579AF0(att)->id_9c, 0);
        }
        if (Own579AF0(att)->id_9c) {
            C_vt629C5C_Owner* pl = player_f4;
            pl->sites_1658.AddTile_565470(0, (int)victim->world_x_38, (int)victim->world_y_alias_3c,
                                          (unsigned char)Own579AF0(att)->id_9c,
                                          (unsigned char)pl->info_f0->id_9c, 0, 0,
                                          pl->info_f0->clock_8c->time_10, -1);
        }
        if (Type579AF0(victim)->cls_16 == 4) {
            M_5815E0(victim->id_04, att->id_04);
            if (Type579AF0(att)->id_10 == 0x30)
                return;
        }
        if (Type579AF0(victim)->cls_16 == 0x15) {
            Order_57BE80(victim->id_04, 0x64);
            player_f4->sites_1658.Hit_5677B0(victim->id_04, att->id_04);
        }
        int pt[2];
        pt[0] = (int)att->world_x_38;
        pt[1] = (int)att->world_y_alias_3c;
        T629C5CGroup* d;
        if (player_f4->sites_1658.IsType_560620(att) == 1) {
            d = Nearest_57FF60(0x66, Sn(20), pt);
        } else {
            d = Nearest_57FF60(0x64, Sn(20), pt);
            if (!d)
                d = Nearest_57FF60(0x66, Sn(20), pt);
        }
        if (d) {
            RGE_Action_Object* u = player_f4->info_f0->clock_8c->GetObject_5EA420(d->NthUnit_570AA0(0));
            if (u) {
                Point3i p;
                p.x = (int)att->world_x_38;
                p.y = (int)att->world_y_alias_3c;
                p.z = (int)att->world_z_40;
                if (u->Path_48D790(p, u->F_474800(), att->id_04, 0, -1, -1, 0) == 1) {
                    d->f_fc = other;
                    d->f100 = Type579AF0(att)->id_10;
                    SetGroupTile(d, att->world_x_38, att->world_y_alias_3c, att->world_z_40);
                    d->sub_f8 = 2;
                    d->Task_570BF0(this, player_f4, 2, 0);
                    return;
                }
            }
        }
        RGE_Static_Object* tc = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
        float dist = 3.402823466e+38f;
        if (tc)
            dist = tc->Dist_52B460(victim);
        int close;
        if (dist < f2d0 + 4)
            close = f1074 = 1;
        else
            close = 0;
        int cnt;
        if (f1074) {
            if (!close)
                return;
            goto all;
        }
        if (close || Type579AF0(victim)->cls_16 == 0x1b || Type579AF0(victim)->cls_16 == 0x27
            || Type579AF0(victim)->cls_16 == 3)
            goto all;
        {
            int n;
            if (player_f4->sites_1658.IsType_560620(att) == 1)
                n = Collect_57ABE0(Sn(20), -1, 1);
            else {
                n = Collect_57ABE0(Sn(20), -1, 1);
                n += Collect_57A910(Sn(20), -1, 0, 1);
            }
            cnt = Sn(19) * n / 100;
        }
        goto send;
    all:
        {
            int a = Collect_57ABE0(0x64, -1, 1);
            int b = Collect_57A910(0x64, -1, 0, 1);
            cnt = a + b;
        }
        Garrison_5836B0(victim, att);
        if (tc)
            AllyMessage_580BF0(Own579AF0(att)->id_9c, (int)tc->world_x_38, (int)tc->world_y_3c);
        else
            AllyMessage_580BF0(Own579AF0(att)->id_9c, (int)victim->world_x_38, (int)victim->world_y_alias_3c);
    send:
        int sent = 0;
        for (int k = 0; k < list_cb8.count; k++) {
            if (sent >= cnt)
                return;
            if (k > 1 && timeGetTime() - t0
                > (unsigned int)(player_f4->retask_5278->objects_8c->f24 * 10.0f))
                return;
            RGE_Action_Object* u = player_f4->retask_5278->objects_8c->GetObject_5EA420(list_cb8.AtG(k));
            if (!u || !Act579AF0(u))
                continue;
            if (!((T579AF0Act*)Act579AF0(u))->Can_4C(att))
                continue;
            RGE_Action_Object* tgt = player_f4->info_f0->clock_8c->GetObject_5EA420(Act579AF0(u)->Target_412C00());
            if (Act579AF0(u)->Id_5BF820() == 0x258 && Act579AF0(u)->M_5BFA50() >= 0x64 && tgt
                && Type579AF0(tgt)->cls_16 != 0x1b)
                continue;
            if (Act579AF0(u)->Id_412BD0() != -1
                && (Act579AF0(u)->Id_412BD0() != 0x2bc || Act579AF0(u)->M_5BFA50() >= 0x64))
                continue;
            if ((int)victim->Dist_52B460(u) > Sn(20) && !close)
                continue;
            if (Type579AF0(u)->cls_16 == 0x12
                && (!Act579AF0(u) || !((T579AF0Act*)Act579AF0(u))->M_C0(att->id_04, 0)))
                continue;
            if (sub_4A7CC0(u, att, u->Position_407CB0(), att->Position_407CB0(), u->F_474800(), 0, -1,
                           -1, 0, 0, 0)) {
                Order_57D850(u->id_04, att->world_x_38, att->world_y_alias_3c, att->id_04,
                             Own579AF0(att)->id_9c, 0, 0, -1, 0, 0x64);
                sent++;
            }
        }
        return;
    }
    case 0x73:
        player_f4->sites_1658.Set_567770(id, 0);
        return;
    }
#endif
}
#undef Own579AF0
#undef Type579AF0
#undef Act579AF0

// 0x57A910 — collect the +0x118 candidates (live, not in +0xCC8) whose
// action value (0x5BFA50) is below / above / equal to v (by the sign of cmp)
// into +0xCB8 (cleared first when reset == 1); idle units, and with chk
// gatherers of a dead or wall target, always qualify. Returns the count.
MATCH_FUNC(0x57A910)
int TribeTacticalAIModule::Collect_57A910(int v, int cmp, int reset, int chk)
{
    int n = 0;
    if (reset == 1)
        list_cb8.Clear();
    for (int i = 0; i < list_118.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_118.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_118.At(i)))
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        }
    }
    return n;
}

// 0x57ABE0 — as 0x57A910 into a cleared +0xCB8, over the +0x148 units and
// then the +0x118 candidates of classes 0x12 / 0x0D / 0x36.
MATCH_FUNC(0x57ABE0)
int TribeTacticalAIModule::Collect_57ABE0(int v, int cmp, int chk)
{
    int n = 0;
    list_cb8.Clear();
    int i;
    for (i = 0; i < list_148.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_148.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_148.At(i)))
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_148.At(i));
                n++;
            }
        }
    }
    for (i = 0; i < list_118.count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->retask_5278
                             ->objects_8c->GetObject_5EA420(list_118.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (ContainsRef(list_cc8, list_118.At(i)))
            continue;
        short c = o->master_08->cls_16;
        if (c != 0x12 && c != 0xd && c != 0x36)
            continue;
        char any = 0;
        if (o->Get_52BDA0()->Id_5BF820() == -1)
            any = 1;
        else if (chk && o->Get_52BDA0()->Id_5BF820() == 0x258) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (!q || q->master_08->cls_16 == 0x1b)
                any = 1;
        }
        if (cmp < 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() < v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else if (cmp > 0) {
            if (any || o->Get_52BDA0()->M_5BFA50() > v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        } else {
            if (any || o->Get_52BDA0()->M_5BFA50() == v) {
                list_cb8.AddUniqueR(list_118.At(i));
                n++;
            }
        }
    }
    return n;
}

// 0x57B190 — pick a +0xF8 unit (not in +0xCC8) that 0x581510 accepts: first
// one neither busy (0x580AF0) nor in +0x108, otherwise filtered by mode (0
// any, 1 skip busy, 3 skip +0x108, else both). -1 if none.
MATCH_FUNC(0x57B190)
int TribeTacticalAIModule::Pick_57B190(int mode)
{
    int i;
    for (i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.At(i)))
            continue;
        RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !((T629C5CUnit*)o)->Get_52BDA0())
            continue;
        if (IsTracked_580AF0(list_f8.At(i)))
            continue;
        if (ContainsRef(list_108, list_f8.At(i)))
            continue;
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    for (i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.At(i)))
            continue;
        RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !((T629C5CUnit*)o)->Get_52BDA0())
            continue;
        if (mode != 0) {
            if (mode != 3 && IsTracked_580AF0(list_f8.At(i)))
                continue;
            if (mode != 1 && ContainsRef(list_108, list_f8.At(i)))
                continue;
        }
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    return -1;
}

// 0x57B420 — pick a +0xF8 unit (not in +0xCC8): the first idle one that is
// neither busy (0x580AF0) nor in +0x108; otherwise, filtered by mode (0 any,
// 1 skip busy, 3 skip +0x108, else both), the one nearest to pt (flag 1:
// strictly nearer wins, 0: ties go to the later unit). -1 if none.
// Matched by testing +0xCC8 through a list pointer local (`c`): the first
// loop's Contains then takes cc8.data in edx and f8.data in ebp.
MATCH_FUNC(0x57B420)
int TribeTacticalAIModule::PickNear_57B420(int mode, int* pt, int flag)
{
    T629C5CList* c = &list_cc8;
    int best = -1;
    float bestD = 0.0f;
    int i;
    for (i = 0; i < list_f8.count; i++) {
        if (c->Contains(list_f8.At(i)))
            continue;
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (IsTracked_580AF0(list_f8.At(i)))
            continue;
        if (list_108.Contains(list_f8.At(i)))
            continue;
        if (M_581510(o->id_04) == 1)
            return o->id_04;
    }
    for (i = 0; i < list_f8.count; i++) {
        if (c->Contains(list_f8.At(i)))
            continue;
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.At(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (mode != 0) {
            if (mode != 3 && IsTracked_580AF0(list_f8.At(i)))
                continue;
            if (mode != 1 && list_108.Contains(list_f8.AtG(i)))
                continue;
        }
        if (M_581510(o->id_04) != 1)
            continue;
        float d = o->Dist_52B510((float)pt[0], (float)pt[1], o->world_z_40);
        if (best == -1) {
            bestD = d;
            best = o->id_04;
        } else if ((flag == 1 && bestD > d) || (flag == 0 && bestD < d)) {
            bestD = d;
            best = o->id_04;
        }
    }
    return best;
}

// 0x57B7B0 — the +0xF8 unit (not yet in +0xCC8) nearest to pt that is idle
// enough and not busy with actions 0x2BC/0x2BE/0x2CD/0x2CE; -1 if none.
MATCH_FUNC(0x57B7B0)
int TribeTacticalAIModule::Nearest_57B7B0(int* pt)
{
#ifndef MATCHED_NATIVE
    int best = -1;
    float bestD = 0.0f;
    for (int i = 0; i < list_f8.count; i++) {
        if (ContainsRef(list_cc8, list_f8.AtG(i)))
            continue;
        T57B7B0Obj* o = (T57B7B0Obj*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!o || !o->Owner_52BDA0())
            continue;
        short t = o->type_8->id_10;
        if (t == 0x103 || t == 0xd6)
            continue;
        if (o->f44 > 7.0f)
            continue;
        if (o->Owner_52BDA0()->Id_412BD0() == 0x2be || o->Owner_52BDA0()->Id_412BD0() == 0x2ce
            || o->Owner_52BDA0()->Id_412BD0() == 0x2bc || o->Owner_52BDA0()->Id_412BD0() == 0x2cd)
            continue;
        float d = o->Dist_52B510((float)pt[0], (float)pt[1], o->z_40);
        if (best == -1) {
            best = o->id_4;
            bestD = d;
        } else if (bestD > d) {
            best = o->id_4;
            bestD = d;
        }
    }
    return best;
#else
    return -1;
#endif
}

// 0x57BA60 — is unit id's current action of the given kind?
struct T57BA60Retask { char pad_00[0x8c]; C_vt629C5C_Clock* objects_8c; };
MATCH_FUNC(0x57BA60)
int TribeTacticalAIModule::HasAction_57BA60(int id, int kind)
{
    T629C5CUnit* o = (T629C5CUnit*)((T57BA60Retask*)(T629C5CRetask*)player_f4->retask_5278)->objects_8c->GetObject_5EA420(id);
    if (o && o->Get_52BDA0() && o->Get_52BDA0()->Id_5BF820() == kind)
        return 1;
    return 0;
}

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

MATCH_FUNC(0x57BAC0)
void S57BAC0::Step_57BAC0()
{
    int i;
    int total = 0;
    counts.Clear();
    for (i = 0; i < a14; i++) {
        S57BAC0Obj* o = player_f4->Get_410F20(ents[i].id);
        if (o && o->Order_52BDA0()) {
            int kind = o->Order_52BDA0()->Kind_5BF820();
            int slot = ents[i].slot;
            ents[i].val = o->Order_52BDA0()->Val_412C00();
            if (kind == 0x261 && (o->type_8->id_10 == 0x103 || o->type_8->id_10 == 0xd6) && slot != 0) {
                int id = o->f4;
                if (!known.Contains(id))
                    ents[i].slot = 0;
            }
            if (o->type_8->id_10 == 0x76 || o->type_8->id_10 == 0xd4) {
                S57BAC0Obj* t = o->Target_d8();
                if (t && t->type_8->id_10 == 0x32 && slot != 0)
                    ents[i].slot = 0;
            }
            if (slot >= 0 && slot <= 3) {
                total++;
                if (kind == 0x261 || kind == 0x265 || known.ContainsRef(ents[i].id))
                    counts.v[slot]++;
            }
        }
    }
    int* w = want.v;
    want.Clear();
    ec8 = 0;
    float ft = (float)total;
    int p2 = (a420 + b384);
    want.v[2] = (int)((float)p2 * ft * 0.01f + 0.5f);
    int p3 = (a424 + b380);
    want.v[3] = (int)((float)p3 * ft * 0.01f + 0.5f);
    int p1 = (a41c + b388);
    want.v[1] = (int)((float)p1 * ft * 0.01f + 0.5f);
    int p0 = (a418 + b37c);
    *w = (int)((float)p0 * ft * 0.01f + 0.5f);
    want.Sum();
    int rem = a18 - want.Sum();
    if (rem > 0) {
        float fr = (float)rem;
        want.v[2] += (int)((float)p2 * fr * 0.01f + 0.5f);
        want.v[3] += (int)((float)p3 * fr * 0.01f + 0.5f);
        want.v[1] += (int)((float)p1 * fr * 0.01f + 0.5f);
        *w += (int)((float)p0 * fr * 0.01f + 0.5f);
    }
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 4; i++) {
        for (int j = i; j < 4; j++) {
            if (want.v[order[i]] < want.v[order[j]]) {
                int t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

// 0x57BE80 — queue order 0x2C2 for one unit.
MATCH_FUNC(0x57BE80)
int TribeTacticalAIModule::Order_57BE80(int id, int target)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c2, -1, -1, -1.0f, -1.0f, -1.0f, -1.0f, 1, 0, target);
    return 1;
}

// 0x57BED0 — queue order 0x2C6 (move to x,y) for one unit.
MATCH_FUNC(0x57BED0)
int TribeTacticalAIModule::Order_57BED0(int id, float x, float y, float range, int flag)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c6, -1, -1, x, y, 1.0f, range, 1, 0, flag);
    return 1;
}

// 0x57BF20 — queue order 0x2D4 (move to a point) for one unit.
MATCH_FUNC(0x57BF20)
int TribeTacticalAIModule::Order_57BF20(int id, int target, float x, float y, float z, float range, int arg)
{
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2d4, target, -1, x, y, z, range, 1, 0, arg);
    return 1;
}

// 0x57BF70 — re-send an idle, damaged unit not yet in +0xCC8 (0x57D2A0);
// 1 when it is already busy gathering/building/repairing.
static inline int Busy_57BF70(T629C5CUnit* o)
{
    if (o->Get_52BDA0()->Id_5BF820() == 0x258 || o->Get_52BDA0()->Id_5BF820() == 0x265
        || o->Get_52BDA0()->Id_5BF820() == 0x25a || o->Get_52BDA0()->Id_5BF820() == 0x26a
        || o->Get_52BDA0()->Id_5BF820() == 0x25d)
        return 1;
    return 0;
}
MATCH_FUNC(0x57BF70)
int TribeTacticalAIModule::Hit_57BF70(int id, int flag)
{
    if (list_cc8.Contains(id))
        return 0;
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o || !o->Get_52BDA0())
        return 0;
    if (Busy_57BF70(o))
        return 1;
    if (o->attribute_amount_held_44 > 0.0f)
        return 0;
    if (o->Get_52BDA0()->Id_412BD0() == 0x2c6 && o->Get_52BDA0()->M_5BFA50() == 100)
        return 0;
    if (o->Get_52BDA0()->Id_412BD0() == 0x2be)
        return 0;
    if (o->Get_52BDA0()->HasOrderType_417220(0x2c1) == 1)
        return 0;
    return Mark_57D2A0(id, flag) != 0;
}

MATCH_FUNC(0x57C0D0)
int S57BAC0::Try_57C0D0(int id, unsigned long t0)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int tried[4];
    int score[4];
    int idx[4];
    int i;
    int k;
    int r;
    int n;
    int j;
    tried[0] = 0;
    tried[1] = 0;
    tried[2] = 0;
    tried[3] = 0;
    for (i = 0; i < a14; i++)
        if (ents[i].id == id)
            break;
    if (i >= a14)
        return 0;
    S57BAC0Obj* o = ((S57BAC0Obj*)player_f4->game_f0->world_8c->GetObject_5EA420(id));
    ents[i].f14 = timeGetTime();
    if (!o || !o->Order_52BDA0())
        return 0;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x258)
        return 1;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x25a || o->Order_52BDA0()->Kind_5BF820() == 0x26a)
        goto done;
    if (o->f44 > 0.0f) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
        goto done;
    }
    if ((o->Order_52BDA0()->Order_412BD0() == 0x2c6 && o->Order_52BDA0()->Get_5BFA50() == 100)
        || o->Order_52BDA0()->Order_412BD0() == 0x2be)
        return 1;
    if (ents[i].slot != -1 && counts.v[ents[i].slot] <= want.v[ents[i].slot]) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
    }
    if (ents[i].f8 > ents[i].fc) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            return 1;
        tried[ents[i].slot] = 1;
        r = Assign_57CCA0(ents[i].id, ents[i].slot, 0, t0, 0);
        if (r == 1)
            return r;
        ents[i].slot = -1;
        ents[i].f8 = -1;
        ents[i].fc = -1;
    }
    r = 0;
    for (k = 0; k < 4; k++) {
        idx[k] = k;
        if (want.v[k] <= 0)
            score[k] = -100;
        else
            score[k] = (want.v[k] - counts.v[k]) * 100 / want.v[k];
    }
    for (n = 0; n < 3; n++) {
        for (j = 0; j < 3; j++) {
            if (score[j] < score[j + 1]) {
                int t = score[j];
                score[j] = score[j + 1];
                score[j + 1] = t;
                t = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = t;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        int s = idx[k];
        if (tried[s] == 1)
            continue;
        if (counts.v[s] >= want.v[s])
            continue;
        if (ents[i].slot == s) {
            if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
                goto done;
        }
        tried[s] = 1;
        r = Assign_57CCA0(ents[i].id, s, 0, t0, 0);
        if (r == 1)
            goto done;
    }
    if (r != 0)
        goto done;
    if (ents[i].slot != -1) {
        if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
            return 1;
    }
    Assign_57CCA0(ents[i].id, -1, 1, t0, tried);
done:
    return 1;
#endif
}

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
int __cdecl sub_4A8010(RGE_Action_Object* o, float x, float y, float tx, float ty, float range,
                       int a, int b, int c, char flag);
extern "C" double __cdecl sub_5FF348(double v);   // floor
MATCH_FUNC(0x57C4D0)
int TribeTacticalAIModule::Build_57C4D0(int id, T629C5CNode* node, T629C5CNode* n, unsigned int t)
{
#ifndef MATCHED_NATIVE
    if (!node) {
        node = player_f4->build_104.Next_54FED0(0);
        if (!node)
            return 0;
    }
    if (!n) {
        n = player_f4->build_1030.Place_550C70(node, id, fd38, t, 0);
        if (!n)
            return 0;
    }
    if (id == -1) {
        int pt[2];
        pt[0] = (int)n->X_40A0E0();
        pt[1] = (int)n->Y_40A0F0();
        id = Nearest_57B7B0(pt);
    }
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (o && o->Get_52BDA0()) {
        char flag = 1;
        if (n->Type_48F970() == 0x2d)
            flag = 0;
        if (!sub_4A8010(o, o->world_x_38, o->world_y_alias_3c, n->X_40A0E0(), n->Y_40A0F0(),
                        (float)sub_5FF348(n->Range_40A110() * 0.5f), 0, -1, -1, flag)) {
            player_f4->sites_1658.Fail_565100(n->Type_48F970(), (int)n->X_40A0E0(), (int)n->Y_40A0F0(), 2);
            if (n)
                n->Delete_00(1);
            return 0;
        }
        node->SetInt_40A3A0(1);
        node->SetInt_40A3B0(0);
        list_108.RemoveValue(id);
        list_cc8.AddUnique(id);
        if (n->Type_48F970() == 0x114)
            fd30 = 1;
        ((T57C4D0Retask*)player_f4->retask_5278)
            ->Build_158(id, n->Type_48F970(), n->X_40A0E0(), n->Y_40A0F0(), node->Id_47DA00());
        if (n)
            n->Delete_00(1);
        return 1;
    }
    if (n)
        n->Delete_00(1);
#endif
    return 0;
}

// 0x57C830 — if unit id can reach t (tile path +0x1C0 when t is null, else
// 0x4A7CC0), list it in +0xCC8 and queue order 0x2BE on t; 0 while it is
// busy with action 0x258 or gathering (0x265) from a dying object.
MATCH_FUNC(0x57C830)
int TribeTacticalAIModule::Order_57C830(int id, T629C5CUnit* t)
{
#ifndef MATCHED_NATIVE
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return 0;
    Point3i p;
    p.x = (int)t->world_x_38;
    p.y = (int)t->world_y_alias_3c;
    p.z = (int)t->world_z_40;
    if (!t) {
        if (!((T57C830Path*)o)->Path_1C0(p, 1.0f, -1, 0, -1, -1, 0))
            return 0;
    } else if (!sub_4A7CC0(o, t, o->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0)) {
        if (t->master_08->id_10 != 0x114 && t->master_08->cls_16 != 0x1b)
            Retaskable_580B60(t->id_04);
        return 0;
    }
    list_cc8.AddUnique(id);
    float dd = t->Dist_52B460(o);
    int pct = Percent_57DE20(dd);
    if (o->Get_52BDA0()) {
        if (o->Get_52BDA0()->Id_5BF820() == 0x258)
            return 0;
        if (o->Get_52BDA0()->Id_5BF820() == 0x265) {
            RGE_Action_Object* q = player_f4->info_f0->clock_8c->GetObject_5EA420(o->Get_52BDA0()->Target_412C00());
            if (q && q->state_48 == 2)
                return 0;
        }
    }
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2be, t->id_04, w->id_9c, t->world_x_38, t->world_y_alias_3c, t->world_z_40,
                1.0f, 1, 1, pct);
#endif
    return 1;
}

// 0x57CB10 — if unit id can path to t (+0x1BC), list it in +0xCC8 and queue
// order 0x2CE on t with its distance percentage.
MATCH_FUNC(0x57CB10)
int TribeTacticalAIModule::Order_57CB10(int id, T629C5CUnit* t)
{
#ifndef MATCHED_NATIVE
    T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return 0;
    if (!o->Path_48D820(t->id_04, 1.0f /* 1.0f */, 0, -1, -1, 0))
        return 0;
    list_cc8.AddUnique(id);
    float dd = t->Dist_52B460(o);
    int pct = Percent_57DE20(dd);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2ce, t->id_04, w->id_9c, t->world_x_38, t->world_y_alias_3c, t->world_z_40,
                1.0f, 1, 0, pct);
#endif
    return 1;
}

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
// 0x57CCA0 — send gatherer id to a resource of kind slot (-1: the first of the
// +0xCD8 order not yet tried that it can reach; else up to 5 picks from
// 0x55EB60, skipping unreachable ones). Records it (+0x564), counts it in
// +0xCE8, lists it in +0xCC8 and hands the order to the retasker (+0x188).
// WIP (1504 of 1536 bytes): the original keeps a separate `xor eax,eax` epilogue at each
// `return 0` (5 copies); ours cross-jumps them into one block (SP5 tail merge; the goto
// fail_N label trick made it worse). Also the frame slots differ (orig a@0x18, b@0x14 stored
// as immediates, c@0x20, n / order pointer @0x10, k / rec @0x1C). The sn reads are raw array
// indexing: Sn() calls count as inliner sites and push T629C5CList::Grow out of line.
// W13: swap a/b decl (64), flip !u to u==0 (64); guided baseline no gain.
// 2026-12-21 wave 3 (64 -> 58): a/b are floats (0x55EB60's x/y out-params are float*, mangled PAM; the
// original stores their 0 as immediates, not from the zero register). Left: the per-return epilogue copies
// (all-returns-as-goto-fail variants: 2^7 scripted, best 62 before this fix), the tried-loop entry layout.
WIP_FUNC(0x57CCA0)
int TribeTacticalAIModule::Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried)
{
#ifndef MATCHED_NATIVE
    RGE_Action_Object* u = (RGE_Action_Object*)player_f4->Get_410F20(id);
    if (!u)
        return 0;
    T629C5CRec* rec = FindRec_580920(id);
    if (rec && rec->f8 > rec->fc)
        slot = rec->f4;
    int target = -1;
    float a = 0;
    float b = 0;
    int n = 0;
    int c;
    int ex[5];
    RGE_Action_Object* t;
    if (slot == -1) {
        for (int k = 0; k < 4; k++) {
            slot = fcd8[k];
            if (tried && tried[slot] == 1)
                continue;
            c = -1;
            target = player_f4->sites_1658.Pick_55EB60(slot, u, &a, &b, &c, ex, 0);
            t = (RGE_Action_Object*)player_f4->Get_410F20(target);
            if (target == -1 || !t)
                continue;
            if (sub_4A7CC0(u, t, u->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0) == 1)
                break;
            if (slot == 0)
                player_f4->sites_1658.Mark_567020(slot, target, 2);
            else
                player_f4->sites_1658.Mark_567020(slot, target, 5);
            target = -1;
        }
        if (target == -1)
            return 0;
    } else {
        int* p = ex;
        for (; n < 5; n++) {
            c = -1;
            target = player_f4->sites_1658.Pick_55EB60(slot, u, &a, &b, &c, ex, n);
            t = (RGE_Action_Object*)player_f4->Get_410F20(target);
            if (target == -1 || !t)
                return 0;
            if (sub_4A7CC0(u, t, u->Position_407CB0(), t->Position_407CB0(), 1.0f, 0, -1, -1, 0, 0, 0)) {
                if (target < 0)
                    return 0;
                goto found;
            }
            if (slot == 0)
                player_f4->sites_1658.Mark_567020(slot, target, 2);
            else
                player_f4->sites_1658.Mark_567020(slot, target, 0xf);
            *p++ = target;
        }
        return 0;
    }
found:
    RGE_Static_Object* o = player_f4->Get_410F20(target);
    if (!o)
        return 0;
    list_108.RemoveValue(id);
    rec = AddRec_580950(id);
    if (!rec)
        return 0;
    fce8[slot]++;
    list_cc8.AddUnique(id);
    rec->f4 = slot;
    int v = Rate_580B20(slot);
    if (a3 == 1)
        v = 10;
    else {
        if (((&this->f_1a8))[203] == 1) {
            short k = o->master_08->id_10;
            if (k == 0x32)
                v = 0x32;
            else if (k == 0x3b || slot == 0)
                v = (int)o->attribute_amount_held_44;
            else if (slot == 1)
                v = 0x4b;
            else if (slot == 3)
                v = 0x32;
            else if (slot == 2)
                v = 0x32;
        } else if (v < ((&this->f_1a8))[148])
            v = ((&this->f_1a8))[148];
        else if (v > ((&this->f_1a8))[149])
            v = ((&this->f_1a8))[149];
        if (fec8 == 1)
            v = 0x14;
    }
    rec->f8 = v;
    rec->fc = 0;
    ((T57CCA0Retask*)player_f4->retask_5278)->Gather_188(id, target, o->owner_0c->player_id, a, b);
    if (o->master_08->id_10 == 0x30)
        Send_580E70(id, ((&this->f_1a8))[204] - 1, target);
    if (o->master_08->id_10 == 0x32)
        ((T629C5CList*)((char*)player_f4 + 0x1748))->AddUnique(o->id_04);
#endif
    return 1;
}

// 0x57D2A0 — remember the unit and send it to its located tile (or nowhere).
MATCH_FUNC(0x57D2A0)
int TribeTacticalAIModule::Mark_57D2A0(int id, int flag)
{
    list_cc8.AddUnique(id);
    int xy[2];
    if (Locate_5806B0(id, xy) == 1)
        return Send_57D520(id, (float)xy[0], (float)xy[1], flag);
    else
        return Send_57D520(id, -1.0f, -1.0f, flag);
}

// 0x57D3D0 — as 0x57D2A0 with a fallback point; flag = unit already in +0xF8.
MATCH_FUNC(0x57D3D0)
void TribeTacticalAIModule::Mark_57D3D0(int id, float x, float y)
{
    list_cc8.AddUnique(id);
    int found = 0;
    for (int k = 0; k < list_f8.count && k < list_f8.cap; k++) {
        if (list_f8.data[k] == id) {
            found = 1;
            break;
        }
    }
    int xy[2];
    if (Locate_5806B0(id, xy) == 1)
        Send_57D520(id, (float)xy[0], (float)xy[1], found);
    else
        Send_57D520(id, x, y, found);
}

// 0x57D520 — remember the unit (and, with flag 1, list it in +0x108 and drop
// its tracked record), then queue order 0x2C1 to (x, y).
MATCH_FUNC(0x57D520)
int TribeTacticalAIModule::Send_57D520(int id, float x, float y, int flag)
{
    list_cc8.AddUnique(id);
    if (flag == 1) {
        if (!list_108.Contains(id))
            list_108.AddUnique(id);
        RemoveRec_580A20(id);
    }
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2c1, -1, -1, x, y, -1.0f, 1.0f, 1, 0, 1);
    return 1;
}

// 0x57D730 — list the unit in +0xCC8 and hand it to the retask object
// (+0x188) with (b, x, y).
MATCH_FUNC(0x57D730)
int TribeTacticalAIModule::Assign_57D730(int id, int b, float x, float y)
{
    RGE_Static_Object* o = player_f4->Get_410F20(id);
    if (id == -1 || !o)
        return 0;
    list_cc8.AddUnique(id);
    ((T57C4D0Retask*)(T629C5CRetask*)player_f4->retask_5278)->Assign_188(id, b, 0, x, y);
    return 1;
}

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
#ifndef MATCHED_NATIVE
static inline void Grow_57D850(T629C5CList& l, int n)
{
    int nc;
    if (n < l.cap)
        nc = n;
    else if (l.cap + 32 > n)
        nc = l.cap + 32;
    else
        nc = n;
    int* p = (int*)S576120_new_5F8F60(nc * 4);
    if (!p) return;
    for (int j = 0; j < l.cap && j < nc; j++) p[j] = l.data[j];
    S576120_delete_5F90B0(l.data);
    l.data = p;
    l.cap = nc;
}
static inline void AddU_57D850(T629C5CList& l, int v)
{
    if (l.Contains(v)) return;
    if (l.count > l.cap - 1) Grow_57D850(l, l.count + 1);
    l.data[l.count] = v;
    l.count++;
}
#endif
// 2026-12-21 wave 3: ralog: the cap+32 temp has own ecx-2 / ebx-1 here but only ebx-1 in the matched
// 0x57DAC0 (same header AddUnique gives blk 3 here); 16 Grow spellings scripted (best 3), arm/percent forms no change.
WIP_FUNC(0x57D850)
int TribeTacticalAIModule::Order_57D850(int id, float x, float y, int target, int owner, int a, int b,
                             int c, int d, int e)
{
#ifndef MATCHED_NATIVE
    if (id != -1) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(id);
        if (o && o->Get_52BDA0()) {
            T57D850Pt* p = (T57D850Pt*)a;
            if (p && b > 0) {
                for (int i = 0; i < b; i++, p++)
                    Mark_580640(id, (char)(int)p->x, (char)(int)p->y);
            }
            if (target != -1) {
                T629C5CUnit* t = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(target);
                if (!t)
                    goto fail;
                RGE_Static_Object* busy = o->ActionTarget_408A90();
                int act = 0;
                if (o->Get_52BDA0())
                    act = o->Get_52BDA0()->Id_412BD0();
                if ((!busy || !d) && act != 0x2db) {
                    player_f4->info_f0->Order_30(player_f4->info_f0->id_9c, id, 0x2bc, t->id_04, t->owner_0c->player_id, t->world_x_38,
                                t->world_y_alias_3c, 1.0f, o->F_474800(), 1, 0, e);
                }
            } else {
                float dd = o->Dist_52B510(x, y, 1.0f);
                Order_57BED0(id, x, y, 1.0f, Percent_57DE20(dd));
            }
            AddU_57D850(list_cc8, id);
            return 1;
        }
    }
fail:
#endif
    return 0;
}

// 0x57DAC0 — list the unit in +0xCC8 and queue order 0x2CD on target.
MATCH_FUNC(0x57DAC0)
int TribeTacticalAIModule::Order_57DAC0(int id, int target)
{
    if (id == -1)
        return 0;
    list_cc8.AddUnique(id);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2cd, target, w->id_9c, -1.0f, -1.0f, -1.0f, 1.0f, 1, 0, 100);
    return 1;
}

// 0x57DBE0 — list the unit in +0xCC8 and queue order 0x2CA to (x, y) with
// its distance percentage (0x57DE20).
MATCH_FUNC(0x57DBE0)
int TribeTacticalAIModule::Order_57DBE0(int id, float x, float y)
{
    RGE_Static_Object* o = player_f4->Get_410F20(id);
    if (id == -1 || !o)
        return 0;
    float dd = o->Dist_52B510(x, y, 1.0f);
    int pct = Percent_57DE20(dd);
    list_cc8.AddUnique(id);
    C_vt629C5C_World* w = player_f4->info_f0;
    w->Order_30(w->id_9c, id, 0x2ca, -1, w->id_9c, x, y, 1.0f, 1.0f, 1, 0, pct);
    return 1;
}

// 0x57DD40 — forget a unit: drop it from +0x108 and its tracked record; a
// unit busy with action 0x261/0x265 also leaves its kind count (+0xCE8).
MATCH_FUNC(0x57DD40)
void TribeTacticalAIModule::Forget_57DD40(int id)
{
    list_108.RemoveValue(id);
    RemoveRec_580A20(id);
    T629C5CUnit* o = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (o && o->Get_52BDA0()
        && (o->Get_52BDA0()->Id_5BF820() == 0x261 || o->Get_52BDA0()->Id_5BF820() == 0x265)) {
        T629C5CRec* r = FindRec_580920(id);
        if (r)
            fce8[r->f4]--;
    }
}

// 0x57DE20 — sn[34] / d, capped at 99.
MATCH_FUNC(0x57DE20)
int TribeTacticalAIModule::Percent_57DE20(float d)
{
    int r = (int)(f230 / d);
    if (r > 99)
        r = 99;
    return r;
}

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
extern "C" int __cdecl rand_5FCA45();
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
static inline void SetGroupTarget_57E780(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}
static inline int CeilDiv3_57E780(int a, int u, const int& b)
{
    return (int)ceil((double)(a - u) / b);
}
static inline int CeilDiv_57E780(int a, const int& b)
{
    return (int)ceil((double)a / b);
}
MATCH_FUNC(0x57DE40)
void TribeTacticalAIModule::Regroup_57DE40()
{
#ifndef MATCHED_NATIVE
    T57DE40List empty;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->count_f0 == 0)
            empty.Add(g->id_40);
    }
    int i;
    for (i = 0; i < empty.count; i++)
        Disband_57FCD0(empty.At(i));
    int n64 = CountGroups_5800F0(0x64, -1);
    int n65 = CountGroups_5800F0(0x65, -1);
    CountGroups_5800F0(0x6d, -1);
    Collect_57F7A0();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(0);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x6d;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    int want64 = 0;
    int want65 = CeilDiv_57E780(list_118.count, Sn(43));
    if (want65 > Sn(42))
        want65 = Sn(42);
    if (list_118.count - want65 * Sn(43) > 0) {
        want64 = CeilDiv3_57E780(list_118.count, want65 * Sn(43), Sn(16));
        if (want64 > Sn(36))
            want64 = Sn(36);
    }
    for (; n65 < want65; n65++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x65;
        g->count_f4 = Sn(43);
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
    }
    while (n65 > want65) {
        g = Find_57FDA0(-1, 0x65, 0, -1);
        if (!g) {
            g = Find_57FDA0(-1, 0x65, 1, -1);
            if (!g)
                break;
        }
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n65--;
    }
    for (; n64 < want64; n64++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        int size = rand_5FCA45() % (Sn(98) + 1) + Sn(16);
        if (size > Sn(26))
            size = Sn(26);
        g->type_48 = 0x64;
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
        g->count_f4 = size;
    }
    while (n64 > want64) {
        g = Find_57FDA0(-1, 0x64, -1, -1);
        if (!g)
            break;
        if ((g->flags_1a0.bits & g_629d04) > 0u)
            break;
        Disband_57FCD0(g->id_40);
        n64--;
    }
#endif
}

// Unit-grouping helper object at 0x665660 (0x43EC00/0x43EC20/0x43F460).
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac;
extern unsigned int g_629d04;

// 0x57E250 — refill the gather groups (0x65 first, then 0x64) up to their
// wanted size from the free candidates.
MATCH_FUNC(0x57E250)
void TribeTacticalAIModule::Assign_57E250()
{
#ifndef MATCHED_NATIVE
    Collect_57E4E0();
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x64 || g->type_48 == 0x65) && (g->sub_f8 == 0 || g->sub_f8 == 1))
            Gather_580240(g);
    }
    for (int pass = 0; pass <= 1; pass++) {
        for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
            if (pass == 0) {
                if (g->type_48 != 0x65)
                    continue;
            } else if (pass == 1) {
                if (g->type_48 != 0x64)
                    continue;
            }
            if (g->count_f0 >= g->count_f4)
                continue;
            if ((g->flags_1a0.bits & g_629d04) > 0u) {
                g->count_f4 = g->count_f0;
                continue;
            }
            if (g->f44 == 1)
                continue;
            Collect_57E4E0();
            if (g->type_48 == 0x65 && g->count_f4 == 1) {
                for (int k = 0; k < list_cb8.count; k++) {
                    T577D20Obj* o = (T577D20Obj*)player_f4->Get_410F20(list_cb8.At(k));
                    if (o && (o->type_8->id_10 == 0x1c0 || o->type_8->id_10 == 0x222)) {
                        g->AddUnit_570790(o->id_4);
                        list_cb8.RemoveValue(o->id_4);
                        break;
                    }
                }
                if (g->count_f0 > 0)
                    continue;
            }
            g_6670ac = 0;
            if (g->type_48 == 0x65)
                g_665660.Cluster_43F460((S440A20*)&list_cb8, g->count_f4, (float)Sn(230), 1, this);
            else
                g_665660.Cluster_43F460((S440A20*)&list_cb8, g->count_f4, (float)Sn(230), 0, this);
            int* ids = g_665660.Ids_43EC20(0);
            int cnt = g_665660.Count_43EC00(0);
            if (ids && cnt > 0) {
                for (int k = 0; k < cnt && k < g->count_f4; k++)
                    g->AddUnit_570790(ids[k]);
                g->count_f4 = g->count_f0;
            }
        }
    }
#endif
}

// 0x57E4E0 — rebuild +0xCB8 from the +0x118 candidates that exist, are not
// class 0x2B (nor 0x12 past age 2) and are in no group; returns the count.
// The world comes from the inline W573CC0() getter (fixes the load order).
MATCH_FUNC(0x57E4E0)
int TribeTacticalAIModule::Collect_57E4E0()
{
#ifndef MATCHED_NATIVE
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_118.count; i++) {
        T577D20Obj* o = (T577D20Obj*)W573CC0()->GetObject_5EA420(list_118.AtG(i));
        if (!o || o->type_8->cls_16 == 0x2b)
            continue;
        if (g_game_6645c4->Get9BE_4219E0() > 2 && o->type_8->cls_16 == 0x12)
            continue;
        if (FindGroup_5800B0(list_118.AtG(i)))
            continue;
        list_cb8.AddUniqueR(list_118.AtG(i));
        n++;
    }
    return n;
#else
    return 0;
#endif
}

// 0x57E780 — rebuild the 0x66..0x6A groups: disband empty 0x66/0x67 groups,
// make a 0x69 group per free +0x158 unit, a 0x6A group per free +0x168 unit
// and a 0x68 group (size sn[66] + 1) per free +0x178 unit, then grow/shrink
// the 0x66 groups to ceil(+0x148 count / sn[59]) (max sn[58]; a busy group
// stops the shrink) and the 0x67 groups to ceil(rest / sn[62]) (max sn[61]).
// The original reads +0xCB8 at the index the disband loop left behind (i),
// not at 0. 1634 bytes: 0x57EB00 is an interior block (the 0x68 pass).
// The per/per2/gid/n locals steer the scratch-register round robin.
MATCH_FUNC(0x57E780)
void TribeTacticalAIModule::Regroup_57E780()
{
#ifndef MATCHED_NATIVE
    T57DE40List empty;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if ((g->type_48 == 0x66 || g->type_48 == 0x67) && g->count_f0 == 0)
            empty.Add(g->id_40);
    }
    int i;
    for (i = 0; i < empty.count; i++)
        Disband_57FCD0(empty.At(i));
    int n66 = CountGroups_5800F0(0x66, -1);
    int n67 = CountGroups_5800F0(0x67, -1);
    CountGroups_5800F0(0x69, -1);
    CountGroups_5800F0(0x6a, -1);
    CountGroups_5800F0(0x68, -1);
    Collect_57F320();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x69;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    Collect_57F560();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x6a;
            g->count_f4 = 1;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    Collect_57F9E0();
    while (list_cb8.count > 0) {
        int id = list_cb8.At(i);
        RGE_Static_Object* o = player_f4->Get_410F20(id);
        if (!o) {
            list_cb8.RemoveValue(id);
        } else {
            g = NewGroup_57FC20(1);
            if (!g)
                break;
            g->type_48 = 0x68;
            int n = Sn(66) + 1;
            g->count_f4 = n;
            g->AddUnit_570790(id);
            SetGroupTarget_57E780(g, o->world_x_38, o->world_y_3c, o->world_z_40);
            list_cb8.RemoveValue(id);
        }
    }
    int want67 = 0;
    int want66 = CeilDiv_57E780(list_148.count, Sn(59));
    if (want66 > Sn(58))
        want66 = Sn(58);
    if (list_148.count - want66 * Sn(59) > 0) {
        want67 = CeilDiv3_57E780(list_148.count, want66 * Sn(59), Sn(62));
        if (want67 > Sn(61))
            want67 = Sn(61);
    }
    for (; n66 < want66; n66++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x66;
        g->f_fc = -1;
        g->f100 = -1;
        g->sub_f8 = 1;
        g->f44 = 0;
        int per = Sn(59);
        g->count_f4 = per;
    }
    while (n66 > want66) {
        g = Find_57FDA0(-1, 0x66, 0, -1);
        if (!g) {
            g = Find_57FDA0(-1, 0x66, 1, -1);
            if (!g)
                break;
        }
        if ((g->flags_1a0.bits & g_629d04) > 0u)
            break;
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n66--;
    }
    for (; n67 < want67; n67++) {
        g = NewGroup_57FC20(1);
        if (!g)
            break;
        g->type_48 = 0x67;
        int per2 = Sn(62);
        g->count_f4 = per2;
    }
    while (n67 > want67) {
        g = Find_57FDA0(-1, 0x67, -1, -1);
        if (!g)
            break;
        int gid = g->id_40;
        Disband_57FCD0(gid);
        n67--;
    }
#endif
}

// 0x57EDF0 — refill the 0x66..0x68 groups up to their wanted size from the
// free +0x148 units (0x57F0E0): all of them when they fit, else the nearest
// to the group's target one at a time.
MATCH_FUNC(0x57EDF0)
void TribeTacticalAIModule::Fill_57EDF0()
{
    Collect_57F0E0();
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x66 || g->type_48 == 0x67) && (g->sub_f8 == 0 || g->sub_f8 == 1))
            Gather_580240(g);
    }
    for (int type = 0x66; type <= 0x68; type++) {
        for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
            if (g->type_48 != type || g->count_f0 >= g->count_f4)
                continue;
            if ((g->flags_1a0.bits & g_629d04) > 0u) {
                g->count_f4 = g->count_f0;
                continue;
            }
            int n = Collect_57F0E0();
            if (n <= g->count_f4 - g->count_f0) {
                for (int i = 0; i < list_cb8.count; i++)
                    g->AddUnit_570790(list_cb8.At(i));
                continue;
            }
            while (g->count_f0 < g->count_f4) {
                int best = -1;
                float bestd = 3.4028235e38f;
                for (int i = 0; i < list_cb8.count; i++) {
                    RGE_Static_Object* o = player_f4->Get_410F20(list_cb8.At(i));
                    if (!o)
                        continue;
                    float d = o->Dist_52B510(g->x_114, g->y_118, g->z_11c);
                    if (d < bestd) {
                        best = list_cb8.AtG(i);
                        bestd = d;
                    }
                }
                if (best == -1)
                    break;
                g->AddUnit_570790(best);
                list_cb8.RemoveValue(best);
            }
        }
    }
}

// 0x57F0E0 — rebuild +0xCB8 from the +0x148 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F0E0)
int TribeTacticalAIModule::Collect_57F0E0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_148.count; i++) {
        if (!FindGroup_5800B0(list_148.AtG(i))) {
            list_cb8.AddUnique(list_148.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F320 — rebuild +0xCB8 from the +0x158 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F320)
int TribeTacticalAIModule::Collect_57F320()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_158.count; i++) {
        if (!FindGroup_5800B0(list_158.AtG(i))) {
            list_cb8.AddUnique(list_158.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F560 — rebuild +0xCB8 from the +0x168 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F560)
int TribeTacticalAIModule::Collect_57F560()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_168.count; i++) {
        if (!FindGroup_5800B0(list_168.AtG(i))) {
            list_cb8.AddUnique(list_168.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F7A0 — rebuild +0xCB8 from the +0x198 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F7A0)
int TribeTacticalAIModule::Collect_57F7A0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_198.count; i++) {
        if (!FindGroup_5800B0(list_198.AtG(i))) {
            list_cb8.AddUnique(list_198.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57F9E0 — rebuild +0xCB8 from the +0x178 units that are in no group;
// returns how many there were.
MATCH_FUNC(0x57F9E0)
int TribeTacticalAIModule::Collect_57F9E0()
{
    T629C5CList* out = &list_cb8;
    out->count = 0;
    int n = 0;
    for (int i = 0; i < list_178.count; i++) {
        if (!FindGroup_5800B0(list_178.AtG(i))) {
            list_cb8.AddUnique(list_178.AtG(i));
            n++;
        }
    }
    return n;
}

// 0x57FC20 — allocate a group and append it to the list; numbered groups get
// the next id.
MATCH_FUNC(0x57FC20)
T629C5CGroup* TribeTacticalAIModule::NewGroup_57FC20(int numbered)
{
#ifndef MATCHED_NATIVE
    T629C5CGroup* g = new T629C5CGroup;
    if (!g)
        return 0;
    g->next_38 = &groups_a1c;
    T629C5CGroup* tail = groups_a1c.prev_3c;
    g->prev_3c = tail;
    tail->next_38 = g;
    groups_a1c.prev_3c = g;
    if (numbered == 1) {
        int id = next_group_id_c74;
        next_group_id_c74 = id + 1;
        g->id_40 = id;
        group_count_c78++;
    }
    return g;
#else
    return 0;
#endif
}

// Group deletion goes through the group's virtual deleting destructor (slot 0).
class T57FCD0Del { public: virtual void Delete(int flags); };

// 0x57FCD0 — unlink and delete the group with this id.
MATCH_FUNC(0x57FCD0)
int TribeTacticalAIModule::Disband_57FCD0(int id)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->id_40 == id) {
            g->prev_3c->next_38 = g->next_38;
            g->next_38->prev_3c = g->prev_3c;
            if (g)
                ((T57FCD0Del*)g)->Delete(1);
            group_count_c78--;
            return 1;
        }
    }
#endif
    return 0;
}

// 0x57FD30 — unlink and delete every group of a type (-1 = all).
MATCH_FUNC(0x57FD30)
int TribeTacticalAIModule::DisbandType_57FD30(int type)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (g->type_48 == type || type == -1) {
            g->prev_3c->next_38 = g->next_38;
            g->next_38->prev_3c = g->prev_3c;
            T629C5CGroup* p = g->prev_3c;
            ((T57FCD0Del*)g)->Delete(1);
            group_count_c78--;
            g = p;
        }
    }
#endif
    return 1;
}

// 0x57FDA0 — first group matching id/type/task/subtask (-1 = any).
MATCH_FUNC(0x57FDA0)
T629C5CGroup* TribeTacticalAIModule::Find_57FDA0(int a, int type, int b, int c)
{
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if ((a == -1 || g->id_40 == a) && (type == -1 || g->type_48 == type)
            && (b == -1 || g->sub_f8 == b) && (c == -1 || g->f_fc == c))
            return g;
    }
#endif
    return 0;
}

static inline void SetGroupTarget(T629C5CGroup* g, float x, float y, float z)
{
    g->x_114 = x;
    g->y_118 = y;
    g->z_11c = z;
}

MATCH_FUNC(0x57FE10)
S57BAC0Node* S57BAC0::Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side)
{
    S57BAC0Node* best = 0;
    int bestd = -1;
    for (S57BAC0Node* n = head.next; n != &head; n = n->next) {
        if (!n)
            break;
        if (type != -1 && n->type_48 != type)
            continue;
        if (owner != -1 && n->owner_f8 != owner)
            continue;
        if (type == 0x68) {
            int ok = 1;
            for (S57BAC0Node* m = head.next; m != &head && m && ok; m = m->next)
                if (m->f128 == n->f40)
                    ok = 0;
            if (!ok)
                continue;
        }
        if (side != -1) {
            S57BAC0Obj* o = player_f4->Get_410F20(n->Id_570AA0(0));
            if (!o)
                continue;
            if (o->Side_52BEA0() != side)
                continue;
        }
        int dy = pt->y - (int)n->y_118;
        int dx = pt->x - (int)n->x_114;
        int d = (int)sqrt((double)(dx * dx + dy * dy));
        if ((d < maxd && bestd == -1) || maxd == -1 || d < bestd) {
            best = n;
            bestd = d;
        }
    }
    return best;
}

// 0x57FF60 — nearest full, gathered (0x571540) and flag-0 group of a type
// (-1 = any) to pt, within maxd for the first pick.
extern unsigned int g_629cf8;   // 0x629CF8 second single-bit mask table, [0]
MATCH_FUNC(0x57FF60)
T629C5CGroup* TribeTacticalAIModule::Nearest_57FF60(int type, int maxd, int* pt)
{
    T629C5CGroup* best = 0;
    int bestd = -1;
#ifndef MATCHED_NATIVE
    for (T629C5CGroup* g = groups_a1c.next_38; g != &groups_a1c; g = g->next_38) {
        if (!g)
            break;
        if (type != -1 && g->type_48 != type)
            continue;
        if (g->count_f4 > g->count_f0)
            continue;
        if (!g->Check_571540(this, player_f4))
            continue;
        if (!((g_629cf8 & g->flags_1a0.bits) > 0u))
            continue;
        int dy = pt[1] - (int)g->y_118;
        int dx = pt[0] - (int)g->x_114;
        int d = (int)sqrt((double)(dx * dx + dy * dy));
        if ((d < maxd && bestd == -1) || d < bestd) {
            best = g;
            bestd = d;
        }
    }
#endif
    return best;
}

// 0x580240 — move the group target onto its first live unit's position.
MATCH_FUNC(0x580240)
int TribeTacticalAIModule::Gather_580240(T629C5CGroup* g)
{
    RGE_Static_Object* o = player_f4->Get_410F20(g->NthUnit_570AA0(0));
    if (!o)
        return 0;
    SetGroupTarget(g, o->world_x_38, o->world_y_3c, o->world_z_40);
    return 1;
}

// 0x582CE0 — mark e's slot tried and re-assign it (0x57CCA0); on failure
// clear the entry's slot/counts.
MATCH_FUNC(0x582CE0)
char S57BAC0::Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0)
{
    tried[e->slot] = 1;
    int r = Assign_57CCA0(e->id, e->slot, 0, t0, 0);
    if (r == 1)
        return (char)r;
    e->slot = -1;
    e->f8 = -1;
    e->fc = -1;
    return 0;
}
