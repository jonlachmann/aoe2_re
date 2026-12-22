// RGE_RMM_Standard_Module — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt623AE4.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4C9FF0 — tail-call forwarder to 0x4C1160.
extern void sub_4C1160();

// 0x4CA060 — run the reset helper and report success.
#include "ui/C_vt6237E0.hpp"   // folded: T4C1510

class Td4c9ff0 {
public:
    void Other_4c9ff0();
};

// 0x4CA000 — construct via helper then install vtable 0x623AE4.
extern char g_vt_623AE4;
class Tc4C0F90 {
public:
    void Other_4C0F90(int a1);
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4C9FA0 — constructor: base ctor 0x4C0AE0, then vtable 0x623AE4.
MATCH_FUNC(0x4C9FA0)
RGE_RMM_Standard_Module* RGE_RMM_Standard_Module::Ctor_4C9FA0(int a1, int a2, int a3, int a4)
{
    Ctor_4C0AE0(a1, a2, a3, a4);
    *(void**)this = &g_vt_623AE4;
    return this;
}

MATCH_FUNC(0x4C9FD0)
RGE_RMM_Standard_Module* RGE_RMM_Standard_Module::D_4C9FD0(int flags)
{
    ((Td4c9ff0*)this)->Other_4c9ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4C9FF0)
void __cdecl sub_4C9FF0()
{
    sub_4C1160();
}
MATCH_FUNC(0x4CA000)
RGE_RMM_Standard_Module* RGE_RMM_Standard_Module::Init_4CA000(int a1)
{
    ((Tc4C0F90*)this)->Other_4C0F90(a1);
    *(void**)this = &g_vt_623AE4;
    return this;
}
// 0x4CA020 — slot: run the base generator 0x4C14B0 with the 5th flag replaced
// by "game object +0x1230 byte is clear".
MATCH_FUNC(0x4CA020)
char RGE_RMM_Standard_Module::Generate_4CA020(int a1, int a2, int a3, int a4, char a5)
{
    a5 = g_game_6645c4->Get_5BB0F0() == 0;
    Generate_4C14B0(a1, a2, a3, a4, a5);
    return 1;
}

MATCH_FUNC(0x4CA060)
char RGE_RMM_Standard_Module::Reset_4CA060()
{
    this->Reset_4C1510();
    return 1;
}

// 0x4CA070 — slot 8: base land setup 0x4C1910, then randomise the land
// corner/edge anchors (types < 5 and 8), the teams (types 2..6 and 8) and
// the per-land size (types 5 and 8: 70% of the inner map area split evenly).
extern int __cdecl rand_5FCA45();
extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);
MATCH_FUNC(0x4CA070)
void RGE_RMM_Standard_Module::InitLands_4CA070(int a1)
{
    int i;
    InitLands_4C1910(a1);
    if (map_type_3c < 5) {
        if (rand_5FCA45() < 0x3fff) {
            left_1468 = -1;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].left_20 = -1;
        }
        if (rand_5FCA45() < 0x3fff) {
            top_146c = -1;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].top_24 = -1;
        }
        if (rand_5FCA45() < 0x3fff) {
            right_1470 = right_14;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].right_28 = right_14;
        }
        if (rand_5FCA45() < 0x3fff) {
            bottom_1474 = h_18;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].bottom_2c = h_18;
        }
    }
    if (map_type_3c == 8) {
        if (rand_5FCA45() < 0x3fff) {
            right_1470 = right_14;
            left_1468 = -1;
            for (i = 0; i < land_count_1460; i++) {
                land_44[i].left_20 = -1;
                land_44[i].right_28 = right_14;
            }
        } else {
            bottom_1474 = h_18;
            top_146c = -1;
            for (i = 0; i < land_count_1460; i++) {
                land_44[i].top_24 = -1;
                land_44[i].bottom_2c = h_18;
            }
        }
    }
    if ((map_type_3c >= 2 && map_type_3c <= 6) || map_type_3c == 8) {
        if (rand_5FCA45() < 0x3fff) {
            if (rand_5FCA45() < 0x3fff) {
                for (i = 0; i < land_count_1460; i += 2)
                    land_44[i].team_18 = 0;
            } else {
                for (i = 0; i < land_count_1460; i += 2)
                    land_44[i].team_18 = (unsigned char)i;
            }
            if (rand_5FCA45() < 0x3fff) {
                for (i = 1; i < land_count_1460; i += 2)
                    land_44[i].team_18 = 1;
            } else {
                for (i = 1; i < land_count_1460; i += 2)
                    land_44[i].team_18 = (unsigned char)i;
            }
            InitShallows_4CACC0();
        } else if (map_type_3c == 4) {
            for (i = 0; i < land_count_1460; i++)
                land_44[i].team_18 = 0;
            b_1464 = 0;
        } else if (map_type_3c >= 5) {
            for (i = 0; i < land_count_1460; i++)
                land_44[i].team_18 = 0;
        }
    }
    if (map_type_3c == 5 || map_type_3c == 8) {
        int total = (int)((float)((right_14 - 0x28) * (h_18 - 0x14)) * 0.7f);
        for (i = 0; i < land_count_1460; i++)
            land_44[i].size_00 = total / land_count_1460;
    }
    sub_4378C0(g_669558, "Random Map land initilization, rand: %d", rand_5FCA45());
}

// 0x4CA390 — slot 0xC: base terrain setup 0x4C2050, scale every non-water
// terrain amount by the map type's coverage, then 1/8 of the time reshape the
// forest/desert/water patches.
// The record pointer local fixes the strength-reduction anchor (+0x1488);
// storing f_1c through a field pointer blocks VC6 hoisting the store above
// the f_00/f_0c loads. W8: the last loop's 10 and 13 tests are separate arms
// with identical bodies (VC6 cross-jumps them; `t == 10 || t == 13` swapped
// the pointer/type registers).
MATCH_FUNC(0x4CA390)
void RGE_RMM_Standard_Module::InitTerrain_4CA390()
{
    int i;
    int area = maps_571c[map_type_3c].terrain_pct_20 * h_18 * right_14 / 100;
    InitTerrain_4C2050();
    float scale = (float)area * 0.00005f;
    for (i = 0; i < terr_count_2580; i++) {
        if (terr_147c[i].type_08 != 6 && scale > 1.0)
            terr_147c[i].f_0c = (int)((float)terr_147c[i].f_0c * scale);
    }
    if (rand_5FCA45() < 0x1fff) {
        for (i = 0; i < terr_count_2580; i++) {
            S6237E0Terrain* r = &terr_147c[i];
            int t = r->type_08;
            if (t == 13) {
                r->f_00 *= 3;
                int* amount = &r->f_0c;
                *amount *= 3;
                int* q = &r->f_1c;
                *q = 2;
            } else if (t == 20) {
                r->f_00 /= 2;
                r->f_0c /= 2;
            } else if (t == 19) {
                r->f_00 /= 2;
                r->f_0c /= 2;
            } else if (t == 10) {
                r->f_00 /= 2;
                r->f_0c /= 2;
                int* q = &r->f_1c;
                *q = 2;
            } else if (t == 6) {
                r->f_00 *= 2;
                int* q = &r->f_1c;
                *q = 0;
            }
        }
    } else {
        for (i = 0; i < terr_count_2580; i++) {
            S6237E0Terrain* r = &terr_147c[i];
            int t = r->type_08;
            if (t == 6)
                r->f_1c = 0;
            else if (t == 10)
                r->f_1c = 2;
            else if (t == 13)
                r->f_1c = 2;
        }
    }
    sub_4378C0(g_669558, "Random Map terrain initilization, rand: %d", rand_5FCA45());
}

// 0x4CA540 — slot 0x10: base object setup 0x4C2210; in some game modes force
// the 0x53 objects on and the 0x6D objects off; map type 6 inserts a central
// land (record 0) ahead of the player lands; map types 0/1 add 1..4 extra
// lands (each with a gold/stone spot) spaced at least 20 tiles apart; then
// size the per-land objects' spread (+0x2C) by kind.
struct T4CA540Map { int f_00; int f_04; int w_08; int h_0c; };
#define RMS_MAP() ((T4CA540Map*)map_0c)
// WIP (one block): the original keeps separate heads for the two `w / 6`
// cases of the -2 switch (0x3B/0x42: map ptr in eax, 0x66: in edx, cross-
// jumped into 0x66's tail); SP5 merges the identical case bodies into one
// block. Tried: case orders (6), casts/(int*)(map_0c+8)/[0] spellings, a
// block-local temp; an `unsigned` divide splits them (wrong code).
// W5-06: the merge survives unsigned/long store or operand casts, `(&x)->`,
// `*(int*)((char*)&s+0x2c)`, map/width temps, `continue` instead of `break`,
// an explicit default and a dead-store temp (all 85 lines).
// wave 6 2026-12-21: jtcmp confirms it: the -2 switch's original dword table has 4 entries (ours 3 + a
// byte table): 0x3B/0x42 and 0x66 own separate heads. Reading the map or w_08 through an inline
// accessor or a block local in one arm only (12 variants) still merges the two bodies.
WIP_FUNC(0x4CA540)
void RGE_RMM_Standard_Module::InitObjects_4CA540()
{
    int i;
    int k;
    int n;
    int x;
    int y;
    int tries;
    char ok;

    InitObjects_4C2210();
    rand_5FCA45();
    if (g_game_6645c4->Get_5BB120() == 1) {
        for (i = 0; i < object_count_4160; i++)
            if (objects_2bb8[i].f_00 == 0x53)
                objects_2bb8[i].f_14 = 1;
        for (i = 0; i < object_count_4160; i++)
            if (objects_2bb8[i].f_00 == 0x6d)
                objects_2bb8[i].f_14 = 0;
    }
    if (map_type_3c == 6) {
        for (i = land_count_1460; i > 0; i--)
            land_44[i] = land_44[i - 1];
        int third = right_14 / 6;
        land_44[0].team_18 = (unsigned char)land_count_1460;
        land_44[0].f_04 = 1;
        land_44[0].f_14 = 7;
        land_44[0].f_10 = 2;
        land_44[0].size_00 = (int)((float)((h_18 - third * 2) * (right_14 - third * 2)) * 0.7f);
        land_44[0].f_1c = 10;
        land_44[0].x_08 = RMS_MAP()->w_08 / 2;
        land_44[0].y_0c = RMS_MAP()->h_0c / 2;
        land_44[0].left_20 = third;
        land_44[0].top_24 = third;
        land_44[0].right_28 = right_14 - third;
        land_44[0].bottom_2c = h_18 - third;
        land_44[0].b_30 = 10;
        land_count_1460++;
    }
    if (map_type_3c < 2) {
        n = rand_5FCA45() * 4 / 0x7fff + 1;
        if (player_count_40 + n > 10)
            n = 10 - player_count_40;
        int d = (right_14 + h_18) * n / land_count_1460;
        for (i = 0; i < land_count_1460; i++)
            land_44[i].size_00 -= d;
        for (k = 0; k < n; k++) {
            land_44[k + land_count_1460].f_04 = 0;
            land_44[k + land_count_1460].f_14 = 7;
            land_44[k + land_count_1460].f_10 = 2;
            land_44[k + land_count_1460].team_18 = (unsigned char)k + (unsigned char)land_count_1460;
            land_44[k + land_count_1460].size_00 = (int)((double)(right_14 + h_18) * 1.25);
            tries = 0;
            land_44[k + land_count_1460].f_1c = 10;
            land_44[k].left_20 = left_1468;
            land_44[k].top_24 = top_146c;
            land_44[k].right_28 = right_1470;
            land_44[k].bottom_2c = bottom_1474;
            land_44[k].b_30 = b_1478;
            do {
                tries++;
                ok = 1;
                x = rand_5FCA45() * (right_14 - 16) / 0x7fff + 8;
                y = rand_5FCA45() * (h_18 - 16) / 0x7fff + 8;
                for (i = 0; i < land_count_1460; i++) {
                    if (!ok)
                        break;
                    int dx = x - land_44[i].x_08;
                    int dy = y - land_44[i].y_0c;
                    if (dy * dy + dx * dx < 400)
                        ok = 0;
                }
            } while (!ok && tries < 1000);
            if (tries >= 1000)
                n = k;
            land_44[k + land_count_1460].x_08 = x;
            land_44[k + land_count_1460].y_0c = y;
            objects_2bb8[object_count_4160].f_04 = -1;
            objects_2bb8[object_count_4160].b_08 = 2;
            objects_2bb8[object_count_4160].b_09 = 0;
            objects_2bb8[object_count_4160].f_0c = 8;
            objects_2bb8[object_count_4160].f_10 = 0;
            objects_2bb8[object_count_4160].f_14 = 1;
            objects_2bb8[object_count_4160].f_18 = 4;
            objects_2bb8[object_count_4160].f_1c = 0;
            objects_2bb8[object_count_4160].f_20 = k + land_count_1460;
            objects_2bb8[object_count_4160].f_24 = 0;
            objects_2bb8[object_count_4160].f_28 = 0x1a;
            objects_2bb8[object_count_4160].f_2c = 0;
            if (rand_5FCA45() < 0x3fff)
                objects_2bb8[object_count_4160].f_00 = 0x66;
            else
                objects_2bb8[object_count_4160].f_00 = 0x42;
            object_count_4160++;
            pts_4164[pts_count_4794].y_04 = y;
            pts_4164[pts_count_4794].x_00 = x;
            pts_4164[pts_count_4794].a_08 = k + land_count_1460;
            pts_4164[pts_count_4794].b_0c = 0;
            pts_count_4794++;
        }
        land_count_1460 += n;
    }
    for (i = 0; i < object_count_4160; i++) {
        if (objects_2bb8[i].f_20 >= 0) {
            switch (objects_2bb8[i].f_00) {
            case 0x3b:
            case 0x41:
            case 0x42:
            case 0x66:
                objects_2bb8[i].f_2c = 12;
                break;
            }
        } else if (objects_2bb8[i].f_20 == -2) {
            switch (objects_2bb8[i].f_00) {
            case 0x3b:
            case 0x42:
                objects_2bb8[i].f_2c = RMS_MAP()->w_08 / 6;
                break;
            case 0x41:
                objects_2bb8[i].f_2c = RMS_MAP()->w_08 / 8;
                break;
            case 0x66:
                objects_2bb8[i].f_2c = RMS_MAP()->w_08 / 6;
                break;
            }
        }
    }
    sub_4378C0(g_669558, "Random Map object initilization, rand: %d", rand_5FCA45());
}

// 0x4CAC30 — slot 0x14: base elevation setup 0x4C2360, then scale every
// elevation amount by 70..130% (x5 on map type 7).
MATCH_FUNC(0x4CAC30)
void RGE_RMM_Standard_Module::InitElevation_4CAC30()
{
    InitElevation_4C2360();
    float scale = ((float)rand_5FCA45() * 0.001831110566854477f + 70.0f) * 0.01f;
    if (map_type_3c == 7)
        scale *= 5.0f;
    for (int i = 0; i < elev_count_50e0; i++)
        elev_4798[i].f_00 = (int)((float)elev_4798[i].f_00 * scale);
    sub_4378C0(g_669558, "Random Map elevation initilization, rand: %d", rand_5FCA45());
}

// 0x4CACC0 — build the land-connection generator: one group holding every
// land's position (defaults per member, members 1 and 22 tuned), then run it
// by constructing a RGE_RMM_Connection_Generator (0x22B90 bytes) on the stack image; the object
// is not kept.
#include "ui/C_vt623A5C.hpp"
class T4C9980_4C9980 {   // local view kept: a real C++ ctor gives the new-expression EH state
public:
    char pad_00[0x22b90];
    T4C9980_4C9980(int map, RGE_RMM_Standard_Module* owner, Init623A5C* src);
};
MATCH_FUNC(0x4CACC0)
void RGE_RMM_Standard_Module::InitShallows_4CACC0()
{
    Init623A5C s;
    int i;
    s.group_count = 1;
    for (i = 0; i < 40; i++) {
        s.groups[0].size_04[i] = 1;
        s.groups[0].size_var_a4[i] = 0;
        s.groups[0].replace_144[i] = -1;
        s.groups[0].cost_1e4[i] = 1.0f;
    }
    s.groups[0].size_var_a4[1] = 1;
    s.groups[0].size_04[1] = 2;
    s.groups[0].size_04[22] = 2;
    s.groups[0].size_var_a4[22] = 1;
    s.groups[0].cost_1e4[1] = 7.0f;
    s.groups[0].cost_1e4[22] = 14.0f;
    s.groups[0].cost_1e4[4] = 2.0f;
    s.groups[0].replace_144[1] = 4;
    s.groups[0].replace_144[22] = 4;
    s.groups[0].count = land_count_1460;
    for (i = 0; i < s.groups[0].count; i++) {
        s.pos_00[i].x = land_44[i].x_08;
        s.pos_00[i].y = land_44[i].y_0c;
    }
    new T4C9980_4C9980(map_0c, this, &s);
    sub_4378C0(g_669558, "Random Map shallows initilization, rand: %d", rand_5FCA45());
}
