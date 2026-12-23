// tribe_scenario.cpp: TU281 of the original link order (0x5C0AA0-0x5C3090), low confidence; name: inferred: core vt:0x62C47C TRIBE_Scenario.
// Classes: vt:0x62C47C nv:0x4CED80 nv:0x5C1A50
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62B214.cpp, Source/sim/C_vt62C47C.cpp, Source/ui/C_cluster_4CED80.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62C47C.cpp
// TRIBE_Scenario — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt62C47C.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "sim/C_vt61C9D4.hpp"
#include "engine-late/C_cluster_5C30C0.hpp"
#include <math.h>

// 0x5C0BA0 — tail-call forwarder to 0x4CE010.
extern void sub_4CE010();

// Scalar deleting destructor wrappers.

class Td5c0ba0 {
public:
    void Other_5c0ba0();
};

// The 0x62C47C object (ctor 0x5C0AA0 over base 0x4CD4D0): per-player tables
// for 16 players, reset by the helpers below. Raw-offset view.
// Player view for 0x5C2100 / 0x5C21F0 (TRIBE player TRIBE_Player fields).
#include "types/sim/T59C600Tech.h"
struct T5C21F0Obj { char pad_00[0x5a]; char b_5a; char b_5b; };
struct T5C21F0Attr { char pad_00[0xc0]; float f_c0; };
#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt
#include "engine-late/C_vt62D238.hpp"   // folded: T5C2100World

// 0x5C1080 — save: refresh the totals (0x5C2100), the base save, then the
// per-player limit rows, the -99 marker and the tables in file order.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

#include "sim/S5CGetBulk.hpp"

// sub_5C13A0 (VA 0x5C13A0) - member: +0x5224 = arg; also sets the +0xc
// byte to 1 unless the arg is 4.

#include "sim/S5CSetBulk.hpp"

// 0x5C14E0 — 16x16 bounded table, row-major.

#include "sim/S5CGetBulk.hpp"

// 0x5C1A50 — copy the per-player settings into every player 1..n-1: six
// attributes (player slot +0x74), the stance toward each other player from
// the f488c row (0 -> 4, 1 -> 3, 3 -> 2, else unchanged) and the f4c8c byte.
#include "ui/C_vt622368.hpp"

// 0x5C1C30 — rebuild every player's victory nodes before saving/starting:
// optionally re-apply the settings (0x5C1A50), clear the score objects, the
// custom-victory globals (all players share group 8 when f4ccc is set, else
// groups 8..12), then the 12 per-player conditions by kind.
class T5C1C30Self {               // local view kept: vtable slot 0 (0x5C20E0); TRIBE_Scenario keeps a raw vptr
public:
    virtual void* GetObject_00(int id);
};

// 0x5C20E0 — world object by 1-based id (0 = none).

// 0x5C0AA0 — ctor: base 0x4CD4D0, vptr 0x62C47C, then the table resets.
#ifndef MATCHED_NATIVE
class T4CD4D0Base {
public:
    T4CD4D0Base(int a1);
    T4CD4D0Base(int fd, int a2);  // 0x4CD5C0 load ctor
    ~T4CD4D0Base();
    virtual void V0();
    char pad_04[8];
    unsigned char b_0c;           // +0x0C
    char names_0d[16][0x100];     // +0x0D
    char pad_100d[0x18ec - 0x100d];
    float version_18ec;           // +0x18EC
};
class C_vt62C47C_5C0AA0 : public T4CD4D0Base {
public:
    C_vt62C47C_5C0AA0(int a1);
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[4];
    int limits_19f4[16][6];       // +0x19F4
    char pad_1b74[0x4ccc - 0x1b74];
    int f4ccc;                    // +0x4CCC
    int pad_4cd0;
    int f4cd4;                    // +0x4CD4
    char pad_4cd8[0x51d8 - 0x4cd8];
    int f51d8[3];                 // +0x51D8
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224
    int f5228;                    // +0x5228
    int f522c;                    // +0x522C
    char pad_5230[0x61f0 - 0x5230];
    int f61f0;                    // +0x61F0
    int f61f4;                    // +0x61F4
    void Init_5C1480();
};

// Same object, load-ctor view (full per-player table layout).
class C_vt62C47C_5C0BB0 : public T4CD4D0Base {
public:
    C_vt62C47C_5C0BB0(int fd, int a2);
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[4];
    int limits_19f4[16][6];       // +0x19F4
    int f1b74;                    // +0x1B74
    int f1b78[5];                 // +0x1B78
    int f1b8c[16][0xb4];          // +0x1B8C
    int diplomacy_488c[16][16];            // +0x488C
    int f4c8c[16];                // +0x4C8C
    int f4ccc;                    // +0x4CCC
    int pad_4cd0;
    int f4cd4;                    // +0x4CD4
    int f4cd8[16][20];            // +0x4CD8
    int f51d8[3];                 // +0x51D8
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224
    int f5228;                    // +0x5228
    int f522c;                    // +0x522C
    int f5230[16];                // +0x5230
    int f5270[16][30];            // +0x5270
    int f59f0[16];                // +0x59F0
    int f5a30[16][30];            // +0x5A30
    int f61b0[16];                // +0x61B0
    int f61f0;                    // +0x61F0
    int f61f4;                    // +0x61F4
    void Init_5C1480();
};

// 0x5C0BB0 — load ctor: base 0x4CD5C0(fd, a2), vptr 0x62C47C, table resets,
// then the per-version scenario fields from fd (0x4BE980). 0x5C0D80 is its tail.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
#endif

// ---- from Source/ui/C_cluster_4CED80.cpp
#include "ui/C_cluster_4CED80.hpp"


// sub_4CEDE0 (VA 0x4CEDE0, 0xD bytes) - member: tail-calls the object at +4
// when present.
#include "sim/C_vt62B024.hpp"

// ---- from Source/sim/C_vt62B214.cpp
#include "C_vt62B214.hpp"

extern int __stdcall sub_58A5C0(TlTask62B214* t);   // base task lookup delegate

// The skeleton's own free factory for this class: allocate 0xC and run the
// base init 0x58A130 (vtable 0x62AA3C, +4/+8 cleared), then store the derived
// literal vtable 0x62B214. No caller in the catalog, no `this` read => free
// function; kept in the owning class TU, before 5C2370 in address order.
#include "sim/C_vt62AA3C.hpp"   // S58A130

// Remaining diff is register allocation (~85% of lines equal): the original
// caches this/action/actor/target in esi/di/ebp/ebx at entry and reloads the
// params from their slots later; ours picks other regs per region.
// W11 structure check (code 0xC5E orig vs 0xC36 ours; the rest of the obj size
// is the byte switch table): (1) the first task loop ends `jge post; jmp top`
// with the found block before the post-loop code in the original: an explicit
// latch (`for (i = 0; i < count; ) {... next0: if (++i >= count) break; }`,
// continues as `goto next0`) reproduces it, the 0 store as an immediate and 24
// of the 40 missing bytes, but the diff count rises 518 -> 541 (registers), so
// it is not applied. (2) the original keeps two redundant null tests that ours
// drops: `actor != 0` before the 0x32 block (orig 0x595, all preds know actor
// != 0) and `target != 0` before the 0x252 block (orig 0xBC3; the 0xD block's
// target == 0 edge jumps to it, ours threads it to the Find_58A3C0 tail).
// Dead `&actor` / `&target` takes: dropped, no change.
// WIP: 235 instructions differ (was 268; permute: duplicated merged case bodies for 15/16/18/45/46/50, comm swaps f1c4!=0, owner==actor->owner and f35==4, paren remove v1c condition and paren restore outer; cleaned pads and case label formatting; restored outer paren). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/4 = codegen: all four are our switch table bytes disassembled past the original's body end
// 2026-12-21 (wave 5, 183 -> 177): the permuter's duplicated cls cases merged back (46/50/56 into the
// bits & 2 list, 18/43 into one: 177); merging the s cases 0/15/16/17 costs 21. Left: the original keeps
// actor in ebp and action in di with no zero register (test ebx,ebx); ours has #0 in edi, action in bp.
// The first test's last actor->owner read through an inline accessor (greedy accessor search): 177 -> 175.
static inline TlPlayer62B214* Owner_5C2370(TlUnit62B214* u) { return u->owner; }

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C0AA0)
C_vt62C47C_5C0AA0::C_vt62C47C_5C0AA0(int a1) : T4CD4D0Base(a1)
{
    ((TRIBE_Scenario*)this)->Init_5C1270();
    ((TRIBE_Scenario*)this)->Reset_5C1440();
    Init_5C1480();
    f5224 = 0;
    f5228 = 900;
    f522c = 9000;
    f4ccc = 0;
    f4cd4 = 0;
    int i;
    for (i = 0; i < 3; i++)
        f51d8[i] = 0;
    for (i = 0; i < 16; i++) {
        int* l = limits_19f4[i];
        for (int j = 0; j < 6; j++)
            l[j] = 0;
        f51e4[i] = -1;
    }
    ((TRIBE_Scenario*)this)->Clear_5C12F0();
    f61f0 = -1;
    f61f4 = -1;
}
#endif

MATCH_FUNC(0x5C0B80)
TRIBE_Scenario* TRIBE_Scenario::D_5C0B80(int flags)
{
    ((Td5c0ba0*)this)->Other_5c0ba0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5C0BA0)
void __cdecl sub_5C0BA0()
{
    sub_4CE010();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C0BB0)
C_vt62C47C_5C0BB0::C_vt62C47C_5C0BB0(int fd, int a2) : T4CD4D0Base(fd, a2)
{
    int tmp = 0;
    int i;
    ((TRIBE_Scenario*)this)->Reset_5C1440();
    Init_5C1480();
    ((TRIBE_Scenario*)this)->Clear_5C12F0();
    f5224 = 0;
    f5228 = 900;
    f522c = 9000;
    f4ccc = 0;
    f4cd4 = 0;
    if (version_18ec <= 1.13f) {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, names_0d[i], 0x100);
    }
    if (version_18ec > 1.13f) {
        for (i = 0; i < 16; i++) {
            sub_4BE980(fd, &limits_19f4[i][0], 4);
            sub_4BE980(fd, &limits_19f4[i][1], 4);
            sub_4BE980(fd, &limits_19f4[i][2], 4);
            sub_4BE980(fd, &limits_19f4[i][3], 4);
            if (version_18ec >= 1.17f) {
                sub_4BE980(fd, &limits_19f4[i][4], 4);
                sub_4BE980(fd, &limits_19f4[i][5], 4);
            } else {
                limits_19f4[i][4] = 100;
                limits_19f4[i][5] = 0;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            sub_4BE980(fd, &f19b0[i], 4);
            sub_4BE980(fd, &limits_19f4[i][0], 4);
            sub_4BE980(fd, &limits_19f4[i][1], 4);
            sub_4BE980(fd, &limits_19f4[i][2], 4);
            sub_4BE980(fd, &limits_19f4[i][3], 4);
            sub_4BE980(fd, &flag_1930[i], 4);
            sub_4BE980(fd, &id_1970[i], 4);
            sub_4BE980(fd, &kind_18f0[i], 4);
        }
    }
    if (version_18ec > 1.02f)
        sub_4BE980(fd, &tmp, 4);
    sub_4BE980(fd, &f1b74, 0x18);
    sub_4BE980(fd, &f4ccc, 4);
    if (version_18ec >= 1.13f) {
        sub_4BE980(fd, &f5224, 4);
        sub_4BE980(fd, &f5228, 4);
        sub_4BE980(fd, &f522c, 4);
    } else {
        f5224 = 4;
        f5228 = 900;
        f522c = 9000;
    }
    sub_4BE980(fd, diplomacy_488c, 0x400);
    for (i = 0; i < 16; i++)
        sub_4BE980(fd, f1b8c[i], 0x2d0);
    if (version_18ec > 1.02f)
        sub_4BE980(fd, &tmp, 4);
    if (version_18ec == 1.01f) {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, f4c8c, 0x40);
    }
    if (version_18ec >= 1.02f)
        sub_4BE980(fd, f4c8c, 0x40);
    if (version_18ec >= 1.18f) {
        sub_4BE980(fd, f5230, 0x40);
        sub_4BE980(fd, f5270, 0x780);
        sub_4BE980(fd, f59f0, 0x40);
        sub_4BE980(fd, f5a30, 0x780);
        sub_4BE980(fd, f61b0, 0x40);
        sub_4BE980(fd, f4cd8, 0x500);
    } else if (version_18ec > 1.03f) {
        sub_4BE980(fd, f5270, 0x500);
    }
    if (version_18ec > 1.04f) {
        if (version_18ec < 1.12f) {
            sub_4BE980(fd, f51d8, 4);
            f51d8[1] = 0;
            f51d8[2] = 0;
        } else {
            sub_4BE980(fd, f51d8, 0xc);
        }
    }
    if (version_18ec > 1.05f)
        sub_4BE980(fd, f51e4, 0x40);
    if (version_18ec > 1.02f)
        sub_4BE980(fd, &tmp, 4);
    if (version_18ec >= 1.19f) {
        sub_4BE980(fd, &f61f0, 4);
        sub_4BE980(fd, &f61f4, 4);
    } else {
        f61f0 = -1;
        f61f4 = -1;
    }
    f1b74 = b_0c;
}
#endif

MATCH_FUNC(0x5C1080)
void TRIBE_Scenario::Save_5C1080(int fd)
{
    int marker = -99;
    ApplyLists_5C2100();
    Save_4CEDF0(fd);
    int i;
    for (i = 0; i < 16; i++) {
        sub_4BEBD0(fd, &limits_19f4[i][0], 4);
        sub_4BEBD0(fd, &limits_19f4[i][1], 4);
        sub_4BEBD0(fd, &limits_19f4[i][2], 4);
        sub_4BEBD0(fd, &limits_19f4[i][3], 4);
        sub_4BEBD0(fd, &limits_19f4[i][4], 4);
        sub_4BEBD0(fd, &limits_19f4[i][5], 4);
    }
    sub_4BEBD0(fd, &marker, 4);
    sub_4BEBD0(fd, &f1b74, 0x18);
    sub_4BEBD0(fd, &f4ccc, 4);
    sub_4BEBD0(fd, &f5224, 4);
    sub_4BEBD0(fd, &f5228, 4);
    sub_4BEBD0(fd, &f522c, 4);
    sub_4BEBD0(fd, diplomacy_488c, 0x400);
    for (i = 0; i < 16; i++)
        sub_4BEBD0(fd, &f1b8c[i * 0xb4], 0x2d0);
    sub_4BEBD0(fd, &marker, 4);
    sub_4BEBD0(fd, f4c8c, 0x40);
    sub_4BEBD0(fd, f5230, 0x40);
    sub_4BEBD0(fd, f5270, 0x780);
    sub_4BEBD0(fd, f59f0, 0x40);
    sub_4BEBD0(fd, f5a30, 0x780);
    sub_4BEBD0(fd, f61b0, 0x40);
    sub_4BEBD0(fd, f4cd8, 0x500);
    sub_4BEBD0(fd, f51d8, 0xc);
    sub_4BEBD0(fd, f51e4, 0x40);
    sub_4BEBD0(fd, &marker, 4);
    sub_4BEBD0(fd, &f61f0, 4);
    sub_4BEBD0(fd, &f61f4, 4);
}

// 0x5C1270 — per-player defaults (limits 100/200/200/200/100, ids 1..16).
MATCH_FUNC(0x5C1270)
void TRIBE_Scenario::Init_5C1270()
{
    for (int i = 0; i < 16; i++) {
        int* l = limits_19f4[i];
        for (int j = 0; j < 6; j++)
            l[j] = 0;
        f19b0[i] = 0;
        l[0] = 100;
        l[1] = 200;
        l[2] = 200;
        l[3] = 200;
        l[4] = 100;
        l[5] = 0;
        flag_1930[i] = 0;
        id_1970[i] = i + 1;
        kind_18f0[i] = 4;
        f4c8c[i] = 0;
        f51e4[i] = 0;
    }
    flag_1930[0] = 1;
}

// 0x5C12F0 — clear the per-player id tables to -1.
MATCH_FUNC(0x5C12F0)
void TRIBE_Scenario::Clear_5C12F0()
{
    for (int i = 0; i < 16; i++) {
        f5230[i] = 0;
        f59f0[i] = 0;
        f61b0[i] = 0;
        int j;
        for (j = 0; j < 30; j++)
            f5270[i][j] = -1;
        for (j = 0; j < 30; j++)
            f5a30[i][j] = -1;
        for (j = 0; j < 20; j++)
            f4cd8[i][j] = -1;
    }
}

MATCH_FUNC(0x5C1360)
int TRIBE_Scenario::Set_5C1360(int value)
{
    int result = value;
    if (result < 0)
        result = 0;
    else if (result > 1)
        result = 1;
    return this->f4ccc = result;
}

MATCH_FUNC(0x5C1390)
int S5CGetBulk::Get_5C1390()
{
    return *(int*)((char*)this + 0x4ccc);
}

MATCH_FUNC(0x5C13A0)
void TRIBE_Scenario::M_5C13A0(int v)
{
    this->f5224 = v;
    if (v != 4)
        this->f_c = 1;
}

MATCH_FUNC(0x5C13C0)
int S5CGetBulk::Get_5C13C0()
{
    return *(int*)((char*)this + 0x5224);
}

MATCH_FUNC(0x5C13D0)
void S5CSetBulk::SetInt_5C13D0(int v)
{
    *(int*)((char*)this + 0x5228) = v;
}

MATCH_FUNC(0x5C13E0)
int S5CGetBulk::Get_5C13E0()
{
    return *(int*)((char*)this + 0x5228);
}

MATCH_FUNC(0x5C13F0)
void S5CSetBulk::SetInt_5C13F0(int v)
{
    *(int*)((char*)this + 0x522c) = v;
}

MATCH_FUNC(0x5C1400)
int S5CGetBulk::Get_5C1400()
{
    return *(int*)((char*)this + 0x522c);
}

MATCH_FUNC(0x5C1410)
int C_cluster_4CED80::Set_5C1410(int value)
{
    int result = value;
    if (result < 0)
        result = 0;
    else if (result > 0x10)
        result = 0xf;
    return this->field_4CD4 = result;
}

// 0x5C1440 — reset the 0xB40-entry table at +0x1B8C.
MATCH_FUNC(0x5C1440)
void TRIBE_Scenario::Reset_5C1440()
{
    f1b74 = 1;
    f1b78[0] = 0;
    f1b78[1] = 0;
    f1b78[2] = 0;
    f1b78[3] = 0;
    f1b78[4] = 0;
    for (int i = 0; i < 0xb40; i++)
        f1b8c[i] = 0;
}

MATCH_FUNC(0x5C1480)
void TRIBE_Scenario::Init_5C1480()
{
    for (int i = 0; i < 0x100; ++i)
        ((int*)this)[(0x488c / 4) + i] = 3;
}

// 0x5C14A0 — set the +0x488C 16x16 relation cell (values 0/1/3 only).
MATCH_FUNC(0x5C14A0)
void TRIBE_Scenario::SetDiplomacy_5C14A0(int a, int b, int v)
{
    if (v == 1 || v == 3 || v == 0) {
        if (a >= 0 && a < 16 && b >= 0 && b < 16)
            diplomacy_488c[a][b] = v;
    }
}

MATCH_FUNC(0x5C14E0)
int TRIBE_Scenario::GetDiplomacy_5C14E0(int a2, int a3)
{
    if (a2 < 0 || a2 >= 0x10 || a3 < 0 || a3 >= 0x10)
        return -1;
    else
        return ((int*)((char*)this + 0x488c))[16 * a2 + a3];
}

MATCH_FUNC(0x5C1510)
void TRIBE_Scenario::Set_5C1510(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f4 + index * 24) = value;
}

MATCH_FUNC(0x5C1530)
void TRIBE_Scenario::Set_5C1530(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f8 + index * 24) = value;
}

MATCH_FUNC(0x5C1550)
void TRIBE_Scenario::Set_5C1550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19fc + index * 24) = value;
}

MATCH_FUNC(0x5C1570)
void TRIBE_Scenario::Set_5C1570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1a00 + index * 24) = value;
}

// 0x5C1590 — set the +0x1B74 flag to 0/1 and mirror it into the +0x0C byte
// (folded setter 0x54ADD0).
MATCH_FUNC(0x5C1590)
void TRIBE_Scenario::SetFlag_5C1590(int on)
{
    if (on) {
        f1b74 = 1;
        ((RGE_Action_Guard*)this)->SetByte_54ADD0(1);
    } else {
        f1b74 = 0;
        ((RGE_Action_Guard*)this)->SetByte_54ADD0(0);
    }
}

MATCH_FUNC(0x5C15C0)
void S5CSetBulk::SetInt_5C15C0(int v)
{
    *(int*)((char*)this + 0x1b78) = v;
}

MATCH_FUNC(0x5C15D0)
void S5CSetBulk::SetInt_5C15D0(int v)
{
    *(int*)((char*)this + 0x1b7c) = v;
}

MATCH_FUNC(0x5C15E0)
void S5CSetBulk::SetInt_5C15E0(int v)
{
    *(int*)((char*)this + 0x1b80) = v;
}

MATCH_FUNC(0x5C15F0)
void S5CSetBulk::SetInt_5C15F0(int v)
{
    *(int*)((char*)this + 0x1b84) = v;
}

MATCH_FUNC(0x5C1600)
void S5CSetBulk::SetInt_5C1600(int v)
{
    *(int*)((char*)this + 0x1b88) = v;
}

// 0x5C1610 / 0x5C1810 / 0x5C1830 — per-player setters on the +0x4C8C /
// +0x51D8 / +0x51E4 tables.
MATCH_FUNC(0x5C1610)
void TRIBE_Scenario::Set_5C1610(int index, int v)
{
    f4c8c[index] = v;
}

// 0x5C1630..0x5C18D0 — append / clear / get on the three per-player id lists.
MATCH_FUNC(0x5C1630)
int TRIBE_Scenario::Add_5C1630(int p, int v)
{
    if (p >= 0 && p < 16 && f5230[p] < 30) {
        f5270[p][f5230[p]] = v;
        f5230[p]++;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x5C1680)
int TRIBE_Scenario::Add_5C1680(int p, int v)
{
    if (p >= 0 && p < 16 && f59f0[p] < 30) {
        f5a30[p][f59f0[p]] = v;
        f59f0[p]++;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x5C16D0)
int TRIBE_Scenario::Add_5C16D0(int p, int v)
{
    if (p >= 0 && p < 16 && f61b0[p] < 20) {
        f4cd8[p][f61b0[p]] = v;
        f61b0[p]++;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x5C1720)
void TRIBE_Scenario::Clr_5C1720(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f5230[p]; i++)
            f5270[p][i] = -1;
        f5230[p] = 0;
    }
}

MATCH_FUNC(0x5C1770)
void TRIBE_Scenario::Clr_5C1770(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f59f0[p]; i++)
            f5a30[p][i] = -1;
        f59f0[p] = 0;
    }
}

MATCH_FUNC(0x5C17C0)
void TRIBE_Scenario::Clr_5C17C0(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f61b0[p]; i++)
            f4cd8[p][i] = -1;
        f61b0[p] = 0;
    }
}

MATCH_FUNC(0x5C1810)
void TRIBE_Scenario::Set_5C1810(int index, int v)
{
    f51d8[index] = v;
}

MATCH_FUNC(0x5C1830)
void TRIBE_Scenario::Set_5C1830(int index, int v)
{
    f51e4[index] = v;
}

MATCH_FUNC(0x5C1850)
int TRIBE_Scenario::Get_5C1850(int p, int i)
{
    if (p >= 0 && p < 16 && i < f5230[p])
        return f5270[p][i];
    return -1;
}

MATCH_FUNC(0x5C1890)
int TRIBE_Scenario::Get_5C1890(int p, int i)
{
    if (p >= 0 && p < 16 && i < f59f0[p])
        return f5a30[p][i];
    return -1;
}

MATCH_FUNC(0x5C18D0)
int TRIBE_Scenario::Get_5C18D0(int p, int i)
{
    if (p >= 0 && p < 16 && i < f61b0[p])
        return f4cd8[p][i];
    return -1;
}

MATCH_FUNC(0x5C1910)
int TRIBE_Scenario::Get_5C1910(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a08 + index * 24);
}

MATCH_FUNC(0x5C1930)
int TRIBE_Scenario::Get_5C1930(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a04 + index * 24);
}

MATCH_FUNC(0x5C1950)
int TRIBE_Scenario::Get_5C1950(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f4 + index * 24);
}

MATCH_FUNC(0x5C1970)
int TRIBE_Scenario::Get_5C1970(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f8 + index * 24);
}

MATCH_FUNC(0x5C1990)
int TRIBE_Scenario::Get_5C1990(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19fc + index * 24);
}

MATCH_FUNC(0x5C19B0)
int TRIBE_Scenario::Get_5C19B0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a00 + index * 24);
}

MATCH_FUNC(0x5C19D0)
int S5CGetBulk::Get_5C19D0()
{
    return *(int*)((char*)this + 0x1b74);
}

MATCH_FUNC(0x5C19E0)
int S5CGetBulk::Get_5C19E0()
{
    return *(int*)((char*)this + 0x1b7c);
}

MATCH_FUNC(0x5C19F0)
int S5CGetBulk::Get_5C19F0()
{
    return *(int*)((char*)this + 0x1b84);
}

MATCH_FUNC(0x5C1A00)
int C_cluster_4CED80::Get_5C1A00(int a2)
{
    return this->records[180 * this->field_4CD4 + 15 * a2];
}

MATCH_FUNC(0x5C1A20)
int TRIBE_Scenario::Get_5C1A20(int index)
{
    return *(int*)((char*)this + 0x4c8c + index * 4);
}

MATCH_FUNC(0x5C1A30)
int TRIBE_Scenario::Get_5C1A30(int index)
{
    return *(int*)((char*)this + 0x51d8 + index * 4);
}

MATCH_FUNC(0x5C1A40)
int TRIBE_Scenario::Get_5C1A40(int index)
{
    return *(int*)((char*)this + 0x51e4 + index * 4);
}

MATCH_FUNC(0x5C1A50)
void TRIBE_Scenario::Apply_5C1A50()
{
    for (int p = 1; p < world_08->player_count_48; p++) {
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(0, (float)Get_5C1990(p - 1));
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(2, (float)Get_5C19B0(p - 1));
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(3, (float)Get_5C1950(p - 1));
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(1, (float)Get_5C1970(p - 1));
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(0x38, (float)Get_5C1930(p - 1));
        ((TRIBE_Player**)world_08->players_4c)[p]->SetAttr_4AC250(9, (float)Get_5C1910(p - 1));
        for (int j = 1; j < world_08->player_count_48; j++) {
            if (j != p) {
                char s;
                switch (diplomacy_488c[p - 1][j - 1]) {
                case 0:
                    s = 4;
                    break;
                case 1:
                    s = 3;
                    break;
                case 3:
                    s = 2;
                    break;
                default:
                    continue;
                }
                ((TRIBE_Player**)world_08->players_4c)[p]->SetStance_5A47A0(j, s);
            }
        }
        ((TRIBE_Player**)world_08->players_4c)[p]->ResetStance_4AD420((char)f4c8c[p - 1]);
    }
}

MATCH_FUNC(0x5C1C30)
void TRIBE_Scenario::Refresh_5C1C30(int apply)
{
    if (apply)
        Apply_5C1A50();
    int p;
    for (p = 1; p < world_08->player_count_48; p++)
        ((TRIBE_Victory_Conditions*)((TRIBE_Player**)world_08->players_4c)[p]->score_84)->Clear_5D1580();
    if (f5224 == 4) {
        if (f4ccc) {
            for (p = 1; p < world_08->player_count_48; p++) {
                TRIBE_Victory_Conditions* v = ((TRIBE_Victory_Conditions*)((TRIBE_Player**)world_08->players_4c)[p]->score_84);
                if (f1b78[3])
                    v->AddExplored_5D14C0(8, f1b78[3], 1);
                if (f1b78[0])
                    v->AddAttr_5D1470(8, 0xe, f1b78[0], 1);
                if (f1b78[1])
                    v->AddAttr_5D1470(8, 7, f1b78[1], 1);
                if (f1b78[2])
                    v->AddAttr_5D1470(8, 0xd, f1b78[2], 0);
                if (f1b78[4])
                    v->AddAttr_5D1470(8, 3, f1b78[4], 1);
            }
        }
        if (!f4ccc) {
            for (p = 1; p < world_08->player_count_48; p++) {
                TRIBE_Victory_Conditions* v = ((TRIBE_Victory_Conditions*)((TRIBE_Player**)world_08->players_4c)[p]->score_84);
                if (f1b78[3])
                    v->AddExplored_5D14C0(8, f1b78[3], 1);
                if (f1b78[0])
                    v->AddAttr_5D1470(9, 0xe, f1b78[0], 1);
                if (f1b78[1])
                    v->AddAttr_5D1470(0xa, 7, f1b78[1], 1);
                if (f1b78[2])
                    v->AddAttr_5D1470(0xb, 0xd, f1b78[2], 0);
                if (f1b78[4])
                    v->AddAttr_5D1470(0xc, 3, f1b78[4], 1);
            }
        }
    }
    T5C1C30Self* self = (T5C1C30Self*)this;
    for (int q = 0; q < world_08->player_count_48 - 1; q++) {
        TRIBE_Victory_Conditions* v = ((TRIBE_Victory_Conditions*)((TRIBE_Player**)world_08->players_4c)[q + 1]->score_84);
        for (int k = 0; k < 12; k++) {
            if (conds_1b8c[q][k].type_20 == 0)
                continue;
            if (conds_1b8c[q][k].type_20 == 4) {
                if (conds_1b8c[q][k].sub_28 == 6)
                    v->AddExplored_5D14C0(1, conds_1b8c[q][k].amount_24, 1);
                else if (conds_1b8c[q][k].sub_28 == 4)
                    v->AddAttr_5D1470(1, 0xb, conds_1b8c[q][k].amount_24, 0);
                else if (conds_1b8c[q][k].sub_28 == 3)
                    v->AddAttr_5D1470(1, 0, conds_1b8c[q][k].amount_24, 0);
                else if (conds_1b8c[q][k].sub_28 == 2)
                    v->AddAttr_5D1470(1, 2, conds_1b8c[q][k].amount_24, 0);
                else if (conds_1b8c[q][k].sub_28 == 1)
                    v->AddAttr_5D1470(1, 1, conds_1b8c[q][k].amount_24, 0);
                else if (conds_1b8c[q][k].sub_28 == 0)
                    v->AddAttr_5D1470(1, 3, conds_1b8c[q][k].amount_24, 0);
                else if (conds_1b8c[q][k].sub_28 == 5)
                    v->AddAttr_5D1470(1, 6, conds_1b8c[q][k].amount_24, 0);
            } else if (conds_1b8c[q][k].type_20 == 6)
                v->AddAttr_5D1470(1, conds_1b8c[q][k].sub_28, conds_1b8c[q][k].amount_24, 0);
            else if (conds_1b8c[q][k].type_20 == 5)
                v->AddDestroy_5D1270(1, (RGE_Static_Object*)self->GetObject_00(conds_1b8c[q][k].obj_2c), 1);
            else if (conds_1b8c[q][k].type_20 == 3) {
                if (self->GetObject_00(conds_1b8c[q][k].obj_30))
                    v->AddNear_5D13F0(1, (RGE_Static_Object*)self->GetObject_00(conds_1b8c[q][k].obj_2c),
                                      (RGE_Static_Object*)self->GetObject_00(conds_1b8c[q][k].obj_30));
                else
                    v->AddInArea_5D1430(1, (RGE_Static_Object*)self->GetObject_00(conds_1b8c[q][k].obj_2c),
                                        conds_1b8c[q][k].x0_10, conds_1b8c[q][k].y0_14, conds_1b8c[q][k].x1_18, conds_1b8c[q][k].y1_1c);
            } else if (conds_1b8c[q][k].type_20 == 2) {
                float x1 = conds_1b8c[q][k].x1_18;
                if (x1 > 0.0)
                    v->AddCountArea_5D12D0(1, conds_1b8c[q][k].obj_type_00, conds_1b8c[q][k].amount_24, conds_1b8c[q][k].x0_10, conds_1b8c[q][k].y0_14,
                                           x1, conds_1b8c[q][k].y1_1c, 0);
                else
                    v->AddCount_5D12A0(1, conds_1b8c[q][k].obj_type_00, conds_1b8c[q][k].amount_24, 0);
            } else if (conds_1b8c[q][k].type_20 == 7)
                v->AddTech_5C3140(1, conds_1b8c[q][k].sub_28);
            else if (conds_1b8c[q][k].type_20 == 1) {
                if (conds_1b8c[q][k].obj_type_00 && conds_1b8c[q][k].none_left_04)
                    v->AddNoneLeft_5D1390(1, conds_1b8c[q][k].obj_type_00, 0);
                else if (conds_1b8c[q][k].player_08 && conds_1b8c[q][k].obj_type_00)
                    v->AddLost_5D1350(1, conds_1b8c[q][k].obj_type_00, conds_1b8c[q][k].amount_24,
                                      (ScorePlayer5C30C0*)((TRIBE_Player**)world_08->players_4c)[conds_1b8c[q][k].player_08]);
                else if (conds_1b8c[q][k].player_08)
                    v->AddDefeated_5D13C0(1, (ScorePlayer5C30C0*)((TRIBE_Player**)world_08->players_4c)[conds_1b8c[q][k].player_08]);
                else if (self->GetObject_00(conds_1b8c[q][k].obj_2c))
                    v->AddKeep_5D1320(1, (RGE_Static_Object*)self->GetObject_00(conds_1b8c[q][k].obj_2c));
            }
        }
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C20E0)
void* TRIBE_Scenario::GetObject_5C20E0(int id)
{
    void* r = 0;
    if (id > 0)
        r = world_08->GetObject_5EA420(id - 1);
    return r;
}
#endif

// 0x5C2100 — apply the +0x5270 lists to every player (tech 0x59FAD0, off).
MATCH_FUNC(0x5C2100)
void TRIBE_Scenario::ApplyLists_5C2100()
{
    if (!world_08)
        return;
    for (int i = 1; i < world_08->player_count_48; i++) {
        TRIBE_Player* p = ((TRIBE_Player**)world_08->players_4c)[i];
        int k = i - 1;
        if (p) {
            for (int j = 0; j < f5230[k]; j++)
                p->Tech_59FAD0(f5270[k][j], 0);
        }
    }
}

// 0x5C21A0 — any of the 16 slots (0x4CEDC0 active) has one of its 12
// entries set (0x5C1A00 after selecting the slot with 0x5C1410).
MATCH_FUNC(0x5C21A0)
int C_cluster_4CED80::AnyActive_5C21A0()
{
    for (int i = 0; i < 0x10; i++) {
        if (Get_4CEDC0(i)) {
            Set_5C1410(i);
            for (int j = 0; j < 0xc; j++) {
                if (Get_5C1A00(j))
                    return 1;
            }
        }
    }
    return 0;
}

// 0x5C21F0 — apply one player's lists: techs, then +0x5A30/+0x4CD8 object
// types enabled (+0x5B=1, +0x5A=0; type 0x6D sets attr +0xC0 = 1.0), the
// tech refresh 0x591290 and the civ-style 0x59FB00 unless game mode 7.
MATCH_FUNC(0x5C21F0)
void TRIBE_Scenario::ApplyPlayerLists_5C21F0(TRIBE_Player* p)
{
    int flag = 0;
    if (!p)
        return;
    int idx = p->player_id - 1;
    if (idx < 0)
        return;
    int i;
    for (i = 0; i < f5230[idx]; i++)
        p->Tech_59FAD0(f5270[idx][i], 0);
    for (i = 0; i < f59f0[idx]; i++) {
        int t = f5a30[idx][i];
        if (t >= 0 && t < p->obj_count && ((T5C21F0Obj**)p->masters_74)[t]) {
            ((T5C21F0Obj**)p->masters_74)[t]->b_5b = 1;
            ((T5C21F0Obj**)p->masters_74)[t]->b_5a = 0;
        }
    }
    for (i = 0; i < f61b0[idx]; i++) {
        int t = f4cd8[idx][i];
        if (t >= 0 && t < p->obj_count && ((T5C21F0Obj**)p->masters_74)[t]) {
            if (t == 0x6d)
                flag = 1;
            ((T5C21F0Obj**)p->masters_74)[t]->b_5b = 1;
            ((T5C21F0Obj**)p->masters_74)[t]->b_5a = 0;
        }
    }
    p->tech_102c->Sweep_591290();
    if (g_game_6645c4->gameMode_1D8 != 7) {
        switch (f51e4[idx]) {
        case 1: p->Age_59FB00(0x19); break;
        case 2: p->Age_59FB00(0x17); break;
        case 3: p->Age_59FB00(0x18); break;
        case 4: p->Age_59FB00(0x27); break;
        }
    }
    if (flag == 1)
        ((T5C21F0Attr*)p->attrs)->f_c0 = 1.0f;
}

// 2026-12-23 wave 11 (175 -> 154, orsplit): the last loop's `(action == -1 || action == 0x6e)` guard as two ifs. The same
// split at any other loop, or a second one on top: no gain. casesplit (own copy per shared case label): no gain.
// 2026-12-23 wave 11 (154): joint grid (1436 compiles, self/this and split per loop, flag, bits, head): nothing below 154. A char
// flag gives 134 but the original stores a dword. The original has actor in ebp and action in edi and stores the flag as an immediate.
WIP_FUNC(0x5C2370)
TlTask62B214* C_vt62B214::GetTask_5C2370(TlUnit62B214* actor, TRIBE_Master_Building_Object* master, TlUnit62B214* target,
                                         int a4, int a5, int a6, short action, int a8)
{
#ifndef MATCHED_NATIVE
    C_vt62B214* self = this;
    int flag = 0;

    if ((a8 == 1 || action == 3) && target != 0
        && (target->owner == actor->owner
            || ((actor->owner->v1c(target->owner->id) && target->owner->v1c(Owner_5C2370(actor)->id))))
        && target->owner->id != 0 && target->state == 2 && target->master->type_04 == 0x50
        && master->type_04 == 0x46) {
        TlUnit62B214* u = target;
        if (target->f1c4 != 0) u = target->f1c4;
        TRIBE_Master_Building_Object* um = u->master;
        if (um->garrison_capacity_30 > 0) {
            for (int i = 0; i < count; i++) {
                TlTask62B214* t = list[i];
                if (t->action_type == 3 && t->f08 == 3 && (action == -1 || action == 3)) {
                    unsigned char bits = um->garrison_type_200;
                    switch (master->cls_16) {
                    case 0: case 6: case 44: case 45: case 46: case 50: case 56:
                        if (!(bits & 2)) continue;
                        break;
                    case 12: case 36: case 47: case 57:
                        if (!(bits & 4)) continue;
                        break;
                    case 4: case 19: case 59:
                        if (!(bits & 1)) continue;
                        break;
                    case 18: case 43:
                        if (!(bits & 8)) continue;
                        break;
                    default:
                        continue;
                    }
                    short x;
                    int y;
                    int z;
                    u->v36c(&x, &y, &z, 0, 0);
                    if (x == 0x7c || x == 0x7d) return 0;
                    return t;
                }
            }
        }
        if (action == -1 && master->cls_16 == 4) flag = 1;
    }
    if (action == 3 && (target == 0 || target->master->cls_16 != 0x14)) return 0;
    if (a8 == 2) return 0;

    if (target != 0 && target->master->type_04 == 0x50 && 0 != target->f1c4) target = target->f1c4;

    if (actor != 0) {
        if (actor->f4c == 0x39 && target != 0 && target->state == 2
            && target->owner->id == actor->owner->id && target->master->id_10 == 0x6d) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x87) return t;
            }
        }
        if (actor->owner->attributes[95] == 2.0f
            && (actor->master->id_10 == 0x1c0 || actor->master->id_10 == 0x222)
            && target != 0 && target->master->cls_16 == 4
            && actor->owner->v18(target->owner->id)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x87) return t;
            }
        }
        if (actor->owner->attributes[95] == 3.0f
            && (actor->master->id_10 == 0x1c0 || actor->master->id_10 == 0x222)
            && target != 0 && target->master->cls_16 == 3
            && actor->owner->v18(target->owner->id)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x7a) return t;
            }
        }
    }

    short s = actor->f4c;
    if (s != -1 && actor->f44 > 0.0f && target != 0 && target->state == 2
        && target->owner->id == actor->owner->id) {
        int alt = -1;
        int want;
        if (master->cls_16 == 0x15) {
            switch (s) {
            case 9: case 0x11:
                want = 0x2d;
                break;
            default:
                goto skip;
            }
        } else {
            switch (s) {
            case 2: case 3: case 56:
                want = 0x6d; alt = 0x248;
                break;
            case 1:
                want = 0x6d; alt = 0x232;
                break;
            case 0: case 15:
                want = 0x6d; alt = 0x44;
                break;
                case 16:
                want = 0x6d; alt = 0x44;
                break;
                case 17:
                want = 0x6d; alt = 0x44;
                break;
            default:
                goto skip;
            }
        }
        int tid = target->master->id_10;
        if (tid == want || tid == alt) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->f14 == s && (t->action_type == 5 || t->action_type == 0x6e || t->action_type == 0x6f)
                    && (action == -1 || action == t->action_type))
                    return t;
            }
        }
        if (tid == want || tid == alt) return 0;
    }
skip:
    if (target != 0) {
        if (actor != 0 && actor->owner == target->owner && target->master->type_04 == 0x50 && target->state == 0) {
            int r1;
            int r2;
            int r3;
            target->v36c(&r1, &r2, &r3, 0, 0);
            if ((short)r3 == 100) {
                r1 = 0;
            } else if ((short)r1 == 0x7c || (short)r1 == 0x7d) {
                goto not_bld;
            }
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x65 && (action == -1 || action == 0x65)) return t;
            }
            return 0;
        }
not_bld:
        if (actor != 0 && target->master->id_10 == 0x32) {
            int found = 0;
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 5 && t->f0a == 0x32 && (action == -1 || action == 5)) {
                    if (actor->vd8() == target || !target->f4f) return t;
                    found = 1;
                }
            }
            if ((found || actor->master->cls_16 == 4) && action == -1) return 0;
        }
        if ((target->owner == actor->owner
             || (actor->owner->v1c(target->owner->id) && target->owner->v1c(actor->owner->id)))
            && target->state < 3 && target->master->cls_16 == 0x14) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 3 && t->f08 == 0x14 && (action == -1 || action == 3)) return t;
            }
            if (action == 3) return 0;
            if (action == -1) flag = 1;
        }
        if (target->state < 3 && (target->master->id_10 == 0x2d || target->master->id_10 == 0x54)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x6f
                    && (t->f0a == target->master->id_10 || t->f08 == target->master->cls_16)
                    && (action == -1 || action == 0x6f))
                    return t;
            }
        }
        if (actor != 0
            && (target->owner == actor->owner || target->owner->id == 0
                || actor->owner->v1c(target->owner->id))) {
            TRIBE_Master_Building_Object* m = target->master;
            if ((m->type_04 == 0x50 || m->cls_16 == 0x14 || m->cls_16 == 0x15
                 || m->cls_16 == 0x16 || m->cls_16 == 2 || m->cls_16 == 0x35
                 || m->cls_16 == 0xd || m->cls_16 == 0x33 || m->cls_16 == 0x36
                 || m->cls_16 == 0x37)
                && m->hit_points_2a > target->hp && target->state < 3) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x6a && (t->f08 == -1 || t->f08 == 0)
                        && (action == -1 || action == 0x6a))
                        return t;
                }
            }
        }
    }
    if (flag) return 0;

    if (actor != 0) {
        short mc = master->cls_16;
        if (mc == 0x12) {
            if (target != 0) {
            if (target->owner != actor->owner && target->state < 3 && target->owner->id > 0
                && !actor->owner->v1c(target->owner->id)) {
                short g = target->master->cls_16;
                if (g != 1 && g != 0x2a && g != 0x3a && g != 0xe && target->master->id_10 != 0x32) {
                    for (int i = 0; i < self->count; i++) {
                        TlTask62B214* t = self->list[i];
                        if (t->action_type == 0x68 && (action == -1 || action == 0x68)) return t;
                    }
                    return 0;
                }
            }
            if (target->master->cls_16 == 0x2a) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x84 && (action == -1 || action == 0x84)) return t;
                }
            }
            if (target->owner == actor->owner || actor->owner->v1c(target->owner->id)) {
                TRIBE_Master_Building_Object* m = target->master;
                if (m->hit_points_2a > target->hp && target->state < 3) {
                    short g = m->cls_16;
                    if (g != 0x15 && g != 2 && g != 0x14 && g != 0x16 && g != 0x35 && g != 0x33
                        && g != 0x36 && g != 0xd && g != 0x37 && g != 1 && g != 0x1b && g != 0x34
                        && g != 0x27 && g != 3) {
                        for (int i = 0; i < self->count; i++) {
                            TlTask62B214* t = self->list[i];
                            if (t->action_type == 0x69 && (action == -1 || action == 0x69)) return t;
                        }
                        return 0;
                    }
                }
            }
            }
            return 0;
        }
        if (mc == 0x35 && target != 0 && target->owner != actor->owner && target->state < 3
            && target->owner->id > 0 && !actor->owner->v1c(target->owner->id)) {
            short g = target->master->cls_16;
            if (g == 2 || g == 0x14 || g == 0x15 || g == 0x16 || g == 0x35) {
                for (int i = 0; i < self->count; i++) {
                    TlTask62B214* t = self->list[i];
                    if (t->action_type == 0x68 && (action == -1 || action == 0x68)) return t;
                }
                return 0;
            }
        }
        if (target != 0 && target->state < 3
            && (target->owner == actor->owner || actor->owner->v1c(target->owner->id)
                || target->master->cls_16 == 1)) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0xd) return (action == t->action_type) ? t : 0;
            }
        }
        if (target != 0 && target->master->id_10 == 0x252 && actor->master->cls_16 == 4) {
            for (int i = 0; i < self->count; i++) {
                TlTask62B214* t = self->list[i];
                if (t->action_type == 0x6e && t->f0a == 0x252 && action == -1) return t;
                if (t->action_type == 0x6e && t->f0a == 0x252 && action == 0x6e) return t;
            }
            return 0;
        }
    }
    return Find_58A3C0(actor, master, target, a4, a5, a6, -1, 0);
#else
    return 0;
#endif
}

// 0x5C3070 — slot 2 task lookup: a task whose +6 type word is 0x68 asks for
// the base target lookup (returns 1); otherwise delegate to 0x58A5C0.
MATCH_FUNC(0x5C3070)
int C_vt62B214::Check_5C3070(TlTask62B214* t)
{
    if (t->action_type == 0x68)
        return 1;
    return sub_58A5C0(t);
}
